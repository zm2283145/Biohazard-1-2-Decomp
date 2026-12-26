#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > actor_step.h */
#ifndef ACTOR_STEP_H
#define ACTOR_STEP_H

/* Shared types and declarations for actor, shutter-zone, face-motion, and effect step routines. */

#include "common.h"
#include "contact_basis.h"
#include "actor.h"
#include "character.h"
#include "enemy.h"
#include "npc.h"
#include "item.h"
#include "effect.h"
#include "thing.h"
#include "drawcb.h"
#include "game_player_types.h"


typedef struct {
    Vec3 v[3];
} ThreeOffsetVecs;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ShutterStandPos;

typedef struct {
    u8 unk0[0x34];
    Character *who;                 /* 0x34: character interacting with the zone */
    u8 unk38[6];
    u8 kind;                        /* 0x3E: zone interaction kind */
    u8 unk3F;
    s32 flagId;                     /* 0x40: event or player flag to set when broken */
    s32 unk44;
    s32 flagScope;                  /* 0x48: 0 scenario flag, 1 player flag */
    s32 unk4C;
    ShutterStandPos standPos;       /* 0x50: stand position copied to the character */
    s32 standHeading;               /* 0x5C: stand heading copied to the character */
    s16 lock;                       /* 0x60: remaining durability */
    s16 power;                      /* 0x62: difficulty-scaled damage row */
} ShutterZone;

typedef struct {
    u8 kind;
    u8 unk1[3];
    void *owner;
} FaceMotionTarget;

typedef struct {
    s32 *offsets;
    u16 group;
    u16 id;
} FaceMotionBank;

typedef struct {
    u8 active;
    u8 unk1;
    u8 targetIdx;
    u8 unk3;
    void *owner;
    void *tracks[5];
    s32 frame;
} FaceMotionSlot;

extern s16 gScriptOptions[];
extern u8 D_006D5970[];
extern u8 gOptionsHalfRate[];
extern Vec3 D_006D5508;
void Effect_DrawQueuedPart(DrawCb *e);
extern ThreeOffsetVecs D_006D7D70;
extern Vec3 D_006D7918;
extern f32 gSinCosPi;              /* pi */
extern Vec3 D_006D7C60[];
extern s16 D_006D7CF0[];

#include "capcom/render_state.h" /* flSetRenderState */
void SetFilterMode(int mode);
void Hud_DrawTimerDigit(s8 col, s8 pic);
void Switch_PlaceById(u8 a, s32 b);
void func_00347240(f32 dist, f32 *pos, u16 heading);
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *pos);
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
s32 Lockpick_RollProgress(s16 base, u8 index);
void TimedText_ShowMode2Delayed(s32 a, s32 c, s32 d);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void Effect_UpdateSimple(Obj250L *p);
Obj250L *Effect_AllocForId(s16 id);
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
void Effect_FindDefinition(s32 unused, void **out, s32 n);
void Effect_FollowThenFallOff(Obj250L *e);
void Coll_PutOnFloor(const f32 *p, f32 *out, s32 want);
void Effect_RunStepByType(Obj250L *e);

s32 ScriptOp_DrawTickTimer(s32 *args);
void Char_BindFaceMotionSlot(void *owner, u16 kind, u16 group, u16 id);
void Npc_StepMotionEightIdle(Thing *t);
void Eff_SpawnBoneFollow65(void *o);
void Eff_StepBoneFollow65Children(Obj250L *e);
void Eff_SpawnTurned5cPairs(void *pos, s32 yaw, s32 sfx);
void Zone_StepShutterHit(ShutterZone *z);
void Item_FollowBoneBasis(DrawObjFull *o, void *fx,
        s32 bone);
void Enemy_DripBlood(Thing *o, u8 *counter);

