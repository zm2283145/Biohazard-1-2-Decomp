/* FILE 2 ONLY | game > player > player_34_f2.c */
/* Player. */

#include "common.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy.h"
#include "options.h"
#include "vu0.h"
#include "item.h"
#include "ver.h"

extern EnemySet D_0071A030[];
extern u16 D_00728F40[][4];
extern u8 D_0071E018[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void func_00659EA0(ActorF2 *a, s32 motion, f32 start);
void func_0065A670(ActorF2 *a, s32 x);
void func_00658A80(ActorF2 *a);
void func_006050D0(ActorF2 *a);
void activate_actor_animation_track_banks(ActorF2 *a);
void *memset(void *p, s32 c, u32 n);
void or_primary_animation_track_flags_82(ActorF2 *a);
s32 Char_TakeMotionChange(ActorF2 *a);
void Char_SaveStart(ActorF2 *a);
s32 clear_motion_links_over_node_tree(void *node);
void func_0063FBF0(ActorF2 *a);
void func_0063FE30(ActorF2 *a);
void refresh_single_actor_active_room_transition_candidate(ActorF2 *a, s32 mode);
void func_1B85B0(ActorF2 *a, s32 x, s32 y);
s32 func_0065A7E0(ActorF2 *a);
void Char_StartMotion(ActorF2 *a, s32 id, f32 start, f32 blend);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorF2 *a, s32 action);
s32 animation_event_crosses_frame_candidate_00543460(ActorF2 *o, s32 layer, f32 frame, f32 speed);
s32 Char_StepToDoorSpot(ActorF2 *o, u8 how);
void Char_StartColorFade(ActorF2 *a, s32 a1, s32 b);
void set_actor_flag_10000_and_local_status_byte_on_authority_candidate(ActorF2 *a);
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(ActorF2 *a);
void save_actor_height_in_four_slot_bookmark_candidate(ActorF2 *a);
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 which);
void Char_StartMotionRef(ActorF2 *a, f32 start, f32 blend, void *ref);

/* The door spot and heading a player keeps at 0xC44 while walking there (ActorF2 has other members here). */
typedef struct {
    u8 padC44[0xC44];
    f32 doorPos[3]; /* 0xC44 */
    u8 padC50[0xC5C - 0xC50];
    s16 doorTurn; /* 0xC5C */
} ActorDoorF2;
extern ActorF2 *D_24AFAC;
extern f32 D_2492E0;
extern Vec3 D_00726A48;
extern u8 D_007200A0[];
void request_spatial_actor_sound_bank12(ActorF2 *a, s32 bank, s32 id);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
#include "lift_zone.h"
s32 Thing_GetTargetAngle(ActorF2 *t, ActorF2 *target);
s32 is_locally_controlled_actor(ActorF2 *a);
void func_0058E9B0(ActorF2 *a);
#define D_003137AC (*(u8 *)0x3137AC)
/* match: no prototype, the callers pass two or three of its arguments. */
void serialize_actor_state_message_candidate();
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(ActorF2 *a);
void start_actor_ce8_highbyte_increase(ActorF2 *a, s32 n, s32 value);

/* One function per variant (byte 5), copied to the stack before the call. */
typedef struct {
    s32 (*fn[3])(ActorF2 *a, ActorF2 *held);
} HeldTable;
extern HeldTable D_00720258;
extern void (*D_006F74F0[])(ActorF2 *a, s32 id, s32 angle);
extern f32 D_007201F8[];
s32 func_00346C50(const f32 *a, const f32 *b);
s32 get_first_room_owner(u16 room);
ActorF2 *Thing_GetHeldObject(ActorF2 *a);
void clear_class_zero_actor_d2c_word_candidate(ActorF2 *o);
s8 func_0065AB10(ActorF2 *a, f32 *out);
s8 func_0065AC00(ActorF2 *a);
extern u32 D_0048AD90[];
void EvFlag_PutAsOurs(s32 id, s32 on);
void initialize_each_bank_track_and_store_motion_selector_candidate(ActorF2 *a, s32 set, s32 motion, f32 start, f32 blend);
#define D_003B31D5 (*(u8 *)0x3B31D5)

/* One function per variant (byte 5), copied to the stack before the call. */
typedef struct {
    void (*fn[3])(ActorF2 *a);
} CallTable1;

/* The actor's point at 0xD84, which ActorF2 does not have as floats. */
typedef struct {
    u8 padD84[0xD84];
    f32 goal[3]; /* 0xD84 */
} ActorGoalF2;

