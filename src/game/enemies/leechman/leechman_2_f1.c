/* FILE 1 ONLY | game > enemies > leechman > leechman_2_f1.c */
/* GAME.BIN: more action states: the players' played and held motions (actions 0x25, 0x30, 0x31, 0x34, 0xA0) and the
   interrupts on control loss, and the enemies' motion steps, chases, retreats and hidden waits. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
extern u8 D_00386310[];
extern EnemySet D_0071A030[];
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void func_006050D0(Thing *t);
s32 get_first_room_owner(u16 room);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(Thing *t, s32 act, s32 step);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(Thing *t, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */

/* Starts motion 0x21, then sends the actor to action 4 when the animation ends. */
void tick_motion_twenty_one(Thing *o) {
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x21, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 4, 0);
        }
        break;
    }
}

/* Starts motion 0x22, then sends the actor to action 4 when the animation ends. */
void tick_motion_twenty_two(Thing *o) {
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 4, 0);
        }
        break;
    }
}

/* Starts motion 0x1E and restores the actor's health slot, then returns it to action 1 when the animation ends. */
void restore_secondary_actor_health_slot(Thing *o) {
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x1E, 0.0f);
        D_00386310[o->set] = 0xFF;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        o->unkC2E = 0;
        D_0071A030[o->set].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 1, 0);
            o->act[2] = 0xA;
        }
        break;
    }
}

/* Starts motion 0x1D and restores the actor's health slot, then returns it to action 1 when the animation ends. */
void restore_secondary_actor_health_slot_d(Thing *o) {
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x1D, 0.0f);
        D_00386310[o->set] = 0xFF;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        o->unkC2E = 0;
        D_0071A030[o->set].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 1, 0);
            o->act[2] = 0xA;
        }
        break;
    }
}

/* Turns the actor a quarter turn and starts motion 0x21, then moves it to action 4, substate 5 when its wait runs
   out. */
void quarter_turn_into_motion_twenty_one(Thing *o) {
    s16 t;

    o->unkC94 |= 0x201;
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->rot[1] += 0x4000;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x21, 0.0f);
        func_006050D0(o);
        refresh_actor_control_and_snapshot_current_substate_candidate(o);
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 4, 5);
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 5:
        o->act[2] = 1;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x21, 0.0f);
        break;
    }
}

/* Turns the actor a quarter turn the other way and starts motion 0x22, then moves it to action 4, substate 7 when
   its wait runs out. */
void reverse_quarter_turn(Thing *o) {
    s16 t;

    o->unkC94 |= 0x201;
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->rot[1] -= 0x4000;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x22, 0.0f);
        func_006050D0(o);
        refresh_actor_control_and_snapshot_current_substate_candidate(o);
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 4, 7);
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 5:
        o->act[2] = 1;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x22, 0.0f);
        break;
    }
}

/* Keeps the actor hidden until its room's owner is this player and its record is active, then sends it to action
   5, substate 3. */
void wait_hidden_for_room_authority_slot(Thing *o) {
    o->unk54A |= 0xD;
    o->unkC82 = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        break;
    case 1:
        if (D_0048BF60.unk1D == get_first_room_owner(o->scenario)) {
            if (D_0071A030[o->set].unk2E != 0) {
                o->unkC2B = 4;
                D_0071A030[o->set].unk2A = 4;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 5, 3);
            }
        }
        break;
    }
}
