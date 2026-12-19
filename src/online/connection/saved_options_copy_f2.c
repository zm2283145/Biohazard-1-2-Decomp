/* FILE 2 ONLY | online > connection > saved_options_copy_f2.c */
/* File 2 only: copying the 16 saved option bytes. Only not_sorted_yet/own2_f2.c calls it, so it may not belong with the
   online code; it sits here because of its address. */
#include "capcom/types_4.h"

void *memcpy(void *, const void *, int);
extern u8 gSavedOptions[];

/* Copies the 16 saved option bytes to dst.
   File 2 only. */
void copy_saved_option_bytes(void *dst) {
    memcpy(dst, gSavedOptions, 0x10);
}
