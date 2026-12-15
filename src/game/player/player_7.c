/* BOTH GAMES | game > player > player_7.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "game.h"
#include "zonerec.h"
#include "relation.h"
#include "uiscreen.h"

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
extern u8 *D_003065F8[];
extern u8 D_006D5928[];
extern u8 D_006D5930[];
extern u8 D_006D5938[];
extern u8 D_006D5940[];
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
s32 Char_TakeMotionChange(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);
void memset(void *dst, int c, u32 n);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */
extern u16 D_003065AC[];
extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
s32 is_idle(void);
s32 is_session_submode_1_or_2(void);
void request_gated_bank1_actor_sound(DrawObjFull *o, s32 a);
u8 sample_actor_category_cdd_reduction_at_global_byte_cadence_candidate(DrawObjFull *o);
s32 test_first_room_owner_by_session_mode(u8 player);
s32 adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(DrawObjFull *o, s32 delta, s32 mode);
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *o);

void Char_DropHeldItems(DrawObjFull *o, s32 a);
s32 is_locally_controlled_actor(DrawObjFull *o);
void request_room_owner_by_session_mode(s32 id);
void send_local_player_actor_full_or_auxiliary_state_event_candidate(DrawObjFull *o, s32 kind);

void instantiate_table_driven_render_effect_or_delayed_effect_spawner(s32 id, s32 on, f32 *pos, s16 *rot);

/* Puts the actor in substate 0xBC when a control bit is held, or in 0xBB when its metric has changed; returns 1
   for 0xBC and 0 otherwise. */
s32 interrupt_metric_state_to_bc(DrawObjFull *o) {
    u8 metric = o->unkCDD;

    if (o->ctrl.pressed & 0x10) {
        ENTER_ACTION_ONE(o, 0xBC);
        Char_SaveStart(o);
        return 1;
    }
    if (metric != reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o)) {
        ENTER_ACTION_ONE(o, 0xBB);
        Char_SaveStart(o);
    }
    return 0;
}

/* Puts the actor in action 1, substate 0xBC once its metric has run out and a flag is set; returns 0. */
s32 enter_primary_one_state_bc(DrawObjFull *o) {
    if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
        if (FIELD(o, s8, 0x1F1) & 0x40) {
            ENTER_ACTION_ONE(o, 0xBC);
            Char_SaveStart(o);
        }
    }
    return 0;
}

