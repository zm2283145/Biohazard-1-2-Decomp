/* FILE 1 ONLY | game > enemies > zombie > zombie_17_f1.c */
/* Zombie (type 1). */

#include "common.h"
#include "thing.h"
#include "ver.h"
#include "vu0.h"

typedef struct {
    u8 v;
    u8 pad[0x5F];
} B60;

typedef struct {
    s16 v;
    u8 pad[0x5E];
} S60;

extern B60 D_0071A075[];
extern B60 D_0071A054[];
extern S60 D_0071A06E[];
extern s16 D_006E56E0[];

void create_three_model_works(Thing *t, s32 n);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 a, Thing *t);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad[4];
} Rec0A;

typedef struct {
    u8 pad0[0x38];
    Vec3 pos;
    u8 pad1[0xBAF - 0x44];
    u8 point;
    u8 pad1b[0xC44 - 0xBB0];
    Vec3 next;
    u8 pad2[0xC9B - 0xC50];
    s8 node;
    u8 pad2b[0xD58 - 0xC9C];
    s8 slot;
    u8 pad3[0xD6C - 0xD59];
    Vec3 goal;
} TableDestView;

extern Rec0A *D_0023AD68[2];

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);

extern u16 D_006E5280[];

void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);

typedef struct {
    u8 pad[0xD62];
    s16 motion;
} MotionView;
s16 func_00346C50(const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, Vec3 *a, s16 ang, Vec3 *c, Vec3 *b);
extern u8 D_0023BF7C;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 id);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 model);
typedef struct {
    u8 pad0[0xAD0];
    u8 link;
} LinkViewX;
extern B60 D_0071A073[];
extern B60 D_0071A071[];
extern B60 D_0071A069[];

void func_00679370(Thing *t, s32 motion, s8 mode);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(Thing *t);

/* Picks the actor's next motion from a table and starts it. */
void func_00666C40(Thing *t) {
    MotionView *m = (MotionView *)t;
    u16 v;

    if (t->unkBE8[0] == 1 && t->unkBE8[1] == 0xA) {
        t->act[2] = 2;
        func_00678E60(t, m->motion, 0);
        activate_actor_animation_track_banks(t);
    } else {
        v = D_006E5280[FIELD(t, s16, 0xC) + t->unkBAC[1] * 8];
        m->motion = v;
        if ((s16)(s32)v == 5) {
            t->act[2] = 2;
            func_00678E60(t, m->motion, 0);
            activate_actor_animation_track_banks(t);
            t->unkC37 = 0;
        } else {
            t->act[2]++;
            func_00678E60(t, 8, 0);
            activate_actor_animation_track_banks(t);
            t->unkC37 = 1;
        }
    }
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, t->unkB9D);
}

/* Probes ahead of the actor; on a hit it records the target point and turns toward it, otherwise it routes to the
   category's default state. */
void func_00668200(Thing *t) {
    Vec3 c;
    Vec3 b;
    Vec3 a;

    t->act[2]++;
    a.y = 110.0f;
    a.z = 150.0f;
    a.x = 0.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, &a, t->rot[1], &c, &b) == 1) {
        func_003405D0(&b.x, &b.x, 20.0f);
        func_003404F0((f32 *)t->unkC44, &c.x, &b.x);
        t->unk9A = func_00346C50(t->pos, &c.x);
    } else {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    func_00678E60(t, 5, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Takes the next point of the actor's route table as its goal, checks the path and starts the walking motion. */
void func_00668BE0(Thing *t) {
    TableDestView *v = (TableDestView *)t;
    Rec0A *r;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++;
    if (v->slot < 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    r = D_0023AD68[v->slot];
    v->goal.x = r[v->point].x;
    v->goal.y = r[v->point].y;
    v->goal.z = r[v->point].z;
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    func_00678E60(t, 8, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 1;
}

/* Wait tick of a scene-interaction actor: runs its animation and, by the scene slot's interaction status, starts
   the matching reaction sequence (act[2] 3 or 5). */
void func_00674260(Thing *t) {
    t->unk54A = 0xC;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(FIELD(t, u8, 0xAD0))) {
    case 1:
    case 6:
        t->act[2] = 3;
        FIELD(t, u8, 0xD7A) = 1;
        t->unkE = 0x78 / D_0023BF7C;
        t->unk32 = 0xFF;
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, ((LinkViewX *)t)->link);
        break;
    case 4:
        t->act[2] = 5;
        FIELD(t, u8, 0xD7A) = 1;
        t->unkE = 0x1E;
        t->unk32 = 0xFF;
        select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, FIELD(t, u8, 0xABB));
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 5:
        break;
    }
}

/* Shows the actor at its saved position and starts the walking motion for its slope. */
void func_006759F0(Thing *t) {
    s8 dir;

    t->act[2]++;
    t->visible = 1;
    if (D_0071A075[t->set].v & 8) {
        create_three_model_works(t, 3);
    }
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (D_0071A054[t->set].v - 0x10) & 0xFF, t);
    t->rot[1] = FIELD(t, s32, 0xAC8);
    *(Vec3 *)t->pos = FIELD(t, Vec3, 0xABC);
    dir = t->unkD45;
    if (dir == 1) {
        FIELD(t, u8, 0xD7C) = 1;
        func_00678E60(t, 0xC, 0);
    } else if (dir == -1) {
        FIELD(t, u8, 0xD7C) = 2;
        func_00678E60(t, 0xE, 0);
    } else {
        FIELD(t, u8, 0xD7C) = 0;
        func_00678E60(t, 8, 0);
    }
    activate_actor_animation_track_banks(t);
    t->unkE = D_006E56E0[D_0071A06E[t->set].v];
}

/* Hides the actor, resets its roster slot and target bytes, and after 10 frames puts it in action 7, substate 6. */
void func_006761F0(Thing *t) {

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        t->visible = 0;
        D_0071A054[t->set].v = D_0071A073[t->set].v;
        D_0071A06E[t->set].v = D_0071A071[t->set].v % 8;
        t->unkE = 0xA;
        func_00679370(t, 0, 0);
        activate_actor_animation_track_banks(t);
        clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A069[t->set].v = 0;
        }
        reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(t);
        break;
    case 1:
        t->visible = 0;
        if (--t->unkE <= 0) {
            t->act[0] = 7;
            t->act[1] = 6;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
