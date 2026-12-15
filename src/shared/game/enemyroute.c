/* GAME.BIN: enemy route choices and movement patterns. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[VER(0xD23, 0xD3B)];
    u8 pattern;
    u8 step;
} PatternView;

typedef struct {
    u16 ids[2];
} ActionList;

extern f32 D_0023BF20;
extern ActionList D_0023AE58;
extern ActionList D_0023AE5C;
extern u8 D_006E0730[][6];
extern u16 D_0070BF30[];

u16 func_001ADEF0(s32 n);
s32 func_00346C50(const f32 *from, const f32 *to);
void func_003405D0(f32 *out, const f32 *v, f32 scale);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);
void func_00658520(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(
    u8 *actor, f32 *offset, s16 ang, f32 *hit, f32 *normal);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, u16 *list);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 unused);

/* Save the next node in the target's position before playing the idle motion. */
void func_00656D70(Thing *t) {
    Thing *target = t->target;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC9B = Nav_NeighbourToward(target->pos, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
        t->unkC36 = 0x41;
    case 0:
        t->act[2] = 1;
        t->parts[33] = 0;
        func_00658760(t, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            t->parts[33] |= 1;
            if (t->act[0] == 1) {
                select_actor_state_one_pattern_with_health_weighted_rejection(t);
            } else {
                func_00658520(t);
            }
        }
        break;
    }
}

/* At the end marker, choose one of four patterns and start again at its first entry. */
void select_actor_state_five_pattern_and_random_route_hold(Thing *t) {
    PatternView *v = (PatternView *)t;

    t->act[0] = 5;
    t->act[1] = D_006E0730[v->pattern][v->step];
    t->act[2] = 0xFF;
    t->act[3] = 0;
    if (t->act[1] == 0xFF) {
        v->pattern = func_001ADEF0(1) & 3;
        v->step = 0;
        t->act[1] = D_006E0730[v->pattern][0];
    }
    v->step++;
    if (v->step < 6) {
        v->step = 0;
    }
    FIELD(t, u16, 0xC) = D_0070BF30[func_001ADEF0(1) & 7];
    t->unkC9B = Nav_NeighbourToward((f32 *)t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
}

/* Aim at the hit point and put the route goal 20 units off the surface. */
void func_00668200(Thing *t) {
    Vec3 hit;
    Vec3 normal;
    Vec3 offset;

    t->act[2]++;
    offset.y = 110.0f;
    offset.z = 150.0f;
    offset.x = 0.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(
            (u8 *)t, &offset.x, t->rot[1], &hit.x, &normal.x) == 1) {
        func_003405D0(&normal.x, &normal.x, 20.0f);
        func_003404F0((f32 *)t->unkC44, &hit.x, &normal.x);
        t->unk9A = func_00346C50(t->pos, &hit.x);
    } else {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Pick a variant of step 4, or return to action 1 when neither choice applies. */
void func_00679510(Thing *t) {
    ActionList first;
    ActionList second;
    s32 choice;
    s32 step;
    s32 variant;

    if (FIELD(t, u8, VER(0xB1F, 0xB37)) == 0) {
        first = D_0023AE58;
        choice = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, first.ids);
    } else {
        second = D_0023AE5C;
        choice = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, second.ids);
    }
    switch (choice) {
    case 0x140:
        step = 4;
        variant = 0;
        break;
    case 0x141:
        step = 4;
        variant = 1;
        break;
    default:
        t->act[0] = 1;
        step = 0;
        variant = 0;
        break;
    }
    t->act[1] = step;
    t->act[3] = variant;
    if (t->parts[74] == 0) {
        request_spatial_actor_sound_bank12(t, 0xA, 0);
    }
}
