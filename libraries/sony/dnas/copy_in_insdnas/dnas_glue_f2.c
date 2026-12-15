// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > sony > dnas > copy in insdnas > dnas_glue_f2.c */
/* INSDNAS.BIN (File 2): small pieces around the DNAS library's IOP code; the same code as in netdnas's dnas_glue.c. */

#include "http/types_5.h"

extern s32 func_006B0DD8(s32 a);
extern s32 func_006D7380(s32 a);
extern s32 sceSifRebootIop(const char *img);
extern s32 func_006D8C80;   /* (data) how many use the semaphore */
extern s32 D_006E0A98;
extern s32 DeleteSema(s32 id);

/* Ends one use of the semaphore and deletes it with the last. */
void func_006B10B0(void) {
    func_006D8C80--;
    if (func_006D8C80 == 0) {
        DeleteSema(D_006E0A98);
    }
}

/* Reboots the IOP with the image img when func_006D7380 returns 1 for it. */
s32 func_006D6A78(const char *img) {
    s32 r = 0;

    if (func_006B0DD8((s32)img) >= 0) {
        if (func_006D7380((s32)img) == 1) {
            r = sceSifRebootIop(img);
        }
        func_006B10B0();
    }
    return r;
}
