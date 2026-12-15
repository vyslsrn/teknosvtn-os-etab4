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
#ifndef GRALLOC_SHIM_CORE_H
#define GRALLOC_SHIM_CORE_H
#include <hardware/gralloc.h>

/* Stock (Android 4.2.2 exynos4 UMP) private_handle_t, verified against the
 * gralloc.mehmet.so disassembly: validate() requires version==12,
 * numFds==1, numInts==21, magic==0x3141592; alloc writes pid at +40,
 * ump_id at +44, ump_mem_handle at +48, base at +28. */
struct stock_private_handle {
    native_handle_t nh;       /*  0: version, numFds, numInts */
    int fd;                   /* 12 */
    int magic;                /* 16 */
    int flags;                /* 20 */
    int size;                 /* 24 */
    int base;                 /* 28 */
    int lockState;            /* 32 */
    int writeOwner;           /* 36 */
    int pid;                  /* 40 */
    int ump_id;               /* 44 */
    int ump_mem_handle;       /* 48 */
    int ints_rest[13];        /* 52..103: offset, paddr, format, usage, w, h, bpp, stride, ... */
};
_Static_assert(sizeof(struct stock_private_handle) == 104, "stock handle size");
_Static_assert(__builtin_offsetof(struct stock_private_handle, pid) == 40, "pid");
_Static_assert(__builtin_offsetof(struct stock_private_handle, ump_id) == 44, "ump_id");
_Static_assert(__builtin_offsetof(struct stock_private_handle, ump_mem_handle) == 48, "ump");
_Static_assert(__builtin_offsetof(struct stock_private_handle, base) == 28, "base");

#define STOCK_MAGIC             0x3141592
#define STOCK_FLAG_FRAMEBUFFER  0x01
#define STOCK_FLAG_USES_UMP     0x02

typedef int (*reg_fn)(gralloc_module_t const *, buffer_handle_t);
typedef int (*alloc_fn)(alloc_device_t *, int, int, int, int, buffer_handle_t *, int *);
typedef int (*free_fn)(alloc_device_t *, buffer_handle_t);

void shim_core_set_stock(reg_fn reg, reg_fn unreg);
int  shim_core_note_alloc_fns(alloc_fn a, free_fn f);
int  shim_core_register(gralloc_module_t const *m, buffer_handle_t h);
int  shim_core_unregister(gralloc_module_t const *m, buffer_handle_t h);
int  shim_core_alloc(alloc_device_t *dev, int w, int h, int format, int usage,
                     buffer_handle_t *handle, int *stride);
int  shim_core_free(alloc_device_t *dev, buffer_handle_t handle);
/* test/diagnostic counters */
struct shim_stats { int forced_imports, foreign_imports, releases, failed_imports, repeat_registers, ignored_unregisters, local_allocs, tracked_local, tracked_imported; };
__attribute__((visibility("default"))) void shim_core_stats(struct shim_stats *out);
#endif
