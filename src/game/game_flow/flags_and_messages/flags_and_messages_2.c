/* BOTH GAMES | game > game flow > flags and messages > flags_and_messages_2.c */
/* Event flags, and asking for a line of text. */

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
#include "savedtarget.h"

void request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(s32 a, s32 b, s32 c, s32 d, s32 e);
void finish_actor_interaction_and_clear_room_flags_candidate(void *o);
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
extern u8 D_00472F10[];

void *create_callback_task(void *owner, void *fn);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_006841A0(void *t);
extern u16 D_0048AFB0[][6];
extern u8 D_004747CB[];
void start_switch_anim_1d(s32 a);
void start_switch_anim_c(s32 a);

/* Shows message text `text` (mode 2) for 60 frames, priority 1. */
void request_mode2_spk_text_with_sixty_lifetime_and_priority_one(s32 text) {
    request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(text, 2, 0, 0x3C, 1);
}

/* Shows message text `text` (mode 2) for life frames. */
void request_mode2_spk_text_with_explicit_lifetime_priority_and_zero_delay(s32 text, s32 life, s32 prio) {
    request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(text, 2, 0, life, prio);
}

/* Shows message text `text` (mode 0) after delay frames, for life frames. */
void request_mode0_spk_text_with_explicit_delay_lifetime_and_priority(s32 text, s32 delay, s32 life, s32 prio) {
    request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(text, 0, delay, life, prio);
}

/* For a class 0 actor, creates a task that binds a model slot to the actor's pose. */
void create_class_zero_actor_bound_model_slot(DrawObjFull *o, s32 slot, s32 b) {
    u8 *t;

    if (o->type == 0) {
        if ((t = create_callback_task(NULL, tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_006841A0)) != NULL) {
            bind_model_slot_to_external_pose_and_copy_current_pose(slot, t + 0x30);
            t[6] = slot;
            t[4] = b;
            FIELD(t, DrawObjFull *, 0x28) = o;
        }
    }
}

/* Clears a bit of flag word 3 of a row and tells the others. */
void clear_room_flag_slot_three_and_notify(u8 row, u8 bit) {
    FlagWord_ClearTold(row, bit, 3);
}

/* Ends the character's interaction at a door. */
void finish_actor_interaction_adapter_candidate(void *o) {
    finish_actor_interaction_and_clear_room_flags_candidate(o);
}

/* Shows switch chan of our room as its flag says: animation 0x1D when it is on, 0xC when it is off. */
void refresh_current_room_object_scene_program_from_flag_channel_four(u8 room, s32 chan) {
    u16 w;

    if ((u8)chan < 0x10) {
        w = D_0048AFB0[room][4];
        if (w & (1 << (u8)chan)) {
            if (room == D_00306590.unk1C) {
                D_004747CB[(u8)chan * 0x60] = 0;
                start_switch_anim_1d(chan);
            }
        } else if (room == D_00306590.unk1C) {
            D_004747CB[(u8)chan * 0x60] = 0;
            start_switch_anim_c(chan);
        }
    }
}

/* Asks the character for interaction `code` (0xAD4, 0xAD5). */
void publish_actor_pending_interaction_code_candidate(DrawObjFull *o, u8 code) {
    o->unkAD4 = 1;
    o->unkAD5 = code;
}

/* Returns the scene program code for the object slot (0xB or 0xD), plus 8 for the second kind. */
s32 select_object_scene_program_code(u8 sel, u8 slot) {
    s32 r = 0;

    switch (slot) {
    case 0:
        r = 0xB;
        break;
    case 1:
        r = 0xD;
        break;
    }
    switch (D_00472F10[sel]) {
    case 0:
        break;
    case 1:
        r += 8;
        break;
    }
    return r;
}
