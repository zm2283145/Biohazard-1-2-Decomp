/* FILE 2 ONLY | game > enemies > zombie > zombie_11_f2.c */
/* Zombie (type 1). */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_f2.h"
#include "actord.h"
#include "actorm.h"
#include "enemy.h"
#include "ver.h"

void func_005E90D0(Thing *t, s32 act, s32 step);
void func_005E94F0(Thing *t, s32 a, s32 b);
s8 tick_actor_animation_tracks_candidate(Thing *o, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void Nav_GetNodePos(u8 *route, u8 node);
void activate_actor_animation_track_banks(Thing *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 flGetHierarchySI(const f32 *pos, s8 group);
s32 func_00605BB0(Thing *t, u8 a);
void func_00679370(Thing *t, s32 motion, s8 mode);
void bind_cached_target(Thing *t, u8 target);
void func_00688410(Thing *t);
void func_00688440(Thing *t, s32 a);
void func_005E8D90(Thing *t);
void func_005E8EF0(Thing *t);
void func_00615C90(Thing *t);
extern s32 D_003135F0[];    /* the pad's buttons */
extern void (*D_0071CDE0[])(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act,
    s32 step);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 a);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
void move_actor_by_rotated_offset(Thing *t, f32 x, f32 *pos, void *table);

extern u8 D_0071CD50[];
extern u8 D_007267C8[];
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
extern u8 D_0071A054[];
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void func_005E9140(Thing *t);

/* File 2's Thing, as far as the pushes go (File 1 has them 0x20 bytes earlier; thing.h's File 2 layout puts them 8
   bytes too low). */
typedef struct {
    u8 unk0[0xD18];
    ThingPush pushA; /* 0xD18 */
    ThingPush pushB; /* 0xD2A */
    u8 unkD3C;
    s8 unkD3D;
} ThingPushes;

void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(ThingPushes *t, u8 arg, ThingPush *k);
typedef struct {
    u16 v[2];
} List2;
extern List2 D_0023AE58;
extern List2 D_0023AE5C;
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, void *list);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);

typedef struct {
    u8 pad0[0xC60];
    Vec3 nav;
} NavView;
extern s16 D_006E5330[];
extern s8 D_006E5230[];
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
s32 func_00346C50(f32 *from, f32 *to);

/* The members of a File 2 thing that thing.h places elsewhere. */
typedef struct {
    u8 pad0[0xC48];
    u8 owner; /* 0xC48 */
    u8 padC49[0xC5C - 0xC49];
    f32 speed; /* 0xC5C */
    u8 route[12]; /* 0xC60: the route point, three floats */
    u8 padC6C[0xDB0 - 0xC6C];
} ThingF2Route;
extern void (*D_007266B0[])(Thing *);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
extern u8 D_0024B1D0;

/* One byte of a table of 0x60-byte rows. */
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;

extern u8 D_0023BF7C;           /* frames per game frame (1, or 2 at 30 fps) */
extern Row60 D_0071A071[];
extern Row60 D_0071A05E[];
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);

extern EnemySet D_0071A030[];

static inline s32 IdS32(s32 v) {
    return v;
}

/* Plays motion 3, turns the actor half a turn and plays motion 4, then moves it to action 1, substate 2. */
void func_005E6180(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        func_005E94F0(t, 3, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] += -0x8000;
            func_005E94F0(t, 4, 0);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            func_005E90D0(t, 1, 2);
        }
        break;
    }
}

/* Plays motion 7 with bit 0 of the byte at 0x115 cleared, then sets it again and moves the actor to action 1,
   substate 2. */
void func_005E6280(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        func_005E94F0(t, 7, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            func_005E90D0(t, 1, 2);
        }
        break;
    }
}

/* Shows the actor and binds its cached target, plays one of two motions, then routes the actor by its health when
   the animation ends. */
