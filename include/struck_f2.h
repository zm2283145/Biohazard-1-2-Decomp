#if defined(UPSTREAM_F2_PORT_2)
/* FILE 2 ONLY | include > struck_f2.h */
#ifndef STRUCK_F2_H
#define STRUCK_F2_H

#include "common.h"
#include "object.h"
#include "motion_ref.h"

extern f32 D_00397214[];

s16 Geom_HeadingTo(const f32 *a, const f32 *b);
f32 func_0068B270(u8 idx);
f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void or_primary_motion_track_flags_82(DrawObjFull *o);

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, MotRef *ref);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* FILE 2 ONLY | include > struck_f2.h */
#ifndef STRUCK_F2_H
#define STRUCK_F2_H

#include "common.h"
#include "object.h"
#include "motion_ref.h"

extern f32 D_00397214[];

s16 func_00346C50(const f32 *a, const f32 *b);
f32 func_0068B270(u8 idx);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void or_primary_animation_track_flags_82(DrawObjFull *o);

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, MotRef *ref);

#endif

#else
/* FILE 2 ONLY | include > struck_f2.h */
#ifndef STRUCK_F2_H
#define STRUCK_F2_H

#ifndef NO_HIT_FOREVER
#define NO_HIT_FOREVER 0xFF
#endif

#include "common.h"
#include "object.h"
#include "motion_ref.h"

#define gStruckDirection D_00719120
#define gFlightDefs D_006D6DB0
#define Char_LookUpMotionVariantEntry lookup_actor_current_descriptor_motion_variant_entry_candidate
#define select_hit_response_motion select_admitted_response_motion_avoiding_previous_candidate_from_direction_and_impact_class
#define Actor_SetTrackRestartMarks activate_actor_animation_track_banks
#define Geom_HeadingTo func_00346C50
#define Angle_Sin16 func_003400C0
#define Angle_Cos16 func_00340100
#define Char_SendUpdate serialize_actor_state_message_candidate
#define Actor_AdvanceMotionTracks tick_actor_animation_tracks_candidate
#define or_primary_motion_track_flags_82 or_primary_animation_track_flags_82
#define Effect_Spawn41AtActor spawn_effect41_at_actor_node_xz_and_actor_height_candidate

extern Vec3 D_00719120;
extern f32 D_00397214[];

s16 Geom_HeadingTo(const f32 *a, const f32 *b);
f32 func_0068B270(u8 idx);
f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void or_primary_motion_track_flags_82(DrawObjFull *o);

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, MotRef *ref);

#endif

#endif