typedef struct { u8 unk0[24]; void *tasks[2]; u8 unk20[8]; u8 count; } CurveJobWork;
extern u32 gEventFlags[];
typedef struct { u8 unk0[2]; u8 serial; u8 tgtKind; u8 tgtId; u8 tgtParentKind; u8 tgtParentId; } HitSendLog;
typedef struct {
    u8 unk0[44]; u8 atkKind; u8 atkId;
    u8 atkParentKind; u8 atkParentId; u8 unk30[4]; u8 hitGroup;
} HitRecvLog;
typedef struct HitPairActor {
    u8 unk0[2]; u8 kind; u8 unk3[3]; u8 id; u8 unk7[33];
    struct HitPairActor *parent;
    u8 unk2C[232]; HitSendLog send; u8 unk11B; HitRecvLog recv;
    u8 unk151[VER(0xB98, 0xBB0) - 0x151]; u8 set;
} HitPairActor;
typedef struct { u8 unk0[8]; HitPairActor *owner; u8 unkC[30]; u8 group; } HitPairPacket;
typedef struct {
    u8 unk0; s8 visible; u8 unk2[6]; u8 step; u8 unk9[3];
    s16 col; s16 row; s16 wait; s16 delay;
    u8 unk14[16]; Obj250L *parent; u8 unk28[16]; Vec3 pos;
    u8 unk44[112]; f32 scaleX; f32 scaleY; f32 scaleZ;
    u8 unkC0[12]; f32 stepU; f32 stepV;
    u8 unkD4[300]; u32 flags; u8 unk204[4];
    f32 colR; f32 colG; f32 colB; f32 colA;
    f32 uvZero0; f32 uvZero1; f32 uvScaleU; f32 uvScaleV;
    f32 u; f32 v;
} UvGridEffect;
typedef struct {
    u8 unk0; u8 visible; u8 unk2[6]; u8 step; u8 unk9[3]; s16 timer;
    u8 unkE[42]; Vec3 pos; Vec3 base; u8 unk50[64];
    s16 rot[3]; u8 unk96[2]; s16 spinZ; s16 spinX; s16 spinY;
    u8 unk9E[34]; f32 vel[3]; f32 acc[3]; u8 unkD8[24];
    f32 fade; u8 unkF4[320]; u32 seed;
} SpinFadeEffect;
typedef struct {
    u8 unk0[8]; u8 step; u8 unk9[9]; s16 timer3; u8 unk14[20];
    Enemy *owner; u8 unk2C[12]; f32 pos[3]; u8 unk44[12];
    Mat44 mtx; u8 unk90[48]; f32 vel[3]; f32 acc[3];
    u8 unkD8[61]; u8 flags115; u8 unk116[90]; f32 floorY;
} LaunchPoseWork;
extern Vec3 D_006D5628;
typedef struct {
    u8 unk0; u8 model; u8 unk2; u8 active; u8 visible; u8 unk5;
    u8 doorModel; u8 prog; u8 step; u8 flags9; u8 motion;
    u8 unkB[21]; Mat44 pose;
} DoorSlotEntry;
typedef struct { u8 unk0[VER(0x4730, 0x4F40)]; DoorSlotEntry entries[16]; } DoorSlotWork;
typedef struct {
    u8 unk0[48]; u8 kind; u8 unk31[19]; u8 model2;
    u8 unk45[7]; u8 model0; u8 unk4D[11]; u8 var2; u8 unk59[7]; u8 var0;
} DoorRec;

extern Vec3 D_006D7DB0[];
extern u8 Actor_DrawByKind[];
extern u8 D_00363950[];
extern f32 D_00239D20;
extern f32 D_00239D24;
void build_matrix_from_rotation_and_position(Thing *t);
extern u8 gNetMsg[];
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
extern u8 D_0071A008[];

void func_0055F870(Enemy *e);
void *create_callback_task(void *owner, void *fn);
u8 resolve_resource_byte_id_table32(u8 id);
void Task_LiftRoomModelWithSound(void *t);
void Mat_MakeBasisZAxisZY(void *m, const void *dir, const void *up);
void flmatMakeLookAt(void *m, const void *eye, const void *at, const void *up);
void Effect_SpawnWeaponHit();
void Effect_SpawnTableHitWithSound();
s32 is_session_submode_1_or_2(void);
u8 *encode_float_xyz(f32 *pos, u8 *out, s8 unused, s8 *flag);
void func_00578910(void);

void Eff_SpawnAtItemSlotOffset(ItemObj *item, s32 slot, s32 resId);
void Job_StepPairVerticalCurve(void *job);
s32 Hit_TestSegmentSphere(f32 radius, const f32 *a, const f32 *b,
        const f32 *center, f32 *out);
void Hit_RecordActorPair(void *target, void *packet);
void Eff_StepParentDelayedUvGrid(Obj250L *p);
void Eff_StepSpinShrinkFade(Obj250L *p);
void Shot_StepDropBelowFloor(LaunchPoseWork *e);

void Effect_RunSparkStep(Thing *e);
#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > actor_step.h */
#ifndef ACTOR_STEP_H
#define ACTOR_STEP_H

