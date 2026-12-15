/* FILE 2 ONLY | game > enemies > zombie > zombie_f2.c */
/* Zombie (type 1) and, up to func_005EA0C0, enemy type 45.
 *
 * Type 45 is File 2's own and not identified. Its frame is func_005E4B60 (entry 30 of D_00719220, type 45's); it
 * calls the functions of its actions through D_0071CC50. t->act[0] is the action, t->act[1] its step and t->act[2] the
 * sub-step, where in the step it is. The zombie's actions are listed at the top of zombie.c; in File 2 its
 * tables start at D_00726530. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "savedtarget.h"
#include "actor_f2.h"

extern void (*D_0071CC80[])(Thing *t);
extern EnemySet D_0071A030[];
extern void (*jtbl_0071CCB0[])(ActorD *a);
extern void (*jtbl_0071CCC8[])(ActorD *a);
extern void (*jtbl_0071CD10[])(ActorD *a);
extern void (*jtbl_0071CD20[])(ActorD *a);
extern void (*jtbl_0071CE20[])(ActorD *a);
extern void (*jtbl_0071CCE0[])(ActorD *a);
extern f32 D_0071CD50[];
extern void (*jtbl_006E4A10[])(Thing *);
extern void (*jtbl_00726670[])(Thing *t);
extern void (*jtbl_007267A0[])(Thing *t);
extern void (*jtbl_00726940[])(Thing *t);
extern void (*jtbl_00726A00[])(Thing *t);
extern void (*jtbl_00726BB0[])(Thing *t);
extern void (*jtbl_00726CE0[])(Thing *t);
extern void (*D_00726AB0[])(Thing *);
extern void (*D_00726AF0[])(Thing *);
extern void (*jtbl_249DE8[2])(Thing *t);
extern void (*jtbl_00726D30[])(Thing *t);
extern void (*jtbl_00726B58[])(Thing *t);

void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
void func_005E94F0(ActorD *a, s32 x, s32 y);
s32 Thing_PickTarget(ActorD *a, s32 range);
s16 func_00603480(void);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void func_005E8E70(ActorD *a);
void func_005E8D90(ActorD *a);
void func_005E90D0(ActorD *a, s32 act, s32 step);
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 x, ActorD *a);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(ActorD *a, s32 mode);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorD *a, f32 *pos, s16 step);
void func_005E9C10(ActorD *a);
s32 try_probe_turn_to_target(ActorD *a);
void aim_actor_turn_at_target(ActorD *a, s32 x);
s32 func_005E9800(ActorD *a);
void func_005E8EF0(ActorD *a);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(ActorD *a, s16 err, s32 step);
void func_005E9D30(ActorD *a, s16 *v);
void func_003404F0(f32 *out, f32 *a, f32 *b);
s32 bind_cached_target(ActorD *a, u8 chance);
s32 flGetHierarchySI(const f32 *pos, s8 group);
s32 func_00605BB0(ActorD *a, u8 n);
void Nav_GetNodePos(u8 *route, u8 node);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 action);
void func_00615C90(ActorD *a);
void func_005E6790(Thing *t);
s32 func_00346C50(const f32 *a, const f32 *b);
void func_00615D30(ActorD *a, u8 x, u8 y);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(ActorD *a, f32 *off, s16 ang, f32 *hit, f32 *normal);
void move_actor_by_rotated_offset(ActorD *a, f32 range, f32 *target, f32 *offset);
void func_005E9140(ActorD *a);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(void);
s32 lookup_record_route_sequence_for_type_bank_and_selector_candidate(EnemySet *set);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(EnemySet *set, s32 seq);
void sample_first_route_point_with_unrestricted_following_node_candidate(Vec3 *out, s32 node, s8 scen);
void update_actor_record_position_from_resolved_interaction_descriptor_candidate(ActorD *a, s32 x, s32 c, s16 d);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act,
    s32 step);
void Thing_RotateVector(Thing *t, f32 *in, f32 *out, s32 flip);
void emit_type_one_visual_effect_from_world_position_and_euler_halves_candidate(f32 *pos, s16 *angles);

/* Action 1, moving: keeps track of the players and runs the function of its current step. */
void func_005E5020(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x1B);
    D_0071CC80[t->act[1]](t);
}

