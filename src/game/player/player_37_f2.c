/* FILE 2 ONLY | game > player > player_37_f2.c */
/* Player. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "enemy.h"
#include "zone.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "vu0.h"
#include "task.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void or_primary_animation_track_flags_82(Thing *t);
void Actor_ChangeMotionSlow(Thing *t, s32 motion, f32 start);
void Actor_SetAction();
void func_005D8CF0(Thing *t);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
s32 Enemy_PickIdleMotion(Thing *t);
void func_0070E6D0(Thing *t, s32 a, s32 b);
void func_0070DA60(Thing *t);
void func_0070E890(Thing *t, f32 speed);

/* A character's start position: whole-unit coordinates and heading. */
typedef struct SpawnPoint {
    s32 x; /* 0x00 */
    s32 z; /* 0x04 */
    s32 yaw; /* 0x08 */
    u8 pad0C[0x14 - 0x0C];
    s32 y; /* 0x14 */
    u8 pad18[0x20 - 0x18];
} SpawnPoint;

extern ActorD gPlayers[];
extern SpawnPoint D_48EC70[];
extern f32 D_00239CCC;
extern s32 D_24AFC8;
extern u32 D_24AFCC;
extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x38]; void (*v[1])(ActorD *a); } f_jtbl_0071F708;
} jtbl_0071F6D0;
#undef jtbl_0071F708
#define jtbl_0071F708 (jtbl_0071F6D0.f_jtbl_0071F708.v)

void Char_ClearStart(ActorD *a);
RenderWork *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant,
                                                                        s32 flags, void *update);
void flMemcpy(void *dst, const void *src, s32 n);
s32 Effect_Free();
void Effect_UpdateThenFadeOut(RenderWork *rw);
s32 func_00633B30(ActorD *a);
void Effect_ReleaseParts();
void request_class0_actor_sound();

typedef struct {
    f32 col0;
    f32 col1;
    f32 unk8;
} SpeedRow;

extern SpeedRow gEnemySpeeds[];
extern SpeedRow gEnemySpeedsColumn1[];

s16 S16_ClampAbs(s16 v, s16 lim);
s32 func_00346C50(const f32 *a, const f32 *b);

extern s32 gNavNodeCount;

void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *t);
void func_0062FA30(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
extern Thing *D_0023BE00;
extern Thing *gNpcList;
extern Thing *D_00386BA0[];
extern Thing *gEnemyList;
extern u16 gOptionsRoom[];
void Enemy_CopyPoseAndAdvanceStep();
s32 func_006511E0(Thing *t);
void Char_SaveStart(Thing *t);
extern u8 gFrameStep;
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_EnterState(Thing *t, s32 act,
    s32 step);
void Enemy_StartMotionLayers(Thing *t, s16 motion, f32 start, f32 blend);
s32 Thing_PickTarget(Thing *t, s32 range);
void func_006F7500(Thing *t, s32 motion, f32 start);
void func_006F6E50(Thing *t);
void func_006F6CE0(Thing *t);
s16 Enemy_RandomWaitFrames(void);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);

void func_006F76F0(Thing *t);

extern EnemySet gEnemySets[];

void func_006F70D0(Thing *t);

s32 Npc_GetLifeState();
s32 tick_actor_related_record_retry_sequence_candidate(u8 *, u8 *);
s32 publish_zero_actor_transition_payload_candidate(u8);
s32 Npc_SendActionToOthers(u8 *, s32);
s32 func_007037C0(u8 *);
s32 func_00703840();
s32 func_00703A60();
void func_007036D0(void *arg0);
void func_00703740(u8 *arg0);
void func_007039B0(void *arg0);

s8 D_0074ECE0[5][3] = {
    { 0, 5, 3 },
    { 0, 2, 3 },
    { 0, 6, 4 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

void func_0062D0A0();
void func_0062D180();
void func_0062D320();
void func_0062D410();
void run_reaction_motion_steps();

u32 D_0071F6F0[6] = {
    (u32)run_reaction_motion_steps, (u32)func_0062D0A0, (u32)func_0062D180, (u32)func_0062D320, (u32)func_0062D410, 0x00000000U,
};

/* Starts motion 1, then sends the actor to action 1, substate 9 when the animation ends.
   File 2 only. */
void func_005D5220(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_ChangeMotionSlow(t, 1, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Actor_SetAction(t, 1, 9);
        }
        break;
    }
}

/* Starts motion 0 and counts down the actor's wait, then runs its next step.
   File 2 only. */
void func_005D52A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_ChangeMotionSlow(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            func_005D8CF0(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Starts motion 0xC, then sends the actor to action 1, substate 6 when the animation ends.
   File 2 only. */
void func_005D5890(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        or_primary_animation_track_flags_82(t);
        Actor_ChangeMotionSlow(t, 0xC, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Actor_SetAction(t, 1, 6);
        }
        break;
    }
}

/* Starts motion 0x15 and clears the actor's counter, then runs its next step when the animation ends.
   File 2 only. */
void func_005D7A70(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->knockDown = 0;
        Actor_ChangeMotionSlow(t, 0x15, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005D8CF0(t);
        }
        break;
    }
}

/* In step 0 sets the byte at 0xCE5 to 30 and the timer at 0x12 to half a second (15 or 30 frames, by the 30-frames
   option); always returns 0.
   File 2 only. */
s32 init_actor_frame_counts(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->unkCE5 = 0x1E;
        a->timer3 = gOptions.halfRate ? 0xF : 0x1E;
    }
    return 0;
}

