/* FILE 2 ONLY | game > enemies > zombie > zombie_11_f2.c */
/* Zombie (type 1). */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_f2.h"
#include "actord.h"
#include "actorm.h"
#include "enemy.h"
#include "ver.h"

void Enemy45_SetStep(Thing *t, s32 act, s32 step);
void func_005E94F0(Thing *t, s32 a, s32 b);
s8 tick_actor_animation_tracks_candidate(Thing *o, f32 speed);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Enemy_EndAction(Thing *t);
void Nav_GetNodePos(u8 *route, u8 node);
void activate_actor_animation_track_banks(Thing *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
s32 Enemy_SwitchTargetToAttacker(Thing *t, u8 chance);
void func_00688410(Thing *t);
void func_00688440(Thing *t, s32 a);
void Enemy45_GoIdle();
void func_005E8EF0(Thing *t);
void Enemy_SetFullColour();
extern s32 gMenuPad[];    /* the pad's buttons */
extern void (*D_0071CDE0[])(Thing *t);
void Enemy_EnterState(Thing *t, s32 act,
    s32 step);
s32 Enemy_TurnYawLimited(Thing *t, s16 turn, s16 step);
void move_actor_by_rotated_offset(Thing *t, f32 x, f32 *pos, void *table);

extern u8 D_0071CD50[];
extern u8 D_007267C8[];
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
extern u8 D_0071A054[];
s32 Enemy_IsRunByThisMachine(Thing *t);
void Enemy45_SetStepTimers();

/* File 2's Thing, as far as the pushes go (File 1 has them 0x20 bytes earlier; thing.h's File 2 layout puts them 8
   bytes too low). */
typedef struct {
    u8 unk0[0xD18];
    ThingPush pushA; /* 0xD18 */
    ThingPush pushB; /* 0xD2A */
    u8 unkD3C;
    s8 unkD3D;
} ThingPushes;

void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(ThingPushes *t, u8 arg, ThingPush *k);
typedef struct {
    u16 v[2];
} List2;
extern List2 D_0023AE58;
extern List2 D_0023AE5C;
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, void *list);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);

typedef struct {
    u8 pad0[0xC60];
    Vec3 nav;
} NavView;
extern s8 D_006E5230[];
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
s32 func_00346C50(f32 *from, f32 *to);

/* The members of a File 2 thing that thing.h places elsewhere. */
typedef struct {
    u8 pad0[0xC48];
    u8 owner; /* 0xC48 */
    u8 padC49[0xC5C - 0xC49];
    f32 speed; /* 0xC5C */
    u8 route[12]; /* 0xC60: the route point, three floats */
    u8 padC6C[0xDB0 - 0xC6C];
} ThingF2Route;
extern void (*D_007266B0[])(Thing *);
void Enemy_SaveStateAndEndAction(Thing *t);
extern u8 gFrameStep;

/* One byte of a table of 0x60-byte rows. */
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;

extern u8 gFrameStep;           /* frames per game frame (1, or 2 at 30 fps) */
extern Row60 gEnemySetsStartDelay[];
extern Row60 gEnemySetsReleased[];
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);

extern EnemySet gEnemySets[];

void f2_func_0067C2D0(Enemy *t);
void func_0067C1C0(Enemy *t);
void func_0067C260(Enemy *t);
void func_0067C340();
void func_0067C3A0();

/* Heading offsets when the zombie has a clear path to its target. */
s16 D_006E5330[8] = { 0, 0, 0, 0, 0x1000, 0x1000, -0x1000, -0x1000 };

void (*jtbl_00726BE0[5])(Enemy *) = {
    (void (*)(Enemy *))func_0067C1C0, (void (*)(Enemy *))func_0067C260, (void (*)(Enemy *))f2_func_0067C2D0,
    (void (*)(Enemy *))func_0067C340, (void (*)(Enemy *))func_0067C3A0,
};

