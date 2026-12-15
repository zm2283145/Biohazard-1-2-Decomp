/* BOTH GAMES | game > player > player_5.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "doormot.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *obj);
void start_actor_ce8_highbyte_increase(DrawObjFull *o, s32 a, s32 b);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
extern u8 D_0030659C[];
extern u16 D_006E77B0[][4];
void request_matching_category_four_callback_phase_five_candidate(void *h);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
typedef struct MotionSet MotionSet;
void initialize_each_bank_track_and_store_motion_selector_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, f32 start, f32 blend);

/* Action one's base state again: idle motion 0x2050 (what the held and played motion states end in). */
#define RETURN_TO_ACTION_ONE_IDLE(o, blend) \
    (o)->unk54F = 0; \
    (o)->unk548 &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, blend); \
    activate_actor_animation_track_banks(o)

u8 func_00550F10(s32 which, DrawObjFull *o);

s16 Char_GetTurnSpeed(DrawObjFull *o);

void save_actor_height_in_four_slot_bookmark_candidate(DrawObjFull *o);
void request_actor_surface_sound(DrawObjFull *o, s32 a);
void spawn_actor_surface_height_effects_by_mode_candidate(DrawObjFull *o, s32 a);

s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(DrawObjFull *o, u8 model);

typedef struct MotRec {
    s32 motion;
    f32 start;
    f32 blend;
} MotRec;
extern MotRec D_006DF0A0[];
extern MotRec D_006DF0C0[];

s32 is_session_submode_1_or_2(void);
void decrement_room_grid_object_capacity(u8 id);
void increment_room_grid_object_capacity(u8 id);

void set_actor_room_grid_object_approach_coordinate_and_facing_candidate(DrawObjFull *o, u8 id);
extern u8 D_0048AE20[];         /* per mark: who holds it (0xFF none) */
extern s16 D_0048AE30[];
extern s16 D_0048AE50[];        /* its value */
extern s16 D_0048AE70[];
extern u8 D_0071A000[][0x60];
extern u8 D_0048BE24[][0x10];
extern u8 D_0048BE28[][0x10];
extern u16 D_0048BE2C[][8];
void Net_SendFlagWord(s32 row, s32 bit, s32 on, s32 col);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void refresh_current_room_object_scene_program_from_flag_channel_four(u8 room, u8 bit);
void set_room_flag_channel_two_and_create_current_object_pose_task(u8 a, u8 b, u8 c);
void dispatch_routed_resource_operation(u16 a, u8 b, u8 c, u8 *data);
void route_claim_slot_owner_timer_update(s8 a, s8 b, s8 c, s16 d);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 i, s32 take, s16 value);
void Net_RecvFlagMsg(u8 *m);
void EvFlag_Set(u32 n);
void EvFlag_Clear(u32 n);

#ifdef VERSION_F2
s32 is_idle(void);
#endif
void FlagWord_Clear(s32 row, s32 bit, s32 col);
void FlagWord_Set(s32 row, s32 bit, s32 col);

void actor_action_one_state0f_motion205d(DrawObjFull *o) {
    o->unk54A |= 0xF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x205D, 0.0f, 6.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 3;
        }
        break;
    case 3:
        switch (func_00550F10(0, o)) {
        case 0:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(o, o->unkBA8);
            o->act[2] = 2;
            break;
        default:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        break;
    }
}

void actor_action_one_state10_motion205e(DrawObjFull *o) {
    o->unk54A |= 0xF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x205E, 0.0f, 6.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 3;
        }
        break;
    case 3:
        switch (func_00550F10(1, o)) {
        case 0:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(o, o->unkBA8);
            o->act[2] = 2;
            break;
        default:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        break;
    }
}

void actor_action_one_state18_align(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unkBA4 |= 0x10000;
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
        FIELD(o, f32, VER(0xC34, 0xC44)) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, VER(0xC3C, 0xC4C)) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, VER(0xC38, 0xC48)) = o->unk38[1];
        FIELD(o, s16, VER(0xC4C, 0xC5C)) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 1);
        o->unkBA0 |= VER(0x10000, 0x2000000);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 2;
            o->unk54F = 0xA;
        }
        break;
    case 2:
        o->act[2]++;
        o->unk54F = 0xA;
        *(Vec3 *)o->unk38 = *(Vec3 *)((u8 *)o + VER(0xC34, 0xC44));
        o->unk92 = FIELD(o, s16, VER(0xC4C, 0xC5C));
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006E78F0[o->unkAB9].motion, 0.0f, 4.0f);
        break;
    case 3:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->unkAB9].frame[(u8)o->unkB99], o->unkBA8)) {
            select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(o, o->unkABB);
        }
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unkBA0 &= ~VER(0x10000, 0x2000000);
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

