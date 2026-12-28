/* BOTH GAMES | game > enemies > zombie > zombie_by_kind.c */
/* Zombie (type 1), mostly File 1: action 1 (moving) by kind: Zombie_Move runs the function for the zombie's kind
   (Zombie_MoveKind0, Zombie_MoveScripted, Zombie_MoveKind2 to 5, 8, 9, 10), and each step has a dispatcher
   (Zombie_Idle step 0, Zombie_Chase step 4, Zombie_Patrol step 0xA, Zombie_WalkToMark, Zombie_ActAtMark ...) that
   runs its sub-step functions. It also holds the dispatchers of actions 2, 4, 5, 7 and 10. Its actions are listed at
   the top of zombie.c. */

#include "common.h"
#include "ver.h"
#include "zombie_script_f1.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;

/* The parts of a zombie that its chase changes. */
typedef struct {
    u8 pad0[VER(0xC40, 0xC40)];
    f32 rate;           /* 0xC40: how fast its motion plays */
    f32 next[3];        /* 0xC44: the next point of its route */
    u8 pad1[0xD62 - 0xC50];
    s16 motion;         /* 0xD62: the motion it chases with */
} MotionView;

extern void (*D_006E4CF0[])(Thing *t);
extern void (*jtbl_006E4A10[])(Thing *);
extern void (*jtbl_006E51E8[])(Thing *);
extern void (*jtbl_006E5600[])(Thing *);
extern void (*jtbl_006E5620[])(Thing *);
extern void (*D_0023AD60[2])(Thing *);
extern u8 gFrameStep;
extern EnemySet gEnemySets[];
extern ThingSpeed gEnemySpeeds[];
extern u32 gEventFlags[];
extern void (*jtbl_006E5210[])(Thing *t);
extern void (*jtbl_006E5220[])(Thing *t);
extern void (*jtbl_006E5270[])(Thing *t);
extern void (*jtbl_006E5300[])(Thing *t);
extern void (*jtbl_006E53C0[])(Thing *t);
extern void (*jtbl_006E53D0[])(Thing *t);
extern void (*jtbl_006E5558[])(Thing *t);
extern void (*jtbl_006E55B0[])(Thing *t);
extern void (*jtbl_006E55E0[])(Thing *t);
extern void (*jtbl_006E4B20[])(Thing *t);
extern void (*jtbl_006E56D0[])(Thing *t);
extern void (*jtbl_006E4C60[])(Thing *t);
extern f32 gEnemySpeedsColumn1[];
extern s8 D_006E5230[];
extern f32 D_00239E78;
extern void (*D_0023AD80[2])(Thing *t);
extern void (*D_0023AD88[2])(Thing *t);
extern void (*D_0023ADA0[2])(Thing *t);
extern void (*D_0023ADA8[2])(Thing *t);
extern void (*D_0023ADC0[2])(Thing *t);
extern void (*D_0023ADE0[2])(Thing *t);
extern void (*D_0023ADF8[2])(Thing *t);
extern void (*D_0023AE00[2])(Thing *t);
extern void (*D_0023AE28[2])(Thing *t);
extern void (*jtbl_006E5700[])(Thing *t);
extern void (*D_0023AE30[2])(Thing *t);
extern void (*jtbl_006E5720[])(Thing *t);
extern f32 D_00239E70;

void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, u8 b);
s32 Thing_PickTarget(Thing *t, s32 range);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void Enemy_ForgetTargets(Thing *t);
s8 Enemy_PickIdleMotion(Thing *t);
void Zombie_RunScriptCommand(Thing *t);
void Zombie_ReadScriptCommand();
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
void Enemy_EnterState(Thing *t, s32 act,
                                                                                                  s32 step);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);
void Zombie_PickFlinchMotion(Thing *t);
void Zombie_PickStagger(Thing *t);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_SaveStateAndEndAction(Thing *t);
void Zombie_StartWander(Thing *t);
s32 Zone_FindContainingPoint(s32 type, f32 *pos);
void Enemy_EndAction(Thing *t);
void Enemy_UpdateChaseGoal(Thing *t, s32 restart);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s32 step);
s32 Zombie_CanChaseTarget(Thing *t);
void Zombie_ChooseActionByTargetHeight(Thing *t);
s32 Enemy_TurnYawLimited(Thing *t, s16 turn, s16 step);
void Zombie_StepTowardPoint(Thing *t, f32 *goal, f32 threshold);

#ifndef VERSION_F2
extern s16 D_006E5070[];
extern s16 D_006E5090[];
extern s16 D_006E50C0[];
extern s16 D_006E50F0[];
extern s16 D_006E5120[];
extern s16 D_006E5140[];
#endif

#ifndef VERSION_F2
/* Pattern 1 lives in MAIN along with the scenario and mark pointers. */
s16 *D_006E5160[8] = {
    D_006E5070, D_0023AD50, D_006E5090, D_006E50F0, D_006E5120, D_006E5140,
};

s16 *D_006E5180[8] = {
    D_006E5070, D_0023AD50, D_006E50C0, D_006E50F0, D_006E5120, D_006E5140,
};

u8 D_006E51A0[] = { 0, 0, 1, 0, 0, 2, 0, 0, 0, 0, 0, 3, 0, 4, 5 };

ZombieMark D_006E51B0[2] = {
    { 7607, 0, 13918, 0x3600, 6 },
    { 7548, 0, 14029, 0x3700, 6 },
};

ZombieMark D_006E51D0[2] = {
    { 9745, 0, 13997, 0x4000, 7 },
    { 9705, 0, 14087, 0x4000, 7 },
};