/* Action 1, step 0: idles in motion 0 until its wait, counted in loops of the motion, runs out. When it notices a
   target it goes for it after a short wait, if the target is still there. */
void func_005E5080(ActorD *a) {
    a->visible = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkE = func_00603480();
        func_005E94F0(a, 0, 0);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
            if (--a->unkE <= 0) {
                func_005E8D90(a);
            }
        } else if (Thing_PickTarget(a, 0xFA) != 0) {
            a->act[2]++;
            a->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(a->unkCA2);
        }
        break;
    case 2:
        if (--a->unkC <= 0) {
            if (Thing_PickTarget(a, 0xFA) != 0) {
                func_005E8E70(a);
            } else {
                a->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Action 1, step 2: stands in motion 0, looking at its target, until its wait runs out; after 30 frames func_005E9800
   may end it sooner. */
void func_005E5380(ActorD *a) {
    a->visible = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkC = 0x1E;
        func_005E94F0(a, 0, 0);
        activate_actor_animation_track_banks(a);
        aim_actor_turn_at_target(a, 0);
        break;
    case 1:
        if (a->unkC != 0) {
            if (--a->unkC <= 0) {
                a->unkC = 0;
            }
        } else if (func_005E9800(a) != 0) {
            aim_actor_turn_at_target(a, 0);
            return;
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        aim_actor_turn_at_target(a, 1);
        if (--a->unkE <= 0) {
            func_005E8EF0(a);
        }
        break;
    }
}

/* Action 1, step 3: goes after its target in motion 1, looking at it. It idles when it has no target left, turns to a
   door in its way, and starts step 4 when the target is still 300 or more away after 60 frames; after 30 frames
   func_005E9800 may end it sooner. */
void f2_func_005E5490(ActorD *a) {
    a->visible = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkC = 0x1E;
        a->unk10 = 0x3C;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 0);
        func_005E94F0(a, 1, 0);
        activate_actor_animation_track_banks(a);
        func_005E9C10(a);
        break;
    case 1:
        if (a->unkC != 0) {
            if (--a->unkC <= 0) {
                a->unkC = 0;
            }
        } else if (func_005E9800(a) != 0) {
            func_005E9C10(a);
            return;
        }
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF8);
        tick_actor_animation_tracks_candidate(a, 1.0f);
        aim_actor_turn_at_target(a, 1);
        if (!(Thing_PickTarget(a, 0xFA) & 0xFF)) {
            func_005E8D90(a);
            return;
        }
        if (try_probe_turn_to_target(a) == 0) {
            if (a->unk10 <= 0) {
                if (!(a->unkBEC < 300.0f)) {
                    func_005E90D0(a, 1, 4);
                    return;
                }
            } else {
                a->unk10--;
            }
        }
        break;
    }
}

/* Action 1, step 4: goes after its target in motion 2, looking at it. It idles when it has no target left, turns to a
   door in its way, and starts step 3 within 100 of the target; after 30 frames func_005E9800 may end it sooner. */
void func_005E5620(ActorD *a) {
    a->visible = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkC = 0x1E;
        a->unkE = 0x3C;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 0);
        func_005E94F0(a, 2, 0);
        activate_actor_animation_track_banks(a);
        func_005E9C10(a);
        break;
    case 1:
        if (a->unkE > 0) {
            a->unkE--;
        }
        if (a->unkC != 0) {
            if (--a->unkC <= 0) {
                a->unkC = 0;
            }
        } else if (func_005E9800(a) != 0) {
            func_005E9C10(a);
            return;
        }
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF8);
        tick_actor_animation_tracks_candidate(a, 1.0f);
        aim_actor_turn_at_target(a, 1);
        if (!(Thing_PickTarget(a, 0xFA) & 0xFF)) {
            func_005E8D90(a);
            return;
        }
        if (try_probe_turn_to_target(a) == 0 && a->unkBEC <= 100.0f) {
            func_005E90D0(a, 1, 3);
        }
        break;
    }
}