extern unsigned char func_005E78B0[];
void Enemy45_DoorRecheck(Enemy *t);
void Enemy45_DoorWaitStart(Enemy *t);
void Enemy45_OpenDoorStart();
void Enemy45_TurnToDoor(Enemy *t);
void Enemy45_WalkToDoor();
void Enemy45_WalkToDoorStart();
void Zombie_DropOnFlag();
void Zombie_DropToFloor();
void Zombie_EndActionStep();
void Zombie_EnterHoldPose();
void Zombie_FadeOutAfterMotions();
void Zombie_HideThenGetUp();
void Zombie_HideThenWalkAndGetUp();
void Zombie_IdleUntilSetReleased();
void Zombie_LieThenStart(Enemy *t);
void Zombie_LieThenStartOtherPose(Enemy *t);
void Zombie_RunMotionChain();
void Zombie_SetFlagAndLeave();
void Zombie_ShowAndWalk();
void Zombie_StandThenRaiseFlag();
void Zombie_StandThenStart();
void Zombie_StayHidden(ActorF2 *a);
void Zombie_WaitForEventThenLeave();
void Zombie_WaitForRelease();
void Zombie_WaitForSetThenDown();
void Zombie_WaitForSetThenDownVariant();
void Zombie_WaitForSetThenGetUp();
void Zombie_WaitForSetThenReach();
void Zombie_WaitForSetThenStand();
void Zombie_WaitForSetThenWalk();
void Zombie_WaitHiddenThenLieStill(Enemy *t);
void Zombie_WaitStandingThenWalkIn();
void Zombie_WaitThenAppear();
void Zombie_WaitThenAttackIn();
void Zombie_WaitThenDropIn();
void Zombie_WaitThenEnterByDoor();
void Zombie_WaitThenSlowWalkIn();
void Zombie_WaitThenWalkIn();
void Zombie_WalkToRoutePoint();
void advance_substep_and_start_tracks();
void func_005E6CB0();
void func_005E7CA0(Enemy *t);
void func_005E7D40();
void func_005E7DB0(Enemy *t);
void func_005E7E20(Enemy *t);
void func_0067F170();
void func_0067F330();
void func_0067F4E0();
void func_0067FE80();
void func_0067FE90();
void func_0067FEE0();
void func_006825F0();
void func_006829C0(Enemy *t);

/* Door sequence while down. */
void (*D_0071CDE0[13])(Enemy *t) = {
    (void (*)(Enemy *t))advance_substep_and_start_tracks, (void (*)(Enemy *t))Enemy45_TurnToDoor,
    (void (*)(Enemy *t))func_005E78B0, (void (*)(Enemy *t))Enemy45_OpenDoorStart, (void (*)(Enemy *t))func_005E6CB0,
    (void (*)(Enemy *t))Enemy45_DoorWaitStart, (void (*)(Enemy *t))func_005E7CA0, (void (*)(Enemy *t))func_005E7D40,
    (void (*)(Enemy *t))func_005E7DB0, (void (*)(Enemy *t))func_005E7E20, (void (*)(Enemy *t))Enemy45_DoorRecheck,
    (void (*)(Enemy *t))Enemy45_WalkToDoorStart, (void (*)(Enemy *t))Enemy45_WalkToDoor,
};

