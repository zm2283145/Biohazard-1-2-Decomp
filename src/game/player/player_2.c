/* BOTH GAMES | game > player > player_2.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "doormot.h"
#include "shot.h"
#include "model.h"
#include "batch_gameplay_step.h"

extern u8 *D_00360104[];

void Char_SaveStart(DrawObjFull *o);
s32 Char_RunAction(DrawObjFull *o);
s32 actor_gauge_threshold(DrawObjFull *o, f32 percent);
void initialize_category_ten_work_matrix_then_service_state_one_model_update(u8 *t);
s32 Char_TakeMotionChange(DrawObjFull *o);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

extern DrawObjFull *D_0023BE04;
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(DrawObjFull *o);
void initialize_each_bank_track_and_store_motion_selector_candidate(DrawObjFull *o, void *set, s32 motion, f32 start,
                                                                    f32 blend);
void lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(DrawObjFull *o, void *table, s32 id);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
#ifdef VERSION_F2
void func_0055F9D0(DrawObjFull *o, void *table, s32 id);
#endif
extern u8 D_006D5960[];
extern u8 D_006D5988[];
extern u8 D_0023AC60[];
extern u8 D_006D57D0[];
extern u16 D_0023A7F8;
extern u8 D_006D5980[];

void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *player);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void route_matching_actor_event_record_to_request_completion_candidate_00571C80(DrawObjFull *o);
void func_00558440(DrawObjFull *o);
void func_00590380(DrawObjFull *o);
/* The character index, as a row number. */
#define CHAR_KIND(o) ((u8)(o)->unkB99)

s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(DrawObjFull *o, u8 model);

u8 classify_rotated_side_offset_forward_probe_surface_bits_candidate(DrawObjFull *o, s16 angle);
void consume_motion_x_distance_budget_and_set_phase_when_nonpositive(Thing *t, s32 step);
extern f32 D_0023BE50;
extern f32 D_0023BE54;

void func_00683D40(DrawObjFull *o, u8 model);
extern u8 func_00341EB0[];
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
void scroll_room_work_effect(Obj250L *e);

/* The scroll speed of a room work effect. */
typedef struct {
    u8 pad0[0xC8];
    f32 scroll;
} ScrollView;
extern f32 D_006D5890[][3];
extern f32 D_00239DB4;
extern f32 D_00239DB8;
void func_00620530(Obj250L *e);

extern f32 D_006D58F0[][6];
s32 Player_GetHealthLevel(u8 player);

/* In step 2 of its action, picks phase 3 or 4: by the chance table for its health level when the table is active,
   otherwise by the motion frame (below 120: 4, 120 to 130: 3) while the pressed bit 0x20 is set, and then sends its state.
   Returns 1 when it sent the state. */
s32 choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window(DrawObjFull *o);

/* A motion layer: the frame it is at and its last one. */
typedef struct {
    f32 frame;
    f32 end;
    u8 pad8[4];
    s8 unkC;
} AnimTrack;

extern u8 D_0030659C[];
s8 advance_animation_track_frame_and_boundary_flags(void *l, f32 speed);
void func_00192BD0(void *anim, f32 frame, u16 layer);

void initialize_actor_animation_channel_in_selected_node_bank_candidate(
    f32 start, DrawObjFull *o, void *set, s32 motion, s32 layer, s32 d);

#ifdef VERSION_F2
typedef struct Updatable {
    u8 pad0[0x14];
    void (*update)(struct Updatable *o);
    u8 pad18[4];
    struct Updatable *next;
} Updatable;
#else
typedef struct Updatable {
    s8 active;          /* 0x00 */
    u8 unk1[0x14 - 1];
    void (*update)(struct Updatable *o); /* 0x14 */
    u8 unk18[4];
    struct Updatable *next; /* 0x1C */
} Updatable;
#endif

/* The players' and NPCs' per-frame collision pass (D_0023BF48 set while it runs). */

/* The room's item things, once a frame. */
extern Updatable *D_0023BDB8;