/* Render work that, while its owner is flagged 2, in this room and above the height at 0x184 (tested when unk188 is 1),
   creates effect 7 at the owner's floor every 30 to 37 ticks and plays sound 0x16; it ends when the owner is gone.
   File 2 only. */
void Effect_SpawnUnderOwnerPeriodically(RenderWork *rw) {
    ActorD *owner = rw->unk24;
    RenderWork *fx;
    f32 pos[3];

    if (owner != NULL && (owner->unkBB8.word & 2) != 0) {
        if ((func_00633B30(owner) & 0xFF) != 0 && owner->room == gOptions.room
            && (owner->inWater != 1 || !(owner->pos[1] <= owner->waterY))) {
            if (--rw->unkC < 0) {
                pos[0] = owner->pos[0];
                pos[2] = owner->pos[2];
                pos[1] = owner->floorY + 5.0f;
                fx = Effect_Spawn(NULL, pos, -1, 7, -1, 0x1A193,
                                                                                  Effect_UpdateThenFadeOut);
                if (fx != NULL) {
                    fx->unk12 = 0x5A;
                    fx->unkF0 = D_00239CCC;
                }
                rw->unkC = (random_number(1) & 7) + 0x1E;
                request_class0_actor_sound(owner, 0x16);
            }
        }
    } else {
        Effect_ReleaseParts(rw);
        Effect_Free(rw);
    }
}

/* Walks after the target in motion 8: turns toward the goal (or the target, when gNavNodeCount is 0) by at most unkBDA
   a
   frame, and answers the target when the wait ends or it is near enough.
   File 2 only. */
void func_0062AAB0(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        activate_actor_animation_track_banks(t);
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 6) {
                Enemy_UpdateChaseGoal(t, 0);
            } else {
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        } else if (t->targetDist < FIELD(t, f32, 0xBD4)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        } else {
            if (gNavNodeCount > 0) {
                t->rot[1] += S16_ClampAbs((s16)func_00346C50(t->pos, (f32 *)((u8 *)t + 0xC60)) - t->rot[1],
                        t->turnSpeed);
                Enemy_UpdateChaseGoal(t, 1);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed);
            }
            func_0062FA30(t);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].col0);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

/* Walks after the target in motion 9: turns toward the goal (or the target, when gNavNodeCount is 0) by at most unkBDC
   a
   frame, and answers the target when the wait ends or it is near enough.
   File 2 only. */
void func_0062AC70(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 9);
        activate_actor_animation_track_banks(t);
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 7) {
                Enemy_UpdateChaseGoal(t, 0);
            } else {
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        } else if (t->targetDist < FIELD(t, f32, 0xBD4)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        } else {
            if (gNavNodeCount > 0) {
                t->rot[1] += S16_ClampAbs((s16)func_00346C50(t->pos, (f32 *)((u8 *)t + 0xC60)) - t->rot[1],
                        t->turnSpeed2);
                Enemy_UpdateChaseGoal(t, 1);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
            }
            func_0062FA30(t);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn1[t->speedRow].col0);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

/* Runs the handler for the actor's current step after setting the actor's flags and, on the first tick, its full
   colour.
   File 2 only. */
void dispatch_step_62D530(ActorD *a) {
    a->moveFlags |= 5;
    a->noHitTimer = 0xFF;
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
    }
    jtbl_0071F708[a->act[1]](a);
}

/* Loads the table of start positions and places every active actor that has not started yet at the position and heading
   its slot names.
   File 2 only. */