/* Action 1, step 7: goes after its target in motion 1, looking at it, for 60 frames, and then picks what to do about
   it. It idles when it has no target left; after 30 frames func_005E9800 may end it sooner. */
void f2_func_005E5BC0(ActorD *a) {
    a->visible = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkC = 0x1E;
        a->unkE = 0x3C;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 0);
        func_005E94F0(a, 1, 0);
        activate_actor_animation_track_banks(a);
        func_005E9C10(a);
        break;
    case 1:
        if (a->unkC > 0) {
            if (--a->unkC <= 0) {
                a->unkC = 0;
            }
        } else if (func_005E9800(a) != 0) {
            func_005E9C10(a);
            return;
        }
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF8);
        tick_actor_animation_tracks_candidate(a, 1.0f);
        aim_actor_turn_at_target(a, 1);
        if (!(Thing_PickTarget(a, 0xFA) & 0xFF)) {
            func_005E8D90(a);
            return;
        }
        if (--a->unkE <= 0) {
            func_005E8EF0(a);
        }
        break;
    }
}

/* Action 1, step 8: slides to a saved place over 20 frames (position and heading in equal parts), in motion 1, or 2
   when it is far, then goes back to the saved action, step and timers. */
void glide_actor_to_stored_point(ActorD *a) {
    a->visible = 1;
    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] /= a->unkCD4;
        a->unkCC8[1] /= a->unkCD4;
        a->unkCC8[2] /= a->unkCD4;
        a->unkCD8 /= a->unkCD4;
        if (a->unkCE2 != 0) {
            func_005E94F0(a, 2, 0);
            activate_actor_animation_track_banks(a);
        } else {
            func_005E94F0(a, 1, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] += a->unkCD8;
        if (--a->unkCD4 <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)((SavedTargetThing *)a)->savedPos;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA;
            a->act[1] = a->unkCDB;
            a->act[2] = a->unkCDC;
            a->act[3] = a->unkCDD;
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Action 2, attacking: shows it and runs the function of its current step. */
void dispatch_step_5E5ED0(ActorD *a) {
    a->visible = 1;
    jtbl_0071CCB0[a->act[1]](a);
}

/* Action 2, step 0: attacks in motion 0xF, or 6 by its random variant (0xC), turning to its target between frames 6
   and 16; then starts action 1, step 7. */
void turn_to_target_then_play_motion(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk10 = a->unkBF4 + a->rot[1];
        a->unk115 &= 0xFE;
        if (a->unkC != 0) {
            func_005E94F0(a, 6, 0);
        } else {
            func_005E94F0(a, 0xF, 0);
        }
        break;
    case 1:
        if (a->unk1E4 >= 6.0f) {
            if (a->unk1E4 <= 16.0f) {
                if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xA00) != 0) {
                    a->act[2]++;
                }
            } else {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            func_005E90D0(a, 1, 7);
        }
        break;
    }
}

#ifdef NON_MATCHING   /* 2 of 74 instructions differ: the next sub-step is in v1 (v0 in the original) */
/* Action 2, step 1: attacks in motion 5, turning to its target between frames 6 and 16; then starts action 1, step
   7. */
void f2_func_005E6050(ActorD *a) {
    f32 dist;
    u8 step = a->act[2];
    s32 next;

    switch (step) {
    case 0:
        a->act[2] = step + 1;
        a->unk10 = a->unkBF4 + a->rot[1];
        a->unk115 &= 0xFE;
        func_005E94F0(a, 5, 0);
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 6.0f)) {
            next = step + 1;
            if (dist <= 16.0f) {
                if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xA00) != 0) {
                    a->act[2] = a->act[2] + 1;
                }
            } else {
                a->act[2] = next;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            func_005E90D0(a, 1, 7);
        }
        return;
    }
}
#endif

