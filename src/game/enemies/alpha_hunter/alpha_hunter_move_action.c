/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_move_action.c */
/* The alpha hunter, MA-124 (enemy type 22): the function that runs action 1, its standing step, its timers and the
   cooldowns of its attacks. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "alpha_hunter.h"

extern u8 gFrameStep;               /* frames per game frame */
extern u8 *D_0023BEC0;              /* the hunter's work block */
extern void (*D_006DAE50[])(Thing *t);  /* the steps of action 1 */

void activate_actor_animation_track_banks(Thing *t);
s32 AlphaHunter_TryStartAttack(Thing *t);
s16 Enemy_RandomWaitFrames(void);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
void func_3404F0(f32 *out, f32 *a, f32 *b);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Action 1: looks for its target and runs the step.
   File 1 only. */
void AlphaHunter_RunMoveAction(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x18);
    D_006DAE50[t->act[1]](t);
}

/* Action 1, step 2. Stands and aims its body at the target until its timer runs out, then chooses what to do next. Once
   its wait is over, another move can start first.
   File 1 only. */
void AlphaHunter_StandAndAim(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        AlphaHunter_ChangeMotion(t, 0);
        activate_actor_animation_track_banks(t);
        AlphaHunter_AimBodyAtTarget(t, 0);
        break;
    case 1:
        if (*(s16 *)t->unkC != 0) {
            if (--*(s16 *)t->unkC <= 0) {
                *(s16 *)t->unkC = 0;
            }
        } else if (AlphaHunter_TryStartAttack(t)) {
            AlphaHunter_AimBodyAtTarget(t, 0);
            break;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        AlphaHunter_AimBodyAtTarget(t, 1);
        if (--t->timer1 <= 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 3, step 9. Goes straight back to action 1, step 3.
   File 1 only. */
void AlphaHunter_ResumeChase(void *t) {
    AlphaHunter_StartChase(t);
}

/* Action 7, step 2. Does nothing.
   File 1 only. */
void AlphaHunter_EntranceStep2(void) {
}

/* Sets the timers a step starts with: steps 0 to 4 of action 1 last a while, and the last three also wait a
   second.
   File 1 only. */
void AlphaHunter_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
            t->timer1 = ((random_number(1) & 3) * 60 + 0x78) / gFrameStep;
            break;
        case 2:
            *(s16 *)t->unkC = 0x3C / gFrameStep;
            t->timer1 = ((random_number(1) & 3) * 60 + 0x3C) / gFrameStep;
            break;
        case 3:
            *(s16 *)t->unkC = 0x3C / gFrameStep;
            t->timer1 = 0x78 / gFrameStep;
            break;
        case 4:
            *(s16 *)t->unkC = 0x3C / gFrameStep;
            t->timer1 = 0x168 / gFrameStep;
            break;
        }
        break;
#ifdef VERSION_F2
    case 2:
        break;
    case 3:
        switch (t->act[1]) {
        case 7:
            if (t->hitWhere != 0) {
                t->timer1 = 0x2A;
            } else {
                t->timer1 = 0x24;
            }
            break;
        }
        break;
    case 4:
        switch (t->act[1]) {
        case 0:
        case 2:
        case 4:
            if (t->prevAct[0] != 4) {
                *(s16 *)t->unkC = 1;
            }
            break;
        case 1:
        case 3:
            if (t->prevAct[0] != 4) {
                *(s16 *)t->unkC = 1;
            }
            break;
        }
        break;
    case 5:
        break;
#else
    case 2:
    case 3:
    case 4:
    case 5:
        break;
#endif
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_steps_f2.c. */
/* Looks for a wall within reach of o, yawOffset to the side of its heading. When there is one, gives its normal and the
   point hit and returns 1.
   File 1 only. */
s32 AlphaHunter_ProbeForWall(DrawObjFull *o, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    s16 yaw;

    yaw = o->unk92 + yawOffset;
    to[0] = reach * func_3400C0(yaw);
    to[2] = reach * func_340100(yaw);
    to[1] = 0;
    func_3404F0(to, to, o->pos);
    if (Grid_ShortenSegment(
            o->pos, to, hit, normal, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* Counts down the alpha hunter's two cooldowns.
   Both games. */
void AlphaHunter_CountDownCooldowns(void) {
    u16 i;

    for (i = 0; i < 2; i++) {
        s16 *c = (s16 *)(D_0023BEC0 + i * 2 + 0x5C);

        if (*c > 0) {
            *c = *c - 1;
        }
    }
}

/* Actions 6, 8 and 9. Do nothing.
   File 1 only. */
void AlphaHunter_UnusedAction(void) {
}
