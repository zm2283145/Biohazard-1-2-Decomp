/* FILE 1 ONLY | game > enemies > low_detail_zombie_f1.c */
/* Low-detail zombie (type 37). */

#include "common.h"
#include "vu0.h"

extern s8 D_0023BF3C; /* how many records are in use */
extern u8 D_00386BD0[][0x40]; /* the crowd's records */

u16 random_number(s32 n);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void *memset(void *p, s32 c, u32 n);

/* Takes the next of the crowd's 32 records, clears it and puts an id in it. Returns NULL when all are in use.
   File 1 only. */
s8 *Crowd_TakeRecord(s8 id) {
    s8 *e;

    if (D_0023BF3C >= 32) {
        return NULL;
    }
    memset(D_00386BD0[D_0023BF3C], 0, 0x40);
    e = (s8 *)D_00386BD0[D_0023BF3C];
    *e = id;
    D_0023BF3C++;
    return e;
}

/* Sets out to a random distance, 0.3 to 0.99 of radius, in the direction heading.
   File 1 only. */
void Crowd_PickRandomPointAhead(s32 heading, f32 *out, f32 radius) {
    f32 v[3]; /* @bug: v[1] is never set, so out gets whatever was on the stack. */
    f32 m[16];

    v[2] = 0.0f;
    v[0] = 0.0f;
    v[2] = (radius * (f32)(random_number(1) % 70 + 30)) / 100.0f;
    func_00340310(0, heading, 0, m);
    flvecApplyMat33(out, v, m);
}

#ifdef NON_MATCHING /* 3 words: the original reloads the figure number into a2 for the last print, this gives a0 */
extern f32 D_00710A80[][3];
extern s32 D_0023BF38;
extern s8 D_0023BF40;
extern u32 D_00306500[];
extern u32 D_00306508[];
extern char D_0070BBD0[];
extern char D_0070BBE0[];

s32 is_session_submode_1_or_2(void);
void disabled_positioned_debug_text_sink(s32 x, s32 y, const char *fmt, ...);

/* Debug tool for the crowd: unless the session is in submode 1 or 2, the held pad bits 4/8 and 1/2 move the chosen
   figure's place in D_00710A80 by 10 along x and z, a press of 0x20 picks the next figure, and its number and place
   are printed with the (disabled) debug text.
   File 1 only. */
void func_00663560(void) {
    u32 pad;

    if (is_session_submode_1_or_2() == 1) {
        return;
    }
    pad = D_00306508[0];
    if (pad & 4) {
        D_00710A80[D_0023BF38][0] += 10.0f;
    }
    if (pad & 8) {
        D_00710A80[D_0023BF38][0] -= 10.0f;
    }
    if (pad & 1) {
        D_00710A80[D_0023BF38][2] += 10.0f;
    }
    if (pad & 2) {
        D_00710A80[D_0023BF38][2] -= 10.0f;
    }
    if (D_00306500[0] == 0x20) {
        D_0023BF38++;
    }
    if (D_0023BF38 >= D_0023BF40) {
        D_0023BF38 = 0;
    }
    disabled_positioned_debug_text_sink(2, 0x2B, D_0070BBD0, D_0023BF38);
    disabled_positioned_debug_text_sink(2, 0x2C, D_0070BBE0, D_00710A80[D_0023BF38][0], D_00710A80[D_0023BF38][1],
                                        D_00710A80[D_0023BF38][2]);
}
#endif
