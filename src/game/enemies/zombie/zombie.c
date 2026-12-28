/* BOTH GAMES | game > enemies > zombie > zombie.c */
/* Zombie (type 1).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] the sub-step, where in the step it is. File
 * 1's tables of their functions, which the comments go by:
 *
 *   D_006E49E0      the actions: 0 setting up, 1 moving, 2 grabbing, 3 hurt, 4 down or getting up, 5 waiting for
 *                   its enemy set to start, 7 at doors, 10 coming back into the room (6, 8, 9 and 11 only play
 *                   motion 0x64)
 *   D_006E4CF0      action 1, by the kind of zombie (t->unk4); most then use jtbl_006E4A10
 *   jtbl_006E4A10   the steps of action 1
 *   D_006E4AB0      the steps of action 2
 *   jtbl_006E4AF0   the steps of action 3
 *   jtbl_006E4B20   the steps of action 4
 *   D_006E4B60      the steps of action 5
 *   jtbl_006E4C40   the steps of action 7
 *   jtbl_006E4C60   the steps of action 10 */

#include "common.h"
#include "enemy_knock.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "gamedecl.h"
#include "model.h"
#ifdef VERSION_F1
#include "zombie_slope.h"
#endif

#define BIT(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    s16 v[4];
} Rot4;

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;

extern void (*D_006E49E0[])(Thing *t);
#ifdef VERSION_F2
/* File 2's own copies. */
void Zombie_SendEventOnceF2(Thing *t);
extern void (*D_00726530[])(Thing *t); /* File 2's actions */
extern KnockDef D_007267B8[2];
void func_00688440(Thing *t, s32 a);
#endif
extern EnemySet gEnemySets[];
extern s8 *D_0023AD30[2];
extern f32 D_00239E7C;          /* -9.8 */
extern void *D_006E0450[];
extern void *D_006DFD48[];
extern Vec4f **D_006F4C84[];
extern u8 D_006E4CA0[];
extern u8 D_006E4CC0[];
extern void (*D_006E4B60[])(Thing *t);
extern u32 gEventFlags[];        /* the event flags */
extern Vec3f D_006E5670;        /* a step forward */
extern u8 gFrameStep;           /* frames per game frame */
extern void (*jtbl_006E4A10[])(Thing *);
extern ThingSpeed gEnemySpeeds[];
extern void (*jtbl_006E5200[])(Thing *t);
extern void (*jtbl_006E5310[])(Thing *t);
extern void (*jtbl_006E5340[])(Thing *t);
extern void (*jtbl_006E5360[])(Thing *t);
extern void (*jtbl_006E53E8[])(Thing *t);
extern void (*jtbl_006E53F8[])(Thing *t);
extern void (*jtbl_006E5518[])(Thing *t);
extern void (*jtbl_006E5530[])(Thing *t);
extern void (*jtbl_006E55C8[])(Thing *t);
extern void (*jtbl_006E4C40[])(Thing *t);
extern void (*D_0023AD70[2])(Thing *t);
extern void (*D_0023AD78[2])(Thing *t);
extern void (*D_0023AD90[2])(Thing *t);
extern void (*jtbl_006E5320[])(Thing *t);
extern void (*D_0023AD98[2])(Thing *t);
extern void (*D_0023ADB0[2])(Thing *t);
extern void (*D_0023ADB8[2])(Thing *t);
extern void (*D_0023ADC8[2])(Thing *t);
extern void (*D_0023ADD0[2])(Thing *t);
extern void (*D_0023ADD8[2])(Thing *t);
extern void (*jtbl_006E5410[])(Thing *t);
extern void (*D_0023ADE8[2])(Thing *t);
extern void (*D_0023ADF0[2])(Thing *t);
extern void (*D_0023AE08[2])(Thing *t);
extern void (*D_0023AE10[2])(Thing *t);
extern void (*D_0023AE20[2])(Thing *t);

s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 to, s8 a, s8 b, s32 c);
void Thing_UpdateTargetRelation(Thing *t, void *target);
s32 Zombie_ReactToHit();
void Zombie_SetWait();
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void Coll_GetFloorHeight(f32 *p, u8 *kind, s32 want);
void Enemy_Wither(Thing *t);
void Zone_CheckFloorSwitches(Thing *t);
void Char_RotatedDisplacement(Thing *t);
void Enemy_RunKnockbacks();
void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(Thing *t, u8 arg, void *p);
void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 mode);
void Enemy_SetEventCode(Thing *t, s32 n);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s32 n);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void create_three_model_works();
void Zombie_ChooseActionKind6(Thing *t);
void *memset(void *p, s32 c, u32 n);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_EnterState(Thing *t, s32 act,
                                                                                                  s32 step);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Enemy_DecayKnockDown(Thing *t);
void Zombie_StartWander(Thing *t);
void Enemy_SaveStateAndEndAction(Thing *t);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
s32 Enemy_TurnYawLimited(Thing *t, s16 turn, s16 step);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void Enemy_EndAction(Thing *t);
void Zombie_SendEventOnce(Thing *t);
void Zombie_ApplyPushes(Thing *t);
s32 Zombie_HasAltBody(Thing *t);

extern s32 *D_00306634[];
extern u8 gRoomVariant[];
f32 flvecCalcDistance(f32 *a, f32 *b);

f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);

#ifndef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;
#endif

#ifndef VERSION_F2
u32 D_006DFC80[20] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0xC1200000U, 0x41200000U,
    0x42000000U, 0x0000000AU, 0x00000000U, 0xC28C0000U, 0x40A00000U, 0x41F00000U, 0x00000003U, 0x00000000U,
    0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U,
};

u32 D_006DFCD0[20] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x0000000EU, 0x00000000U, 0xC1200000U, 0x41200000U,
    0x42000000U, 0x00000008U, 0x00000000U, 0xC28C0000U, 0x40A00000U, 0x41F00000U, 0x00000003U, 0x00000000U,
    0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U,
};

u32 D_006DFD20[10] = {
    0x00000000U, 0x00000000U, 0x41F00000U, 0x41F00000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U,
};

u32 D_006DFD50[4] = {
    (u32)D_006DFD20, 0x00000000U, 0x00000000U, 0x00000000U,
};

CategoryMot12F1 D_006DFD60[56] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 102, 102 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 103, 103 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 104, 104 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 110, 110 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 111, 111 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 112, 112 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 113, 113 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 114, 114 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 116, 116 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 117, 117 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 118, 118 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 119, 119 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 120, 120 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 327, 327 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 331, 331 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 339, 339 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 340, 340 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 312, 312 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 313, 313 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 314, 314 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 315, 315 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 317, 317 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 316, 316 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 320, 320 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 321, 321 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 322, 322 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 318, 318 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 319, 319 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 323, 323 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 324, 324 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 325, 325 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 326, 326 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 335, 335 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 336, 336 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 337, 337 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 338, 338 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 341, 341 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 342, 342 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 344, 344 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 343, 343 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 140, 140 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 141, 141 },
};

u32 D_006E0000[8] = {
    0x00000002U, 0x00000000U, 0x008E008EU, 0x00000002U, 0x00000000U, 0x008F008FU, 0x00000002U, 0x00000000U,
};

u32 D_006E0020[172] = {
    0x00900090U, 0x00000002U, 0x00000000U, 0x00910091U, 0x00000002U, 0x00000000U, 0x00C800C8U, 0x00000002U,
    0x00000000U, 0x019D019DU, 0x00000002U, 0x00000000U, 0x01910191U, 0x00000002U, 0x00000000U, 0x01920192U,
    0x00000002U, 0x00000000U, 0x01930193U, 0x00000002U, 0x00000000U, 0x01940194U, 0x00000002U, 0x00000000U,
    0x019C019CU, 0x00000002U, 0x00000000U, 0x019E019EU, 0x00000002U, 0x00000000U, 0x019F019FU, 0x00000002U,
    0x00000000U, 0x01A001A0U, 0x00000002U, 0x00000000U, 0x01A201A2U, 0x00000002U, 0x00000000U, 0x01A301A3U,
    0x00000002U, 0x00000000U, 0x01A401A4U, 0x00000002U, 0x00000000U, 0x01A501A5U, 0x00000002U, 0x00000000U,
    0x01A601A6U, 0x00000002U, 0x00000000U, 0x01A701A7U, 0x00000002U, 0x00000000U, 0x01950195U, 0x00000002U,
    0x00000000U, 0x01960196U, 0x00000002U, 0x00000000U, 0x01970197U, 0x00000002U, 0x00000000U, 0x01980198U,
    0x00000002U, 0x00000000U, 0x01990199U, 0x00000002U, 0x00000000U, 0x019A019AU, 0x00000002U, 0x00000000U,
    0x019B019BU, 0x00000002U, 0x00000000U, 0x01A101A1U, 0x00000002U, 0x00000000U, 0x01900190U, 0x00000002U,
    0x00000000U, 0x00730073U, 0x00000002U, 0x00000000U, 0x00790079U, 0x00000002U, 0x00000000U, 0x00820082U,
    0x00000002U, 0x00000000U, 0x00830083U, 0x00000002U, 0x00000000U, 0x00840084U, 0x00000002U, 0x00000000U,
    0x00850085U, 0x00000002U, 0x00000000U, 0x00860086U, 0x00000002U, 0x00000000U, 0x00870087U, 0x00000002U,
    0x00000000U, 0x01F401F4U, 0x00000002U, 0x00000000U, 0x01F501F5U, 0x00000002U, 0x00000000U, 0x01F801F8U,
    0x00000002U, 0x00000000U, 0x01F901F9U, 0x00000002U, 0x00000000U, 0x01FA01FAU, 0x00000002U, 0x00000000U,
    0x01FB01FBU, 0x00000002U, 0x00000000U, 0x01FC01FCU, 0x00000002U, 0x00000000U, 0x01F601F6U, 0x00000002U,
    0x00000000U, 0x01F701F7U, 0x00000002U, 0x00000000U, 0x007A007AU, 0x00000002U, 0x00000000U, 0x007B007BU,
    0x00000002U, 0x00000000U, 0x00880088U, 0x00000002U, 0x00000000U, 0x00920092U, 0x00000002U, 0x00000000U,
    0x019D019DU, 0x00000002U, 0x00000000U, 0x01C201C2U, 0x00000002U, 0x00000000U, 0x01C301C3U, 0x00000002U,
    0x00000000U, 0x00860086U, 0x00000002U, 0x00000000U, 0x00640064U, 0x00000002U, 0x00000000U, 0x01C401C4U,
    0x00000002U, 0x00000000U, 0x01C501C5U, 0x00000002U, 0x00000000U, 0x00960096U, 0x00000002U, 0x00000000U,
    0x00970097U, 0x00000002U, 0x00000000U, 0x00850085U,
};