/* Shared types and declarations for actor, shutter-zone, face-motion, and effect step routines. */

#include "common.h"
#include "contact_basis.h"
#include "actor.h"
#include "character.h"
#include "enemy.h"
#include "npc.h"
#include "item.h"
#include "effect.h"
#include "thing.h"
#include "drawcb.h"
#include "game_player_types.h"


typedef struct {
    Vec3 v[3];
} ThreeOffsetVecs;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ShutterStandPos;

typedef struct {
    u8 unk0[0x34];
    Character *who;                 /* 0x34: character interacting with the zone */
    u8 unk38[6];
    u8 kind;                        /* 0x3E: zone interaction kind */
    u8 unk3F;
    s32 flagId;                     /* 0x40: event or player flag to set when broken */
    s32 unk44;
    s32 flagScope;                  /* 0x48: 0 scenario flag, 1 player flag */
    s32 unk4C;
    ShutterStandPos standPos;       /* 0x50: stand position copied to the character */
    s32 standHeading;               /* 0x5C: stand heading copied to the character */
    s16 lock;                       /* 0x60: remaining durability */
    s16 D_0023B790;                      /* 0x62: difficulty-scaled damage row */
} ShutterZone;

typedef struct {
    u8 kind;
    u8 unk1[3];
    void *owner;
} FaceMotionTarget;

typedef struct {
    s32 *offsets;
    u16 group;
    u16 id;
} FaceMotionBank;

typedef struct {
    u8 active;
    u8 unk1;
    u8 targetIdx;
    u8 unk3;
    void *owner;
    void *tracks[5];
    s32 frame;
} FaceMotionSlot;

extern s16 D_0048BF18[];
extern u8 D_006D5970[];
extern u8 gOptionsHalfRate[];
extern Vec3 D_006D5508;
void Effect_DrawQueuedPart(DrawCb *e);
extern ThreeOffsetVecs D_006D7D70;
extern Vec3 D_006D7918;
extern f32 gSinCosPi;              /* pi */
extern Vec3 D_006D7C60[];
extern s16 D_006D7CF0[];

#include "capcom/render_state.h" /* flSetRenderState */
void SetFilterMode(int mode);
void emit_table_selected_timer_digit(s8 col, s8 pic);
void route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(u8 a, s32 b);
void func_00347240(f32 dist, f32 *pos, u16 heading);
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *pos);
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
s32 Lockpick_RollProgress(s16 base, u8 index);
void TimedText_ShowMode2Delayed(s32 a, s32 c, s32 d);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void Effect_UpdateSimple(Obj250L *p);
Obj250L *Effect_AllocForId(s16 id);
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
void Effect_FindDefinition(s32 unused, void **out, s32 n);
void update_child_resource65_delay_follow_and_detach_work_candidate(Obj250L *e);
void Coll_PutOnFloor(const f32 *p, f32 *out, s32 want);
void Effect_RunStepByType(Obj250L *e);

s32 ScriptOp_DrawTickTimer(s32 *args);
void Char_BindFaceMotionSlot(void *owner, u16 kind, u16 group, u16 id);
void Npc_StepMotionEightIdle(Thing *t);
void Eff_SpawnBoneFollow65(void *o);
void Eff_StepBoneFollow65Children(Obj250L *e);
void Eff_SpawnTurned5cPairs(void *pos, s32 yaw, s32 sfx);
void Zone_StepShutterHit(ShutterZone *z);
void Item_FollowBoneBasis(DrawObjFull *o, void *fx,
        s32 bone);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *o, u8 *counter);