extern u8 D_00476DD0[];
extern CallTable1 D_00720238;
s32 f2_func_00687AD0(ActorF2 *a);
s32 func_00659200();
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
s32 func_00615C30(f32 *a, f32 *b, f32 dist);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorF2 *a, f32 *pos, s16 step);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(ActorF2 *a);
s32 is_session_submode_1_or_2(void);
s32 query_session_overlay(u8 who);
void route_claim_slot_owner_timer_update(s32 slot, s32 owner, s32 a, s32 b);
extern ActorF2 *D_24B2C4;
extern s16 D_24B2D0;
extern void (*D_0074FF70[])(ActorF2 *);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(ActorF2 *a, void *p, s32 x, s32 y, f32 range);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_0070E6D0(ActorF2 *a, s32 x, s32 y);
s32 func_0070E890(ActorF2 *a, f32 speed);
void func_00701F10(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_006F7500(ActorF2 *a, s32 motion, f32 start);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
s32 func_006FEF60(ActorF2 *a, s32 x, f32 y);
s32 func_00702300(ActorF2 *a);
void func_00702220(ActorF2 *a);
void func_00708360(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_006F7030(ActorF2 *a, s32 act, s32 step);

/* match: an identity inline, so that the divisor is read first, as in the original. */
static inline s16 S16Val(s16 v) {
    return v;
}
extern s32 D_00720940[];
extern SpeedRow D_006F4DC4[];
extern void (*D_00720170[])(ActorF2 *a);
extern void (*D_007201B0[])(ActorF2 *a);
extern void (*D_00720190[])(ActorF2 *a);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(ActorF2 *a, s32 flag);
void func_006590A0(ActorF2 *a, s32 x, s32 y);
f32 read_category_resource_float_at_bba_index(ActorF2 *a);
s8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act,
                                                                                                  s32 step);
s32 test_and_apply_related_actor_interaction_admission_candidate(ActorF2 *a, void *p, u32 range, s32 n, f32 far);
void func_0057CC60(ActorF2 *a, s16 motion, f32 start, f32 blend);

/* Resets an actor's per-room state when it changes rooms: clears its flags and speed, clears its twelve motion layers,
   clears the link words at 0xCF0 to 0xCF8 and the transition flags, then enters the room the way the session mode calls
   for (func_0063FBF0 or func_0063FE30) and tells the session. */
void func_00640100(ActorF2 *a) {
    u32 i;

    if (a->active != 0) {
        a->unkBB8 &= 0xFDFFFFFF;
        a->unkD36 = 0;
        clear_motion_links_over_node_tree(*(void **)((u8 *)a->unk34 + 0x820));
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
        for (i = 0; i < 12; i++) {
            memset((u8 *)a + i * 0x20 + 0x1E4, 0, 0x20);
        }
        ((ActorFlagsF2 *)a)->unkBBC |= 0x08000000;
        ((ActorAltF2 *)a)->unkBE8 = 0;
        a->unkCF0 = -1;
        a->unkCF4 = 0;
        a->unkCF8 = 0;
        ((ActorFlagsF2 *)a)->unkBBC &= 0xFFFF3FFF;
        a->unkBB8 &= 0xF7FFE7FF;
        a->unkBB8 &= ~0x400;
        a->unk544 &= ~1;
        a->unkBA8 = 0;
        a->unk520 = 0;
        a->unk13F = 0;
        a->unkC74 = 0;
        if (a->unkAD4 == 2) {
            a->unkAD4 = 0;
        }
        if (is_idle() == 1) {
            if (a->kind == 0) {
                func_0063FBF0(a);
            } else {
                func_0063FE30(a);
            }
            if (a->unkBB4 != 0) {
                refresh_single_actor_active_room_transition_candidate(a, 0);
            }
        } else if (a->kind == D_0048BF7D[0]) {
            func_0063FBF0(a);
        } else {
            func_0063FE30(a);
        }
        route_session_op_two_zero_args(a->kind);
    }
}

/* Action handler of a player: step 0 enters state 0x1A (byte 0x54B) and falls into step 1, which starts motion 0x205D,
   blending over 6 frames unless it comes from motion 0x205C. When the motion has ended, step 3 asks
   Zone_CheckLiftFloor with 0: on 1 it plays on from step 2, otherwise it goes to action 1 step 0x34. */
void func_00641A80(ActorF2 *a) {
    a->unk546 |= 0xF;
    a->unk54F = 0;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk54B = 0x1A;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x205D, 0.0f, a->unk520 == 0x205C ? 0.0f : 6.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkBC0) > 0) {
            a->act[2] = 3;
        }
        break;
    case 3:
        switch ((u8)Zone_CheckLiftFloor(0, (DrawObjFull *)a)) {
        case 0:
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(a, a->unkBC0);
            a->act[2] = 2;
            break;
        default:
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            break;
        }
        break;
    }
}

/* The same steps as func_00641A80 with motion 0x205E, asking Zone_CheckLiftFloor with 1. */
void func_00641C10(ActorF2 *a) {
    a->unk546 |= 0xF;
    a->unk54F = 0;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk54B = 0x1A;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x205E, 0.0f, a->unk520 == 0x205C ? 0.0f : 6.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkBC0) > 0) {
            a->act[2] = 3;
        }
        break;
    case 3:
        switch ((u8)Zone_CheckLiftFloor(1, (DrawObjFull *)a)) {
        case 0:
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(a, a->unkBC0);
            a->act[2] = 2;
            break;
        default:
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            break;
        }
        break;
    }
}

/* Action handler: step 0 enters state 0xD, step 1 starts motion 0x204B and starts adding up the root motion's x, step 2
   adds each frame's move until the sum reaches 120 and starts motion 0x2024, step 3 waits for the animation and ends
   through func_0058E9B0, and step 0xFF restarts the action with motion 0x2050 (for the local player it also drops the
   stick direction kept over a camera cut). */
