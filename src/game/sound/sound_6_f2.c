/* FILE 2 ONLY | game > sound > sound_6_f2.c */
/* Sound. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, Thing *t, s32 a, s32 b, f32 speed);

/* Plays the sounds of motions 0x15E, 0x15F and 0x161 at their frames. */
void func_0057A850(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 8, 0, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 3, 2, speed);
        break;
    case 0x160:
        break;
    case 0x161:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 5, 0, speed);
        break;
    }
}

/* Plays the sounds of motions 0x65, 0xF0 and 0x132 at their frames. */
void func_005DAAA0(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        break;
    case 0xF0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x96, t, 0, 2, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA8, t, 0, 2, speed);
        break;
    }
}

/* Plays the sounds of motions 0x64 and 0x6E at their frames. */
void func_006F08A0(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        break;
    case 0x6E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        break;
    }
}
