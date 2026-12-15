/*
 * Copyright 2026 TeknoSvtn project contributors (publication attribution: vyslsrn).
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *     https://www.apache.org/licenses/LICENSE-2.0
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 * Publication copy: licence notice added in review R2; original source unchanged.
 */
#define LOG_TAG "gralloc_shim"
#include <errno.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <log/log.h>
#include "shim_core.h"

/* Process-local bookkeeping of UMP handle objects. Counts are tens/hundreds
 * per process, so a linear array is sufficient. */
struct entry { const void *p; int forced; };
struct eset { struct entry *v; int n, cap; };

static int es_find(const struct eset *s, const void *p)
{
    for (int i = 0; i < s->n; i++) if (s->v[i].p == p) return i;
    return -1;
}
static int es_add(struct eset *s, const void *p, int forced)
{
    if (es_find(s, p) >= 0) return 0;
    if (s->n == s->cap) {
        int nc = s->cap ? s->cap * 2 : 64;
        struct entry *nv = realloc(s->v, (size_t)nc * sizeof(*nv));
        if (!nv) return -ENOMEM;
        s->v = nv; s->cap = nc;
    }
    s->v[s->n].p = p; s->v[s->n].forced = forced; s->n++;
    return 0;
}
static void es_del_at(struct eset *s, int i) { s->v[i] = s->v[--s->n]; }

static pthread_mutex_t s_lock = PTHREAD_MUTEX_INITIALIZER;
static struct eset s_local;     /* objects returned by this process's alloc() */
static struct eset s_imported;  /* objects whose UMP reference this process holds via register */
static reg_fn s_reg, s_unreg;
static alloc_fn s_alloc;
static free_fn s_free;
static struct shim_stats s_st;
static pid_t s_owner;

/* Sets are per-process: entries inherited through fork() describe the
 * parent's objects and must not be trusted in the child. Call with s_lock. */
static void ensure_owner(void)
{
    pid_t me = getpid();
    if (s_owner != me) { s_local.n = 0; s_imported.n = 0; s_owner = me; }
}

void shim_core_set_stock(reg_fn reg, reg_fn unreg) { s_reg = reg; s_unreg = unreg; }

int shim_core_note_alloc_fns(alloc_fn a, free_fn f)
{
    int r = 0;
    pthread_mutex_lock(&s_lock);
    if (!a || !f) r = -EINVAL;
    else if (!s_alloc) { s_alloc = a; s_free = f; }
    else if (s_alloc != a || s_free != f) r = -EINVAL;
    pthread_mutex_unlock(&s_lock);
    return r;
}

static struct stock_private_handle *as_ump(buffer_handle_t h)
{
    struct stock_private_handle *p = (struct stock_private_handle *)h;
    if (!p || p->nh.version != (int)sizeof(native_handle_t) || p->nh.numFds != 1 ||
        p->nh.numInts != 21 || p->magic != STOCK_MAGIC)
        return NULL;
    if (!(p->flags & STOCK_FLAG_USES_UMP) || (p->flags & STOCK_FLAG_FRAMEBUFFER))
        return NULL;
    return p;
}

/* A failed stock import may leave a released/foreign ump handle and base in
 * the object; clear them so nothing can dereference them later. */
static void sanitize(struct stock_private_handle *p)
{
    p->ump_mem_handle = 0; p->base = 0; p->lockState = 0; p->writeOwner = 0;
}

/* Run a stock register/unregister with the pid field temporarily != getpid(),
 * so the stock code takes its import/release path. pid is always restored. */
static int stock_call_foreign(reg_fn fn, gralloc_module_t const *m, struct stock_private_handle *p)
{
    const int saved = p->pid;
    if (saved == getpid()) p->pid = ~saved;
    int r = fn(m, (buffer_handle_t)p);
    p->pid = saved;
    return r;
}

