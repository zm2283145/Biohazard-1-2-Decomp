/* FILE 2 ONLY | game > enemies > zombie > zombie_16_f2.c */
/* Zombie (type 1). */

#include "common.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "options.h"
#include "enemy.h"
#include "item.h"
#include "vu0.h"

extern EnemySet gEnemySets[];
extern u8 gFrameStep;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
void Enemy_EndAction(ActorF2 *a);
void Enemy_EnterState(ActorF2 *a, s32 act,
    s32 step);
void Zombie_SetMotionBlend();
void Zombie_SetMotionFromFrame(ActorF2 *a, s32 motion, s8 mode, f32 frame);
void Zombie_ShowBiteEffect(ActorF2 *a);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(ActorF2 *a, s32 n);
void Enemy_ClearAndSendEvent(ActorF2 *a, s32 found);
void Zombie_SetMotion();
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a);
void Enemy_SaveStateAndEndAction(ActorF2 *a);
s32 f2_func_00688010(ActorF2 *a);
extern u32 gEventFlags[];
void EvFlag_PutAsOurs(s32 id, s32 on);

/* File 2 only. */
static inline s32 EvFlagIsSet(s32 id) {
    u8 b = id;
    u32 word = gEventFlags[b >> 5];
    return (word & (1 << (b & 0x1F))) != 0;
}
extern u8 D_007267C8[];
void func_00615DB0(ActorF2 *a, f32 x, f32 *pos, void *table);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
void Zombie_PickStagger();
void Thing_RotateVector(ActorF2 *t, f32 *v, f32 *out);
void func_005AE270(f32 radius, f32 *pos, ActorF2 *o, s32 kind);

/* Action handler for a hit reaction: step 0 starts motion 0x2C (when the timer at 0xE is set) or 0x21; step 1 runs the
   animation and, when it ends, enters action 4 step 1 (health left), 0xA (f2_func_00688010 true) or 0; when the motion
   reaches the frame in 0x10 the actor loses 500 health, down to 1, and the effect starts.
   File 2 only. */
void Zombie_ThrownOff(ActorF2 *a) {
    s16 value;

    a->moveFlags = 0xC;
    a->enemyFlags |= 0x2000;
    if (a->hp <= 0) {
        a->enemyFlags |= 0x201;
        a->noHitTimer = 0xFF;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->timer1 != 0) {
            Zombie_SetMotionBlend(a, 0x2C, 0);
        } else {
            Zombie_SetMotionBlend(a, 0x21, 0);
        }
        break;
    case 1:
        a->moveFlags &= 0xFFDF;
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->enemyFlags &= ~0x2000;
            if (a->hp > 0) {
                Enemy_EnterState(a, 4, 1);
            } else if (f2_func_00688010(a) != 0) {
                Enemy_EnterState(a, 4, 0xA);
            } else {
                Enemy_EnterState(a, 4, 0);
            }
        } else if (a->timer2 != 0 && !(a->motionTracks < (f32)a->timer2)) {
            a->timer2 = 0;
            value = a->hp;
            if (value > 0) {
                a->hp = value - 0x1F4;
                if (a->hp <= 0) {
                    a->hp = 1;
                }
            }
            Zombie_ShowBiteEffect(a);
        }
        break;
    }
}

/* Action handler: step 0 starts motion 0x18, step 1 waits for the flag of the actor's enemy set and takes its delay
   from the set, step 2 counts the delay down, and step 3 waits for the animation, turns the actor half a circle, starts
   motion 0 and saves its prior state.
   File 2 only. */