/* Waiting and entering. */
void (*D_007266B0[50])(Enemy *) = {
    (void (*)(Enemy *))Zombie_IdleUntilSetReleased, (void (*)(Enemy *))Zombie_IdleUntilSetReleased,
    (void (*)(Enemy *))Zombie_WaitThenEnterByDoor, (void (*)(Enemy *))Zombie_WaitForRelease,
    (void (*)(Enemy *))Zombie_WaitForSetThenGetUp, (void (*)(Enemy *))Zombie_WaitForSetThenDown,
    (void (*)(Enemy *))Zombie_WaitForSetThenStand, (void (*)(Enemy *))Zombie_WaitForSetThenDownVariant,
    (void (*)(Enemy *))func_0067F170, (void (*)(Enemy *))func_0067F330, (void (*)(Enemy *))func_0067F4E0,
    (void (*)(Enemy *))Zombie_SetFlagAndLeave, (void (*)(Enemy *))Zombie_WaitForSetThenWalk,
    (void (*)(Enemy *))Zombie_WaitForSetThenReach, (void (*)(Enemy *))Zombie_WaitThenWalkIn,
    (void (*)(Enemy *))func_0067FE80, (void (*)(Enemy *))func_0067FE90, (void (*)(Enemy *))Zombie_StayHidden,
    (void (*)(Enemy *))func_0067FEE0, (void (*)(Enemy *))Zombie_WaitThenAppear,
    (void (*)(Enemy *))Zombie_HideThenGetUp, (void (*)(Enemy *))Zombie_RunMotionChain,
    (void (*)(Enemy *))Zombie_EnterHoldPose, (void (*)(Enemy *))Zombie_ShowAndWalk,
    (void (*)(Enemy *))Zombie_WaitForEventThenLeave, (void (*)(Enemy *))Zombie_WaitStandingThenWalkIn,
    (void (*)(Enemy *))Zombie_WaitHiddenThenLieStill, (void (*)(Enemy *))Zombie_WalkToRoutePoint,
    (void (*)(Enemy *))Zombie_DropOnFlag, (void (*)(Enemy *))Zombie_WaitThenSlowWalkIn,
    (void (*)(Enemy *))Zombie_FadeOutAfterMotions, (void (*)(Enemy *))Zombie_EndActionStep,
    (void (*)(Enemy *))Zombie_DropToFloor, (void (*)(Enemy *))Zombie_HideThenWalkAndGetUp,
    (void (*)(Enemy *))Zombie_WaitThenDropIn, (void (*)(Enemy *))Zombie_WaitThenAttackIn,
    (void (*)(Enemy *))Zombie_StandThenRaiseFlag, (void (*)(Enemy *))Zombie_StandThenStart,
    (void (*)(Enemy *))Zombie_LieThenStart, (void (*)(Enemy *))Zombie_LieThenStartOtherPose,
    (void (*)(Enemy *))func_006825F0, (void (*)(Enemy *))func_006829C0, (void (*)(Enemy *))Zombie_EndActionStep,
    (void (*)(Enemy *))Zombie_EndActionStep, (void (*)(Enemy *))Zombie_EndActionStep,
    (void (*)(Enemy *))Zombie_EndActionStep, (void (*)(Enemy *))Zombie_EndActionStep,
    (void (*)(Enemy *))Zombie_EndActionStep, (void (*)(Enemy *))Zombie_EndActionStep,
    (void (*)(Enemy *))Zombie_EndActionStep,
};

/* File 2 only. */
static inline s32 IdS32(s32 v) {
    return v;
}

/* Plays motion 3, turns the actor half a turn and plays motion 4, then moves it to action 1, substate 2.
   File 2 only. */
void func_005E6180(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        func_005E94F0(t, 3, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] += -0x8000;
            func_005E94F0(t, 4, 0);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            Enemy45_SetStep(t, 1, 2);
        }
        break;
    }
}

/* Plays motion 7 with bit 0 of the byte at 0x115 cleared, then sets it again and moves the actor to action 1,
   substate 2.
   File 2 only. */
void func_005E6280(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        func_005E94F0(t, 7, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            Enemy45_SetStep(t, 1, 2);
        }
        break;
    }
}

/* Shows the actor and binds its cached target, plays one of two motions, then routes the actor by its health when
   the animation ends.
   File 2 only. */
void Enemy45_Hurt(Thing *t) {
    t->visible = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
        if (FIELD(t, u8, 0xB37) == 0) {
            func_005E94F0(t, 0xB, 0);
        } else {
            func_005E94F0(t, 0xC, 0);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                Enemy45_SetStep(t, 4, 0);
            } else if (Enemy_TakeNoticedTarget(t, 0x1B)) {
                func_005E8EF0(t);
            } else {
                Enemy45_GoIdle(t);
            }
        }
        break;
    }
}

/* Runs the handler for the actor's current phase, then sets its flags (unk54A to 0xF, 0x200 in
   unkC94) and its byte 0x32 to 0xFF.
   File 2 only. */
void func_005E6C50(Thing *t) {
    D_0071CDE0[t->act[2]](t);
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x200;
    t->noFloor = 0;
}

/* Turns the actor to its door heading (next phase when done) and moves it toward the door's standing place.
   File 2 only. */
void Enemy45_TurnToDoor(Thing *t) {
    t->moveFlags = 4;
    t->unkC82 = 1;
    if (Enemy_TurnYawLimited(t, t->standHeading - t->rot[1], 0x800)) {
        t->act[2]++;
    }
    move_actor_by_rotated_offset(t, 5.0f, (f32 *)((u8 *)t + 0xABC), D_0071CD50);
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, moves to the next phase and
   starts motion 0.
   File 2 only. */
void Enemy45_DoorWaitStart(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->act[2]++;
    func_005E94F0(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Sets the actor's flags, ticks its animation and moves it to its next step by the state of its door (0xAD0).
   File 2 only. */
void func_005E7CA0(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)t->doorId)) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 4:
        t->act[2]++;
        break;
    case 5:
        break;
    }
}