void func_005E6790(Thing *t) {
    t->visible = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        bind_cached_target(t, t->unkC24);
        if (FIELD(t, u8, 0xB37) == 0) {
            func_005E94F0(t, 0xB, 0);
        } else {
            func_005E94F0(t, 0xC, 0);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                func_005E90D0(t, 4, 0);
            } else if (func_00605BB0(t, 0x1B)) {
                func_005E8EF0(t);
            } else {
                func_005E8D90(t);
            }
        }
        break;
    }
}

/* Runs the handler for the actor's current phase, then sets its flags (unk54A to 0xF, 0x200 in
   unkC94) and its byte 0x32 to 0xFF. */
void func_005E6C50(Thing *t) {
    D_0071CDE0[t->act[2]](t);
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x200;
    t->unkBA5 = 0;
}

/* Turns the actor to its door heading (next phase when done) and moves it toward the door's standing place. */
void func_005E7820(Thing *t) {
    t->unk54A = 4;
    t->unkC82 = 1;
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s32, 0xAC8) - t->rot[1], 0x800)) {
        t->act[2]++;
    }
    move_actor_by_rotated_offset(t, 5.0f, (f32 *)((u8 *)t + 0xABC), D_0071CD50);
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, moves to the next phase and
   starts motion 0. */
void func_005E7C40(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->act[2]++;
    func_005E94F0(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Sets the actor's flags, ticks its animation and moves it to its next step by the state of its door (0xAD0). */
void func_005E7CA0(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(FIELD(t, u8, 0xAD0))) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 4:
        t->act[2]++;
        break;
    case 5:
        break;
    }
}

/* Sets the actor's flags, steps the animation and, when a countdown ends, jumps to phase 3. */
void func_005E7DB0(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        t->act[2] = 3;
    }
}

/* Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, moves to the next phase and
   starts motion 0. */
void func_005E7E20(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->act[2]++;
    func_005E94F0(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Sets the actor's flags, ticks its animation and moves it to its next step by the state of its door (0xAD0). */
void func_005E7E80(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(FIELD(t, u8, 0xAD0))) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 5:
        break;
    case 4:
    default:
        t->act[2] = 0xB;
        break;
    }
}

/* Shows the actor, starts motion 1 and a 40-frame wait and sends its route from the nearest node, then moves it on when
   the wait ends. */
void func_005E8BC0(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->unkE = 0x28;
        func_005E94F0(t, 1, 0);
        activate_actor_animation_track_banks(t);
        FIELD(t, u8, 0xC48) = 0;
        Nav_GetNodePos((u8 *)t + 0xC60, (u8)flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
        func_00615C90(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            func_005E8D90(t);
        }
        break;
    }
}

/* Shows the actor, plays motion 0xD and sends its route from the nearest node, then moves it on when the motion
   ends. */
void func_005E8CB0(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005E94F0(t, 0xD, 0);
        FIELD(t, u8, 0xC48) = 0;
        Nav_GetNodePos((u8 *)t + 0xC60, (u8)flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
        func_00615C90(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005E8D90(t);
        }
        break;
    }
}

/* Saves the actor's action and moves it to action 1, substate 0 or 3, by whether its room owner is this player. */
void func_005E8E70(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
        t->act[0] = 1;
        t->act[1] = 0;
        func_005E9140(t);
    } else {
        t->act[0] = 1;
        t->act[1] = 3;
        func_005E9140(t);
        t->unkC36 = 1;
    }
}

/* Saves the actor's action and substate, enters a new action and substate and sets its control value (0x20 in
   action 10, 1 otherwise). */
void func_005E90D0(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005E9140(t);
    if ((u8)act == 10) {
        t->unkC36 = 0x20;
    } else {
        t->unkC36 = 1;
    }
}

/* Applies t's two pushes; they last only one frame unless 0xD3D is set. */
void func_005E96C0(ThingPushes *t) {
    if (t->pushA.v != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(t, t->pushA.arg, &t->pushA);
    }
    if (t->pushB.v != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(t, t->pushB.arg, &t->pushB);
    }
    if (t->unkD3D == 0) {
        t->pushA.v = 0;
        t->pushB.v = 0;
    }
}

