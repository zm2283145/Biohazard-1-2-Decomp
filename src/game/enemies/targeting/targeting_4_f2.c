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
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
s32 Enemy_GetTurnStep(s16 cur, s16 target, s16 step);
s32 Enemy_IsPointInHeadingRange(ActorD *a, f32 *to, u32 range);

/* Counts the actor's timer down; when it runs out measures the distance to the point, takes the heading to it and
   returns the given heading turned toward that by an amount that depends on the distance; returns 0 on the other
   frames.
   File 2 only. */
s32 step_actor_heading_to_point(ActorD *a, f32 *target, s16 modifier, u32 range, s8 delay, s16 turnStep) {
    Vec3 dest;
    s16 ang[4];
    s16 count;
    f32 dist;
    f32 dx;
    f32 dz;

    dest = *(Vec3 *)target;
    a->unkC9F = 0;
    if (Enemy_IsPointInHeadingRange(a, &dest.x, range & 0xFFFF) == 0) {
        a->unkC9F = 1;
        a->timer3 = 1;
    }
    if (a->wallFlags != 0) {
        a->timer3 = 1;
    }
    if (--a->timer3 <= 0) {
        dx = dest.x - a->pos[0];
        dz = dest.z - a->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        a->timer3 = delay;
        count = derive_positive_counter(modifier, dist, D_2492C0);
        Geom_PitchAndHeadingTo(ang, a->pos, &dest.x);
        a->unkBF4 = ang[1];
        return Enemy_GetTurnStep(turnStep, a->unkBF4, count);
    }
    return 0;
}