typedef struct { u8 unk0[24]; void *tasks[2]; u8 unk20[8]; u8 count; } CurveJobWork;
extern u32 gEventFlags[];
typedef struct { u8 unk0[2]; u8 serial; u8 tgtKind; u8 tgtId; u8 tgtParentKind; u8 tgtParentId; } HitSendLog;
typedef struct {
    u8 unk0[44]; u8 atkKind; u8 atkId;
    u8 atkParentKind; u8 atkParentId; u8 unk30[4]; u8 hitGroup;
} HitRecvLog;
typedef struct HitPairActor {
    u8 unk0[2]; u8 kind; u8 unk3[3]; u8 id; u8 unk7[33];
    struct HitPairActor *parent;
    u8 unk2C[232]; HitSendLog send; u8 unk11B; HitRecvLog recv;
    u8 unk151[VER(0xB98, 0xBB0) - 0x151]; u8 set;
} HitPairActor;
typedef struct { u8 unk0[8]; HitPairActor *owner; u8 unkC[30]; u8 group; } HitPairPacket;
typedef struct {
    u8 unk0; s8 visible; u8 unk2[6]; u8 step; u8 unk9[3];
    s16 col; s16 row; s16 wait; s16 delay;
    u8 unk14[16]; Obj250L *parent; u8 unk28[16]; Vec3 pos;
    u8 unk44[112]; f32 scaleX; f32 scaleY; f32 scaleZ;
    u8 unkC0[12]; f32 stepU; f32 stepV;
    u8 unkD4[300]; u32 flags; u8 unk204[4];
    f32 colR; f32 colG; f32 colB; f32 colA;
    f32 uvZero0; f32 uvZero1; f32 uvScaleU; f32 uvScaleV;
    f32 u; f32 v;
} UvGridEffect;
typedef struct {
    u8 unk0; u8 visible; u8 unk2[6]; u8 step; u8 unk9[3]; s16 timer;
    u8 unkE[42]; Vec3 pos; Vec3 base; u8 unk50[64];
    s16 rot[3]; u8 unk96[2]; s16 spinZ; s16 spinX; s16 spinY;
    u8 unk9E[34]; f32 vel[3]; f32 acc[3]; u8 unkD8[24];
    f32 fade; u8 unkF4[320]; u32 seed;
} SpinFadeEffect;
typedef struct {
    u8 unk0[8]; u8 step; u8 unk9[9]; s16 timer3; u8 unk14[20];
    Enemy *owner; u8 unk2C[12]; f32 pos[3]; u8 unk44[12];
    Mat44 mtx; u8 unk90[48]; f32 vel[3]; f32 acc[3];
    u8 unkD8[61]; u8 flags115; u8 unk116[90]; f32 floorY;
} LaunchPoseWork;
extern Vec3 D_006D5628;
typedef struct {
    u8 unk0; u8 model; u8 unk2; u8 active; u8 visible; u8 unk5;
    u8 doorModel; u8 prog; u8 step; u8 flags9; u8 motion;
    u8 unkB[21]; Mat44 pose;
} DoorSlotEntry;
typedef struct { u8 unk0[VER(0x4730, 0x4F40)]; DoorSlotEntry entries[16]; } DoorSlotWork;
typedef struct {
    u8 unk0[48]; u8 kind; u8 unk31[19]; u8 model2;
    u8 unk45[7]; u8 model0; u8 unk4D[11]; u8 var2; u8 unk59[7]; u8 var0;
} DoorRec;

extern Vec3 D_006D7DB0[];
extern u8 func_00341EB0[];
extern u8 D_00363950[];
extern f32 D_00239D20;
extern f32 D_00239DA4;
void build_render_work_matrix_from_short_angles_and_position_candidate(Thing *t);
extern u8 gNetMsg[];
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
extern u8 D_0071A008[];

void func_0055F870(Enemy *e);
void *create_callback_task(void *owner, void *fn);
u8 resolve_resource_byte_id_table32(u8 id);
void Task_LiftRoomModelWithSound(void *t);
void Mat_MakeBasisZAxisZY(void *m, const void *dir, const void *up);
void flmatMakeLookAt(void *m, const void *eye, const void *at, const void *up);
void spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(
    Character *owner, f32 *m, Vec3 *pos, s32 kind);
void Effect_SpawnTableHitWithSound();
s32 is_session_submode_1_or_2(void);
u8 *encode_float_xyz(f32 *pos, u8 *out, s8 unused, s8 *flag);
void func_00578910(void);

void Eff_SpawnAtItemSlotOffset(ItemObj *item, s32 slot, s32 resId);
void Job_StepPairVerticalCurve(void *job);
s32 Hit_TestSegmentSphere(f32 radius, const f32 *a, const f32 *b,
        const f32 *center, f32 *out);
void Hit_RecordActorPair(void *target, void *packet);
void Eff_StepParentDelayedUvGrid(Obj250L *p);
void Eff_StepSpinShrinkFade(Obj250L *p);
void Shot_StepDropBelowFloor(LaunchPoseWork *e);

void Effect_RunSparkStep(Thing *e);
#endif

#else
#ifndef ACTOR_STEP_H
#define ACTOR_STEP_H

/* Shared types and declarations for actor, shutter-zone, face-motion, and effect step routines. */

