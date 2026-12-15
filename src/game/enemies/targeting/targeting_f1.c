/* FILE 1 ONLY | game > enemies > targeting > targeting_f1.c */
/* Angles, distances and choosing who to attack. */

#include "common.h"
#include "actord.h"
#include "thing.h"
#include "vu0.h"

extern u8 D_003E8230[10][0x1170];
extern f32 D_0023BEE0;
extern f32 D_0023BEE4;
extern f32 D_0023BEE8;
extern u8 D_0023BEEC;
extern u8 D_0023BEF0;
extern u32 D_006FB4C0[];

/* match: the angle parameter is declared s16 here (the definition takes s32), which gives the original's argument
   order. */
void write_length10_yaw_forward_xz_leaving_y_unchanged_candidate(f32 *out, s32 unused1, s32 unused2, s16 ang);
f32 flConvertStoR(u32 a);
f32 flCos(f32 x);
f32 func_00191B60(f32 x);
s32 Char_IsOutOfGame(void *o, s32 a);
f32 Thing_MeasureNpcDistance(Thing *t, s8 n);

/* The angle, seen from above, from the enemy's heading to the direction of (x, z): positive one way round, negative the
   other. */
s16 compute_signed_horizontal_bearing_to_float_target_via_normalized_dot_candidate(ActorD *a, f32 x, f32 z) {
    f32 cosA;
    f32 sinA;
    f32 rad;
    f32 dx;
    f32 dz;
    f32 to[3];
    f32 fwd[3];
    f32 out[3];
    s16 angle;

    to[0] = x - a->pos[0];
    to[1] = 0.0f;
    to[2] = z - a->pos[2];
    dx = to[0];
    dz = to[2];
    write_length10_yaw_forward_xz_leaving_y_unchanged_candidate(out, 5, 0, a->rot[1]);
    fwd[0] = out[0];
    fwd[1] = 0.0f;
    fwd[2] = out[2];
    flvecNormalize(to);
    flvecNormalize(fwd);
    angle = flConvertRtoS(flArcCos(flvecInnerProduct(to, fwd)));
    rad = flConvertStoR((u16)a->rot[1]);
    cosA = flCos(rad);
    sinA = func_00191B60(rad);
    if (cosA * dx - sinA * dz < 0.0f) {
        angle = 0x10000 - angle;
    }
    return angle;
}

/* Looks through the ten NPCs for the nearest one that t knows well enough (unkBF8 above range) and keeps it as the best
   target. A nearer one only replaces the first found when t has flag 0x40 or the height between them is under 170. */
void func_00604520(Thing *t, s16 range) {
    u8 *npc;
    s16 i;

    for (i = 0; i < 10; i++) {
        npc = D_003E8230[i];
        if (Char_IsOutOfGame(npc, 0) != 0) {
            continue;
        }
        if (range < t->unkBF8[1][i]) {
            D_0023BEE4 = Thing_MeasureNpcDistance(t, i);
            if (D_0023BEF0 == 0x7F) {
                D_0023BEF0 = i;
                D_0023BEEC = 1;
                D_0023BEE0 = D_0023BEE4;
            } else if (D_0023BEE0 > D_0023BEE4) {
                D_0023BEE8 = *(f32 *)(npc + 0x3C) - t->pos[1];
                if (D_0023BEE8 < 0.0f) {
                    D_0023BEE8 = D_0023BEE8 * -1.0f;
                }
                if ((t->unkC94 & 0x40) || D_0023BEE8 < 170.0f) {
                    D_0023BEF0 = i;
                    D_0023BEE0 = D_0023BEE4;
                    D_0023BEEC = 1;
                }
            }
        }
    }
}

#ifdef NON_MATCHING   /* 25 of 34 instructions differ: the original masks divisorIdx first, adds the group and slot
                         offsets in another order and folds 0xBF8 into the load and the store */
/* Lowers how well t knows a player (group 0) or NPC (group 1), by a step that shrinks as the divisor grows; it goes
   back to 0 when it leaves 0 to 0x1FFF. */
void decay_group_slot_score_by_divisor_selected_step_candidate(Thing *t, s32 unused, u8 divisorIdx, u8 group, u8 slot) {
    t->unkBF8[group][slot] = t->unkBF8[group][slot] - (s16)(0x9C4 / D_006FB4C0[divisorIdx] + 1);
    if (t->unkBF8[group][slot] < 0 || t->unkBF8[group][slot] >= 0x2000) {
        t->unkBF8[group][slot] = 0;
    }
}
#endif
