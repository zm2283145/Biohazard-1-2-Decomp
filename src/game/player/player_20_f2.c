/* FILE 2 ONLY | game > player > player_20_f2.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "actor_f2.h"

extern EnemySet D_0071A030[];
extern u8 D_24B1D0;
extern u32 D_0048FFF8[];
extern u32 D_0048FFFC[];

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorD *a, s32 motion);
void reroll_actor_step(ActorD *a);
s32 func_00630940(ActorD *a);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(ActorD *a);
void func_005D9DB0(ActorD *a, s32 motion, f32 start);
void func_005D9860(ActorD *a, s32 act, s32 step);
void func_005DA1D0(ActorD *a, s32 x, s32 y);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_spatial_actor_sound_bank12(ActorD *a, s32 bank, s32 id);
void attach_contact_descriptor_from_three_banks_to_owner_packet(ActorD *a, s32 bank, s32 x);
/* match: the original passes these callees an argument register it did not set (a third value in a2, the character
   slot in a1), so they are declared without a prototype. */
void conditionally_encode_actor_action_and_flush_changed_record_candidate();
void func_006050D0();
extern u8 D_004912BD[];
s8 func_0070F9B0(void);
s8 func_0070EFD0(ActorF2 *a);
void func_0070DE90(ActorF2 *a);
s32 get_first_room_owner(u16 id);
#ifdef NON_MATCHING
/* 1 when the roll's low three bits are not all clear, else 0. */
static inline u8 Pick_Step(u16 roll) {
    u8 step = 0;

    if (roll & 7) {
        step = 1;
    }
    return step;
}
#endif

/* Step handler: step 0 shows the enemy, sets event flag 0x43 unless it is already set, plays sound 0x34 and motion 0x19
   and attaches contact descriptor 0x4A; step 1 waits for the motion to end, then sets its set's byte 0x2A to 3, goes to
   action 5, step 2 and sets event flag 0x7A unless it is already set. */
void func_005D7F70(ActorD *a) {
    s32 slot;

    a->unk546 |= 1;
    a->unkCB0 |= 0x301;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk520 = -1;
        a->visible = 1;
        func_005DA1D0(a, 2, 1);
        if (!(D_0048FFF8[0] & 8)) {
            EvFlag_PutAsOurs(0x43, 1);
        }
        request_spatial_actor_sound_bank12(a, 0x34, 0);
        func_005D9DB0(a, 0x19, 0.0f);
        a->unk115 &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(a, 0x4A, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            a->unkC48 = 3;
            slot = a->unkBB0;
            D_0071A030[slot].unk2A = 3;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 3);
            func_005D9860(a, 5, 2);
            if (!(D_0048FFFC[0] & 0x04000000)) {
                EvFlag_PutAsOurs(0x7A, 1);
            }
        }
        break;
    }
}

/* Step handler of an enemy that comes back: step 0 shows it with motion 8, full colour and full health, clears its
   set's flags (byte 0x45) and arms a timer of 180 ticks (over D_24B1D0); step 1 counts it down, then reacts to a target
   or picks the next step and clears its set's byte 0x2A. */
void func_0062D980(ActorD *a) {
    s16 left;
    s32 slot;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 8);
        activate_actor_animation_track_banks(a);
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unkE = 0xB4 / D_24B1D0;
        a->unk540 = a->unk542;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 8);
        a->unkC4C = 0;
        slot = a->unkBB0;
        D_0071A030[slot].unk45 = 0;
        func_006050D0(a, slot);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            if (func_00630940(a) != 0) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(a);
            } else {
                reroll_actor_step(a);
            }
            a->unkC48 = 0;
            slot = a->unkBB0;
            D_0071A030[slot].unk2A = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}
#ifdef NON_MATCHING

/* Unless func_0070F9B0 reports the actor busy, remembers the actor's action and step, then (when it belongs to another room owner, is hurt or cannot continue) restarts it in action 1 with a random step.
   4 words off: the original selects the step with movn (REG-ONLY, step = 0 then a conditional move). */
void func_0070D990(ActorF2 *a) {
    u8 local;

    if (func_0070F9B0() == 0) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        local = D_004912BD[0];
        if (local != get_first_room_owner(a->unk1E2) || ((ActorAltF2 *)a)->unkD24 > 0 || func_0070EFD0(a) == 0) {
            a->act[0] = 1;
            a->act[1] = Pick_Step(random_number(1));
            a->act[2] = 0;
            a->act[3] = 0;
            func_0070DE90(a);
            a->unkC54 = 1;
        }
    }
}
#endif