u32 D_006E02D0[16] = {
    0x00140001U, 0xFF150906U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E0310[16] = {
    0x00140001U, 0xFF0E0705U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

/* MAIN's D_0023AD30 points here. A negative entry suppresses the
   scripted zombie's event in that scenario. */
s8 D_006E4C90[] = {
    -1, 2, 5, -1, -1, 11, -1, -1,
    -1, -1, -1, 13, -1, 14, -1, -1,
};

/* Zombie_Init starts a downed zombie in its lying motion. */
u8 D_006E4CA0[] = {
    50, 50, 51, 51, 44, 44, 45, 45,
    52, 52, 50, 50, 50, 50, 50, 50, 50,
};

/* Otherwise a nonzero entrance step picks its initial motion here. */
u8 D_006E4CC0[] = {
     0,  0,  0, 87, 51, 50, 56, 58,
    59, 98,  0, 87, 50, 50,  0,  0,
     0,  0, 10,  0,  0,  0,  0,  0,
     0,  0, 98,  0,  0, 10,  0,  0,
     0, 54,
};
#endif

Vec3f D_006E5670 = {
    0.0f, 0.0f, -4.0f,
};

#ifndef VERSION_F2
void Zombie_ActAtMark();
void Zombie_ApproachDetourGoal();
void Zombie_ApproachObstacleFinish();
void Zombie_ApproachObstacleProbe();
void Zombie_ChaseAroundLoop();
void Zombie_ChaseDirect();
void Zombie_ChaseSlopeMinus();
void Zombie_ChaseSlopePlus();
void Zombie_ClearDoorway();
void Zombie_ComeInDoor();
void Zombie_ComeInLinkedDoor();
void Zombie_DropOnFlag();
void Zombie_DropToFloor();
void Zombie_EndActionStep();
void Zombie_EnterHoldPose();
void Zombie_GoSlopeMinus();
void Zombie_GoSlopePlus();
void Zombie_GoToPointFinish();
void Zombie_GoToTargetNodeLoop();
void Zombie_GoToTargetNodeProbe();
void Zombie_GoToTargetNodeTurn();
void Zombie_HalfTurnGrabCatch();
void Zombie_HalfTurnGrabFace();
void Zombie_HalfTurnGrabLunge();
void Zombie_HalfTurnGrabTurn();
void Zombie_HideInPlace(Enemy *t);
void Zombie_HideThenChooseStep();
void Zombie_HideThenGetUp();
void Zombie_HideThenReturnToStandSpot();
void Zombie_HideThenShowAndChoose();
void Zombie_HideThenWalkAndGetUp();
void Zombie_HideThenWalkForAWhile();
void Zombie_HideThenWalkIn();
void Zombie_HoldUntilReleased();
void Zombie_IdleUntilSetReleased();
void Zombie_LieThenStart();
void Zombie_LieThenStartOtherPose();
void Zombie_LieUntilTargetNear();
void Zombie_LieUntilTargetNearOtherPose();
void Zombie_ReenterRoom();
void Zombie_RunMotionChain();
void Zombie_RunSpecialStep(Enemy *t);
void Zombie_SetFlagAndLeave();
void Zombie_ShowAndWalk();
void Zombie_SlideBackToSavedPlace();
void Zombie_StandThenRaiseFlag();
void Zombie_StandThenStart();
void Zombie_WaitForEventThenLeave(Enemy *t);
void Zombie_WaitForRelease();
void Zombie_WaitForSetThenDown();
void Zombie_WaitForSetThenDownVariant();
void Zombie_WaitForSetThenGetUp();
void Zombie_WaitForSetThenReach();
void Zombie_WaitForSetThenStand(Enemy *t);
void Zombie_WaitForSetThenWalk();
void Zombie_WaitHiddenThenLieStill();
void Zombie_WaitLyingThenRise(Enemy *t);
void Zombie_WaitThenAttackIn();
void Zombie_WaitThenDropIn();
void Zombie_WaitThenEnterByDoor();
void Zombie_WaitThenFallIn();
void Zombie_WaitThenSlowWalkIn();
void Zombie_WalkRouteRecheck();
void Zombie_WalkRouteToNextDoor();
void Zombie_WalkToMark();
void Zombie_WalkToRoutePoint();
void replay_roster_interaction_class_into_motion_wait_or_three_clip_chain();
#endif
void Enemy_PlayLoopingMotion();
void Zombie_ApproachObstacle(Enemy *t);
void Zombie_ApproachObstacleNext(Enemy *t);
void Zombie_ApproachObstacleStart();
void Zombie_ApproachObstacleTurn(Enemy *t);
void Zombie_Chase();
void Zombie_ChaseAround(Enemy *t);
void Zombie_ChaseAroundStart();
void Zombie_ChaseAroundTurn();
void Zombie_ChaseRushStart(Enemy *t);
void Zombie_DoorDelay(Enemy *t);
void Zombie_Downed();
void Zombie_DropStart();
void Zombie_FallToFloor();
void Zombie_FollowRoute(Enemy *t);
void Zombie_GoAroundObstacle(Enemy *t);
void Zombie_GoThroughDoor();
void Zombie_GoToPoint(Enemy *t);
void Zombie_GoToTargetNode(Enemy *t);
void Zombie_GoToTargetNodeFinish();
void Zombie_GoToTargetNodeStart();
void Zombie_HalfTurnGrabStart();
void Zombie_HoldPose(Enemy *t);
void Zombie_HoldPoseLoop();
void Zombie_HoldPoseRecheck(Enemy *t);
void Zombie_HoldPoseStart();
void Zombie_Idle();
void Zombie_IdleThenHalfTurnGrab();
void Zombie_Init(Enemy *t);
void Zombie_LandThenGetUp();
void Zombie_LieAfterGrab();
void Zombie_LieForAWhile();
void Zombie_LieInWait(Enemy *t);
void Zombie_LieStill(Enemy *t);
void Zombie_LieStillRecheck(Enemy *t);
void Zombie_LieStillStart();
void Zombie_LieStillThenGetUp(Enemy *t);
void Zombie_LieWait(Enemy *t);
void Zombie_LieWaitLoop();
void Zombie_LieWaitRecheck();
void Zombie_LieWaitStart();
void Zombie_MarkSetAndRunStep();
void Zombie_Move();
void Zombie_OpenDoor();
void Zombie_Patrol();
void Zombie_Pause(Enemy *t);
void Zombie_ReachChase(Enemy *t);
void Zombie_ReachForTarget(Enemy *t);
void Zombie_ReturnHome(Enemy *t);
void Zombie_RunGrab();
void Zombie_Rush(Enemy *t);
void Zombie_SlowRouteWalk(Enemy *t);
void Zombie_SlowRouteWalkLoop();
void Zombie_SlowRouteWalkStart();
void Zombie_StandAtPlacement(Enemy *t);
void Zombie_TurnGrabEnd();
void Zombie_TurnGrabStart();
void Zombie_TurnGrabTurn();
void Zombie_UseDoor(Enemy *t);
void Zombie_WalkAfterTarget(Enemy *t);
void Zombie_WalkOutOfDoor();
void Zombie_WalkRoute(Enemy *t);
void Zombie_WalkRouteGoalUntilWait();
void Zombie_WalkRouteLoop(Enemy *t);
void Zombie_WalkRouteStart(Enemy *t);
void Zombie_WalkRouteTurnTimer(Enemy *t);
void Zombie_WalkSlopeMinus();
void Zombie_WalkSlopePlus();
#ifdef VERSION_F2
extern unsigned char Zombie_StepGoToRouteDoor[];
void Enemy45_StayHidden();
void Zombie_ChaseAroundSlowDown();
void Zombie_ChaseAroundWalk();
void Zombie_ChaseNearHome();
void Zombie_ComeInByDoor();
void Zombie_GoToTargetPlayTurn();
void Zombie_GoToTargetProbeAhead();
void Zombie_GoToTargetWalkAndTurn();
void Zombie_ReturnToRoom();
void Zombie_TurnGrabFinish();
void Zombie_TurnGrabHalfTurn();
void Zombie_TurnGrabReach();
void Zombie_TurnGrabSettle();
void Zombie_WaitToAppear();
void f2_func_00678E60();
void func_006762D0();
void func_006762E0();
void func_00677170();
void func_00677180();
void func_006775C0();
void func_006776A0();
void func_00678FE0();
void func_00679230();
void tick_enemy_wait_step();
void update_item_wait_state();
void update_item_wait_state_b();
#endif

#ifdef VERSION_F2
/* Movement. */
void (*jtbl_006E4A10[38])(Enemy *) = {
    (void (*)(Enemy *))Zombie_Idle, (void (*)(Enemy *))Zombie_WalkRoute, (void (*)(Enemy *))Zombie_WalkSlopePlus,
    (void (*)(Enemy *))Zombie_WalkSlopeMinus, (void (*)(Enemy *))Zombie_Chase, (void (*)(Enemy *))Zombie_Rush,
    (void (*)(Enemy *))Zombie_Pause, (void (*)(Enemy *))func_006762D0, (void (*)(Enemy *))func_006762E0,
    (void (*)(Enemy *))Zombie_ReachForTarget, (void (*)(Enemy *))Zombie_Patrol, (void (*)(Enemy *))Zombie_HoldPose,
    (void (*)(Enemy *))Zombie_LieStill, (void (*)(Enemy *))Zombie_ChaseAround, (void (*)(Enemy *))Zombie_GoToPoint,
    (void (*)(Enemy *))func_00677170, (void (*)(Enemy *))func_00677180, (void (*)(Enemy *))Zombie_GoAroundObstacle,
    (void (*)(Enemy *))Zombie_ApproachObstacle, (void (*)(Enemy *))Zombie_ChaseNearHome,
    (void (*)(Enemy *))Zombie_ReturnHome, (void (*)(Enemy *))Zombie_Idle, (void (*)(Enemy *))Zombie_Idle,
    (void (*)(Enemy *))Zombie_FollowRoute, (void (*)(Enemy *))Zombie_StandAtPlacement,
    (void (*)(Enemy *))Zombie_LieWait, (void (*)(Enemy *))Zombie_SlowRouteWalk, (void (*)(Enemy *))Zombie_ReachChase,
    (void (*)(Enemy *))Zombie_LieAfterGrab, (void (*)(Enemy *))Zombie_GoToTargetNode,
    (void (*)(Enemy *))Zombie_LieInWait, (void (*)(Enemy *))Zombie_WalkAfterTarget, (void (*)(Enemy *))Zombie_StepGoToRouteDoor,
    (void (*)(Enemy *))Zombie_IdleThenHalfTurnGrab, (void (*)(Enemy *))f2_func_00678E60,
    (void (*)(Enemy *))func_00678FE0, (void (*)(Enemy *))Zombie_LieForAWhile, (void (*)(Enemy *))func_00679230,
};

/* Hidden. */
void (*D_006E4B60[4])(Enemy *t) = {
    (void (*)(Enemy *t))Enemy45_StayHidden, (void (*)(Enemy *t))Enemy45_StayHidden,
    (void (*)(Enemy *t))update_item_wait_state, (void (*)(Enemy *t))update_item_wait_state_b,
};

/* Zombie_UseDoor */
void (*jtbl_006E4C40[6])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_GoThroughDoor, (void (*)(Enemy *t))Zombie_OpenDoor,
    (void (*)(Enemy *t))Zombie_DoorDelay, (void (*)(Enemy *t))Zombie_GoThroughDoor,
    (void (*)(Enemy *t))Zombie_ComeInByDoor, (void (*)(Enemy *t))Zombie_WalkOutOfDoor,
};

/* Zombie_WalkRoute */
void (*jtbl_006E5200[4])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_WalkRouteStart, (void (*)(Enemy *t))Zombie_WalkRouteTurnTimer,
    (void (*)(Enemy *t))tick_enemy_wait_step, (void (*)(Enemy *t))Zombie_WalkRouteLoop,
};
#else
/* Actions. */
void (*D_006E49E0[12])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_Init, (void (*)(Enemy *t))Zombie_Move, (void (*)(Enemy *t))Zombie_RunGrab,
    (void (*)(Enemy *t))Zombie_MarkSetAndRunStep, (void (*)(Enemy *t))Zombie_Downed,
    (void (*)(Enemy *t))Zombie_RunSpecialStep, (void (*)(Enemy *t))Enemy_PlayLoopingMotion,
    (void (*)(Enemy *t))Zombie_UseDoor, (void (*)(Enemy *t))Enemy_PlayLoopingMotion,
    (void (*)(Enemy *t))Enemy_PlayLoopingMotion, (void (*)(Enemy *t))Zombie_ReenterRoom,
    (void (*)(Enemy *t))Enemy_PlayLoopingMotion,
};

