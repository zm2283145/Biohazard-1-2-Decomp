/* FILE 2 ONLY | game > enemies > targeting > targeting_4_f2.c */
/* GAME.BIN, File 2: action handlers and dispatchers between 0x5C0000 and 0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "savedtarget.h"
#include "item.h"
#include "talkcond.h"
#include "enemy.h"
extern f32 D_2492C0;
s16 derive_positive_counter(s16 base, f32 scale, f32 offset);
void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);
s32 func_00611600(s16 cur, s16 target, s16 step);
s32 func_00613CA0(ActorD *a, f32 *to, u32 range);

/* Counts the actor's timer down; when it runs out measures the distance to the point, takes the heading to it and
   returns the given heading turned toward that by an amount that depends on the distance; returns 0 on the other
   frames. */
s32 step_actor_heading_to_point(ActorD *a, f32 *target, s16 modifier, u32 range, s8 delay, s16 turnStep) {
    Vec3 dest;
    s16 ang[4];
    s16 count;
    f32 dist;
    f32 dx;
    f32 dz;

    dest = *(Vec3 *)target;
    a->unkC9F = 0;
    if (func_00613CA0(a, &dest.x, range & 0xFFFF) == 0) {
        a->unkC9F = 1;
        a->unk12 = 1;
    }
    if (a->unk16C != 0) {
        a->unk12 = 1;
    }
    if (--a->unk12 <= 0) {
        dx = dest.x - a->pos[0];
        dz = dest.z - a->pos[2];
        dist = func_00341860(dx * dx + dz * dz);
        a->unk12 = delay;
        count = derive_positive_counter(modifier, dist, D_2492C0);
        func_00346CD0(ang, a->pos, &dest.x);
        a->unkBF4 = ang[1];
        return func_00611600(turnStep, a->unkBF4, count);
    }
    return 0;
}