void func_00644680(ActorF2 *a) {
    a->unk546 |= 0xD;
    ((ActorFlagsF2 *)a)->unkBBC |= 0x40;
    a->unk32 = 0xFF;
    a->unkBB8 |= 0x800;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk54B = 0xD;
        a->unkD14 = 0;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->unkBB8 |= 0x04000000;
    case 1:
        a->act[2]++;
        a->unkBC0 = 1.0f;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x204B, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        ((DrawObjFull *)a)->unkC40[0] = a->unk4E4[0];
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, a->unkBC0);
        ((DrawObjFull *)a)->unkC40[0] += a->unk4E4[0];
        if (!(flAbs(((DrawObjFull *)a)->unkC40[0]) < 120.0f)) {
            a->act[2]++;
            or_primary_animation_track_flags_82(a);
            Char_StartMotion(a, 0x2024, 0.0f, 10.0f);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkBC0) == 1) {
            func_0058E9B0(a);
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        if (is_locally_controlled_actor(a) == 1) {
            ((DrawObjFull *)a)->unkFAA = 0;
            ((DrawObjFull *)a)->unkFA8 = 0;
        }
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Action handler for entering a door: step 0 enters state 0xB, requests the room owner when the actor has the byte at
   0xABA, remembers the door spot from the actor's members and steps toward it; later steps keep stepping, start motion
   0x2053 and run the animation (setting flag 0x10000 on the event frame), start the color fade, and step 4 either
   restarts the action (type 1) or runs the admitted cross-room action. */
void func_00645DD0(ActorF2 *a) {
    a->unk546 |= 0x1F;
    ((ActorFlagsF2 *)a)->unkBBC |= 0x10000;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0xB;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        if (a->unkABA != 0 && a->type == 0) {
            request_room_owner_by_session_mode(a->kind);
        }
        a->unkBB8 |= 0x02000000;
        ((DrawObjFull *)a)->unkC34[0] = a->unkABC[0];
        ((DrawObjFull *)a)->unkC34[2] = a->unkABC[2];
        ((DrawObjFull *)a)->unkC34[1] = a->pos[1];
        ((DrawObjFull *)a)->unkC4C = a->unkAC8;
        Char_StepToDoorSpot(a, 0);
        break;
    default:
        if (Char_StepToDoorSpot(a, 0)) {
            a->act[2] = 2;
        }
        break;
    case 2:
        a->act[2]++;
        a->unk54B = 0xB;
        a->unkBC0 = 1.0f;
        Char_StartMotion(a, 0x2053, 0.0f, a->unkBB2 == 2 ? -16.0f : -8.0f);
        break;
    case 3:
        if (animation_event_crosses_frame_candidate_00543460(a, 0, 500.0f, a->unkBC0) != 0 && a->type == 0) {
            set_actor_flag_10000_and_local_status_byte_on_authority_candidate(a);
        }
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkBC0) > 0) {
            a->act[2]++;
            Char_StartColorFade(a, 0xFF, D_00306590.unkC != 0 ? 0xF : 0x1E);
        }
        break;
    case 4:
        if (a->type == 1) {
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
        } else if (a->unkCF8 == 0) {
            execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(a);
        }
        break;
    }
}

/* Action handler: step 0 refreshes the actor's class, moves it to its saved position and starts the effect, step 1 starts motion 0x205D or 0x205E by the action step and remembers the distance at 0xACC, step 2 counts the distance down by the speed at 0x4E8 and, when spent, restarts the action 1 step 0x34 and sends the state message. */
void func_00647490(ActorF2 *a) {
    s32 motion;
    f32 left;

    a->unk546 |= 0x1F;
    ((ActorFlagsF2 *)a)->unkBBC |= 0x10000;
    a->unk32 = 0xFF;
    a->unk54F = 0;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(a);
        a->unk54B = 0x1A;
        a->unkD14 = 1;
        *(Vec3 *)a->pos = *(Vec3 *)a->unkABC;
        Char_SaveStart(a);
        start_actor_ce8_highbyte_increase(a, 0, D_003137AC != 0 ? 0xF : 0x1E);
        a->unkBC0 = 1.0f;
        a->act[2]++;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        if (a->act[1] == 0x45) {
            motion = 0x205D;
        } else {
            motion = 0x205E;
        }
        Char_StartMotion(a, (s16)motion, 0.0f, 6.0f);
        activate_actor_animation_track_banks(a);
        a->unkC58 = *(f32 *)((u8 *)a + 0xACC);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, a->unkBC0);
        left = a->unkC58 - flAbs(a->unk4E4[1]);
        a->unkC58 = left;
        if (left <= 0.0f) {
            a->unk32 = D_003137AC != 0 ? 0x1E : 0x3C;
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            serialize_actor_state_message_candidate(a, 1);
        }
        break;
    }
}

/* Action handler of a player: starts motion 0x205F (blending over 6 frames, or at once from motion 0x205C) and then
   plays it at the speed at 0xBC0. */
void func_006481F0(ActorF2 *a) {
    a->unk546 |= 0xF;
    a->unk54F = 0;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk54B = 0x1A;
        a->unkD14 = 1;
        Char_SaveStart(a);
    case 1:
        a->act[2]++;
        a->unkBC0 = 1.0f;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x205F, 0.0f, a->unk520 == 0x205C ? 0.0f : 6.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, a->unkBC0);
        break;
    }
}

/* Action handler: steps 0 and 1 pick the motion by the action's step (0x48 or 0x49, the second possibly swapped for the
   value at 0xFF2 and with a random wait of 5 to 14), set the bytes at 0xCE8 and 0xCE9 and start the motion; step 2 runs
   the animation, then either counts the byte at 0xFD4 up or counts the wait down and returns to step 1. */
void func_0064B9D0(ActorF2 *a) {
    s32 motion;

    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x20;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->act[2]++;
    case 1:
        a->act[2]++;
        motion = a->unkFF0;
        switch (a->act[1]) {
        case 0x48:
            a->unkCE8 = 0;
            a->unkCE9 = a->unkBB1 != 0;
            or_primary_animation_track_flags_82(a);
            initialize_each_bank_track_and_store_motion_selector_candidate(a, a->unk518, motion, 0.0f, 0.0f);
            break;
        case 0x49:
            if (a->unkFF2 != 0) {
                motion = (s16)(a->unk1F2 == motion ? a->unkFF2 : motion);
                a->unk12 = random_number(1) % 10 + 5;
            }
            a->unkCE8 = 0;
            a->unkCE9 = 0xA;
            or_primary_animation_track_flags_82(a);
            initialize_each_bank_track_and_store_motion_selector_candidate(a, (s32)a->unk51C, motion, 0.0f, 0.0f);
            break;
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            if (a->unk1F0 == 0) {
                a->unkFD4++;
            } else if (a->act[1] == 0x49 && a->unkFF2 != 0) {
                if (a->unk12 != 0) {
                    a->unk12--;
                } else {
                    a->act[2] = 1;
                }
            }
        }
        break;
    }
}

/* Action handler of a player going to a door: step 0 keeps the spot at 0xABC and the heading at 0xAC8 and starts
   walking there, and steps go on until the player has arrived. Then motion 0x1016 plays and action 1 step 0x4A
   follows. */
