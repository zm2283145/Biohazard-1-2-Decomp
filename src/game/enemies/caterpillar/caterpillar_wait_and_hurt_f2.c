/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_wait_and_hurt_f2.c */
/* The giant caterpillar (enemy type 10), File 2's own: its wait and idle steps, the hurt action and the tests for a
   blocked line and for the room owner. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "job.h"

extern u8 gFrameStep;
extern s8 D_24B1FC;
extern s16 D_0073C536[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void Caterpillar_SetMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_0069E9E0(ActorF2 *a, s32 x);
void Enemy_RunHitReaction();
void or_primary_animation_track_flags_82(ActorF2 *a);
void clear_active_byte_zero_for_both_actor_animation_track_banks(ActorF2 *a);
s16 Enemy_ScaleDifficultyWait(ActorF2 *a, u8 row);
s32 Caterpillar_SetGoalToNearestNode(ActorF2 *a, s8 x);
s32 Caterpillar_IsPlayerNearAfterFrame(ActorF2 *a, f32 frame);

extern EnemySet gEnemySets[];
extern void (*jtbl_0073C660[])(Thing *);
extern s32 D_24B1F0;

extern Thing *D_24B1F4;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
extern s16 D_249FC8[4];
s32 Caterpillar_IsRoomOwner(Thing *t);
s32 Enemy_IsRunByThisMachine(Thing *t);

extern unsigned char func_0069DD90[];
void Caterpillar_KnockedDown();
void Caterpillar_NoHurtStep();
void Caterpillar_ReactToHit(ActorF2 *a);

/* After a hit. */
void (*jtbl_0073C660[5])(Enemy *) = {
    (void (*)(Enemy *))Caterpillar_NoHurtStep, (void (*)(Enemy *))Caterpillar_ReactToHit,
    (void (*)(Enemy *))Caterpillar_ReactToHit, (void (*)(Enemy *))Caterpillar_KnockedDown,
    (void (*)(Enemy *))func_0069DD90,
};

/* Action handler: step 0 starts motion 3 unless it already plays and sets a timer of 120 ticks (over gFrameStep), step
   1
   counts it down and starts motion 4, and step 2 picks the next move when the motion ends or a player is in reach from
   frame 34 on.
   File 2 only. */
void Caterpillar_WaitThenRaise(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    default:
        return;
    case 0xFF:
    case 0:
        if (D_0073C536[0] != a->unk1F2) {
            or_primary_animation_track_flags_82(a);
            Caterpillar_SetMotion(a, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(a, 1.0f);
        }
        a->timer0 = 0x78 / gFrameStep;
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3B;
        }
        a->act[2] = 1;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->timer0 - 1;
        a->timer0 = left;
        if (left <= 0) {
            a->act[2]++;
            a->contactFlags |= 1;
            Caterpillar_SetMotion(a, 4, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(a, 34.0f) != 0) {
            func_0069E9E0(a, 0);
        }
        break;
    }
}

/* Idle action handler: steps 0xFF and 0 start motion 0 (from frame 58 when motion 0x64 or 0x65 already plays); 0xFF
   also sets a timer of 60 ticks, 58 longer when the motion starts over. Step 1 plays it and picks the next move when
   the timer ends.
   File 2 only. */
void Caterpillar_WaitBeforeNextMove(ActorF2 *a) {
    u8 ticks;
    s16 left;
    f32 start;
    f32 blend;

    a->unkD89 = 1;
    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        a->contactFlags |= 1;
        ticks = gFrameStep;
        a->timer1 = 0x3C / ticks;
        if (a->unk1F2 == 0x64 || a->unk1F2 == 0x65) {
            start = 58.0f;
            blend = 10.0f;
        } else {
            start = 0.0f;
            blend = 20.0f;
            a->timer1 += (s16)(0x3A / ticks);
        }
        Caterpillar_SetMotion(a, 0, 0, start, blend);
        a->unkC54 = 0x3D;
        break;
    case 0:
        a->act[2] = 1;
        a->contactFlags |= 1;
        if (a->unk1F2 == 0x64 || a->unk1F2 == 0x65) {
            start = 58.0f;
        } else {
            start = 0.0f;
        }
        Caterpillar_SetMotion(a, 0, 0, start, 10.0f);
        break;
    case 1:
        D_24B1FC = tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            func_0069E9E0(a, 3);
        }
        break;
    }
}

/* Flags the actor's slot, remembers its value and runs the handler for its current substate.
   File 2 only. */
void Caterpillar_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    D_24B1F0 = FIELD(t, s32, 0x11C);
    jtbl_0073C660[t->act[1]](t);
}

/* Action handler: starts motion 0x1A in step 3 of the action and 0x16 otherwise, then plays it until the track's flag
   0x40 is set. Then it goes to action 1 step 5 toward its saved point when its flag for that is set and
   Caterpillar_SetGoalToNearestNode agrees, or picks the next move.
   File 2 only. */
void Caterpillar_ReactToHit(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        Enemy_RunHitReaction(a, a->kind);
    case 0xFF:
        or_primary_animation_track_flags_82(a);
        if (a->act[1] == 3) {
            Caterpillar_SetMotion(a, 0x1A, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        } else {
            Caterpillar_SetMotion(a, 0x16, 0, 0.0f, 5.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3E;
        }
        a->act[2] = 1;
        a->timer2 = Enemy_ScaleDifficultyWait(a, a->unkC47);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (a->unk1F1 & 0x40) {
            if (a->unkD85 != 0 && Caterpillar_SetGoalToNearestNode(a, a->unkD87) != 0) {
                a->act[0] = 1;
                a->act[1] = 5;
                a->act[2] = 0xFF;
                a->act[3] = 0;
                *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorAltF2 *)a)->unkD30;
                a->unkD7A = a->hp - 0x4B0;
            } else {
                if (a->enemyFlags & 0x20) {
                    a->unkC54 = 0x58;
                }
                func_0069E9E0(a, 0);
            }
        }
        break;
    }
}

/* Tells whether the line from the actor to its target is blocked on grid 0.
   File 2 only. */
s32 Caterpillar_IsPathBlocked(Thing *t) {
    s32 hit;

    return Coll_IsBlockedOnGrid0(t->pos, D_24B1F4->pos, 0x20FFFF, 0, &hit) != 0;
}

/* If this machine does not run the enemy, puts it in action 5 for a random wait and returns 1; otherwise returns 0.
   File 2 only. */
s32 Caterpillar_WaitIfNotRoomOwner(Thing *t) {
    if ((u8)Caterpillar_IsRoomOwner(t) == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->timer1 = D_249FC8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        return 1;
    }
    return 0;
}

/* Whether this player owns the actor's room, where the session asks for an owner.
   File 2 only. */
s32 Caterpillar_IsRoomOwner(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}