/* Sets the actor's flags, steps the animation and, when a countdown ends, jumps to phase 3.
   File 2 only. */
void func_005E7DB0(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        t->act[2] = 3;
    }
}

/* Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, moves to the next phase and
   starts motion 0.
   File 2 only. */
void func_005E7E20(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->act[2]++;
    func_005E94F0(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Sets the actor's flags, ticks its animation and moves it to its next step by the state of its door (0xAD0).
   File 2 only. */
void Enemy45_DoorRecheck(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)t->doorId)) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 5:
        break;
    case 4:
    default:
        t->act[2] = 0xB;
        break;
    }
}

/* Shows the actor, starts motion 1 and a 40-frame wait and sends its route from the nearest node, then moves it on when
   the wait ends.
   File 2 only. */
void Enemy45_ReturnWalking(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->timer1 = 0x28;
        func_005E94F0(t, 1, 0);
        activate_actor_animation_track_banks(t);
        FIELD(t, u8, 0xC48) = 0;
        Nav_GetNodePos((u8 *)t + 0xC60, (u8)flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
        Enemy_SetFullColour(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy45_GoIdle(t);
        }
        break;
    }
}

/* Shows the actor, plays motion 0xD and sends its route from the nearest node, then moves it on when the motion
   ends.
   File 2 only. */
void func_005E8CB0(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005E94F0(t, 0xD, 0);
        FIELD(t, u8, 0xC48) = 0;
        Nav_GetNodePos((u8 *)t + 0xC60, (u8)flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
        Enemy_SetFullColour(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy45_GoIdle(t);
        }
        break;
    }
}

/* Saves the actor's action and moves it to action 1, substate 0 or 3, by whether its room owner is this player.
   File 2 only. */
void Enemy45_GoWatchTarget(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!Enemy_IsRunByThisMachine(t)) {
        t->act[0] = 1;
        t->act[1] = 0;
        Enemy45_SetStepTimers(t);
    } else {
        t->act[0] = 1;
        t->act[1] = 3;
        Enemy45_SetStepTimers(t);
        t->tellOthers = 1;
    }
}

/* Saves the actor's action and substate, enters a new action and substate and sets its control value (0x20 in
   action 10, 1 otherwise).
   File 2 only. */
void Enemy45_SetStep(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy45_SetStepTimers(t);
    if ((u8)act == 10) {
        t->tellOthers = 0x20;
    } else {
        t->tellOthers = 1;
    }
}

/* Applies t's two pushes; they last only one frame unless 0xD3D is set.
   File 2 only. */
void Enemy45_ApplyPushes(ThingPushes *t) {
    if (t->pushA.v != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(t, t->pushA.arg, &t->pushA);
    }
    if (t->pushB.v != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(t, t->pushB.arg, &t->pushB);
    }
    if (t->unkD3D == 0) {
        t->pushA.v = 0;
        t->pushB.v = 0;
    }
}

/* Starts the actor's approach: heads for the target, or for a route point when something blocks the line to it, and
   plays motion 2 for a turn of a quarter or more, motion 3 otherwise.
   File 2 only. */