void func_0064C1B0(ActorF2 *a) {
    a->unk546 |= 0x17;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x21;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
        ((ActorDoorF2 *)a)->doorPos[0] = a->unkABC[0];
        ((ActorDoorF2 *)a)->doorPos[2] = a->unkABC[2];
        ((ActorDoorF2 *)a)->doorPos[1] = a->pos[1];
        ((ActorDoorF2 *)a)->doorTurn = a->unkAC8;
        Char_StepToDoorSpot(a, 0);
        break;
    default:
        if (Char_StepToDoorSpot(a, 0)) {
            a->act[2] = 1;
        }
        break;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x1016, 0.0f, a->unkBB2 == 2 ? -16.0f : -8.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2]++;
        }
        break;
    case 3:
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        break;
    }
}

/* Action handler for leaving a door: on a motion change it restarts the action 1 step 0x4A; otherwise step 0 remembers
   the door spot from the actor's members and steps toward it, later steps keep stepping, then start motion 0x1017 and
   wait for it, and step 0xFF restarts the action with motion 0x2050. */
void func_0064C340(ActorF2 *a) {
    a->unk546 |= 0x17;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a)) {
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x21;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
        ((DrawObjFull *)a)->unkC34[0] = a->unkABC[0];
        ((DrawObjFull *)a)->unkC34[2] = a->unkABC[2];
        ((DrawObjFull *)a)->unkC34[1] = a->pos[1];
        ((DrawObjFull *)a)->unkC4C = a->unkAC8;
        Char_StepToDoorSpot(a, 3);
        break;
    default:
        if (Char_StepToDoorSpot(a, 3)) {
            a->act[2] = 1;
        }
        break;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x1017, 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, a->unkBC0)) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 16.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Action handler for a door jump: step 0 remembers the door spot and steps toward it; later steps start motion 0x1018,
   wait for it, fall until the actor reaches the floor, start motion 0x1019 with the surface effects and wait again
   before restarting the actor at action 1 step 0x4A. */
void func_0064C4F0(ActorF2 *a) {
    a->unk546 |= 0x17;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x21;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
        ((DrawObjFull *)a)->unkC34[0] = a->unkABC[0];
        ((DrawObjFull *)a)->unkC34[2] = a->unkABC[2];
        ((DrawObjFull *)a)->unkC34[1] = a->pos[1];
        ((DrawObjFull *)a)->unkC4C = a->unkAC8;
        Char_StepToDoorSpot(a, 0);
        break;
    default:
        if (Char_StepToDoorSpot(a, 0)) {
            a->act[2] = 1;
        }
        break;
    case 1:
        a->act[2]++;
        save_actor_height_in_four_slot_bookmark_candidate(a);
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x1018, 0.0f, a->unkBB2 == 2 ? -16.0f : -8.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkBC0) == 1) {
            a->act[2]++;
        }
        break;
    case 3:
        if (a->pos[1] + a->unk4E4[1] <= a->unk170) {
            a->unk4E4[0] = 0.0f;
            a->unk4E4[1] = 0.0f;
            a->unk4E4[2] = 0.0f;
            a->pos[1] = a->unk170;
            a->act[2]++;
            func_1B85B0(a, 2, 0);
        }
        break;
    case 4:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x1019, 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        Eff_SpawnWaterSplash((DrawObjFull *)a, 1);
        break;
    case 5:
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkBC0) == 1) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        break;
    }
}

/* Action handler: picks the motion from the table D_00728F40 by the byte at 0xBB3 and the actor's condition (column 3
   while flag 8 is set), starts it and waits for the animation; the motion 0x2050 or the end of the animation restarts
   the action at step 1. */
void func_0064CA50(ActorF2 *a) {
    u8 row;
    u16 motion;

    row = a->unkBB2;
    if (a->unkBB8 & 8) {
        row = 3;
    }
    a->unk546 |= 0x18;
    a->unkBB8 |= 0x8000;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x29;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        motion = D_00728F40[a->unkBB3][row];
        if (motion == 0x2050) {
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 16.0f);
            activate_actor_animation_track_banks(a);
        } else {
            Char_StartMotion(a, (s16)motion, 0.0f, 20.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f)) {
            a->act[2]++;
        }
        break;
    case 3:
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 16.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Action handler: step 0 enters state 0x80 and clears the speed vector, step 1 starts the motion reference D_0071E018;
   step 2 jumps to step 3 (motion 0x307B) when the flag at 0x116 is set and restarts the action when the animation ends;
   step 4 does the same after motion 0x307B. */
void func_00651290(ActorF2 *a) {
    if (Char_TakeMotionChange(a)) {
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x80;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->unkD36 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
        a->unkBE0 = 0;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 10.0f, D_0071E018);
        break;
    case 2:
        if (a->unk116 != 0) {
            a->unk116 = 0;
            a->unk115 |= 1;
            a->act[2] = 3;
        }
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 3:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x307B, 0.0f, 10.0f);
        break;
    case 4:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    }
}

/* Start of an actor that belongs to an enemy of kind 0x40: builds its matrix, hides it, sets its defaults and takes the
   first active enemy of that kind as its target. Without one, or when that enemy's set has flag 1, it goes straight to
   action 3. */
void func_006537A0(ActorF2 *a) {
    ActorF2 *node;
    ActorF2 *found;

    node = D_24AFAC;
    a->act[0]++;
    found = NULL;
    func_00340310(a->rot[0], a->rot[1], a->rot[2], (Mat44 *)a->unk50);
    a->unkCB0 |= 0x309;
    a->visible = 0;
    a->unk54F = 1;
    a->unk1A8 = (s32)D_007200A0;
    a->unkF0 = 1.0f;
    a->unkC9C = 0;
    a->unk520 = -1;
    a->unkCE4 = 0xFF;
    a->unkCE7 = 0xFF;
    a->unkCE6 = 0xC0;
    a->unkCE5 = 0xC0;
    for (; node != NULL; node = node->next) {
        if (node->active != 0 && node->kind == 0x40) {
            found = node;
            break;
        }
    }
    a->target = found;
    if (found == NULL) {
        a->act[0] = 3;
        a->act[3] = 0;
        a->act[2] = 0;
        a->act[1] = 0;
        return;
    }
    a->unk550 = found->unk550;
    a->unk33 = found->unk33;
    if (D_0071A030[found->unkBB0].unk45 & 1) {
        a->act[0] = 3;
        a->act[3] = 0;
        a->act[2] = 0;
        a->act[1] = 0;
    }
}

