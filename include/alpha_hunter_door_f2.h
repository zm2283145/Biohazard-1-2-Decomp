#if defined(UPSTREAM_F2_PORT_2)
/* FILE 2 ONLY | include > alpha_hunter_door_f2.h */
#ifndef ALPHA_HUNTER_DOOR_F2_H
#define ALPHA_HUNTER_DOOR_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* By enemy set: the door or place it comes in by. */
typedef struct {
    u8 v;
    u8 unk1[0x5F];
} EntryPlaceRow;

extern EntryPlaceRow D_0071A054[];
extern Vec3 gHunterDoorWaitOffset;     /* from the door's spot to where the hunter waits */
extern Vec3 gHunterDoorStep;     /* a frame's step while it comes through */

void Char_StartDoorOrPose(u8 a, s32 b, DrawObjFull *player);
/* match: called with one more argument than it takes, so without its parameters here. */
s32 Char_FindPosePlace();
s32 read_zone_link_endpoint(u8 id, u8 *kind, u8 *room, u8 *bit);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Actor_RotateVector(Thing *t, f32 *v, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
s32 Switch_GetStatus(s32 id);
void Switch_SetUpFromZone(s32 unused, u8 n);
void Actor_StartDoorModelProgram(void *actor, u8 model);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void AlphaHunter_ChangeMotionNoBlendF2(DrawObjFull *o, s32 motion);
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
void AlphaHunter_StartIdleOrRoam(Thing *t);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* FILE 2 ONLY | include > alpha_hunter_door_f2.h */
#ifndef ALPHA_HUNTER_DOOR_F2_H
#define ALPHA_HUNTER_DOOR_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* By enemy set: the door or place it comes in by. */
typedef struct {
    u8 v;
    u8 unk1[0x5F];
} EntryPlaceRow;

extern EntryPlaceRow D_0071A054[];
extern Vec3 gHunterDoorWaitOffset;     /* from the door's spot to where the hunter waits */
extern Vec3 gHunterDoorStep;     /* a frame's step while it comes through */

void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, DrawObjFull *player);
/* match: called with one more argument than it takes, so without its parameters here. */
s32 resolve_interaction_pose_through_two_id_banks_candidate();
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *kind, u8 *room, u8 *bit);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(s32 unused, u8 n);
void Actor_StartDoorModelProgram(void *actor, u8 model);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void AlphaHunter_ChangeMotionNoBlendF2(DrawObjFull *o, s32 motion);
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
void AlphaHunter_StartIdleOrRoam(Thing *t);

#endif

#else
/* FILE 2 ONLY | include > alpha_hunter_door_f2.h */
#ifndef ALPHA_HUNTER_DOOR_F2_H
#define ALPHA_HUNTER_DOOR_F2_H

/* The alpha hunter, MA-124 (enemy type 22): coming into the room by a door. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"

#include "common.h"
#include "object.h"
#include "thing.h"

/* By enemy set: the door or place it comes in by. */
typedef struct {
    u8 v;
    u8 unk1[0x5F];
} EntryPlaceRow;

extern EntryPlaceRow D_0071A054[];
extern Vec3 D_0071CFA0;     /* from the door's spot to where the hunter waits */
extern Vec3 D_0071CFB0;     /* a frame's step while it comes through */

void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, DrawObjFull *player);
/* match: called with one more argument than it takes, so without its parameters here. */
s32 resolve_interaction_pose_through_two_id_banks_candidate();
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *kind, u8 *room, u8 *bit);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(s32 unused, u8 n);
void Actor_StartDoorModelProgram(void *actor, u8 model);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void AlphaHunter_ChangeMotionNoBlendF2(DrawObjFull *o, s32 motion);
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
void AlphaHunter_StartIdleOrRoam(Thing *t);



/* Puts the hunter a little back from the spot in front of the door, facing it.
   File 2 only. */

#endif

#endif