void load_spawn_table_and_place_actors(s32 *table) {
    u8 i;
    ActorD *actor;
    u8 *entry;
    SpawnPoint *spawn;
    u8 *started;

    D_24AFC8 = table[0];
    flMemcpy(D_48EC70, &table[1], D_24AFC8 << 5);
    for (i = 0; (u32)i < D_24AFCC; i++) { /* match: the cast keeps the loop test on the unsigned count */
        actor = &gPlayers[i];
        if (actor->active != 0) {
            entry = (u8 *)&D_0048AC10 + i * 3;
            started = &entry[0x280];
            if (entry[0x280] == 0 && (actor->unkBB8.word & 0x1F0) == 0) {
                spawn = &D_48EC70[entry[0x282]];
                actor->pos[0] = spawn->x;
                actor->pos[1] = spawn->y;
                actor->pos[2] = spawn->z;
                actor->rot[0] = 0;
                actor->rot[1] = spawn->yaw;
                actor->rot[2] = 0;
                *started = 1;
                actor->unkBBC.word |= 1;
                Char_ClearStart(actor);
            }
        }
    }
}

/* Takes one thing out of the room's thing list, queues it in D_00386BA0 (up to 10) and clears its 0x1180 bytes,
   keeping its kind. Returns 0 when the queue is full.
   File 2 only. */
s32 func_006511E0(Thing *t) {
    u8 kind;

    if (D_0023BDFC == 0xA) {
        return 0;
    }
    kind = t->kind;
    D_00386BA0[D_0023BDFC] = t;
    D_0023BDFC++;
    if (gNpcList == t) {
        if (t->next == NULL) {
            D_0023BE00 = NULL;
            gNpcList = NULL;
        } else {
            t->next->prev = NULL;
            gNpcList = t->next;
        }
        memset(t, 0, 0x1180);
        t->kind = kind;
        return 1;
    } else if (D_0023BE00 == t) {
        if (t->prev == NULL) {
            D_0023BE00 = NULL;
            gNpcList = NULL;
        } else {
            t->prev->next = NULL;
            D_0023BE00 = t->prev;
        }
        memset(t, 0, 0x1180);
        t->kind = kind;
        return 1;
    } else {
        t->prev->next = t->next;
        t->next->prev = t->prev;
        memset(t, 0, 0x1180);
        t->kind = kind;
        return 1;
    }
}

/* Finds the active entry of the first list (gNpcList) whose character byte is who. If its id (0x1E2) is the current
   one in gOptionsRoom, finds the active entry of the second list with that id, copies the pose across, hides the first
   one and restarts it in action 7. Returns 0 when it did that, 1 otherwise.
   File 2 only. */
s32 func_00652820(s32 who) {
    Thing *a;
    Thing *b;
    u16 id;

    for (a = gNpcList; a != NULL; a = a->next) {
        if ((a->active & a->visible) && a->set == who) {
            break;
        }
    }
    if (a == NULL) {
        return 1;
    }
    id = a->scenario;
    if (id != gOptionsRoom[0]) {
        return 1;
    }
    for (b = gEnemyList; b != NULL; b = b->next) {
        if ((b->active & b->visible) && b->scenario == id) {
            break;
        }
    }
    if (b == NULL) {
        return 1;
    }
    Enemy_CopyPoseAndAdvanceStep(a, b);
    func_006511E0(a);
    a->visible = 0;
    a->act[0] = 7;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    return 0;
}

/* Starts the actor's chosen motion (re-picking it unless the actor came from the matching state) and clears its
   counters.
   File 2 only. */
void func_006757F0(Thing *t) {
    t->act[2]++;
    if (t->prevAct[0] != 1 || (t->prevAct[1] != 0 && t->prevAct[1] != 6)) {
        FIELD(t, u8, 0xC56) = Enemy_PickIdleMotion(t);
    }
    Zombie_SetMotionBlend(t, FIELD(t, u8, 0xC56), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
    t->timer2 = 0;
}

/* Moves to the next phase and starts motion 0x13.
   File 2 only. */
void func_006783F0(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0x13, 0);
    activate_actor_animation_track_banks(t);
}

/* Plays motion 0x13 and waits for the target to be near, then counts down a wait and moves the actor to action 4.
   File 2 only. */
void f2_func_00678E60(Thing *t) {
    f32 reach;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x13, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (t->enemyFlags & 0x800) {
            reach = 100.0f * (f32)(u32)t->params[5];
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (t->targetDist <= reach) {
                t->act[2]++;
                t->timer1 = t->params[6] * 60 / gFrameStep;
                Enemy_ClearAndSendEvent(t, 0);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 4, 3);
        }
        break;
    }
}

/* Plays motion 0x12 and waits for the target to be near, then counts down a wait and moves the actor to action 4.
   File 2 only. */