s8 D_006E5230[8 * 8] = {
#ifdef VERSION_F2
    3, 3, 3, 4, 3, 3, 3, 5,
    4, 4, 4, 3, 4, 4, 4, 5,
    5, 5, 5, 3, 5, 5, 5, 4,
    3, 4, 3, 5, 3, 4, 3, 5,
    2, 3, 4, 5, 2, 3, 4, 5,
    2, 3, 4, 5, 2, 3, 4, 5,
    2, 2, 2, 2, 2, 2, 2, 2,
    4, 4, 4, 4, 4, 4, 4, 4,
#else
    8, 8, 8, 102, 8, 8, 8, 103,
    102, 102, 102, 8, 102, 102, 102, 103,
    103, 103, 103, 8, 103, 103, 103, 102,
    8, 102, 8, 103, 8, 102, 8, 103,
    5, 8, 102, 103, 5, 8, 102, 103,
    5, 8, 102, 103, 5, 8, 102, 103,
    5, 5, 5, 5, 5, 5, 5, 5,
    102, 102, 102, 102, 102, 102, 102, 102,
#endif
};

s16 D_006E56E0[16] = {
    80, 75, 85, 70, 90, 65, 95, 60,
    60, 90, 90, 120, 120, 150, 150, 180,
};
#endif

#ifndef VERSION_F2
enum {
    ZOMBIE_WAIT = 1,
    ZOMBIE_GOAL = 2,
    ZOMBIE_SPOT = 3,
    ZOMBIE_SPOT_BANK2 = 4,
    ZOMBIE_FIXED_GOAL = 6,
    ZOMBIE_SET_STATE = 7,
    ZOMBIE_END = 8
};
#endif

#ifndef VERSION_F2
void Zombie_ActAtMarkCycles();
void Zombie_ActAtMarkDone();
void Zombie_ActAtMarkNext();
void Zombie_ActAtMarkStart(Enemy *t);
void Zombie_ActAtMarkTurn();
void Zombie_AppearSequence();
void Zombie_AppearTimedOrSkip();
void Zombie_ChaseDirectLoop();
void Zombie_ChaseDirectStart(Enemy *t);
void Zombie_ChaseEntryLoop();
void Zombie_ChaseInHomeCircle();
void Zombie_ChaseLoopTimeout();
void Zombie_ChaseStart(Enemy *t);
void Zombie_ComeInDoorStart();
void Zombie_ComeInFourCycles();
void Zombie_ComeInLinkedDoorStart();
void Zombie_EnterDoorStepByStatus();
void Zombie_FadeOut();
void Zombie_FadeOutBody();
void Zombie_FadeWait();
void Zombie_GetUpBlend();
void Zombie_GetUpNoBlend();
void Zombie_GetUpPoseA();
void Zombie_GetUpPoseB();
void Zombie_GetUpPoseC();
void Zombie_GetUpPoseD();
void Zombie_HideAndPlayWaitMotion();
void Zombie_HoldSetOffset();
void Zombie_HopToSetPlaceLoop();
void Zombie_HopToSetPlaceStart();
void Zombie_IdleLoop();
void Zombie_IdleStart(Enemy *t);
void Zombie_LieDowned();
void Zombie_LieThenGetUp();
void Zombie_MoveKind0(Enemy *t);
void Zombie_MoveKind10(Enemy *t);
void Zombie_MoveKind2(Enemy *t);
void Zombie_MoveKind3(Enemy *t);
void Zombie_MoveKind4(Enemy *t);
void Zombie_MoveKind5(Enemy *t);
void Zombie_MoveKind8(Enemy *t);
void Zombie_MoveKind9(Enemy *t);
void Zombie_MoveScripted(Enemy *t);
void Zombie_MoveStepOffFloor();
void Zombie_NextPhaseWhenDone();
void Zombie_OpenDoorStart(Enemy *t);
void Zombie_PatrolEntry();
void Zombie_PatrolLoop();
void Zombie_PatrolRecheck();
void Zombie_PatrolStart();
void Zombie_ProbeZoneAhead();
void Zombie_Reappear();
void Zombie_Relocate(Enemy *t);
void Zombie_RelocateOtherPose(Enemy *t);
void Zombie_RelocateStart(Enemy *t);
void Zombie_RelocateStartOtherPose(Enemy *t);
void Zombie_RespawnAtRoomPoint();
void Zombie_ReturnToRoomStart();
void Zombie_RunMoveStep();
void Zombie_ShrinkAndRelocate();
void Zombie_StartTimedMotion();
void Zombie_SwipeFinish();
void Zombie_TurnAttackFace();
void Zombie_TurnAttackFinish();
void Zombie_TurnAttackStart(Enemy *t);
void Zombie_TurnAttackStrike();
void Zombie_TurnAttackTurn();
void Zombie_TurnSwipeFace();
void Zombie_TurnSwipeStart(Enemy *t);
void Zombie_TurnSwipeStrike();
void Zombie_TurnSwipeTurn();
void Zombie_TurnToDoorFacing();
void Zombie_WaitForDoorSwitch();
void Zombie_WaitInDoorway();
void Zombie_WaitInitialIncline();
void Zombie_WaitSlopeAndCrossDoor();
void Zombie_WaitThenFollowRoute();
void Zombie_WaitThenReact();
void Zombie_WaitThenWalkOn();
void Zombie_WalkSlopeMinusLoop();
void Zombie_WalkSlopeMinusRecheck(Enemy *t);
void Zombie_WalkSlopeMinusStart(Enemy *t);
void Zombie_WalkSlopePlusLoop();
void Zombie_WalkSlopePlusRecheck(Enemy *t);
void Zombie_WalkSlopePlusStart(Enemy *t);
#endif