/* Starts the actor's approach: heads for the target, or for a route point when something blocks the line to it, and
   plays motion 2 for a turn of a quarter or more, motion 3 otherwise. */
void func_00667370(Thing *t) {
    Vec3 from;
    Vec3 to;
    s32 hit;
    Thing *p;
    s32 d;
    s16 diff;
    s32 col;
    s32 row;

    p = t->target;
    t->act[2]++;
    ((ThingF2Route *)t)->speed = 1.5f;
    from = *(Vec3 *)t->pos;
    to = *(Vec3 *)p->pos;
    from.y += 20.0f;
    to.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
        t->unkC39 = 1;
        t->unkC9B = Nav_NextPoint(&((NavView *)t)->nav, (Vec3 *)p->pos, (Vec3 *)t->pos);
        /* match: the route point again, by address: through the view the compiler keeps one copy and the bytes differ. */
        d = func_00346C50(t->pos, (f32 *)((u8 *)t + 0xC60));
    } else {
        t->unkC39 = 0;
        d = t->unkBD8 + t->rot[1] + D_006E5330[FIELD(t, s16, 0xC)];
    }
    FIELD(t, s16, 0x10) = d;
    diff = FIELD(t, s16, 0x10) - t->rot[1];
    if (diff >= 0x4000 || diff < -0x3FFF) {
        func_00678E60(t, 2, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
    } else {
        func_00678E60(t, 3, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 1;
    }
    col = (t->unkE >> 8) & 7;
    row = t->unkBA7;
    FIELD(t, s16, 0xC) = D_006E5230[col + row * 8];
    t->unkE = (u8)t->unkE;
}

/* When the actor's animation reaches its end, hands the actor on to its next action. */
void func_006776A0(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

/* Moves the actor to its next sub-step and sets its timer at 0x10 to a second. */
void func_00679DC0(ActorF2 *a) {
    a->act[2]++;
    a->unk10 = 60 / D_0024B1D0;
    a->unkC9E = 1;
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x29 with a count of 4. */
void func_0067A200(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, 0x29, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Moves the actor to its next sub-step and sets its timer at 0x10 to a second. */
void func_0067A7B0(ActorF2 *a) {
    a->act[2]++;
    a->unk10 = 60 / D_0024B1D0;
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x25 with a count of 4. */
void func_0067A8F0(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, 0x25, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41. */
void func_0067AE40(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += -0x8000;
        func_00679370(t, 0x41, 0);
    }
}

/* Moves the actor to its next sub-step and sets its timer at 0x10 to a second. */
void func_0067B680(ActorF2 *a) {
    a->act[2]++;
    a->unk10 = 60 / D_0024B1D0;
}

/* Starts one of two turning motions by whether the target lies behind the actor. */
void func_0067BD00(Thing *t) {
    s16 yaw;

    FIELD(t, s16, 0x10) = t->unkBD8 + t->rot[1];
    yaw = t->unkBD8;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        func_00678E60(t, 0x40, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x1A, 0);
    }
    t->parts[33] &= 0xFE;
    t->unkC94 &= ~0x20;
}

/* When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41. */
void func_0067BDA0(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += -0x8000;
        func_00679370(t, 0x41, 0);
    }
}

/* When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and restores its start state. */
void func_0067C150(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
    }
}

/* When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41. */
void func_0067C260(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += -0x8000;
        func_00679370(t, 0x41, 0);
    }
}

/* Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1B. */
void f2_func_0067C2D0(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->layers[0].unk0 >= 12.0f) {
        t->act[2]++;
        func_00678E60(t, 0x1B, 0);
    }
}

/* Starts motion 0x3F, then routes the actor to its authority handler when the animation ends. */
void func_0067CD10(Thing *t) {
    t->unk54A = 0xD;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] |= 1;
        func_00678E60(t, 0x3F, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
        break;
    }
}

/* Runs the actor's handler for its current substate and marks it with flag 0x100. */
void func_0067E520(Thing *t) {
    D_007266B0[t->act[1]](t);
    t->unkC94 |= 0x100;
}