/* Moves the actor by its speed at 0x4E4, turned by its rotation, with only the height kept and scaled by 0xC58, times
   the factor at 0xF0. */
void func_00653E70(ActorF2 *a) {
    f32 move[3];
    Mat44 rot;
    Mat44 scale;

    flmatInit((f32 *)&rot);
    func_00340310(a->rot[0], a->rot[1], a->rot[2], &rot);
    flmatMakeScale((f32 *)&scale, 0.0f, a->unkC58, 0.0f);
    flmatMul33_2((f32 *)&rot, (f32 *)&scale);
    flvecApplyMat33(move, a->unk4E4, (f32 *)&rot);
    move[0] *= a->unkF0;
    move[1] *= a->unkF0;
    move[2] *= a->unkF0;
    a->pos[0] += move[0];
    a->pos[1] += move[1];
    a->pos[2] += move[2];
}

/* Counts the visible enemies of kind 0x3F that are in action 2, for an actor whose variant byte at 5 is 2; 0 for any
   other. */
s8 func_00654140(ActorF2 *a) {
    ActorF2 *node;
    s8 count;

    count = 0;
    node = D_24AFAC;
    switch (a->unk5) {
    case 2:
        while (node != NULL) {
            if (node->active != 0 && node->kind == 0x3F && node->visible == 1 && node->act[0] == 2) {
                count++;
            }
            node = node->next;
        }
        break;
    }
    return count;
}

/* Action handler that slides the actor to a saved place: step 0 divides the move at 0xCC8 and the turn by 10 frames and
   starts motion 2; step 1 applies them each frame and then puts back the saved position, heading, action and timers. */
void func_006562A0(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 10;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        func_00659EA0(a, 2, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* State dispatcher: on the first step it shows the enemy at its type's size and sets its collision mask and its value
   from D_00720940; every frame it runs the handler for its step from D_00720170. */
void func_00656420(ActorF2 *a) {
    f32 size;

    if (a->act[2] == 0) {
        a->visible = 1;
        a->unk54F = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2) {
            if (((ActorAltF2 *)a)->unkBBB >= a->unkBC4 + 1) {
                func_0065A670(a, 1);
            } else {
                func_0065A670(a, 0);
            }
            size = read_category_resource_float_at_bba_index(a);
            a->unkB4 = a->unkB8 = a->unkBC = size;
        }
        if (is_idle() == 1 && a->unk5 != 2) {
            a->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(a);
        }
        if (a->unk5 == 0) {
            a->unk1A8 = D_00720940[a->unk5];
        }
    }
    D_00720170[a->act[1]](a);
}

/* The same state dispatcher for the state with the handlers at D_00720190; every frame it also raises flag 0x10 of the
   enemy's set and sets byte 0x32 to 0xFF once its health is gone. */
void func_00656FE0(ActorF2 *a) {
    f32 size;

    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    D_0071A030[a->unkBB0].unk45 |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unk54F = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2) {
            if (((ActorAltF2 *)a)->unkBBB >= a->unkBC4 + 1) {
                func_0065A670(a, 1);
            } else {
                func_0065A670(a, 0);
            }
            size = read_category_resource_float_at_bba_index(a);
            a->unkB4 = a->unkB8 = a->unkBC = size;
        }
        if (is_idle() == 1 && a->unk5 != 2) {
            a->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(a);
        }
        if (a->unk5 == 0) {
            a->unk1A8 = D_00720940[a->unk5];
        }
    }
    D_00720190[a->act[1]](a);
}

/* The same state dispatcher for the state with the handlers at D_007201B0; it sets byte 0x32 to 0xFF once the health is
   gone and only sizes the enemy in steps 0 to 3. */
void func_00657680(ActorF2 *a) {
    f32 size;

    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unk54F = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2 && a->act[1] < 4) {
            if (((ActorAltF2 *)a)->unkBBB >= a->unkBC4 + 1) {
                func_0065A670(a, 1);
            } else {
                func_0065A670(a, 0);
            }
            size = read_category_resource_float_at_bba_index(a);
            a->unkB4 = a->unkB8 = a->unkBC = size;
        }
        if (is_idle() == 1 && a->unk5 != 2) {
            a->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(a);
        }
        if (a->unk5 == 0) {
            a->unk1A8 = D_00720940[a->unk5];
        }
    }
    D_007201B0[a->act[1]](a);
}

/* Action handler of a dead enemy: step 0 clears its health and starts motion 0x13, turning it round when it came from
   motion 0x18; step 1 starts motion 0x14 (variant 0) or 0x15 when the timer has counted enough passes; step 2 plays
   that out and goes to state 4 step 3. */
void func_00657A80(ActorF2 *a) {
    s16 left;

    a->unk32 = 0xFF;
    a->unkCB0 |= 0x301;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk540 = 0;
        if (a->unk520 == 0x18) {
            a->rot[1] += -0x8000;
        }
        func_00659EA0(a, 0x13, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
            left = a->unkE - 1;
            a->unkE = left;
            if (left < 0) {
                a->act[2]++;
                if (a->unk5 == 0) {
                    func_00659EA0(a, 0x14, 0.0f);
                    return;
                }
                func_00659EA0(a, 0x15, 0.0f);
                return;
            }
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_006590A0(a, 4, 3);
        }
        break;
    }
}