#ifndef VERSION_F2
/* Zombie_Downed */
void (*jtbl_006E4B20[13])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_LieDowned, (void (*)(Enemy *t))Zombie_GetUpPoseA,
    (void (*)(Enemy *t))Zombie_LieThenGetUp, (void (*)(Enemy *t))Zombie_GetUpNoBlend,
    (void (*)(Enemy *t))Zombie_GetUpPoseB, (void (*)(Enemy *t))Zombie_GetUpPoseC,
    (void (*)(Enemy *t))Zombie_GetUpPoseD, (void (*)(Enemy *t))Zombie_ShrinkAndRelocate,
    (void (*)(Enemy *t))Zombie_Reappear, (void (*)(Enemy *t))Zombie_FadeOutBody, (void (*)(Enemy *t))Zombie_Relocate,
    (void (*)(Enemy *t))Zombie_RelocateOtherPose, (void (*)(Enemy *t))Zombie_GetUpBlend,
};

/* Zombie_ReenterRoom */
void (*jtbl_006E4C60[5])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ReturnToRoomStart, (void (*)(Enemy *t))Zombie_WaitInitialIncline,
    (void (*)(Enemy *t))Zombie_AppearSequence, (void (*)(Enemy *t))Zombie_AppearTimedOrSkip,
    (void (*)(Enemy *t))Zombie_ComeInFourCycles,
};

/* Zombie_Move */
void (*D_006E4CF0[11])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_MoveKind0, (void (*)(Enemy *t))Zombie_MoveScripted,
    (void (*)(Enemy *t))Zombie_MoveKind2, (void (*)(Enemy *t))Zombie_MoveKind3, (void (*)(Enemy *t))Zombie_MoveKind4,
    (void (*)(Enemy *t))Zombie_MoveKind5, (void (*)(Enemy *t))Zombie_RunMoveStep,
    (void (*)(Enemy *t))Zombie_MoveStepOffFloor, (void (*)(Enemy *t))Zombie_MoveKind8,
    (void (*)(Enemy *t))Zombie_MoveKind9, (void (*)(Enemy *t))Zombie_MoveKind10,
};

s16 D_006E5070[] = {
    ZOMBIE_WAIT, 600, 0, 46, 30,
    ZOMBIE_GOAL, 0,
    ZOMBIE_WAIT, -1, 8, 46, 30,
    ZOMBIE_SPOT, 0,
    ZOMBIE_END,
};

/* Pattern 2 waits 900 ticks online and 600 offline. */
s16 D_006E5090[] = {
    ZOMBIE_GOAL, 2,
    ZOMBIE_WAIT, 900, 1, 47, 30,
    ZOMBIE_FIXED_GOAL, 0, 4,
    ZOMBIE_GOAL, 3,
    ZOMBIE_WAIT, -1, 2, 47, 30,
    ZOMBIE_SPOT, 3,
    ZOMBIE_SPOT, 5,
    ZOMBIE_END,
};

s16 D_006E50C0[] = {
    ZOMBIE_GOAL, 2,
    ZOMBIE_WAIT, 600, 1, 47, 30,
    ZOMBIE_FIXED_GOAL, 0, 4,
    ZOMBIE_GOAL, 3,
    ZOMBIE_WAIT, -1, 2, 47, 30,
    ZOMBIE_SPOT, 3,
    ZOMBIE_SPOT, 5,
    ZOMBIE_END,
};

s16 D_006E50F0[] = {
    ZOMBIE_GOAL, 5,
    ZOMBIE_WAIT, 300, 3, -1, 0,
    ZOMBIE_GOAL, 6,
    ZOMBIE_WAIT, -1, 4, 48, 30,
    ZOMBIE_FIXED_GOAL, 1, 13,
    ZOMBIE_SPOT_BANK2, 0,
    ZOMBIE_END,
};

s16 D_006E5120[] = {
    ZOMBIE_GOAL, 7,
    ZOMBIE_WAIT, -1, 5, 54, 30,
    ZOMBIE_SPOT, 0,
    ZOMBIE_END,
};

s16 D_006E5140[] = {
    ZOMBIE_GOAL, 8,
    ZOMBIE_WAIT, 600, 6, -1, 0,
    ZOMBIE_SET_STATE, 0,
    ZOMBIE_END,
};

/* Zombie_Idle */
void (*jtbl_006E51E8[3])(Enemy *) = {
    (void (*)(Enemy *))Zombie_IdleStart, (void (*)(Enemy *))Zombie_IdleLoop, (void (*)(Enemy *))Zombie_WaitThenReact,
};

/* Zombie_WalkSlopePlus */
void (*jtbl_006E5210[3])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_WalkSlopePlusStart, (void (*)(Enemy *t))Zombie_WalkSlopePlusLoop,
    (void (*)(Enemy *t))Zombie_WalkSlopePlusRecheck,
};

/* Zombie_WalkSlopeMinus */
void (*jtbl_006E5220[3])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_WalkSlopeMinusStart, (void (*)(Enemy *t))Zombie_WalkSlopeMinusLoop,
    (void (*)(Enemy *t))Zombie_WalkSlopeMinusRecheck,
};

/* Zombie_Chase */
void (*jtbl_006E5270[3])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ChaseStart, (void (*)(Enemy *t))Zombie_ChaseEntryLoop,
    (void (*)(Enemy *t))Zombie_ChaseLoopTimeout,
};

/* Zombie_Patrol */
void (*jtbl_006E5300[4])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_PatrolStart, (void (*)(Enemy *t))Zombie_PatrolEntry,
    (void (*)(Enemy *t))Zombie_PatrolLoop, (void (*)(Enemy *t))Zombie_PatrolRecheck,
};