/* Hides the actor: its flags at 0x546 become 0x1F, its bytes 0x32 and 0xBBD 0xFF and 1, and bits 0, 3 and 9 of 0xCB0
   are set. */
void func_0067FEA0(ActorF2 *a) {
    a->visible = 0;
    a->unk546 = 0x1F;
    a->unk32 = 0xFF;
    a->unkBBD = 1;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
}

/* Hidden wait: after the row's seconds it shows the actor on motion 0x2F at a random frame (0 to 69); when its
   timer ends it enters state 1/0xC. */
void wait_hidden_for_trigger(Thing *t) {
    s16 secs;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 6;
        t->visible = 0;
    case 1:
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            t->visible = 1;
            secs = D_0071A071[t->set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            func_00679280(t, 0x2F, 0, (f32)(random_number(1) % 70));
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
            t->act[0] = 1;
            t->act[1] = 0xC;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Shows the actor in motion 0x13 until its enemy set is triggered, then counts down the set's wait and moves it to
   action 1, substate 0x22. */
void func_00682350(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00679370(t, 0x13, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            t->act[0] = 1;
            t->act[1] = 0x22;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Shows the actor in motion 0x12 until its enemy set is triggered, then counts down the set's wait and moves it to
   action 1, substate 0x23. */
void func_006824A0(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00679370(t, 0x12, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            t->act[0] = 1;
            t->act[1] = 0x23;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Plays motion 0 and switches func_00688440's per-frame work on and off with pad button 0x100; switching it off runs
   func_00688410 and starts motion 2, then 0. */
void func_006829C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        t->unkE = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (D_003135F0[0] & 0x100) {
            if ((t->unkE ^= 1) == 0) {
                func_00688410(t);
                func_00679370(t, 2, 0);
                func_00679370(t, 0, 0);
            }
        }
        if (t->unkE != 0) {
            func_00688440(t, 1);
        }
        break;
    }
}

/* Turns the actor to the heading at 0xAC8 (next phase when done) and moves it toward the point at 0xD60. */
void func_00682B30(Thing *t) {
    t->unk54A = 4;
    t->unkC82 = 1;
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s32, 0xAC8) - t->rot[1], 0x800)) {
        t->act[2]++;
    }
    move_actor_by_rotated_offset(t, 5.0f, (f32 *)((u8 *)t + 0xD60), D_007267C8);
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Sets the actor's control value to 14, moves to the next phase and starts motion 0. */
void func_00682EE0(Thing *t) {
    t->unk54A = 0xE;
    t->act[2]++;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Ticks the actor's animation and moves it to its next step by the state of its door (0xAD0). */
void func_00682F30(Thing *t) {
    t->unk54A = 0xE;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(FIELD(t, u8, 0xAD0))) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 4:
        t->act[2]++;
        break;
    case 5:
        break;
    }
}

/* Sets the actor's flags, steps the animation and, when a countdown ends, jumps to phase 3. */
void func_00683030(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        t->act[2] = 3;
    }
}

/* Moves to the next phase and starts motion 0x32. */
void func_006830A0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x32, 0);
}

/* Moves to the next phase and starts motion 0. */
void func_00683CE0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Moves the enemy to its next step by the state of the door its enemy set names (D_0071A054). */
void func_00683D20(Thing *t) {
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[t->set * 0x60])) {
    case 1:
    case 6:
        t->act[2] = 0xB;
        break;
    case 4:
        t->act[2] = 5;
        break;
    case 5:
        break;
    }
}

/* Moves to the next phase, sets a 30-frame countdown, selects the scene matrix program and starts motion 0. */
void func_00683DB0(Thing *t) {
    t->act[2]++;
    FIELD(t, u8, 0xD92) = 1;
    t->unkE = 0x1E;
    select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, FIELD(t, u8, 0xABB));
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Steps the animation and, when a countdown runs out, jumps to phase 11. */
void func_00683E10(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        t->act[2] = 0xB;
    }
}

