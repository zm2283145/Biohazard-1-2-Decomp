/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_steps.c */
/* The alpha hunter, MA-124 (enemy type 22), both games: steps of its move, turn, hurt and down actions (idling, the
   end of a turn, recoil, getting up, being knocked down) and the choice of the hurt and down steps. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "alpha_hunter.h"
extern EnemySet gEnemySets[];
extern u8 gEnemySetTimer[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
s16 Enemy_RandomWaitFrames(void);
#ifdef VERSION_F2
#define AlphaHunter_ChangeMotion \
    AlphaHunter_ChangeMotionF2
#endif
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void activate_actor_animation_track_banks(Thing *t);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void AlphaHunter_TurnTowardPoint(Thing *t, void *pos, s32 limit);
void Thing_TurnBy(Thing *t, s32 a, s32 limit);

/* Step 10 of action 1: starts motion 0x18, then runs the actor's idle animation, its delayed reaction to a target
   and its effect timer.
   Both games. */
void AlphaHunter_WaitAndWatch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = Enemy_RandomWaitFrames();
        AlphaHunter_ChangeMotion(t, 0x18);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        AlphaHunter_IdleWatchForTarget(t);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->pickup);
        break;
    }
}

/* Starts motion 2 while keeping the actor's chase goal on its target, and keeps it up each frame.
   File 1 only. */
void AlphaHunter_RunAfterTarget(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Enemy_UpdateChaseGoal(t, 0);
        AlphaHunter_ChangeMotion(t, 2);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        Enemy_UpdateChaseGoal(t, 1);
        AlphaHunter_TurnTowardPoint(t, t->unkC44, 0x200);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->pickup);
        break;
    }
}

/* Step 9 of action 1: plays motion 6, then chooses its next action when the motion ends.
   Both games. */
void AlphaHunter_PlayMotion6ThenChoose(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        AlphaHunter_ChangeMotion(t, 6);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            AlphaHunter_ChooseNextAction(t);
        }
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->pickup);
        break;
    }
}

/* Starts motion 0x14, turns the actor toward its target for the first 128 frames of it, then chooses its next move
   when the animation ends.
   File 1 only. */
void AlphaHunter_TurnAroundStep2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        AlphaHunter_ChangeMotion(t, 0x14);
        break;
    case 1:
        if (t->layers[0].frame <= 128.0f) {
            Thing_TurnBy(t, t->targetAngle, 0x200);
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_steps_f2.c. */
/* Action 3 (hurt), the step after the stagger: plays the recoil motion 0xA or 0xB that AlphaHunter_StaggerFromHit
   picked, then goes to action 4 if dead and back to chasing its target if not.
   File 1 only. */
void AlphaHunter_RecoilThenRecoverOrDie(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        AlphaHunter_ChangeMotion(
            t, t->timer2 == 1 ? 0xA : 0xB);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp <= 0) {
                AlphaHunter_ChangeAction(t, 4, 0);
            } else {
                AlphaHunter_StartChase(t);
            }
        }
        break;
    }
}

/* Plays motions 0xF and 0x10 (the second replaces the first at once) with the counters cleared, then returns the
   actor to action 1, step 0.
   File 1 only. */
void AlphaHunter_GetUpPosture2(Thing *t) {
    t->enemyFlags |= 1;
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 2;
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        AlphaHunter_ChangeMotion(t, 0xF);
        AlphaHunter_ChangeMotion(t, 0x10);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->posture = 0;
            AlphaHunter_ChangeAction(t, 1, 0);
        }
        break;
    }
}

/* The same with motions 0xE and 0x11, with posture 1 instead of 2.
   File 1 only. */
void AlphaHunter_GetUpPosture1(Thing *t) {
    t->enemyFlags |= 1;
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        AlphaHunter_ChangeMotion(t, 0xE);
        AlphaHunter_ChangeMotion(t, 0x11);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->posture = 0;
            AlphaHunter_ChangeAction(t, 1, 0);
        }
        break;
    }
}

/* Starts motion 0x1D, then goes to action 4: step 4 when a flag byte of its enemy set is 1, else step 2.
   File 1 only. */
void AlphaHunter_KnockedDown(Thing *t) {
    t->enemyFlags |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        AlphaHunter_ChangeMotion(t, 0x1D);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (gEnemySets[t->set].unk43[1] == 1) {
                AlphaHunter_ChangeAction(t, 4, 4);
            } else {
                AlphaHunter_ChangeAction(t, 4, 2);
            }
        }
        break;
    }
}

/* Puts the actor in action 3: step 3 when it is in the air, else the kind of hit. A hit of kind 2 also sets
   its posture by the side it came from, and returns 1.
   File 1 only. */
s32 AlphaHunter_StartHurt(Thing *t) {
    s32 r;

    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    r = 0;
    if (t->noFloor != 0) {
        t->act[1] = 3;
    } else {
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = 2;
            if (t->hitWhere == 0) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Puts the actor in action 4 and picks its substate from its health and its saved state.
   Both games. */
void AlphaHunter_StartDown(Thing *t) {
    t->act[0] = 4;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->posture == 1) {
        if (t->hp <= 0) {
            if (gEnemySets[t->set].unk43[1] == 1) {
                t->act[1] = 4;
            } else {
                t->act[1] = 2;
            }
        } else {
            t->act[1] = 3;
        }
    } else {
        if (t->hp <= 0) {
            if (gEnemySets[t->set].unk43[1] == 1) {
                t->act[1] = 4;
            } else {
                t->act[1] = 0;
            }
        } else {
            t->act[1] = 1;
        }
    }
}

/* Sets a wait and starts one of two idle motions at random.
   File 1 only. */
void AlphaHunter_Idle(Thing *t) {
    u16 r;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = Enemy_RandomWaitFrames();
        r = random_number(1);
        AlphaHunter_ChangeMotion(t, (r & 1) ? 0 : 0x18);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        AlphaHunter_IdleWatchForTarget(t);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->pickup);
        break;
    }
}
