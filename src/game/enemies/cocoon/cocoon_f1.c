/* FILE 1 ONLY | game > enemies > cocoon > cocoon_f1.c */
/* Moth cocoon holding a victim (type 38). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "enemy.h"
#include "room.h"
#include "savedtarget.h"

typedef struct {
    void (*fn[5])(DrawObjFull *o);
} StateTable;
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(void *t, s16 motion, f32 start,
                                                                              f32 blend);
void follow_linked_sequence_actor(DrawObjFull *o);
void advance_fallback_sequence_and_enable_selected_parts_after_signed_timer(DrawObjFull *o);

extern s16 D_0023A7E8;
extern u32 gEventFlags[];
extern EnemySet gEnemySets[];
void tick_fade_linked_sequence(Enemy *o);
void set_seven_sequence_part_visibility_bytes_from_mask_38(DrawObjFull *o);
extern s16 D_0023A7EC;
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);

void Cocoon_Hide(Character *o);
void dispatch_linked_sequence_or_timed_fallback_by_secondary_byte(Character *o);
void fade_linked_sequence_rgba(Enemy *o);
void initialize_linked_sequence_actor_flags_timers_and_saved_completion_state(Enemy *t);
void wait_for_actor_states_d7_d8_then_link_model_sequence_or_start_global_fallback();

StateTable D_006D57B0 = {
    {
        (void (*)(Character *o))initialize_linked_sequence_actor_flags_timers_and_saved_completion_state,
        (void (*)(Character *o))wait_for_actor_states_d7_d8_then_link_model_sequence_or_start_global_fallback,
        (void (*)(Character *o))dispatch_linked_sequence_or_timed_fallback_by_secondary_byte,
        (void (*)(Character *o))fade_linked_sequence_rgba,
        (void (*)(Character *o))Cocoon_Hide,
    },
};

typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;

CategoryMot12F1 D_006D5780[3] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 102, 102 },
};

/* Runs the actor's action from a table of five.
   File 1 only. */
void dispatch_five_linked_actor_visibility_sequence_states(DrawObjFull *o) {
    StateTable states = D_006D57B0;

    states.fn[o->act[0]](o);
}

/* Sets up an enemy that waits for a sequence, hidden and in action 4 when its enemy set says the sequence has
   already run.
   File 1 only. */
void initialize_linked_sequence_actor_flags_timers_and_saved_completion_state(Thing *t) {
    t->act[0] = 1;
    t->visible = 1;
    t->moveFlags = 0x13;
    t->noFloor = 1;
    t->enemyFlags |= 0x1301;
    t->hitShape = NULL;
    *(s16 *)t->unkC = 0x1E;
    t->timer1 = D_0023A7E8;
    t->timer3 = 0x2328;
    if (gEventFlags[0] & 0x10000000) {
        gEnemySets[t->set].posture = 1;
    }
    if (gEnemySets[t->set].posture == 1) {
        t->visible = 0;
        t->act[0] = 4;
    }
}

/* A linked sequence actor: follows its actor in step 0, else fades out by itself.
   File 1 only. */
void dispatch_linked_sequence_or_timed_fallback_by_secondary_byte(DrawObjFull *o) {
    if (o->act[1] == 0) {
        follow_linked_sequence_actor(o);
    } else {
        advance_fallback_sequence_and_enable_selected_parts_after_signed_timer(o);
    }
}

/* Fades a linked sequence and, when its timer runs out, shows the parts a mask chooses.
   File 1 only. */
void advance_fallback_sequence_and_enable_selected_parts_after_signed_timer(DrawObjFull *o) {
    tick_fade_linked_sequence((Enemy *)o);
    if (o->act[2] == 0) {
        if (--o->timer2 < 0) {
            set_seven_sequence_part_visibility_bytes_from_mask_38(o);
            o->act[2] = 1;
        }
    }
}

/* Advances a linked sequence's animation and ends the actor's action when it finishes; after the frame threshold the
   colour fades out evenly and the actor hides once its alpha runs out.
   File 1 only. */
void tick_fade_linked_sequence(Enemy *o) {
    s32 step;
    u8 alpha;

    if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
        o->act[0] = 3;
    }
    if (o->layers[0].frame > (f32)o->timer1) {
        step = 0xFF / ((D_0023A7EC - D_0023A7E8) / 2);
        if (o->color[3] < step) {
            o->visible = 0;
            return;
        }
        o->color[3] -= step;
        alpha = o->color[3];
        o->color[2] = alpha;
        o->color[1] = alpha;
        o->color[0] = alpha;
    }
}

/* Lowers the object's colour by a fixed step each call and, once it is dark, hides the object and moves it on.
   File 1 only. */
void fade_linked_sequence_rgba(Enemy *o) {
    s32 step = (D_0023A7EC - D_0023A7E8) / 2;
    s32 v = 0xFF / step;

    if (o->color[3] < v) {
        o->visible = 0;
        o->act[0] = 4;
    } else {
        o->color[3] = o->color[3] - (u8)v;
        o->color[0] = o->color[1] = o->color[2] = o->color[3];
    }
}

/* Hides the actor.
   File 1 only. */
void Cocoon_Hide(DrawObjFull *o) {
    o->visible = 0;
}

/* Starts a motion on all layers without a blend.
   File 1 only. */
void select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(void *t, s32 motion) {
    configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, 0.0f, 0.0f);
}

/* Shows parts 3 to 5 of the model and hides 0, 1, 2 and 6.
   File 1 only. */
void set_seven_sequence_part_visibility_bytes_from_mask_38(DrawObjFull *o) {
    s32 i;

    for (i = 0; i < 7; i++) {
        o->unkF4[i] = ((1 << i) & 0x38) != 0;
    }
}
