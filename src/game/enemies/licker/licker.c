/* BOTH GAMES | game > enemies > licker > licker.c */
/* Licker (type 0).
 *
 * t->unkBA3 says what it holds on to: 0 the floor, 1 a wall, 2 the ceiling. Its actions are in D_006DBBA0: 1 moving
 * (steps in D_006DBBC0), 2 attacking (steps in jtbl_006DBC20), 3 hurt (steps in jtbl_006DBC30), 4 down or
 * dead (steps in jtbl_006DBC50), 5 hidden until its enemy set may start (steps in jtbl_006DBC80). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "talkcond.h"
#include "zone.h"
#include "options.h"
#include "task.h"

extern void (*D_006DBBC0[])(Thing *t); /* the steps of action 1 */
extern Vec3 D_006F4DC4[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void route_actor_61c3e0_health_or_motion_completion_candidate(Thing *t);
void route_actor_61c3e0_secondary_zero_or_four_by_health_candidate(Thing *t);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);
s32 Thing_PickTarget(Thing *t, s32 a);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
void activate_actor_animation_track_banks(Thing *t);
s32 S16_ClampAbs(s16 v, s16 lim);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s32 motion, f32 start,
                                                                              f32 blend);

extern u8 D_00386310[]; /* per enemy set: a timer (0xFF: off) */
void func_006050D0(Thing *t);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
extern u8 D_0023BF7C;
s16 func_00603480(void);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 p);
void seed_actor_61c3e0_phase_variant_by_action_and_bearing_candidate(Thing *t);

/* The licker's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xAC];
    f32 fallSpeed;           /* 0xAC */
    u8 padB0[VER(0xD00, 0xD18) - 0xB0];
    f32 normal[3];           /* 0xD00 (File 2: 0xD18): the normal of the surface it holds on to */
    u8 padD0C[VER(0xD28, 0xD40) - VER(0xD0C, 0xD24)];
    f32 unkD28;              /* 0xD28 (File 2: 0xD40) */
} Licker;

void func_3404F0(f32 *out, f32 *a, f32 *b);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* A character's motion layer (0x20 bytes from 0x1E4). */
typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} ObjLayer;

typedef struct {
    f32 x, y, z;
} Vec3f;

/* The model's root bone: 0x70 its motion this frame. */
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;        /* 0x70 */
} AnimRoot;

/* What a character's model animates with: the animation and its root bone. */
typedef struct {
    void *anim;
    AnimRoot *root;     /* 0x4 */
} ObjAnim;
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, u16 layer, f32 speed, s32 which);

/* Action 1. Looks at the players and the enemies (further and all round from the ceiling), picks a target in steps 4 to
   14, shows the licker on the first frame of a step and runs the step. */
void dispatch_actor_61c3e0_primary_one(Thing *t) {
    f32 d;
    s32 a;
    s32 k;

    if (t->unkBA3 == 2) {
        d = 200.0f + ((Licker *)t)->unkD28;
        a = 0xFFFF;
    } else {
        d = t->unkBD0;
        a = t->unkC8C;
    }
    func_00604750(t, t->unkBCC, a, d, 0x10);
    if (t->act[1] >= 4 && t->act[1] < 15) {
        Thing_PickTarget(t, 250);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_006DBBC0[t->act[1]](t);
    k = t->act[1];
    if ((k >= 0 && k <= 2) || k == 0xD) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC37);
    }
}

/* Action 1, step 11. Backs away from its target (motion 7), steering clear of edges and walls, until its wait is over,
   then picks the next action. */
void func_005EC6A0(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        } else {
            t->rot[1] = t->rot[1] + S16_ClampAbs(t->unkBD8 + 0x8000, t->unkBDC);
            steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC4[t->unkBA1].x);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_3_f2.c. */
/* Action 1, step 17 (File 2: step 14). Walks on (motion 7) until it has reached the ceiling, then idles. */
void func_005ED1A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unkBA3 == 2) {
            select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC4[t->unkBA1].x);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Action 3, step 1. Plays motion 0x22, then gets over the hit or goes down. */
void tick_actor_61c3e0_primary_three_motion22(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_61c3e0_health_or_motion_completion_candidate(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_3_f2.c. */
/* Action 3, step 2. Plays motion 0x23, then goes down (action 4). */
void tick_actor_61c3e0_primary_three_motion23(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x23, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 0);
        }
        break;
    }
}

/* Action 4, step 3. Lies there (motion 0x2C) until its wait is over, then gets up (step 1). A dead one waits for its
   set's timer. From act[2] 5 it lies there at once. */
void tick_actor_61c3e0_primary_four_motion2c(Thing *t) {
    s16 n;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        func_006050D0(t);
        if (t->unkE < 0 || t->hp <= 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (D_00386310[t->set] == 0xFF) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Action 4, step 4. Plays motion 0x2D, then lies there or is dead. */
void tick_actor_61c3e0_primary_four_motion2d(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x2D, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_61c3e0_secondary_zero_or_four_by_health_candidate(t);
        }
        break;
    }
}

/* Action 4, step 7. Lies there (motion 0x30) until its wait is over, then gets up (step 5). A dead one waits for its
   set's timer. From act[2] 5 it lies there at once. */
void tick_actor_61c3e0_primary_four_motion30(Thing *t) {
    s16 n;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x30, 0.0f);
        activate_actor_animation_track_banks(t);
        func_006050D0(t);
        if (t->unkE < 0 || t->hp <= 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 5);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (D_00386310[t->set] == 0xFF) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 5);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x30, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_f2.c. */
