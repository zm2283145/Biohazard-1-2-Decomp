/* FILE 2 ONLY | game > enemies > zombie > zombie_24_f2.c */
#include "common.h"
/* Zombie (type 1). */

#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy_ai.h"

Vec3 D_006E5680 = { 0.0f, 0.0f, 20.0f };

void Zombie_FadeOut();
void Zombie_FadeWait();
void Zombie_HideAndPlayWaitMotion();
void Zombie_LieDownA(Enemy *t);
void Zombie_LieDownB(Enemy *t);
void Zombie_RespawnAtRoomPoint();

/* Zombie_RunWaitStepA */
void (*jtbl_00726C20[6])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_LieDownA, (void (*)(Enemy *t))Zombie_FadeWait, (void (*)(Enemy *t))Zombie_FadeOut,
    (void (*)(Enemy *t))Zombie_RespawnAtRoomPoint, (void (*)(Enemy *t))Zombie_LieDownA,
    (void (*)(Enemy *t))Zombie_HideAndPlayWaitMotion,
};

/* Zombie_RunWaitStepB */
void (*jtbl_00726C40[6])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_LieDownB, (void (*)(Enemy *t))Zombie_FadeWait, (void (*)(Enemy *t))Zombie_FadeOut,
    (void (*)(Enemy *t))Zombie_RespawnAtRoomPoint, (void (*)(Enemy *t))Zombie_LieDownB,
    (void (*)(Enemy *t))Zombie_HideAndPlayWaitMotion,
};

/* Tells whether event flag id is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(s32 id) {
    u8 flag = id;
    u32 word = gEventFlags[flag >> 5];

    return (word & (1U << (flag & 0x1F))) != 0;
}
#include "vu0.h"

s16 func_00346C50(const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, Vec3 *a, s16 ang, Vec3 *c, Vec3 *b);
void Enemy_EndAction(Thing *t);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);

/* The members of a File 2 thing that thing.h places elsewhere. */
typedef struct {
    u8 pad0[0xC60];
    f32 route[3]; /* 0xC60 */
} ThingF2Route;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern u8 gEnemySetTimer[];
typedef struct {
    s32 v;
    u8 pad[0x5C];
} Row60W;
extern Row60W D_0071A040[];
extern Row60W D_0071A044[];
extern Row60W D_0071A048[];
void Enemy_ForgetTargets(Thing *t);
void Enemy_EnterState(Thing *t, s32 act, s32 step);
s32 Enemy_IsRunByThisMachine(Thing *t);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(Thing *t);
extern u8 gFrameStep;
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;
extern Row60 gEnemySetsReleased[];
extern Row60 gEnemySetsStartDelay[];
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60 D_0071A054[];
extern Row60 D_0071A073[];
extern Row60S D_0071A06E[];

/* Probes ahead of the actor; on a hit it records the target point and turns toward it, otherwise it routes to the
   category's default state.
   File 2 only. */
void Zombie_ApproachObstacleStart(Thing *t) {
    Vec3 c;
    Vec3 b;
    Vec3 a;

    t->act[2]++;
    a.y = 110.0f;
    a.z = 150.0f;
    a.x = 0.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, &a, t->rot[1], &c, &b) == 1) {
        Vec3_Scale(&b.x, &b.x, 20.0f);
        func_003404F0(((ThingF2Route *)t)->route, &c.x, &b.x);
        t->unk9A = func_00346C50(t->pos, &c.x);
    } else {
        Enemy_EndAction(t);
        return;
    }
    Zombie_SetMotionBlend(t, 2, 0);
    activate_actor_animation_track_banks((DrawObjFull *)t);
    t->unkC37 = 0;
}

/* Reappearance tick (act[2] 0, 1, 5): parks the actor at its row's stored position, then, when the room owner
   allows and the slot is free, refills hp, shows it and enters state 1 with the saved action 0x18.
   File 2 only. */
