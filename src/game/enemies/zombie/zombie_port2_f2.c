/* FILE 2 ONLY | game > enemies > zombie > zombie_port2_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Zombie (type 1) and, up to func_005EA0C0, enemy type 45.

   Type 45 is File 2's own and not identified yet (caprado's File 2 notes call type 0x2D an axeman). It moves like a
   zombie with its own motions. Its per-frame update is Enemy45_Update (still in assembly), which runs the function of
   its action from its action table D_0071CC50 (type_45_steps_f2.c lists every row: 1 moving about, 2 attacking, 3
   hurt, 4 down, 5 hidden, 7 doors, 10 coming back into the room). t->act[0] is the action, t->act[1] its step and
   t->act[2] the piece, where in the step it is. The zombie's own actions are listed at the top of zombie.c; in
   File 2 its tables start at gZombieActions.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Times: a count set as N / gFrameStep is N 60ths of a second (gFrameStep is 2 in normal play, which runs 30 frames
   a second); a plain count lowered by 1 a frame counts 30 a second (30 is one second). Distances are game units.
   Angles: 0x10000 is a full turn (0x4000 a quarter).

   The "Runs every frame it is in" lines give each function's place in the enemy's tables (docs/GLOSSARY.md,
   "action"; docs/enemies/zombie.md lists the zombie's in words). Steps and pieces are numbered from 0. A motion is
   one of its animations, by number (Enemy45_GoOnWithMotion, still in assembly, starts one for type 45). moveFlags: 1
   walls do not stop it, 2 it keeps to its floor, 4 nothing can hit it, 8 its motion moves it by the motion's own
   distance,
   0x20 it is carried along (by the one it holds). Enemy45_TryAttack (still in assembly) is a test type 45 makes while
   it goes after a target: when it answers non-zero it has taken over and the step stops at once. Enemy45_ChooseNextStep
   picks what type 45 does about its target.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "savedtarget.h"
#include "actor_f2.h"
#include "type_45_steps.h"
#include "game_enemies_targeting_decls.h"
#include "gamma_hunter.h"
#include "game_enemies_zombie_decls.h"
#include "enums/act_zombie.h"

extern EnemySet gEnemySets[];
extern f32 D_0071CD50[];
extern void (*gZombieMoveSteps[])(Thing *);

s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorD *a);
void Enemy45_GoOnWithMotion(ActorD *a, s32 x, s32 y);
s32 Enemy_PickTarget(ActorD *a, s32 range);
s16 Enemy_RandomWaitFrames(void);
s16 Enemy_RollWaitFrames(u8 row);
void Enemy45_GoIdle(ActorD *a);
void Enemy45_SetStep();
void Char_StartDoorOrPose(s32 mode, s32 x, ActorD *a);
void Enemy_UpdateChaseGoal();
void Enemy_TurnTowardPoint(ActorD *a, f32 *pos, s16 step);
void Zombie_ResetHeadLook(Actor *a);
s32 try_probe_turn_to_target(ActorD *a);
void Zombie_UpdateHeadLook(ActorD *a, s32 x);
void Enemy45_ChooseNextStep();
s32 Enemy_TurnYawLimited(Actor *a, s16 err, s32 step);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s32 Enemy_SwitchTargetToAttacker();
s8 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
void Enemy_SendChangedMessage(ActorD *a, s32 action);
void Enemy_SetFullColour();
s32 Geom_HeadingTo(const f32 *a, const f32 *b);
void Enemy_ClearHiddenStep(ActorD *a, u8 x, u8 y);
s32 Coll_DoorLockAhead(ActorD *a, f32 *off, s16 ang, f32 *hit, f32 *normal);
void move_actor_by_rotated_offset(Actor *a, f32 range, f32 *target, f32 *offset);
void Enemy45_SetStepTimers(ActorD *a);
s32 Enemy_IsRunByThisMachine();
s32 EnemySet_FindRouteList(EnemySet *set);
void EnemySet_AdvanceRouteCursor(EnemySet *set, s32 seq);
void Enemy_PickRoutePoint(Vec3 *out, s32 node, s8 scen);
void EnemySet_MoveThroughLinkAndTell(ActorD *a, s32 x, s32 c, s16 d);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void Enemy_EndAction(Thing *t);
void Enemy_StartAction1ByOnline(Thing *t);
void Enemy_EnterAction(Thing *t, s32 act,
    s32 step);
void Actor_RotateVector(Thing *t, f32 *in, f32 *out, s32 flip);

/* Action 1 of a type 45 enemy, moving about: it updates how interested it is in each player it can see (by its sight
   range and angle; 0x1B is its notice setting) and runs its current step (D_0071CC80): 0 Enemy45_Idle, 1
   Enemy45_WalkRoute, 2 Enemy45_StandAndWatch, 3 Enemy45_WalkAfterTarget, 4 Enemy45_HurryAfterTarget, 5 and 6 two
   steps still in assembly, 7 Enemy45_WalkAfterTargetBriefly, 8 glide_actor_to_stored_point. You see it wander, then
   come after you.
   Runs every frame a type 45 enemy is in action 1 (row 1 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_Move(Thing *t);
#if 0
void Enemy45_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x1B);
    D_0071CC80[t->act[1]](t);
}
#endif

/* Action 1, step 0 of a type 45 enemy: it stands idling in motion 0 for a short random number of loops of the
   motion (2 to 6), then picks its next move (Enemy45_GoIdle). When it sees a target within 250 units it waits a
   rolled time, then goes for it if the target is still in sight (Enemy45_GoWatchTarget), else idles on.
   Runs every frame it is in action 1, step 0 (row 1 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_Idle(ActorD *a);
#if 0
void Enemy45_Idle(ActorD *a) {
    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->timer1 = Enemy_RandomWaitFrames();
        Enemy45_GoOnWithMotion(a, 0, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 2) { /* 2: the motion came round to its start again */
            if (--a->timer1 <= 0) {
                Enemy45_GoIdle(a);
            }
        } else if (Enemy_PickTarget(a, 0xFA) != 0) { /* a target within 250 units */
            a->act[2]++; /* on to the next piece */
            a->timer0 = Enemy_RollWaitFrames(a->unkCA2);
        }
        break;
    case 2:
        if (--a->timer0 <= 0) {
            if (Enemy_PickTarget(a, 0xFA) != 0) {
                Enemy45_GoWatchTarget(a);
            } else {
                a->act[2] = 1;
            }
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}
#endif

/* Action 1, step 1 of a type 45 enemy: it walks its route in motion 1, at its walk speed, for its timer (2 to 5
   seconds, from Enemy45_SetStepTimers), then picks its next move. When it sees a target within 250 units it waits a
   rolled time, still walking, and goes for it if the target is still in sight. (The alpha hunter's AlphaHunter_Roam
   is the same idea, but stops walking while it waits.)
   Runs every frame it is in action 1, step 1 (row 1 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_WalkRoute(ActorD *a);
#if 0
void Enemy45_WalkRoute(ActorD *a) {
    s16 left;
    s16 wait;

    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0: /* piece 0: start walking (motion 1) toward the first point of its route (unkBB5: its route's mode) */
        a->act[2]++; /* on to the next piece */
        Enemy45_GoOnWithMotion(a, 1, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Enemy_UpdateRouteGoal((Thing *)a, 0, a->unkBB5);
        break;
    case 1: /* piece 1: walk on, turning toward the route point (at most unkBF6, its turn speed, a frame) */
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            Enemy45_GoIdle(a);
        } else {
            Enemy_UpdateRouteGoal((Thing *)a, 1, a->unkBB5);
            Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
            if (Enemy_PickTarget(a, 0xFA) != 0) { /* a target within 250 units: wait a rolled time first */
                a->act[2]++; /* on to the next piece */
                a->timer0 = Enemy_RollWaitFrames(a->unkCA2);
            }
        }
        /* the motion plays at its walk speed (gEnemySpeeds, by its speed row in unkBB8's second byte) */
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[a->unkBB8.byte[1]][0]);
        break;
    case 2: /* piece 2: keep walking until the wait is over, then go for the target if it is still there */
        wait = a->timer0 - 1;
        a->timer0 = wait;
        if (wait <= 0) {
            if (Enemy_PickTarget(a, 0xFA) != 0) {
                Enemy45_GoWatchTarget((Thing *)a);
            } else {
                a->act[2] = 1;
            }
        }
        Enemy_UpdateRouteGoal((Thing *)a, 1, a->unkBB5);
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[a->unkBB8.byte[1]][0]); /* move the animation on by one frame */
        break;
    }
}
#endif