/* Action handler: step 0 clears the actor's health, marks its enemy set and, in room 0xA variant 0x20, puts the actor
   at its fixed spot and raises event flag 0x2E if we own the room; step 1 waits for the animation and raises event
   flag 0x2F if we own the room; step 2 runs the animation; step 5 repeats the placement and starts motion 0x16 at
   frame 350. */
void func_00657D70(ActorF2 *a) {
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x301;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk540 = 0;
        a->unk54F = 0;
        D_0071A030[a->unkBB0].unk45 = 1;
        if (D_00306590.scenario == 0xA && D_00306590.unk1C == 0x20) {
            if (D_0048BF7D[0] == get_first_room_owner(((ActorFlagsF2 *)a)->unk1E2)) {
                if (!(D_0048AD90[1] & 0x4000)) {
                    EvFlag_PutAsOurs(0x2E, 1);
                }
            }
            a->pos[0] = 0x2D82;
            a->pos[1] = -0xA8C;
            a->pos[2] = 0x866;
            *(Vec3 *)a->prevPos = *(Vec3 *)a->pos;
            a->rot[1] = -0x4000;
        }
        func_00659EA0(a, 0x16, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            if (D_0048BF7D[0] == get_first_room_owner(((ActorFlagsF2 *)a)->unk1E2) && !(D_0048AD90[1] & 0x8000)) {
                EvFlag_PutAsOurs(0x2F, 1);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 5:
        a->act[2] = 1;
        if (D_00306590.scenario == 0xA) {
            if (D_00306590.unk1C == 0x20) {
                a->pos[0] = 0x2D82;
                a->pos[1] = -0xA8C;
                a->pos[2] = 0x866;
                *(Vec3 *)a->prevPos = *(Vec3 *)a->pos;
                a->rot[1] = -0x4000;
            }
        }
        func_00659EA0(a, 0x16, 350.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Action handler: step 0 shows the actor, restores its full health, sends the action record and, when func_0065A7E0
   accepts, starts motion 0xA, otherwise it skips to step 0xFF; step 1 waits for the animation, drops the actor 150
   units (times its scale) and starts motion 2; step 2 starts motion 0xB when the actor has fallen to within 116 units
   (times its scale) of the floor; step 3 sends the record and hands over to func_00658A80; every call copies the
   position into the matrix. */
void func_006582F0(ActorF2 *a) {

    a->unk546 |= 5;
    a->unkCB0 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        a->unk540 = a->unk542;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 8);
        func_0065A670(a, 0);
        ((ActorAltF2 *)a)->unkBBB = 0;
        if ((s8)func_0065A7E0(a) != 0) {
            func_00659EA0(a, 0xA, 0.0f);
            a->unkC48 = 0;
            D_0071A030[a->unkBB0].unk2A = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
        } else {
            a->act[2] = 0xFF;
        }
        D_0071A030[a->unkBB0].unk45 = 0;
        func_006050D0(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            a->pos[1] += -150.0f * a->unkBC;
            func_00659EA0(a, 2, 10.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 2:
        if (a->pos[1] < a->unk170 + 116.0f * a->unkBC) {
            a->act[2]++;
            func_00659EA0(a, 0xB, 0.0f);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkC48 = 0;
            D_0071A030[a->unkBB0].unk2A = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
            func_00658A80(a);
        }
        break;
    }
    a->unk50[12] = a->pos[0];
    a->unk50[13] = a->pos[1];
    a->unk50[14] = a->pos[2];
}

/* Picks the enemy's next action: remembers the current action and step, clears the phases, runs the chooser for its
   variant (byte 5) and arms its timers. */
void func_00658A80(ActorF2 *a) {
    CallTable1 table;

    table = D_00720238;
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[2] = 0;
    a->act[3] = 0;
    table.fn[a->unk5](a);
    func_00659200(a);
    a->unkC54 = 1;
}

/* Picks the enemy's next state: 1 step 0xD while it is more than 50 short of the x limit 11488, 2 step 5 when the
   player passes the interaction test, 2 step 6 when the timer at 0xD26 is spent and the target is closer than the
   distance at 0xBD8, and otherwise what func_0065AC00 picks or 1 step 3. An enemy that is not ours to run takes 1 step
   3 instead of state 2. */
void func_00658F80(ActorF2 *a, void *p) {
    if (!((f32)0x2CE0 - a->pos[0] <= 50.0f)) {
        a->act[0] = 1;
        a->act[1] = 0xD;
    } else if (test_and_apply_related_actor_interaction_admission_candidate(a, p, 0x3FFC, 0x11, a->unkBD4) != 0) {
        a->act[0] = 2;
        a->act[1] = 5;
    } else if (((ActorAltF2 *)a)->unkD26 <= 0 && a->unkBEC < a->unkBD8) {
        a->act[0] = 2;
        a->act[1] = 6;
    } else if (func_0065AC00(a) == 0) {
        a->act[0] = 1;
        a->act[1] = 3;
    }
    if (D_0048BF7D[0] != get_first_room_owner(a->unk1E2) && a->act[0] == 2) {
        a->act[0] = 1;
        a->act[1] = 3;
    }
}

/* Starts the answer to a hit: remembers the player the enemy holds, passes a pending 1 at 0xB36 on to that player as 6,
   works out which side the player is on, runs the hit kind's handler (byte 0x141) and returns what the handler for its
   variant (byte 5) returns. */
u8 func_006594C0(ActorF2 *a) {
    HeldTable table;
    ActorF2 *held;
    s32 angle;

    table = D_00720258;
    held = Thing_GetHeldObject(a);
    a->unk11C = (s32)held;
    if (a->unkB36 == 1) {
        a->unkB36 = 0;
        held->unkB36 = 6;
    }
    angle = (s16)func_00346C50(a->pos, held->pos);
    a->unkB37 = (u32)(u16)((u16)(angle - a->rot[1]) + 0x4000) >> 15;
    D_006F74F0[a->unk141](a, 0x12, angle);
    if (a->unk138 > 0) {
        clear_class_zero_actor_d2c_word_candidate(held);
    }
    return table.fn[a->unk5](a, held);
}

/* Starts the given motion on the actor with the given start frame and a blend picked by the motion it comes from and
   goes to (20 into or out of 0x1F or from 0x19, none out of 0x18, 0xA or 0xB, otherwise 10 for motions 6 to 9 and 0x1C
   or when its first state byte is 1); when the motion is already playing it just plays the animation. */
void func_00659EA0(ActorF2 *a, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 current = a->unk520;

    if (current != motion) {
        if (current == 0x1F || motion == 0x1F || current == 0x19) {
            blend = 20.0f;
        } else if (current == 0x18 || current == 0xA || current == 0xB) {
            blend = 0.0f;
        } else if (motion >= 6 && motion < 0xA) {
            or_primary_animation_track_flags_82(a);
            blend = 10.0f;
        } else if (motion == 0x1C) {
            or_primary_animation_track_flags_82(a);
            blend = 10.0f;
        } else if (a->act[0] == 1) {
            blend = 10.0f;
        }
        func_0057CC60(a, (s16)motion, start, blend);
        return;
    }
    tick_actor_animation_tracks_candidate(a, 1.0f);
}

/* Finds which of the three z positions in D_007201F8 is nearest to the actor, within 1000. When there is one and `out`
   is given, fills it with (11488, -2700, that z). Returns its number, or -1. */
s8 func_0065AB10(ActorF2 *a, f32 *out) {
    s8 best;
    f32 bestDist;
    f32 dist;
    s32 i;

    best = -1;
    bestDist = 1000.0f;
    for (i = 0; i < 3; i++) {
        dist = flAbs(a->pos[2] - D_007201F8[i]);
        if (dist < bestDist) {
            bestDist = dist;
            best = i;
        }
    }
    if (best >= 0 && out != NULL) {
        out[0] = 0x2CE0;
        out[1] = -0xA8C;
        out[2] = D_007201F8[best];
    }
    return best;
}

/* When the room is ours to run and the timer at 0xD28 is spent, notes which of the three z positions the enemy is
   nearest to and picks action 1 step 0xB or 0xC with a variant for the way to go from there. Returns 1 when it did,
   otherwise 0. */
s8 func_0065AC00(ActorF2 *a) {
    ActorAltF2 *alt = (ActorAltF2 *)a;

    if (D_0048BF7D[0] == get_first_room_owner(a->unk1E2)) {
        if (alt->unkD28 <= 0) {
            alt->unkBBB = func_0065AB10(a, NULL);
            a->act[0] = 1;
            switch (alt->unkBBB) {
            case 0:
                a->act[1] = 0xC;
                a->act[3] = 1;
                break;
            case 1:
                if (random_number(1) & 1) {
                    a->act[1] = 0xB;
                    a->act[3] = 0;
                } else {
                    a->act[1] = 0xC;
                    a->act[3] = 2;
                }
                break;
            case 2:
                a->act[1] = 0xB;
                a->act[3] = 1;
                break;
            }
            return 1;
        }
    }
    return 0;
}

/* Hides the actor, unless its variant byte at 5 is 2: while Options.scenario is 0x15 to 0x17 and the event flag
   numbered like the current room is set, and in room 0x20 while Options.scenario is 0xA and the byte at 0x3B31D5 is
   3. */
void f2_func_0065B4E0(ActorF2 *a) {
    u16 scenario;
    u16 id;
    u32 word;

    if (a->unk5 != 2) {
        scenario = D_00306590.scenario;
        if (scenario >= 0x15 && scenario < 0x18) {
            id = D_00306590.unk1C;
            word = D_0048AD90[id >> 5];
            if (word & (1 << (id & 0x1F))) {
                a->visible = 0;
            }
        } else if (scenario == 0xA && D_00306590.unk1C == 0x20 && D_003B31D5 == 3) {
            a->visible = 0;
        }
    }
}

/* Plays a sound once the actor's motion crosses `frame`: the base number plus 16 times the actor's variant (byte 5),
   plus a random offset below `count` when that is 2 or more. */
void func_0065C9F0(s32 frame, ActorF2 *a, s32 base, s32 count, f32 speed) {
    s32 sound;

    if (animation_event_crosses_frame_candidate_00543460(a, 0, (f32)frame, speed) != 0) {
        sound = base + a->unk5 * 0x10;
        if (count > 1) {
            sound += random_number(1) % count;
        }
        request_spatial_actor_sound_bank12(a, sound, 0);
    }
}

/* Frees the claim slots whose owner is gone: offline a character that is out of the game, online one that has left the
   session. The slot's owner becomes 0xFF, its timer -1, and the others are told. */
void func_0065FA00(void) {
    s32 i;
    u8 *claim;
    u8 *slot;

    if (is_session_submode_1_or_2() != 0 && is_session_up() != 0) {
        if (is_idle() == 1) {
            for (i = 0; i < 16; i++) {
                claim = (u8 *)&D_0048AC10 + i;
                slot = claim + 0x210;
                if (claim[0x210] != 0xFF && Char_IsOutOfGame((ActorF2 *)(D_00476DD0 + claim[0x210] * 0x1100), 0) != 0) {
                    *slot = 0xFF;
                    *(s16 *)((u8 *)&D_0048AC10 + i * 2 + 0x240) = -1;
                    route_claim_slot_owner_timer_update(i, 0xFF, 0, -1);
                }
            }
            return;
        }
        for (i = 0; i < 16; i++) {
            claim = (u8 *)&D_0048AC10 + i;
            slot = claim + 0x210;
            if (claim[0x210] != 0xFF && query_session_overlay(claim[0x210]) == 0) {
                *slot = 0xFF;
                *(s16 *)((u8 *)&D_0048AC10 + i * 2 + 0x240) = -1;
                route_claim_slot_owner_timer_update(i, 0xFF, 0, -1);
            }
        }
    }
}

/* Walks the actor toward the point at 0xD84 and picks its next action when it is within 50 of it. */
void func_00677C70(ActorF2 *a) {
    *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorGoalF2 *)a)->goal;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
    if (f2_func_00687AD0(a) == 0 && func_00615C30(a->unkC60, a->pos, 50.0f) != 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
    }
}

/* Step of a slow chase: plays its motion, keeps its goal and turns toward it at a quarter of the turn limit. Once the
   timer at 0xC is spent f2_func_00687AD0 may take over. It goes to state 1 step 0 when flag 0x800 at 0xCB0 is gone and
   picks the next action when the timer at 0xE runs out. */
void func_00678A10(ActorF2 *a) {
    s16 left;

    tick_actor_animation_tracks_candidate(a, D_006F4DC4[((ActorAltF2 *)a)->unkBB9].speed);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6 / 4);
    if (a->unkC <= 0) {
        if (f2_func_00687AD0(a) != 0) {
            return;
        }
    } else {
        left = a->unkC - 1;
        a->unkC = left;
        if (left <= 0) {
            a->unkC = 0;
        }
    }
    if (!(a->unkCB0 & 0x800)) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0);
        return;
    }
    left = a->unkE - 1;
    a->unkE = left;
    if (left <= 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
    }
}