#include "common.h"
#include "contact_basis.h"
#include "actor.h"
#include "character.h"
#include "enemy.h"
#include "npc.h"
#include "item.h"
#include "effect.h"

#ifndef STEP_VEC3_VAL_DEFINED
#define STEP_VEC3_VAL_DEFINED
typedef struct {
    f32 v[3];
} StepVec3Val;
#endif

typedef struct {
    Vec3 v[3];
} ThreeOffsetVecs;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ShutterStandPos;

typedef struct {
    u8 unk0[0x34];
    Character *who;                 /* 0x34: character interacting with the zone */
    u8 unk38[6];
    u8 kind;                        /* 0x3E: zone interaction kind */
    u8 unk3F;
    s32 flagId;                     /* 0x40: event or player flag to set when broken */
    s32 unk44;
    s32 flagScope;                  /* 0x48: 0 scenario flag, 1 player flag */
    s32 unk4C;
    ShutterStandPos standPos;       /* 0x50: stand position copied to the character */
    s32 standHeading;               /* 0x5C: stand heading copied to the character */
    s16 lock;                       /* 0x60: remaining durability */
    s16 power;                      /* 0x62: difficulty-scaled damage row */
} ShutterZone;

typedef struct {
    u8 kind;
    u8 unk1[3];
    void *owner;
} FaceMotionTarget;

typedef struct {
    s32 *offsets;
    u16 group;
    u16 id;
} FaceMotionBank;

typedef struct {
    u8 active;
    u8 unk1;
    u8 targetIdx;
    u8 unk3;
    void *owner;
    void *tracks[5];
    s32 frame;
} FaceMotionSlot;

extern s16 D_0048BF18[];
extern u8 D_006D5970[];
extern u8 gOptionsHalfRate[];
extern Vec3 D_006D5508;
void Effect_DrawQueuedPart(Obj250L *e);
extern ThreeOffsetVecs D_006D7D70;
extern Vec3 D_006D7918;
extern f32 gSinCosPi;              /* pi */
extern Vec3 D_006D7C60[];
extern s16 D_006D7CF0[];

void flSetRenderState(s32 cmd, u32 arg);
void SetFilterMode(int mode);
void emit_table_selected_timer_digit(s8 col, s8 pic);
void route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(u8 a, s32 b);
void func_00347240(f32 dist, f32 *pos, u16 heading);
f32 Char_GetFloorDistance(Character *o, f32 *pos);
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
s32 Lockpick_RollProgress(s16 base, u8 index);
void TimedText_ShowMode2Delayed(s32 a, s32 c, s32 d);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void Effect_UpdateSimple(Obj250L *p);
Obj250L *Effect_AllocForId(s16 id);
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
void Effect_FindDefinition(s32 unused, void **out, s32 n);
void update_child_resource65_delay_follow_and_detach_work_candidate(Obj250L *e);
void Coll_PutOnFloor(const f32 *p, f32 *out, s32 want);
void Effect_RunStepByType(Obj250L *e);

s32 ScriptOp_DrawTickTimer(s32 *args);
void Char_BindFaceMotionSlot(void *owner, u16 kind, u16 group, u16 id);
void Npc_StepMotionEightIdle(Enemy *t);
void Eff_SpawnBoneFollow65(void *o);
void Eff_StepBoneFollow65Children(Obj250L *e);
void Eff_SpawnTurned5cPairs(void *pos, s32 yaw, s32 sfx);
void Zone_StepShutterHit(ShutterZone *z);
void Item_FollowBoneBasis(Character *o, void *fx, s32 bone);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Enemy *o, u8 *counter);