/* Action 1, step 2 of a type 45 enemy: it stands in motion 0 with its head turned to its target until its timer
   runs out (1 or 2 seconds), then picks what to do about the target (Enemy45_ChooseNextStep). After the first 30
   frames (one second) Enemy45_TryAttack may take over at any frame.
   Runs every frame it is in action 1, step 2 (row 1 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_StandAndWatch(ActorD *a);
#if 0
void Enemy45_StandAndWatch(ActorD *a) {
    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->timer0 = 0x1E;
        Enemy45_GoOnWithMotion(a, 0, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Zombie_UpdateHeadLook(a, 0);
        break;
    case 1:
        if (a->timer0 != 0) {
            if (--a->timer0 <= 0) {
                a->timer0 = 0;
            }
        } else if (Enemy45_TryAttack(a) != 0) {
            Zombie_UpdateHeadLook(a, 0);
            return;
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Zombie_UpdateHeadLook(a, 1);
        if (--a->timer1 <= 0) {
            Enemy45_ChooseNextStep(a);
        }
        break;
    }
}
#endif

/* Action 1, step 3 of a type 45 enemy: it walks after its target in motion 1, head turned to it. It idles when no
   target is left within 250 units, turns to face a door in its way (try_probe_turn_to_target), and hurries (step 4)
   when the target is still 300 units or more away after 60 frames (2 seconds). After the first 30 frames (one
   second) Enemy45_TryAttack may take over at any frame.
   Runs every frame it is in action 1, step 3 (row 1 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_WalkAfterTarget(ActorD *a);
#if 0
void Enemy45_WalkAfterTarget(ActorD *a) {
    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->timer0 = 0x1E;
        a->timer2 = 0x3C;
        Enemy_UpdateChaseGoal(a, 0);
        Enemy45_GoOnWithMotion(a, 1, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Zombie_ResetHeadLook(&a->actor);
        break;
    case 1:
        if (a->timer0 != 0) {
            if (--a->timer0 <= 0) {
                a->timer0 = 0;
            }
        } else if (Enemy45_TryAttack(a) != 0) {
            Zombie_ResetHeadLook(&a->actor);
            return;
        }
        Enemy_UpdateChaseGoal(a, 1);
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF8);
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Zombie_UpdateHeadLook(a, 1);
        if (!(Enemy_PickTarget(a, 0xFA) & 0xFF)) {
            Enemy45_GoIdle(a);
            return;
        }
        if (try_probe_turn_to_target(a) == 0) {
            if (a->timer2 <= 0) {
                if (!(a->targetDist < 300.0f)) { /* its distance to the target (unkBEC) is 300 units or more */
                    Enemy45_SetStep(a, 1, 4);
                    return;
                }
            } else {
                a->timer2--;
            }
        }
        break;
    }
}
#endif

/* Action 1, step 4 of a type 45 enemy: it hurries after its target in motion 2, head turned to it. It idles when no
   target is left within 250 units, turns to face a door in its way, and slows to walking (step 3) within 100 units
   of the target. After the first 30 frames (one second) Enemy45_TryAttack may take over at any frame. Its timer1 counts
   down but is never read here.
   Runs every frame it is in action 1, step 4 (row 1 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_HurryAfterTarget(ActorD *a);
#if 0
void Enemy45_HurryAfterTarget(ActorD *a) {
    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->timer0 = 0x1E;
        a->timer1 = 0x3C;
        Enemy_UpdateChaseGoal(a, 0);
        Enemy45_GoOnWithMotion(a, 2, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Zombie_ResetHeadLook(&a->actor);
        break;
    case 1:
        if (a->timer1 > 0) { /* counted down but not read here (the original does the same) */
            a->timer1--;
        }
        if (a->timer0 != 0) {
            if (--a->timer0 <= 0) {
                a->timer0 = 0;
            }
        } else if (Enemy45_TryAttack(a) != 0) {
            Zombie_ResetHeadLook(&a->actor);
            return;
        }
        Enemy_UpdateChaseGoal(a, 1);
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF8);
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Zombie_UpdateHeadLook(a, 1);
        if (!(Enemy_PickTarget(a, 0xFA) & 0xFF)) {
            Enemy45_GoIdle(a);
            return;
        }
        if (try_probe_turn_to_target(a) == 0 && a->targetDist <= 100.0f) { /* within 100 units: slow to step 3 */
            Enemy45_SetStep(a, 1, 3);
        }
        break;
    }
}
#endif