/* The same steps as func_006562A0 over 20 frames, starting motion 3 when byte 0xCE2 says the place is far and motion 2
   when it is near. */
void func_00679230(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        if (a->unkCE2 != 0) {
            func_00678E60(a, 3, 0);
            activate_actor_animation_track_banks(a);
        } else {
            func_00678E60(a, 2, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* The same grab step as f2_func_0067A010, for the grab that func_00679520 (f_chase2.c) starts. */
void func_00679730(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726A48;
    flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] = target->pos[0] + off.x;
    a->pos[2] = target->pos[2] + off.z;
    if (a->unkB36 == 5) {
        a->act[0] = 3;
        a->act[1] = 5;
        a->act[2] = 0;
        a->act[3] = 0;
        a->unk10 = 0x8A;
        a->unkE = 0;
    } else if (a->unkB36 == 3) {
        a->act[2]++;
        func_00678E60(a, 0x28, 0);
        a->rot[1] = a->rot[1] + (s16)Thing_GetTargetAngle(a, target);
    } else if (a->unkB36 == 4 || a->unkB36 == 6) {
        a->act[2] = 6;
        func_00678E60(a, 0x20, 0);
    } else if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            a->act[2] = 6;
            func_00678E60(a, 0x20, 0);
            target->unkB36 = 0x63;
        } else {
            if (a->unkE & 1) {
                func_00678E60(a, 0x1E, 0);
            } else {
                func_00678E60(a, 0x1F, 0);
            }
            activate_actor_animation_track_banks(a);
        }
    }
}