/* Plays the motion D_006D5928 of action 0x2A and stays in it. */
void initialize_action2a_motion(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5928, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays the motion D_006D5930 of action 0x2A and stays in it. */
void initialize_action2a_motion_transition(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5930, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays the motion D_006D5938 of action 0x2A, then puts the actor back in action 1, standing (motion 0x2050). */
void play_action2a_descriptor709268(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5938, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* As play_action2a_descriptor709268, with the motion D_006D5940. */
void play_action2a_descriptor709270(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5940, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Starts a motion of the player's own set (motions[1]) on a layer and records its id there. */
void configure_animation_from_actor_resource518_then_store_selected_motion_halfword(DrawObjFull *o, s32 motion,
                                                                                    u16 layer, f32 start,
                                                                                    f32 blend) {
    configure_actor_animation_track_candidate(o, o->motions[1], motion, layer, start, blend);
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* Sets up a follower's render fields (scale 1, visible), moves it to its next action and clears a 22-byte scratch
   area. */
void initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(DrawObjFull *o, void *scratch) {
    FIELD(o, u32, 0x200) = 0x2C083;
    o->unkB4[2] = 1.0f;
    o->unkB4[1] = 1.0f;
    o->unkB4[0] = 1.0f;
    FIELD(o, f32, 0x210) = 1.0f;
    FIELD(o, f32, 0x20C) = 1.0f;
    FIELD(o, f32, 0x208) = 1.0f;
    FIELD(o, f32, 0x214) = 0.0f;
    o->unkC = 0;
    o->visible = 1;
    FIELD(o, f32, 0x224) = 1.0f;
    FIELD(o, f32, 0x220) = 1.0f;
    o->act[0]++;
    FIELD(o, u8 *, 0x1F0) = D_003065F8[0] + (o->unk30 << 6);
    memset(scratch, 0, 0x16);
}

/* How many items of id code are among the character's 4 extra items and the 32 at 0xC88. */
s32 count_matching_resource_contents_across_actor_four_and_thirty_two_slot_banks_candidate(DrawObjFull *o, u16 code) {
    s32 n = 0;
    u32 i;
    u8 id;

    for (i = 0; i < 4; i++) {
        id = o->unkC84[i];
        if (id != 0 && code == D_003967D0[id].unk6) {
            n++;
        }
    }
    for (i = 0; i < 32; i++) {
        id = o->unkC88[i];
        if (id != 0 && code == D_003967D0[id].unk6) {
            n++;
        }
    }
    return n;
}

/* Whether our player is active and has flag 0x1000. */
s32 test_mode_selected_active_actor_ba4_flag_one_thousand_candidate(void) {
    u8 who;

    if (is_idle() == 1) {
        if (D_00476DD0[0].active != 0 && (D_00476DD0[0].unkBA4 & 0x1000)) {
            return 1;
        }
    } else {
        who = D_0048BF7D[0];
        if (D_00476DD0[who].active != 0 && (D_00476DD0[who].unkBA4 & 0x1000)) {
            return 1;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
/* Takes delta off the health (mode 0, not with status 0x400000) or adds it (mode 1), up to the maximum; returns 1
   when none is left. */
s32 adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(DrawObjFull *o, s32 delta, s32 mode) {
    switch ((s8)mode) {
    case 0:
        if (o->unkBA0 & 0x400000) {
            return 0;
        }
        o->unk544 -= (s16)delta;
        if (o->unk544 <= 0) {
            o->unk544 = 0;
            return 1;
        }
        if (o->unk546 < o->unk544) {
            o->unk544 = o->unk546;
        }
        return 0;
    case 1:
        o->unk544 += (s16)delta;
        if (o->unk546 < o->unk544) {
            o->unk544 = o->unk546;
        }
        return 0;
    }
    return 0;
}

/* Changes the health of a character that is ours to run (adjust_actor_signed_health...); for one in another room
   also its condition. Returns 1 when no health is left. */
s8 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, s32 delta, s32 mode) {
    s8 r;

    switch (o->type) {
    case 0:
        if (o->kind != D_0048BF7D[0]) {
            return 0;
        }
        break;
    case 1:
        if (is_session_submode_1_or_2() == 1 && test_first_room_owner_by_session_mode(D_0048BF7D[0]) == 0) {
            return 0;
        }
        break;
    }
    r = adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(o, delta, mode);
    if (o->unk1E2 != D_003065AC[0]) {
        if (r == 1) {
            o->unkBA0 |= VER(0x18, 0x8);
        }
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
    }
    return r;
}

/* How much this frame's buttons take off the button-mash count: a direction 1 (File 2: 2) and an action button 2
   (File 2: 1). A partner's is rolled. */
u8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(DrawObjFull *o) {
    u8 n = 0;
    u32 f;

    if (o->type == 0 && is_idle() == 1 && o->isNpc != 0) {
        return sample_actor_category_cdd_reduction_at_global_byte_cadence_candidate(o);
    }
    f = o->ctrl.pressed;
    if (f & 0xF) {
        n += VER(1, 2);
    }
    if (f & 0x230) {
        n += VER(2, 1);
    }
    return n;
}

/* For a player in another room, plays the sound of the item in hand (mode 0), or sound 1 while in action 2, step 2
   (mode 1). */
void request_off_room_actor_numeric_channel_mode_zero_or_action_two_pair_candidate(DrawObjFull *o, u8 mode) {
    if (o->unk1E2 != D_003065AC[0]) {
        switch (mode) {
        case 0:
            request_gated_bank1_actor_sound(o, 0);
            break;
        case 1:
            if (o->act[0] == 2 && o->act[1] == 2) {
                request_gated_bank1_actor_sound(o, 1);
            }
            break;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_30_f2.c. */
/* Tells the other players that our character is out: sends its state as room 0 and action 1, substate 0x30, then what
   it drops, and puts back its status, action and room. */
void publish_terminal_state(DrawObjFull *o) {
    u8 act0;
    u8 act1;
    u8 act2;
    u8 act3;
    s32 status;
    u16 room;

    if (is_locally_controlled_actor(o) != 0) {
        o->unkBA0 |= VER(4, 0x200);
        o->unkBA4 |= 0x20000000;
        request_room_owner_by_session_mode(o->kind);
        status = o->unkBA0;
        act0 = o->act[0];
        act1 = o->act[1];
        act2 = o->act[2];
        act3 = o->act[3];
        room = o->unk1E2;
        o->unk1E2 = 0;
        o->act[0] = 1;
        o->act[1] = 0x30;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        send_local_player_actor_full_or_auxiliary_state_event_candidate(o, 1);
        o->unkD92 = 0;
        Char_DropHeldItems(o, 0);
        if (o->unkD92 != 0) {
            send_local_player_actor_full_or_auxiliary_state_event_candidate(o, 7);
            o->unkD92 = 0;
        }
        o->unkBA0 = status;
        o->act[0] = act0;
        o->act[1] = act1;
        o->act[2] = act2;
        o->act[3] = act3;
        o->unk1E2 = room;
    }
}

/* Counts down a delay and, when it runs out, starts an effect at its own position and reloads the delay. */
void tick_delayed_effect_spawner(Obj250L *e) {
    if (e->unkC-- < 0) {
        instantiate_table_driven_render_effect_or_delayed_effect_spawner(e->unk23E, (s32)e->mtx, (f32 *)&e->pos,
                                                                         (s16 *)e->unk90);
        e->unkC = e->unkE;
    }
}