/* Action 1, step 7 of a type 45 enemy (after an attack): it walks after its target in motion 1, head turned to it,
   for 60 frames (2 seconds), then picks what to do about it (Enemy45_ChooseNextStep). It idles when no target is left
   within
   250 units; after the first 30 frames Enemy45_TryAttack may take over at any frame.
   Runs every frame it is in action 1, step 7 (row 1 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_WalkAfterTargetBriefly(ActorD *a);
#if 0
void Enemy45_WalkAfterTargetBriefly(ActorD *a) {
    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->timer0 = 0x1E;
        a->timer1 = 0x3C;
        Enemy_UpdateChaseGoal(a, 0);
        Enemy45_GoOnWithMotion(a, 1, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Zombie_ResetHeadLook(&a->actor);
        break;
    case 1:
        if (a->timer0 > 0) {
            if (--a->timer0 <= 0) {
                a->timer0 = 0;
            }
        } else if (Enemy45_TryAttack(a) != 0) {
            Zombie_ResetHeadLook(&a->actor);
            return;
        }
        Enemy_UpdateChaseGoal(a, 1);
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF8);
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Zombie_UpdateHeadLook(a, 1);
        if (!(Enemy_PickTarget(a, 0xFA) & 0xFF)) {
            Enemy45_GoIdle(a);
            return;
        }
        if (--a->timer1 <= 0) {
            Enemy45_ChooseNextStep(a);
        }
        break;
    }
}
#endif

/* Action 1, step 8 of a type 45 enemy: it slides back to the place it was saved at (Zombie_CanApproachSavedSpot
   stored the way and the turn) over 20 frames (two thirds of a second), the same part of the way and of the turn
   each frame, walking in motion 1, or motion 2 when it was more than 200 units off. Then it carries on with the
   action, step, piece and timers it had when it was saved. Nothing can hit it meanwhile.
   Runs every frame it is in action 1, step 8 (row 1 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void glide_actor_to_stored_point(ActorD *a);
#if 0
void glide_actor_to_stored_point(ActorD *a) {
    a->visible = 1; /* drawn */
    a->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    a->unkC9E = 1; /* its animation does not move it this frame */
    switch (a->act[2]) {
    case 0: /* piece 0: cut the way (unkCC8) and the turn (unkCD8) to the saved place into 20 equal parts */
        a->act[2]++; /* on to the next piece */
        a->unkCD4 = 20; /* frames left */
        a->unkCC8[0] /= a->unkCD4;
        a->unkCC8[1] /= a->unkCD4;
        a->unkCC8[2] /= a->unkCD4;
        a->unkCD8 /= a->unkCD4;
        if (a->unkCE2 != 0) { /* the far note (unkCE2, set when it was more than 200 away): motion 2, else 1 */
            Enemy45_GoOnWithMotion(a, 2, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        } else {
            Enemy45_GoOnWithMotion(a, 1, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 1: /* piece 1: one part a frame; on the last, land exactly on the saved place and go back to the saved
               action, step, piece and timers (kept at 0xCDA to 0xCE0) */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, a->unkCC8, a->pos);
        a->rot[1] += a->unkCD8;
        if (--a->unkCD4 <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)((SavedTargetThing *)a)->savedPos;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA;
            a->act[1] = a->unkCDB;
            a->act[2] = a->unkCDC;
            a->act[3] = a->unkCDD;
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}
#endif

/* Action 2 of a type 45 enemy, attacking: it is drawn, and runs its current step (jtbl_0071CCB0): 0
   turn_to_target_then_play_motion, 1 Enemy45_AttackFirst, 2 Zombie_PlayHalfTurn, 3 Zombie_PlayShortMotion7, 4
   Enemy45_AttackSecond, 5 one still in assembly. You see it swing at you.
   Runs every frame a type 45 enemy is in action 2 (row 2 of D_0071CC50).
   Name: ours, from what it does; the number is its address (a better one is still to come).
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_step_5E5ED0(ActorD *a);
#if 0
void dispatch_step_5E5ED0(ActorD *a) {
    a->visible = 1; /* drawn */
    jtbl_0071CCB0[a->act[1]](a);
}
#endif

/* Action 2, step 0 of a type 45 enemy: an attack. It starts motion 0xF, or 6 by its random variant (timer0, 0 or 1),
   with its contact on; between frames 6 and 16 of the motion it turns toward its target, at most 0xA00 (about 14
   degrees) a frame. When the motion ends its contact goes off and it walks after the target briefly (action 1,
   step 7).
   Runs every frame it is in action 2, step 0 (row 2 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void turn_to_target_then_play_motion(ActorD *a);
#if 0
void turn_to_target_then_play_motion(ActorD *a) {
    switch (a->act[2]) {
    case 0: /* piece 0: keep the target's heading, contact on, and start the attack motion */
        a->act[2]++; /* on to the next piece */
        a->timer2 = a->unkBF4 + a->rot[1];
        a->contactFlags &= 0xFE; /* contact on: its blow can touch a player */
        if (a->timer0 != 0) { /* its random variant (0 or 1, from Enemy45_SetStepTimers) */
            Enemy45_GoOnWithMotion(a, 6, 0);
        } else {
            Enemy45_GoOnWithMotion(a, 0xF, 0);
        }
        break;
    case 1: /* piece 1: between frames 6 and 16 (0.2 to 0.5 seconds in) turn toward the target */
        if (a->unk1E4 >= 6.0f) { /* unk1E4: the motion's frame */
            if (a->unk1E4 <= 16.0f) {
                /* at most 0xA00 (about 14 degrees) a frame */
                if (Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], 0xA00) != 0) {
                    a->act[2]++; /* on to the next piece */
                }
            } else {
                a->act[2]++; /* on to the next piece */
            }
        }
    case 2: /* piece 2: when the motion ends, contact off and walk after the target briefly (action 1, step 7) */
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->contactFlags |= 1; /* contact off */
            Enemy45_SetStep(a, 1, 7);
        }
        break;
    }
}
#endif

/* Action 2, step 1 of a type 45 enemy: an attack in motion 5, contact on, turning toward its target between frames 6
   and 16 (at most 0xA00, about 14 degrees, a frame); when it ends, contact off and it walks after the target briefly
   (action 1, step 7).
   Runs every frame it is in action 2, step 1 (row 2 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_AttackFirst(ActorD *a);
#if 0
void Enemy45_AttackFirst(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->timer2 = a->unkBF4 + a->rot[1];
        a->contactFlags &= 0xFE;
        Enemy45_GoOnWithMotion(a, 5, 0);
        break;
    case 1:
        if (a->unk1E4 >= 6.0f) {
            if (a->unk1E4 <= 16.0f) {
                if (Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], 0xA00) != 0) {
                    a->act[2]++;
                }
            } else {
                a->act[2]++;
            }
        }
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            Enemy45_SetStep(a, 1, 7);
        }
        break;
    }
}
#endif

/* Action 2, step 4 of a type 45 enemy: an attack in motion 8, contact on, turning toward its target between frames 6
   and 16 (at most 0xA00, about 14 degrees, a frame); when it ends, contact off and it stands and watches (action 1,
   step 2).
   Runs every frame it is in action 2, step 4 (row 2 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_AttackSecond(ActorD *a);
#if 0
void Enemy45_AttackSecond(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->timer2 = a->unkBF4 + a->rot[1];
        a->contactFlags &= 0xFE;
        Enemy45_GoOnWithMotion(a, 8, 0);
        break;
    case 1:
        if (a->unk1E4 >= 6.0f) {
            if (a->unk1E4 <= 16.0f) {
                if (Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], 0xA00) != 0) {
                    a->act[2]++;
                }
            } else {
                a->act[2]++;
            }
        }
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            Enemy45_SetStep(a, 1, 2);
        }
        break;
    }
}
#endif

/* Action 3 of a type 45 enemy, hurt: it sets mark 0x10 of its enemy set's dead byte (while it reacts to a hit) and
   runs its current step (jtbl_0071CCC8): 0 Zombie_TurnAndRecoil, 1 Enemy45_Hurt, 2 Enemy45_HurtSecondSlot.
   Runs every frame a type 45 enemy is in action 3 (row 3 of D_0071CC50).
   Name: ours, from what it does; the number is its address (a better one is still to come).
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_step_5E6640(ActorD *a);
#if 0
void dispatch_step_5E6640(ActorD *a) {
    gEnemySets[a->set].dead |= 0x10;
    jtbl_0071CCC8[a->act[1]](a);
}
#endif

/* Action 3, step 0: a type 45 enemy is hit lightly. Its enemy set's mark 0x10 is cleared at once (its dead byte;
   dispatch_step_5E6640 sets it again every frame of the hit), it turns on whoever hit it and plays its recoil motion
   0xA; then it goes down (action 4, step 0) when it has no health left, goes for its target's partner when it
   notices them, or idles.
   Runs every frame it is in action 3, step 0 (row 3 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAndRecoil(ActorD *a);
#if 0
void Zombie_TurnAndRecoil(ActorD *a) {
    gEnemySets[a->set].dead &= 0xEF;
    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Enemy_SwitchTargetToAttacker(a, a->unkC41); /* unkC41: who hit it */
        Enemy45_GoOnWithMotion(a, 0xA, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            if (a->hp <= 0) {
                Enemy45_SetStep(a, 4, 0);
            } else if (Enemy_TakeNoticedTarget(a, 0x1B) != 0) { /* 0x1B: a test flag */
                Enemy45_ChooseNextStep(a);
            } else {
                Enemy45_GoIdle(a);
            }
        }
        break;
    }
}
#endif