/* Action 5, step 5. Hides the licker and takes it out of play. */
void hide_actor_with_flags(Thing *t) {
    t->unk54A |= 0x1F;
    t->unkBA5 = 1;
    t->unkC82 = 1;
    t->visible = 0;
}

/* Goes on from falling down at step 0 or 4 of action 4: to step 2 or 6 without health, else to step 3 or 7. */
void route_actor_61c3e0_secondary_zero_or_four_by_health_candidate(Thing *t) {
    if (t->hp <= 0) {
        if (t->act[1] == 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 2);
        } else if (t->act[1] == 4) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 6);
        }
    } else {
        if (t->act[1] == 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 3);
        } else if (t->act[1] == 4) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 7);
        }
    }
}

/* Picks the variant of a step (act[3]): at random, by the side its target is on, or 2 in action 3 step 0 after one of
   six motions. */
/* match: the action-two and action-three seeds end in `return`, which makes the original's jump to the end (and its
   kept action byte). */
void seed_actor_61c3e0_phase_variant_by_action_and_bearing_candidate(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 3:
            t->act[3] = random_number(1) & 1;
            break;
        case 7:
            if (t->unkBD8 < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 9:
            if (t->unkBD8 < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 10:
            if (t->unkBD8 > 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 12:
            if (t->unkBD8 < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        }
    } else {
        if (t->act[0] == 2) {
            if (t->act[1] == 0) {
                t->act[3] = random_number(1) & 1;
                return;
            }
        }
        if (t->act[0] == 3) {
            if (t->act[1] == 0) {
                s32 m = t->unk520;

                if (m == 4 || m == 5 || m == 0x1A || m == 0x1B || m == 0x1D || m == 0x1E) {
                    t->act[3] = 2;
                    return;
                }
                t->act[3] = random_number(1) & 1;
                return;
            }
        }
        if (t->act[0] == 4) {
            if (t->act[1] == 3 || t->act[1] == 7) {
                t->act[3] = random_number(1) & 7;
            }
        }
    }
}

/* Sets the timers a step starts with, then picks its variant. Lying down (action 4, steps 3 and 7) takes longer or
   shorter by the difficulty, and has no end (-1) for a dead licker. */
void func_005F0900(Thing *t) {
    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
        case 5:
            t->unkE = (random_number(1) % 480 + 120) / D_0023BF7C;
            break;
        case 2:
            t->unkE = (random_number(1) & 1) + 2;
            break;
        case 3:
            t->unkE = (random_number(1) % 15 + 15) / D_0023BF7C;
            break;
        case 4:
        case 10:
            t->unkE = (random_number(1) % 30 + 30) / D_0023BF7C;
            break;
        case 6:
        case 11:
        case 13:
            t->unkE = (random_number(1) % 60 + 60) / D_0023BF7C;
            break;
        case 7:
        case 9:
        case 12:
            t->unkE = (random_number(1) % 180 + 120) / D_0023BF7C;
            break;
        case 19:
            t->unkE = (random_number(1) % 180 + 120) / D_0023BF7C;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 3 || t->act[1] == 7) {
            if (t->hp > 0) {
                t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(
                    t, t->unkC2A);
            } else {
                t->unkE = -1;
            }
        }
        break;
    }
    seed_actor_61c3e0_phase_variant_by_action_and_bearing_candidate(t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_12_f2.c. */
/* Keeps it on its surface: looks 50 out from it and 100 into it and moves the licker onto the point hit, when that has
   bits 0 and 20 of its kind set. */
void snap_actor_to_surface(DrawObjFull *o) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    f32 from[3];
    Licker *licker = (Licker *)o;

    from[0] = o->unk38[0] + 50.0f * licker->normal[0];
    from[1] = o->unk38[1] + licker->normal[1];
    from[2] = o->unk38[2] + 50.0f * licker->normal[2];
    to[0] = o->unk38[0] - 100.0f * licker->normal[0];
    to[1] = o->unk38[1] - licker->normal[1];
    to[2] = o->unk38[2] - 100.0f * licker->normal[2];
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            from, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        func_3404F0(o->unk38, hit, licker->normal);
        *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    }
}

/* Starts a jump: keeps its speed and gravity and sets unkE to how many frames it takes to come down height below. */
void set_ballistic_timer(Thing *t, f32 height, f32 speed) {
    f32 accel = (f32)(u32)D_0023BF7C;

    ((Licker *)t)->fallSpeed = speed;
    t->unkD0 = accel;
    t->unkE = (s32)((speed + func_00341860(speed * speed + 2.0f * accel * height)) / accel);
    if (t->unkE == 0) {
        t->unkE = 1;
    }
}

/* A frame of o's motion with two layers at speed: both layers advance, layer 0 is mixed in by
   its blend position, and the pose is rebuilt; the result is layer 0's. */
u8 tick_related_actor_blended_motion(DrawObjFull *o, f32 speed) {
    u8 r;

    dispatch_actor_category_cleanup_candidate(o, speed);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 1);
    advance_actor_animation_track_and_extract_motion_candidate(o, 1, speed);
    r = advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 0);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, ((ObjLayer *)&o->unk1E4)->blendPos,
                                                              1.0f - ((ObjLayer *)&o->unk1E4)->blendPos);
    consume_model_root_translation_delta(o, *(ObjAnim **)o->model);
    return r;
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_3_f2.c. */
/* Starts the motion of a licker that has just been set up: lying down in action 4 (0x2C in step 3, else 0x30), else
   0. */
void initialize_actor_61c3e0_motion(Thing *t) {
    f32 z = 0.0f;

    if (t->act[0] == 4) {
        if (t->act[1] == 3) {
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x2C, z, z);
        } else {
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x30, z, z);
        }
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, z, z);
    }
    activate_actor_animation_track_banks(t);
}
