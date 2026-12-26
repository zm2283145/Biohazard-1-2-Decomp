#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > hurt_blown_away.h */
#ifndef HURT_BLOWN_AWAY_H
#define HURT_BLOWN_AWAY_H

#include "common.h"
#include "object.h"
#include "options.h"

/* How a character flies when it is knocked off its feet. */
typedef struct {
    f32 lead;           /* 0x00: frames of the motion before it leaves the ground */
    f32 distance;       /* 0x04 */
    f32 gravity;        /* 0x08 */
    f32 brake;          /* 0x0C: what it loses a frame of its speed along the ground */
    f32 slideFrames;    /* 0x10: after it lands */
} FlightDef;            /* 0x14 */

extern FlightDef gFlightDefs[];
extern Vec3 gStruckDirection;
extern Vec3 gBlownDirection;

/* A number of frames, or a speed a frame, at the frame rate in use. */
#define FRAMES(n) (gOptions.halfRate ? (n) / 2.0f : (n))
#define FRAME_STEPS (gOptions.halfRate ? 1 : 2)

s32 Char_TakeMotionChange(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 kind);
void request_random_actor_sound_variant(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate();
s32 Char_ProbeAhead(DrawObjFull *o, s32 mask, s32 b, f32 dist);
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 x);
u16 select_admitted_response_motion_avoiding_previous_candidate_from_direction_and_impact_class(DrawObjFull *o, u8 back);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);
void Char_KnockDown(DrawObjFull *o);

#endif

#else
/* BOTH GAMES | include > hurt_blown_away.h */
#ifndef HURT_BLOWN_AWAY_H
#define HURT_BLOWN_AWAY_H

#include "common.h"
#ifdef VERSION_F2
#define D_006D6DB0 D_00718E80
#define D_006D6F10 D_00719140
#endif

#include "object.h"
#include "options.h"

/* How a character flies when it is knocked off its feet. */
typedef struct {
    f32 lead;           /* 0x00: frames of the motion before it leaves the ground */
    f32 distance;       /* 0x04 */
    f32 gravity;        /* 0x08 */
    f32 brake;          /* 0x0C: what it loses a frame of its speed along the ground */
    f32 slideFrames;    /* 0x10: after it lands */
} FlightDef;            /* 0x14 */

extern FlightDef D_006D6DB0[];
extern Vec3 D_006D6EF0;
extern Vec3 D_006D6F10;

/* A number of frames, or a speed a frame, at the frame rate in use. */
#define FRAMES(n) (gOptions.halfRate ? (n) / 2.0f : (n))
#define FRAME_STEPS (gOptions.halfRate ? 1 : 2)

s32 Char_TakeMotionChange(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 kind);
void request_random_actor_sound_variant(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
s32 Char_ProbeAhead(DrawObjFull *o, s32 mask, s32 b, f32 dist);
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 x);
u16 select_admitted_response_motion_avoiding_previous_candidate_from_direction_and_impact_class(DrawObjFull *o, u8 back);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);
void Char_KnockDown(DrawObjFull *o);

#endif

#endif
