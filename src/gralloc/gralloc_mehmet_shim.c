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
/*
 * gralloc.mehmet.so  -- Android 7.1 compatibility shim for the stock
 * General Mobile e-tab4 (Android 4.2.2) UMP gralloc HAL.
 *
 * The stock module is loaded unmodified (same bytes) as the DT_NEEDED
 * library "gralloc.mehmet_stock.so". This shim defines NO "HMI" symbol:
 * hw_get_module()'s dlsym(handle, "HMI") therefore resolves to the stock
 * module object itself (bionic searches the handle's dependency tree), so
 * every user (libui, SurfaceFlinger, HWC, Mali, camera) keeps seeing the
 * original private_module_t. At load time the shim replaces only
 * HMI.registerBuffer, HMI.unregisterBuffer and HMI.common.methods->open
 * (stored in the stock module's writable .data) with wrappers.
 *
 * Problem fixed: stock gralloc_register_buffer() returns 0 without importing
 * when hnd->pid == getpid(), and never updates hnd->pid. On Android 7.1 a
 * buffer allocated by process X for a remote BufferQueue and later sent
 * back to X arrives as a new native_handle clone carrying X's pid but the
 * ump_mem_handle/base of another process -> Mali dereferences a foreign
 * pointer (SurfaceFlinger SIGSEGV in ump_size_get via eglCreateImageKHR).
 *
 * Fix: a UMP handle object that was NOT allocated by this process's alloc
 * device is always imported by its ump_id ("forced import"), exactly like
 * the open-source exynos4 libgralloc_ump does. The pid field is changed
 * only for the duration of the stock call and is then restored, so the
 * flattened handle content seen by other processes is unchanged.
 */
#define LOG_TAG "gralloc_shim"
#include <errno.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <hardware/gralloc.h>
#include <hardware/hardware.h>
#include <log/log.h>

#include "shim_core.h"

/* stock module object (resolved through DT_NEEDED gralloc.mehmet_stock.so) */
extern gralloc_module_t HMI;

static int (*s_stock_open)(const struct hw_module_t *, const char *, struct hw_device_t **);
static struct hw_module_methods_t s_shim_methods;

static int shim_alloc(alloc_device_t *dev, int w, int h, int format, int usage,
                      buffer_handle_t *handle, int *stride)
{
    return shim_core_alloc(dev, w, h, format, usage, handle, stride);
}

static int shim_free(alloc_device_t *dev, buffer_handle_t handle)
{
    return shim_core_free(dev, handle);
}

static int shim_open(const struct hw_module_t *module, const char *name,
                     struct hw_device_t **device)
{
    int r = s_stock_open(module, name, device);
    if (r == 0 && device && *device && name &&
        strcmp(name, GRALLOC_HARDWARE_GPU0) == 0) {
        alloc_device_t *dev = (alloc_device_t *)*device;
        if (shim_core_note_alloc_fns(dev->alloc, dev->free) == 0) {
            dev->alloc = shim_alloc;
            dev->free = shim_free;
        } else {
            ALOGE("unexpected alloc device functions; allocation tracking off for %p", dev);
        }
    }
    return r;
}

static int shim_register(gralloc_module_t const *m, buffer_handle_t h)
{
    return shim_core_register(m, h);
}

static int shim_unregister(gralloc_module_t const *m, buffer_handle_t h)
{
    return shim_core_unregister(m, h);
}

__attribute__((constructor)) static void gralloc_shim_init(void)
{
    gralloc_module_t *mod = &HMI;
    if (mod->common.tag != HARDWARE_MODULE_TAG || mod->common.id == NULL ||
        strcmp(mod->common.id, GRALLOC_HARDWARE_MODULE_ID) != 0 ||
        mod->common.module_api_version != 1 || mod->common.methods == NULL ||
        mod->common.methods->open == NULL || mod->registerBuffer == NULL ||
        mod->unregisterBuffer == NULL) {
        ALOGE("stock gralloc module not recognised; shim inactive (stock behaviour kept)");
        return;
    }
    if (mod->registerBuffer == shim_register)
        return; /* already installed */
    shim_core_set_stock(mod->registerBuffer, mod->unregisterBuffer);
    s_stock_open = mod->common.methods->open;
    s_shim_methods.open = shim_open;
    mod->common.methods = &s_shim_methods;
    mod->registerBuffer = shim_register;
    mod->unregisterBuffer = shim_unregister;
    ALOGI("UMP register shim active (stock module %p)", mod);
}