void Zombie_Reappear(Thing *t) {
    t->enemyFlags |= 0x201;
    t->noHitTimer = 0xFF;
    gEnemySetsDead[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 0;
        t->visible = 0;
        Enemy_ForgetTargets(t);
        Zombie_SetMotionBlend(t, 0, 0);
        t->pos[0] = D_0071A040[t->set].v;
        t->pos[1] = D_0071A044[t->set].v;
        t->pos[2] = D_0071A048[t->set].v;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (Enemy_IsRunByThisMachine(t)) {
            if (gEnemySetTimer[t->set] == 0xFF) {
                gEnemySetsDead[t->set * 0x60] = 0;
                t->hp = t->maxHp;
                t->visible = 1;
                t->knockDown = 0;
                Enemy_EnterState(t, 1, 0x18);
            }
        }
        break;
    case 5:
        t->act[2] = 1;
        t->visible = 0;
        break;
    }
}

/* Fade-out tick (act[2] 0 to 3 and 5): starts motion 0x13, counts 20 frames, then lowers the colour bytes by 8 per
   frame until zero and hides the actor.
   File 2 only. */
void Zombie_FadeOutBody(Thing *t) {
    u8 c;

    t->moveFlags = 4;
    t->enemyFlags |= 0x201;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 8;
    gEnemySetsDead[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 0x14;
        Enemy_ForgetTargets(t);
        Zombie_SetMotionBlend(t, 0x13, 0);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++;
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++;
            t->visible = 0;
            reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(t);
        } else {
            t->color[0] -= 8;
        }
        c = t->color[0];
        t->color[2] = c;
        t->color[1] = c;
        t->color[3] = c;
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    case 5:
        t->act[2] = 3;
        t->visible = 0;
        Zombie_SetMotionBlend(t, 0x13, 0);
        break;
    }
}

/* The zombie waits out of play for a new place in its first waiting step, running the part of the wait it is in.
   File 2 only. */
void Zombie_RunWaitStepA(Thing *t) {
    t->moveFlags = 4;
    t->enemyFlags |= 0x201;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 8;
    gEnemySets[t->set].dead &= 0xF7;
    jtbl_00726C20[t->act[2]](t);
}

/* The zombie forgets everyone and lies down for 20 frames in its first lying motion.
   File 2 only. */
void Zombie_LieDownA(Thing *t) {
    t->act[2]++;
    t->timer1 = 20;
    Enemy_ForgetTargets(t);
    if (t->act[3] != 0) {
        Zombie_SetMotionBlend(t, 0x12, 0);
    } else {
        Zombie_SetMotion(t, 0x12, 0);
    }
}

/* The zombie waits out of play for a new place in its second waiting step, the same as the first with its second
   lying motion.
   File 2 only. */
void Zombie_RunWaitStepB(Thing *t) {
    t->moveFlags = 4;
    t->enemyFlags |= 0x201;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 8;
    gEnemySets[t->set].dead &= 0xF7;
    jtbl_00726C40[t->act[2]](t);
}

/* The zombie forgets everyone and lies down for 20 frames in its second lying motion.
   File 2 only. */
void Zombie_LieDownB(Thing *t) {
    t->act[2]++;
    t->timer1 = 20;
    Enemy_ForgetTargets(t);
    if (t->act[3] != 0) {
        Zombie_SetMotionBlend(t, 0x13, 0);
    } else {
        Zombie_SetMotion(t, 0x13, 0);
    }
}

/* Hidden-actor wait (act[2] 0 to 2): copies the record's row values, keeps the actor hidden until its row is set,
   waits the row's seconds, then saves the state and enters state 7/6.
   File 2 only. */
void Zombie_WaitThenEnterByDoor(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 0;
        t->visible = 0;
        D_0071A054[t->set].v = D_0071A073[t->set].v;
        D_0071A06E[t->set].v = gEnemySetsStartDelay[t->set].v % 8;
        Zombie_SetMotionBlend(t, 0, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        t->visible = 0;
        if (gEnemySetsReleased[t->set].v != 0) {
            t->act[2]++;
            secs = gEnemySetsStartDelay[t->set].v;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 7, 4);
        }
        break;
    }
}

/* The zombie waits hidden at its set's place until the set releases it, then plays the motion of the door it stands
   at, or starts its first action.
   File 2 only. */