#ifdef NON_MATCHING   /* 2 of 74 instructions differ: the next sub-step is in v1 (v0 in the original) */
/* Action 2, step 4: attacks in motion 8, turning to its target between frames 6 and 16; then starts action 1, step
   2. */
void func_005E6320(ActorD *a) {
    f32 dist;
    u8 step = a->act[2];
    s32 next;

    switch (step) {
    case 0:
        a->act[2] = step + 1;
        a->unk10 = a->unkBF4 + a->rot[1];
        a->unk115 &= 0xFE;
        func_005E94F0(a, 8, 0);
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 6.0f)) {
            next = step + 1;
            if (dist <= 16.0f) {
                if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xA00) != 0) {
                    a->act[2] = a->act[2] + 1;
                }
            } else {
                a->act[2] = next;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            func_005E90D0(a, 1, 2);
        }
        return;
    }
}
#endif

/* Action 3, hurt: sets flag 0x10 of its enemy set and runs the function of its current step. */
void dispatch_step_5E6640(ActorD *a) {
    D_0071A030[a->unkBB0].unk45 |= 0x10;
    jtbl_0071CCC8[a->act[1]](a);
}

/* Action 3, step 0: turns to whoever hit it and plays motion 0xA; then it dies (action 4, step 0) when it has no
   health left, goes for a target it can reach, or idles. */
void bind_target_and_play_motion(ActorD *a) {
    D_0071A030[a->unkBB0].unk45 &= 0xEF;
    a->visible = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        bind_cached_target(a, a->unkC41);
        func_005E94F0(a, 0xA, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (a->unk540 <= 0) {
                func_005E90D0(a, 4, 0);
            } else if (func_00605BB0(a, 0x1B) != 0) {
                func_005E8EF0(a);
            } else {
                func_005E8D90(a);
            }
        }
        break;
    }
}

/* Action 3, step 2: the same as step 1. */
void func_005E6890(Thing *t) {
    func_005E6790(t);
}

/* Action 4, dying or down: runs the function of its current step. */
void dispatch_step_5E68A0(ActorD *a) {
    jtbl_0071CCE0[a->act[1]](a);
}

/* Action 4, step 1, sub-step 4: plays its motion until its wait runs out, then starts step 4 when byte 0x44 of its
   enemy set is 1, else step 5. */
void func_005E6CB0(ActorD *a) {
    tick_actor_animation_tracks_candidate(a, 1.0f);
    if (--a->unkE <= 0) {
        if (D_0071A030[a->unkBB0].unk43[1] == 1) {
            func_005E90D0(a, 4, 4);
        } else {
            func_005E90D0(a, 4, 5);
        }
    }
}

/* Action 4, step 5: stays hidden. */
void func_005E73F0(ActorF2 *a) {
    a->visible = 0;
}

/* Action 5, steps 0 and 1: stays hidden and out of play. */
void func_005E7450(ActorF2 *a) {
    a->visible = 0;
    a->unk546 = 0x1F;
    a->unk32 = 0xFF;
    a->unkBBD = 1;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
}

/* Action 5, step 2: hidden in motion 0, having taken its enemy set's byte 0x43 as the door to come out of (byte
   0x24), until the set may start (byte 0x2E); then it waits that set's seconds (byte 0x41) and starts action 7, step
   2. */
void update_item_wait_state(ActorD *a) {
    u8 slot;

    a->unk546 = 5;
    a->unkBBC.byte[1] = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 0;
        a->visible = 0;
        slot = a->unkBB0;
        D_0071A030[slot].unk23[1] = D_0071A030[slot].unk43[0];
        func_005E94F0(a, 0, 0);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            slot = a->unkBB0;
            a->unkE = (s16)D_0071A030[slot].unk41 * 0x1E;
            func_00615D30(a, 1, slot);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->unkE <= 0) {
            a->act[0] = 7;
            a->act[1] = 2;
            a->act[2] = 0;
            a->act[3] = 0;
        }
        break;
    }
}

