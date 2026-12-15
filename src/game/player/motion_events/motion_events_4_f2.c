// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > motion events > motion_events_4_f2.c */
/* Sounds, attacks and effects that go with each character motion. */

#include "common.h"
#include "thing.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"

s32 animation_event_crosses_frame_candidate_00543460(Thing *t, s32 layer, f32 frame, f32 speed);
void func_1B85B0(Thing *t, s32 id, s32 arg);
void request_class0_actor_sound(Thing *t, s32 id);
s16 random_number(s32 n);
void func_005B27F0(void *owner, s32 a, f32 *pos, s32 b, f32 scale);

/* Plays a footstep when the animation event at `frame` is crossed: runs the model's step effect, then asks for one of
   two step sounds (12 or 13) of the actor's class-zero bank at random. */
void func_0056AB70(s32 frame, Thing *t, s32 id, s32 arg, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(t, 1, (f32)frame, speed) != 0) {
        func_1B85B0(t, (s8)id, arg);
        request_class0_actor_sound(t, (u16)random_number(1) % 2 + 0xC);
    }
}

/* func_0056AB70 for layer 0's animation. */
void func_0056AC10(s32 frame, Thing *t, s32 id, s32 arg, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(t, 0, (f32)frame, speed) != 0) {
        func_1B85B0(t, (s8)id, arg);
        request_class0_actor_sound(t, (u16)random_number(1) % 2 + 0xC);
    }
}

/* When the animation event at `frame` is crossed, starts the effect at a copy of pos for the owner, with the
   given scale. */
void func_0056B5B0(s32 frame, Thing *t, void *owner, f32 *pos, s32 arg, f32 scale, f32 speed) {
    Vec3 p;

    p = *(Vec3 *)pos;
    if (animation_event_crosses_frame_candidate_00543460(t, 1, (f32)frame, speed) != 0) {
        func_005B27F0(owner, 0, &p.x, arg, scale);
    }
}