/* Action 3, step 2 of a type 45 enemy: the same as step 1 (Enemy45_Hurt: it turns on whoever hit it, plays a hurt
   motion, then goes down, goes for a target or idles).
   Runs every frame it is in action 3, step 2 (row 3 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_HurtSecondSlot(Thing *t);
#if 0
void Enemy45_HurtSecondSlot(Thing *t) {
    Enemy45_Hurt(t);
}
#endif

/* Action 4 of a type 45 enemy, down: runs its current step (jtbl_0071CCE0): 0, 2, 3 and 4 still in assembly, 1
   Zombie_RunUnhittablePhase (a door walk), 5 Enemy45_StayDownHidden.
   Runs every frame a type 45 enemy is in action 4 (row 4 of D_0071CC50).
   Name: ours, from what it does; the number is its address (a better one is still to come).
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_step_5E68A0(ActorD *a);
#if 0
void dispatch_step_5E68A0(ActorD *a) {
    jtbl_0071CCE0[a->act[1]](a);
}
#endif

/* A type 45 enemy that is down plays its motion until its timer runs out (timer1, 30 a second), then comes back later
   (action 4, step 4) when its enemy set says it respawns (respawn 1), or stays gone (step 5, hidden).
   Runs every frame it is in action 4, step 1 (Zombie_RunUnhittablePhase), piece 4 (row 4 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_DownedWait(ActorD *a);
#if 0
void Zombie_DownedWait(ActorD *a) {
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    if (--a->timer1 <= 0) {
        if (gEnemySets[a->set].respawn == 1) {
            Enemy45_SetStep(a, 4, 4);
        } else {
            Enemy45_SetStep(a, 4, 5);
        }
    }
}
#endif

/* Action 4, step 5 of a type 45 enemy: dead for good (its set does not bring it back), it stays hidden.
   Runs every frame it is in action 4, step 5 (row 4 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_StayDownHidden(ActorF2 *a);
#if 0
void Enemy45_StayDownHidden(ActorF2 *a) {
    a->visible = 0; /* not drawn */
}
#endif

/* Action 5, steps 0 and 1 of a type 45 enemy: hidden and out of play, until something else changes its step: not
   drawn, not put on the floor, nothing can hit it, walls do not stop it (moveFlags 0x1F), players' aim and partners
   skip it, and enemy flag 8 (not known yet).
   Runs every frame it is in action 5, step 0 or 1 (row 5 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_StayHidden(ActorF2 *a);
#if 0
void Enemy45_StayHidden(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->moveFlags = 0x1F;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->noFloor = 1; /* it is not put on the floor */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->enemyFlags |= 8;
}
#endif

/* Action 5, step 2 of a type 45 enemy: it waits hidden until its enemy set is released, then the set's seconds
   (startDelay), and comes in by its set's door (action 7, step 2). Nothing can hit it while it waits. You then see it
   come through the door.
   Runs every frame it is in action 5, step 2 (row 5 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitToComeOutOfDoor(ActorD *a);
#if 0
void Zombie_WaitToComeOutOfDoor(ActorD *a) {
    u8 slot;

    a->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    a->unkBBC.byte[1] = 1; /* noFloor (0xBBD): it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x209; /* enemyFlags: players' aim and partners skip it (0x201); flag 8 (not known yet) */
    switch (a->act[2]) {
    case 0: /* piece 0: hidden; the door it will come out of is its set's door (place, byte 0x24) */
        a->act[2]++; /* on to the next piece */
        a->unkBB8.byte[3] = 0; /* the byte at 0xBBB (not known yet) */
        a->visible = 0; /* not drawn */
        slot = a->set;
        gEnemySets[slot].unk23[1] = gEnemySets[slot].unk43[0]; /* set byte 0x24 (its door) from byte 0x43 */
        Enemy45_GoOnWithMotion(a, 0, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1: /* piece 1: when its set is released, wait the set's seconds (startDelay x 30 frames) */
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            slot = a->set;
            a->timer1 = (s16)gEnemySets[slot].startDelay * 0x1E;
            Enemy_ClearHiddenStep(a, 1, slot); /* no longer hidden: tell the others */
        }
        break;
    case 2: /* piece 2: when the wait is over, come in by the door (action 7, step 2) */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer1 <= 0) {
            a->act[0] = ZOMBIE_ACT_USE_DOOR;
            a->act[1] = 2;
            a->act[2] = 0;
            a->act[3] = 0;
        }
        break;
    }
}
#endif

/* Action 5, step 3 of a type 45 enemy: hidden until its enemy set is released and the set's seconds (startDelay) are
   over; then it is shown in motion 0xD, sets its byte at 0x54F from frame 400 of the motion (what that byte does is
   not known yet), and when the motion ends it idles (action 1, step 0).
   Runs every frame it is in action 5, step 3 (row 5 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitThenAppearB(ActorD *a);
#if 0
void Zombie_WaitThenAppearB(ActorD *a) {
    u8 slot;

    a->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    a->unkBBC.byte[1] = 1; /* noFloor (0xBBD): it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x209; /* enemyFlags: players' aim and partners skip it (0x201); flag 8 (not known yet) */
    switch (a->act[2]) {
    case 0: /* piece 0: hidden until its set is released, then wait the set's seconds (startDelay x 30 frames) */
        a->visible = 0; /* not drawn */
        a->unk54F = 0; /* the byte at 0x54F (not known yet) */
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            slot = a->set;
            a->timer1 = (s16)gEnemySets[slot].startDelay * 0x1E;
            Enemy_ClearHiddenStep(a, 1, slot); /* no longer hidden: tell the others */
        }
        break;
    case 1: /* piece 1: when the wait is over, show it in motion 0xD */
        if (--a->timer1 <= 0) {
            a->act[2]++; /* on to the next piece */
            a->visible = 1; /* drawn */
            a->timer0 = 0;
            Enemy45_GoOnWithMotion(a, 0xD, 0);
            break;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Enemy45_SetStep(a, 1, 0);
            break;
        }
        if (!(a->unk1E4 < 400.0f)) { /* from frame 400 of the motion (13 seconds in) */
            a->unk54F = 1;
        }
        break;
    }
}
#endif

/* Action 7 of a type 45 enemy, at a door: runs its current step (jtbl_0071CD10): 0 dispatch_step_5E77B0 (its door
   walk), 1 and 2 still in assembly, 3 Enemy45_ComeOutOfDoor.
   Runs every frame a type 45 enemy is in action 7 (row 7 of D_0071CC50).
   Name: ours, from what it does; the number is its address (a better one is still to come).
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_step_5E7790(ActorD *a);
#if 0
void dispatch_step_5E7790(ActorD *a) {
    jtbl_0071CD10[a->act[1]](a);
}
#endif

/* Action 7, step 0 of a type 45 enemy, its door walk: runs its current piece (the 13 in jtbl_0071CE20, listed in
   type_45_steps_f2.c: turn to the door, open it, wait for it, walk through). You see it go to a door and through it.
   Runs every frame it is in action 7, step 0 (row 7 of D_0071CC50).
   Name: ours, from what it does; the number is its address (a better one is still to come).
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_step_5E77B0(ActorD *a);
#if 0
void dispatch_step_5E77B0(ActorD *a) {
    jtbl_0071CE20[a->act[2]](a);
}
#endif

/* Starts a type 45 enemy's door walk: it is drawn, starts walking (motion 1), and its animation does not move it
   this frame; then the next piece (Enemy45_TurnToDoor).
   Runs once, as piece 0 of action 4, step 1 or action 7, step 0 (rows 4 and 7 of D_0071CC50).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void advance_substep_and_start_tracks(ActorD *a);
#if 0
void advance_substep_and_start_tracks(ActorD *a) {
    a->act[2]++; /* on to the next piece */
    a->visible = 1; /* drawn */
    a->unkC9E = 1; /* its animation does not move it this frame */
    Enemy45_GoOnWithMotion(a, 1, 0);
    Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
}
#endif

