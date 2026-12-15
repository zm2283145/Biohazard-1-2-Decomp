/* FILE 1 ONLY | game > sound > sound_5_f1.c */
/* GAME.BIN (File 1 only): actor ticks, light and effect constructors, the menu's player cycle and its backdrop pass. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "uiscreen.h"
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s32 mode, s32 sound, f32 speed);

/* For motions 0x64-0x66, 0x6F/0x72 and 0x70/0x73 requests the frame-crossing sounds and collision events with the
   given playback speed. */
void dispatch_actor_6edec0_motion_timed_sounds_and_collision_events_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
    case 0x65:
    case 0x66:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 4, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 0, 4, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7A, t, 0, 4, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB6, t, 0, 4, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD2, t, 0x32, 2, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(4, t, 0, 0x5E, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(2, t, 2, 0, speed);
        break;
    case 0x6F:
    case 0x72:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 4, 0, speed);
        break;
    case 0x70:
    case 0x73:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0x30, 2, speed);
        break;
    }
}