/* The same steps as func_006562A0 over 20 frames, starting motion 7 through func_006F7500. */
void func_006F4B70(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        func_006F7500(a, 7, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Action handler of a fall: plays motions 0x11, 0x14 and 0x17 in turn and then goes to action 4, step 1 when its set's
   byte 0x44 is 1 and step 0 otherwise. */
void func_006F6060(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_006F7500(a, 0x11, 0.0f);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_006F7500(a, 0x14, 0.0f);
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_006F7500(a, 0x17, 0.0f);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (D_0071A030[a->unkBB0].unk43[1] == 1) {
                func_006F7030(a, 4, 1);
            } else {
                func_006F7030(a, 4, 0);
            }
        }
        break;
    }
}

/* Runs the handler for the actor's current step, unless byte 0xD6B is 0 and it can pick a target: then func_00702300
   may start the next action when func_006FEF60 accepts the target within 150, and func_00702220 starts it when not. */
void func_006FF070(ActorF2 *a) {
    if (a->unkD6B == 0 && Thing_PickTarget(a, 0xFA) != 0) {
        if (func_006FEF60(a, 0x8000, 150.0f) != 0) {
            if (func_00702300(a) != 0) {
                return;
            }
        } else {
            func_00702220(a);
            return;
        }
    }
    D_0074FF70[a->act[1]](a);
}

/* Looks behind the actor: takes the position of the player at D_24B2C4 as its goal (0xC60) and returns the number of
   the first of the four players that the actor, turned round for the test, notices within 500 units; -1 when there is
   none. */
s8 func_007024A0(ActorF2 *a) {
    u8 *p = D_00476DD0;

    a->rot[1] ^= -0x8000;
    *(Vec3 *)a->unkC60 = *(Vec3 *)D_24B2C4->pos;
    for (D_24B2D0 = 0; D_24B2D0 < 4; D_24B2D0++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(a, p, 0x1554, 0xE, 500.0f)) {
            a->rot[1] ^= -0x8000;
            return D_24B2D0;
        }
        p += 0x1100;
    }
    a->rot[1] ^= -0x8000;
    return -1;
}

/* The same steps as func_006562A0, starting motion 5 through func_00701F10. */
void func_007027C0(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 10;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        func_00701F10(a, 5, 0, 0.0f, 10.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* The same steps as func_006562A0, starting motion 4 or 3 by byte 0xCE2 unless motion 0x6E or 0x6F already plays. */
void func_00708DA0(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 10;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        switch (a->unk1F2) {
        case 0x6E:
        case 0x6F:
            tick_actor_animation_tracks_candidate(a, 1.0f);
            break;
        default:
            if (a->unkCE2 != 0) {
                func_00708360(a, 4, 0, 0.0f, 10.0f);
            } else {
                func_00708360(a, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* The same steps as func_006562A0 over 20 frames, with the motion routines func_0070E6D0 and func_0070E890. */
void func_0070C5C0(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        func_0070E6D0(a, 0, 0);
        break;
    case 1:
        func_0070E890(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}
