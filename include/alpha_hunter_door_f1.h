#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > alpha_hunter_door_f1.h */
#ifndef ALPHA_HUNTER_DOOR_F1_H
#define ALPHA_HUNTER_DOOR_F1_H

#include "common.h"
#include "object.h"
#include "thing.h"

typedef struct {
    f32 v[3];
} AlphaHunterVec3;

typedef struct {
    u8 pad0[1];
    u8 active1;             /* 0x001 */
    u8 pad2[0x113];
    u8 contactFlag;         /* 0x115 */
    u8 pad116[0x9A2];
    u8 doorActive;          /* 0xAB8 */
    u8 doorKind;            /* 0xAB9 */
    u8 padABA[1];
    u8 doorModel;           /* 0xABB */
    AlphaHunterVec3 doorPos;/* 0xABC */
    s32 doorYaw;            /* 0xAC8 */
} AlphaHunterDoorView;

extern u8 D_0071A054[];

void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 mode, s32 id, DrawObjFull *o);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
/* match: empty parameter list passes s32 id without u8 truncation while agreeing with definition. */
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate();
/* match: empty parameter list passes the fifth zero argument while agreeing with its 4-arg definition. */
s32 resolve_interaction_pose_through_two_id_banks_candidate();
void Thing_RotateVector(Thing *t, f32 *in, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 mask);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 motion);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 code);
void AlphaHunter_StepDoor(Thing *t);
void AlphaHunter_StepLinkedDoor(Thing *t);

#endif

#else
#ifndef ALPHA_HUNTER_DOOR_F1_H
#define ALPHA_HUNTER_DOOR_F1_H

#include "common.h"
#include "object.h"
#include "thing.h"

typedef struct {
    f32 v[3];
} AlphaHunterVec3;

typedef struct {
    u8 pad0[1];
    u8 active1;             /* 0x001 */
    u8 pad2[0x113];
    u8 contactFlag;         /* 0x115 */
    u8 pad116[0x9A2];
    u8 doorActive;          /* 0xAB8 */
    u8 doorKind;            /* 0xAB9 */
    u8 padABA[1];
    u8 doorModel;           /* 0xABB */
    AlphaHunterVec3 doorPos;/* 0xABC */
    s32 doorYaw;            /* 0xAC8 */
} AlphaHunterDoorView;

extern u8 D_0071A054[];

void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 mode, s32 id, DrawObjFull *o);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
/* match: empty parameter list passes s32 id without u8 truncation while agreeing with definition. */
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate();
/* match: empty parameter list passes the fifth zero argument while agreeing with its 4-arg definition. */
s32 resolve_interaction_pose_through_two_id_banks_candidate();
void Thing_RotateVector(Thing *t, f32 *in, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 mask);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 motion);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 code);
void AlphaHunter_StepDoor(Thing *t);
void AlphaHunter_StepLinkedDoor(Thing *t);

#endif

#endif