void actor_action_one_state1b_root_distance(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unkBA0 |= 0x20000000;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xD;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unkBA0 |= 0x20000;
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x204B, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        FIELD(o, f32, 0xC40) = FIELD(o, f32, 0x4E4);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        FIELD(o, f32, 0xC40) += FIELD(o, f32, 0x4E4);
        if (!(flAbs(FIELD(o, f32, 0xC40)) < 120.0f)) {
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotion(o, 0x2024, 0.0f, 10.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            request_matching_category_four_callback_phase_five_candidate(o);
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        if (is_locally_controlled_actor(o) == 1) {
            FIELD(o, u8, 0xFAA) = 0;
        }
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Plays motion 0x204C, then returns the actor to its idle state when it ends. */
void actor_action_one_state1c_motion204c(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xE;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x204C, 0.0f, 3.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        }
        if (o->unk1E4 >= 5.0f && o->unk1E4 < 42.0f) {
            o->unk54A |= 4;
        }
        break;
    }
}

void actor_action_one_state1d_motion_three(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xF;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[3] = 0;
        FIELD(o, f32, 0xC34) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC3C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC38) = o->unk38[1];
        FIELD(o, s16, 0xC4C) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2] = 0xA;
    case 0xA:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203A, 0.0f, 3.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203D, 0.0f, 3.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2040, 0.0f, 3.0f);
            break;
        }
        break;
    case 0xB:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 0xC:
        o->act[2] = 0x14;
        o->unkBA8 = 1.0f;
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        o->unk92 += -0x8000;
        break;
    case 0x14:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    }
}

void actor_action_one_state1e_motion_three(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        o->unk54F = 0xF;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[3] = 0;
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203C, 0.0f, 3.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203F, 0.0f, 3.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2042, 0.0f, 3.0f);
            break;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        or_primary_animation_track_flags_82(o);
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

void actor_action_one_state39_anchor(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xF;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[3] = 0;
        FIELD(o, f32, 0x38) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0x40) = FIELD(o, f32, 0xAC4);
        o->unk92 = FIELD(o, s32, 0xAC8);
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    }
}

/* Plays motion 0x204D, then returns the actor to its idle state when it ends. */
void actor_action_one_state20_motion204d(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x11;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x204D, 0.0f, 3.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_47_f2.c. */
void actor_action_one_states21_22_motion(DrawObjFull *o) {
    o->unk54A |= 0xD;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x21:
            o->unk54F = 0x12;
            FIELD(o, MotRec *, 0xB8C) = D_006DF0A0;
            break;
        case 0x22:
            o->unk54F = 0x13;
            FIELD(o, MotRec *, 0xB8C) = D_006DF0C0;
            break;
        }
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        /* match: the record pointer is read through an integer address, so no register keeps it across the calls */
        Char_StartMotion(o, (s16)(*(MotRec **)((s32)o + 0xB8C))->motion, (*(MotRec **)((s32)o + 0xB8C))->start, (*(MotRec **)((s32)o + 0xB8C))->blend);
        FIELD(o, MotRec *, 0xB8C) += 1;
        if (FIELD(o, u8, 3) != D_0048BF60.unk1D) {
            FIELD(o, s16, 0xC4E) = 0;
            o->unkC = 0;
        }
        break;
    case 3:
        if (o->unkC != 0) {
            o->unkC--;
            o->unk92 += FIELD(o, s16, 0xC4E);
        }
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            if ((*(MotRec **)((s32)o + 0xB8C))->motion == 0xFFFF) {
                o->act[2]++;
            } else {
                Char_StartMotion(o, (s16)(*(MotRec **)((s32)o + 0xB8C))->motion, (*(MotRec **)((s32)o + 0xB8C))->start, (*(MotRec **)((s32)o + 0xB8C))->blend);
                FIELD(o, MotRec *, 0xB8C) += 1;
            }
        }
        break;
    case 5:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Plays motion 0x2057, then at the end of its animation plays motion 0x2051 and returns the actor to action 1. */