/* Movement. */
void (*jtbl_006E4A10[38])(Enemy *) = {
    (void (*)(Enemy *))Zombie_Idle, (void (*)(Enemy *))Zombie_WalkRoute, (void (*)(Enemy *))Zombie_WalkSlopePlus,
    (void (*)(Enemy *))Zombie_WalkSlopeMinus, (void (*)(Enemy *))Zombie_Chase, (void (*)(Enemy *))Zombie_Rush,
    (void (*)(Enemy *))Zombie_Pause, (void (*)(Enemy *))Zombie_ChaseSlopePlus,
    (void (*)(Enemy *))Zombie_ChaseSlopeMinus, (void (*)(Enemy *))Zombie_ReachForTarget,
    (void (*)(Enemy *))Zombie_Patrol, (void (*)(Enemy *))Zombie_HoldPose, (void (*)(Enemy *))Zombie_LieStill,
    (void (*)(Enemy *))Zombie_ChaseAround, (void (*)(Enemy *))Zombie_GoToPoint, (void (*)(Enemy *))Zombie_GoSlopePlus,
    (void (*)(Enemy *))Zombie_GoSlopeMinus, (void (*)(Enemy *))Zombie_GoAroundObstacle,
    (void (*)(Enemy *))Zombie_ApproachObstacle, (void (*)(Enemy *))Zombie_ChaseDirect,
    (void (*)(Enemy *))Zombie_ReturnHome, (void (*)(Enemy *))Zombie_WalkToMark, (void (*)(Enemy *))Zombie_ActAtMark,
    (void (*)(Enemy *))Zombie_FollowRoute, (void (*)(Enemy *))Zombie_StandAtPlacement,
    (void (*)(Enemy *))Zombie_LieWait, (void (*)(Enemy *))Zombie_SlowRouteWalk, (void (*)(Enemy *))Zombie_ReachChase,
    (void (*)(Enemy *))Zombie_LieAfterGrab, (void (*)(Enemy *))Zombie_GoToTargetNode,
    (void (*)(Enemy *))Zombie_LieInWait, (void (*)(Enemy *))Zombie_WalkAfterTarget,
    (void (*)(Enemy *))Zombie_WalkRouteToNextDoor, (void (*)(Enemy *))Zombie_IdleThenHalfTurnGrab,
    (void (*)(Enemy *))Zombie_LieUntilTargetNear, (void (*)(Enemy *))Zombie_LieUntilTargetNearOtherPose,
    (void (*)(Enemy *))Zombie_LieForAWhile, (void (*)(Enemy *))Zombie_SlideBackToSavedPlace,
};

/* Waiting and entering. */
void (*D_006E4B60[55])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_IdleUntilSetReleased, (void (*)(Enemy *t))Zombie_IdleUntilSetReleased,
    (void (*)(Enemy *t))Zombie_WaitThenEnterByDoor, (void (*)(Enemy *t))Zombie_WaitForRelease,
    (void (*)(Enemy *t))Zombie_WaitForSetThenGetUp, (void (*)(Enemy *t))Zombie_WaitForSetThenDown,
    (void (*)(Enemy *t))Zombie_WaitForSetThenStand, (void (*)(Enemy *t))Zombie_WaitForSetThenDownVariant,
    (void (*)(Enemy *t))Zombie_HoldUntilReleased, (void (*)(Enemy *t))Zombie_WaitLyingThenRise,
    (void (*)(Enemy *t))Zombie_WaitThenFallIn, (void (*)(Enemy *t))Zombie_SetFlagAndLeave,
    (void (*)(Enemy *t))Zombie_WaitForSetThenWalk, (void (*)(Enemy *t))Zombie_WaitForSetThenReach,
    (void (*)(Enemy *t))Zombie_HideThenChooseStep,
    (void (*)(Enemy *t))replay_roster_interaction_class_into_motion_wait_or_three_clip_chain,
    (void (*)(Enemy *t))Zombie_HideThenReturnToStandSpot, (void (*)(Enemy *t))Zombie_HideInPlace,
    (void (*)(Enemy *t))Zombie_HideThenWalkIn, (void (*)(Enemy *t))Zombie_HideThenShowAndChoose,
    (void (*)(Enemy *t))Zombie_HideThenGetUp, (void (*)(Enemy *t))Zombie_RunMotionChain,
    (void (*)(Enemy *t))Zombie_EnterHoldPose, (void (*)(Enemy *t))Zombie_ShowAndWalk,
    (void (*)(Enemy *t))Zombie_WaitForEventThenLeave, (void (*)(Enemy *t))Zombie_HideThenWalkForAWhile,
    (void (*)(Enemy *t))Zombie_WaitHiddenThenLieStill, (void (*)(Enemy *t))Zombie_WalkToRoutePoint,
    (void (*)(Enemy *t))Zombie_DropOnFlag, (void (*)(Enemy *t))Zombie_WaitThenSlowWalkIn,
    (void (*)(Enemy *t))Zombie_EndActionStep, (void (*)(Enemy *t))Zombie_EndActionStep,
    (void (*)(Enemy *t))Zombie_DropToFloor, (void (*)(Enemy *t))Zombie_HideThenWalkAndGetUp,
    (void (*)(Enemy *t))Zombie_WaitThenDropIn, (void (*)(Enemy *t))Zombie_WaitThenAttackIn,
    (void (*)(Enemy *t))Zombie_StandThenRaiseFlag, (void (*)(Enemy *t))Zombie_StandThenStart,
    (void (*)(Enemy *t))Zombie_LieThenStart, (void (*)(Enemy *t))Zombie_LieThenStartOtherPose,
    (void (*)(Enemy *t))Zombie_EndActionStep, (void (*)(Enemy *t))Zombie_EndActionStep,
    (void (*)(Enemy *t))Zombie_EndActionStep, (void (*)(Enemy *t))Zombie_EndActionStep,
    (void (*)(Enemy *t))Zombie_EndActionStep, (void (*)(Enemy *t))Zombie_EndActionStep,
    (void (*)(Enemy *t))Zombie_EndActionStep, (void (*)(Enemy *t))Zombie_EndActionStep,
    (void (*)(Enemy *t))Zombie_EndActionStep, (void (*)(Enemy *t))Zombie_EndActionStep,
    (void (*)(Enemy *t))Zombie_EndActionStep, (void (*)(Enemy *t))Zombie_EndActionStep,
    (void (*)(Enemy *t))Zombie_EndActionStep, (void (*)(Enemy *t))Zombie_EndActionStep,
    (void (*)(Enemy *t))Zombie_EndActionStep,
};