extern s8 D_0023BF44;
void RoomObj_AddAllCollision(void);

#ifdef VERSION_F2
void func_00566DA0(void);
void func_00566E60(void);
#endif

/* Updates the objects in use among the 16 at D_00360104, when GameState.unk28 is set. */
void service_active_category_ten_model_records_in_fixed_sixteen_slot_bank(void) {
    u8 *t;
    s32 i;

    if (D_0048BF60.unk28 == 0) {
        return;
    }
    t = D_00360104[0];
    if (t == NULL) {
        return;
    }
    for (i = 0; i < 16; i++, t += 0x11A0) {
        if (*(s8 *)t != 0) {
            initialize_category_ten_work_matrix_then_service_state_one_model_update(t);
        }
    }
}

/* Starts action 1, step 0xCF and tells the others (message 3). */
void enter_primary_one_secondary_cf_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCF);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0xCE and tells the others (message 3). */
void enter_primary_one_secondary_ce_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCE);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Letting go of left starts action 1, step 0xCD; returns 1 when it did. */
s32 enter_primary_one_state_cd_when_f7c_bit8_is_set(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Letting go of right starts action 1, step 0xCD; returns 1 when it did. */
s32 enter_primary_one_state_cd_when_f7c_bit4_is_set(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Plays the looping motion of action 0x27 and ticks its animation. */
void initialize_numeric_action27_contact(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        func_00558440(o);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Rolls to one side (substate 0xD0 or 0xD1); by what the probe finds there it rolls on, stops after one of two
   distances and enters that follow-up substate, or stays in place. */
void Char_StepSideRoll(DrawObjFull *o) {
    u8 side;

    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD0 ? 3 : 4) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        side =
            classify_rotated_side_offset_forward_probe_surface_bits_candidate(o, o->act[1] == 0xD0 ? 0xC000 : 0x4000);
        switch (side) {
        case 0:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        case 1:
            o->act[2] = 3;
            o->unkC40[0] = D_0023BE50;
            tick_actor_animation_tracks_candidate(o, 1.0f);
            consume_motion_x_distance_budget_and_set_phase_when_nonpositive((Thing *)o, 4);
            break;
        case 2:
            o->act[2] = 5;
            o->unkC40[0] = D_0023BE54;
            tick_actor_animation_tracks_candidate(o, 1.0f);
            consume_motion_x_distance_budget_and_set_phase_when_nonpositive((Thing *)o, 6);
            break;
        case 3:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        consume_motion_x_distance_budget_and_set_phase_when_nonpositive((Thing *)o, 4);
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0xD0 ? 0xD2 : 0xD3;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 5:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        consume_motion_x_distance_budget_and_set_phase_when_nonpositive((Thing *)o, 6);
        break;
    case 6:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0xD0 ? 0xD4 : 0xD5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* Plays the motion of step 0xD2 or 0xD3, turns a quarter turn to that step's side and goes back to step 0xCD. */
void play_d2_d3_recovery_motion(DrawObjFull *o) {
    s32 angle;

    o->unk54A |= 0x1F;
    o->unkBA0 |= 0x800000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD2 ? 5 : 6) * 8);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006D57D0);
        angle = o->act[1] == 0xD2 ? 0x4000 : 0xC000;
        o->unk92 += (s16)angle;
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Makes the eight scrolling effects of scenario 1's room 0x17, when eight are free. */
void allocate_eight_moving_work_variants_only_in_scenario1_room17(u8 variant) {
    s32 i;
    Obj250L *e;

    if (D_00306590.scenario == 1 && D_00306590.unk1C == 0x17 && D_0023BDC0 >= 8) {
        for (i = 0; i < 8; i++) {
            e = func_00620280(NULL, 1, 0);
            if (e == NULL) {
                break;
            }
            e->unk0 = 1;
            e->unk4 = i;
            e->unk30 = i;
            e->unk1FC[2] = variant;
            e->update = scroll_room_work_effect;
            e->draw = VER(D_00341EB0, func_00341EB0);
            e->unk1F4 = D_0036397C;
        }
    }
}

/* An effect that starts at a position of the table by its number and moves along z; every 150 frames, if it has
   reached 0 or less, it jumps back to a fixed far z. */
void scroll_room_work_effect(Obj250L *e) {
    switch (e->unk8[0]) {
    case 0:
        e->flags = 0x2C003;
        e->pos = *(Vec3 *)D_006D5890[e->unk4];
        ((ScrollView *)e)->scroll = D_00239DB4;
        e->unkB4[2] = 1.0f;
        e->unkB4[1] = 1.0f;
        e->unkB4[0] = 1.0f;
        e->unkC = 0x96;
        e->unk1 = 1;
        e->unk8[0]++;
    case 1:
        e->pos.z += ((ScrollView *)e)->scroll;
        if (--e->unkC <= 0) {
            e->unkC = 0x96;
            if (e->pos.z <= 0.0f) {
                e->pos.z = D_00239DB8;
            }
        }
        break;
    case 2:
        e->unk8[0]++;
        e->unk1 = 0;
        break;
    default:
    case 3:
        func_00620530(e);
        break;
    }
}

/* Starts action 1, step 0xB9 with the button-mash count at 60. */
void set_cdd_metric_sixty_then_enter_primary_one_state_b9(DrawObjFull *o) {
    o->unkCDD = 0x3C;
    ENTER_ACTION_ONE(o, 0xB9);
    Char_SaveStart(o);
}

/* Starts action 1, step 0xBE and tells the others (message 3). */
void enter_primary_one_secondary_be_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xBE);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0xC2 and tells the others (message 3). */
void enter_primary_one_secondary_c2_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xC2);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0xC3 and tells the others (message 3). */
void enter_primary_one_secondary_c3_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xC3);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Returns 0. */
s32 func_00558920(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558A40(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558A50(void) {
    return 0;
}
#ifdef NON_MATCHING   /* 1 word more than the original (93 vs 94): the original keeps the return-0 value out of the branch delay slot (a nop there) and ends the table and frame-window branches in one shared return 0 */

s32 choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window(DrawObjFull *o) {
    s32 level;

    if (o->act[2] != 2) {
        return 0;
    }
    if (o->isNpc != 0) {
        if (o->unkBA0 & 1) {
            level = 4;
        } else if (o->unkBA0 & 2) {
            level = 5;
        } else {
            level = Player_GetHealthLevel(o->kind);
        }
        if ((f32)(random_number(1) % 100) < D_006D58F0[(u8)o->unkB99][level]) {
            o->act[2] = 3;
        } else {
            o->act[2] = 4;
        }
    } else if (o->unk1E4 < 130.0f) {
        if (o->ctrl.pressed & 0x20) {
            if (o->unk1E4 >= 120.0f && o->unk1E4 < 130.0f) {
                o->act[2] = 3;
                serialize_actor_state_message_candidate(o, 1);
                return 1;
            }
            o->act[2] = 4;
            serialize_actor_state_message_candidate(o, 1);
            return 1;
        }
    }
    return 0;
}
#endif

/* Returns 0. */
s32 func_00558BE0(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558BF0(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558C00(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558C10(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558D00(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558E50(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558E60(void) {
    return 0;
}

/* Returns 0. */
s32 func_00559000(void) {
    return 0;
}

/* Returns 0. */
s32 func_00559010(void) {
    return 0;
}

/* Plays motion D_006D5960 without a shadow, then goes on to step 0xC8. */
void play_hidden_flag_action30(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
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
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5960);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0xC8;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Waits D_0023A7F8 frames, plays motion D_006D5980 without a shadow, completes the event job's request and stands. */
void delay_action3d_motion(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0xC5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x3D;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA0 |= VER(0x80000, 0x8000000);
        o->unkC = D_0023A7F8;
    case 1:
        if (o->unkC-- == 0) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5980);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unkBA0 &= ~VER(0x80000, 0x8000000);
#ifdef VERSION_F2
        func_00590380(o);
#else
        route_matching_actor_event_record_to_request_completion_candidate_00571C80(o);
#endif
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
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

/* Plays motion D_006D5988 without a shadow, completes the event job's request and stands. */
void play_ba0_flagged_action30(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= 0x800000;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006D5988);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        route_matching_actor_event_record_to_request_completion_candidate_00571C80(o);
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

/* Starts a motion of the actor's own motion set on all layers. */
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend) {
    initialize_each_bank_track_and_store_motion_selector_candidate(o, o->motions[2], motion, start, blend);
}

/* Sets the local matrix of one of the model's bones from three angles. */
void apply_three_signed_angles_to_selected_model_node_matrix40(DrawObjFull *o, u8 node, s16 *ang) {
    FlBone **bones = (FlBone **)((u8 *)o->model + 0x820);

    func_00340310(ang[0], ang[1], ang[2], bones[node]->local[0]);
}

/* Advances one animation track by the frame speed (doubled when the flag is set) and applies the frame it reaches to
   the model. */
s32 tick_track_frame(void *model, AnimTrack *track, f32 speed) {
    s32 result;

    if (D_0030659C[0]) {
        speed *= 2.0f;
    }
    if (track->unkC == 0 && !(track->frame < track->end)) {
        return 1;
    }
    result = advance_animation_track_frame_and_boundary_flags(track, speed);
    /* match: both arms are the same call; the original keeps two copies of it. */
    switch (result) {
    case 2:
        func_00192BD0(model, track->frame, 0);
        break;
    default:
        func_00192BD0(model, track->frame, 0);
        break;
    }
    return result;
}

/* Starts a motion of the character's own set (motions[2]) on a layer, from frame start. */
void initialize_animation_channel(f32 start, DrawObjFull *o, s32 motion, s32 layer, s32 d) {
    initialize_actor_animation_channel_in_selected_node_bank_candidate(start, o, o->motions[2], motion, layer, d);
}

/* Looks up a motion's variant in the actor's own motion set. */
void lookup_actor_motion_variant_through_current_descriptor_adapter_candidate(DrawObjFull *o, s32 id) {
#ifdef VERSION_F2
    func_0055F9D0(o, o->motions[2], id);
#else
    lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(o, o->motions[2], id);
#endif
}

void update_resource_instance_list_and_conditional_followup_candidate(void) {
    Updatable *o;

#ifdef VERSION_F2
    if (*(s8 *)0x491370 != 0) {
#else
    if (D_0048BF60.unkCA != 0) {
#endif
        return;
    }
    o = D_0023BDB8;
    D_0023BF44 = 0;
    for (; o != NULL; o = o->next) {
        o->update(o);
    }
#ifdef VERSION_F2
    func_00566DA0();
    func_00566E60();
#endif
    if (D_0023BF44 != 0) {
        RoomObj_AddAllCollision();
    }
}

/* Once the motion is past its cancel frame (0xCE2 & 0x80), any held button of 0xF3F ends it: action 1, step 0 starts
   and runs at once. Returns 1 when it did. */
s32 actor_action_one_ce2_f80_transition(DrawObjFull *o) {
    u8 flags = o->unkCE2;

    if (flags & 0x80) {
        if (o->ctrl.cur & 0xF3F) {
            o->unkCE2 = flags | 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
    }
    return 0;
}

/* Sets status 0x400 (File 2: 0x10) and, for our own player, drops what it holds. */
void set_actor_flag400_and_reset_motion_candidate(DrawObjFull *o) {
    o->unkBA0 |= VER(0x400, 0x10);
    Char_DropHeldItems(o, 0);
}

/* Sets a state flag on the actor for mode 1, or for mode 2 starts a random-length countdown and an effect, once. */
/* NOT USED BY FILE 2: its own is in game/player/player_45_f2.c. */
/* match: each range bound is written out as its own ternary (the original evaluates the low bound twice), the
   remainder is a u16. */
void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(DrawObjFull *o, s32 mode) {
    switch (mode) {
    case 1:
        o->unkBA0 |= 1;
        break;
    case 2:
        if (!(o->unkBA0 & 2)) {
            o->unkBA0 |= 2;
            o->unkC58 = D_00306590.unkC ? 0x1E : 0x3C;
            o->unkC5A = (D_00306590.unkC ? 0x4B0 : 0x960) +
                        (u16)(random_number(1) %
                              (u16)((D_00306590.unkC ? 0x1194 : 0x2328) - (D_00306590.unkC ? 0x4B0 : 0x960)));
            construct_context_attached_type15_effect_with_random_counter_candidate(o);
            serialize_actor_state_message_candidate(o, 0xE);
        }
        break;
    }
}

/* Sets the character and its form (0x54D), with its first costume and a shadow. */
void publish_actor_category_model_variant_and_pose_dirty_bytes(DrawObjFull *o, u8 model, u8 variant) {
    o->unkB98 = model;
    o->unk54D = variant;
    o->costume = 0;
    o->unk553 = 1;
}

/* The frames left of the push (0xD90). */
u32 get_actor_d90_unsigned_halfword(DrawObjFull *o) {
    return o->unkD90;
}

/* The byte at 0x14B, or the one at 0x149 when 0x14A is 0xFF. */
s32 get_actor_primary_or_fallback_related_identity_byte(DrawObjFull *o) {
    if (FIELD(o, u8, 0x14A) != 0xFF) {
        return FIELD(o, u8, 0x14B);
    }
    return FIELD(o, u8, 0x149);
}

/* Clears status 0x80000. */
void clear_actor_ba0_bit_80000(DrawObjFull *o) {
    o->unkBA0 &= ~0x80000;
}

/* The NPC in use with model number id (their model + 1), or NULL. */
DrawObjFull *func_00634C00(s32 id) {
    DrawObjFull *p;

    for (p = D_0023BE04; p != NULL; p = p->next) {
        if (p->unkBB4 == id) {
            break;
        }
    }
    return p;
}

/* Clears a player's word at 0xD28. */
void clear_nonnull_class_zero_actor_d28_word(DrawObjFull *o) {
    if (o != NULL && o->type == 0) {
        o->unkD28 = 0;
    }
}

/* While byte 0x54F is 0x80, the mode at 0xBCD (0 to 2) as 1 to 3; else 0. */
/* match: the switch cases are written in the reverse of the original's compare order (2, 0, 1) */
s32 classify_substate_eighty_bcd_modes_into_one_two_three_candidate(DrawObjFull *o) {
    if (o->unk54F != 0x80) {
        return 0;
    }
    switch (o->unkBCA[3]) {
    case 1:
        return 2;
    case 0:
        return 1;
    case 2:
        return 3;
    }
    return 0;
}

/* The virus points at which o's gauge reaches level 0 to 3 (0, 50, 80 and 90 percent). */
s32 actor_gauge_threshold_adapter_for_zero_fifty_eighty_ninety_percent_candidate(DrawObjFull *o, u8 level) {
    f32 pct; /* @bug: never set for a level above 3 */

    switch (level) {
    case 0:
        pct = 0.0f;
        break;
    case 1:
        pct = 50.0f;
        break;
    case 2:
        pct = 80.0f;
        break;
    case 3:
        pct = 90.0f;
        break;
    }
    return actor_gauge_threshold(o, pct);
}

/* Clears status 0x200000. */
void clear_actor_flag_200000_candidate(DrawObjFull *o) {
    o->unkBA0 &= ~0x200000;
}

/* Empty function. */
void actor_dispatch_noop(void) {
}

/* Empty function. */
void actor_action_one_state0c_secondary_noop(void) {
}

/* Empty function. */
void actor_action_one_state19_secondary_noop(void) {
}

/* Empty function. */
void actor_action_one_state1f_secondary_noop(void) {
}

/* Walks to the door spot, then plays the door's motion from the table and starts the door at the motion's event
   frame. */
void Char_StepDoorMotion(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
        Char_StepToDoorSpot(o, 1);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 2;
            switch (o->act[1]) {
            case 0x69:
            case 0x6A:
                o->unk54F = 0x39;
                break;
            case 0x28:
            case 0x29:
                o->unk54F = 0x3A;
                break;
            default:
                o->unk54F = 0xA;
                break;
            }
        }
        break;
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        switch (o->unk520) {
        case 0x201B:
        case 0x201C:
            Char_StartMotion(o, D_006E78F0[o->unkAB9].motion, 0.0f, -10.0f);
            break;
        default:
            Char_StartMotion(o, D_006E78F0[o->unkAB9].motion, 0.0f, 2.0f);
            break;
        }
        break;
    case 3:
        switch (o->act[1]) {
        case 0x26:
        case 0x27:
            if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->unkAB9].frame[CHAR_KIND(o)],
                                                                 o->unkBA8)) {
                func_00683D40(o, o->unkABB);
                o->act[2] = 4;
            }
            break;
        case 0x28:
        case 0x29:
            if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->unkAB9].frame[CHAR_KIND(o)],
                                                                 o->unkBA8)) {
                select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(o, o->unkABB);
                o->act[2] = 4;
            }
            break;
        }
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 4:
        o->unk31[1] = 0;
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

/* Action 1, step 0x30: the character stays where it is, hidden. */
void actor_action_one_state30_clear_actor_active1_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x18;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->visible = 0;
        break;
    }
}

/* Empty function. */
void actor_action_one_state32_noop(void) {
}

/* Levels the gun, plays motion D_0023AC60 and stands. */
void actor_action_two_state11(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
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
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0023AC60);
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

/* Runs the scripted motion while the actor is in step 0x23. */
void service_scripted_motion_callback_only_for_secondary23(DrawObjFull *o) {
    if (o->act[1] == 0x23) {
        initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(o);
    }
}

/* The animation speed: 1, or a half while byte 0xB40 is set. */
f32 select_scripted_animation_tick_factor_one_or_half_from_b40(DrawObjFull *o) {
    return o->unkB40 == 0 ? 1.0f : 0.5f;
}

/* The factor for blend times: 1, or 2 while byte 0xB40 is set. */
f32 select_scripted_blend_duration_factor_one_or_two_from_b40(DrawObjFull *o) {
    return o->unkB40 == 0 ? 1.0f : 2.0f;
}

void reset_room_entity_payload_and_owner_change_queue_counts(void) {
    ((s32 *)D_0070F8B0)[0] = 0;
    ((s32 *)D_0070F8B0)[1] = 0;
}

#ifndef VERSION_F2
/* Enters downed state (or action 4 death when idle) after clearing poison/bleed and setting the down timer. */
void Char_EnterDownOrDead(DrawObjFull *actor, u8 kind) {
    DownActorView *o = (DownActorView *)actor;

    o->status &= ~0x38;
    o->status |= 0x80;
    o->downTimer = D_00306590.unkC ? 3600 : 7200;
    Char_Recover(actor, 5);
    Char_Recover(actor, 8);
    if (is_locally_controlled_actor(actor) == 1) {
        clear_gameplay_ui_owner_gate_and_close_candidate();
    }
    if (is_idle() == 1) {
        o->status &= ~0x80;
        o->status |= 0x40000000;
        Char_DropHeldItems(actor, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        serialize_actor_state_message_candidate(actor, 1);
        Char_DropHeldItems(actor, 0);
        return;
    }
    refresh_actor_b9b_class_from_flags_and_percentage_candidate(actor);
    o->lifeState = 2;
    switch (kind) {
    case 0:
        o->act[0] = 3;
        o->act[1] = 0x11;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        break;
    case 1:
        o->act[0] = 3;
        o->act[1] = 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        break;
    case 2:
    default:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(actor);
        Char_StartMotion(actor, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(actor);
        break;
    }
    serialize_actor_state_message_candidate(actor, 1);
    set_actor_flag400_and_reset_motion_candidate(actor);
}
#endif