void actor_action_one_state25_completion(DrawObjFull *o) {
    u8 cond = o->unkB9B;

    o->unk54A |= 0xD;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x15;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x2057, 0.0f, 4.0f);
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        if (((s8 *)o->unk204)[13] & 0x40) {
            o->unkB9B = 0;
            Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
            o->unkB9B = cond;
            activate_actor_animation_track_banks(o);
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

void actor_action_one_state2d_snap(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        *(Vec3 *)o->unk38 = *(Vec3 *)((u8 *)o + 0xABC);
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, D_0030659C[0] ? 0xF : 0x1E);
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2054, 0.0f, 0.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 3:
    case 0xFF:
        o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (FIELD(o, s8, 0x1F1) & 0x40) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        } else {
            RETURN_TO_ACTION_ONE_IDLE(o, 0.0f);
        }
        break;
    }
}

void actor_action_one_states45_5c_consume(DrawObjFull *o) {
    f32 left;

    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, D_0030659C[0] ? 0xF : 0x1E);
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, (s16)(o->act[1] == 0x45 ? 0x205D : 0x205E), 0.0f, 6.0f);
        activate_actor_animation_track_banks(o);
        FIELD(o, f32, 0xC48) = FIELD(o, f32, 0xACC);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        /* match: the first read at 0xC48 as an integer address keeps the later store from sharing its base */
        left = *(f32 *)((s32)o + 0xC48) - flAbs(FIELD(o, f32, 0x4E8));
        FIELD(o, f32, 0xC48) = left;
        if (left <= 0.0f) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    }
}