/* Zombie_UseDoor */
void (*jtbl_006E4C40[7])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_GoThroughDoor, (void (*)(Enemy *t))Zombie_OpenDoor,
    (void (*)(Enemy *t))Zombie_DoorDelay, (void (*)(Enemy *t))Zombie_ClearDoorway,
    (void (*)(Enemy *t))Zombie_ComeInDoor, (void (*)(Enemy *t))Zombie_WalkOutOfDoor,
    (void (*)(Enemy *t))Zombie_ComeInLinkedDoor,
};

/* Zombie_WalkRoute */
void (*jtbl_006E5200[4])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_WalkRouteStart, (void (*)(Enemy *t))Zombie_WalkRouteTurnTimer,
    (void (*)(Enemy *t))Zombie_WalkRouteRecheck, (void (*)(Enemy *t))Zombie_WalkRouteLoop,
};
#endif

/* Zombie_HoldPose */
void (*jtbl_006E5310[3])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_HoldPoseStart, (void (*)(Enemy *t))Zombie_HoldPoseLoop,
    (void (*)(Enemy *t))Zombie_HoldPoseRecheck,
};

/* Zombie_LieStill */
void (*jtbl_006E5320[3])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_LieStillStart, (void (*)(Enemy *t))Zombie_LieStillThenGetUp,
    (void (*)(Enemy *t))Zombie_LieStillRecheck,
};

#ifdef VERSION_F2
/* Zombie_ChaseAround */
void (*jtbl_006E5340[5])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ChaseAroundStart, (void (*)(Enemy *t))Zombie_ChaseAroundTurn,
    (void (*)(Enemy *t))Zombie_ChaseAroundWalk, (void (*)(Enemy *t))Zombie_ChaseRushStart,
    (void (*)(Enemy *t))Zombie_ChaseAroundSlowDown,
};

/* Zombie_ApproachObstacle */
void (*jtbl_006E5360[5])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ApproachObstacleStart, (void (*)(Enemy *t))Zombie_ApproachObstacleTurn,
    (void (*)(Enemy *t))Zombie_ApproachObstacleNext, (void (*)(Enemy *t))func_006775C0,
    (void (*)(Enemy *t))func_006776A0,
};
#else
/* Zombie_ChaseAround */
void (*jtbl_006E5340[6])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ChaseAroundStart, (void (*)(Enemy *t))Zombie_ChaseAroundTurn,
    (void (*)(Enemy *t))Zombie_ApproachDetourGoal, (void (*)(Enemy *t))Zombie_ChaseRushStart,
    (void (*)(Enemy *t))Zombie_ChaseAroundLoop, (void (*)(Enemy *t))Zombie_GoToPointFinish,
};

/* Zombie_ApproachObstacle */
void (*jtbl_006E5360[5])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ApproachObstacleStart, (void (*)(Enemy *t))Zombie_ApproachObstacleTurn,
    (void (*)(Enemy *t))Zombie_ApproachObstacleNext, (void (*)(Enemy *t))Zombie_ApproachObstacleProbe,
    (void (*)(Enemy *t))Zombie_ApproachObstacleFinish,
};
#endif

/* Zombie_LieWait */
void (*jtbl_006E53E8[3])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_LieWaitStart, (void (*)(Enemy *t))Zombie_LieWaitLoop,
    (void (*)(Enemy *t))Zombie_LieWaitRecheck,
};

/* Zombie_SlowRouteWalk */
void (*jtbl_006E53F8[3])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_SlowRouteWalkStart, (void (*)(Enemy *t))Zombie_WalkRouteGoalUntilWait,
    (void (*)(Enemy *t))Zombie_SlowRouteWalkLoop,
};

#ifdef VERSION_F2
/* Zombie_GoToTargetNode */
void (*jtbl_006E5410[5])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_GoToTargetNodeStart, (void (*)(Enemy *t))Zombie_GoToTargetWalkAndTurn,
    (void (*)(Enemy *t))Zombie_GoToTargetPlayTurn, (void (*)(Enemy *t))Zombie_GoToTargetProbeAhead,
    (void (*)(Enemy *t))Zombie_GoToTargetNodeFinish,
};
#else
/* Zombie_GoToTargetNode */
void (*jtbl_006E5410[5])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_GoToTargetNodeStart, (void (*)(Enemy *t))Zombie_GoToTargetNodeTurn,
    (void (*)(Enemy *t))Zombie_GoToTargetNodeLoop, (void (*)(Enemy *t))Zombie_GoToTargetNodeProbe,
    (void (*)(Enemy *t))Zombie_GoToTargetNodeFinish,
};
#endif

/* Zombie_TurnGrab */
void (*jtbl_006E5518[3])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_TurnGrabStart, (void (*)(Enemy *t))Zombie_TurnGrabTurn,
    (void (*)(Enemy *t))Zombie_TurnGrabEnd,
};

#ifdef VERSION_F2
/* Zombie_HalfTurnGrab */
void (*jtbl_006E5530[5])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_HalfTurnGrabStart, (void (*)(Enemy *t))Zombie_TurnGrabHalfTurn,
    (void (*)(Enemy *t))Zombie_TurnGrabSettle, (void (*)(Enemy *t))Zombie_TurnGrabReach,
    (void (*)(Enemy *t))Zombie_TurnGrabFinish,
};
#else
/* Zombie_HalfTurnGrab */
void (*jtbl_006E5530[5])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_HalfTurnGrabStart, (void (*)(Enemy *t))Zombie_HalfTurnGrabTurn,
    (void (*)(Enemy *t))Zombie_HalfTurnGrabLunge, (void (*)(Enemy *t))Zombie_HalfTurnGrabFace,
    (void (*)(Enemy *t))Zombie_HalfTurnGrabCatch,
};
#endif

/* Zombie_Drop */
void (*jtbl_006E55C8[3])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_DropStart, (void (*)(Enemy *t))Zombie_FallToFloor,
    (void (*)(Enemy *t))Zombie_LandThenGetUp,
};

#ifdef VERSION_F2
/* Actions. */
void (*D_00726530[12])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_Init, (void (*)(Enemy *t))Zombie_Move, (void (*)(Enemy *t))Zombie_RunGrab,
    (void (*)(Enemy *t))Zombie_MarkSetAndRunStep, (void (*)(Enemy *t))Zombie_Downed,
    (void (*)(Enemy *t))Zombie_WaitToAppear, (void (*)(Enemy *t))Enemy_PlayLoopingMotion,
    (void (*)(Enemy *t))Zombie_UseDoor, (void (*)(Enemy *t))Enemy_PlayLoopingMotion,
    (void (*)(Enemy *t))Enemy_PlayLoopingMotion, (void (*)(Enemy *t))Zombie_ReturnToRoom,
    (void (*)(Enemy *t))Enemy_PlayLoopingMotion,
};
#endif

#ifdef VERSION_F2
KnockDef D_007267B8[2] __attribute__((aligned(8))) = {
    { 3000, 1875, 6 },
    { -4000, -1875, 6 },
};
#else
KnockDef D_006E4C78[2] __attribute__((aligned(8))) = {
    { 3000, 1875, 6 },
    { -4000, -1875, 6 },
};
#endif

#ifdef VERSION_F2
u32 D_00720C20[20] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0xC1200000U, 0x41200000U,
    0x42000000U, 0x0000000AU, 0x00000000U, 0xC28C0000U, 0x40A00000U, 0x41F00000U, 0x00000003U, 0x00000000U,
    0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U,
};

u32 D_00720C70[20] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x0000000EU, 0x00000000U, 0xC1200000U, 0x41200000U,
    0x42000000U, 0x00000008U, 0x00000000U, 0xC28C0000U, 0x40A00000U, 0x41F00000U, 0x00000003U, 0x00000000U,
    0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U,
};
#endif

#ifdef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F2;
#endif

#ifdef VERSION_F2
u32 D_00720CC0[10] = {
    0x00000000U, 0x00000000U, 0x41F00000U, 0x41F00000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U,
};

u32 D_00720CF0[4] = {
    (u32)D_00720CC0, 0x00000000U, 0x00000000U, 0x00000000U,
};