void Zombie_ChaseAroundStart(Thing *t) {
    Vec3 from;
    Vec3 to;
    s32 hit;
    Thing *p;
    s32 d;
    s16 diff;
    s32 col;
    s32 row;

    p = t->target;
    t->act[2]++;
    ((ThingF2Route *)t)->speed = 1.5f;
    from = *(Vec3 *)t->pos;
    to = *(Vec3 *)p->pos;
    from.y += 20.0f;
    to.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
        t->hasGoal = 1;
        t->nextNode = Nav_NextPoint(&((NavView *)t)->nav, (Vec3 *)p->pos, (Vec3 *)t->pos);
        /* match: the route point again, by address: through the view the compiler keeps one copy and the bytes differ. */
        d = func_00346C50(t->pos, (f32 *)((u8 *)t + 0xC60));
    } else {
        t->hasGoal = 0;
        d = t->targetAngle + t->rot[1] + D_006E5330[t->timer0];
    }
    t->timer2 = d;
    diff = t->timer2 - t->rot[1];
    if (diff >= 0x4000 || diff < -0x3FFF) {
        Zombie_SetMotionBlend(t, 2, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
    } else {
        Zombie_SetMotionBlend(t, 3, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 1;
    }
    col = (t->timer1 >> 8) & 7;
    row = t->unkBA7;
    t->timer0 = D_006E5230[col + row * 8];
    t->timer1 = (u8)t->timer1;
}

/* When the actor's animation reaches its end, hands the actor on to its next action.
   File 2 only. */
void func_006776A0(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        Enemy_EndAction(t);
    }
}

/* Moves the actor to its next sub-step and sets its timer at 0x10 to a second.
   File 2 only. */
void Zombie_SecondGrabStart(ActorF2 *a) {
    a->act[2]++;
    a->timer2 = 60 / gFrameStep;
    a->unkC9E = 1;
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x29 with a count of 4.
   File 2 only. */
void func_0067A200(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x29, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Moves the actor to its next sub-step and sets its timer at 0x10 to a second.
   File 2 only. */
void Zombie_ThirdGrabStart(ActorF2 *a) {
    a->act[2]++;
    a->timer2 = 60 / gFrameStep;
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x25 with a count of 4.
   File 2 only. */
void func_0067A8F0(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x25, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41.
   File 2 only. */
void Zombie_TurnGrabHalfTurn(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += -0x8000;
        Zombie_SetMotion(t, 0x41, 0);
    }
}

/* Moves the actor to its next sub-step and sets its timer at 0x10 to a second.
   File 2 only. */
void Zombie_PlacedGrabStart(ActorF2 *a) {
    a->act[2]++;
    a->timer2 = 60 / gFrameStep;
}

/* Starts one of two turning motions by whether the target lies behind the actor.
   File 2 only. */
void Zombie_TurnAttackStart(Thing *t) {
    s16 yaw;

    t->timer2 = t->targetAngle + t->rot[1];
    yaw = t->targetAngle;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x40, 0);
    } else {
        t->act[2] += 3;
        Zombie_SetMotionBlend(t, 0x1A, 0);
    }
    t->parts[33] &= 0xFE;
    t->enemyFlags &= ~0x20;
}

/* When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41.
   File 2 only. */
void Zombie_TurnAttackHalfTurn(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += -0x8000;
        Zombie_SetMotion(t, 0x41, 0);
    }
}

/* When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and restores its start state.
   File 2 only. */
void func_0067C150(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        Enemy_SaveStateAndEndAction(t);
    }
}

/* When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41.
   File 2 only. */
void func_0067C260(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += -0x8000;
        Zombie_SetMotion(t, 0x41, 0);
    }
}

/* Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1B.
   File 2 only. */
void f2_func_0067C2D0(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->layers[0].frame >= 12.0f) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x1B, 0);
    }
}

/* Starts motion 0x3F, then routes the actor to its authority handler when the animation ends.
   File 2 only. */
void func_0067CD10(Thing *t) {
    t->moveFlags = 0xD;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] |= 1;
        Zombie_SetMotionBlend(t, 0x3F, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EndAction(t);
        }
        break;
    }
}

/* Runs the actor's handler for its current substate and marks it with flag 0x100.
   File 2 only. */
void Zombie_WaitToAppear(Thing *t) {
    D_007266B0[t->act[1]](t);
    t->enemyFlags |= 0x100;
}

/* Hides the actor: its flags at 0x546 become 0x1F, its bytes 0x32 and 0xBBD 0xFF and 1, and bits 0, 3 and 9 of 0xCB0
   are set.
   File 2 only. */
void Zombie_StayHidden(ActorF2 *a) {
    a->visible = 0;
    a->moveFlags = 0x1F;
    a->noHitTimer = 0xFF;
    a->noFloor = 1;
    a->enemyFlags |= 0x201;
    a->enemyFlags |= 8;
}

/* Hidden wait: after the row's seconds it shows the actor on motion 0x2F at a random frame (0 to 69); when its
   timer ends it enters state 1/0xC.
   File 2 only. */
