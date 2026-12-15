/* FILE 2 ONLY | game > enemies > zombie > zombie_13_f2.c */
/* Zombie (type 1). */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"
#include "object.h"
#include "item.h"
#include "zone.h"
#include "vu0.h"
#include "options.h"

/* The halfword at 0x3E of an enemy set (the 0x60 byte rows of D_0071A030). */
typedef struct {
    s16 val; /* 0x00 */
    u8 pad2[0x5E];
} HalfRow;

extern EnemySet D_0071A030[];
extern u8 D_24B1D0;
extern HalfRow D_0071A06E[];
extern s16 D_00726CF0[];
extern f32 D_2492E0;
extern SpeedRow D_006F4DC4[];
extern u8 D_0071A071[];
extern s8 D_006E5230[];
extern Vec3 D_006E5568;
extern s16 D_00726D80[];
extern f32 D_249280;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(ActorF2 *a, s32 flag);
s32 f2_func_00687AD0(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
void func_006782F0(ActorF2 *a);
void publish_actor_category_dependent_c36_event_selector_candidate(ActorF2 *a, s32 n);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act,
                                                                                                  s32 step);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void func_00679280(ActorF2 *a, s32 motion, s8 mode, f32 frame);
s32 func_00615C30(f32 *a, f32 *b, f32 dist);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorF2 *a, f32 *pos, s16 step);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(ActorF2 *a, s32 n);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate();
void func_00679370(ActorF2 *a, s32 motion, s32 mode);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a);
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 id, ActorF2 *a);
void create_three_model_works(ActorF2 *a, s32 n);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(ActorF2 *a);
s32 f2_func_00688010(ActorF2 *a);
void func_00687210(ActorF2 *a, s32 x, s32 y);
s32 Thing_Notices(ActorF2 *a, ActorF2 *other, u32 range, s32 n, f32 far);
s32 func_00687720(ActorF2 *a);

/* match: an identity inline, for the operand order of one address sum. */
static inline s32 IdS32(s32 v) {
    return v;
}
extern u16 D_007268C0[];
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(ActorF2 *a, s32 restart, s8 group);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(ActorF2 *a, Vec3 *off, s16 ang, Vec3 *hit,
                                                                  Vec3 *normal);

typedef struct {
    u16 id[3];
} IdList;
extern f32 D_249310;
extern f32 D_249308;
extern IdList D_249E00;
extern IdList D_249E08;
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(ActorF2 *a, s16 turn, s16 step);
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(ActorF2 *a, IdList *list);
extern f32 D_249238;
void Thing_RotateVector(ActorF2 *t, f32 *v, f32 *out);
void func_005AE270(f32 radius, f32 *pos, ActorF2 *o, s32 kind);
extern f32 D_007267C8[];
extern Vec3 D_00726B98;
extern Vec3 D_00726AA0;
extern Vec3 D_00726B08;
extern SpeedRow D_006F4DC8[];
extern Vec3 D_00726AD0;
void request_spatial_actor_sound_bank12(ActorF2 *a, s32 bank, s32 id);
void move_actor_by_rotated_offset(ActorF2 *a, f32 range, f32 *target, f32 *offset);
void attach_contact_descriptor_from_three_banks_to_owner_packet(ActorF2 *a, s32 id, s32 kind);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(ActorF2 *a, u8 first);
void refresh_actor_control_and_store_explicit_substate_candidate(ActorF2 *a, s32 step);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
void select_actor_action_one_variant_from_session_mode_zero_candidate(ActorF2 *a);
void emit_type_one_visual_effect(ActorF2 *a);
s32 func_0057E600(ActorF2 *a);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *bank, u8 *out, u8 *unused);
void func_00687650(ActorF2 *a, u8 node, void *rec);
s32 Thing_GetTargetAngle(ActorF2 *t, ActorF2 *target);

typedef struct {
    Vec3 pos; /* 0x00 */
    f32 pad; /* 0x0C */
} SpawnSpot;
extern f32 D_24918C;
extern SpawnSpot D_00725C00[];
void func_006050D0(ActorF2 *a);
f32 read_category_resource_float_at_bba_index(ActorF2 *a);

/* First step of a chase: sets the motion speed from D_249280 and picks the motion from D_006E5230. Motion 2 starts at
   once; any other is stored and follows motion 3. After state 1 step 4 it goes straight on with step 2 and the motion
   it has. */
