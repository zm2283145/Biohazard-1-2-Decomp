/* FILE 2 ONLY | game > enemies > dog > dog_8_f2.c */
/* Cerberus, the zombie dog (type 2). */

#include "common.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"

/* Four angles, copied at once. */
typedef struct {
    s16 v[4];
} Rot4;

/* The dog's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0xCF0 - 0xCC];
    u8 slots[0x10];          /* 0xCF0 */
} Dog;

extern void (*D_006DA8A0[])(Thing *t); /* its actions */
extern void (*D_0071C590[])(Thing *t); /* the steps of action 1 */
extern u8 D_006DA968[];

void accumulate_root_translation(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void decrement_actor_c2e_timer(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void func_00577870(Thing *t, void *defs, void *slots);
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
s32 func_005D8920(Thing *t);
void func_005D9380(Thing *t);
void func_005DE500(Thing *t);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void *memset(void *p, s32 c, u32 n);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(Thing *t);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
s32 Thing_PickTarget(Thing *t, s32 a);
void Thing_UpdateTargetRelation(Thing *t, void *target);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);

/* Runs the dog for one frame: remembers where it was, answers a hit, runs its action, moves it by its motion and tells
   the other players when its action changed. */
void tick_enemy_with_animated_move(Thing *t) {
    Dog *dog = (Dog *)t;
    s32 result;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC38 = t->unkC26;
    t->unkC94 &= ~0x2100;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->unk13F != 0) {
        result = func_005D8920(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC29 = t->unkBA3;
    D_006DA8A0[t->act[0]](t);
    if (t->unkC82 == 0) {
        accumulate_root_translation(t);
    } else {
        memset(dog->vel, 0, sizeof(dog->vel));
    }
    func_005D9380(t);
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006DA968, dog->slots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* Action 1. Looks at the players and the enemies, picks a target in steps 3 to 7, shows the dog on the first frame of a
   step and runs the step. */
void func_005DAF80(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x11);
    if (t->act[1] >= 3 && t->act[1] <= 7) {
        Thing_PickTarget(t, 250);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->unk1A8 = *(void **)0x249CB0;
    }
    D_0071C590[t->act[1]](t);
    if (t->act[1] >= 0 && t->act[1] < 3) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC37);
    }
}

/* Action 3, step 2. Plays motion 0x1B, then picks what follows with func_005DE500. */
void func_005DCC90(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x1B, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005DE500(t);
        }
        break;
    }
}

/* Action 3, step 3. Plays motion 0x1C, then goes to action 4. */
void func_005DCD10(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x1C, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
        }
        break;
    }
}

/* Picks the next action with its target within 200; from further away goes to action 1, step 2. */
void func_005DE040(Thing *t) {
    if (t->unkBD4 < 200.0f) {
        choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
    } else {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[0] = 1;
        t->act[1] = 2;
        t->act[2] = 0;
        t->act[3] = 0;
        clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(t);
        t->unkC36 = 1;
    }
}

/* Starts the motion of a dog that has just been set up: lying down (motion 0x24 from frame 102) in action 4, else
   motion act[3]. */
void initialize_actor_primary_four_motion_or_current_action_variant_candidate(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0x24, 102.0f, 0.0f);
    } else {
        func_0057CC60(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}