/* Zombie_ChaseDirect */
void (*jtbl_006E53C0[3])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ChaseDirectStart, (void (*)(Enemy *t))Zombie_ChaseDirectLoop,
    (void (*)(Enemy *t))Zombie_ChaseInHomeCircle,
};

/* Zombie_ActAtMark */
void (*jtbl_006E53D0[5])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ActAtMarkStart, (void (*)(Enemy *t))Zombie_ActAtMarkTurn,
    (void (*)(Enemy *t))Zombie_ActAtMarkNext, (void (*)(Enemy *t))Zombie_ActAtMarkCycles,
    (void (*)(Enemy *t))Zombie_ActAtMarkDone,
};

/* Zombie_HopToSetPlace */
void (*jtbl_006E5558[3])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_HopToSetPlaceStart, (void (*)(Enemy *t))Zombie_HopToSetPlaceLoop,
    (void (*)(Enemy *t))Zombie_HoldSetOffset,
};

/* Zombie_TurnAttack */
void (*jtbl_006E55B0[5])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_TurnAttackStart, (void (*)(Enemy *t))Zombie_TurnAttackTurn,
    (void (*)(Enemy *t))Zombie_TurnAttackStrike, (void (*)(Enemy *t))Zombie_TurnAttackFace,
    (void (*)(Enemy *t))Zombie_TurnAttackFinish,
};

/* Zombie_TurnSwipe */
void (*jtbl_006E55E0[5])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_TurnSwipeStart, (void (*)(Enemy *t))Zombie_TurnSwipeTurn,
    (void (*)(Enemy *t))Zombie_TurnSwipeStrike, (void (*)(Enemy *t))Zombie_TurnSwipeFace,
    (void (*)(Enemy *t))Zombie_SwipeFinish,
};

/* Zombie_Relocate */
void (*jtbl_006E5600[6])(Enemy *) = {
    (void (*)(Enemy *))Zombie_RelocateStart, (void (*)(Enemy *))Zombie_FadeWait, (void (*)(Enemy *))Zombie_FadeOut,
    (void (*)(Enemy *))Zombie_RespawnAtRoomPoint, (void (*)(Enemy *))Zombie_RelocateStart,
    (void (*)(Enemy *))Zombie_HideAndPlayWaitMotion,
};

/* Zombie_RelocateOtherPose */
void (*jtbl_006E5620[6])(Enemy *) = {
    (void (*)(Enemy *))Zombie_RelocateStartOtherPose, (void (*)(Enemy *))Zombie_FadeWait,
    (void (*)(Enemy *))Zombie_FadeOut, (void (*)(Enemy *))Zombie_RespawnAtRoomPoint,
    (void (*)(Enemy *))Zombie_RelocateStartOtherPose, (void (*)(Enemy *))Zombie_HideAndPlayWaitMotion,
};

/* Zombie_OpenDoor */
void (*jtbl_006E56D0[4])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_OpenDoorStart, (void (*)(Enemy *t))Zombie_TurnToDoorFacing,
    (void (*)(Enemy *t))Zombie_ProbeZoneAhead, (void (*)(Enemy *t))Zombie_WaitSlopeAndCrossDoor,
};

/* Zombie_ComeInDoor */
void (*jtbl_006E5700[8])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ComeInDoorStart, (void (*)(Enemy *t))Zombie_WaitThenFollowRoute,
    (void (*)(Enemy *t))Zombie_EnterDoorStepByStatus, (void (*)(Enemy *t))Zombie_WaitThenWalkOn,
    (void (*)(Enemy *t))Zombie_StartTimedMotion, (void (*)(Enemy *t))Zombie_WaitInDoorway,
    (void (*)(Enemy *t))Zombie_NextPhaseWhenDone, (void (*)(Enemy *t))Zombie_WaitForDoorSwitch,
};

/* Zombie_ComeInLinkedDoor */
void (*jtbl_006E5720[8])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ComeInLinkedDoorStart, (void (*)(Enemy *t))Zombie_WaitThenFollowRoute,
    (void (*)(Enemy *t))Zombie_EnterDoorStepByStatus, (void (*)(Enemy *t))Zombie_WaitThenWalkOn,
    (void (*)(Enemy *t))Zombie_StartTimedMotion, (void (*)(Enemy *t))Zombie_WaitInDoorway,
    (void (*)(Enemy *t))Zombie_NextPhaseWhenDone, (void (*)(Enemy *t))Zombie_WaitForDoorSwitch,
};
#endif

/* match: passing the flag word through a parameter keeps the compiler's operand order of the bit test.
   File 1 only. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

#ifdef VERSION_F1
/* Action 1, moving: keeps track of the players, looks for a target and runs the function for its kind.
   File 1 only. */
void Zombie_Move(Thing *t) {
    if (t->scripted != 1) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, t->unkD55);
    }
    Thing_PickTarget(t, 0xFA0);
    D_006E4CF0[t->unk4](t);
}

/* Action 1 of kind 0: runs the function of its current step.
   File 1 only. */
