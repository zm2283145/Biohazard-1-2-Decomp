/* FILE 2 ONLY | game > player > motion events > motion_events_5_f2.c */
#include "common.h"
#include "object.h"

void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void spawn_node41_effect_on_bank_one_animation_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);

/* Plays the footstep and the node effect of motions 1 and 2 (frame 0x16) and 0x33 and 0x34 (frame 0x18).
   File 2 only. */
void func_005774F0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 2:
        Actor_SoundAtFrame(0x16, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x16, o, 0, speed);
        break;
    case 0x33:
    case 0x34:
        Actor_SoundAtFrame(0x18, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x18, o, 0, speed);
        break;
    }
}

/* Plays the footstep and the node effect of motions 1 and 2 (frame 0x16) and 0x33 and 0x34 (frame 0x18).
   File 2 only. */
void func_00578840(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 2:
        Actor_SoundAtFrame(0x16, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x16, o, 0, speed);
        break;
    case 0x33:
    case 0x34:
        Actor_SoundAtFrame(0x18, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x18, o, 0, speed);
        break;
    }
}

/* Plays the footstep and the node effect of motions 1 and 2 (frame 0x16) and 0x33 and 0x34 (frame 0x18).
   File 2 only. */
void func_00578900(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 2:
        Actor_SoundAtFrame(0x16, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x16, o, 0, speed);
        break;
    case 0x33:
    case 0x34:
        Actor_SoundAtFrame(0x18, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x18, o, 0, speed);
        break;
    }
}
