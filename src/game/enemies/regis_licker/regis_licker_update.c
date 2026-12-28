/* BOTH GAMES | game > enemies > regis licker > regis_licker_update.c */
/* Regis Licker (type 20): its frame update (RegisLicker_Update, both games) and, in File 1, its two ways of dying in
   action 4. */

#include "common.h"
#include "ver.h"
#include "enemy_knock.h"
#include "gamedecl.h"
#include "thing.h"

/* An actor's three angles and the halfword after them, copied as one. */
typedef struct {
    s16 x, y, z, w;
} Angles4;

extern u32 gEventFlags[];        /* the event flags */
extern void (*D_006D6490[])(Thing *t);

void conditionally_encode_actor_action_and_flush_changed_record_candidate(void *t, s8 n);
s32 is_session_submode_1_or_2();
void EvFlag_PutAsOurs(s32 id, s32 on);
void activate_actor_animation_track_banks(Thing *t);
s32 tick_actor_animation_tracks_candidate(void *t, f32 speed);
void RegisLicker_StartMotion(void *t, s32 motion, f32 start);
f32 Enemy_MeasureTargetDistance();
s16 Thing_GetTargetAngle(Thing *t, void *target);
u8 RegisLicker_TakeHit(Thing *t);
void RegisLicker_SetStepTimers(Thing *t);
s32 RegisLicker_TryCloseSnare(Thing *t);
#ifdef VERSION_F2
s32 RegisLicker_TryCloseSnare(Thing *t);
#endif
void Char_RotatedDisplacement(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Enemy_RunKnockbacks();
void RegisLicker_SetAction(Thing *t, s32 act, s32 step);

KnockDef D_006D64E0[2] = {
    {6000, 3750, 6},
    {-6000, -3750, 6},
};

void RegisLicker_Init();
void RegisLicker_RunAttackAction();
void RegisLicker_RunDownAction();
void RegisLicker_RunHurtAction();
void RegisLicker_RunIdleAction();

/* Actions. */
void (*D_006D6490[5])(Enemy *t) = {
    (void (*)(Enemy *t))RegisLicker_Init, (void (*)(Enemy *t))RegisLicker_RunIdleAction,
    (void (*)(Enemy *t))RegisLicker_RunAttackAction, (void (*)(Enemy *t))RegisLicker_RunHurtAction,
    (void (*)(Enemy *t))RegisLicker_RunDownAction,
};

#ifdef VERSION_F1
/* match: the AND through a helper loads the table word and the bit in the original's order.
   File 1 only. */
static inline u32 MaskedBits(u32 set, u32 mask) {
    return set & mask;
}

/* Action 4, step 0. Plays motion 0x14, then holds motion 0x11 (lying dead). In room 0x23 of scenario 2 the second
   sets the enemy's event flag.
   File 1 only. */
void RegisLicker_CollapseStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        RegisLicker_StartMotion(t, 0x14, 0.0f);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        RegisLicker_StartMotion(t, 0x11, 0.0f);
        activate_actor_animation_track_banks(t);
        if (gOptionsScenario[0] == 2 && gOptionsScenario[1] == 0x23) {
            u8 id = t->params[0];

            if (!MaskedBits(gEventFlags[id >> 5], 1 << (id & 0x1F))) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
#endif

/* Runs the Regis Licker for one frame: keeps its old angles, looks at its target, answers a hit, runs the function
   of its current action, moves it and tells the others what it did. File 2 also clears flag 0x2000 at the start and
   has no session check at the end.
   Both games. */
void RegisLicker_Update(Thing *t) {
    s32 r;
    void *target;

    *(Angles4 *)t->prevRot = *(Angles4 *)t->rot;
    t->moveFlags = 0x17;
    t->noFloor = 1;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~VER(0x100, 0x2100);
    target = t->target;
    if (target != 0) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Thing_GetTargetAngle(t, target);
    }
    if (t->hitPending != 0) {
        r = RegisLicker_TakeHit(t);
        if (r != 0) {
            if (r == 1) {
                RegisLicker_SetStepTimers(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x301;
    } else {
        t->enemyFlags &= ~0x301;
    }
    t->unkC29 = t->posture;
#ifdef VERSION_F2
    /* File 2's Regis Licker has its own close-snare check. */
    if (RegisLicker_TryCloseSnare(t) == 0) {
#else
    if (RegisLicker_TryCloseSnare(t) == 0) {
#endif
        D_006D6490[t->act[0]](t);
    }
    if (t->unkC82 == 0) {
        Char_RotatedDisplacement(t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006D64E0, t->unkCD8);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
#ifndef VERSION_F2
    if (is_session_submode_1_or_2() == 1) {   /* match: the compare stays with nothing left to skip */
        return;
    }
#endif
}

/* Action 4, step 0. Falls: plays motions 0x12, 0x13 and 0x10 in turn (the last one on the floor), then
   starts action 4, step 1. In File 1 room 0x23 of scenario 2 it first sets event flag 0x12E.
   Both games. */
void RegisLicker_FallToFloorStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        RegisLicker_StartMotion(t, 0x12, 0.0f);
#ifndef VERSION_F2
        if (gOptionsScenario[0] == 2 && gOptionsScenario[1] == 0x23 && !(gEventFlags[9] & 0x4000)) {
            EvFlag_PutAsOurs(0x12E, 1);
        }
#endif
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        RegisLicker_StartMotion(t, 0x13, 0.0f);
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 4:
        t->act[2]++;
        t->pos[1] = t->floorY;
        RegisLicker_StartMotion(t, 0x10, 0.0f);
        break;
    case 5:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            RegisLicker_SetAction(t, 4, 1);
        }
        break;
    }
}