/* Action 5, step 3: hidden until its enemy set may start (byte 0x2E) and that set's seconds (byte 0x41) are over;
   then it shows itself in motion 0xD, setting byte 0x54F from frame 400, and idles when that ends. */
void update_item_wait_state_b(ActorD *a) {
    u8 slot;

    a->unk546 = 5;
    a->unkBBC.byte[1] = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->visible = 0;
        a->unk54F = 0;
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            slot = a->unkBB0;
            a->unkE = (s16)D_0071A030[slot].unk41 * 0x1E;
            func_00615D30(a, 1, slot);
        }
        break;
    case 1:
        if (--a->unkE <= 0) {
            a->act[2]++;
            a->visible = 1;
            a->unkC = 0;
            func_005E94F0(a, 0xD, 0);
            break;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_005E90D0(a, 1, 0);
            break;
        }
        if (!(a->unk1E4 < 400.0f)) {
            a->unk54F = 1;
        }
        break;
    }
}

/* Action 7, at a door: runs the function of its current step. */
void dispatch_step_5E7790(ActorD *a) {
    jtbl_0071CD10[a->act[1]](a);
}

/* Action 7, step 0: runs the function of its current sub-step. */
void dispatch_step_5E77B0(ActorD *a) {
    jtbl_0071CE20[a->act[2]](a);
}

/* Sub-step 0 of action 4 step 1 and of action 7 step 0: shows it and starts motion 1. */
void advance_substep_and_start_tracks(ActorD *a) {
    a->act[2]++;
    a->visible = 1;
    a->unkC9E = 1;
    func_005E94F0(a, 1, 0);
    activate_actor_animation_track_banks(a);
}

/* Sub-step 0xC of action 4 step 1 and of action 7 step 0: walks to the standing place for the door (0xABC), and goes on
   to sub-step 9 when its motion ends. */
void func_005E7FA0(ActorD *a) {
    a->unk546 = 5;
    a->unkC9E = 1;
    a->unkCB0 |= 0x201;
    if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        a->act[2] = 9;
    }
    move_actor_by_rotated_offset(a, 5.0f, a->unkABC, D_0071CD50);
}

/* Action 7, step 3: comes out of a door (its enemy set's byte 0x24): stands where the door puts it and walks in
   motion 1 for 40 frames, then idles. */
void func_005E8990(ActorD *a) {
    a->unk546 = 0xF;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x200;
    a->unkBBC.byte[1] = 0;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(
            2, (D_0071A030[a->unkBB0].unk23[1] - 0x10) & 0xFF, a);
        a->rot[1] = a->unkAC8;
        *(Vec3 *)a->pos = *(Vec3 *)a->unkABC;
        a->unkE = 0x28;
        func_005E94F0(a, 1, 0);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->unkE <= 0) {
            func_005E90D0(a, 1, 0);
        }
        break;
    }
}

/* Action 10, coming back into the room: runs the function of its current step. */
void dispatch_step_5E8AB0(ActorD *a) {
    jtbl_0071CD20[a->act[1]](a);
}

/* Action 10, step 0: hidden in motion 0, takes its enemy set's byte 0x43 as the door to come out of (byte 0x24),
   heads its route for the nearest node, tells the others and starts action 7, step 2. */
void enter_route_node_state_from_slot(ActorD *a) {
    a->unk546 = 5;
    a->unkBBC.byte[1] = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 0;
        a->visible = 0;
        D_0071A030[a->unkBB0].unk23[1] = D_0071A030[a->unkBB0].unk43[0];
        func_005E94F0(a, 0, 0);
        activate_actor_animation_track_banks(a);
        a->unkC48 = 0;
        Nav_GetNodePos((u8 *)a->unkC60, flGetHierarchySI(a->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x1E);
        func_00615C90(a);
        a->act[0] = 7;
        a->act[1] = 2;
        a->act[2] = 0;
        a->act[3] = 0;
        break;
    }
}