void Zombie_WaitHiddenThenLieStill(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 6;
        t->visible = 0;
    case 1:
        if (gEnemySetsReleased[t->set].v != 0) {
            t->act[2]++;
            t->visible = 1;
            secs = gEnemySetsStartDelay[t->set].v;
            t->timer1 = secs * 0x3C / gFrameStep;
            Zombie_SetMotionFromFrame(t, 0x2F, 0, (f32)(random_number(1) % 70));
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_ClearAndSendEvent(t, 0);
            t->act[0] = 1;
            t->act[1] = 0xC;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Shows the actor in motion 0x13 until its enemy set is triggered, then counts down the set's wait and moves it to
   action 1, substate 0x22.
   File 2 only. */
void Zombie_LieThenStart(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        Zombie_SetMotion(t, 0x13, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            t->act[0] = 1;
            t->act[1] = 0x22;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Shows the actor in motion 0x12 until its enemy set is triggered, then counts down the set's wait and moves it to
   action 1, substate 0x23.
   File 2 only. */
void Zombie_LieThenStartOtherPose(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        Zombie_SetMotion(t, 0x12, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            t->act[0] = 1;
            t->act[1] = 0x23;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Plays motion 0 and switches func_00688440's per-frame work on and off with pad button 0x100; switching it off runs
   func_00688410 and starts motion 2, then 0.
   File 2 only. */
void func_006829C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0, 0);
        activate_actor_animation_track_banks(t);
        t->timer1 = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (gMenuPad[0] & 0x100) {
            if ((t->timer1 ^= 1) == 0) {
                func_00688410(t);
                Zombie_SetMotion(t, 2, 0);
                Zombie_SetMotion(t, 0, 0);
            }
        }
        if (t->timer1 != 0) {
            func_00688440(t, 1);
        }
        break;
    }
}

/* Turns the actor to the heading at 0xAC8 (next phase when done) and moves it toward the point at 0xD60.
   File 2 only. */
void Zombie_WalkToDoorSpot(Thing *t) {
    t->moveFlags = 4;
    t->unkC82 = 1;
    if (Enemy_TurnYawLimited(t, t->standHeading - t->rot[1], 0x800)) {
        t->act[2]++;
    }
    move_actor_by_rotated_offset(t, 5.0f, (f32 *)((u8 *)t + 0xD60), D_007267C8);
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Sets the actor's control value to 14, moves to the next phase and starts motion 0.
   File 2 only. */
void Zombie_DoorWaitStart(Thing *t) {
    t->moveFlags = 0xE;
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Ticks the actor's animation and moves it to its next step by the state of its door (0xAD0).
   File 2 only. */
void func_00682F30(Thing *t) {
    t->moveFlags = 0xE;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)t->doorId)) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 4:
        t->act[2]++;
        break;
    case 5:
        break;
    }
}

/* Sets the actor's flags, steps the animation and, when a countdown ends, jumps to phase 3.
   File 2 only. */
void func_00683030(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        t->act[2] = 3;
    }
}

/* Moves to the next phase and starts motion 0x32.
   File 2 only. */
void func_006830A0(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0x32, 0);
}

/* Moves to the next phase and starts motion 0.
   File 2 only. */
void Zombie_DoorStandStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Moves the enemy to its next step by the state of the door its enemy set names (D_0071A054).
   File 2 only. */
void Zombie_EntryDoorCheck(Thing *t) {
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[t->set * 0x60])) {
    case 1:
    case 6:
        t->act[2] = 0xB;
        break;
    case 4:
        t->act[2] = 5;
        break;
    case 5:
        break;
    }
}

/* Moves to the next phase, sets a 30-frame countdown, selects the scene matrix program and starts motion 0.
   File 2 only. */
void func_00683DB0(Thing *t) {
    t->act[2]++;
    FIELD(t, u8, 0xD92) = 1;
    t->timer1 = 0x1E;
    Actor_StartDoorModelProgram(t, (u8)t->doorModel);
    Zombie_SetMotionBlend(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Steps the animation and, when a countdown runs out, jumps to phase 11.
   File 2 only. */
void func_00683E10(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        t->act[2] = 0xB;
    }
}

/* Moves to the next phase and starts motion 0x32.
   File 2 only. */
void func_00683E60(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0x32, 0);
}