/* Plays motion 0x2018, then returns the actor to its idle state when it ends. */
void actor_action_one_state46_motion2018(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1D;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2018, 0.0f, 6.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
    default:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Plays motion 0x2017, then returns the actor to its idle state when it ends or passes frame 18. */
void actor_action_one_state31_motion2017(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x19;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x2017, 0.0f, 10.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        if (!(o->unk1E4 < 18.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
    default:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Starts motion 0x205F and holds it, ticking the animation. */
void actor_action_one_state34_motion205f_hold(DrawObjFull *o) {
    o->unk54A |= 0xF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x205F, 0.0f, 6.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    }
}

void actor_action_one_state36_align(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        /* match: the first stores at 0xABC and 0xAC4 as integer addresses, so the reads below do not share a base register */
        *(f32 *)((s32)o + 0xABC) = o->unk38[0];
        *(f32 *)((s32)o + 0xAC4) = o->unk38[2];
        FIELD(o, u8, 0xC76) = o->act[3];
        set_actor_room_grid_object_approach_coordinate_and_facing_candidate(o, FIELD(o, u8, 0xCB0));
        FIELD(o, f32, 0xC34) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC3C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC38) = o->unk38[1];
        FIELD(o, s16, 0xC4C) = FIELD(o, s32, 0xAC8);
        o->act[3] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
    case 1:
        if (Char_StepToDoorSpot(o, 0)) {
            if (is_session_submode_1_or_2() == 1) {
                o->act[2] = 2;
                o->unkC = 0x12C;
            } else {
                o->act[2] = 4;
            }
        }
        break;
    case 2:
        o->act[2]++;
        Char_StartMotion(o, 0x2001, 0.0f, 6.0f);
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    case 4:
        o->act[2]++;
        o->unk54F = 0xB;
        o->unkBA0 |= 0x4000;
        if (is_session_submode_1_or_2() == 1 && !test_first_room_owner_by_session_mode(FIELD(o, u8, 3))) {
            increment_room_grid_object_capacity(FIELD(o, u8, 0xCB0));
        }
        switch ((u32)RoomObj_GetLift(FIELD(o, u8, 0xCB0))) {
        case 100:
            o->unkBA8 = 1.0f;
            Char_StartMotion(o, 0x202B, 0.0f, 0.0f);
            break;
        case 200:
            o->unkBA8 = 1.0f;
            Char_StartMotion(o, 0x2053, 0.0f, 0.0f);
            break;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 6:
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

void actor_action_one_state37_disable(DrawObjFull *o) {
    o->unk54A |= 0xF;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unk92 = (s16)o->act[3] << 8;
        o->act[2] = 2;
    case 2:
        o->act[2]++;
        o->unkBA0 &= ~0x4000;
        if (is_session_submode_1_or_2() == 1 && !test_first_room_owner_by_session_mode(FIELD(o, u8, 3))) {
            decrement_room_grid_object_capacity(FIELD(o, u8, 0xCB0));
        }
        switch ((u32)RoomObj_GetLift(FIELD(o, u8, 0xCB0))) {
        case 100:
            o->unkBA8 = 1.0f;
            Char_StartMotion(o, 0x202C, 0.0f, 0.0f);
            break;
        case 200:
            o->unkBA8 = 1.0f;
            Char_StartMotion(o, 0x2054, 0.0f, 0.0f);
            break;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2]++;
            FIELD(o, u8, 0xCB0) = 0;
        }
        break;
    case 4:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

void actor_action_one_states48_49_direct(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x20;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x48:
            FIELD(o, u8, 0xCE0) = 0;
            FIELD(o, u8, 0xCE1) = (u8)o->unkB99 != 0;
            or_primary_animation_track_flags_82(o);
            initialize_each_bank_track_and_store_motion_selector_candidate(o, o->motions[1], FIELD(o, s16, 0x522), 0.0f, 0.0f);
            break;
        case 0x49:
            FIELD(o, u8, 0xCE0) = 0;
            FIELD(o, u8, 0xCE1) = 10;
            or_primary_animation_track_flags_82(o);
            initialize_each_bank_track_and_store_motion_selector_candidate(o, o->motions[2], FIELD(o, s16, 0x522), 0.0f, 0.0f);
            break;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if (FIELD(o, s8, 0x1F0) == 0) {
                FIELD(o, u8, 0xFB8)++;
            }
        }
        break;
    }
}

/* Starts motion 0x1010 and holds it, ticking the animation. */
void actor_action_one_state4a_motion1010_hold(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        Char_StartMotion(o, 0x1010, 0.0f, 30.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void actor_action_one_states4b_4c_turn(DrawObjFull *o) {
    s16 motion;

    o->unk54A |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x4B:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x4C:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        motion = o->act[1] == 0x4B ? 0x1013 : 0x1014;
        Char_StartMotion(o, motion, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void actor_action_one_states53_54_55(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x53:
        break;
    case 0x54:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    case 0x55:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->unk54F = 0x23;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        if (o->unk520 != 0x1012) {
            Char_StartMotion(o, 0x1012, 0.0f, 30.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void actor_action_one_state56_align_mode0(DrawObjFull *o) {
    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1016, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

void actor_action_one_state57_align_mode3(DrawObjFull *o) {
    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        Char_StepToDoorSpot(o, 3);
        break;
    default:
        if (Char_StepToDoorSpot(o, 3)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1017, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        RETURN_TO_ACTION_ONE_IDLE(o, 16.0f);
        break;
    }
}

void actor_action_one_state58_vertical(DrawObjFull *o) {
    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        save_actor_height_in_four_slot_bookmark_candidate(o);
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1018, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        /* match: the first read at 0x170 as an integer address keeps the later read from sharing its base */
        if (o->unk38[1] + FIELD(o, f32, 0x4E8) <= *(f32 *)((s32)o + 0x170)) {
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            o->unk38[1] = FIELD(o, f32, 0x170);
            o->act[2]++;
            request_actor_surface_sound(o, 2);
        }
        break;
    case 4:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1019, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        spawn_actor_surface_height_effects_by_mode_candidate(o, 1);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

void actor_action_one_state59_motion101a(DrawObjFull *o) {
    o->unk54A |= 0x10;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unk31[1] = D_0030659C[0] ? 5 : 10;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x101A, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

void actor_action_one_state5a_halfturn(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x101B, 0.0f, 20.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000; /* match: the halfturn adds the signed immediate */
        Char_StartMotion(o, 0x101C, 0.0f, 0.0f);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

void actor_action_one_state62_class(DrawObjFull *o) {
    u8 cond = o->unkB9B;
    u16 m;

    if (o->unkBA0 & 8) {
        cond = 3;
    }
    o->unk54A |= 0x18;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x29;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        m = D_006E77B0[o->unkB9C][cond];
        if (m == 0x2050) {
            RETURN_TO_ACTION_ONE_IDLE(o, 16.0f);
        } else {
            Char_StartMotion(o, (s16)m, 0.0f, 20.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        RETURN_TO_ACTION_ONE_IDLE(o, 16.0f);
        break;
    }
}

/* A flag word change of D_0048AFB0 (row, bit, on, col) told to the others (online). */
void Net_SendFlagWord(s32 row, s32 bit, s32 on, s32 col) {
    struct {
        u8 kind;
        u8 len;
        u8 unk2[2];
        u8 row;
        u8 bit;
        u8 on;
        u8 col;
        u8 pad[0x28];
    } m;

    if (is_session_submode_1_or_2() != 0) {
        m.kind = 1;
        m.len = 8;
        m.row = row;
        m.bit = bit;
        m.on = on;
        m.col = col;
        func_001AF000(5, &m, 0, 4);
    }
}

/* A flag message from another player (online): 0 an event flag, 1 a flag word, 2 / 3 a mark
   taken or given back (the server's word on it when we're it, is_session_up), 4 several flag
   words' values, 5 invalidate_registry_owner, 6 a room entry's byte, 7 set_room_flag_channel_two_and_create_current_object_pose_task, 9 dispatch_routed_resource_operation,
   10 a player's tables. */
#ifdef NON_MATCHING /* not matching: 105 instructions differ (original: 258) */
void Net_RecvFlagMsg(u8 *m) {
    s32 i;
    u8 *b;

    if (is_session_submode_1_or_2() == 0) {
        return;
    }
    switch (m[0]) {
    case 0:
        if (m[6] != 0) {
            D_0048BBE0[*(u16 *)&m[4]] = m[2] + 1;
            EvFlag_Set(*(u16 *)&m[4]);
            return;
        }
        EvFlag_Clear(*(u16 *)&m[4]);
        break;
    case 1:
        if (m[6] != 0) {
            FlagWord_Set(m[4], m[5], m[7]);
            if (m[7] == 2) {
                refresh_current_room_object_scene_program_from_flag_channel_four(m[4], m[5]);
            }
        } else {
            FlagWord_Clear(m[4], m[5], m[7]);
        }
        break;
    case 2:
        b = m + 4;
        if (is_session_up() == 0) {
            break;
        }
        if (b[1] != 0) {
            if (D_0048AE20[b[0]] == 0xFF || D_0048AE20[b[0]] == m[2]) {
                D_0048AE20[b[0]] = m[2];
                D_0048AE50[b[0]] = *(s16 *)&b[2];
                route_claim_slot_owner_timer_update(b[0], m[2], 0, *(s16 *)&b[2]);
            } else {
                route_claim_slot_owner_timer_update(b[0], m[2], 1, *(s16 *)&b[2]);
            }
        } else if (D_0048AE20[b[0]] == m[2] && D_0048AE50[b[0]] == *(s16 *)&b[2]) {
            D_0048AE20[b[0]] = 0xFF;
            D_0048AE50[b[0]] = -1;
            route_claim_slot_owner_timer_update(b[0], 0xFF, 0, -1);
        }
        break;
    case 3:
        b = m + 4;
        if (m[6] != 0) {
            if (D_0048BF60.unk1D == b[1] && D_0048AE70[b[0]] == *(s16 *)&b[4]) {
                D_0048AE30[b[0]] = 0;
            }
        } else if (is_session_up() == 0) {
            if (D_0048BF60.unk1D == b[1] && D_0048AE70[b[0]] != *(s16 *)&b[4]) {
                request_or_release_timed_claim_slot_using_local_session_owner(b[0], 0, 0);
                break;
            }
            D_0048AE20[b[0]] = b[1];
            D_0048AE50[b[0]] = *(s16 *)&b[4];
        }
        break;
    case 4:
        for (i = 0; i < m[4]; i++) {
            decrement_room_object_counter_with_flag_gates_and_reload_scene_program_on_expiry(m[8 + i * 4], m[9 + i * 4], *(s16 *)&m[0xA + i * 4]);
        }
        break;
    case 5:
        if (is_session_up() != 0) {
            invalidate_registry_owner(m[2]);
        }
        break;
    case 6:
        D_0071A000[m[4]][0x5E] = m[5];
        break;
    case 7:
        set_room_flag_channel_two_and_create_current_object_pose_task(m[4], m[5], m[6]);
        break;
    case 9:
        dispatch_routed_resource_operation(*(u16 *)&m[4], m[6], m[7], m + 8);
        break;
    case 10:
        D_0048BE24[m[2]][m[5]] = m[4];
        D_0048BE28[m[2]][m[5]] = m[6];
        D_0048BE2C[m[2]][m[5]] = *(u16 *)&m[8];
        break;
    }
}
#endif

/* Mark i's state for us: 0 ours (online, only when its value is up to date), else 2 when
   D_0048AE30 has it, 1 when not. */
s32 classify_timed_claim_slot_against_local(s32 i) {
    if (is_idle() == 1 || is_session_submode_1_or_2() == 0) {
        if (D_0048BF60.unk1D == D_0048AE20[i]) {
            return 0;
        }
    } else {
        if (D_0048BF60.unk1D == D_0048AE20[i] && D_0048AE70[i] == D_0048AE50[i]) {
            return 0;
        }
    }
    return D_0048AE30[i] == 0 ? 1 : 2;
}