CategoryMot12F2 D_00720D00[67] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 110, 110 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 113, 113 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 122, 122 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 123, 123 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 116, 116 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 314, 314 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 315, 315 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 320, 320 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 321, 321 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 370, 370 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 371, 371 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 319, 319 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 341, 341 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 342, 342 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 140, 140 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 141, 141 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 142, 142 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 144, 144 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 145, 145 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 134, 134 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 133, 133 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 413, 413 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 401, 401 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 500, 500 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 501, 501 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 403, 403 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 404, 404 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 418, 418 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 419, 419 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 420, 420 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 508, 508 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 422, 422 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 423, 423 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 405, 405 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 504, 504 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 505, 505 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 407, 407 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 408, 408 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 409, 409 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 411, 411 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 506, 506 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 507, 507 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 121, 121 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 130, 130 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 131, 131 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 132, 132 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 316, 316 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 331, 331 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 136, 136 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 146, 146 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 413, 413 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 450, 450 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 452, 452 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 453, 453 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 451, 451 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 317, 317 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 137, 137 },
};

u32 D_00721030[16] = {
    0x00140001U, 0xFF150906U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00721070[16] = {
    0x00140001U, 0xFF0E0705U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#endif

u32 D_006E0350[16] = {
    0xFFFF0001U, 0xFF150906U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E0390[16] = {
    0xFFFF0001U, 0xFF0E0705U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E03D0[16] = {
    0xFFFF0001U, 0xFF140704U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E0410[16] = {
    0xFFFF0001U, 0xFF0E0604U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

#ifndef VERSION_F2
u32 D_006E0460[4] = {
    (u32)D_006E03D0, (u32)D_006E0410, 0x00000000U, 0x00000000U,
};
#endif

u32 D_006E0470[8] = {
    0x00000000U, 0x41200000U, 0x41700000U, 0x42480000U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
};

u32 D_006E0490[8] = {
    0x00000000U, 0x00000000U, 0xC1200000U, 0x428C0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
};

u32 D_006E04B0[8] = {
    0xBF800000U, 0xBF800000U, 0xBF800000U, 0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
};

u32 D_006E04D0[4] = {
    (u32)D_006E0470, (u32)D_006E0490, (u32)D_006E04B0, 0x00000000U,
};

#ifdef VERSION_F2
/* The local offset used while the zombie moves toward a route point. */
f32 D_007267C8[3] = { 0.0f, 0.0f, 5.0f };

/* Initial motion when the zombie starts down. */
u8 D_006E4CA0[] = { 18, 18, 19, 19, 46, 22, 23, 18, 0, 19, 18, 18, 20 };

u8 D_006E4CC0[48] = {
    0, 0, 0, 0x32, 0x13, 0x12, 0x16, 0x17, 0x18, 0x30, 0x13, 0x32, 0x12, 0x12, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0,
    0x30, 0, 0, 6, 0x1E, 0, 0, 0x14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#endif

/* Puts pos on point c of the link out of room `to`'s route record for neighbour b (coming from a, or any when a is
   -1), moved up to 70 units in a random direction across the floor. Returns 1 when that is the link's last point,
   0 when not, and -1 when there is no such point.
   Both games. */
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 to, s8 a, s8 b, s32 c) {
    s32 *tbl = D_00306634[0];
    u16 *keys;
    s32 n;
    u16 key;
    s32 idx = -1;
    s32 i;
    s8 *link;
    s32 *ofs;
    s32 *rec;
    s8 at;
    s32 pt;
    u16 ang;
    f32 r;

    n = tbl[0];
    keys = (u16 *)(tbl + 1);
    if (n == 0) {
        return -1;
    }
    key = ((u16)to << 8) | gRoomVariant[to];
    i = 0;
    do {
        if (keys[i] == key) {
            idx = i;
            break;
        }
        i++;
    } while (i != n);
    if (i == n) {
        return idx;
    }
    rec = (s32 *)((u8 *)((s32 *)keys + n) + keys[n + idx]);
    if (rec[0] * rec[1] == 0) {
        return -1;
    }
    ofs = &rec[rec[0] + 2];
    for (i = 0; i < rec[1]; i++) {
        link = (s8 *)rec + *ofs++;
        if (link[0] == b && link[1] == a) {
            break;
        }
        if (link[0] == b && a == -1) {
            break;
        }
    }
    if (i == rec[1] || link[2] == 0) {
        return -1;
    }
    at = c;
    pt = link[3 + at];
    if (!(pt < rec[0])) {
        return -1;
    }
    *(Vec3 *)pos = *(Vec3 *)((u8 *)rec + rec[2 + pt]);
    ang = random_number(1);
    r = random_number(1) % 0x47;
    pos[0] += r * func_003400C0((s16)ang);
    pos[2] += r * func_00340100((s16)ang);
    return at + 1 == link[2];
}
/* Picks a point on its route between two route nodes, with no next node asked for.
   Both games. */
s8 Enemy_PickRoutePoint(f32 *pos, s8 a, s8 c) {
    return sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, a, -1, c, 0);
}


/* The room's route points (D_00306634[0]): a count, then a key (room << 8 | its variant) for each room, then the
   offset of each room's record. A record holds the point count, the link count, each point's offset and each link's
   offset; a link is {node, from, count, points[]}. */
/* Of the points on the link out of room `to`'s record for neighbour `a` (coming from b, or any when to == b), the index
   of the one nearest pos; -1 when there is none.
   Both games. */
s8 Route_FindNearestLinkPoint(f32 *pos, s8 to, s8 a, s8 b);
s8 Route_FindNearestLinkPoint(f32 *pos, s8 to, s8 a, s8 b) {
    s32 *tbl = D_00306634[0];
    u16 *keys;
    s32 n;
    u16 key;
    s32 idx = -1;
    s32 i;
    s8 *link;
    s32 *ofs;
    s32 best;
    s32 *rec;
    s32 k;
    f32 d;
    f32 min;

    if ((n = *tbl++) == 0) {
        return -1;
    }
    keys = (u16 *)tbl;
    key = ((u16)to << 8) | gRoomVariant[to];
    i = 0;
    do {
        if (keys[i] == key) {
            idx = i;
            break;
        }
        i++;
    } while (i != n);
    if (i == n) {
        return idx;
    }
    rec = (s32 *)((u8 *)((s32 *)keys + n) + keys[n + idx]);
    if (rec[0] * rec[1] == 0) {
        return -1;
    }
    ofs = &rec[rec[0] + 2];
    for (i = 0; i < rec[1]; i++) {
        link = (s8 *)rec + *ofs++;
        if (link[1] == a && (link[0] == b || to == b)) {
            break;
        }
    }
    if (i == rec[1] || link[2] == 0) {
        return -1;
    }
    for (k = 0; k < link[2]; k++) {
        if (!(link[3 + k] < rec[0])) {
            return -1;
        }
        d = flvecCalcDistance(pos, (f32 *)((u8 *)rec + rec[2 + link[3 + k]]));
        if (k == 0) {
            min = d;
            best = 0;
        } else if (d < min) {
            min = d;
            best = k;
        }
    }
    return best;
}
/* The zombie's frame: it keeps its old position and angles, looks at its target, answers a hit, runs the function
   of its current action, moves, applies pushes and tells the other players what it did; a zombie whose enemy set is
   in another room goes to its out-of-room action.
   File 2 only counts water over floor kind 2, runs func_00688440 after the action (with 1 while moving) and uses its own tables.
   Both games. */
void Zombie_Update(Thing *t) {
    f32 p[3];
    u8 kind;

    *(Vec3f *)t->prevPos = *(Vec3f *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    Thing_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0 && Zombie_ReactToHit(t, 0) != 0) {
        Zombie_SetWait(t);
        if (t->scripted == 0) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unk4 == 6 ? 0x2D : 0x2A);
        }
    }
    *(Vec3f *)p = *(Vec3f *)t->pos;
    p[1] += 200.0f;
    Coll_GetFloorHeight(p, &kind, 0x81);
#ifdef VERSION_F2
    if (kind == 0x81 && t->floorKind == 2) { /* File 2 also wants floor kind 2 */
#else
    if (kind == 0x81) {
#endif
        t->unkD7D = 1;
    } else {
        t->unkD7D = 0;
    }
    Enemy_Wither(t);
    t->unkC29 = t->posture;
    if (t->hp <= 0 || ((t->unkB9B & 1) && t->params[2] != 0)) {
        t->enemyFlags |= 1;
        if (t->hp > 0) {
            t->enemyFlags &= ~0x200;
        } else {
            t->enemyFlags |= 0x200;
        }
    } else {
        t->enemyFlags &= ~1;
        t->enemyFlags &= ~0x200;
    }
    t->enemyFlags &= ~0x908;
    if (t->unk4 == 6) {
        t->enemyFlags |= 0x10;
    }
#ifdef VERSION_F2
    D_00726530[t->act[0]](t);
    if (t->visible == 1) {
        Zone_CheckFloorSwitches(t);
    }
    if (t->act[0] == 1) {
        func_00688440(t, 1);
    } else {
        func_00688440(t, 0);
    }
#else
    D_006E49E0[t->act[0]](t);
    if (t->visible == 1) {
        Zone_CheckFloorSwitches(t);
    }
#endif
    if (t->unkC82 == 0) {
        Char_RotatedDisplacement(t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, VER_LABEL(D_006E4C78, D_007267B8), t->unkD1C);
    Zombie_ApplyPushes(t);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    VER_LABEL(Zombie_SendEventOnce, Zombie_SendEventOnceF2)(t);
    if (t->act[0] != 0 && (t->act[0] != 5 || t->act[1] != 0x11) && gOptions.room != gEnemySets[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 0x11;
        t->act[2] = 0;
        t->act[3] = 0;
    }
}

/* Tells the other players about the zombie once, with a message number that depends on its kind and the room.
   File 1 only. */
void Zombie_SendEventOnce(Thing *t) {
    if ((t->unk4 == 0 || t->unk4 == 8) && t->unkBA7 != 0) {
        send_once_actor_event_from_four_scenario_tables_candidate(t, 2);
        return;
    }
    if (t->unk4 == 1) {
        if (D_0023AD30[t->params[3]][t->scenario] >= 0) {
            send_once_actor_event_from_four_scenario_tables_candidate(t, 1);
        }
    } else {
        send_once_actor_event_from_four_scenario_tables_candidate(t, 0);
    }
}

/* Sets the zombie up when it appears: its gravity, shadow and collision sphere by its variant, then its first action.
   That is lying down or waiting as its enemy set says, hidden when its room isn't the one we see, and otherwise
   idling.
   File 2 has no wake-up case (unk4 0x63), keeps the zombie still (moveFlags 5) while it plays its hidden step,
   and uses motion 0x13 for kind 9.
   Both games. */
void Zombie_Init(Thing *t) {
    u8 k;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->unkC37 = 0;
    t->knockDown = 0;
    t->noFloor = 1;
    switch (t->def) {
    case 0x50:
        t->gravity = D_00239E7C;
        break;
    case 0x51:
        t->gravity = -7.5f;
        break;
    case 0x55:
        t->gravity = -2.25f;
        break;
    }
    t->enemyFlags |= 0x201;
    t->unkD45 = 0;
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    if (Zombie_HasAltBody(t)) {
        if (t->unk4 == 9) {
            if (is_session_offline() == 1) {
                t->shadowDef = D_006E0450[5];
            } else {
                t->shadowDef = D_006E0450[3];
            }
            t->hitShape = D_006DFD48[1];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][0];
        } else {
            t->shadowDef = D_006E0450[1];
            t->hitShape = D_006DFD48[1];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][0];
        }
        t->unkB9B = 1;
        t->unkD55 = 0xE;
        t->lookBone = 0xE;
        t->unk551 = 8;
        t->pushA.arg = 3;
        t->pushB.arg = 8;
    } else {
        if (t->unk4 == 6) {
            t->shadowDef = D_006E0450[0];
            t->hitShape = D_006DFD48[2];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][0];
        } else if (t->unk4 == 9) {
            if (is_session_offline() == 1) {
                t->shadowDef = D_006E0450[4];
            } else {
                t->shadowDef = D_006E0450[2];
            }
            t->hitShape = D_006DFD48[0];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][1];
        } else {
            t->shadowDef = D_006E0450[0];
            t->hitShape = D_006DFD48[0];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][0];
        }
        t->unkB9B = 0;
        t->unkD55 = 0x15;
        t->unk551 = 0xA;
        t->lookBone = 0x15;
        t->unkBA8 = 0x18;
        t->pushA.arg = 3;
        t->pushB.arg = 0xA;
    }
    t->unkD2C = 0;
    t->unkD40 = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    construct_actor_attached_type32_effect_unless_definition_excludes_candidate(t, 3);
    if (gOptions.room != gEnemySets[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 0x11;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        Zombie_SetMotion(t, 0, 0);
        return;
    }
    if (gEnemySets[t->set].dead & 3) {
        Zombie_SetMotionBlend(t, D_006E4CA0[t->unkB9E], 0);
        if (gEnemySets[t->set].dead & 1) {
            t->act[2] = 5;
            t->hp = 0;
        } else {
            t->act[2] = 6;
        }
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[3] = 0;
        goto done;
    }
#ifdef VERSION_F2
    /* File 2 has no wake-up case (unk4 0x63) and keeps the zombie still while it plays its hidden step */
    if (t->unkC2B != 0) {
        t->moveFlags = 5;
        Zombie_SetMotionBlend(t, D_006E4CC0[t->unkC2B], 0);
#else
    if (t->unk4 == 0x63) {
        t->unk4 = 0;
        t->act[0] = 4;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
    } else if ((k = t->unkC2B) != 0) {
        Zombie_SetMotionBlend(t, D_006E4CC0[k], 0);
#endif
        t->act[0] = 5;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        if ((u32)(t->unkC2B - 0xF) <= 1 || t->unkC2B == 0x11) {
            t->visible = 0;
        }
        return;
    } else {
        Zombie_SetMotionBlend(t, 0, 0);
        if (gEnemySets[t->set].dead & 8) {
            create_three_model_works(t, 3);
        }
        t->posture = 0;
        if (t->unk4 == 6) {
            Zombie_ChooseActionKind6(t);
            return;
        }
        if (t->unk4 == 9) {
            Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
            t->act[0] = 1;
            t->act[1] = 0x19;
            t->act[2] = 0;
            t->act[3] = 0;
            t->posture = 1;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        }
    }
    Zombie_SetWait(t);
done:
    Enemy_SetEventCode(t, 0);
}

/* Action 1 (calm), kinds 6 and others in File 2: runs the function of its current step.
   Both games. */
void Zombie_RunMoveStep(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1 (calm), kind 7 (kinds 3 and 4 in File 2): runs the function of its current step and marks the zombie as
   not standing on a floor.
   Both games. */
void Zombie_MoveStepOffFloor(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
    t->noFloor = 1;
}

/* Action 1, step 0, sub-step 1 (File 2: also steps 0x15 and 0x16): plays its idle motion and goes back to idling
   when its wait, counted in loops of the motion, runs out; when it has a target it goes on to sub-step 2 with a
   short wait.
   Both games. */
void Zombie_IdleLoop(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->timer1 < 0) {
            Enemy_SaveStateAndEndAction(t);
        }
    } else if (t->enemyFlags & 0x800) {
        t->act[2]++;
        *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
    }
}

/* Action 1, step 0, sub-step 2 (File 2: also steps 0x15 and 0x16): waits a little; then it goes for its target when
   it still has one, else back to sub-step 1.
   Both games. */
void Zombie_WaitThenReact(Thing *t) {
    if (--*(s16 *)t->unkC < 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Action 1, step 1 (walking its route): runs the function of its current sub-step.
   Both games. */
void Zombie_WalkRoute(Thing *t) {
    jtbl_006E5200[t->act[2]](t);
}

/* Action 1, step 1, sub-step 0: starts walking to the next point of its route and, when its wait is longer than 600
   frames, works out when this motion ends.
   Both games. */
void Zombie_WalkRouteStart(Thing *t) {
    s32 rate;
    s16 timer;

    t->act[2]++;
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
    Enemy_UpdateRouteGoal(t, 0, (s8)t->unkB9D);
    rate = gFrameStep;
    timer = t->timer1;
    if (0x258 / rate < timer) {
        *(s16 *)t->unk10 = timer - (s16)(s32)(*(f32 *)t->layers[0].unk4 - t->layers[0].frame) / rate - 1;
    } else {
        *(s16 *)t->unk10 = -1;
    }
    t->unkC37 = 0;
}

/* Action 1, step 1, sub-step 3: walks along its route, turning to the next point, until this motion ends; then the
   next walking motion starts and it goes back to sub-step 1.
   Both games. */
void Zombie_WalkRouteLoop(Thing *t) {
    t->timer1--;
    Enemy_UpdateRouteGoal(t, 1, (s8)t->unkB9D);
    Enemy_TurnTowardPoint(t, (f32 *)t->unkC44, t->turnSpeed);
    if (tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed) > 0) {
        t->act[2] = 1;
        Zombie_SetMotionBlend(t, VER(5, 2), 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 1, step 5 (a short fast dash): runs the function of its current sub-step.
   Both games. */
void Zombie_Rush(Thing *t) {
    D_0023AD70[t->act[2]](t);
}

/* Action 1, step 5, sub-step 0: starts the walk motion at triple speed, three times over.
   Both games. */
void Zombie_RushStart(Thing *t) {
    t->act[2]++;
    t->unkC40 = 3.0f;
    t->timer1 = 3;
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 6 (a short pause): runs the function of its current sub-step.
   Both games. */
void Zombie_Pause(Thing *t) {
    D_0023AD78[t->act[2]](t);
}

/* Action 1, step 9 (reaching for its target): runs the function of its current sub-step.
   Both games. */
void Zombie_ReachForTarget(Thing *t) {
    D_0023AD90[t->act[2]](t);
}

/* Action 1, step 9, sub-step 0: starts the reaching motion and sets its posture to 1.
   Both games. */
void Zombie_ReachForTargetStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, VER(0x46, 0x22), 0);
    activate_actor_animation_track_banks(t);
    t->posture = 1;
}

/* Action 1, step 0xB (holding a pose for a while): runs the function of its current sub-step.
   Both games. */
void Zombie_HoldPose(Thing *t) {
    jtbl_006E5310[t->act[2]](t);
}

/* Action 1, step 0xB, sub-step 2: waits a little; then it goes for its target when it has one, else back to sub-
   step 1.
   Both games. */
void Zombie_HoldPoseRecheck(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--*(s16 *)t->unkC <= 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
}

/* Action 1, step 0xC (lying still): makes the zombie unhittable while it lies in its motion, and runs the function
   of its current sub-step.
   Both games. */
void Zombie_LieStill(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x201;
    jtbl_006E5320[t->act[2]](t);
}

/* Action 1, step 0xC, sub-step 1: lies there until its wait runs out, then gets up (action 4, step 4); when it has
   a target it goes on to the next sub-step with a short wait.
   Both games. */
void Zombie_LieStillThenGetUp(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        Enemy_EnterState(t, 4, 4);
    } else if (t->enemyFlags & 0x800) {
        t->act[2]++;
        *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
    }
}

/* Action 1, step 0xC, sub-step 2: after a short wait it gets up (action 4, step 4) when it still has a target, else
   goes back to sub-step 1.
   Both games. */
void Zombie_LieStillRecheck(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--*(s16 *)t->unkC < 0) {
        if (t->enemyFlags & 0x800) {
            Enemy_EnterState(t, 4, 4);
        } else {
            t->act[2] = 1;
        }
    }
}

/* Action 1, step 0xD (chasing its target, around a wall if needed): runs the function of its current sub-step.
   Both games. */
void Zombie_ChaseAround(Thing *t) {
    jtbl_006E5340[t->act[2]](t);
}

/* Action 1, step 0xD, sub-step 3: starts the walk motion at triple speed, three times over.
   Both games. */
void Zombie_ChaseRushStart(Thing *t) {
    t->act[2]++;
    t->unkC40 = 3.0f;
    t->timer1 = 3;
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0xE (going to a point): runs the function of its current sub-step.
   Both games. */
void Zombie_GoToPoint(Thing *t) {
    D_0023AD98[t->act[2]](t);
}

/* Action 1, step 0x11 (going to its destination around an obstacle): runs the function of its current sub-step.
   Both games. */
void Zombie_GoAroundObstacle(Thing *t) {
    D_0023ADB0[t->act[2]](t);
}

/* Action 1, step 0x12 (walking up to something solid ahead): runs the function of its current sub-step.
   Both games. */
void Zombie_ApproachObstacle(Thing *t) {
    jtbl_006E5360[t->act[2]](t);
}

/* Action 1, step 0x12, sub-step 1: turns to the heading it has stored, then starts its approach motion.
   Both games. */
void Zombie_ApproachObstacleTurn(Thing *t) {
    if (Enemy_TurnYawLimited(t, t->unk9A - t->rot[1], 0x80) != 0) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, VER(0x57, 0x32), 0);
        activate_actor_animation_track_banks(t);
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Action 1, step 0x12, sub-step 2: when its approach motion ends, clears one of its part flags and starts the next
   motion.
   Both games. */
void Zombie_ApproachObstacleNext(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2]++;
        t->parts[33] &= 0xFE;
        Zombie_SetMotionBlend(t, VER(0x58, 0x33), 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 1, step 0x14 (going back to where it started): runs the function of its current sub-step.
   Both games. */
void Zombie_ReturnHome(Thing *t) {
    D_0023ADB8[t->act[2]](t);
}

/* Action 1, step 0x17 (following its route without stopping): runs the function of its current sub-step.
   Both games. */
void Zombie_FollowRoute(Thing *t) {
    D_0023ADC8[t->act[2]](t);
}

/* Action 1, step 0x17, sub-step 0: heads for the next point of its route and starts walking.
   Both games. */
void Zombie_FollowRouteStart(Thing *t) {
    t->act[2]++;
    Enemy_UpdateRouteGoal(t, 0, (s8)t->unkB9D);
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x18 (standing where its enemy set placed it): makes the zombie unhittable and runs the function
   of its current sub-step.
   Both games. */
void Zombie_StandAtPlacement(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    D_0023ADD0[t->act[2]](t);
}

/* Action 1, step 0x19 (lying and waiting): runs the function of its current sub-step.
   Both games. */
void Zombie_LieWait(Thing *t) {
    jtbl_006E53E8[t->act[2]](t);
}

/* Action 1, step 0x1A (walking its route slowly): runs the function of its current sub-step.
   Both games. */
void Zombie_SlowRouteWalk(Thing *t) {
    jtbl_006E53F8[t->act[2]](t);
}

/* Action 1, step 0x1B (chasing its target with arms out): runs the function of its current sub-step.
   Both games. */
void Zombie_ReachChase(Thing *t) {
    D_0023ADD8[t->act[2]](t);
}

/* Action 1, step 0x1B, sub-step 0: starts the reaching walk after its target.
   Both games. */
void Zombie_ReachChaseStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, VER(0x46, 0x22), 0);
    activate_actor_animation_track_banks(t);
    Enemy_UpdateChaseGoal(t, 0);
}

/* Action 1, step 0x1B, sub-step 1: goes after its target, turning to it; picks what to do next when it faces the
   target within 100 units, and starts step 0x19 when it has lost it.
   Both games. */
void Zombie_ReachChaseLoop(Thing *t) {
    s16 err;
    s16 lim;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    Enemy_UpdateChaseGoal(t, 1);
    Enemy_TurnTowardPoint(t, (f32 *)t->unkC44, 0x40);
    lim = (u32)t->sightAngle >> 1;
    err = t->targetAngle;
    if (err >= -lim && err <= lim && t->targetDist < 100.0f) {
        Enemy_EndAction(t);
        return;
    }
    if (!(t->enemyFlags & 0x800)) {
        Enemy_EnterState(t, 1, 0x19);
    }
}

/* Action 1, step 0x1D (going to the route node nearest its target): sets its movement flags and runs the function
   of its current sub-step.
   Both games. */
void Zombie_GoToTargetNode(Thing *t) {
    t->moveFlags |= 5;
    jtbl_006E5410[t->act[2]](t);
}

/* Action 1, step 0x1E (lying in wait for a target): makes the zombie unhittable and runs the function of its
   current sub-step.
   Both games. */
void Zombie_LieInWait(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    D_0023ADE8[t->act[2]](t);
}

/* Action 1, step 0x1E, sub-step 0: starts the lying-in-wait motion and sets its posture to 1.
   Both games. */
void Zombie_LieInWaitStart(Thing *t) {
    t->act[2]++;
    t->posture = 1;
    Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x1E, sub-step 1: stays still until a target is within 150 units straight ahead, then grabs at it
   (action 2, step 5).
   Both games. */
void Zombie_LieInWaitForTarget(Thing *t) {
    s16 yaw;

    tick_actor_animation_tracks_candidate(t, 0.0f);
    if ((t->enemyFlags & 0x800) && t->target != NULL && t->targetDist <= 150.0f) {
        yaw = t->targetAngle;
        if (yaw <= 0x1000 && yaw >= -0x1000) {
            Enemy_EnterState(t, 2, 5);
            Enemy_ClearAndSendEvent(t, 0);
        }
    }
}

/* Action 1, step 0x1F (walking after its target): runs the function of its current sub-step.
   Both games. */
void Zombie_WalkAfterTarget(Thing *t) {
    D_0023ADF0[t->act[2]](t);
}

/* Action 1, step 0x1F, sub-step 0: starts walking after its target.
   Both games. */
void Zombie_WalkAfterTargetStart(Thing *t) {
    t->act[2]++;
    Enemy_UpdateChaseGoal(t, 0);
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Action 2 (grab), step 3 (turning toward its target): runs the function of its current sub-step.
   Both games. */
void Zombie_TurnGrab(Thing *t) {
    jtbl_006E5518[t->act[2]](t);
}

/* Action 2 (grab), step 5 (reaching for its target): runs the function of its current sub-step.
   Both games. */
void Zombie_ReachGrab(Thing *t) {
    D_0023AE08[t->act[2]](t);
}

/* Action 2, step 5, sub-step 0: starts the reaching motion, ready to grab whoever it touches.
   Both games. */
void Zombie_ReachGrabStart(Thing *t) {
    t->act[2]++;
    t->posture = 1;
    Zombie_SetMotionBlend(t, VER(0x47, 0x23), 0);
    t->grabAnswer = 0;
    t->parts[33] &= 0xFE;
    t->enemyFlags &= ~0x20;
}

/* Action 2 (grab), step 6 (turning half round to its target): runs the function of its current sub-step.
   Both games. */
void Zombie_HalfTurnGrab(Thing *t) {
    jtbl_006E5530[t->act[2]](t);
}

/* Action 2, step 0xA (dropping to the floor): sets its movement flags, marks it as off the floor, makes it
   unhittable and runs the function of its current sub-step.
   Both games. */
void Zombie_Drop(Thing *t) {
    t->moveFlags = 0x2C;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    jtbl_006E55C8[t->act[2]](t);
}

/* Action 2, step 0xB (a swipe): sets its movement flags, makes it unhittable and runs the function of its current
   sub-step.
   Both games. */
void Zombie_Swipe(Thing *t) {
    t->moveFlags = 0xD;
    t->noHitTimer = 0xFF;
    D_0023AE10[t->act[2]](t);
}

/* Action 2, step 0xB, sub-step 0: starts the swipe motion without blending and clears one of its part flags.
   Both games. */
void Zombie_SwipeStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotion(t, VER(0x73, 0x1B), 0);
    t->parts[33] &= 0xFE;
}

/* Action 5 (special: waiting out of play): runs the function of its current step, then sets one flag.
   Both games. */
void Zombie_RunSpecialStep(Thing *t) {
    D_006E4B60[t->act[1]](t);
    t->enemyFlags |= 0x100;
}

/* Action 5, step 6: stays still in its waiting motion until its enemy set may start, then, after that set's delay
   in seconds, starts action 4, step 5.
   Both games. */
void Zombie_WaitForSetThenStand(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 6;
        Zombie_SetMotionBlend(t, VER(0x38, 0x16), 0);
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 4, 5);
        }
        break;
    }
}

/* Action 5, step 9: hidden until its enemy set may start; then it lies in its lying motion, from a random frame,
   for that set's delay and gets up (action 4, step 4).
   File 1 only. */
void Zombie_WaitLyingThenRise(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 6;
        t->visible = 0;
        Zombie_SetMotionFromFrame(t, 0x61, 0, (random_number(1) & 0xFFFF) % 70);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->visible = 1;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 4, 4);
        }
        break;
    }
}

