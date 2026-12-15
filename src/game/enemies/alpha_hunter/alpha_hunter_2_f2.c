/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_2_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): File 2's own versions of its steps and of what they share. The steps of
   action 1 are in D_0071CEB0, those of action 4 in jtbl_0071CF50. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "actor_f2.h"
#include "job.h"
#include "rwork.h"
#include "gamecond.h"
#include "sce.h"

extern void (*D_0071CEB0[])(Thing *t);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(Thing *t, s32 motion);
void activate_actor_animation_track_banks(Thing *t);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
void tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(Thing *t);
s16 func_00603480(void);
s32 Thing_PickTarget(Thing *t, s32 a);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);

extern u8 D_0023BF7C;

void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
void select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(Thing *t);
void turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(Thing *t, f32 *to, s32 limit);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
s16 func_00603420(s32 a);
s16 S16_ClampAbs(s16 v, s16 limit);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, s32 act, s32 step);
s16 func_00346C50(const f32 *from, const f32 *to);
void save_actor_60f710_state_transition_and_select_event_code_candidate(Thing *t, s32 act, s32 step);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(Thing *t);
extern void (*jtbl_0071CF50[])(ActorD *a);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(Thing *o, s32 motion);
void func_00615C90(Thing *t);

extern EnemySet D_0071A030[];
extern s16 D_0071CFD0[];

/* Two turns the hunter's work block (D_24B10C) holds: three angles and the model node they turn. */
typedef struct AngleBlock {
    s16 angle[3]; /* 0x00 */
    u8 pad6[0x11 - 6];
    u8 node; /* 0x11 */
} AngleBlock;

typedef struct AngleBlocks {
    u8 pad0[0x60];
    AngleBlock blk[2]; /* 0x60 */
} AngleBlocks;
extern AngleBlocks *D_24B10C;
void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(ActorD *a, u8 node, s16 *angle);

s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void func_005F0DD0(Thing *t);

void func_0057CB50(Thing *t, s16 motion, f32 start, f32 blend);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate(void *t, s8 a);

/* Action 1: looks for its target and runs the step. */
void func_005EA630(Thing *t) {
    t->unkC2C = 1;
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x18);
    D_0071CEB0[t->act[1]](t);
}

/* Action 1, step 0. Idles for a while in one of two motions, picked at random, until it notices someone. */
void func_005EA690(Thing *t) {
    t->unkBA5 = 0;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(t,
            (random_number(1) & 1) ? 0U : 0x18U);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(t);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC38);
        break;
    }
}

/* Action 1, step 5. Keeps up motion 2 and its route to its target. */
void func_005EAF40(Thing *t) {
    t->unkBA5 = 0;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(t, 2);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC38);
        break;
    }
}

/* Action 1, step 8. Walks backwards, 5 a frame, facing its target. */
void tick_actor_60f710_secondary_eight_backstep_toward_required_target_candidate(Thing *t) {
    Thing *tgt = t->target;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603420(0x16); /* match: the original passes a stray 0x16 in a0 */
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(t, 1);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->unkC82 = 1;
        t->pos[0] -= 5.0f * func_003400C0(t->rot[1]);
        t->pos[2] -= 5.0f * func_00340100(t->rot[1]);
        turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(t, tgt->pos, 0x600);
        tick_actor_animation_tracks_candidate(t, 1.0f);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC38);
        break;
    }
}

/* How far a must turn to face target (0 without one). */
s16 func_005EB980(ActorD *a, void *target) {
    if (target == NULL) {
        return 0;
    }
    return func_00346C50(a->pos, ((ActorD *)target)->pos) - a->rot[1];
}

/* A step of action 3. Plays motion 0xA or 0xB, then goes to action 4 when dead and back to its target (action 1, step
   3) when not. */
void tick_actor_60f710_primary_three(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(
            t, *(s16 *)t->unk10 == 1 ? 0xA : 0xB);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp <= 0) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 0);
            } else {
                set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(t);
            }
        }
        break;
    }
}

/* Goes back to its target: action 1, step 3. */
void func_005ED630(Thing *t) {
    set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(t);
}

/* Action 4: clears the byte at 0xC4A and runs the step. */
void dispatch_step_5ED640(ActorD *a) {
    a->unkC4A = 0;
    jtbl_0071CF50[a->act[1]](a);
}

/* Empty function. */
void func_005EF360(void) {
}

/* Shows the enemy and lets it walk on the spot for a time from D_0071CFD0, picked by its set, then chooses to idle or
   roam. */
void func_005EFCD0(Thing *t) {
    t->unk54A = 0xD;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->unkE = D_0071CFD0[D_0071A030[t->set].unk41 & 7];
        request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(t, 1);
        activate_actor_animation_track_banks(t);
        func_00615C90(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
        }
        break;
    }
}