/* Idles: keeps the old action and step and starts action 1 at random step 0 or 1, or sometimes 5 with byte 0xBB2 set.
   One that is not ours to run always takes step 0. */
void func_005E8D90(ActorD *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[2] = 0;
    a->act[3] = 0;
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate() == 0) {
        a->act[0] = 1;
        a->act[1] = 0;
        func_005E9140(a);
        return;
    }
    if (a->unkBB2 != 0 && !(random_number(1) & 3)) {
        a->unkBB8.byte[0] = 5;
    } else if (random_number(1) & 3) {
        a->unkBB8.byte[0] = 1;
    } else {
        a->unkBB8.byte[0] = 0;
    }
    a->act[0] = 1;
    a->act[1] = a->unkBB8.byte[0];
    func_005E9140(a);
    a->unkC54 = 1;
}

/* Sets how long the step it is starting waits: at random 60 to 150 frames for action 1 step 1 and 30 or 60 for step
   2; step 6 takes the heading to turn to (0x9A), and action 2 step 0 a random variant, 0 or 1. */
void func_005E9140(ActorD *a) {
    a->unkE = 0;
    a->unkC = 0;
    switch (a->act[0]) {
    case 1:
        switch (a->act[1]) {
        case 1:
            a->unkE = (random_number(1) & 3) * 0x1E + 0x3C;
            break;
        case 2:
            a->unkE = (random_number(1) & 1) * 0x1E + 0x1E;
            break;
        case 6:
            a->unkC = a->unk9A;
            break;
        }
        break;
    case 2:
        switch (a->act[1]) {
        case 0:
            a->unkC = random_number(1) & 1;
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
        break;
    }
}

/* Starts action 3 after a hit: step 0 for a hit of kind 0 (byte 0x140), step 1 for kinds 1 and 2. Always returns
   0. */
s32 func_005E9660(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->parts2[0]) {
    case 0:
        t->act[1] = 0;
        break;
    case 1:
    case 2:
        t->act[1] = 1;
        break;
    }
    return 0;
}

/* Sends it through door x into another room: moves its set on along its route, takes the point of route node `node`
   there, stores where it comes out, with one of eight offsets at random, and starts action 5, step 1 (hidden). */
void func_005E9730(ActorD *a, s8 node, s32 x) {
    Vec3 pos;
    s32 seq;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&D_0071A030[a->unkBB0]);
    if (seq != 0) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&D_0071A030[a->unkBB0], seq);
    }
    sample_first_route_point_with_unrestricted_following_node_candidate(&pos, node, a->unk1E2);
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(a, x, 0x23, random_number(1) & 7);
    func_005E90D0(a, 5, 1);
}

#ifdef NON_MATCHING   /* 18 instructions against 19, 16 differ: the original sets the result before it tests the step */
/* Whether it is in action 3, step 0, after a hit of any kind but 0 (byte 0x140). */
s32 func_005E9A70(ActorD *a) {
    if (a->act[0] == 3) {
        if (a->act[1] == 1) {
            return 0;
        }
        if (a->act[1] == 0) {
            return a->unk140 > 0;
        }
    }
    return 0;
}
#endif

/* Whether it is dead and byte 0x44 of its enemy set is 1. */
s32 func_005E9AC0(ActorF2 *a) {
    if (a->unk540 > 0) {
        return 0;
    }
    return D_0071A030[a->unkBB0].unk43[1] == 1;
}

/* When the saved action is 1, at step 0 to 5, works out the way and the turn to the saved place, and whether it is
   more than 200 away. Returns 1 when it is more than 100 and less than 500 away. */
