/* BOTH GAMES | game > enemies > targeting > targeting_2.c */
/* Angles, distances and choosing who to attack. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "vu0.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Angles16;

extern u8 gFrameStep;
extern DrawObjFull gPlayers[];

void register_hit_entry();
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
void Effect_SpawnContactByKind(s32 a, Mat44 *m, f32 *pos, s32 b);
s32 Enemy_GetRawPlayerAngle(DrawObjFull *t, s8 p);
void func_00346DE0(DrawObjFull *o, DrawObjFull *p, s16 *ang);
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);

/* Short waits in 60ths of a second. */
s8 D_006F7700[8][8] = {
    {1, 1, 1, 1, 2, 2, 2, 2},         {2, 2, 2, 2, 3, 3, 3, 3},         {3, 3, 3, 4, 4, 4, 2, 2},
    {4, 4, 4, 5, 5, 5, 6, 6},         {6, 6, 6, 7, 7, 7, 8, 8},         {8, 8, 8, 9, 9, 9, 10, 10},
    {12, 12, 12, 11, 11, 11, 10, 10}, {15, 15, 15, 16, 16, 16, 17, 17},
};

/* Queues the enemy for this frame's later work (request 2, 7), unless bit 2 of 0x54A says not.
   Both games. */
void enqueue_work_pointer_with_tags2_7(Thing *t) {
    if (!(t->moveFlags & 4)) {
        register_hit_entry(t, 2, 7);
        return;
    }
}

/* One of the eight waits in row of D_006F7700 at random, in game frames (at least 1).
   match: the random number is masked into a u16 before the table is read, and the division is on its own line.
   Both games. */
s16 draw_signed_byte_row_value_divide_clock(u8 row) {
    u16 r = random_number(1) & 7;
    s16 v = D_006F7700[row][r];

    v /= gFrameStep;
    if (v == 0) {
        v = 1;
    }
    return v;
}

#ifdef VERSION_F1
s32 Enemy_ClampTurnOrUnit(s16 from, s16 to, s32 limit);

/* How far to turn from one angle towards another this time: limit, or a single unit once less than limit is left; 0
   when they are equal.
   File 1 only. */
s32 Enemy_ClampTurnOrUnit(s16 from, s16 to, s32 limit) {
    s16 ad = to - from;
    s32 sign = ad;

    if (ad == 0) {
        return 0;
    }
    ad = (ad < 0) ? (s16)-ad : ad;
    if ((s32)ad < (s16)limit) {
        if (!(sign < 0)) {
            return 1;
        }
        return -1;
    }
    if (sign < 0) {
        limit = (s16)-limit;
    }
    return limit;
}
#endif

/* Turns the vector v by three angles into out.
   Both games. */
void rotate_xyz_by_three_packed_signed16_angles_candidate(Angles16 ang, f32 *v, f32 *out) {
    Vec3 in;
    f32 res[3];
    Mat44 m;

    in = *(Vec3 *)v;
    func_00340310(ang.x, ang.y, ang.z, &m);
    flvecApplyMat33(res, (f32 *)&in, (f32 *)&m);
    *(Vec3 *)out = *(Vec3 *)res;
}

/* The direction of player t from o, by the relation table, counted from a quarter turn before o's heading: under
   0x8000 is in front of it.
   Both games. */
/* match: Enemy_GetRawPlayerAngle is declared s32 here, as the original masks its result with andi. */
u16 return_cached_target_bearing_relative_to_source_yaw_minus4000_candidate(DrawObjFull *o, u8 *t) {
    return (s16)(u16)Enemy_GetRawPlayerAngle(o, (s8)t[3]) - (o->unk92 - 0x4000);
}

/* The direction from o to t, measured now, counted from a quarter turn before o's heading: under 0x8000 is in front of
   it.
   Both games. */
u16 return_geometric_target_bearing_relative(DrawObjFull *o, DrawObjFull *t) {
    s16 ang[3];

    func_00346DE0(o, t, ang);
    return ang[1] - (o->unk92 - 0x4000);
}

/* The direction of player t from o, by the relation table, counted from an eighth of a turn before o's heading: under
   0x4000 is within 45 degrees of it.
   File 1 only. */
u16 return_cached_target_bearing_relative(DrawObjFull *o, u8 *t) {
    s16 a = Enemy_GetRawPlayerAngle(o, (s8)t[3]);
    s16 b = o->unk92 - 0x2000;
    return (s16)(a - b);
}

/* Starts contact effect 0 at pos, turned by three angles.
   Both games. */
void emit_type_one_visual_effect_from_world_position_and_euler_halves_candidate(f32 *pos, s16 *angles) {
    Mat44 m;

    flmatInit((f32 *)&m);
    func_00340310(angles[0], angles[1], angles[2], &m);
    Effect_SpawnContactByKind(0, &m, pos, 1);
}

/* No effect for hit kind zero.
   Both games. */
void Enemy_NoHitEffect(Thing *t, u8 enemyType) {
}

/* Whether enemy a can pick player idx: 1 when they are in the same room and the player is in the game, without status 8
   and not in motion 10 or (as character 2) 0x41; otherwise -1.
   File 1 only. */
s32 func_00604690(DrawObjFull *a, s16 idx) {
    DrawObjFull *p = &gPlayers[idx];

    if (p->room != a->room) {
        return -1;
    }
    if (Char_IsOutOfGame(p, 0)) {
        return -1;
    }
    if (p->status & 8) {
        return -1;
    }
    if (test_actor_category_two_substate_forty_one_candidate(p)) {
        return -1;
    }
    if (p->motionKind == 10) {
        return -1;
    }
    return 1;
}

/* How far to turn at once towards something at distance base: half of angle, less factor times a fifth of the distance
   (kept between 10 and 1000), at least 1.
   Both games. */
s16 derive_positive_counter(f32 base, f32 factor, s16 angle) {
    s16 counter;

    base /= 10.0f;
    if (base < 1.0f) {
        base = 1.0f;
    }
    if (base > 100.0f) {
        base = 100.0f;
    }
    counter = (s16)(2.0f * base * -factor);
    counter += angle / 2;
    if (counter <= 0) {
        counter = 1;
    }
    return counter;
}