/* Starts action 3: by the byte at 0x140 step 0, 1 or 2, or in the air (byte 0xBBD set) step 3 or 7. For step 2, byte
   0xBBB becomes 1, or 2 when byte 0xB37 is clear, and 1 is returned; 0 otherwise. */
s32 func_005F01B0(ActorD *a) {
    s32 ret = 0;

    a->act[0] = 3;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->unkBBC.byte[1] != 0) {
        if (a->unk140 >= 2) {
            a->act[1] = 7;
        } else {
            a->act[1] = 3;
        }
    } else {
        switch (a->unk140) {
        case 0:
            a->act[1] = 0;
            break;
        case 1:
            a->act[1] = 1;
            break;
        case 2:
            a->act[1] = 2;
            if (a->unkB37 == 0) {
                a->unkBB8.byte[3] = 2;
            } else {
                a->unkBB8.byte[3] = 1;
            }
            ret = 1;
            break;
        }
    }
    return ret;
}

/* Whether a new hit is stronger than the one it is answering: the byte at 0x140 against its step, 0 or 1, of action 3.
   */
s32 func_005F0250(ActorD *a) {
    u8 n;

    if (a->act[0] != 3) {
        return 0;
    }
    switch (a->act[1]) {
    case 0:
        n = 0;
        break;
    case 1:
        n = 1;
        break;
    default:
        return 0;
    }
    if (a->unk140 > n) {
        return 1;
    }
    return 0;
}

/* Goes for its target: action 1, step 3. An enemy that another machine runs idles instead (step 0). */
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
        t->act[0] = 1;
        t->act[1] = 0;
        func_005F0DD0(t);
    } else {
        t->act[0] = 1;
        t->act[1] = 3;
        func_005F0DD0(t);
        t->unkC36 = 1;
    }
}

/* Starts motion: blend 10 (0 when idle, 5 for action 1) per game frame; the same motion just
   runs on. */
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)(u32)D_0023BF7C;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            blend = 5.0f * (f32)(u32)D_0023BF7C;
        }
        func_0057CB50(t, motion, 0.0f, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Looks for a wall within reach of a, yawOffset to the side of its heading. When there is one, gives its normal and the
   point hit and returns 1. */
s32 probe_along_yaw_offset(ActorD *a, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s16 yaw;
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];

    yaw = a->rot[1] + yawOffset;
    to[0] = reach * func_003400C0(yaw);
    to[2] = reach * func_00340100(yaw);
    to[1] = 0.0f;
    func_003404F0(to, to, a->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(a->pos, to, hit, normal,
                                                                                               0x20FFFF, 0, &kind)) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* Actions 6, 8 and 9. Do nothing. */
void func_005F18F0(void) {
}

/* Clears the byte unkC2B the enemy and its set keep and tells the other players: event 0x32, or with flag its nearest
   route point and event 0x1E. */
void func_005F1950(Thing *t, s32 flag) {
    t->unkC2B = 0;
    D_0071A030[t->set].unk2A = 0;
    if (flag == 0) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    } else {
        Nav_GetNodePos(t->unkC44, flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
    }
}

/* Turns the model nodes of the work block's two turns, and clears both unless the floor is of kind 1. */
void func_005F19D0(ActorD *a) {
    if (D_24B10C->blk[0].angle[0] != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(a, D_24B10C->blk[0].node,
                                                                            D_24B10C->blk[0].angle);
    }
    if (D_24B10C->blk[1].angle[0] != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(a, D_24B10C->blk[1].node,
                                                                            D_24B10C->blk[1].angle);
    }
    if (a->unk174 != 1) {
        D_24B10C->blk[0].angle[0] = 0;
        D_24B10C->blk[1].angle[0] = 0;
    }
}

/* Brings the first angle of both turns back toward 0, by 0x200 a frame. */
void func_005F1D50(ActorD *a) {
    s16 v = D_24B10C->blk[0].angle[0];

    if (v > 0) {
        D_24B10C->blk[0].angle[0] = v - 0x200;
        if (D_24B10C->blk[0].angle[0] < 0) {
            D_24B10C->blk[0].angle[0] = 0;
        }
    } else if (v < 0) {
        D_24B10C->blk[0].angle[0] = v + 0x200;
        if (D_24B10C->blk[0].angle[0] > 0) {
            D_24B10C->blk[0].angle[0] = 0;
        }
    }
    v = D_24B10C->blk[1].angle[0];
    if (v > 0) {
        D_24B10C->blk[1].angle[0] = v - 0x200;
        if (D_24B10C->blk[1].angle[0] < 0) {
            D_24B10C->blk[1].angle[0] = 0;
        }
    } else if (v < 0) {
        D_24B10C->blk[1].angle[0] = v + 0x200;
        if (D_24B10C->blk[1].angle[0] > 0) {
            D_24B10C->blk[1].angle[0] = 0;
        }
    }
}
