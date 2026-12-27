/* PAL FILE 2 | engine > memory > image_buffer_pal_f2.c */
/* The 3 MB block that the online overlays need in PAL File 2: reserved here, given back by free_image_buffer. */
#include "common.h"
#include "options.h"

s32 rescache_lookup_current(s32 id);
void rescache2_release_by_handle(s32 handle);
void flCompact(void);
s32 flPS2GetSystemMemoryHandle(u32 size, s32 unused);
u32 flPS2GetSystemBuffAdrs(s32 handle);

/* Reserves the block, unless it is there already. The current picture is dropped first to make room. */
void reserve_image_buffer(void) {
    s32 handle;

    if (gOptions.fontBlock == 0) {
        handle = rescache_lookup_current(0);
        if (handle != 0) {
            rescache2_release_by_handle(handle);
        }
        flCompact();
        gOptions.fontBlock = flPS2GetSystemMemoryHandle(0x300000, 1);
        gOptions.unkF4 = flPS2GetSystemBuffAdrs(gOptions.fontBlock);
    }
}