void Zombie_WaitForRelease(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 0;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(
            1, gEnemySets[t->set].unk43a, (struct DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        Zombie_SetMotionBlend(t, 0x32, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 > 0) {
            return;
        }
        t->act[2]++;
        t->doorPending = 0;
        t->doorAction = 0;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(
            1, gEnemySets[t->set].unk43a, (struct DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        if (t->doorPending == 0) {
            return;
        }
        switch (t->doorAction) {
        case 1:
        case 3:
        case 5:
            Actor_StartDoorModelProgram(t, t->doorModel);
            Zombie_SetMotionBlend(t, 0, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            return;
        case 2:
        case 4:
        case 6:
            Actor_StartDoorModelProgram(t, t->doorModel);
            Zombie_SetMotionBlend(t, 0, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            return;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->noHitTimer = 0;
            Enemy_SaveStateAndEndAction(t);
        }
        return;
    }
}


/* The zombie plays its two leaving motions, waits for its set to release it, sets the event flag its parameters name
   and goes on to its next action.
   File 2 only. */
void Zombie_SetFlagAndLeave(Thing *t) {
    s32 id;
    u8 flag;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        Zombie_SetMotionBlend(t, 0x32, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x33, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, (u32)t->params[7] / 10.0f);
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 3:
        t->enemyFlags &= ~8;
        tick_actor_animation_tracks_candidate(t, (u32)t->params[7] / 10.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            id = t->params[5];
            if (id != 0) {
                flag = id;
                if (!EvFlag_IsSet(flag)) {
                    EvFlag_PutAsOurs(flag, 1);
                }
            }
            Zombie_SetMotionBlend(t, 0x37, 0);
        }
        break;
    case 4:
        t->act[2]++;
        /* fall through */
    case 5:
        t->enemyFlags &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(
                t, 4, 0xC);
        }
        break;
    case 6:
        t->enemyFlags &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(
                t, 4, 0xC);
        }
        break;
    }
}


/* Hides the actor until its record row is set and the row's seconds pass, then plays motion 0x14 and motion 0x37
   and enters state 4/0xC.
   File 2 only. */
void Zombie_HideThenGetUp(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (gEnemySetsReleased[t->set].v != 0) {
            t->act[2]++;
            secs = gEnemySetsStartDelay[t->set].v;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->visible = 1;
            Zombie_SetMotionBlend(t, 0x14, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x37, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            Enemy_EnterState(t, 4, 0xC);
        }
        break;
    }
}

/* The zombie waits hidden for its set's delay, plays four motions in turn, sets the event flag its parameters name
   and goes on to its next action.
   File 2 only. */
void Zombie_RunMotionChain(Thing *t) {
    u8 flag;
    u32 word;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        t->unkC37 = 0;
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->visible = 1;
            Zombie_SetMotionBlend(t, 0x14, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 3, 0);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x32, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            t->timer1 = t->params[6] * 60 / gFrameStep;
            Zombie_SetMotionBlend(t, 0x33, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 5:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            flag = t->params[5];
            word = gEventFlags[flag >> 5];
            if (!(word & (1U << (flag & 0x1F)))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            Zombie_SetMotionBlend(t, 0x37, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 6:
        t->enemyFlags &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            Enemy_ClearAndSendEvent(t, 0);
            Enemy_EnterState(
                t, 4, 0xC);
        }
        break;
    }
}


/* The zombie waits hidden until its set releases it, then walks to the route point its parameters name with one of
   four motions and hides again; a flag already set skips the walk.
   File 2 only. */
void Zombie_WalkToRoutePoint(Thing *t) {
    RouteMotions motions = D_0023AE18;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (t->params[5] != 0 && EvFlag_IsSet(t->params[5])) {
            t->act[2] = 2;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->visible = 1;
            Nav_GetNodePos((f32 *)t->goalPos, t->params[6]);
            Zombie_SetMotionBlend(t, motions.id[t->params[7] & 3], 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        Enemy_TurnTowardPoint(t, (f32 *)t->goalPos, t->turnSpeed);
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (Enemy_IsPointWithinRange((f32 *)t->goalPos, t->pos, 50.0f) != 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->visible = 0;
        break;
    }
}


/* The zombie waits hidden until its set releases it, then appears and waits for an event flag, which starts its
   fall; a flag already set skips all of it.
   File 2 only. */
void Zombie_DropOnFlag(Thing *t) {
    Vec3 step = D_006E5680;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2] = 4;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->visible = 1;
            Zombie_SetMotionBlend(t, 0x33, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x37, 0);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 2.5f);
        if (!(t->motionTracks[0].frame < 54.0f)) {
            t->act[2]++;
            t->timer1 = t->params[7] * 60 / gFrameStep;
            t->accel[1] = -8.0f;
        }
        break;
    case 3:
        t->pos[1] += t->accel[1];
        if (t->pos[1] <= (f32)-10000) {
            t->pos[1] = (f32)-10000;
        }
        t->accel[1] -= D_00239E70;
        if (t->accel[1] <= -300.0f) {
            t->accel[1] = -300.0f;
        }
        flvecRotY(&step.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += step.x;
        t->pos[2] += step.z;
        if (t->motionTracks[0].frame < 90.0f) {
            tick_actor_animation_tracks_candidate(t, D_00239E74);
        }
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->visible = 0;
        }
        break;
    case 4:
        t->visible = 0;
        break;
    }
}


/* The zombie waits hidden for a scene flag, plays three motions with a visual effect, then fades out and hides.
   File 2 only. */
void Zombie_FadeOutAfterMotions(Thing *t) {
    u8 shade;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0048FE74[0] & 0x400) {
            t->act[2]++;
            t->visible = 1;
            t->unkC2B = 0x11;
            gEnemySets[t->set].hiddenStep = t->unkC2B;
            Zombie_SetMotionBlend(t, 0x1E, 0);
        }
        break;
    case 1:
        t->act[2]++;
        t->timer1 = 15;
        t->timer0 = 0;
        /* falls through */
    case 2:
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->timer1 = 138;
            Zombie_SetMotionBlend(t, 0x21, 0);
        } else if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->timer0++;
            if (t->timer0 & 1) {
                Zombie_SetMotionBlend(t, 0x1F, 0);
            } else {
                Zombie_SetMotionBlend(t, 0x1E, 0);
            }
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x12, 0);
        } else if (t->timer1 != 0 && !(t->motionTracks[0].frame < t->timer1)) {
            t->timer1 = 0;
            Zombie_ShowBiteEffect(t);
        }
        break;
    case 4:
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++;
            t->visible = 0;
            reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(t);
        } else {
            t->color[0] -= 8;
        }
        shade = t->color[0];
        t->color[2] = shade;
        t->color[1] = shade;
        t->color[3] = shade;
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 5:
        t->visible = 0;
        break;
    }
}

