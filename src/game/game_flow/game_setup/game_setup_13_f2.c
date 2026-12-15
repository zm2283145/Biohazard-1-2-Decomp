/* FILE 2 ONLY | game > game flow > game setup > game_setup_13_f2.c */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
extern char D_00751F90[];
extern s8 D_00755BA0[];
s32 func_006B4BC0(u8 a, char *s);
s32 sprintf(char *buf, const char *fmt, ...);

/* Online, looks up the name made from bytes 0x361810 and 0x361811 in the group byte 0x36180F names, and keeps that
   entry's D_00755BA0 value in unk3D[1]. */
void func_005C5600(void) {
    char buf[0x80];
    s32 n;

    if (is_idle() == 0) {
        sprintf(buf, D_00751F90, (*(u8 *)0x361810), (*(u8 *)0x361811));
        n = func_006B4BC0((*(u8 *)0x36180F), buf);
        if (n >= 0) {
            D_0048BF60.unk3D[1] = D_00755BA0[n];
        }
    }
}