/* Action 5, step 0x11: stays hidden and out of play.
   File 1 only. */
void Zombie_HideInPlace(Thing *t) {
    t->visible = 0;
    t->moveFlags = 0x1F;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
}

/* An enemy waiting for event flag 0xBB1 (in its own time, 0xBB2 tenths of a second): it idles
   (motion 0x58 from a random frame) until the flag is set, then starts motion 0x25 or 0x10 (or,
   in step 2, walks out of view); with the flag already set it stays hidden. */
void flvecRotY(f32 *v, f32 rad);

/* Both games. */
static inline s32 EvFlag_IsSet(s32 id) {
    u8 flag = id;
    u32 word = gEventFlags[flag >> 5];

    return word & (1 << (flag & 0x1F));
}

/* Action 5, step 0x18: stands in its waiting motion, from a random frame and at its own speed, until the event flag
   of its enemy set is set; then it walks off and hides.
   Both games. */
void Zombie_WaitForEventThenLeave(Thing *t) {
    Vec3f d;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->unkC82 = 1;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        if (t->params[5] != 0 && EvFlag_IsSet(t->params[5])) {
            t->act[2] = 3;
            t->visible = 0;
            break;
        }
        t->act[2]++;
        if ((t->unkCC = (f32)(u32)t->params[VER(6, 7)] / 10.0f) <= 0.0f) {
            t->unkCC = 1.0f;
        }
        t->unkD0 = t->unkCC / 2.5f;
        Zombie_SetMotionFromFrame(t, VER(0x58, 0x33), 0, (random_number(1) & 0xFFFF) % 80);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, t->unkD0);
        if (t->params[5] != 0 && EvFlag_IsSet(t->params[5])) {
            t->act[2]++;
            if (random_number(1) & 0xFFFF & 1) {
                Zombie_SetMotionBlend(t, VER(0x25, 0x3E), 0);
            } else {
                Zombie_SetMotionBlend(t, VER(0x10, 0x36), 0);
            }
        }
        break;
    case 2:
        d = D_006E5670;
        flvecRotY(&d.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += d.x;
        t->pos[2] += d.z;
        if (tick_actor_animation_tracks_candidate(t, t->unkCC) > 0) {
            t->act[2]++;
            t->visible = 0;
        }
        break;
    case 3:
        t->visible = 0;
        break;
    }
}