/* Moves to the next phase and starts motion 0x32. */
void func_00683E60(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x32, 0);
}

/* Steps the animation and, when a countdown ends, enters state 1. */
void func_006844B0(Thing *t) {
    t->unk54A = 0xC;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 1);
    }
}

/* Puts the actor in action 1, step 0x17. */
void func_00684DD0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x17;
}

/* Saves the actor's previous state and enters state 1 with parameter 4. */
void func_00685220(Thing *t) {
    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 4);
}

/* Picks the actor's next substate at random from one of two lists and plays a sound. */
void func_00679510(Thing *t) {
    List2 a;
    List2 b;
    s32 r;
    s32 d;
    s32 v;

    if (FIELD(t, u8, 0xB37) == 0) {
        a = D_0023AE58;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &a);
    } else {
        b = D_0023AE5C;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &b);
    }
    switch (r) {
    case 0x140:
        d = 4;
        v = 0;
        break;
    case 0x141:
        d = 4;
        v = 1;
        break;
    default:
        t->act[0] = 1;
        d = 0;
        v = 0;
        break;
    }
    t->act[1] = d;
    t->act[3] = v;
    if (t->parts[74] == 0) {
        request_spatial_actor_sound_bank12(t, 0xA, 0);
    }
}

/* Returns 1 when the actor has a target no more than a hundred units above it, without any of the flags 0x8DC8 and with
   a score (0xC00) of at least 4000, and is in neither action 0 nor 2; otherwise 0. */
s8 func_00687720(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if (target == NULL) {
        return 0;
    }
    /* match: the integer sum with an identity inline gives the original's operand order; the array member swaps two
       operands. */
    if (*(s16 *)(a->unkC43 * 2 + (a->unkC42 * 0x14 + IdS32((s32)a)) + 0xC00) < 0xFA0) {
        return 0;
    }
    if (a->act[0] == 0) {
        return 0;
    }
    if (a->act[0] == 2) {
        return 0;
    }
    if ((s32)(100.0f + a->pos[1]) < (s32)target->pos[1]) {
        return 0;
    }
    return !((target->unkBB8 & 0x8DC8) != 0);
}

/* Whether the actor is in action 3 at step 2, 3, 4, 5, 7 or 9 (File 2 numbers its steps one higher from step 5 on). */
static s32 test_actor_primary_three_substates_two_three_four_six_eight_candidate(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 3) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 5) {
        return 1;
    }
    if (t->act[1] == 7) {
        return 1;
    }
    return t->act[1] == 9;
}

/* Tells whether the actor is out of health and its enemy set's byte 0x44 is 1. */
s32 f2_func_00688010(Thing *t) {
    if (t->hp > 0) {
        return 0;
    }
    return D_0071A074[t->set * 0x60] == 1;
}

/* Sets the actor's four bytes at 0xCE4 to 0xFF. */
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a) {
    a->unkCE6 = 0xFF;
    a->unkCE5 = 0xFF;
    a->unkCE4 = 0xFF;
    a->unkCE7 = 0xFF;
}

/* Whether the actor is neither in one of those action 3 steps nor in action 4 at step 0, 2 or 7 to 11. */
s32 test_actor_state_outside_specific_primary_three_four_actions_candidate(Thing *t) {
    if (test_actor_primary_three_substates_two_three_four_six_eight_candidate(t)) {
        return 0;
    }
    if (t->act[0] == 4) {
        if (t->act[1] == 0) {
            return 0;
        }
        if (t->act[1] == 2) {
            return 0;
        }
        if (t->act[1] == 7) {
            return 0;
        }
        if (t->act[1] == 8) {
            return 0;
        }
        if (t->act[1] == 9) {
            return 0;
        }
        if (t->act[1] == 10) {
            return 0;
        }
        if (t->act[1] == 11) {
            return 0;
        }
    }
    return 1;
}

/* Puts the actor in action 1, step 0x25. */
void func_006883F0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x25;
    a->act[2] = 0;
}