/* A type 45 enemy walks to its spot in front of a door (standPos), 5 units a frame, out of reach (nothing can hit
   it, players' aim and partners skip it); when its motion ends it goes to piece 9 (func_005E7E20) to stand there.
   Runs every frame it is in piece 12 of its door walk: action 4, step 1, or action 7, step 0 (rows 4 and 7 of
   D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_WalkToDoor(ActorD *a);
#if 0
void Enemy45_WalkToDoor(ActorD *a) {
    a->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    a->unkC9E = 1; /* its animation does not move it this frame */
    a->unkCB0 |= 0x201; /* enemyFlags: players' aim and partners skip it */
    if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
        a->act[2] = 9; /* piece 9, func_005E7E20: stand at the door again */
    }
    /* step 5 units a frame (D_0071CD50: 5 forward) toward its spot in front of the door, stopping within 5 */
    move_actor_by_rotated_offset(&a->actor, 5.0f, a->standPos, D_0071CD50);
}
#endif

/* Action 7, step 3 of a type 45 enemy: it comes out of its set's door (byte 0x24 of its enemy set): it is shown at
   the door's standing place facing in, the door opens (Char_StartDoorOrPose), and it walks in motion 1 for 40 frames
   (1.3 seconds), then idles. Nothing can hit it as it comes in. You see it come through the door.
   Runs every frame it is in action 7, step 3 (row 7 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_ComeOutOfDoor(ActorD *a);
#if 0
void Enemy45_ComeOutOfDoor(ActorD *a) {
    a->moveFlags = 0xF; /* walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x200; /* enemyFlags: partners ignore it */
    a->unkBBC.byte[1] = 0; /* noFloor (0xBBD) off: it is put on the floor */
    switch (a->act[2]) {
    case 0: /* piece 0: shown at the door's standing place, facing in; the door opens; walk for 40 frames */
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        /* door numbers 0x10 and up are doors to other rooms; less 0x10, the door's number in that list */
        Char_StartDoorOrPose(
            2, (gEnemySets[a->set].unk23[1] - 0x10) & 0xFF, a);
        a->rot[1] = a->standHeading;
        *(Vec3 *)a->pos = *(Vec3 *)a->standPos;
        a->timer1 = 0x28;
        Enemy45_GoOnWithMotion(a, 1, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer1 <= 0) {
            Enemy45_SetStep(a, 1, 0);
        }
        break;
    }
}
#endif

/* Action 10 of a type 45 enemy, coming back into the room: runs its current step (jtbl_0071CD20): 0
   Zombie_ReturnThroughDoor, 1 Enemy45_ReturnWalking, 2 Zombie_AppearAndRoute.
   Runs every frame a type 45 enemy is in action 10 (row 10 of D_0071CC50).
   Name: ours, from what it does; the number is its address (a better one is still to come).
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_step_5E8AB0(ActorD *a);
#if 0
void dispatch_step_5E8AB0(ActorD *a) {
    jtbl_0071CD20[a->act[1]](a);
}
#endif

/* Action 10, step 0 of a type 45 enemy coming back: hidden, it takes its set's door to come in by (byte 0x43 into
   byte 0x24), sets its route point to the route node it stands in, tells the other players (event 0x1E) and goes on
   at once to come in by that door (action 7, step 2). Nothing can hit it.
   Runs once, in action 10, step 0 (row 10 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ReturnThroughDoor(ActorD *a);
#if 0
void Zombie_ReturnThroughDoor(ActorD *a) {
    a->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    a->unkBBC.byte[1] = 1; /* noFloor (0xBBD): it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x209; /* enemyFlags: players' aim and partners skip it (0x201); flag 8 (not known yet) */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkBB8.byte[3] = 0; /* the byte at 0xBBB (not known yet) */
        a->visible = 0; /* not drawn */
        gEnemySets[a->set].unk23[1] = gEnemySets[a->set].unk43[0]; /* its door (set byte 0x24) from byte 0x43 */
        Enemy45_GoOnWithMotion(a, 0, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        a->unkC48 = 0; /* its hidden-step byte: 0, not hidden */
        /* its route point: the route node it stands in */
        Nav_GetNodePos((u8 *)a->unkC60, flGetHierarchySI(a->pos, -1));
        Enemy_SendChangedMessage(a, 0x1E); /* (online) tell the others (event 0x1E: a new route point) */
        Enemy_SetFullColour(a);
        a->act[0] = ZOMBIE_ACT_USE_DOOR;
        a->act[1] = 2;
        a->act[2] = 0;
        a->act[3] = 0;
        break;
    }
}
#endif

/* Picks a type 45 enemy's next wander step, keeping the old action and step: three times in four it walks its route
   (action 1, step 1), else it idles (step 0); when its byte at 0xBB2 is set, one time in four it takes step 5 (still
   in assembly) first. The other players are told. On another player's machine it always idles. (The name is older
   than this reading: it does not always idle.)
   Called by Enemy45_HurryAfterTarget, Enemy45_Hurt, Enemy45_Idle and 7 others, when a step is over.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_GoIdle(ActorD *a);
#if 0
void Enemy45_GoIdle(ActorD *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[2] = 0;
    a->act[3] = 0;
    if (Enemy_IsRunByThisMachine() == 0) {
        a->act[0] = ZOMBIE_ACT_MOVE;
        a->act[1] = 0;
        Enemy45_SetStepTimers(a);
        return;
    }
    /* the next step (kept in unkBB8's first byte): step 5 one time in four when byte 0xBB2 allows it, else step 1
       (walk its route) three times in four, else step 0 (idle) */
    if (a->unkBB2 != 0 && !(random_number(1) & 3)) {
        a->unkBB8.byte[0] = 5;
    } else if (random_number(1) & 3) {
        a->unkBB8.byte[0] = 1;
    } else {
        a->unkBB8.byte[0] = 0;
    }
    a->act[0] = ZOMBIE_ACT_MOVE;
    a->act[1] = a->unkBB8.byte[0];
    Enemy45_SetStepTimers(a);
    a->unkC54 = 1; /* (online) tell the other players' machines */
}
#endif

/* Sets the waits of the step a type 45 enemy is starting: walking its route, 2 to 5 seconds (60 to 150 frames);
   standing and watching, 1 or 2 seconds; turning to a door (step 6), the heading to turn to (from 0x9A); its first
   attack (action 2, step 0), a random variant, 0 or 1, that picks its attack motion. Any other step gets none.
   Called by Enemy45_GoIdle, Enemy45_GoWatchTarget and Enemy45_SetStep.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_SetStepTimers(ActorD *a);
#if 0
void Enemy45_SetStepTimers(ActorD *a) {
    a->timer1 = 0;
    a->timer0 = 0;
    switch (a->act[0]) {
    case ZOMBIE_ACT_MOVE:
        switch (a->act[1]) {
        case 1: /* walk its route: 2 to 5 seconds (60 to 150 frames) */
            a->timer1 = (random_number(1) & 3) * 0x1E + 0x3C;
            break;
        case 2: /* stand and watch: 1 or 2 seconds */
            a->timer1 = (random_number(1) & 1) * 0x1E + 0x1E;
            break;
        case 6: /* turn to a door: the heading to turn to, kept at 0x9A by try_probe_turn_to_target */
            a->timer0 = a->unk9A;
            break;
        }
        break;
    case ZOMBIE_ACT_RUN_GRAB:
        switch (a->act[1]) {
        case 0: /* its first attack: which of two motions (0 or 1) */
            a->timer0 = random_number(1) & 1;
            break;
        }
        break;
    case 3:
    case ZOMBIE_ACT_DOWNED:
    case ZOMBIE_ACT_WAIT_TO_APPEAR:
        break;
    }
}
#endif