void func_00678FE0(Thing *t) {
    f32 reach;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x12, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (t->enemyFlags & 0x800) {
            reach = 100.0f * (f32)(u32)t->params[5];
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (t->targetDist <= reach) {
                t->act[2]++;
                t->timer1 = t->params[6] * 60 / gFrameStep;
                Enemy_ClearAndSendEvent(t, 0);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 4, 1);
        }
        break;
    }
}

/* Moves to the next phase and starts motion 0x13.
   File 2 only. */
void func_00679180(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0x13, 0);
    activate_actor_animation_track_banks(t);
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x29 with a count of 4.
   File 2 only. */
void func_00679920(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x29, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Starts the given motion (with a blend unless the actor is in action 0) or ticks it when it is already playing.
   File 2 only. */
void func_006F21E0(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)gFrameStep;

    if (t->motion != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        }
        Enemy_StartMotionLayers(t, motion, 0.0f, blend);
        return;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Idles with motion 0 for a random number of loops, then picks the next idle step (func_006F6CE0). Once it has a
   target, or its countdown unk12 runs, it goes after it (func_006F6E50): at once for the countdown, after a short wait
   for the target.
   File 2 only. */
void func_006F3080(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = Enemy_RandomWaitFrames();
        func_006F7500(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->timer3 != 0) {
            func_006F6E50(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->timer1 - 1;
            t->timer1 = n;
            if (n < 0) {
                func_006F6CE0(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            func_006F6E50(t);
        } else {
            n = t->timer0 - 1;
            t->timer0 = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_006F6E50(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Idles with motion 1 once, then picks the next idle step (func_006F6CE0). Once it has a target, or its countdown unk12
   runs, it goes after it (func_006F6E50): at once for the countdown, after a short wait for the target.
   File 2 only. */
void func_006F3200(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006F7500(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->timer3 != 0) {
            func_006F6E50(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            func_006F6CE0(t);
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            func_006F6E50(t);
        } else {
            n = t->timer0 - 1;
            t->timer0 = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_006F6E50(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Idles with motion 6 for a random number of loops, then picks the next idle step (func_006F6CE0). Once it has a
   target, or its countdown unk12 runs, it goes after it (func_006F6E50): at once for the countdown, after a short wait
   for the target.
   File 2 only. */
void func_006F38F0(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = Enemy_RandomWaitFrames();
        func_006F7500(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->timer3 != 0) {
            func_006F6E50(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->timer1 - 1;
            t->timer1 = n;
            if (n < 0) {
                func_006F6CE0(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            func_006F6E50(t);
        } else {
            n = t->timer0 - 1;
            t->timer0 = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_006F6E50(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Slides the actor up to a height limit while its rotation eases back, then moves to action 5, substate 3.
   File 2 only. */
void func_006F42C0(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->noFloor = 1;
        t->unkCC = 0.0f;
        t->unkD4 = 0.0f;
        t->unkD0 = 2.5f;
        break;
    case 1:
        t->unkC82 = 1;
        if (!(t->pos[1] < (f32)0x5DC + t->pushB.unk6)) {
            t->act[0] = 5;
            t->act[1] = 3;
            t->act[2] = 0;
            t->act[3] = 0;
            return;
        }
        func_006F76F0(t);
        /* match: the implicit test gives the compare operand order of the original. */
        if ((f32)0x6A4 + t->pushB.unk6) {
            t->pos[1] += t->unkD0;
            n = t->rot[0] - 0x400;
            t->rot[0] = n;
            if (n < -0xFFF) {
                t->rot[0] = -0x1000;
            }
        } else {
            n = t->rot[0] + 0x400;
            t->rot[0] = n;
            if (n >= 0) {
                t->rot[0] = 0;
            }
        }
        n = t->rot[2];
        if (n > 0) {
            n -= 0x400;
            t->rot[2] = n;
            if (n <= 0) {
                t->rot[2] = 0;
            }
        } else {
            n += 0x400;
            t->rot[2] = n;
            if (n >= 0) {
                t->rot[2] = 0;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Plays motion 0x15 on the actor and restarts it when told to.
   File 2 only. */
void func_006F6550(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006F7500(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 1;
        func_006F7500(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Keeps the actor hidden until its record is active, then shows it, starts motion 7 and turns it each frame.
   File 2 only. */
void func_006F6850(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->visible = 1;
            func_006F7500(t, 7, 20.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->rot[1] += (s16)((s8)t->params[5] << 8);
        break;
    }
}

/* Saves the actor's action and picks the next substate of action 1: one of the other two in its D_0074ECE0 row (by
   unkB9F), or 9 when the substate was 7 or more.
   File 2 only. */
void func_006F6CE0(Thing *t) {
    s8 i;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] < 7) {
        switch ((u8)t->unkB9F & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 3; i++) {
                if (t->act[1] == D_0074ECE0[(u8)t->unkB9F & 3][i]) {
                    break;
                }
            }
            if (i >= 3) {
                i = 2;
            }
            t->nextStep = D_0074ECE0[(u8)t->unkB9F & 3][(s8)((i + (random_number(1) & 1) + 1) % 3)];
            break;
        }
    } else {
        t->nextStep = 9;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    func_006F70D0(t);
    t->tellOthers = 1;
}

/* Reads the enemy's step when it has a target and is in action 1; nothing uses it.
   match: volatile keeps the unused load; an empty switch or if on the step compiles to nothing.
   File 2 only. */
static void func_006F70A0(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

/* The same timer set-up for the other actor kind.
   File 2 only. */
void func_006F70D0(Thing *t) {
    u8 phase;

    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        phase = t->act[1];
        switch (phase) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 8:
            t->timer1 = ((random_number(1) & 0xFFFF) % 9 + 2) * 0x3C / gFrameStep;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
    func_006F70A0(t);
}

/* Puts the actor in action 3 and picks its substate from the given kind and whether it has a flag set.
   File 2 only. */
void func_006F7430(Thing *t, u8 k) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (k) {
    case 0:
        if (t->noFloor != 0) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->noFloor != 0) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->noFloor != 0) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
}

/* Sets the actor's mode to 2 and its first state byte to 1.
   File 2 only. */
void func_007036D0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0xFEB) = 2;
    *(s8 *)((u8 *)arg0 + 1) = 1;
}

/* Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change.
   File 2 only. */
void func_00703740(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = Npc_GetLifeState();
    if (temp_v0 == 0) {
        func_007037C0(arg0);
        tick_actor_related_record_retry_sequence_candidate(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        publish_zero_actor_transition_payload_candidate(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    Npc_SendActionToOthers(arg0, 0);
}

/* Sets flag 0x4000 on the actor and clears bit 0 of its control value, then runs the next step when the actor is
   idle.
   File 2 only. */
void func_007039B0(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0xBB8) = (s32)(*(s32 *)((u8 *)arg0 + 0xBB8) | 0x4000);
    *(u16 *)((u8 *)arg0 + 0x546) = (u16)(*(u16 *)((u8 *)arg0 + 0x546) & 0xFFFE);
    if (*(s8 *)((u8 *)arg0 + 0xFE8) == 0) {
        func_00703840();
        func_00703A60();
    }
}

/* Starts motion 0 and counts down the actor's wait, then runs its next step.
   File 2 only. */
void func_0070BCC0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0070E6D0(t, 0, 0);
        break;
    case 1:
        if (--t->timer1 < 0) {
            func_0070DA60(t);
        }
        func_0070E890(t, 1.0f);
        break;
    }
}

s32 func_006B2460(void *set, void *work);
s32 func_006F2270(void *set, void *work);
s32 func_006F23F0(void *set, void *work);
s32 func_006F2740(void *room, void *mark, u8 a, s32 b);
s32 initialize_record_route_work_phase_from_flags_candidate(void *set, void *work);

/* Wild Things' enemy-set operation: runs a route record of kind x 0 or 1; y 0 starts it, y 1 moves it on (as
   Route_StepKind0Record, with a second kind). Other kinds return 0. y is read as a byte (the callers pass an int).
   File 2 only. */
s32 func_006F2740(void *a, void *b, u8 x, s32 y) {
    s32 r = 0;

    if ((u8)y == 0) {
        switch (x) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        case 1:
            r = func_006F2270(a, b);
            break;
        }
    }
    if ((u8)y == 1) {
        switch (x) {
        case 0:
            r = func_006B2460(a, b);
            break;
        case 1:
            r = func_006F23F0(a, b);
            break;
        }
    }
    return r;
}

/* File 2's second copy of Crow_SetMotion, which this actor calls: changes motion only when it is playing a different
   one; action 1 blends for five frames per game frame (the sign reversed in step 11), actions 0 and 5 start without
   a blend.
   File 2 only. */
void func_006F7500(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;

    if (t->motion != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            if (t->act[1] == 11) {
                blend = -5.0f * gFrameStep;
            } else {
                blend = 5.0f * gFrameStep;
            }
        } else if (t->act[0] == 5) {
            blend = 0.0f;
        }
        Enemy_StartMotionLayers(t, motion, start, blend);
    }
}

#undef D_0071F708
extern u8 func_0062D590[];
extern u8 func_0062D730[];
u32 D_0071F708[2] = {
    (u32)func_0062D590, (u32)func_0062D730,
};
