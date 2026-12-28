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
extern u16 gOptionsRoom[];
extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
s32 is_session_offline(void);
s32 is_session_submode_1_or_2(void);
void play_other_room_character_sound(DrawObjFull *o, s32 a);
u8 sample_actor_category_cdd_reduction_at_global_byte_cadence_candidate(DrawObjFull *o);
s32 test_first_room_owner_by_session_mode(u8 player);
s32 adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(DrawObjFull *o, s32 delta, s32 mode);
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *o);

void Char_DropHeldItems(DrawObjFull *o, s32 a);
s32 is_locally_controlled_actor(DrawObjFull *o);
void announce_own_player_left_room(s32 id);
void Char_SendOwnState(DrawObjFull *o, u8 kind);

void instantiate_table_driven_render_effect_or_delayed_effect_spawner(s32 id, s32 on, f32 *pos, s16 *rot);

#ifndef VERSION_F2
u8 D_006D5930[16] = {
    0x10, 0, 0, 0, 0x64, 0, 0x64, 0, 0x10, 0, 0, 0, 0x64, 0, 0x64, 0,
};

u8 D_006D5940[16] = {
    16, 0, 0, 0, 100, 0, 100, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};

u8 D_006D5950[16] = {
    0x10, 0, 0, 0, 0x79, 3, 0x79, 3, 0x10, 0, 0, 0, 0x7A, 3, 0x7A, 3,
};
#endif

/* Puts the actor in substate 0xBC when a control bit is held, or in 0xBB when its metric has changed; returns 1
   for 0xBC and 0 otherwise.
   File 1 only. */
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

/* Puts the actor in action 1, substate 0xBC once its metric has run out and a flag is set; returns 0.
   File 1 only. */
s32 enter_primary_one_state_bc(DrawObjFull *o) {
    if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
        if (o->motionTracks[0].event & 0x40) {
            ENTER_ACTION_ONE(o, 0xBC);
            Char_SaveStart(o);
        }
    }
    return 0;
}

/* Plays the motion D_006D5928 of action 0x2A and stays in it.
   File 1 only. */