s32 func_005E9B10(ActorD *a) {
    f32 dist;
    s32 ret = 0;

    if (a->unkCDA == 1) {
        switch (a->unkCDB) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    func_00340560(a->unkCC8, (f32 *)&a->unkCBC, a->pos);
                    dist = flvecCalcLength(a->unkCC8);
                    a->unkCD8 = a->unkCD6 - a->rot[1];
                    if (!(dist < 500.0f)) {
                        return 0;
                    }
                    if (dist <= 100.0f) {
                        return 0;
                    }
                    if (dist <= 200.0f) {
                        a->unkCE2 = 0;
                    } else {
                        a->unkCE2 = 1;
                    }
                    ret = 1;
                    break;
                }
    }
    return ret;
}

/* Starts action 1, step 8: sliding to the saved place. */
void func_005E9BF0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
}

/* With track set, keeps its head turned to its target while that is within 2000 and less than 0x6000 to either side;
   otherwise turns it back to the front. */
void aim_actor_turn_at_target(ActorD *a, s32 track) {
    s16 v[3];
    ActorD *target = a->target;
    s32 ok;

    if (track != 0) {
        if (target == NULL || !(a->unkBEC < 2000.0f) || !(a->unkBF4 < 0x6000) || !(a->unkBF4 >= -0x5FFF)) {
            a->unkD40 = 0;
            ok = 0;
        } else {
            ok = 1;
        }
    } else {
        ok = 0;
    }
    if (ok != 0) {
        a->unkD52 = 0x1200;
        a->unkD4C = 0x1200;
        a->unkD54 = a->unkBF4;
        a->unkD56 = 0;
    } else {
        a->unkD52 = 0x1200;
        a->unkD4C = 0x1200;
        a->unkD54 = 0;
        a->unkD56 = 0;
        a->unkD40 = 0;
    }
    if (a->unkD40 == 0) {
        a->unkD44 = 8;
        a->unkD40 = 1;
    }
    v[0] = a->unkD52;
    v[1] = a->unkD54;
    v[2] = a->unkD56;
    func_005E9D30(a, v);
}

/* When its target has status 0x800 and is within 150, looks for a door between them; one in state 2 makes it turn to
   the door (action 1, step 6, its heading in 0x9A). Returns 1 then. */
s32 try_probe_turn_to_target(ActorD *a) {
    f32 hit[3];
    f32 normal[3];
    f32 probe[3];
    ActorD *t = a->target;
    Vec3 origin = {0.0f, 0.0f, 0.0f};

    if (t != NULL) {
        if ((t->unkBB8.word & 0x800) && a->unkBEC <= 150.0f) {
            probe[0] = 0.0f;
            probe[1] = 110.0f;
            probe[2] = 120.0f;
            if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, probe, func_00346C50(a->pos, t->pos),
                                                                              hit, normal) == 2) {
                a->unk9A = func_00346C50(normal, (f32 *)&origin);
                func_005E90D0(a, 1, 6);
                return 1;
            }
        }
    }
    return 0;
}

/* Clears the countdown at 0xD58. */
void func_005EA0B0(ActorF2 *a) {
    *(s16 *)&a->unkD54[1] = 0;
}

/* Counts the countdown at 0xD58 down to 0. */
void func_005EA0C0(Thing *t) {
    /* match: the first read goes through an integer address so the store does not share its base register. */
    s16 n = *(s16 *)((s32)t + 0xD58);

    if (n > 0) {
        FIELD(t, s16, 0xD58) = n - 1;
    }
}

/* Action 1 of kind 7: runs the function of its current step and sets byte 0xBA5. */
void func_00675780(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
    t->unkBA5 = 1;
}

/* Action 1, step 7: does nothing in File 2. */
void func_006762D0(void) {
}

/* Action 1, step 8: does nothing in File 2. */
void func_006762E0(void) {
}

/* Action 1, step 0xA: runs the function of its current sub-step. */
void func_00676410(Thing *t) {
    jtbl_00726940[t->act[2]](t);
}

/* Action 1, step 0xF: does nothing in File 2. */
void func_00677170(void) {
}

/* Action 1, step 0x10: does nothing in File 2. */
void func_00677180(void) {
}

/* Action 1, step 0x13: runs the function of its current sub-step. */
void func_006776F0(Thing *t) {
    jtbl_00726A00[t->act[2]](t);
}