void func_00675CC0(ActorF2 *a) {
    s8 motion;

    a->unkC5C = D_249280;
    if (a->unkBFC == 1 && a->unkBFD == 4) {
        a->act[2] = 2;
        tick_actor_animation_tracks_candidate(a, a->unkC5C * D_006F4DC4[((ActorAltF2 *)a)->unkBB9].speed);
        a->unkCB9 = 0;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
        return;
    }
    motion = D_006E5230[a->unkBC4 * 8 + a->unkC];
    a->unkD7A = motion;
    if (motion == 2) {
        a->act[2] = 2;
        func_00678E60(a, a->unkD7A, 0);
        activate_actor_animation_track_banks(a);
        a->unkC55 = 0;
    } else {
        a->act[2]++;
        func_00678E60(a, 3, 0);
        activate_actor_animation_track_banks(a);
        a->unkC55 = 1;
    }
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 0);
}

/* Chase step: plays its motion at the chase speed, keeps its goal and turns toward it. It picks the next action when
   the target is within 100 units and half the angle at 0xCA8, or when flag 0x800 at 0xCB0 is gone; otherwise the stored
   motion follows when this one ends. */
void func_00675DF0(ActorF2 *a) {
    s8 ended;
    s16 limit;

    ended = tick_actor_animation_tracks_candidate(a, a->unkC5C * D_006F4DC4[((ActorAltF2 *)a)->unkBB9].speed);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
    if (f2_func_00687AD0(a) == 0) {
        limit = (u32)a->unkCA8 >> 1;
        if (a->unkBF4 >= -limit && a->unkBF4 <= limit && a->unkBEC < 100.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            return;
        }
        if (!(a->unkCB0 & 0x800)) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            return;
        }
        if (ended == 1) {
            a->act[2]++;
            func_00678E60(a, a->unkD7A, 0);
            activate_actor_animation_track_banks(a);
        }
    }
}

/* Chase step after func_00675DF0: the same, but when flag 0x800 is gone it goes to state 1 step 5, or step 0 when the
   stored motion is 2, and it also picks the next action when the timer has counted enough ends of the motion. */
void func_00675F30(ActorF2 *a) {
    s8 ended;
    s16 limit;
    s16 left;

    ended = tick_actor_animation_tracks_candidate(a, a->unkC5C * D_006F4DC4[((ActorAltF2 *)a)->unkBB9].speed);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
    if (f2_func_00687AD0(a) == 0) {
        limit = (u32)a->unkCA8 >> 1;
        if (a->unkBF4 >= -limit && a->unkBF4 <= limit && a->unkBEC < 100.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            return;
        }
        if (!(a->unkCB0 & 0x800)) {
            if (a->unkD7A != 2) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 5);
                return;
            }
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0);
            return;
        }
        if (ended == 1) {
            left = a->unkE - 1;
            a->unkE = left;
            if (left <= 0) {
                route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            }
        }
    }
}

/* First step of a walk: picks its motion from D_007268C0 by the timer at 0xC and byte 0xBC5, or keeps the stored one
   after state 1 step 0xA. Motion 2 starts at once; any other is stored and follows motion 3. Then it picks a route
   goal. */
void func_00676430(ActorF2 *a) {
    s16 motion;

    if (a->unkBFC == 1 && a->unkBFD == 0xA) {
        a->act[2] = 2;
        func_00678E60(a, a->unkD7A, 0);
        activate_actor_animation_track_banks(a);
    } else {
        motion = D_007268C0[a->unkC + a->unkBC5 * 8];
        a->unkD7A = motion;
        if (motion == 2) {
            a->act[2] = 2;
            func_00678E60(a, a->unkD7A, 0);
            activate_actor_animation_track_banks(a);
            a->unkC55 = 0;
        } else {
            a->act[2]++;
            func_00678E60(a, 3, 0);
            activate_actor_animation_track_banks(a);
            a->unkC55 = 1;
        }
    }
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 0, a->unkBB5);
}

/* Action handler: turns the actor toward the heading at 0x10, three times as fast and with a faster animation once the
   mark at 0xC55 is set; when the turn is done it goes to the next step, the first time starting motion 3 and setting
   the mark. */
void func_00676C90(ActorF2 *a) {
    s16 step;

    a->unkC9E = 1;
    if (a->unkC55 != 0) {
        tick_actor_animation_tracks_candidate(a, D_249308);
        step = a->unkBF6 * 3;
    } else {
        tick_actor_animation_tracks_candidate(a, 1.0f);
        step = a->unkBF6;
    }
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], step) != 0) {
        a->act[2]++;
        if (a->unkC55 == 0) {
            func_00678E60(a, 3, 0);
        }
        a->unkC55 = 1;
    }
}

/* Chase step: plays its motion at the chase speed and counts the timer at each end of it, starting the stored motion
   after motion 3. It moves to the next step when the target is within 100 units and half the angle at 0xCA8, when the
   timer is spent, when its goal at 0xC60 is within 50, or when flag 0x800 at 0xCB0 is gone. */