void initialize_action2a_motion(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2A;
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

/* Plays the motion D_006D5930 of action 0x2A and stays in it.
   File 1 only. */
void initialize_action2a_motion_transition(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2A;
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

/* Plays the motion D_006D5938 of action 0x2A, then puts the actor back in action 1, standing (motion 0x2050).
   File 1 only. */
void play_action2a_descriptor709268(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2A;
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
        o->motionKind = 0;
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

/* As play_action2a_descriptor709268, with the motion D_006D5940.
   File 1 only. */
void play_action2a_descriptor709270(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2A;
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
        o->motionKind = 0;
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

extern u8 D_006D5950[];
extern f32 D_00239D30;
#ifdef VERSION_F2
extern f32 D_00239CB0; /* the same 2 pi, where File 2 keeps it */
#endif
f32 flvecCalcDistance(f32 *a, f32 *b);
void flvecRotY(f32 *v, f32 a);
void flCalcTransVelocity(f32 a, f32 b, f32 *v, void *m);
s32 Char_StepToDoorSpot(DrawObjFull *o, s32 a);
void interpolate_position_smooth(f32 *pos, f32 *from, f32 *to, f32 t, f32 n);
void Angle_Ease(s16 *a, s16 *from, s16 *to, f32 t, f32 n);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

extern u8 gOptionsHalfRate[];

/* Motion kind 0x30 at a spot 10 ahead of it: walks there (unless within 40), then slides into place on motion
   D_006D5950. Past frame 130 of it, step 2 goes on to action one state 0xC1, step 3 to 0xBF and step 4 to 0xC0
   (the last two telling the others).
   File 2 starts the slide with a blend of -16 or -8, by the byte at 0xBB2, and reads
   its own copy of 2 pi.
   Both games. */
void Char_SlideIntoSpotThenEndState(DrawObjFull *o) {
    f32 w[3];
    f32 v[3];
    f32 nf;

    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        w[0] = 10.0f;
        w[2] = 0.0f;
        w[1] = 0.0f;
        flvecRotY(w, VER_LABEL(D_00239D30, D_00239CB0) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)w)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)w)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)w)->z;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
            o->timer0 = 300;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5950, 0.0f, VER(10.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f));
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptionsHalfRate[0] ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, *(void **)((u8 *)o->model + 0x824));
        flvecRotY(v, VER_LABEL(D_00239D30, D_00239CB0) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
        break;
    case 2:
        if (o->timer3 != 0) {
            nf = gOptionsHalfRate[0] ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (o->motionTracks[0].frame >= 130.0f) {
            o->act[0] = 1;
            o->act[1] = 0xC1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 3:
        if (o->timer3 != 0) {
            nf = gOptionsHalfRate[0] ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (o->motionTracks[0].frame >= 130.0f) {
            o->act[0] = 1;
            o->act[1] = 0xBF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            break;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 4:
        if (o->timer3 != 0) {
            nf = gOptionsHalfRate[0] ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (o->motionTracks[0].frame >= 130.0f) {
            o->act[0] = 1;
            o->act[1] = 0xC0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            break;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Starts a motion of the player's own set (motions[1]) on a layer and records its id there.
   File 1 only. */
void configure_animation_from_actor_resource518_then_store_selected_motion_halfword(DrawObjFull *o, s32 motion,
                                                                                    u16 layer, f32 start,
                                                                                    f32 blend) {
    configure_actor_animation_track_candidate(o, o->motions[1], motion, layer, start, blend);
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* Sets up a follower's render fields (scale 1, visible), moves it to its next action and clears a 22-byte scratch
   area.
   Both games. */
void initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(DrawObjFull *o, void *scratch) {
    FIELD(o, u32, 0x200) = 0x2C083;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    FIELD(o, f32, 0x210) = 1.0f;
    FIELD(o, f32, 0x20C) = 1.0f;
    o->motionTracks[1].endFrame = 1.0f;
    FIELD(o, f32, 0x214) = 0.0f;
    o->timer0 = 0;
    o->visible = 1;
    o->motionTracks[2].frame = 1.0f;
    FIELD(o, f32, 0x220) = 1.0f;
    o->act[0]++;
    FIELD(o, u8 *, 0x1F0) = D_003065F8[0] + (o->unk30 << 6);
    memset(scratch, 0, 0x16);
}

/* How many items of id code are among the character's 4 extra items and the 32 at 0xC88.
   File 1 only. */
s32 count_matching_resource_contents_across_actor_four_and_thirty_two_slot_banks_candidate(DrawObjFull *o, u16 code) {
    s32 n = 0;
    u32 i;
    u8 id;

    for (i = 0; i < 4; i++) {
        id = o->items[i];
        if (id != 0 && code == gRoomItems[id].itemId) {
            n++;
        }
    }
    for (i = 0; i < 32; i++) {
        id = o->extraItems[i];
        if (id != 0 && code == gRoomItems[id].itemId) {
            n++;
        }
    }
    return n;
}

/* Whether our player is active and has flag 0x1000.
   File 1 only. */
s32 test_mode_selected_active_actor_ba4_flag_one_thousand_candidate(void) {
    u8 who;

    if (is_session_offline() == 1) {
        if (gPlayers[0].active != 0 && (gPlayers[0].flags & 0x1000)) {
            return 1;
        }
    } else {
        who = gGamePlayerNo[0];
        if (gPlayers[who].active != 0 && (gPlayers[who].flags & 0x1000)) {
            return 1;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
/* Takes delta off the health (mode 0, not with status 0x400000) or adds it (mode 1), up to the maximum; returns 1
   when none is left.
   File 1 only. */
s32 adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(DrawObjFull *o, s32 delta, s32 mode) {
    switch ((s8)mode) {
    case 0:
        if (o->status & 0x400000) {
            return 0;
        }
        o->hp -= (s16)delta;
        if (o->hp <= 0) {
            o->hp = 0;
            return 1;
        }
        if (o->maxHp < o->hp) {
            o->hp = o->maxHp;
        }
        return 0;
    case 1:
        o->hp += (s16)delta;
        if (o->maxHp < o->hp) {
            o->hp = o->maxHp;
        }
        return 0;
    }
    return 0;
}

/* Changes the health of a character that is ours to run (adjust_actor_signed_health...); for one in another room
   also its condition. Returns 1 when no health is left.
   Both games. */
s8 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, s32 delta, s32 mode) {
    s8 r;

    switch (o->type) {
    case 0:
        if (o->kind != gGamePlayerNo[0]) {
            return 0;
        }
        break;
    case 1:
        if (is_session_submode_1_or_2() == 1 && test_first_room_owner_by_session_mode(gGamePlayerNo[0]) == 0) {
            return 0;
        }
        break;
    }
    r = adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(o, delta, mode);
    if (o->room != gOptionsRoom[0]) {
        if (r == 1) {
            o->status |= VER(0x18, 0x8);
        }
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
    }
    return r;
}

/* How much this frame's buttons take off the button-mash count: a direction 1 (File 2: 2) and an action button 2
   (File 2: 1). A partner's is rolled.
   Both games. */
u8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(DrawObjFull *o) {
    u8 n = 0;
    u32 f;

    if (o->type == 0 && is_session_offline() == 1 && o->isNpc != 0) {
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
   (mode 1).
   Both games. */
void request_off_room_actor_numeric_channel_mode_zero_or_action_two_pair_candidate(DrawObjFull *o, u8 mode) {
    if (o->room != gOptionsRoom[0]) {
        switch (mode) {
        case 0:
            play_other_room_character_sound(o, 0);
            break;
        case 1:
            if (o->act[0] == 2 && o->act[1] == 2) {
                play_other_room_character_sound(o, 1);
            }
            break;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_30_f2.c. */
/* Tells the other players that our character is out: sends its state as room 0 and action 1, substate 0x30, then what
   it drops, and puts back its status, action and room.
   File 1 only. */
void publish_terminal_state(DrawObjFull *o) {
    u8 act0;
    u8 act1;
    u8 act2;
    u8 act3;
    s32 status;
    u16 room;

    if (is_locally_controlled_actor(o) != 0) {
        o->status |= VER(4, 0x200);
        o->flags |= 0x20000000;
        announce_own_player_left_room(o->kind);
        status = o->status;
        act0 = o->act[0];
        act1 = o->act[1];
        act2 = o->act[2];
        act3 = o->act[3];
        room = o->room;
        o->room = 0;
        o->act[0] = 1;
        o->act[1] = 0x30;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_SendOwnState(o, 1);
        o->itemEvents = 0;
        Char_DropHeldItems(o, 0);
        if (o->itemEvents != 0) {
            Char_SendOwnState(o, 7);
            o->itemEvents = 0;
        }
        o->status = status;
        o->act[0] = act0;
        o->act[1] = act1;
        o->act[2] = act2;
        o->act[3] = act3;
        o->room = room;
    }
}

/* Counts down a delay and, when it runs out, starts an effect at its own position and reloads the delay.
   Both games. */
void tick_delayed_effect_spawner(Obj250L *e) {
    if (e->timer0-- < 0) {
        instantiate_table_driven_render_effect_or_delayed_effect_spawner(e->unk23E, (s32)e->mtx, (f32 *)&e->pos,
                                                                         (s16 *)e->unk90);
        e->timer0 = e->timer1;
    }
}