/* Steps the animation and, when a countdown ends, enters state 1.
   File 2 only. */
void Zombie_AppearAtDoorWait(Thing *t) {
    t->moveFlags = 0xC;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        Enemy_EnterState(t, 1, 1);
    }
}

/* Puts the actor in action 1, step 0x17.
   File 2 only. */
void Zombie_ChooseFollowRoute(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x17;
}

/* Saves the actor's previous state and enters state 1 with parameter 4.
   File 2 only. */
void Zombie_ChooseChase(Thing *t) {
    Enemy_EnterState(t, 1, 4);
}

/* Picks the actor's next substate at random from one of two lists and plays a sound.
   File 2 only. */
void Zombie_PickStagger(Thing *t) {
    List2 a;
    List2 b;
    s32 r;
    s32 d;
    s32 v;

    if (FIELD(t, u8, 0xB37) == 0) {
        a = D_0023AE58;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &a);
    } else {
        b = D_0023AE5C;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &b);
    }
    switch (r) {
    case 0x140:
        d = 4;
        v = 0;
        break;
    case 0x141:
        d = 4;
        v = 1;
        break;
    default:
        t->act[0] = 1;
        d = 0;
        v = 0;
        break;
    }
    t->act[1] = d;
    t->act[3] = v;
    if (t->parts[74] == 0) {
        request_spatial_actor_sound_bank12(t, 0xA, 0);
    }
}

/* Whether the actor is in action 3 at step 2, 3, 4, 5, 7 or 9 (File 2 numbers its steps one higher from step 5 on).
   File 2 only. */
static s32 Zombie_IsInHitStep(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 3) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 5) {
        return 1;
    }
    if (t->act[1] == 7) {
        return 1;
    }
    return t->act[1] == 9;
}

/* Tells whether the actor is out of health and its enemy set's byte 0x44 is 1.
   File 2 only. */
s32 f2_func_00688010(Thing *t) {
    if (t->hp > 0) {
        return 0;
    }
    return D_0071A074[t->set * 0x60] == 1;
}

/* Sets the actor's four bytes at 0xCE4 to 0xFF.
   File 2 only. */
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a) {
    a->unkCE6 = 0xFF;
    a->unkCE5 = 0xFF;
    a->unkCE4 = 0xFF;
    a->unkCE7 = 0xFF;
}

/* Whether the actor is neither in one of those action 3 steps nor in action 4 at step 0, 2 or 7 to 11.
   File 2 only. */
s32 Zombie_IsNotInHitOrDownStep(Thing *t) {
    if (Zombie_IsInHitStep(t)) {
        return 0;
    }
    if (t->act[0] == 4) {
        if (t->act[1] == 0) {
            return 0;
        }
        if (t->act[1] == 2) {
            return 0;
        }
        if (t->act[1] == 7) {
            return 0;
        }
        if (t->act[1] == 8) {
            return 0;
        }
        if (t->act[1] == 9) {
            return 0;
        }
        if (t->act[1] == 10) {
            return 0;
        }
        if (t->act[1] == 11) {
            return 0;
        }
    }
    return 1;
}

/* Puts the actor in action 1, step 0x25.
   File 2 only. */
void func_006883F0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x25;
    a->act[2] = 0;
}

extern void (*jtbl_00726BE0[])(Thing *);

/* Runs the step from jtbl_00726BE0: func_0067C1C0, func_0067C260, f2_func_0067C2D0, Zombie_TurnToSavedFacingFast and
   Zombie_FinishMotionFast.
   File 2 only. */
void f2_func_0067C1A0(Thing *t) {
    jtbl_00726BE0[t->act[2]](t);
}

/* Zombie_TurnAttackStart with motion 0x1B for the near turn: saves the heading to turn to, then starts motion 0x40
   (far turn, next step) or 0x1B (three steps on).
   File 2 only. */
void func_0067C1C0(Thing *t) {
    s16 yaw;

    t->timer2 = t->targetAngle + t->rot[1];
    yaw = t->targetAngle;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x40, 0);
    } else {
        t->act[2] += 3;
        Zombie_SetMotionBlend(t, 0x1B, 0);
    }
    t->parts[33] &= 0xFE;
    t->enemyFlags &= ~0x20;
}