void Zombie_MoveKind0(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1 of kind 1 (scripted zombies): runs the function of its script's current stage, then that of its current
   step.
   File 1 only. */
void Zombie_MoveScripted(Thing *t) {
    D_0023AD60[t->unkD58](t);
    jtbl_006E4A10[t->act[1]](t);
}

/* Kind 1 (scripted zombies): goes on to the next stage of its script for this room (the one for playing offline or
   online), skips as many of the script's commands as its enemy set says and runs the next one.
   File 1 only. */
void Zombie_StartScript(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    u8 pattern;
    u8 count;
    s8 i;

    t->unkD58++;
    pattern = D_0023AD58[t->params[3]][t->scenario];
    if (is_session_offline() == 1) {
        v->cursor = D_006E5180[pattern];
    } else {
        v->cursor = D_006E5160[pattern];
    }
    count = gEnemySets[t->set].unk39;
    for (i = 0; i < count; i++) {
        Zombie_ReadScriptCommand(t);
    }
    t->unkD7B = count - 1;
    Zombie_RunScriptCommand(t);
}

/* Action 1 of kind 2: notes which of its zones it is in and whether that zone's event flag has been set, then runs
   the function of its current step.
   File 1 only. */
void Zombie_MoveKind2(Thing *t) {
    s8 i;
    s32 *ev;

    for (i = 0; i < t->params[4]; i++) {
        ev = (s32 *)Zone_FindContainingPoint(i, t->pos);
        if (ev != NULL) {
            break;
        }
    }
    if (i >= t->params[4]) {
        t->unkD5B = 0;
    } else {
        t->unkD58 = i;
        if (t->unkD5B != 0 || BitSet(gEventFlags[*ev >> 5], *ev & 0x1F)) {
            t->unkD5B = 1;
        } else {
            t->unkD5B = 0;
        }
    }
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1 of kind 3: runs the function of its current step and marks the zombie as not standing on a floor.
   File 1 only. */
void Zombie_MoveKind3(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
    t->noFloor = 1;
}

/* Action 1 of kind 4: runs the function of its current step and marks the zombie as not standing on a floor.
   File 1 only. */
void Zombie_MoveKind4(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
    t->noFloor = 1;
}

/* Action 1 of kind 5: notes whether it is in its zone, then runs the function of its current step.
   File 1 only. */
void Zombie_MoveKind5(Thing *t) {
    if (Zone_FindContainingPoint(t->params[3],
                                                                                            t->pos) != 0) {
        FIELD(t, s16, VER(0xD60, 0xD60)) = 1;
    } else {
        FIELD(t, s16, VER(0xD60, 0xD60)) = 0;
    }
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1 of kind 8: runs the function of its current step.
   File 1 only. */
void Zombie_MoveKind8(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1 of kind 9: runs the function of its current step.
   File 1 only. */
void Zombie_MoveKind9(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1 of kind 10: runs the function of its current step.
   File 1 only. */
void Zombie_MoveKind10(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1, step 0 (idling): runs the function of its current sub-step.
   File 1 only. */
void Zombie_Idle(Thing *t) {
    jtbl_006E51E8[t->act[2]](t);
}

/* Action 1, step 0, sub-step 0: starts an idling motion, a new one unless it comes from step 0 or 6.
   File 1 only. */
void Zombie_IdleStart(Thing *t) {
    t->act[2]++;
    if (t->prevAct[0] != 1 || (t->prevAct[1] != 0 && t->prevAct[1] != 6)) {
        t->pickup = Enemy_PickIdleMotion(t);
    }
    Zombie_SetMotionBlend(t, t->pickup, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Action 1, step 1, sub-step 2: walks on for a short wait, then goes for its target when it still has one, else
   back to sub-step 1.
   File 1 only. */
void Zombie_WalkRouteRecheck(Thing *t) {
    if (--*(s16 *)t->unkC < 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
}

/* Action 1, step 2 (walking on a slope): sets its movement flags and runs the function of its current sub-step.
   File 1 only. */
void Zombie_WalkSlopePlus(Thing *t) {
    t->moveFlags = 8;
    jtbl_006E5210[t->act[2]](t);
}

/* Action 1, step 2, sub-step 0: starts its slope walking motion.
   File 1 only. */
void Zombie_WalkSlopePlusStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0xB, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Action 1, step 2, sub-step 2: goes on for a short wait, then goes for its target when it still has one, else back
   to sub-step 1.
   File 1 only. */
void Zombie_WalkSlopePlusRecheck(Thing *t) {
    if (--*(s16 *)t->unkC < 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
}

/* Action 1, step 3 (walking on a slope the other way): sets its movement flags and runs the function of its current
   sub-step.
   File 1 only. */
void Zombie_WalkSlopeMinus(Thing *t) {
    t->moveFlags = 8;
    jtbl_006E5220[t->act[2]](t);
}

/* Action 1, step 3, sub-step 0: starts its other slope walking motion.
   File 1 only. */
void Zombie_WalkSlopeMinusStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0xD, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Action 1, step 3, sub-step 2: goes on for a short wait, then goes for its target when it still has one, else back
   to sub-step 1.
   File 1 only. */
void Zombie_WalkSlopeMinusRecheck(Thing *t) {
    if (--*(s16 *)t->unkC < 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
}

/* Action 1, step 4 (the chase): runs the function of its current sub-step.
   File 1 only. */
void Zombie_Chase(Thing *t) {
    jtbl_006E5270[t->act[2]](t);
}

/* Action 1, step 4, sub-step 0: starts the chase with a motion picked from a table, or at once at speed 1.5 when it
   was chasing already.
   File 1 only. */
void Zombie_ChaseStart(Thing *t) {
    /* match: the chase's own fields go through a second pointer. */
    MotionView *m = (MotionView *)t;
    s8 v;
    u8 k;

    m->rate = 1.5f;
    if (t->prevAct[0] == 1 && t->prevAct[1] == 4) {
        t->act[2] = 2;
        k = t->speedRow;
        tick_actor_animation_tracks_candidate(t, m->rate * gEnemySpeedsColumn1[k * 3]);
        t->lookTimer = 0;
        Enemy_UpdateChaseGoal(t, 1);
        Enemy_TurnTowardPoint(t, m->next, t->turnSpeed);
        return;
    }
    v = D_006E5230[t->params[0] * 8 + *(s16 *)t->unkC];
    m->motion = v;
    if (v == 5) {
        t->act[2] = 2;
        Zombie_SetMotionBlend(t, m->motion, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
    } else {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 8, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 1;
    }
    Enemy_UpdateChaseGoal(t, 0);
}

/* Action 1, step 5, sub-step 1: dashes, slowing to normal speed, and goes back to idling when its wait runs out or
   it comes onto a slope.
   File 1 only. */
void Zombie_RushLoop(Thing *t) {

    t->unkC40 -= D_00239E78;
    if (t->unkC40 <= 1.0f) {
        t->unkC40 = 1.0f;
    }
    if (tick_actor_animation_tracks_candidate(t, t->unkC40) == 2) {
        if (--t->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(t);
        }
    } else if (t->unkD45 != 0) {
        Enemy_SaveStateAndEndAction(t);
    }
}

/* Action 1, step 6, sub-step 1: waits; picks what to do next when the wait runs out, or attacks its target sooner,
   at the end of a loop of its motion, when it can.
   File 1 only. */
void Zombie_PauseLoop(Thing *t) {
    if (--*(s16 *)t->unkC <= 0) {
        *(s16 *)t->unkC = 0;
    }
    if (--t->timer1 < 0) {
        Enemy_EndAction(t);
    } else {
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2 && *(s16 *)t->unkC <= 0) {
            if (Zombie_CanChaseTarget(t) != 0) {
                Zombie_ChooseActionByTargetHeight(t);
            }
        }
    }
}

/* Action 1, step 7 (chasing on a slope): sets its movement flags and runs the function of its current sub-step.
   File 1 only. */
void Zombie_ChaseSlopePlus(Thing *t) {
    t->moveFlags = 8;
    D_0023AD80[t->act[2]](t);
}

/* Action 1, step 8 (chasing on a slope the other way): sets its movement flags and runs the function of its current
   sub-step.
   File 1 only. */
void Zombie_ChaseSlopeMinus(Thing *t) {
    t->moveFlags = 8;
    D_0023AD88[t->act[2]](t);
}

/* Action 1, step 0xA (patrol): runs the function of its current sub-step.
   File 1 only. */
void Zombie_Patrol(Thing *t) {
    jtbl_006E5300[t->act[2]](t);
}

/* Action 1, step 0xD, sub-step 1: turns to the heading it has stored, three times as fast when it moves fast, then
   starts a slope step when on a slope or goes on walking.
   File 1 only. */
void Zombie_ChaseAroundTurn(Thing *t) {
    s16 step;

    t->unkC82 = 1;
    if (t->unkC37 != 0) {
        tick_actor_animation_tracks_candidate(t, D_00239E70);
        step = t->turnSpeed * 3;
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
        step = t->turnSpeed;
    }
    if (Enemy_TurnYawLimited(t, *(s16 *)t->unk10 - t->rot[1], step) != 0) {
        t->act[2]++;
        if (t->unkD45 == 1) {
            Enemy_EnterState(t, 1, 7);
        } else if (t->unkD45 == -1) {
            Enemy_EnterState(t, 1, 8);
        } else if (t->unkC37 == 0) {
            Zombie_SetMotionBlend(t, 8, 0);
        }
        t->unkC37 = 1;
    }
}

/* Action 1, step 0xF (going to its destination on a slope): sets its movement flags and runs the function of its
   current sub-step.
   File 1 only. */
void Zombie_GoSlopePlus(Thing *t) {
    t->moveFlags = 8;
    D_0023ADA0[t->act[2]](t);
}

/* Action 1, step 0x10 (going to its destination on a slope the other way): sets its movement flags and runs the
   function of its current sub-step.
   File 1 only. */
void Zombie_GoSlopeMinus(Thing *t) {
    t->moveFlags = 8;
    D_0023ADA8[t->act[2]](t);
}

/* Action 1, step 0x13 (chasing its target's position directly): runs the function of its current sub-step.
   File 1 only. */
void Zombie_ChaseDirect(Thing *t) {
    jtbl_006E53C0[t->act[2]](t);
}

/* Action 1, step 0x13, sub-step 0: starts the chase with a motion picked from a table, or straight at its target at
   speed 1.5 when it was chasing already.
   File 1 only. */
void Zombie_ChaseDirectStart(Thing *t) {
    /* match: the chase's own fields go through a second pointer. */
    MotionView *m = (MotionView *)t;
    s8 v;
    u8 k;
    DrawObjFull *p;

    m->rate = 1.5f;
    if (t->prevAct[0] == 1 && t->prevAct[1] == 0x13) {
        t->act[2] = 2;
        k = t->speedRow;
        tick_actor_animation_tracks_candidate(t, m->rate * gEnemySpeedsColumn1[k * 3]);
        p = t->target;
        *(Vec3 *)m->next = *(Vec3 *)p->pos;
        Enemy_TurnTowardPoint(t, m->next, t->turnSpeed);
        return;
    }
    v = D_006E5230[t->params[0] * 8 + *(s16 *)t->unkC];
    m->motion = v;
    if (v == 5) {
        t->act[2] = 2;
        Zombie_SetMotionBlend(t, m->motion, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
    } else {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 8, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 1;
    }
    Enemy_UpdateChaseGoal(t, 0);
}

/* Action 1, step 0x15 (walking to its mark): runs the function of its current sub-step.
   File 1 only. */
void Zombie_WalkToMark(Thing *t) {
    D_0023ADC0[t->act[2]](t);
}

/* Action 1, step 0x16 (acting at its mark): makes the zombie unhittable and runs the function of its current sub-
   step.
   File 1 only. */
void Zombie_ActAtMark(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    jtbl_006E53D0[t->act[2]](t);
}

/* Action 1, step 0x16, sub-step 0: takes the heading to turn to and the wait for the stage it is in and starts
   walking; without a stage it picks what to do next.
   File 1 only. */
void Zombie_ActAtMarkStart(Thing *t) {
    ZombieMark *r;
    s8 slot;

    t->act[2]++;
    slot = t->unkD58;
    if (slot < 0) {
        Enemy_EndAction(t);
        return;
    }
    r = D_0023AD68[slot];
    *(s16 *)t->unk10 = r[t->params[3]].heading;
    t->timer1 = r[t->params[3]].wait;
    Zombie_SetMotionBlend(t, 5, 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x1C (lying after a grab): runs the function of its current sub-step.
   File 1 only. */
void Zombie_LieAfterGrab(Thing *t) {
    D_0023ADE0[t->act[2]](t);
}

/* Action 1, step 0x1C, sub-step 1: waits; picks what to do next when the wait runs out, or attacks its target
   sooner, at the end of a loop of its motion, when it can.
   File 1 only. */
void Zombie_LieAfterGrabWait(Thing *t) {
    if (--*(s16 *)t->unkC <= 0) {
        *(s16 *)t->unkC = 0;
    }
    if (--t->timer1 <= 0) {
        Enemy_EndAction(t);
    } else {
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2 && *(s16 *)t->unkC <= 0) {
            if (Zombie_CanChaseTarget(t) != 0) {
                Zombie_ChooseActionByTargetHeight(t);
            }
        }
    }
}

/* Action 1, step 0x1D, sub-step 1: steps to its route point and turns to the heading it has stored, then starts its
   next motion; picks what to do next when its target is gone.
   File 1 only. */
void Zombie_GoToTargetNodeTurn(Thing *t) {
    DrawObjFull *p = t->target;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (p == NULL) {
        Enemy_EndAction(t);
        return;
    }
    if (!(p->status & 0x20000000)) {
        Enemy_EndAction(t);
        return;
    }
    Zombie_StepTowardPoint(t, (f32 *)t->unkC44, 10.0f);
    if (Enemy_TurnYawLimited(t, (s16)(t->unk9A - t->rot[1]), 0x400) != 0) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x57, 0);
    }
}

/* Action 1, step 0x24 (lying for a while): runs the function of its current sub-step.
   File 1 only. */
void Zombie_LieForAWhile(Thing *t) {
    D_0023ADF8[t->act[2]](t);
}

/* Action 2, step 4 (a lunge at its target): runs the function of its current sub-step.
   File 1 only. */
void Zombie_Lunge(Thing *t) {
    D_0023AE00[t->act[2]](t);
}

/* Action 2, step 7 (hopping to the place of its enemy set before it attacks): sets its movement flags and runs the
   function of its current sub-step.
   File 1 only. */
void Zombie_HopToSetPlace(Thing *t) {
    t->moveFlags = 13;
    t->unkC82 = 1;
    jtbl_006E5558[t->act[2]](t);
}

/* Action 2, step 9 (turning round to attack): runs the function of its current sub-step.
   File 1 only. */
void Zombie_TurnAttack(Thing *t) {
    jtbl_006E55B0[t->act[2]](t);
}

/* Action 2, step 9, sub-step 0: notes the heading to its target and turns to it: in its half-turn motion when the
   target is well behind it, else in its attack motion, three sub-steps on.
   File 1 only. */
void Zombie_TurnAttackStart(Thing *t) {
    s16 yaw;

    *(s16 *)t->unk10 = t->targetAngle + t->rot[1];
    yaw = t->targetAngle;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x71, 0);
    } else {
        t->act[2] += 3;
        Zombie_SetMotionBlend(t, 0x6D, 0);
    }
    t->parts[33] &= 0xFE;
    t->enemyFlags &= ~0x20;
}

/* Action 2, step 0xC (turning round to swipe): runs the function of its current sub-step.
   File 1 only. */
void Zombie_TurnSwipe(Thing *t) {
    jtbl_006E55E0[t->act[2]](t);
}

/* Action 2, step 0xC, sub-step 0: notes the heading to its target and turns to it: in its half-turn motion when the
   target is well behind it, else in its swipe motion, three sub-steps on.
   File 1 only. */
void Zombie_TurnSwipeStart(Thing *t) {
    s16 yaw;

    *(s16 *)t->unk10 = t->targetAngle + t->rot[1];
    yaw = t->targetAngle;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x71, 0);
    } else {
        t->act[2] += 3;
        Zombie_SetMotionBlend(t, 0x73, 0);
    }
    t->parts[33] &= 0xFE;
    t->enemyFlags &= ~0x20;
}

/* Action 4, down or getting up: runs the function of its current step.
   File 1 only. */
void Zombie_Downed(Thing *t) {
    jtbl_006E4B20[t->act[1]](t);
}

/* Action 4, step 0xA: waits out of play for a new place, marking its enemy set as not dying: runs the function of
   its current sub-step.
   File 1 only. */
void Zombie_Relocate(Thing *t) {

    t->moveFlags = 4;
    t->enemyFlags |= 0x201;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 8;
    gEnemySets[t->set].dead &= 0xF7;
    jtbl_006E5600[t->act[2]](t);
}

/* Action 4, step 0xA, sub-steps 0 and 4: forgets everyone and lies in its lying motion for 20 frames.
   File 1 only. */
void Zombie_RelocateStart(Thing *t) {
    t->act[2]++;
    t->timer1 = 0x14;
    Enemy_ForgetTargets(t);
    if (t->act[3] != 0) {
        Zombie_SetMotionBlend(t, 0x32, 0);
    } else {
        Zombie_SetMotion(t, 0x32, 0);
    }
}

/* Action 4, step 0xB: as step 0xA, with its other lying motion: runs the function of its current sub-step.
   File 1 only. */
void Zombie_RelocateOtherPose(Thing *t) {

    t->moveFlags = 4;
    t->enemyFlags |= 0x201;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 8;
    gEnemySets[t->set].dead &= 0xF7;
    jtbl_006E5620[t->act[2]](t);
}

/* Action 4, step 0xB, sub-steps 0 and 4: forgets everyone and lies in its other lying motion for 20 frames.
   File 1 only. */
void Zombie_RelocateStartOtherPose(Thing *t) {
    t->act[2]++;
    t->timer1 = 0x14;
    Enemy_ForgetTargets(t);
    if (t->act[3] != 0) {
        Zombie_SetMotionBlend(t, 0x33, 0);
    } else {
        Zombie_SetMotion(t, 0x33, 0);
    }
}

/* Action 5, step 0x1D: hidden until its enemy set may start and that set's seconds are over; then it shows itself
   walking for the seconds its parameters name and starts idling.
   File 1 only. */
void Zombie_WaitThenSlowWalkIn(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->timer1 = t->params[5] * 0x3C / gFrameStep;
            t->visible = 1;
            Zombie_SetMotionBlend(t, 0xA, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(t);
        }
        break;
    }
}

/* Action 7 (door), step 1 (opening the door): sets its movement flags and runs the function of its current sub-step.
   File 1 only. */
void Zombie_OpenDoor(Thing *t) {
    t->moveFlags = 8;
    jtbl_006E56D0[t->act[2]](t);
}

/* Action 7, step 1, sub-step 0: starts its door-opening motion.
   File 1 only. */
void Zombie_OpenDoorStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 4, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 1;
}

/* Action 7 (door), step 3 (clearing the doorway): runs the function of its current sub-step.
   File 1 only. */
void Zombie_ClearDoorway(Thing *t) {
    D_0023AE28[t->act[2]](t);
}

/* Action 7 (door), step 4 (coming in by a door): makes the zombie unhittable and runs the function of its current
   sub-step.
   File 1 only. */
void Zombie_ComeInDoor(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    jtbl_006E5700[t->act[2]](t);
}

/* Action 7 (door), step 5 (walking out of a door): makes the zombie unhittable and runs the function of its current
   sub-step.
   File 1 only. */
void Zombie_WalkOutOfDoor(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    D_0023AE30[t->act[2]](t);
}

/* Action 7 (door), step 6 (coming in by a linked door): makes the zombie unhittable and runs the function of its
   current sub-step.
   File 1 only. */
void Zombie_ComeInLinkedDoor(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    jtbl_006E5720[t->act[2]](t);
}

/* Action 10, coming back into the room: runs the function of its current step.
   File 1 only. */
void Zombie_ReenterRoom(Thing *t) {
    jtbl_006E4C60[t->act[1]](t);
}

/* Picks how to idle: approach what is ahead (step 0x12) when there is a door in the first state ahead; otherwise at
   random idling (step 0, or 0x20 in some rooms) or, without that, walking its route (step 1, or the slope steps 2
   and 3).
   File 1 only. */
void Zombie_ChooseStartStep(Thing *t) {
    f32 hit[4];
    f32 normal[4];
    f32 probe[4];
    s8 incline;

    probe[1] = 110.0f;
    probe[0] = 0.0f;
    probe[2] = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, probe, t->rot[1], hit, normal) == 1) {
        Enemy_EnterState(t, 1, 0x12);
        return;
    }
    if (t->always != 0) {
        if (random_number(1) & 1) {
            t->nextStep = 0;
        } else {
            t->nextStep = 0x20;
        }
    } else if (random_number(1) & 1) {
        incline = t->unkD45;
        if (incline == 1) {
            t->nextStep = 2;
        } else if (incline == -1) {
            t->nextStep = 3;
        } else {
            t->nextStep = 1;
        }
    } else {
        t->nextStep = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}
#endif

/* Starts the hit reaction (action 3) after a hit, at the step that suits its kind and how hard it was hit; returns
   1 for a hit on a kind 2 zombie, which also sets its mode.
   File 2 starts step 6 or 8 for kinds 6 and 9, and its flinch motions are 2 to 5.
   Both games. */
s32 Zombie_EnterHitReactionByKind(Thing *t) {
    s32 handled = 0;

    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[1] = VER(5, 6);
    } else if (t->unk4 == 9) {
        t->act[1] = VER(7, 8);
    } else {
        switch (t->parts2[0]) {
        case 0:
            Zombie_PickFlinchMotion(t);
#ifdef VERSION_F2
            /* File 2 flinch motions are 2 to 5; match: written as a range of three and then 5 */
            if ((u32)(t->motion - 2) <= 2 || t->motion == 5) {
#else
            if (t->motion == 5 || t->motion == 8 || t->motion == 0x66 || t->motion == 0x67) {
#endif
                if (random_number(1) % 100 > 0x14) {
                    t->act[3] |= 0x10;
                }
            }
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            Zombie_PickStagger(t);
            if (t->act[3] != 0) {
                t->posture = 1;
            } else {
                t->posture = 2;
            }
            handled = 1;
            break;
        }
    }
    return handled;
}