void func_00676D50(ActorF2 *a) {
    f32 dist;
    f32 dx;
    f32 dz;
    s16 limit;

    if (f2_func_00687AD0(a) == 0) {
        if ((s8)tick_actor_animation_tracks_candidate(a,
                                                      a->unkC5C * D_006F4DC4[((ActorAltF2 *)a)->unkBB9].speed) == 1) {
            a->unkE = a->unkE - 1;
            if (a->unk520 == 3) {
                func_00678E60(a, a->unkC, 0);
                activate_actor_animation_track_banks(a);
            }
        }
        if (a->unkC57 != 0) {
            dx = a->unkC60[0] - a->pos[0];
            dz = a->unkC60[2] - a->pos[2];
            dist = func_00341860(dx * dx + dz * dz);
        } else {
            dist = 51.0f;
        }
        limit = (u32)a->unkCA8 >> 1;
        if ((a->unkBF4 >= -limit && a->unkBF4 <= limit && a->unkBEC < 100.0f) || a->unkE <= 0 || dist <= 50.0f) {
            a->act[2]++;
        } else if (!(a->unkCB0 & 0x800)) {
            a->act[2]++;
        }
    }
}

/* Action handler: slows the animation by D_249310 a frame down to 1.0; hands over to the category control handler when
   the animation has ended often enough (timer at 0xE) or the mark at 0xD5D is set. */
void func_00676F20(ActorF2 *a) {
    f32 speed;

    speed = a->unkC5C - D_249310;
    a->unkC5C = speed;
    if (speed <= 1.0f) {
        a->unkC5C = 1.0f;
    }
    if (f2_func_00687AD0(a) == 0) {
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkC5C) == 2) {
            if (--a->unkE <= 0) {
                route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            }
        } else if (((ActorAltF2 *)a)->unkD5D != 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        }
    }
}

/* Walks the enemy toward its goal at 0xC60: goes to action 1 step 0x12 when the door ahead (probed 100 units out at
   height 110) is in lock state 1, and picks the next action when it is within 50 of the goal. */
void f2_func_00677320(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 probe;

    tick_actor_animation_tracks_candidate(a, D_249238);
    if (f2_func_00687AD0(a) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
        probe.x = 0.0f;
        probe.y = 110.0f;
        probe.z = 100.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, &probe, a->rot[1], &hit, &normal) == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0x12);
            return;
        }
        if (func_00615C30(a->unkC60, a->pos, 50.0f) != 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        }
    }
}

/* Step at a door: while the door ahead (probed 150 units out at height 110) is in lock state 1 it keeps the enemy
   within 40 of the point at 0xC60 and lets f2_func_00687AD0 look for a target after each pass of the motion. Once the
   door is in another state it starts motion 0x34 on the next step. */
void func_006775C0(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;

    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) != 2 || f2_func_00687AD0(a) == 0) {
        off.x = 0.0f;
        off.y = 110.0f;
        off.z = 150.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, &off, a->rot[1], &hit, &normal) != 1) {
            a->act[2]++;
            a->unk115 |= 1;
            func_00678E60(a, 0x34, 0);
            activate_actor_animation_track_banks(a);
            return;
        }
        move_actor_by_rotated_offset(a, 40.0f, a->unkC60, D_007267C8);
    }
}

/* First step of a straight chase: like func_00675CC0 at speed 1.5, except that after state 1 step 0x13 it goes on with
   step 2 and takes the target's own position as its goal. */
void func_00677710(ActorF2 *a) {
    s8 motion;

    a->unkC5C = 1.5f;
    if (a->unkBFC == 1 && a->unkBFD == 0x13) {
        a->act[2] = 2;
        tick_actor_animation_tracks_candidate(a, a->unkC5C * D_006F4DC4[((ActorAltF2 *)a)->unkBB9].speed);
        *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorF2 *)a->target)->pos;
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
        return;
    }
    motion = D_006E5230[a->unkBC4 * 8 + a->unkC];
    a->unkD7A = motion;
    if (motion == 2) {
        a->act[2] = 2;
        func_00678E60(a, a->unkD7A, 0);
        activate_actor_animation_track_banks(a);
        a->unkC55 = 0;
    } else {
        a->act[2]++;
        func_00678E60(a, 3, 0);
        activate_actor_animation_track_banks(a);
        a->unkC55 = 1;
    }
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 0);
}

/* Step of an enemy shaken off: from the frame at 0x10 on it loses 500 health once (down to 1 at the least) with a
   visual effect. When the motion ends it enters state 4 step 1 after answer 5 (byte 0xB36), otherwise it picks the next
   action. */