void func_0067F170(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noFloor = 1;
    a->noHitTimer = 0xFF;
    a->enemyFlags |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        ((ActorAltF2 *)a)->unkBBB = 4;
        Zombie_SetMotionBlend(a, 0x18, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 0.0f);
        if (gEnemySets[a->unkBB0].released != 0) {
            a->act[2]++;
            delay = gEnemySets[a->unkBB0].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 0);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 0.0f);
        if (--a->timer1 <= 0) {
            a->act[2]++;
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            a->rot[1] += -0x8000;
            Zombie_SetMotion(a, 0, 0);
            Enemy_SaveStateAndEndAction(a);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and starts motion 0x2F at a random frame below 70; step 1 waits for the flag
   of the actor's enemy set, then shows the actor, starts the attached effect and takes its delay from the set; step 2
   counts the delay down and enters action 4 step 4.
   File 2 only. */
void func_0067F330(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noFloor = 1;
    a->noHitTimer = 0xFF;
    a->enemyFlags |= 0x201;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        ((ActorAltF2 *)a)->unkBBB = 6;
        a->visible = 0;
        Zombie_SetMotionFromFrame(a, 0x2F, 0, (f32)(random_number(1) % 70));
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (gEnemySets[a->unkBB0].released != 0) {
            a->act[2]++;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            delay = gEnemySets[a->unkBB0].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 0);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->timer1 <= 0) {
            Enemy_EnterState(a, 4, 4);
        }
        break;
    }
}

/* Action handler: step 0 starts motion 0x42 and puts the actor at z 9410; step 1 waits for the flag of the actor's
   enemy set and takes its delay from the set; step 2 counts the delay down; step 3 clears flag 8, runs the animation
   and saves the actor's prior state when it ends.
   File 2 only. */
void func_0067F4E0(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noFloor = 1;
    a->noHitTimer = 0xFF;
    a->enemyFlags |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkC9E = 1;
        Zombie_SetMotionFromFrame(a, 0x42, 0, 0.0f);
        activate_actor_animation_track_banks(a);
        a->pos[2] = 0x24C2;
        break;
    case 1:
        a->unkC9E = 1;
        if (gEnemySets[a->unkBB0].released != 0) {
            a->act[2]++;
            delay = gEnemySets[a->unkBB0].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 1);
        }
        break;
    case 2:
        a->unkC9E = 1;
        if (--a->timer1 <= 0) {
            a->act[2]++;
        }
        break;
    case 3:
        a->enemyFlags &= ~8;
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            Enemy_SaveStateAndEndAction(a);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and starts motion 1; step 1 waits for the flag of the actor's enemy set, then
   shows the actor, starts the attached effect and takes its delay in seconds from the set; step 2 counts the delay down
   and starts motion 3 for a time set by the byte at 0xBC9; step 3 runs the animation and counts down before handing
   over to the category control handler.
   File 2 only. */
void Zombie_WaitThenWalkIn(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noHitTimer = 0xFF;
    a->enemyFlags |= 0x201;
    a->noFloor = 1;
    a->enemyFlags |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        Zombie_SetMotionBlend(a, 1, 0);
        break;
    case 1:
        if (gEnemySets[a->unkBB0].released != 0) {
            a->act[2]++;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            delay = gEnemySets[a->unkBB0].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 1);
        }
        break;
    case 2:
        if (--a->timer1 <= 0) {
            a->act[2]++;
            a->timer1 = ((ActorAltF2 *)a)->unkBC9 * 10;
            Zombie_SetMotionBlend(a, 3, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->timer1 <= 0) {
            Enemy_EndAction(a);
        }
        break;
    }
}

/* Action handler: like Zombie_WaitThenWalkIn with the hiding step starting motion 0 and the effect started at the end
   of the
   delay; step 3 saves the actor's prior state when its time is up.
   File 2 only. */
