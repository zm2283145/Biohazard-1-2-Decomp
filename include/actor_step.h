#ifndef ACTOR_STEP_H
#define ACTOR_STEP_H

/* Shared types and declarations for actor, shutter-zone, face-motion, and effect step routines. */

#include "common.h"
#include "actor.h"
#include "character.h"
#include "enemy.h"
#include "npc.h"
#include "effect.h"

typedef struct {
    f32 v[3];
} StepVec3Val;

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
extern u8 D_0030659C[];
extern Vec3 D_006D5508;
void func_00343030(Obj250L *e);
extern ThreeOffsetVecs D_006D7D70;
extern Vec3 D_006D7918;
extern f32 D_00239CA0;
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
s32 random_content_value_by_difficulty(s16 base, u8 index);
void request_mode2_spk_text(s32 a, s32 c, s32 d);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void update_effect_with_random_yaw(Obj250L *p);
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant);
void resolve_global_scene_track_header_and_relative_group_pointer(s32 unused, void **out, s32 n);
void update_child_resource65_delay_follow_and_detach_work_candidate(Obj250L *e);
void Coll_PutOnFloor(const f32 *p, f32 *out, s32 want);
void func_00547A50(Obj250L *e);

s32 ScriptOp_DrawTickTimer(s32 *args);
void Char_BindFaceMotionSlot(void *owner, u16 kind, u16 group, u16 id);
void Npc_StepMotionEightIdle(Enemy *t);
void Eff_SpawnBoneFollow65(void *o);
void Eff_StepBoneFollow65Children(Obj250L *e);
void Eff_SpawnTurned5cPairs(void *pos, s32 yaw, s32 sfx);
void Zone_StepShutterHit(ShutterZone *z);
void Item_FollowBoneBasis(Character *o, void *fx, s32 bone);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Enemy *o, u8 *counter);

#endif