void func_00679B60(ActorF2 *a) {
    a->unk546 &= 0xFFDF;
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        if (a->unkB36 == 5) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 1);
            return;
        }
        select_actor_action_one_variant_from_session_mode_zero_candidate(a);
        a->unkCB0 &= ~0x2000;
        return;
    }
    if (a->unk10 != 0 && !(a->unk1E4 < (f32)a->unk10)) {
        a->unk10 = 0;
        a->unk540 -= 0x1F4;
        if (a->unk540 <= 0) {
            a->unk540 = 1;
        }
        emit_type_one_visual_effect(a);
    }
}

/* The same grab step as func_00679520 with its own place beside the target. */
void func_00679E00(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    a->unkC9E = 1;
    if (target->unk54B == 0xB0) {
        a->act[2]++;
        func_00678E60(a, 0x1D, 0);
        off = D_00726AA0;
        flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        func_003404F0(&off, (Vec3 *)target->pos, &off);
        func_00340560((Vec3 *)((ActorAltF2 *)a)->unkCC, &off, (Vec3 *)a->pos);
        a->unkC = 5;
        target->unkB36 = 0x62;
        a->unkD05 = 0;
        return;
    }
    if (--a->unk10 <= 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(a);
        a->unkCB0 &= ~0x2000;
    }
}

/* The same step as func_00679640, after func_00679E00. */
void func_00679F20(ActorF2 *a) {
    s16 left;

    left = a->unkC;
    if (left > 0) {
        a->unkC = left - 1;
        a->pos[0] += ((ActorAltF2 *)a)->unkCC[0] / 5.0f;
        a->pos[2] += ((ActorAltF2 *)a)->unkCC[2] / 5.0f;
    }
    a->unkC9E = 1;
    if (a->unkB36 == 6) {
        a->act[2] = 6;
        func_00678E60(a, 0x20, 0);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        a->act[2]++;
        a->unkE = 4;
        a->unk10 = 0;
        func_00678E60(a, 0x1F, 0);
        activate_actor_animation_track_banks(a);
    }
}

/* Grab step: keeps the enemy at its place beside the target and follows the target's answer (byte 0xB36): 5 enters
   state 3 step 5, 3 starts motion 0x28 turned toward the target, 4 and 6 go to step 6 with motion 0x20. Otherwise
   motions 0x1E and 0x1F take turns until the count at 0xE runs out; then it answers the target with 0x63 and goes to
   step 6. */
void f2_func_0067A010(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726AA0;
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
            target->unkB36 = 0x63;
            func_00678E60(a, 0x20, 0);
        } else if (a->unkE & 1) {
            func_00678E60(a, 0x1E, 0);
        } else {
            func_00678E60(a, 0x1F, 0);
        }
    }
}

/* The same holding step as func_00679990, for the grab that func_00679E00 starts. */
void func_0067A270(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726AD0;
    flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] = target->pos[0] + off.x;
    a->pos[2] = target->pos[2] + off.z;
    if (a->unkB36 == 5) {
        a->act[0] = 3;
        a->act[1] = 5;
        a->act[2] = 0;
        a->act[3] = 0;
        a->unk10 = 0x64;
        a->unkE = 1;
    } else if (a->unkB36 == 4) {
        a->act[2] = 6;
        func_00678E60(a, 0x2B, 0);
        return;
    } else if (a->unkB36 == 6) {
        a->act[2] = 6;
        func_00678E60(a, 0x2E, 0);
    } else if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            a->act[2] = 7;
            target->unkB36 = 2;
            func_00678E60(a, 0x2D, 0);
            return;
        }
        if (a->unkE & 1) {
            func_00678E60(a, 0x29, 0);
        } else {
            func_00678E60(a, 0x2A, 0);
        }
        activate_actor_animation_track_banks(a);
    }
}

/* The same step as func_00679B60, for the grab that func_00679E00 starts. */
void func_0067A440(ActorF2 *a) {
    a->unk546 &= 0xFFDF;
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        if (a->unkB36 == 5) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 1);
            return;
        }
        select_actor_action_one_variant_from_session_mode_zero_candidate(a);
        a->unkCB0 &= ~0x2000;
        return;
    }
    if (a->unk10 != 0 && !(a->unk1E4 < (f32)a->unk10)) {
        a->unk10 = 0;
        a->unk540 -= 0x1F4;
        if (a->unk540 <= 0) {
            a->unk540 = 1;
        }
        emit_type_one_visual_effect(a);
    }
}

/* Grab step: waits for the target to reach state 0xB0 (byte 0x54B), then starts motion 0x24 beside the target and
   answers it with 0x62. When the timer at 0x10 runs out first, it enters state 1 step 0x19. */