int shim_core_register(gralloc_module_t const *m, buffer_handle_t h)
{
    struct stock_private_handle *p = as_ump(h);
    if (!p) return s_reg(m, h);                 /* non-UMP / invalid: stock path */

    pthread_mutex_lock(&s_lock);
    ensure_owner();
    int r;
    if (es_find(&s_local, p) >= 0) {
        r = s_reg(m, h);                        /* local original: stock keeps it as is */
    } else if (es_find(&s_imported, p) >= 0) {
        r = 0;                                  /* already imported: no second reference */
        s_st.repeat_registers++;
    } else {
        const int forced = (p->pid == getpid()); /* round-tripped clone */
        r = stock_call_foreign(s_reg, m, p);
        if (r == 0 && (p->ump_mem_handle == 0 || p->base == 0))
            r = -EINVAL;                        /* stock never returns 0 like this */
        if (r == 0 && es_add(&s_imported, p, forced) != 0) {
            stock_call_foreign(s_unreg, m, p);  /* cannot track: undo the import */
            r = -ENOMEM;
        }
        if (r == 0) {
            if (forced && ++s_st.forced_imports <= 3)
                ALOGI("forced UMP import ump_id=%d (round-tripped handle)", p->ump_id);
            if (!forced) s_st.foreign_imports++;
        } else {
            sanitize(p);
            s_st.failed_imports++;
            ALOGE("UMP import failed ump_id=%d r=%d", p->ump_id, r);
        }
    }
    pthread_mutex_unlock(&s_lock);
    return r;
}

int shim_core_unregister(gralloc_module_t const *m, buffer_handle_t h)
{
    struct stock_private_handle *p = as_ump(h);
    if (!p) return s_unreg(m, h);

    pthread_mutex_lock(&s_lock);
    ensure_owner();
    int r = 0, i = es_find(&s_imported, p);
    if (i >= 0) {
        const int forced = s_imported.v[i].forced;
        es_del_at(&s_imported, i);
        r = stock_call_foreign(s_unreg, m, p);  /* releases exactly the reference taken */
        s_st.releases++;
        (void)forced;
    } else if (es_find(&s_local, p) >= 0) {
        r = s_unreg(m, h);                      /* stock: same pid -> no-op */
    } else {
        /* Never registered here, or already unregistered: the object holds no
         * reference of this process (its ump handle/base may be another
         * process's or already cleared). Stock code would dereference them. */
        s_st.ignored_unregisters++;
        if (s_st.ignored_unregisters <= 3)
            ALOGW("unregister of unregistered UMP handle ump_id=%d ignored", p->ump_id);
    }
    pthread_mutex_unlock(&s_lock);
    return r;
}

int shim_core_alloc(alloc_device_t *dev, int w, int h, int format, int usage,
                    buffer_handle_t *handle, int *stride)
{
    int r = s_alloc(dev, w, h, format, usage, handle, stride);
    if (r != 0 || !handle || !*handle) return r;
    pthread_mutex_lock(&s_lock);
    ensure_owner();
    int a = es_add(&s_local, *handle, 0);
    if (a == 0) s_st.local_allocs++;
    pthread_mutex_unlock(&s_lock);
    if (a != 0) {                               /* untracked local buffer would be mis-imported */
        s_free(dev, *handle);
        *handle = NULL;
        return -ENOMEM;
    }
    return 0;
}

int shim_core_free(alloc_device_t *dev, buffer_handle_t handle)
{
    pthread_mutex_lock(&s_lock);
    ensure_owner();
    int i = es_find(&s_local, handle);
    if (i >= 0) es_del_at(&s_local, i);
    pthread_mutex_unlock(&s_lock);
    return s_free(dev, handle);
}

void shim_core_stats(struct shim_stats *out)
{
    pthread_mutex_lock(&s_lock);
    ensure_owner();
    *out = s_st;
    out->tracked_local = s_local.n;
    out->tracked_imported = s_imported.n;
    pthread_mutex_unlock(&s_lock);
}