/* Action 2, step 1: holds its target: runs the function of its current sub-step, or picks another action when the
   target leaves motion 0xB0, being held, during sub-steps 2 to 5. */
void func_00679D20(Thing *t) {
    DrawObjFull *target = t->target;

    t->unk54A = 0x2C;
    t->unkC94 |= 0x2000;
    if (target->unk54F != 0xB0 && t->act[2] > 1 && t->act[2] < 6) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        t->unkC94 &= ~0x2000;
    } else {
        D_00726AB0[t->act[2]](t);
    }
}

/* Shows contact effect 0 ten units in front of the bone others look at (0x15, or 0xE for the second form), facing
   back at the zombie. */
void emit_type_one_visual_effect(Thing *t) {
    f32 pos[3];
    f32 rotated[3];
    f32 fwd[3];
    s16 euler[3];
    Mat44 m;
    s32 flip;
    u8 node;
    s16 yaw;

    flip = t->unkB9B & 1;
    node = flip != 0 ? 0xE : 0x15;
    m = **(Mat44 **)((node << 2) + (s32)FIELD(t, u8 *, 0x34) + 0x820);
    pos[0] = m.m[3][0];
    pos[1] = m.m[3][1];
    pos[2] = m.m[3][2];
    fwd[2] = 10.0f;
    fwd[0] = 0.0f;
    fwd[1] = 0.0f;
    Thing_RotateVector(t, fwd, rotated, flip);
    pos[0] += rotated[0];
    pos[1] += rotated[1];
    pos[2] += rotated[2];
    euler[0] = 0;
    yaw = t->rot[1] - 0x8000;
    euler[2] = 0;
    euler[1] = yaw;
    emit_type_one_visual_effect_from_world_position_and_euler_halves_candidate(pos, euler);
}

/* Action 2, step 2: runs the function of its current sub-step, or starts action 1, step 0x1C when the target leaves
   motion 0xB0, being held, during sub-steps 2 to 4. */
void func_0067A710(Thing *t) {
    DrawObjFull *target = t->target;

    t->unk54A = 0x2C;
    t->unkC94 |= 0x2000;
    if (target->unk54F != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x1C);
        t->unkC94 &= ~0x2000;
    } else {
        D_00726AF0[t->act[2]](t);
    }
}

/* Action 2, step 4: does nothing in File 2. */
void f2_func_0067AC40(void) {
}

/* Action 2, step 7: sets its flags to 0xD, clears flag 0x2000 and runs the function of its current sub-step. */
void func_0067B130(Thing *t) {
    t->unk54A = 0xD;
    t->unkC82 = 1;
    t->unkC94 &= ~0x2000;
    jtbl_00726B58[t->act[2]](t);
}

/* Action 2, step 9: runs the function of its current sub-step. */
void func_0067BCE0(Thing *t) {
    jtbl_00726BB0[t->act[2]](t);
}

/* Action 4, down or getting up: runs the function of its current step. */
void func_0067D000(Thing *t) {
    jtbl_00726670[t->act[1]](t);
}

/* For steps File 2 does not use: picks what to do next. */
void f2_func_0067E570(Thing *t) {
    route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
}

/* Action 5, step 0xF: does nothing in File 2. */
void func_0067FE80(void) {
}

/* Action 5, step 0x10: does nothing in File 2. */
void func_0067FE90(void) {
}

/* Action 7, step 1: sets its flags to 8 and runs the function of its current sub-step. */
void func_00683450(Thing *t) {
    t->unk54A = 8;
    jtbl_00726CE0[t->act[2]](t);
}

/* Action 7, step 4: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step. */
void func_00683840(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    jtbl_00726D30[t->act[2]](t);
}

/* Action 7, step 5: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step. */
void func_00684350(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    jtbl_249DE8[t->act[2]](t);
}

/* Action 10, coming back into the room: runs the function of its current step. */
void func_00684510(Thing *t) {
    jtbl_007267A0[t->act[1]](t);
}