void func_0067A7E0(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    off = D_00726B08;
    if (target->unk54B == 0xB0) {
        a->act[2]++;
        func_00678E60(a, 0x24, 0);
        flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        a->pos[0] = target->pos[0] + off.x;
        a->pos[2] = target->pos[2] + off.z;
        target->unkB36 = 0x62;
        a->unkD05 = 0;
        return;
    }
    if (--a->unk10 <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0x19);
        a->unkCB0 &= ~0x2000;
    }
}

/* Attack step: answer 1 (byte 0xB36) that func_0057E600 accepts starts the grab, with a sound and state 2 step 0 or 1
   by the side the target is on (0xB37). Without an answer it enters state 1 step 6 when the motion ends and goes to the
   next step once it has turned to the heading at 0x10. */
void func_0067AF20(ActorF2 *a) {
    if (a->unkB36 == 1) {
        if (func_0057E600(a) != 0) {
            request_spatial_actor_sound_bank12(a, 0xE, 0);
            a->unkC9E = 1;
            a->unkCB0 |= 0x2000;
            if (a->unkB37 == 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 0);
            } else {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 1);
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 6);
        return;
    }
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0x800) != 0) {
        a->act[2]++;
    }
}

/* The same attack step at the speed from D_006F4DC8, without the turn; it picks the next action when the motion
   ends. */
void func_0067B030(ActorF2 *a) {
    if (a->unkB36 == 1) {
        if (func_0057E600(a) != 0) {
            request_spatial_actor_sound_bank12(a, 0xE, 0);
            a->unkC9E = 1;
            a->unkCB0 |= 0x2000;
            if (a->unkB37 == 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 0);
            } else {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 1);
            }
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC8[((ActorAltF2 *)a)->unkBB9].speed);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, D_006F4DC8[((ActorAltF2 *)a)->unkBB9].speed) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(a);
    }
}

/* Waits for the target to reach state 0xB0 (byte 0x54B), then starts motion 0x3B at an offset from the place of its
   enemy set and answers the target with 0x62. When the timer at 0x10 runs out first, it enters state 2 step 7. */
void func_0067B6B0(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    if (target->unk54B == 0xB0) {
        a->act[2]++;
        func_00678E60(a, 0x3B, 0);
        off = D_006E5568;
        flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        a->pos[0] = off.x + (f32)D_0071A030[a->unkBB0].pos[0];
        a->pos[2] = off.z + (f32)D_0071A030[a->unkBB0].pos[2];
        target->unkB36 = 0x62;
        return;
    }
    if (--a->unk10 <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 7);
        a->unkCB0 &= ~0x2000;
    }
}

/* Moves the enemy by a fixed offset turned to its heading while its motion plays; when the motion ends, raises flag 1
   of its set and enters state 4 step 8. */
void func_0067BBD0(ActorF2 *a) {
    Vec3 off;
    u8 row;

    a->unkC9E = 0;
    a->unk32 = 0xFF;
    off = D_00726B98;
    flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] += off.x;
    a->pos[2] += off.z;
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        refresh_actor_control_and_store_explicit_substate_candidate(a, 8);
        row = a->unkBB0;
        D_0071A030[row].unk45 = 1;
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 8);
        a->unkCB0 &= ~0x2000;
    }
}

/* Action handler of a fall: clears flag 8 of the enemy's set. Step 0 starts motion 0x11 from frame 16; step 1 plays it
   and goes to state 4, step 0xB when f2_func_00688010 says so and step 2 otherwise, and runs func_00687210 after frame
   100 when byte 0xD5D is set. Without health it also sets flags 0x201 at 0xCB0 and byte 0x32. */
void func_0067C5D0(ActorF2 *a) {
    u8 slot;

    if (a->unk540 <= 0) {
        a->unkCB0 |= 0x201;
        a->unk32 = 0xFF;
    }
    slot = a->unkBB0;
    D_0071A030[slot].unk45 &= 0xF7;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_00679280(a, 0x11, 0, 16.0f);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (f2_func_00688010(a) != 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xB);
            } else {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 2);
            }
        } else if (((ActorAltF2 *)a)->unkD5D != 0 && !(a->unk1E4 <= 100.0f)) {
            func_00687210(a, 1, 0);
        }
        break;
    }
}

/* The same steps as func_0067C5D0, with motion 0x11 from its first frame. */
void func_0067C710(ActorF2 *a) {
    u8 slot;

    if (a->unk540 <= 0) {
        a->unkCB0 |= 0x201;
        a->unk32 = 0xFF;
    }
    slot = a->unkBB0;
    D_0071A030[slot].unk45 &= 0xF7;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_00678E60(a, 0x11, 0);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (f2_func_00688010(a) != 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xB);
            } else {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 2);
            }
        } else if (((ActorAltF2 *)a)->unkD5D != 0 && !(a->unk1E4 <= 100.0f)) {
            func_00687210(a, 1, 0);
        }
        break;
    }
}