typedef struct { u8 unk0[24]; void *tasks[2]; u8 unk20[8]; u8 count; } CurveJobWork;
extern u32 gEventFlags[];
typedef struct { u8 unk0[2]; u8 serial; u8 tgtKind; u8 tgtId; u8 tgtParentKind; u8 tgtParentId; } HitSendLog;
typedef struct {
    u8 unk0[44]; u8 atkKind; u8 atkId;
    u8 atkParentKind; u8 atkParentId; u8 unk30[4]; u8 hitGroup;
} HitRecvLog;
typedef struct HitPairActor {
    u8 unk0[2]; u8 kind; u8 unk3[3]; u8 id; u8 unk7[33];
    struct HitPairActor *parent;
    u8 unk2C[232]; HitSendLog send; u8 unk11B; HitRecvLog recv;
    u8 unk151[VER(0xB98, 0xBB0) - 0x151]; u8 set;
} HitPairActor;
typedef struct { u8 unk0[8]; HitPairActor *owner; u8 unkC[30]; u8 group; } HitPairPacket;
typedef struct {
    u8 unk0; s8 visible; u8 unk2[6]; u8 step; u8 unk9[3];
    s16 col; s16 row; s16 wait; s16 delay;
    u8 unk14[16]; Obj250L *parent; u8 unk28[16]; Vec3 pos;
    u8 unk44[112]; f32 scaleX; f32 scaleY; f32 scaleZ;
    u8 unkC0[12]; f32 stepU; f32 stepV;
    u8 unkD4[300]; u32 flags; u8 unk204[4];
    f32 colR; f32 colG; f32 colB; f32 colA;
    f32 uvZero0; f32 uvZero1; f32 uvScaleU; f32 uvScaleV;
    f32 u; f32 v;
} UvGridEffect;
typedef struct {
    u8 unk0; u8 visible; u8 unk2[6]; u8 step; u8 unk9[3]; s16 timer;
    u8 unkE[42]; Vec3 pos; Vec3 base; u8 unk50[64];
    s16 rot[3]; u8 unk96[2]; s16 spinZ; s16 spinX; s16 spinY;
    u8 unk9E[34]; f32 vel[3]; f32 acc[3]; u8 unkD8[24];
    f32 fade; u8 unkF4[320]; u32 seed;
} SpinFadeEffect;
typedef struct {
    u8 unk0[8]; u8 step; u8 unk9[9]; s16 timer3; u8 unk14[20];
    Enemy *owner; u8 unk2C[12]; f32 pos[3]; u8 unk44[12];
    Mat44 mtx; u8 unk90[48]; f32 vel[3]; f32 acc[3];
    u8 unkD8[61]; u8 flags115; u8 unk116[90]; f32 floorY;
} LaunchPoseWork;
extern Vec3 D_006D5628;
typedef struct {
    u8 unk0; u8 model; u8 unk2; u8 active; u8 visible; u8 unk5;
    u8 doorModel; u8 prog; u8 step; u8 flags9; u8 motion;
    u8 unkB[21]; Mat44 pose;
} DoorSlotEntry;
typedef struct { u8 unk0[VER(0x4730, 0x4F40)]; DoorSlotEntry entries[16]; } DoorSlotWork;
typedef struct {
    u8 unk0[48]; u8 kind; u8 unk31[19]; u8 model2;
    u8 unk45[7]; u8 model0; u8 unk4D[11]; u8 var2; u8 unk59[7]; u8 var0;
} DoorRec;

extern Vec3 D_006D7DB0[];
extern u8 func_00341EB0[];
extern u8 D_00363950[];
extern f32 D_00239D20;
extern f32 D_00239D24;
void build_render_work_matrix_from_short_angles_and_position_candidate(Enemy *t);
extern u8 gNetMsg[];
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
extern u8 D_0071A008[];

void Effect_RunSparkStep(Enemy *e);
void *create_callback_task(void *owner, void *fn);
u8 resolve_resource_byte_id_table32(u8 id);
void Task_LiftRoomModelWithSound(void *t);
void Mat_MakeBasisZAxisZY(void *m, const void *dir, const void *up);
void flmatMakeLookAt(void *m, const void *eye, const void *at, const void *up);
void spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(
    Character *owner, f32 *m, Vec3 *pos, s32 kind);
void Effect_SpawnTableHitWithSound(
    void *owner, s32 arg1, void *pos, s32 kind);
s32 is_session_submode_1_or_2(void);
u8 *encode_float_xyz(f32 *pos, u8 *out, s8 unused, s8 *flag);
void func_00578910(void);

void Eff_SpawnAtItemSlotOffset(ItemObj *item, s32 slot, s32 resId);
void Job_StepPairVerticalCurve(void *job);
s32 Hit_TestSegmentSphere(f32 radius, const f32 *a, const f32 *b, const f32 *center, f32 *out);
void Hit_RecordActorPair(void *target, void *packet);
void Npc_SendRouteArrivePacket(void *rec, s32 node, s32 place, s32 aux);
void Eff_StepParentDelayedUvGrid(Obj250L *p);
void Eff_StepSpinShrinkFade(Obj250L *p);
void Shot_StepDropBelowFloor(LaunchPoseWork *e);
void start_door_slot_program_from_zone(u8 slot);

#endif

#endif