void Zombie_WaitStandingThenWalkIn(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noHitTimer = 0xFF;
    a->enemyFlags |= 0x201;
    a->noFloor = 1;
    a->enemyFlags |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        ((ActorAltF2 *)a)->unkBBB = 0;
        Zombie_SetMotionBlend(a, 0, 0);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (gEnemySets[a->unkBB0].released != 0) {
            a->act[2]++;
            delay = gEnemySets[a->unkBB0].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 1);
        }
        break;
    case 2:
        if (--a->timer1 <= 0) {
            a->act[2]++;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            a->timer1 = ((ActorAltF2 *)a)->unkBC9 * 10;
            Zombie_SetMotionBlend(a, 3, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(a);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and, once the flag of its enemy set is raised, takes the delay from the set
   and publishes the action record; step 1 counts the delay down, then sets a time from the byte at 0xBC9, shows the
   actor and starts the attached effect and motion 6; step 2 saves the actor's prior state when its time is up.
   File 2 only. */
void Zombie_WaitThenSlowWalkIn(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noHitTimer = 0xFF;
    a->enemyFlags |= 0x201;
    switch (a->act[2]) {
    case 0:
        a->visible = 0;
        if (gEnemySets[a->unkBB0].released != 0) {
            a->act[2]++;
            delay = gEnemySets[a->unkBB0].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 1);
        }
        break;
    case 1:
        if (--a->timer1 <= 0) {
            a->act[2]++;
            a->timer1 = ((ActorAltF2 *)a)->unkBC9 * 0x3C / gFrameStep;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            Zombie_SetMotionBlend(a, 6, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(a);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and, once the flag of its enemy set is raised, takes the delay from the set
   and publishes the action record; step 1 counts the delay down, then shows the actor and either jumps to step 3 (room
   1, variant 1 with unk1E 1) or starts motion 3 with a time from the byte at 0xBC9; steps 2 to 5 run the animation and
   chain motion 3, motion 0x37 and the return to action 4 step 0xC.
   File 2 only. */
void Zombie_HideThenWalkAndGetUp(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noFloor = 1;
    a->noHitTimer = 0xFF;
    a->enemyFlags |= 0x201;
    a->enemyFlags |= 8;
    switch (a->act[2]) {
    case 0:
        a->visible = 0;
        if (gEnemySets[a->unkBB0].released != 0) {
            a->act[2]++;
            delay = gEnemySets[a->unkBB0].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 1);
        }
        break;
    case 1:
        if (--a->timer1 <= 0) {
            a->visible = 1;
            if (gOptions.scenario == 1 && gOptions.room == 1 && gOptions.roomVariant == 1) {
                a->act[2] = 3;
                Zombie_SetMotionBlend(a, 0x14, 0);
            } else {
                a->act[2]++;
                a->timer1 = ((ActorAltF2 *)a)->unkBC9 * 0x3C / gFrameStep;
                Zombie_SetMotion(a, 3, 0);
                activate_actor_animation_track_banks(a);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(a);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            Zombie_SetMotionBlend(a, 3, 0);
        }
        break;
    case 4:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            Zombie_SetMotionBlend(a, 0x37, 0);
        }
        break;
    case 5:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            Enemy_EnterState(a, 4, 0xC);
        }
        break;
    }
}

/* Action handler: step 0 shows the actor, jumps to step 3 when its event flag is already set, otherwise starts motion
   0x33 at a random frame; step 1 waits for the flag of its enemy set, then sets the timer from the set; step 2 counts
   the timer down, raises the event flag and starts motion 0x34; step 3 waits for the animation, then enters action 1
   step 1.
   File 2 only. */
void Zombie_StandThenRaiseFlag(ActorF2 *a) {
    s32 id;

    a->moveFlags = 0xD;
    a->noFloor = 1;
    a->noHitTimer = 0xFF;
    a->enemyFlags |= 0x201;
    a->enemyFlags |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        if (((ActorAltF2 *)a)->unkBC9 != 0) {
            if (EvFlagIsSet(((ActorAltF2 *)a)->unkBC9)) {
                a->act[2] = 3;
                Zombie_SetMotionBlend(a, 0, 0);
                Enemy_ClearAndSendEvent(a, 1);
                break;
            }
        }
        Zombie_SetMotionFromFrame(a, 0x33, 0, (f32)(s32)(random_number(1) % 0x50));
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (gEnemySets[a->unkBB0].released != 0) {
            a->act[2]++;
            a->timer1 = (s16)gEnemySets[a->unkBB0].startDelay * 0x3C / gFrameStep;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->timer1 <= 0) {
            a->act[2]++;
            id = ((ActorAltF2 *)a)->unkBC9;
            if (id != 0) {
                if (!EvFlagIsSet(id)) {
                    EvFlag_PutAsOurs((u8)id, 1);
                }
            }
            Enemy_ClearAndSendEvent(a, 1);
            Zombie_SetMotionBlend(a, 0x34, 0);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            Enemy_EnterState(a, 1, 1);
        }
        break;
    }
}
#ifdef NON_MATCHING

/* Probes the point 25 units ahead of the actor: by the interaction status read from the room masks it either advances
   the action to motion 0x34 or checks the probe result, hands over to the category control handler when nothing is hit,
   and finishes with a second probe from the actor's speed. Draft, 55 words off: the probe vectors sit at other stack
   slots (REG-ONLY, 4 attempts); next: array locals for the two vectors.
   File 2 only. */
void func_00683140(ActorF2 *a) {
    Vec3 probe;
    Vec3 hit;
    s32 status;

    a->moveFlags = 5;
    a->unkC9E = 1;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(a->doorId);
    if (status == 1 || status == 6 || status == 5) {
        a->act[2]++;
        a->contactFlags |= 1;
        Zombie_SetMotionBlend(a, 0x34, 0);
        return;
    }
    probe.x = 0.0f;
    probe.y = 0.0f;
    probe.z = 25.0f;
    Thing_RotateVector(a, &probe.x, &hit.x);
    func_003404F0(&probe, (Vec3 *)a->pos, &hit);
    a->doorPending = 0;
    a->doorAction = 0;
    func_005AE270(50.0f, &probe.x, a, 4);
    if (a->doorPending != 0) {
        if (a->doorAction == 7) {
            a->act[2]++;
            a->contactFlags |= 1;
            Zombie_SetMotionBlend(a, 0x34, 0);
        }
    } else {
        Enemy_EndAction(a);
    }
    probe.x = ((ActorAltF2 *)a)->unkD60[0];
    probe.y = ((ActorAltF2 *)a)->unkD60[1];
    probe.z = ((ActorAltF2 *)a)->unkD60[2];
    probe.x += ((ActorAltF2 *)a)->accel[0];
    probe.z += ((ActorAltF2 *)a)->accel[2];
    func_00615DB0(a, 5.0f, &probe.x, D_007267C8);
}
#endif

/* Action handler: step 0 shows the actor, starts the attached effect and publishes the action record, then either skips
   ahead to step 2 (in room 1, variant 1 with unk1E 1) or starts motion 3 with a timer of 0xB4 over the frame divisor;
   step 1 counts the timer down and saves the prior state, step 2 starts motion 0x37 and step 3 enters action 4 step
   0xC.
   File 2 only. */
void Zombie_ReturnWalking(ActorF2 *a) {

    a->moveFlags = 5;
    a->noFloor = 1;
    a->noHitTimer = 0xFF;
    a->enemyFlags |= 0x201;
    a->enemyFlags |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
        Enemy_ClearAndSendEvent(a, 1);
        if (gOptions.scenario == 1 && gOptions.room == 1 && gOptions.roomVariant == 1) {
            a->act[2] = 2;
            Zombie_SetMotion(a, 3, 0);
        } else {
            a->timer1 = 0xB4 / gFrameStep;
            Zombie_SetMotion(a, 3, 0);
            activate_actor_animation_track_banks(a);
        }
        a->unkC55 = 0;
        reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(a);
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            Zombie_SetMotionBlend(a, 0x37, 0);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            Enemy_EnterState(a, 4, 0xC);
        }
        break;
    }
}

/* Sets the actor's action 3: step 7 for kind 6 (rank 2), step 9 for kind 9 (rank 1), otherwise a step by the byte at
   0x140 (rank 1 or 2); the rank is stored at 0xBBB.
   File 2 only. */
void Zombie_StartHurtStep(ActorF2 *a) {
    a->act[0] = 3;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->unk4 == 6) {
        a->act[1] = 7;
        ((ActorAltF2 *)a)->unkBBB = 2;
    } else if (a->unk4 == 9) {
        a->act[1] = 9;
        ((ActorAltF2 *)a)->unkBBB = 1;
    } else {
        switch (a->hitStrength) {
        case 0:
            a->act[1] = 2;
            ((ActorAltF2 *)a)->unkBBB = 1;
            break;
        case 1:
            a->act[1] = 3;
            ((ActorAltF2 *)a)->unkBBB = 1;
            break;
        case 2:
            Zombie_PickStagger(a);
            if (a->unkB37 == 0) {
                ((ActorAltF2 *)a)->unkBBB = 2;
            } else {
                ((ActorAltF2 *)a)->unkBBB = 1;
            }
            break;
        }
    }
}