/* Action handler: steps 0 and 1 start motion 0x12 or 0x13 and go to step 5; step 5 shrinks the actor's height scale
   and, once it reaches the limit, hides the actor, restores its full health and its kind's scale and moves it to a
   random one of four spots; step 6 counts down, then shows the actor, starts the attached effect and enters action
   1. */
void func_0067DBA0(ActorF2 *a) {
    f32 base;
    SpawnSpot *spot;

    D_0071A030[a->unkBB0].unk45 &= 0xF7;
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0:
        a->act[2] = 5;
        func_00678E60(a, 0x12, 0);
        activate_actor_animation_track_banks(a);
        func_006050D0(a);
        break;
    case 1:
        a->act[2] = 5;
        func_00678E60(a, 0x13, 0);
        activate_actor_animation_track_banks(a);
        func_006050D0(a);
        break;
    case 5:
        a->unkB8 = a->unkB8 - D_249310;
        if (a->unkB8 <= D_24918C) {
            a->act[2]++;
            a->visible = 0;
            a->unk540 = a->unk542;
            base = read_category_resource_float_at_bba_index(a);
            a->unkBC = base;
            a->unkB8 = base;
            a->unkB4 = base;
            spot = &D_00725C00[random_number(1) & 3];
            *(Vec3 *)a->pos = spot->pos;
            a->unkC = 2;
        }
        tick_actor_animation_tracks_candidate(a, 0.0f);
        break;
    case 6:
        if (--a->unkC < 0) {
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            ((ActorAltF2 *)a)->unkBBB = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0);
        }
        break;
    }
}

/* Action handler of an enemy that appears later: step 0 keeps it hidden until its set's byte 0x2E is raised, then sets
   a timer of as many seconds as the set's byte 0x41 says and publishes the action record; step 1 counts it down and
   shows the enemy with the attached effect and motion 6; step 2 goes to state 4 step 0xC after four passes of the
   motion. */
void func_0067FEE0(ActorF2 *a) {
    s16 left;
    u8 who;
    s16 delay;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkBBD = 1;
    switch (a->act[2]) {
    case 0:
        a->visible = 0;
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            who = a->unkBB0;
            delay = D_0071A030[who].unk41;
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1, delay, who);
        }
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            a->act[2]++;
            a->unkE = 4;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            func_00678E60(a, 6, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            left = a->unkE - 1;
            a->unkE = left;
            if (left <= 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xC);
            }
        }
        break;
    }
}

/* Action handler of an enemy that appears later: step 0 keeps it hidden until its set's byte 0x2E is raised, then sets
   a timer of as many seconds as the set's byte 0x41 says and publishes the action record; step 1 counts it down, then
   shows the enemy and picks its first action. */
void func_00680080(ActorF2 *a) {
    s16 left;
    s16 secs;
    u8 slot;

    a->visible = 0;
    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkBBD = 1;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2]++;
            slot = a->unkBB0;
            secs = D_0071A030[slot].unk41;
            a->unkE = secs * 60 / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 0, secs, slot);
        }
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    }
}

/* Step of an enemy that looks for a door: probes a 50 unit sphere 70 units ahead. When something is there (0xAB8), kind
   7 moves to the next step with motion 3 and a timer of 120 ticks over D_24B1D0; any other kind picks the next
   action. */
void func_00683550(ActorF2 *a) {
    Vec3 mark;
    Vec3 forward;

    mark.x = 0.0f;
    mark.y = 0.0f;
    mark.z = 70.0f;
    Thing_RotateVector(a, &mark.x, &forward.x);
    mark.x = a->pos[0] + forward.x;
    mark.y = a->pos[1] + forward.y;
    mark.z = a->pos[2] + forward.z;
    func_005AE270(50.0f, &mark.x, a, 8);
    if (a->unkAB8 != 0) {
        switch (a->unkAB9) {
        case 7:
            a->act[2]++;
            a->act[3] = 0;
            func_00678E60(a, 3, 0);
            activate_actor_animation_track_banks(a);
            a->unkE = 0x78 / D_24B1D0;
            a->unkD92 = 1;
            a->unk32 = 0xFF;
            break;
        default:
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            break;
        }
    }
}

/* Step of leaving through a door: waits out the timer, then looks up the other side of the door at 0xAD0 and goes there
   through func_00687650. Without an other side it enters state 7 step 2, and with a zero bank it picks another
   action. */
