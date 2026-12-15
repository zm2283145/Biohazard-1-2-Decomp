// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BC1228.c */
/* netdnas: allocates and constructs a time object. */

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_00BC0358 func_006F0310

#include "http/time_callbacks.h"

extern char *func_006F09F0(s32 size);    /* R_malloc */
extern void func_006F0A40(void *memory); /* R_free */

/* likely: R_time_new (high; same instructions as nethttp's R_time_new; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BC1228.c func_00BC1228
HttpsTime *func_006F11E0(void) {
    HttpsTime *storage = (HttpsTime *)func_006F09F0(sizeof(HttpsTime));
    HttpsTime *result = 0;

    if (storage) {
        result = func_006F0310(storage);
        if (!result) {
            func_006F0A40(storage);
        }
    }
    return result;
}