/* A type 45 enemy is hit: it starts its hurt action (action 3) at step 0 (Zombie_TurnAndRecoil, a recoil) for a light
   hit (hitStrength 0), or step 1 (Enemy45_Hurt) for a harder one. Always returns 0.
   Called by the code at address 0x5E9250 (still in assembly), which answers a hit on it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy45_StartHurt(Thing *t);
#if 0
s32 Enemy45_StartHurt(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->hitStrength) {
    case 0:
        t->act[1] = 0;
        break;
    case 1:
    case 2:
        t->act[1] = 1;
        break;
    }
    return 0;
}
#endif

/* Sends a type 45 enemy through door `x` into another room: its set moves on along its route list, the other
   players are told (message 0x23) where it comes out, with one of eight offsets at random, and it goes hidden
   (action 5, step 1) until it comes in there. It also reads the point of route node `node` into pos, which nothing
   uses afterwards.
   Called by Enemy45_LeaveByDoor.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_MoveThroughDoor(ActorD *a, s8 node, s32 x);
#if 0
void Enemy45_MoveThroughDoor(ActorD *a, s8 node, s32 x) {
    Vec3 pos;
    s32 seq;

    seq = EnemySet_FindRouteList(&gEnemySets[a->set]);
    if (seq != 0) {
        EnemySet_AdvanceRouteCursor(&gEnemySets[a->set], seq);
    }
    Enemy_PickRoutePoint(&pos, node, a->room); /* read into pos, which nothing uses afterwards */
    EnemySet_MoveThroughLinkAndTell(a, x, 0x23, random_number(1) & 7); /* 0x23: the message for a move by door */
    Enemy45_SetStep(a, 5, 1);
}
#endif

/* 1 when a type 45 enemy is in its light-hit reaction (action 3, step 0) and the new hit is harder than light
   (hitStrength 1 or 2); else 0.
   Called by the code that answers a hit on it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy45_IsStrongerHit(ActorD *a) {
    switch (a->act[0]) {
    case 3:
        break;
    default:
        return 0;
    }
    if (a->act[1] == 1 || a->act[1] != 0) {
        return 0;
    }
    return a->hitStrength > 0;
}

/* 1 when the enemy has no health left and its enemy set says it comes back (respawn 1): it will fade out and come
   back at a respawn point instead of lying where it fell.
   Called by three type 45 functions still in assembly (at addresses 0x5E6D50, 0x5E7090 and 0x5E9250).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zombie_IsDeadToRespawnF2(ActorF2 *a);
#if 0
s32 Zombie_IsDeadToRespawnF2(ActorF2 *a) {
    if (a->hp > 0) {
        return 0;
    }
    return gEnemySets[a->set].respawn == 1;
}
#endif

/* Whether a type 45 enemy can slide back to the place it was saved at: only when its saved action is moving about
   (action 1) at step 0 to 5. Then it works out the way and the turn to the saved place for
   glide_actor_to_stored_point and notes whether it is more than 200 units off. Returns 1 when it is more than 100
   and less than 500 units away, else 0.
   Row 45 of gEnemyPoseChecks, which Enemy_CanSlideToSavedPose runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zombie_CanApproachSavedSpot(ActorD *a);
#if 0
s32 Zombie_CanApproachSavedSpot(ActorD *a) {
    f32 dist;
    s32 ret = 0;

    if (a->unkCDA == 1) { /* the saved action (unkCDA) is 1, moving about, at step 0 to 5 (unkCDB) */
        switch (a->unkCDB) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    /* the way to the saved place (unkCBC) into unkCC8, its length, and the turn to the saved
                       heading (unkCD6) into unkCD8, for glide_actor_to_stored_point */
                    Vec3_Sub(a->unkCC8, (f32 *)&a->unkCBC, a->pos);
                    dist = flvecCalcLength(a->unkCC8);
                    a->unkCD8 = a->unkCD6 - a->rot[1];
                    if (!(dist < 500.0f)) {
                        return 0;
                    }
                    if (dist <= 100.0f) {
                        return 0;
                    }
                    if (dist <= 200.0f) { /* the far note (unkCE2): 1 when more than 200 units away */
                        a->unkCE2 = 0;
                    } else {
                        a->unkCE2 = 1;
                    }
                    ret = 1;
                    break;
                }
    }
    return ret;
}
#endif

/* Starts a type 45 enemy sliding back to the place it was saved at (action 1, step 8, glide_actor_to_stored_point).
   Row 45 of gEnemySlideStarts, which Enemy_StartSlideToSavedPose runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_StartSlideToSavedPlace(ActorF2 *a);
#if 0
void Enemy45_StartSlideToSavedPlace(ActorF2 *a) {
    a->act[0] = ZOMBIE_ACT_MOVE;
    a->act[1] = 8;
    a->act[2] = 0;
}
#endif

/* Turns a type 45 enemy's head: when `track` is set and its target is under 2000 units away and less than 0x6000
   (135 degrees) to either side of its front, the head turns toward the target; otherwise it turns back to the front.
   You see it watch you as it walks.
   Called by Enemy45_HurryAfterTarget, Enemy45_StandAndWatch, Enemy45_WalkAfterTarget and
   Enemy45_WalkAfterTargetBriefly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_UpdateHeadLook(ActorD *a, s32 track);
#if 0
void Zombie_UpdateHeadLook(ActorD *a, s32 track) {
    s16 v[3];
    ActorD *target = a->target;
    s32 ok;

    /* look at the target only while asked to, with a target under 2000 units away (unkBEC) and less than 0x6000
       (135 degrees) to either side of its front (unkBF4: the target's heading from its front) */
    if (track != 0) {
        if (target == NULL || !(a->targetDist < 2000.0f) || !(a->unkBF4 < 0x6000) || !(a->unkBF4 >= -0x5FFF)) {
            a->unkD40 = 0; /* start the head turn afresh */
            ok = 0;
        } else {
            ok = 1;
        }
    } else {
        ok = 0;
    }
    /* the head's three angles to turn to (unkD52, unkD54, unkD56) and a limit of 0x1200 (about 25 degrees) in
       unkD4C: the side angle is the target's heading when looking, else 0, straight ahead */
    if (ok != 0) {
        a->unkD52 = 0x1200;
        a->unkD4C = 0x1200;
        a->unkD54 = a->unkBF4;
        a->unkD56 = 0;
    } else {
        a->unkD52 = 0x1200;
        a->unkD4C = 0x1200;
        a->unkD54 = 0;
        a->unkD56 = 0;
        a->unkD40 = 0;
    }
    if (a->unkD40 == 0) { /* a fresh turn: its speed (unkD44) is 8, and the turn is on (unkD40) */
        a->unkD44 = 8;
        a->unkD40 = 1;
    }
    v[0] = a->unkD52;
    v[1] = a->unkD54;
    v[2] = a->unkD56;
    Zombie_EaseHeadLook(a, v); /* turn the head bones toward those angles (still in assembly) */
}
#endif