void func_00683670(ActorF2 *a) {
    u8 bank;
    u8 node;
    u8 unused;

    a->unk546 = 0xF;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    if (--a->unkE <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(a->unkAD0 + 0x10, &bank, &node,
                                                                           &unused) == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 7, 2);
            return;
        }
        if (bank == 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            return;
        }
        func_00687650(a, node, (void *)(u8)(a->unkAD0 + 0x10));
    }
}

/* Entrance step: sets the timer from D_00726CF0 by the halfword at 0x3E of its set, starts motion 0x1B from frame 22,
   attaches contact descriptor 0x93 and picks the scene program for the set's byte 0x24. */
void func_00684150(ActorF2 *a) {
    a->act[2]++;
    a->unk54F = 1;
    a->unkD92 = 1;
    a->unkE = D_00726CF0[D_0071A06E[a->unkBB0].val];
    func_00679280(a, 0x1B, 0, 22.0f);
    a->unk115 &= 0xFE;
    attach_contact_descriptor_from_three_banks_to_owner_packet(a, 0x93, 1);
    choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(a, D_0071A030[a->unkBB0].unk23[1]);
}

/* Entrance step of an enemy coming out of a door: shows it with the attached effect (and the growing model when its set
   has flag 8), puts it at the place and heading at 0xABC and 0xAC8 and starts motion 3 with a timer from D_00726CF0. */
void func_00684390(ActorF2 *a) {
    a->act[2]++;
    a->visible = 1;
    construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
    if (D_0071A030[a->unkBB0].unk45 & 8) {
        create_three_model_works(a, 3);
    }
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (u8)(D_0071A030[a->unkBB0].unk23[1] - 0x10),
                                                                         a);
    a->rot[1] = a->unkAC8;
    *(Vec3 *)a->pos = *(Vec3 *)a->unkABC;
    a->unkD94 = 0;
    func_00678E60(a, 3, 0);
    activate_actor_animation_track_banks(a);
    a->unkE = D_00726CF0[D_0071A06E[a->unkBB0].val];
}

/* Entrance action handler: step 0 shows the enemy with the attached effect and motion 3, sets its set's halfword at
   0x3E to the set's byte 0x41 modulo 8 and takes the timer from D_00726D80 by it; step 1 plays the motion and picks the
   first action when the timer runs out. */
void func_00684680(ActorF2 *a) {
    s16 left;
    s32 row;

    a->unk546 = 0xD;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
        func_00679370(a, 3, 0);
        activate_actor_animation_track_banks(a);
        row = a->unkBB0 * 0x60;
        *(s16 *)((u8 *)D_0071A06E + row) = D_0071A071[row] % 8;
        a->unkE = D_00726D80[D_0071A06E[a->unkBB0].val];
        reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    }
}

/* Entrance action handler: step 0 shows the enemy with the attached effect and starts motion 0x14; motions 3 and 0x37
   follow, and after them it goes to state 4 step 0xC. */
void func_006847D0(ActorF2 *a) {
    a->unk546 = 5;
    a->unkBBD = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
        clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
        func_00679370(a, 0x14, 0);
        a->unkC55 = 0;
        reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_00678E60(a, 3, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_00678E60(a, 0x37, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xC);
        }
        break;
    }
}

/* Entrance action handler: step 0 shows the enemy with the attached effect and motion 6; step 1 goes to state 4 step
   0xC after four passes of the motion. */
void func_00684B40(ActorF2 *a) {
    s16 left;

    a->unk546 = 5;
    a->unkBBD = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
        clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
        a->unkE = 4;
        func_00679370(a, 6, 0);
        activate_actor_animation_track_banks(a);
        reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            left = a->unkE - 1;
            a->unkE = left;
            if (left <= 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xC);
            }
        }
        break;
    }
}

/* Action handler: probes the point (0, 110, 120) from the actor's heading; when it hits something the actor enters
   action 1 step 0x12, otherwise step 0 or 10 at random. */
void func_00684D10(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;

    off.y = 110.0f;
    off.x = 0.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, &off, a->rot[1], &hit, &normal) == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0x12);
        return;
    }
    if (random_number(1) & 1) {
        ((ActorAltF2 *)a)->unkBB8 = 0;
    } else {
        ((ActorAltF2 *)a)->unkBB8 = 0xA;
    }
    a->act[0] = 1;
    /* match: through the member the compiler reuses the stored value; the original reads it back. */
    a->act[1] = *(u8 *)((s32)a + 0xBB8);
    func_006782F0(a);
    publish_actor_category_dependent_c36_event_selector_candidate(a, 0);
}

/* Action handler: probes the point (0, 110, 120) from the actor's heading; when it hits something the actor enters
   action 1 step 0x12, otherwise step 0 or 10 at random. */