/* The zombie waits hidden for an event flag and a delay, then drops to the floor and plays its landing motions; a
   flag already set skips all of it.
   File 2 only. */
void Zombie_DropToFloor(Thing *t) {
    f32 floor;
    u8 kind;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2] = 7;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->visible = 1;
            Zombie_SetMotionBlend(t, 0, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2]++;
            t->timer1 = t->params[6] * 60 / gFrameStep;
            Zombie_SetMotionBlend(t, 3, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x35, 0);
        }
        break;
    case 3:
        t->noFloor = 1;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->motionTracks[0].frame < 40.0f)) {
            t->act[2]++;
            t->accel[1] = -12.0f;
        }
        break;
    case 4:
        t->noFloor = 1;
        if (t->motionTracks[0].frame < 50.0f) {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        t->pos[1] += t->accel[1];
        if (t->pos[1] <= floor) {
            t->act[2]++;
            t->pos[1] = floor;
        }
        t->accel[1] -= 4.5f;
        if (t->accel[1] <= -300.0f) {
            t->accel[1] = -300.0f;
        }
        break;
    case 5:
        t->noFloor = 0;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x13, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 6:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 7:
        t->visible = 0;
        break;
    }
}


/* Wait step (act[2] 0 to 2): keeps the actor hidden until its record row is set, waits the row's number of seconds,
   then enters state 2/0xB.
   File 2 only. */
void Zombie_WaitThenAttackIn(Thing *t) {
    s16 secs;

    t->moveFlags = 0xD;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++;
    case 1:
        t->visible = 0;
        if (gEnemySetsReleased[t->set].v != 0) {
            t->act[2]++;
            secs = gEnemySetsStartDelay[t->set].v;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->visible = 1;
            t->act[0] = 2;
            t->act[1] = 0xB;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