/* When a type 45 enemy's target (with status 0x800, not known yet) is within 150 units, it looks 120 units ahead
   toward it for a door (Coll_DoorLockAhead); when one in lock state 2 is there it turns to face the door (action 1,
   step 6, the heading kept at 0x9A) and
   returns 1; else 0.
   Called by Enemy45_HurryAfterTarget and Enemy45_WalkAfterTarget.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 try_probe_turn_to_target(ActorD *a);
#if 0
s32 try_probe_turn_to_target(ActorD *a) {
    f32 hit[3];
    f32 normal[3];
    f32 probe[3];
    ActorD *t = a->target;
    Vec3 origin = {0.0f, 0.0f, 0.0f};

    if (t != NULL) {
        /* a target with status 0x800 (not known yet) within 150 units */
        if ((t->unkBB8.word & 0x800) && a->targetDist <= 150.0f) {
            /* look 120 units ahead, 110 up, toward the target */
            probe[0] = 0.0f;
            probe[1] = 110.0f;
            probe[2] = 120.0f;
            if (Coll_DoorLockAhead(a, probe, Geom_HeadingTo(a->pos, t->pos),
                                                                              hit, normal) == 2) { /* lock state 2 */
                a->unk9A = Geom_HeadingTo(normal, (f32 *)&origin); /* the heading to face the door */
                Enemy45_SetStep(a, 1, 6);
                return 1;
            }
        }
    }
    return 0;
}
#endif

/* Clears a type 45 enemy's countdown kept at 0xD58 (what it times is not known yet).
   Called by its set-up (Enemy45_Start, still in assembly).
   Games: File 2 only.
   Versions: Japanese. */
void func_005EA0B0(ActorF2 *a);
#if 0
void func_005EA0B0(ActorF2 *a) {
    *(s16 *)&a->unkD54[1] = 0;
}
#endif

/* Counts a type 45 enemy's countdown kept at 0xD58 down by 1 a frame, to 0 (what it times is not known yet).
   Called each frame by its update (Enemy45_Update, still in assembly).
   Games: File 2 only.
   Versions: Japanese. */
void func_005EA0C0(Thing *t);
#if 0
void func_005EA0C0(Thing *t) {
    /* Code note: the first read goes through a plain number address, so the original rebuilds exactly. */
    s16 n = *(s16 *)((s32)t + 0xD58);

    if (n > 0) {
        FIELD(t, s16, 0xD58) = n - 1;
    }
}
#endif

/* Action 1 for a File 2 kind 7 zombie (one that keeps near its home spot): runs its current step, then keeps it
   off the floor this frame (noFloor, File 2's byte 0xBBD; File 1 keeps it at 0xBA5). The code does not say why.
   Runs every frame it is in action 1.
   Steps: the 38 in gZombieMoveSteps (step_tables_f2.c, numbered there).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_MoveKind7(Thing *t);
#if 0
void Zombie_MoveKind7(Thing *t) {
    gZombieMoveSteps[t->act[1]](t);
    t->noFloor = 1; /* it is not put on the floor */
}
#endif

/* Action 1, step 7: empty in File 2, which has no slope chase (File 1 uses step 7 for chasing up a slope).
   Runs every frame it is in action 1 (Zombie_Move), step 7.
   Games: File 2 only.
   Versions: Japanese. */
void func_006762D0(void);
#if 0
void func_006762D0(void) {
}
#endif

/* Action 1, step 8: empty in File 2, which has no slope chase (File 1 uses step 8 for chasing down a slope).
   Runs every frame it is in action 1 (Zombie_Move), step 8.
   Games: File 2 only.
   Versions: Japanese. */
void func_006762E0(void);
#if 0
void func_006762E0(void) {
}
#endif

/* Action 1, step 10, patrolling: the zombie walks the route its enemy set gives it, point to point, until it has a
   target; runs its current piece (gZombiePatrolPieces): 0 Zombie_PatrolStart, 1 Zombie_PatrolSetOff, 2
   Zombie_PatrolLoop, 3 Zombie_PatrolFinish.
   Runs every frame it is in action 1 (Zombie_Move), step 10.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_Patrol(Thing *t);
#if 0
void Zombie_Patrol(Thing *t) {
    gZombiePatrolPieces[t->act[2]](t);
}
#endif

/* Action 1, step 15: empty in File 2, which has no uphill walk to a point (File 1 uses step 15 for it).
   Runs every frame it is in action 1 (Zombie_Move), step 15.
   Games: File 2 only.
   Versions: Japanese. */
void func_00677170(void);
#if 0
void func_00677170(void) {
}
#endif

/* Action 1, step 16: empty in File 2, which has no downhill walk to a point (File 1 uses step 16 for it).
   Runs every frame it is in action 1 (Zombie_Move), step 16.
   Games: File 2 only.
   Versions: Japanese. */
void func_00677180(void);
#if 0
void func_00677180(void) {
}
#endif

/* Action 1, step 19: the zombie walks straight at its target, but only within a circle round its home spot
   (Zombie_ChaseInHomeCircle); runs its current piece (gZombieChaseNearHomePieces): 0 Zombie_ChaseDirectStart, 1
   Zombie_ChaseDirectLoop, 2 Zombie_ChaseInHomeCircle.
   Runs every frame it is in action 1 (Zombie_Move), step 19.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChaseNearHome(Thing *t);
#if 0
void Zombie_ChaseNearHome(Thing *t) {
    gZombieChaseNearHomePieces[t->act[2]](t);
}
#endif

/* Action 2, step 1, the zombie's second kind of hold: it holds a player and bites. It is carried along with the
   player (moveFlags 0x2C) and carries enemy flag 0x2000 (not known yet). When the player breaks free (leaves the
   being-held motion 0xB0) during pieces 2 to 5, it lets go and picks another move; else it runs its current piece
   (gZombieSecondGrabPieces): 0 Zombie_SecondGrabStart, 1 Zombie_SecondGrabConnect, 2 Zombie_SecondGrabPullIn, 3
   Zombie_SecondGrabHold, 4 Zombie_NextPhaseMotion29, 5 Zombie_SecondGrabHoldB, 6 Zombie_SecondGrabRelease, 7
   Zombie_StayBesideTargetB.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SecondGrab(Thing *t);
#if 0
void Zombie_SecondGrab(Thing *t) {
    DrawObjFull *target = t->target;

    t->moveFlags = 0x2C; /* it is carried along with the player it holds (0x20), nothing hits it, its motion moves it */
    t->enemyFlags |= 0x2000; /* enemy flag 0x2000 while it holds someone (not known yet) */
    /* the player broke free (no longer in their being-held motion, 0xB0) during the hold: let go */
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 6) {
        Enemy_StartAction1ByOnline(t);
        t->enemyFlags &= ~0x2000;
    } else {
        gZombieSecondGrabPieces[t->act[2]](t);
    }
}
#endif

