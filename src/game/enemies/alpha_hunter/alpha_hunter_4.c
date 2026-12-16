/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_4.c */
/* The alpha hunter, MA-124 (enemy type 22): the function that runs action 1, its standing step, its timers and the
   cooldowns of its attacks. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

extern u8 D_0023BF7C;               /* frames per game frame */
extern u8 *D_0023BEC0;              /* the hunter's work block */
extern void (*D_006DAE50[])(Thing *t);  /* the steps of action 1 */

void activate_actor_animation_track_banks(Thing *t);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(Thing *t);
void func_005E3AF0(Thing *t, s32 aim);
s32 AlphaHunter_TryStartAttack(Thing *t);
s16 func_00603480(void);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(void *t);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(Thing *t, s32 motion);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Action 1: looks for its target and runs the step. */
void dispatch_actor_60f710_primary_one_cached_target_and_thirteen_states_candidate(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x18);
    D_006DAE50[t->act[1]](t);
}

/* Action 1, step 2. Stands and aims its body at the target until its timer runs out, then chooses what to do next. Once
   its wait is over, AlphaHunter_TryStartAttack can start something else first. */
void tick_standing_aim(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0);
        activate_actor_animation_track_banks(t);
        func_005E3AF0(t, 0);
        break;
    case 1:
        if (*(s16 *)t->unkC != 0) {
            if (--*(s16 *)t->unkC <= 0) {
                *(s16 *)t->unkC = 0;
            }
        } else if (AlphaHunter_TryStartAttack(t)) {
            func_005E3AF0(t, 0);
            break;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_005E3AF0(t, 1);
        if (--t->unkE <= 0) {
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
        }
        break;
    }
}

/* Action 3, step 9. Goes straight back to action 1, step 3. */
void tail_actor_60f710_primary_three_secondary_nine_to_secondary_three_transition(void *t) {
    set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(t);
}

/* Action 7, step 2. Does nothing. */
void func_005E29D0(void) {
}

/* Sets the timers a step starts with: steps 0 to 4 of action 1 last a while (unkE), and the last three also wait a
   second (unkC). */
void clear_actor_60f710_timers_and_seed_primary_one_secondary_countdowns_candidate(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
            t->unkE = ((random_number(1) & 3) * 60 + 0x78) / D_0023BF7C;
            break;
        case 2:
            *(s16 *)t->unkC = 0x3C / D_0023BF7C;
            t->unkE = ((random_number(1) & 3) * 60 + 0x3C) / D_0023BF7C;
            break;
        case 3:
            *(s16 *)t->unkC = 0x3C / D_0023BF7C;
            t->unkE = 0x78 / D_0023BF7C;
            break;
        case 4:
            *(s16 *)t->unkC = 0x3C / D_0023BF7C;
            t->unkE = 0x168 / D_0023BF7C;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_2_f2.c. */
/* Looks for a wall within reach of o, yawOffset to the side of its heading. When there is one, gives its normal and the
   point hit and returns 1. */
s32 probe_along_yaw_offset(DrawObjFull *o, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    s16 yaw;

    yaw = o->unk92 + yawOffset;
    to[0] = reach * func_3400C0(yaw);
    to[2] = reach * func_340100(yaw);
    to[1] = 0;
    func_3404F0(to, to, o->unk38);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            o->unk38, to, hit, normal, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* Counts down the two cooldowns at 0x5C of the work block. */
void decrement_two_positive_actor_60f710_workspace_action_cooldowns(void) {
    u16 i;

    for (i = 0; i < 2; i++) {
        s16 *c = (s16 *)(D_0023BEC0 + i * 2 + 0x5C);

        if (*c > 0) {
            *c = *c - 1;
        }
    }
}

/* Actions 6, 8 and 9. Do nothing. */
void func_005E47F0(void) {
}