/* Action 7 (door): runs the function of its current step.
   Both games. */
void Zombie_UseDoor(Thing *t) {
    jtbl_006E4C40[t->act[1]](t);
}

/* Action 7, step 2 (waiting by a door): makes the zombie unhittable and runs the function of its current sub-step.
   Both games. */
void Zombie_DoorDelay(Thing *t) {
    t->moveFlags = 0x1F;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    D_0023AE20[t->act[2]](t);
}

/* Action 7, step 2, sub-step 0: starts its idle motion and a wait of two seconds.
   Both games. */
void Zombie_DoorDelayStart(Thing *t) {
    t->act[2]++;
    t->timer1 = 0x78 / gFrameStep;
    Zombie_SetMotionBlend(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Tells whether this zombie's definition marks it as the alternative body type (the one with other bones and hit
   shape).
   Both games. */
s32 Zombie_HasAltBody(Thing *t) {
    return gThingKinds[t->kind].defs[t->def].unk5 == 1;
}

/* Applies the zombie's two pushes (body rotations); they last only one frame unless it is on a slope.
   Both games. */
void Zombie_ApplyPushes(Thing *t) {
    if (t->pushA.v != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(t, t->pushA.arg, &t->pushA);
    }
    if (t->pushB.v != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(t, t->pushB.arg, &t->pushB);
    }
    if (t->unkD45 == 0) {
        t->pushA.v = 0;
        t->pushB.v = 0;
    }
}

#ifdef VERSION_F1
/* Samples the floor height under two body bones of the zombie (preserving its own floor fields) and steps its two
   slope push angles toward the incline between those bones and its origin.
   File 1 only. */
void Zombie_AlignPoseToSlope(Thing *t, s8 reverse) {
    Vec3 frontPos;
    Vec3 backPos;
    s16 frontAng[4];
    s16 backAng[4];
    ZombieSavedFloor saved;

    saved = *(ZombieSavedFloor *)&t->floorY;
    if (Zombie_HasAltBody(t)) {
        frontPos = *(Vec3 *)((FlBone **)((Slot1468 *)t->model)->blockTable)[7]->world[3];
        frontPos.y += 200.0f;
        Char_FindFloor(t, &frontPos.x, 1);
        if (t->floorKind != 1) {
            Char_FindFloor(t, &frontPos.x, 0xFF);
        }
        frontPos.y = t->floorY;
        backPos = *(Vec3 *)((FlBone **)((Slot1468 *)t->model)->blockTable)[14]->world[3];
        backPos.y += 200.0f;
        Char_FindFloor(t, &backPos.x, 1);
        if (t->floorKind != 1) {
            Char_FindFloor(t, &backPos.x, 0xFF);
        }
        backPos.y = t->floorY;
    } else {
        frontPos = *(Vec3 *)((FlBone **)((Slot1468 *)t->model)->blockTable)[9]->world[3];
        frontPos.y += 200.0f;
        Char_FindFloor(t, &frontPos.x, 1);
        if (t->floorKind != 1) {
            Char_FindFloor(t, &frontPos.x, 0xFF);
        }
        frontPos.y = t->floorY;
        backPos = *(Vec3 *)((FlBone **)((Slot1468 *)t->model)->blockTable)[20]->world[3];
        backPos.y += 200.0f;
        Char_FindFloor(t, &backPos.x, 1);
        if (t->floorKind != 1) {
            Char_FindFloor(t, &backPos.x, 0xFF);
        }
        backPos.y = t->floorY;
    }
    *(ZombieSavedFloor *)&t->floorY = saved;
    if (reverse == 0) {
        Geom_PitchAndHeadingTo(frontAng, &frontPos.x, t->pos);
        Geom_PitchAndHeadingTo(backAng, t->pos, &backPos.x);
    } else {
        Geom_PitchAndHeadingTo(frontAng, t->pos, &frontPos.x);
        Geom_PitchAndHeadingTo(backAng, &backPos.x, t->pos);
    }
    if (frontAng[0] < 0) {
        t->pushA.v -= 200;
        if (t->pushA.v < frontAng[0]) {
            t->pushA.v = frontAng[0];
        }
    } else if (frontAng[0] > 0) {
        t->pushA.v += 200;
        /* @bug: clamps pushA.v against backAng[0] instead of frontAng[0] when frontAng[0] is positive. */
        if (t->pushA.v > backAng[0]) {
            t->pushA.v = backAng[0];
        }
    } else {
        t->pushA.v = 0;
    }
    if (backAng[0] < 0) {
        t->pushB.v -= 200;
        if (t->pushB.v < backAng[0]) {
            t->pushB.v = backAng[0];
        }
    } else if (backAng[0] > 0) {
        t->pushB.v += 200;
        if (t->pushB.v > backAng[0]) {
            t->pushB.v = backAng[0];
        }
    } else {
        t->pushB.v = 0;
    }
}
#endif

void Enemy_SaveStateAndEndAction(Thing *t);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void Enemy_EnterState(Thing *t, s32 act, s32 step);
s32 Zombie_PickRandomMotion(Thing *t);

/* Turns the zombie toward its route goal while it walks; when its wait ends it picks what to do next and may start
   another motion.
   Both games. */
void Zombie_WalkRouteTurnTimer(Thing *t) {
    s32 r;

    if (--t->timer1 < 0) {
        Enemy_SaveStateAndEndAction(t);
    } else {
        Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
        Enemy_TurnTowardPoint(t, (f32 *)t->unkC44, t->turnSpeed);
        if (t->enemyFlags & 0x800) {
            t->act[2]++;
            t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        } else {
#ifndef VERSION_F2
            if (t->unkD45 == 1) {
                Enemy_EnterState(t, 1, 2);
            } else if (t->unkD45 == -1) {
                Enemy_EnterState(t, 1, 3);
            } else
#endif
            if (t->timer1 == t->timer2) {
                r = Zombie_PickRandomMotion(t);
                if (r != 0) {
                    t->act[2] = 3;
                    Zombie_SetMotionBlend(t, r + VER(5, 2), 0);
                }
            }
        }
    }
    tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
}

#ifndef VERSION_F2
#undef D_006E0458
void *D_006E0458[1] = {
    D_006E0350,
};
#endif

#ifndef VERSION_F2
#undef D_006E045C
void *D_006E045C[1] = {
    D_006E0390,
};
#endif

#ifdef VERSION_F2
#undef f2_D_007211B8
u32 f2_D_007211B8 = (u32)D_006E0350;
#endif

#ifdef VERSION_F2
#undef f2_D_007211BC
u32 f2_D_007211BC = (u32)D_006E0390;
#endif

#ifdef VERSION_F2
#undef D_006E0460
u32 D_006E0460 = (u32)D_006E03D0;
#endif

#ifdef VERSION_F2
#undef f2_D_007211C4
u32 f2_D_007211C4 = (u32)D_006E0410;
#endif

#ifndef VERSION_F2
#undef D_006DFD48
void *D_006DFD48[1] = { (void *)(u32)&D_006DFC80 };
#endif

#ifndef VERSION_F2
#undef D_006E0450
void *D_006E0450[1] = { (void *)(u32)&D_006E02D0 };
#endif

#ifdef VERSION_F2
#undef D_006DFD48
void *D_006DFD48[1] = { (void *)(u32)&D_00720C20 };
#endif

#ifdef VERSION_F2
#undef D_006E0450
void *D_006E0450[1] = { (void *)(u32)&D_00721030 };
#endif