void func_00684F40(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;

    off.y = 110.0f;
    off.x = 0.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, &off, a->rot[1], &hit, &normal) == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0x12);
        return;
    }
    if (random_number(1) & 1) {
        ((ActorAltF2 *)a)->unkBB8 = 0;
    } else {
        ((ActorAltF2 *)a)->unkBB8 = 0xA;
    }
    a->act[0] = 1;
    /* match: through the member the compiler reuses the stored value; the original reads it back. */
    a->act[1] = *(u8 *)((s32)a + 0xBB8);
    func_006782F0(a);
    publish_actor_category_dependent_c36_event_selector_candidate(a, 0);
}

/* Picks the next idle step: state 1 step 0x12 when the door ahead (probed 120 units out at height 110) is in lock state
   1; otherwise step 0 or 1 at random, or 0 or 0x20 when byte 0xBB2 is set. */
void func_00685070(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;

    off.y = 110.0f;
    off.x = 0.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, &off, a->rot[1], &hit, &normal) == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0x12);
        return;
    }
    if (a->unkBB2 != 0) {
        if (random_number(1) & 1) {
            ((ActorAltF2 *)a)->unkBB8 = 0;
        } else {
            ((ActorAltF2 *)a)->unkBB8 = 0x20;
        }
    } else if (random_number(1) & 1) {
        ((ActorAltF2 *)a)->unkBB8 = 1;
    } else {
        ((ActorAltF2 *)a)->unkBB8 = 0;
    }
    a->act[0] = 1;
    a->act[1] = *(u8 *)&a->unkBB8; /* match: the member unkBB8 of the other view adds four instructions */
    func_006782F0(a);
    publish_actor_category_dependent_c36_event_selector_candidate(a, 0);
}

/* Picks the next action when there is a target: state 2 step 0xC if func_00687720 allows it and the enemy notices the
   target within 150; otherwise state 1 step 4 when it is well aware of the target (4000 or more in the table at 0xC00)
   and step 0 when not. */
void func_006854E0(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if (target != NULL) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        a->act[2] = 0;
        a->act[3] = 0;
        if (func_00687720(a) != 0 && Thing_Notices(a, target, 0x10000, a->unkD6D, 150.0f) != 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 0xC);
            return;
        }
        /* match: integer sum with an identity inline, for the original's operand order */
        if (target != NULL && *(s16 *)(a->unkC43 * 2 + (a->unkC42 * 0x14 + IdS32((s32)a)) + 0xC00) >= 0xFA0) {
            func_00615C30(target->pos, a->pos, 150.0f); /* the original drops the answer */
            a->act[0] = 1;
            a->act[1] = 4;
        } else {
            a->act[0] = 1;
            a->act[1] = 0;
        }
        func_006782F0(a);
        publish_actor_category_dependent_c36_event_selector_candidate(a, 0);
    }
}

/* Picks the next action toward the target. While the enemy is hardly aware of it (below 4000 in the table at 0xC00)
   that is state 1 step 0x19; otherwise, unless f2_func_00687AD0 takes over, step 0x1C within 150 units and 0x1B
   beyond. */
void func_00685810(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if (target != NULL) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        a->act[2] = 0;
        a->act[3] = 0;
        /* match: integer sum with an identity inline, for the original's operand order */
        if (*(s16 *)(a->unkC43 * 2 + (a->unkC42 * 0x14 + IdS32((s32)a)) + 0xC00) < 0xFA0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0x19);
            return;
        }
        if (f2_func_00687AD0(a) == 0) {
            if (func_00615C30(target->pos, a->pos, 150.0f) != 0) {
                a->act[0] = 1;
                a->act[1] = 0x1C;
            } else {
                a->act[0] = 1;
                a->act[1] = 0x1B;
            }
            func_006782F0(a);
            publish_actor_category_dependent_c36_event_selector_candidate(a, 0);
        }
    }
}

/* Action handler: picks a random id from one of two lists (by the byte at 0xB37), turns it into a variant (0x12D,
   0x12E, 0x136, 0x137: 0 to 3) and starts step 0 with it. */
void func_00686D10(ActorF2 *a) {
    IdList first;
    IdList second;
    s32 dir;

    if (a->unkB37 == 0) {
        first = D_249E00;
        dir = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(a, &first);
    } else {
        second = D_249E08;
        dir = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(a, &second);
    }
    switch (dir) {
    case 0x12D:
        dir = 0;
        break;
    case 0x137:
        dir = 3;
        break;
    case 0x12E:
        dir = 1;
        break;
    case 0x136:
        dir = 2;
        break;
    }
    a->act[1] = 0;
    a->act[3] = dir;
}