/* Shows the blood of a bite: the contact effect (effect 0) 10 units in front of the zombie's head bone (bone 0x15,
   or 0xE in its second form), turned to face back at the zombie. You see blood as it bites.
   Called by Zombie_FadeOutAfterMotions, Zombie_GrabABite, Zombie_GrabBBite and 3 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ShowBiteEffect(Thing *t);
#if 0
void Zombie_ShowBiteEffect(Thing *t) {
    f32 pos[3];
    f32 rotated[3];
    f32 fwd[3];
    s16 euler[3];
    Mat44 m;
    s32 flip;
    u8 node;
    s16 yaw;

    flip = t->unkB9B & 1; /* its second form (bit 0 of byte 0xB9B) */
    node = flip != 0 ? 0xE : 0x15; /* its head bone: 0x15, or 0xE in its second form */
    /* the bone's place in the world: from the model's list of bone matrices (at 0x820 in the model) */
    m = **(Mat44 **)((node << 2) + (s32)(u8 *)t->model + 0x820);
    pos[0] = m.m[3][0];
    pos[1] = m.m[3][1];
    pos[2] = m.m[3][2];
    fwd[2] = 10.0f;
    fwd[0] = 0.0f;
    fwd[1] = 0.0f;
    Actor_RotateVector(t, fwd, rotated, flip);
    pos[0] += rotated[0];
    pos[1] += rotated[1];
    pos[2] += rotated[2];
    euler[0] = 0;
    yaw = t->rot[1] - 0x8000;
    euler[2] = 0;
    euler[1] = yaw;
    Effect_StartContactEffect0(pos, euler);
}
#endif

/* Action 2, step 2, the zombie's third kind of hold, carried along with the player it holds (moveFlags 0x2C) and
   carrying enemy flag 0x2000 (not known yet). When the player breaks free (leaves the being-held motion 0xB0) during
   pieces 2 to 4, it lets go and lies down (action 1, step 28, Zombie_LieAfterGrab); else it runs its current piece
   (gZombieThirdGrabPieces): 0 Zombie_ThirdGrabStart, 1 Zombie_ThirdGrabConnect, 2 Zombie_NextPhaseMotion25, 3
   Zombie_WaitWhileHolding, 4 and 5 Zombie_ThirdGrabRelease.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ThirdGrab(Thing *t);
#if 0
void Zombie_ThirdGrab(Thing *t) {
    DrawObjFull *target = t->target;

    t->moveFlags = 0x2C; /* it is carried along with the player it holds (0x20), nothing hits it, its motion moves it */
    t->enemyFlags |= 0x2000; /* enemy flag 0x2000 while it holds someone (not known yet) */
    /* the player broke free (no longer in their being-held motion, 0xB0) during the hold: let go and lie down */
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        Enemy_EnterAction(t, 1, 0x1C);
        t->enemyFlags &= ~0x2000;
    } else {
        gZombieThirdGrabPieces[t->act[2]](t);
    }
}
#endif

/* Action 2, step 4: empty in File 2, which has no lunge (File 1 uses step 4 for it, Zombie_Lunge).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_NoLungeStep(void);
#if 0
void Zombie_NoLungeStep(void) {
}
#endif

/* Action 2, step 7, File 2's hop to its set's place (File 1's Zombie_HopToSetPlace): walls do not stop it, nothing
   hits it, its motion moves it (moveFlags 0xD), its animation does not move it on its own, and it holds no one
   (enemy flag 0x2000 off); then its current piece (jtbl_00726B58): 0 Zombie_HopToSetPlaceStart, 1
   Zombie_HopToSetPlaceLoop, 2 Zombie_HoldSetOffsetF2. You see it jump across to its spot.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 7.
   Games: File 2 only.
   Versions: Japanese. */
void func_0067B130(Thing *t);
#if 0
void func_0067B130(Thing *t) {
    t->moveFlags = 0xD; /* walls do not stop it, nothing hits it, its motion moves it */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->enemyFlags &= ~0x2000; /* no longer holding anyone */
    jtbl_00726B58[t->act[2]](t);
}
#endif

/* Action 2, step 9, turning round to attack: runs its current piece (gZombieTurnAttackPieces): 0
   Zombie_TurnAttackStart, 1 Zombie_TurnAttackHalfTurn, 2 Zombie_TurnAttackSettle, 3 Zombie_TurnAttackFace, 4
   Zombie_TurnAttackEnd. You see it swing round and strike at you.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 9.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAttack(Thing *t);
#if 0
void Zombie_TurnAttack(Thing *t) {
    gZombieTurnAttackPieces[t->act[2]](t);
}
#endif

/* Action 4, down or getting up: runs its current step (the 13 in gZombieDownSteps, substeps_f2.c: lying, the ways of
   getting up, shrinking away, fading out and coming back). You see it on the floor, then rising, or fading away.
   Runs every frame it is in action 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_Downed(Thing *t);
#if 0
void Zombie_Downed(Thing *t) {
    gZombieDownSteps[t->act[1]](t);
}
#endif

/* For the action 5 steps File 2 leaves empty in its table: ends the action at once (Enemy_EndAction), so a zombie
   set up with one of them just starts moving about.
   Runs in action 5 (Zombie_WaitToAppear), steps 31 and 42 to 49.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_EndActionStep(Thing *t);
#if 0
void Zombie_EndActionStep(Thing *t) {
    Enemy_EndAction(t);
}
#endif

/* Action 5, step 15: empty in File 2 (File 1 uses step 15 for a zombie coming out of a door).
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 15.
   Games: File 2 only.
   Versions: Japanese. */
void func_0067FE80(void);
#if 0
void func_0067FE80(void) {
}
#endif

/* Action 5, step 16: empty in File 2 (File 1 uses step 16 for a hidden zombie going back to where it stands).
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 16.
   Games: File 2 only.
   Versions: Japanese. */
void func_0067FE90(void);
#if 0
void func_0067FE90(void) {
}
#endif

/* Action 7, step 1, opening a door: its motion moves it by the motion's own distance (moveFlags 8), so it lines up
   with the door; then its current piece (gZombieOpenDoorPieces): 0 Zombie_OpenDoorStart, 1 Zombie_TurnToDoorFacing, 2
   Zombie_OpenDoorWait, 3 Zombie_OpenDoorLeave. You see it push a door open.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_OpenDoor(Thing *t);
#if 0
void Zombie_OpenDoor(Thing *t) {
    t->moveFlags = 8; /* its motion moves it by the motion's own distance, so it lines up with the door */
    gZombieOpenDoorPieces[t->act[2]](t);
}
#endif

/* Action 7, step 4, coming in by a door: while it comes in, walls do not stop it, it keeps to its floor, nothing hits
   it, its motion moves it (moveFlags 0xF), and players' aim and partners skip it; then its current piece (the 13 in
   gZombieComeInByDoorPieces, substeps_f2.c). You see a zombie come through a door into your room.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ComeInByDoor(Thing *t);
#if 0
void Zombie_ComeInByDoor(Thing *t) {
    t->moveFlags = 0xF; /* walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieComeInByDoorPieces[t->act[2]](t);
}
#endif

/* Action 7, step 5, walking out of a doorway into the room, with the same protection as Zombie_ComeInByDoor; then
   its current piece (jtbl_249DE8: Zombie_AppearAtDoorStart, Zombie_AppearAtDoorWait).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WalkOutOfDoor(Thing *t);
#if 0
void Zombie_WalkOutOfDoor(Thing *t) {
    t->moveFlags = 0xF; /* walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    jtbl_249DE8[t->act[2]](t); /* its pieces: Zombie_AppearAtDoorStart, then Zombie_AppearAtDoorWait */
}
#endif

/* Action 10, coming back into the room: runs its current step (gZombieReenterSteps): 0 Zombie_ReturnToRoomStart, 1
   Zombie_EntranceWait, 2 Zombie_EntranceGetUp, 3 Zombie_ReturnWalking, 4 Zombie_ReturnSlowWalk. You see a zombie that
   left come back in.
   Runs every frame it is in action 10.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ReturnToRoom(Thing *t);
#if 0
void Zombie_ReturnToRoom(Thing *t) {
    gZombieReenterSteps[t->act[1]](t);
}
#endif
