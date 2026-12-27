/* FILE 2 ONLY | game > player > player_44_f2.c */
/* GAME.BIN, File 2: sight tests and the moves of an actor with a velocity and an acceleration. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "vu0.h"
extern f32 D_00239D7C;
extern s32 gNavNodeCount;
extern f32 D_00750850[];
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_006F5440(ActorF2 *a);
void Enemy_EnterActionStep();
void func_006F7500(ActorF2 *a, s32 motion, f32 start);
void func_006F76E0(f32 *p, f32 x, f32 y, f32 z);
s32 func_00346C50(const f32 *a, const f32 *b);
void func_0070D990(ActorF2 *a);
void func_0070DE40(ActorF2 *a, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);

/* Returns whether the straight path from a point 20 units above the actor to the other actor is blocked on the first
   collision grid.
   File 2 only. */
s8 func_007025B0(ActorF2 *a, ActorF2 *b) {
    Vec3 from;
    s32 hit;

    from = *(Vec3 *)a->pos;
    from.y += 20.0f;
    switch (b->type) {
    case 0:
        return Coll_IsBlockedOnGrid0(&from.x, b->pos, 0x20FFFF, 0, &hit);
    default:
        return Coll_IsBlockedOnGrid0(&from.x, b->pos, 0x20FFFF, 0, &hit);
    }
}

/* Returns whether the straight path from a point 20 units above the actor to the other actor is blocked on the first
   collision grid.
   File 2 only. */
s8 func_00708A50(ActorF2 *a, ActorF2 *b) {
    Vec3 from;
    s32 hit;

    from = *(Vec3 *)a->pos;
    from.y += 20.0f;
    switch (b->type) {
    case 0:
        return Coll_IsBlockedOnGrid0(&from.x, b->pos, 0x20FFFF, 0, &hit);
    default:
        return Coll_IsBlockedOnGrid0(&from.x, b->pos, 0x20FFFF, 0, &hit);
    }
}

/* Moves the actor by its velocity (0xD18) and the velocity by its acceleration (0xCC); when the animation ends, turns
   it half a circle and starts the next motion.
   File 2 only. */
void func_006F5390(ActorF2 *a) {
    func_003404F0(a->pos, a->pos, &a->unkD18);
    func_003404F0(&a->unkD18, &a->unkD18, (f32 *)&a->unkCC);
    func_006F5440(a);
    if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        a->rot[1] = a->rot[1] + 0x7FFF + 1; /* match: adding 0x8000 in one step takes 1 instruction more */
        func_006F7500(a, 7, 20.0f);
        activate_actor_animation_track_banks(a);
        Enemy_EnterActionStep(a, 1, 8);
    }
}

/* Moves the actor by its velocity (0xD18) and the velocity by its acceleration (0xCC) and tips it by its pitch step;
   when the count at 0xE runs out it levels the actor, sets new vectors and starts motion 12.
   File 2 only. */
void func_006F52C0(ActorF2 *a) {
    tick_actor_animation_tracks_candidate(a, 1.0f);
    func_003404F0(a->pos, a->pos, &a->unkD18);
    func_003404F0(&a->unkD18, &a->unkD18, (f32 *)&a->unkCC);
    func_006F5440(a);
    a->rot[0] += a->unk98;
    if (--a->timer1 <= 0) {
        a->act[2]++;
        a->rot[0] = 0;
        func_006F76E0((f32 *)&a->unkCC, 0.0f, D_00239D7C, 0.0f);
        func_006F76E0(&a->unkD18, 0.0f, 0.0f, 0.0f);
        func_006F7500(a, 12, 0.0f);
        activate_actor_animation_track_banks(a);
    }
}

/* Sends the actor to func_0070D990 when gNavNodeCount is not above 0 or it is within 500 units of the fixed point;
   otherwise
   starts step 4 when the point is within a quarter turn ahead of its heading, else step 5.
   File 2 only. */
void func_0070DD70(ActorF2 *a) {
    s16 diff;

    if (gNavNodeCount <= 0) {
        func_0070D990(a);
        return;
    }
    if (flvecCalcDistance(a->pos, D_00750850) <= 500.0f) {
        func_0070D990(a);
        return;
    }
    diff = (s16)func_00346C50(a->pos, D_00750850) - a->rot[1];
    if (diff >= -0x4000 && diff < 0x4001) {
        func_0070DE40(a, 1, 4);
        return;
    }
    func_0070DE40(a, 1, 5);
}
