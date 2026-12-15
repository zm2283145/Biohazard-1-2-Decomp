/* FILE 1 ONLY | game > enemies > low_detail_zombie_f1.c */
/* Low-detail zombie (type 37). */

#include "common.h"
#include "vu0.h"

extern s8 D_0023BF3C; /* how many records are in use */
extern u8 D_00386BD0[][0x40]; /* the crowd's records */

u16 random_number(s32 n);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void *memset(void *p, s32 c, u32 n);

/* Takes the next of the crowd's 32 records, clears it and puts an id in it. Returns NULL when all are in use. */
s8 *func_006632D0(s8 id) {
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

/* Sets out to a random distance, 0.3 to 0.99 of radius, in the direction heading. */
void generate_random_radius_heading_offset_with_uninitialized_local_y(s32 heading, f32 *out, f32 radius) {
    f32 v[3]; /* @bug: v[1] is never set, so out gets whatever was on the stack. */
    f32 m[16];

    v[2] = 0.0f;
    v[0] = 0.0f;
    v[2] = (radius * (f32)(random_number(1) % 70 + 30)) / 100.0f;
    func_00340310(0, heading, 0, m);
    flvecApplyMat33(out, v, m);
}
