/* GAME.BIN (File 1 only): the per-frame routines of enemy kinds 10, 27 and 17, which File 2 has no code for. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"

typedef struct {
    s16 v[4];
} Rot4;
typedef struct {
    s16 v[4];
} Angles;

extern Thing *D_0023BE64;
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void func_00658630(Thing *t);
void *memset(void *, int, int);
void enqueue_work_pointer_with_tags2_7(void *t);
void Thing_UpdateTargetRelation(DrawObjFull *o, void *target);
void decrement_actor_c2e_timer(DrawObjFull *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
void build_rotated_actor_displacement_candidate_0062CA30(DrawObjFull *o);
void func_00577870(DrawObjFull *o, void *defs, void *ks);
u16 func_001ADEF0(s32 n);

extern void (*D_006D7470[])(Thing *t);
void func_005A3550(Thing *t);
void forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_005A37B0(Thing *t);

/* The per-frame update of an enemy of kind 10: clears its frame state, remembers last frame's position and angles, finds the
   distance to its target, runs the state function of its action and queues its draw work. */
void update_category_nine_actor(Thing *t) {
    t->unk54A = 0x14;
    t->unk32 = 0;
    t->unkC82 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x201;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk4E4[2] = 0;
    t->unk4E4[1] = 0;
    t->unk4E4[0] = 0;
    if ((D_0023BE64 = t->target) != NULL) {
        t->unkBD4 = Thing_GetPlayerDistance(t, FIELD(D_0023BE64, s8, 3));
    }
    if (t->act[0] == 1 || t->act[0] == 5) {
        func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0);
    }
    if (FIELD(t, u8, 0x13F) != 0) {
        func_005A3550(t);
    }
    D_006D7470[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_00658630(t);
    } else {
        memset((u8 *)t + 0xC0, 0, 0xC);
    }
    enqueue_work_pointer_with_tags2_7(t);
    forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_005A37B0(t);
}

/* The members of a walking actor's state that object.h does not name yet. */
typedef struct {
    u8 pad0[0xB9D];
    s8 routeGroup;
    u8 padB9E[0xBA1 - 0xB9E];
    u8 speedRow;
    u8 padBA2[0xBE8 - 0xBA2];
    u8 savedAct0;
    u8 savedAct1;
    u8 padBEA[0xC44 - 0xBEA];
    f32 goal[3];
} WalkView;
typedef struct {
    f32 speed;
    u8 pad4[8];
} SpeedRow;
extern SpeedRow D_006F4DC0[];
s16 S16_ClampAbs(s16 v, s16 limit);
s16 func_346C50(f32 *from, f32 *to);
void activate_actor_animation_track_banks(void *o);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(DrawObjFull *o, s32 restart, s8 group);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(void *o, s32 motion, f32 start);
void choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(void *o);
s32 refresh_related_target_and_resource_choice_then_return_either_success_candidate(void *o);
void switch_secondary_actor_to_target_policy_or_substate_seven_candidate(void *o);
s32 probe_forward_interaction_for_numeric_scenario_28_room_32_and_resource_one(DrawObjFull *o);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(DrawObjFull *o, s32 a, s32 b);

/* Walks along the heading-selected route: starts motion 2, then turns towards the route goal by a limited step each frame until the timer ends (then picks a new idle) or a target or interaction changes its state. */
void follow_heading_route_goal_with_limited_turn_and_timed_behavior_refresh_candidate(DrawObjFull *o) {
    WalkView *v = (WalkView *)o;
    s32 frames;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 2, 0.0f);
        activate_actor_animation_track_banks(o);
        if (v->savedAct0 != 1 || v->savedAct1 != 3) {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(o, 0, v->routeGroup);
        } else {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(o, 1, v->routeGroup);
        }
        break;
    case 1:
        refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(o, 1, v->routeGroup);
        o->unk92 += S16_ClampAbs(func_346C50(o->unk38, v->goal) - o->unk92, 0xB6);
        frames = o->unkE - 1;
        o->unkE = frames;
        if ((s16)frames < 0) {
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(o);
        } else if (refresh_related_target_and_resource_choice_then_return_either_success_candidate(o) != 0) {
            switch_secondary_actor_to_target_policy_or_substate_seven_candidate(o);
        } else if (probe_forward_interaction_for_numeric_scenario_28_room_32_and_resource_one(o) != 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 1, 0xD);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[v->speedRow].speed);
        break;
    }
}

typedef struct {
    u8 pad0[0x22];
    u8 room;
    u8 pad23[0x60 - 0x23];
} SlotRoom60;
extern SlotRoom60 D_0071A030[];

#ifdef NON_MATCHING
/* The members of an actor that object.h does not name yet: the alignment mode at 0xBA3, the pose copy at 0xC70, the state byte at 0xC29, the flags at 0xC94, the previous position at 0xD24 and the slot bank at 0xCD8. */
typedef struct {
    u8 pad0[0x13F];
    u8 unk13F;
    u8 pad140[0xBA3 - 0x140];
    u8 alignMode;
    u8 padBA4;
    s8 unkBA5;
    u8 padBA6[0xC29 - 0xBA6];
    u8 unkC29;
    u8 padC2A[0xC36 - 0xC2A];
    s8 unkC36;
    u8 padC37[0xC70 - 0xC37];
    Vec4f unkC70;
    u8 padC80[0xC94 - 0xC80];
    u32 flags;
    u8 padC98[0xCD8 - 0xC98];
    u8 slots[0xD24 - 0xCD8];
    f32 prevPos[3];
} UpdateView;
extern void (*D_006D6F20[])(DrawObjFull *o);
extern u8 D_006D6FC8[];
s32 func_0059F390(DrawObjFull *o);
void func_0059F200(DrawObjFull *o);
void update_actor_peer_flag_mask_and_last_new_flagged_slot(DrawObjFull *o);
void send_once_actor_event_from_four_scenario_tables_candidate(DrawObjFull *o, s32 a);
s32 is_session_submode_1_or_2(void);
#endif

#ifdef NON_MATCHING
/* 1 word off: a dead `li v1, 1` follows the last call in the original. */
/* The per-frame update of an enemy of kind 27: remembers last frame's position and angles, counts its timers down, hands
   the actor to its waiting state when it is not in its own room, runs the state function of its action and publishes its
   state to the other players. */
void update_secondary_actor(DrawObjFull *o) {
    UpdateView *v = (UpdateView *)o;
    s32 r;

    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    *(Angles *)o->unkA0 = *(Angles *)&o->unk90;
    o->unk54A = 0x10;
    v->unkBA5 = 0;
    o->unkC82 = 0;
    o->unk31[1] = 0;
    v->unkC36 = 0;
    v->flags &= ~0x100;
    Thing_UpdateTargetRelation(o, (void *)o->unk24);
    decrement_actor_c2e_timer(o);
    if (o->unkC > 0) {
        o->unkC--;
    }
    if (v->unk13F != 0) {
        r = func_0059F390(o) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                func_0059F200(o);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
        }
    }
    if (o->unk544 <= 0) {
        v->flags |= 0x201;
    } else {
        v->flags &= ~0x201;
    }
    if (o->unk1E2 != D_0071A030[o->unkB98].room && o->act[0] != 5 && o->act[1] != 0) {
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[3] = 0;
        o->act[2] = 0;
    }
    D_006D6F20[o->act[0]](o);
    if (o->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(o);
    }
    update_actor_peer_flag_mask_and_last_new_flagged_slot(o);
    enqueue_work_pointer_with_tags2_7(o);
    func_00577870(o, D_006D6FC8, v->slots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, v->unkC36);
    send_once_actor_event_from_four_scenario_tables_candidate(o, 3);
    is_session_submode_1_or_2();
}
#endif

#ifdef NON_MATCHING
typedef struct {
    s8 type;
    u8 unk1;
    s8 phase;
    u8 pad3;
    f32 pos[3];
} SwayPart;
typedef struct {
    f32 pos[3];
    u16 unkC;
    u16 period;
} SwayPlace;
extern SwayPlace D_006E3F30[][4];
extern f32 D_00710A80[][3];
extern s8 D_0023AD20[];
extern s8 D_0023AD18;
SwayPart *func_00663240(s8 kind);
void tick_simple_component_sinusoidal_x_displacements(Thing *t);
#endif

#ifdef NON_MATCHING
/* 71 words off: the original keeps the loop's counter in two registers and uses one saved register less. */
/* The per-frame routine of an enemy of kind 17 (a prop made of swaying parts): the first frame places its parts from the
   room's table and hands them their start phases; after that it runs the sway tick. */
void tick_table_sway_actor(Thing *t) {
    SwayPart *c;
    SwayPlace *place;
    s32 n;
    s32 k;

    switch (t->act[0]) {
    case 0:
        n = 0;
        t->act[0]++;
        FIELD(t, s8, 1) = 1;
        t->unk54A = 7;
        FIELD(t, s32, 0x1D8) = 0;
        t->unkC94 |= 1;
        FIELD(t, s8, 0xCD8) = D_0023AD18;
        while ((s8)n < D_0023AD20[FIELD(t, u8, 0xBA7)]) {
            k = (s8)n;
            c = func_00663240(FIELD(t, u8, 0xBA7));
            if (c == NULL) {
                break;
            }
            place = &D_006E3F30[c->type][k];
            *(Vec3 *)c->pos = *(Vec3 *)place->pos;
            if (place->period != 0) {
                c->phase = (func_001ADEF0(1) & 0xFFFF) % D_006E3F30[c->type][k].period;
            }
            n = (s8)(n + 1);
            *(Vec3 *)D_00710A80[FIELD(t, s8, 0xCD8) + k] = *(Vec3 *)c->pos;
        }
        FIELD(t, s8, 0xCD9) = n;
        break;
    case 1:
        tick_simple_component_sinusoidal_x_displacements(t);
        break;
    }
}
#endif

typedef struct {
    u8 pad0[0xC6];
    u16 id;
    u8 padC8[0xD4 - 0xC8];
    s32 paramD4;
    s32 paramD8;
    u8 padDC[0x15C - 0xDC];
    s16 table[10];
} CompBank;
typedef struct {
    CompBank **models;
    CompBank **bank;
    u8 pad8[0x816 - 8];
    u16 count;
} CompSet;
typedef struct {
    u8 pad0[0x34];
    CompSet *set;
} CompOwner;

/* Copies the parameters of the model component with the given id into the matching slot of the instance's component bank. */
void copy_matching_model_component_parameters_into_instance_component_bank_candidate(CompOwner *o, u16 id);
#ifdef NON_MATCHING   /* 8 words off: the offset and model-pointer temporaries use swapped registers (t2/t3 and t5/t6) in the loop */
void copy_matching_model_component_parameters_into_instance_component_bank_candidate(CompOwner *o, u16 id) {
    CompSet *s = o->set;
    CompBank **models = s->models;
    CompBank **bank = s->bank;
    u8 i;
    u8 j;

    if (*bank != 0) {
        for (i = 0; i < s->count; i++) {
            if (id == models[i]->id) {
                bank[i]->paramD4 = models[i]->paramD4;
                bank[i]->paramD8 = models[i]->paramD8;
                for (j = 0; j < 10; j++) {
                    bank[i]->table[j] = models[i]->table[j];
                }
            }
        }
    }
}
#endif

extern Vec3 D_006D7030;
extern f32 D_00239E18;
extern u16 D_003065AA[];
extern u8 D_0048BF7D[];
s32 get_first_room_owner(u16 room);
void flvecRotY(f32 angle, f32 *v);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
s32 resolve_resource_byte_id_table16_00551650(u8 id);

/* In stage 28, room 32: probes a point ahead of the actor and returns 1 when what it touches is the model of resource 1. */
s32 probe_forward_interaction_for_numeric_scenario_28_room_32_and_resource_one(DrawObjFull *o) {
    Vec3 p = D_006D7030;

    if (D_003065AA[0] != 0x1C || o->unk1E2 != 0x20) {
        return 0;
    }
    if (D_0048BF7D[0] != get_first_room_owner(o->unk1E2)) {
        return 0;
    }
    flvecRotY(D_00239E18 * (s32)(u16)o->unk92 / 65536.0f, &p.x);
    func_003404F0(&p.x, &p.x, o->unk38);
    o->unkABB = 0;
    o->unkAB9 = 0;
    o->unkAB8 = 0;
    Zone_Trigger(20.0f, &p.x, o, 4);
    if (o->unkAB8 == 0) {
        return 0;
    }
    return (u8)o->unkABB == (resolve_resource_byte_id_table16_00551650(1) & 0xFF);
}
void *mflRetrieve(u16 handle);

typedef struct {
    u8 base;
    u8 stride;
    u16 pad2;
    u16 slot[1];
} MotionSlots;

/* Tells whether the motion in the given slot of the actor's shared motion set is one its current state can play. */
s32 is_motion_resource_node_layout_compatible_candidate(Thing *t, s64 slot);
#ifdef NON_MATCHING   /* 1 word differs: after the first switch the original jumps to a shared return-0 with a nop, mine fills the delay slot with the return-0 load */
s32 is_motion_resource_node_layout_compatible_candidate(Thing *t, s64 slot) {
    MotionSlots *set = t->motions[0];
    s16 *m;
    s32 n = (s16)slot;
    s32 h = set->slot[(n / 100) * 200 + (n % 100) * set->stride - set->base];

    if (h == 0) {
        return 1;
    }
    m = mflRetrieve(h);
    if (t->type != 1 && t->type != 0) {
        return 0;
    }
    if (t->unk54D == 1) {
        switch (m[1]) {
        case 0x16:
        case 0x49:
            return 1;
        }
    } else {
        switch (m[1]) {
        case 0x16:
        case 0x24:
            return 1;
        }
    }
    return 0;
}
#endif
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);

typedef struct {
    s16 v[4];
} MotRefCopy;
typedef struct {
    s8 set;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} MotInfoCopy;
MotRefCopy *Char_GetMotionRef(DrawObjFull *o, s16 id);
void Char_UnpackMotionRef(DrawObjFull *o, MotInfoCopy *info, MotRefCopy *m);
void *Char_GetMotionSet(DrawObjFull *o, s8 set);
void Char_StartMotion(DrawObjFull *o, s32 id, f32 a, f32 b);
void initialize_actor_animation_channel_in_selected_node_bank_candidate(f32 z, DrawObjFull *o, void *set, s32 frame, s32 layer, s32 d);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);

/* Starts motion id on the primary channel, loads motion id2's two layers from its set and blends the channels by w. */
void select_primary_motion_and_secondary_motion_id_then_blend_both_channels_candidate(DrawObjFull *o, s16 id, s16 id2, f32 w) {
    MotInfoCopy info;
    MotRefCopy m;
    void *set;
    f32 inv;

    o->unkB9C = o->unkB9B;
    if (o->unkBA0 & 8) {
        o->unkB9B = 3;
        o->unkB9C = 3;
    }
    Char_StartMotion(o, id, 0.0f, 0.0f);
    o->unk4E4[0] = 0;
    o->unk4E4[1] = 0;
    o->unk4E4[2] = 0;
    m = *Char_GetMotionRef(o, id2);
    Char_UnpackMotionRef(o, &info, &m);
    o->unk520 = id2;
    set = Char_GetMotionSet(o, info.set);
    if (set != NULL) {
        initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, info.frame1, 1, 1);
        initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, info.frame0, 0, 1);
        o->unk1F8 = w;
        inv = 1.0f - w;
        o->unk218 = w;
        blend_actor_primary_and_secondary_channel_nodes_candidate(o, 1, w, inv);
        blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, w, inv);
    }
}

typedef struct {
    u8 pad0[0xBA9];
    u8 roomGroup;
} RoomGroupView;
extern DrawObjFull D_00476DD0[];
extern s8 D_006FC010[];
extern u8 D_0048BF7D[];
extern s8 D_0023BE14;
s32 get_first_room_owner(u16 room);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s8 reject_room_1b_or_nonvariant_two_room20(u8 group, u16 room);
u8 find_unowned_flagged_resource_id_by_group_and_content_candidate(u8 group, s32 content);
s8 return_cached_actor_slot_plus_one(DrawObjFull *o);

/* Decides whether the actor should take its room's resource action: only when we own its room and a player shares it. */
s32 decide_room_resource_action_from_owner_peer_presence_and_candidate_rooms(DrawObjFull *o) {
    s32 i;
    s32 found = 0;
    DrawObjFull *p = D_00476DD0;
    s32 hit;
    s32 room;

    if (o->unkB9A == 0) {
        return 0;
    }
    if (D_0048BF7D[0] != get_first_room_owner(o->unk1E2)) {
        return 0;
    }
    if (o->unk520 == 5) {
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++, p++) {
        if (p->active != 0 && p->visible != 0 && Char_IsOutOfGame(p, 0) == 0 && p->unk1E2 == o->unk1E2) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        return 1;
    }
    hit = 0;
    for (room = 1; room < 0x23; room++) {
        if (D_006FC010[room] != 0 && reject_room_1b_or_nonvariant_two_room20(((RoomGroupView *)o)->roomGroup, room) == 0 &&
            find_unowned_flagged_resource_id_by_group_and_content_candidate(room, 0x3200) != 0) {
            hit = 1;
            if (room == o->unk1E2) {
                hit = 2;
                break;
            }
        }
    }
    if (hit == 1) {
        return 1;
    }
    if (return_cached_actor_slot_plus_one(o) != 0) {
        return 1;
    }
    return (s16)o->unkD2C < 0;
}

/* The members of a secondary actor's state that object.h does not name yet. */
typedef struct {
    u8 padC2B[0xC2B];
    u8 flagC2B;
    u8 padC2C[0xD2C - 0xC2C];
    s16 timerD2C;
} ReenterView;
typedef struct {
    f32 x;
    s16 y;
} PointDelays;
extern f32 D_0023A8A8;
extern s16 D_0023A8AC;
extern u8 D_0023BF7C;
extern u8 D_0071A05A[];
s8 admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate(s8 room, s8 point);
s32 copy_room_position_candidate_when_signed_index_in_range_candidate(f32 *out, u8 room, s8 index);
void func_00542390(DrawObjFull *o);

/* Re-enters the walk after a delay: picks a candidate point of the actor's room, moves the actor there and waits, then plays motion 5 and ends by choosing a new idle. */
void reenter_secondary_actor_from_cached_room_point_selector_after_policy_delay_candidate(DrawObjFull *o);
#ifdef NON_MATCHING   /* about 20 words differ: the local copy of the two global delay values is built in a different order, so the argument setup for the room-point call shifts by two instructions */
void reenter_secondary_actor_from_cached_room_point_selector_after_policy_delay_candidate(DrawObjFull *o) {
    PointDelays pos;
    s8 point;

    o->unk54A |= 0xD;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->unkC82 = 1;
        if (D_006FC010[o->unk1E2] > 0) {
            pos.x = D_0023A8A8;
            pos.y = D_0023A8AC;
            point = o->unkBAC;
            copy_room_position_candidate_when_signed_index_in_range_candidate(o->unk38, o->unk1E2, point);
            o->unk38[1] += 221.0f;
            o->unkE = ((s16 *)&pos)[admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate((s8)o->unk1E2, point)];
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x35);
        } else {
            o->act[2] = 0xFF;
        }
        ((ReenterView *)o)->timerD2C = 0xE10 / D_0023BF7C;
        if (o->unkD33[0] == 0) {
            func_00542390(o);
        }
        break;
    case 1:
        o->unkC82 = 1;
        o->unkE--;
        if (o->unkE < 0) {
            o->act[2]++;
            o->visible = 1;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 5, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            ((ReenterView *)o)->flagC2B = 0;
            D_0071A05A[o->unkB98 * 0x60] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(o);
        }
        break;
    }
}
#endif

/* The members of a secondary actor's state that thing.h does not name yet. */
typedef struct {
    u8 padCE8[0xCE8];
    s8 flagCE8;
    u8 padCE9[0xCFC - 0xCE9];
    s8 flagCFC;
    u8 padCFD[0xD2C - 0xCFD];
    s16 timerD2C;
    u8 padD2E[0xD32 - 0xD2E];
    s8 noteD32;
    u8 flagD33;
} InitView;
extern f32 D_006E6D10[];
extern u8 D_006FC02B;
extern s32 D_006FC0AC;
extern u8 D_0071A052[];
extern u8 D_0071A075[];
void *create_callback_task(void *owner, void *fn);
s32 is_idle(void);
void update_phase_fractions(DrawObjFull *o);
void func_340310(s16 x, s16 y, s16 z, f32 *m);
void select_secondary_actor_initial_motion(Thing *t);
void func_0059F200(DrawObjFull *o);

/* Sets a new secondary actor's matrix, colour, speed and timing defaults, puts it in the action its room state calls for and starts its motion and phase task. */
void initialize_secondary_actor_5cb710_material_motion_defaults_and_room_restore_candidate(Thing *t);
#ifdef NON_MATCHING   /* 4 words: the original fills three branch delay slots with the next instruction (the table index shift, the action number 5, the room-flag table address) where this compile leaves a nop, so it is 201 words against 197 and the later branch offsets shift */
void initialize_secondary_actor_5cb710_material_motion_defaults_and_room_restore_candidate(Thing *t) {
    InitView *v = (InitView *)t;
    Vec4f *src;
    u8 c;

    func_340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = *(void **)0x23B00C;
    t->unk1D8 = *(void **)0x23B010;
    src = *(Vec4f **)0x23B014;
    t->unkC70 = *src;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 0xB;
    t->unk552 = 0x15;
    v->flagCE8 = 0;
    v->flagCFC = 0;
    memset(t->unkBE8, 0, 4);
    memset(t->unkC, 0, 8);
    t->unkBD0 = 150.0f;
    t->unkBCC = 150.0f;
    t->unkC90 = 0x10000;
    t->unkC8C = 0x10000;
    t->unkBDA = 0x2D8;
    t->unkBDC = 0x71C;
    t->unkC37 = 0;
    v->timerD2C = 0xE10 / D_0023BF7C;
    v->noteD32 = -1;
    if (t->def < 8) {
        t->unkAA8 = D_006E6D10[t->def];
    } else {
        t->unkAA8 = 0;
    }
    c = t->set;
    if (D_0071A052[c * 0x60] != *(u16 *)0x3065AC) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
    } else if (t->unkC2B != 0) {
        t->act[0] = 5;
        t->act[1] = t->unkC2B - 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
    } else {
        if (D_0071A075[c * 0x60] & 3) {
            t->act[0] = 4;
            t->act[1] = t->unkB9E;
            t->act[2] = 5;
            t->act[3] = 0;
            switch (t->act[1]) {
            case 0:
            case 2:
            case 4:
            case 6:
                break;
            default:
                t->act[1] = 0;
                break;
            }
            func_0059F200((DrawObjFull *)t);
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            if (t->hp <= 0) {
                t->hp = t->maxHp;
            }
            func_0059F200((DrawObjFull *)t);
        }
        t->unkC36 = 1;
    }
    select_secondary_actor_initial_motion(t);
    if (v->flagD33 == 0) {
        func_00542390((DrawObjFull *)t);
    }
    create_callback_task(t, update_phase_fractions);
    if (is_idle() == 1) {
        D_006FC02B = 0;
        D_006FC0AC = 0;
    }
}
#endif

/* The smoothing block of a positional sound task: gain and pan move from their old value to a new one over four updates. */
typedef struct SoundSmoothing {
    s16 gainFrames; /* 0x00: updates left for the gain */
    s16 panFrames; /* 0x02 */
    s32 gain; /* 0x04: the value sent to the sound */
    s32 pan; /* 0x08 */
    s32 gainTarget; /* 0x0C */
    s32 panTarget; /* 0x10 */
    f32 gainStep; /* 0x14 */
    f32 panStep; /* 0x18 */
    s16 id; /* 0x1C: the sound */
} SoundSmoothing;

typedef struct PositionalSoundTask {
    u8 pad00[8];
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 id; /* 0x0C */
    u8 pad0E[0x70 - 0xE];
    f32 pos[3]; /* 0x70: where the sound is */
    u8 pad7C[0x80 - 0x7C];
    SoundSmoothing smooth; /* 0x80 */
} PositionalSoundTask;

extern s32 D_00217084[];
s32 compute_placed_sound_volume_pan(f32 *pos, s32 a, s32 *out1, s32 *out2);
s32 request_linked_sound_descriptor_events(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
void change_linked_sound_descriptor_events(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

/* Per-frame task of a sound that follows a position: the first call starts the sound at the volume and pan the listener's
   position gives; later calls ease the volume and pan to a new target over four updates. */
void request_positional_sound_and_smooth_gain_pan_changes_over_four_updates_candidate(PositionalSoundTask *t) {
    SoundSmoothing *s = &t->smooth;
    s32 gain;
    s32 pan;
    s32 update;
    s16 left;

    switch (t->step) {
    case 0:
        t->step++;
        s->id = t->id;
        compute_placed_sound_volume_pan(t->pos, D_00217084[0], &s->gainTarget, &s->panTarget);
        s->gain = s->gainTarget;
        s->pan = s->panTarget;
        request_linked_sound_descriptor_events(2, (u16)s->id, 0, s->gainTarget, s->panTarget, -1, 0);
        change_linked_sound_descriptor_events(2, (u16)s->id, 0, s->gainTarget, s->panTarget, 0x2000);
        t->id = 4;
    case 1:
        compute_placed_sound_volume_pan(t->pos, D_00217084[0], &gain, &pan);
        if (s->gainTarget != gain) {
            s->gain = s->gainTarget;
            s->gainTarget = gain;
            s->gainFrames = 4;
            s->gainStep = (f32)(s->gainTarget - s->gain) / 4.0f;
        }
        if (s->panTarget != pan) {
            s->pan = s->panTarget;
            s->panTarget = pan;
            s->panFrames = 4;
            s->panStep = (f32)(s->panTarget - s->pan) / 4.0f;
        }
        update = 0;
        if (s->gainFrames != 0) {
            left = s->gainFrames - 1;
            s->gainFrames = left;
            if (left == 0) {
                s->gain = s->gainTarget;
            } else {
                s->gain = (f32)s->gain + s->gainStep;
            }
            update = 1;
        }
        if (s->panFrames != 0) {
            left = s->panFrames - 1;
            s->panFrames = left;
            if (left == 0) {
                s->pan = s->panTarget;
            } else {
                s->pan = (f32)s->pan + s->panStep;
            }
            update = 1;
        }
        if (update != 0) {
            change_linked_sound_descriptor_events(2, (u16)s->id, 0, s->gain, s->pan, 0x2000);
        }
        return;
    }
}
void func_005A1680(DrawObjFull *o, s16 motion);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
s32 tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary(DrawObjFull *o, f32 speed);
void restore_model_node_track_ids_from_kind_table(DrawObjFull *o);

/* Steps an actor's motion by tick: a single-layer set with a compatible node layout is stepped under temporary node track ids,
   any other set is stepped layer by layer. */
s8 advance_actor_motion_with_temporary_node_track_ids_candidate(f32 tick, DrawObjFull *o);
#ifdef NON_MATCHING   /* 4 words: in the single-layer path the original sign-extends the step result into v0 before the restore call and returns v0 unsaved; mine keeps it in a saved register */
s8 advance_actor_motion_with_temporary_node_track_ids_candidate(f32 tick, DrawObjFull *o) {
    u8 *set = o->motions[0];
    s32 i;
    s8 r;

    if (set[1] == 1) {
        if (is_motion_resource_node_layout_compatible_candidate(o, o->unk1F2)) {
            func_005A1680(o, o->unk1F2);
            r = advance_actor_animation_track_and_extract_motion_candidate(o, 0, tick);
            restore_model_node_track_ids_from_kind_table(o);
            return r;
        }
        return tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary(o, tick);
    }
    for (i = set[0] + 1; (u32)i < (u32)(set[0] + set[1]); i++) {
        advance_actor_animation_track_and_extract_motion_candidate(o, i, tick);
    }
    return advance_actor_animation_track_and_extract_motion_candidate(o, set[0], tick);
}
#endif

typedef struct {
    u8 unk0[4];
    s8 unk4;
    u8 unk5[3];
    u8 step;            /* 0x08 */
    u8 unk9[5];
    s16 delay;          /* 0x0E: frames before the item object is made */
    u16 item;           /* 0x10 */
    u8 unk12[0x28 - 0x12];
    DrawObjFull *owner; /* 0x28 */
    s32 obj;            /* 0x2C */
} OwnerItemFx;

extern u8 D_0030659C[];
s32 lookup_resource_compatibility_type_and_extra_halfword_candidate(void *slot, s16 id, s16 *out);
s8 Item_TypeOfId(s16 id);
s32 ItemObj_New(u16 id, s32 a);
void follow_resource_instance_from_normalized_actor_joint_basis_and_scaled_offset_candidate(DrawObjFull *o, void *fx, s32 joint);
void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(OwnerItemFx *fx);
void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(OwnerItemFx *fx) {
    DrawObjFull *owner = fx->owner;
    s16 id;
    u32 flags;
    s16 extra;

    switch (fx->step) {
    case 0:
        fx->step++;
        id = lookup_resource_compatibility_type_and_extra_halfword_candidate(&D_003967D0[owner->unkC7C], 0xC, &extra);
        if (id <= 0) {
            fx->step = 0xFF;
            return;
        }
        fx->item = id;
        flags = D_00716980[Item_TypeOfId(id)].flags;
        if (flags & 0x400) {
            fx->delay = D_0030659C[0] != 0 ? 3 : 6;
            fx->unk4 = 0;
        } else if (flags & 0x800) {
            fx->delay = D_0030659C[0] != 0 ? 0xD : 0x1A;
            fx->unk4 = 1;
        } else {
            fx->step = 0xFF;
            return;
        }
    case 1:
        if (--fx->delay < 0) {
            fx->step++;
            fx->obj = ItemObj_New(fx->item, 0);
    case 2:
            follow_resource_instance_from_normalized_actor_joint_basis_and_scaled_offset_candidate(owner, fx, 0xF);
        }
    }
}

void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, s32 a, f32 speed, s32 b);
/* Advances the four motion channels of an actor by a speed, blends them and sets its motion flags. */
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o, f32 speed, f32 w) {
    s32 r;
    dispatch_actor_category_cleanup_candidate(o, speed);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 1, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 1, speed, 0);
    r = (u8)advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 0);
    o->unk1F8 = w;
    o->unk218 = w;
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 1, w, 1.0f - w);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, o->unk1F8, 1.0f - o->unk1F8);
    if (o->type == 0) {
        if (o->unkCE3 != 0) {
            o->unkCE2 = o->unk1E4 >= o->unkCE3 ? 0x80 : 0;
            if (o->kind == D_0048BF7D[0]) {
                o->unkCE2 |= (o->ctrl.cur & 0xF3F) ? 0x40 : 0;
            }
        } else {
            o->unkCE2 = 0;
        }
    }
    return r;
}

Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(void *m, f32 *ofs, s32 a, s32 id, s32 variant, s32 flags, void *update);
void update_effect_with_random_yaw(Obj250L *e);
/* Makes an effect at an actor; with mode 2 it makes two more, each a random height above it, at half size. */
void spawn_actor_effect82_with_mode_selected_multiplicity_candidate(DrawObjFull *o, s32 mode) {
    Obj250L *fx;
    s32 big = mode >= 2;
    f32 p[3];

    fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, o->unk38, 0, 0x82, big, 0x1A193, update_effect_with_random_yaw);
    if (fx != NULL) {
        fx->unk23E = 0x100;
        fx->scale = big == 1 ? 0.5f : 1.0f;
    }
    if (mode == 2) {
        p[0] = o->unk38[0];
        p[2] = o->unk38[2];
        p[1] = o->unk38[1] + (f32)(func_001ADEF0(1) & 0xFFFF & 0x1F);
        fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, p, 0, 0x82, big, 0x1A193, update_effect_with_random_yaw);
        if (fx != NULL) {
            fx->unk23E = 0x100;
            fx->scale = 0.5f;
        }
        p[1] = o->unk38[1] + (f32)(func_001ADEF0(1) & 0xFFFF & 0x1F);
        fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, p, 0, 0x82, big, 0x1A193, update_effect_with_random_yaw);
        if (fx != NULL) {
            fx->unk23E = 0x100;
            fx->scale = 0.5f;
        }
    }
}

/* Steps an idle actor through its motions: starts each motion, then waits for it to end, counting down a timer or
   re-checking its target. */
void tick_idle_motion_zero_with_boundary_timer_and_target_refresh_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->unkE <= 0) {
                choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(t);
            }
        } else if (refresh_related_target_and_resource_choice_then_return_either_success_candidate(t) != 0) {
            switch_secondary_actor_to_target_policy_or_substate_seven_candidate(t);
        }
        break;
    case 5:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 10, 0.0f);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 10:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 11, 0.0f);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}

typedef struct {
    u8 padTo[0xCA4];
    f32 savedPos[3];
    f32 step[3];
    s16 count;
    s16 savedYaw;
    s16 yawStep;
    u8 saved[4];
    s16 savedC;
    s16 savedE;
} ApproachView;

void func_005A3160(Thing *t, f32 a, f32 b, s32 c, s32 d);
/* Spreads the stored position and yaw offsets over twenty calls, then puts the saved position, yaw and state back. */
void interpolate_cached_actor_position_and_yaw_over_twenty_calls_then_restore_state(Thing *t) {
    ApproachView *v = (ApproachView *)t;

    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        v->count = 0x14;
        v->step[0] /= v->count;
        v->step[1] /= v->count;
        v->step[2] /= v->count;
        v->yawStep /= v->count;
        func_005A3160(t, 0.0f, 10.0f, 4, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, v->step, t->pos);
        t->rot[1] += v->yawStep;
        if (--v->count <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)v->savedPos;
            t->rot[1] = v->savedYaw;
            t->act[0] = v->saved[0];
            t->act[1] = v->saved[1];
            t->act[2] = v->saved[2];
            t->act[3] = v->saved[3];
            *(s16 *)&t->unkC[0] = v->savedC;
            t->unkE = v->savedE;
        }
        break;
    }
}

typedef struct {
    f32 color[4];
    f32 unk10[4];
    f32 pos[3];
    f32 range;
    f32 reach;
} AnchorLight;

typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9[0x28 - 9];
    s32 record;
    u8 pad2C[0x70 - 0x2C];
    f32 pos[3];
} LightAnchorTask;

typedef struct {
    u8 pad0[0xABB];
    u8 sel;
    u8 padABC[0xAD1 - 0xABC];
    u8 sub;
} AnchorView;

typedef struct {
    u8 pad0[0x44];
    s32 subPose;
    u8 subDir;
    u8 pad49[0x4C - 0x49];
    s32 pose;
    u8 pad50[4];
    u8 dir;
} AnchorDoor;

typedef struct {
    f32 m[16];
} AnchorMat;

typedef struct {
    u8 pad0[0xB20];
    AnchorMat pose[1];
} AnchorPoses;

typedef struct {
    u8 pad[0x10E0];
} AnchorViewSlot;

extern AnchorLight D_006D7A20;
extern f32 D_006D79F0[][3];
extern AnchorPoses D_470090;
extern u8 D_476DD0[];
extern u8 D_003AEF74[];
s32 find_first_byte_id(u8 sel);
void *Zone_FindDoor(u8 id, u8 sub);
void *Zone_FindDoorSub(u8 id, u8 sub);
void flmatGetTrans(f32 *out, AnchorMat *m);
void func_3404F0(f32 *out, f32 *a, f32 *b);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(f32 *p, u8 *sub, s32 want);
s32 allocate_lighting_primary_record(AnchorLight *def, u8 group, u8 kind);
void func_00680CA0(s32 record);
void func_005436F0(void *t);
/* Builds a light from the preset at D_006D7A20 and binds it to the room surface under the door that the selected
   player view points at, placed at the actor's position moved by the door's offset. */
void create_room_surface_tagged_lighting_record_at_selected_actor_interaction_proxy_anchor_candidate(LightAnchorTask *t) {
    AnchorView *v = (AnchorView *)(D_476DD0 + D_003AEF74[0] * sizeof(AnchorViewSlot));
    AnchorLight l = D_006D7A20;
    s32 id;
    s32 idx;
    AnchorMat *m;
    u8 dir;
    f32 delta[3];
    u8 sub;

    if (D_003AEF74[1] == 0) {
        func_00680CA0(t->record);
        func_005436F0(t);
        return;
    }
    switch (t->state) {
    case 0:
        id = find_first_byte_id(v->sel) & 0xFF;
        if (v->sub == 0xFF) {
            AnchorDoor *d = Zone_FindDoor(id, v->sub);
            idx = d->pose;
            dir = d->dir;
            m = &D_470090.pose[idx];
        } else {
            AnchorDoor *d = Zone_FindDoorSub(id, v->sub);
            idx = d->subPose;
            dir = d->subDir;
            m = &D_470090.pose[idx];
        }
        flmatGetTrans(t->pos, m);
        flvecApplyMat33(delta, D_006D79F0[dir], (f32 *)m);
        func_3404F0(t->pos, t->pos, delta);
        *(Vec3 *)l.pos = *(Vec3 *)t->pos;
        query_floor_height_and_return_class_with_local_scratch_candidate(t->pos, &sub, 0);
        t->record = allocate_lighting_primary_record(&l, sub, 4);
        t->state++;
        break;
    case 1:
        break;
    }
}

typedef struct {
    u8 unk0[0x16];
    u8 blockMask;       /* 0x16 */
} SegHitDef;

typedef struct {
    u8 unk0[0x14];
    SegHitDef *def;     /* 0x14 */
    u8 unk18;
    u8 flags;           /* 0x19 */
    u8 unk1A;
    u8 result;          /* 0x1B */
    f32 end[3];         /* 0x1C */
    u8 unk28;           /* 0x28 */
} SegHit;

typedef struct {
    f32 from[3];        /* 0x00 */
    f32 dir[3];         /* 0x0C */
    u16 len;            /* 0x18 */
    u16 bone;           /* 0x1A */
} SegDef;

typedef struct {
    u8 unk0[2];
    u8 kind;            /* 0x02 */
    u8 unk3[0x34 - 3];
    u8 *bones;          /* 0x34 */
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x50 - 0x44];
    u8 mat[0x138];      /* 0x50 */
    s8 unk188;          /* 0x188 */
} SegOwner;

typedef struct {
    s32 kind;           /* 0x00 */
    SegDef *seg;        /* 0x04 */
} SegHitDefHolder;

typedef struct {
    Vec3 v0;
    Vec3 v1;
    u32 color[2];
} SegLine;

extern u8 D_4747C1[];
s32 func_00549EA0(f32 z, SegHit *h, f32 *a, f32 *b, f32 *out);
void func_341250(f32 *a, f32 *b);
void dispatch_class_zero_owner_contact_effect_basis_by_scene_event_candidate(SegHit *h, f32 *a, f32 *b, f32 *c, u8 kind);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(f32 *from, f32 *to, f32 *hit, f32 *normal, s32 a, s32 b, u8 *kind);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 disabled_feature_query_zero(s32 flag);
void flmatInit(f32 *m);
void flSetRenderState(s32 state, u32 value);
/* Sweeps an owner-bound segment against the scene and the actor regions, ends it at the first hit and records the contact. */
s32 query_owner_bound_segment_against_scene_and_actor_regions_with_contact_effects_candidate(SegHit *h, SegOwner *o, SegHitDefHolder *d, s32 *k, s32 *done) {
    SegDef *s = d->seg;
    f32 *m;
    Vec3 from;
    Vec3 to;
    Vec3 point;
    Vec3 normal;
    Vec3 hitPoint;
    Vec3 stop;
    f32 mat[16];
    SegLine line;
    s32 kind;
    u8 kind2;
    s32 r = 0;

    if (s->bone == 0xFFFF) {
        flvecApplyMat33(&from.x, (f32 *)s, (f32 *)o->mat);
        from.x += o->pos[0];
        from.y += o->pos[1];
        from.z += o->pos[2];
        flvecApplyMat33(&to.x, s->dir, (f32 *)o->mat);
        to.x = from.x + to.x * s->len;
        to.y = from.y + to.y * s->len;
        to.z = from.z + to.z * s->len;
    } else {
        m = ((f32 **)o->bones)[0x208 + s->bone];
        flvecApplyMat33(&from.x, (f32 *)s, (f32 *)m);
        from.x += m[0xC];
        from.y += m[0xD];
        from.z += m[0xE];
        flvecApplyMat33(&to.x, s->dir, (f32 *)m);
        to.x = from.x + to.x * s->len;
        to.y = from.y + to.y * s->len;
        to.z = from.z + to.z * s->len;
    }
    func_341250(&from.x, &to.x);
    if (h->flags & 0x10) {
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(&from.x, &to.x, h->end, &point.x, 0x2FFFF, 0, &kind) == 1) {
            if ((kind & 0x4002) && !(h->def->blockMask & 8)) {
                *k = (((u32)(kind & 0xFFFF0000) >> 16) & 0xF00) >> 8;
                if (kind & 2) {
                    if (D_4747C1[*k * 0x60] == 0) {
                        r = 1;
                    }
                } else {
                    r = 2;
                    *k += 0x10;
                }
                to = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
            } else {
                to = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
            }
        }
    }
    if (query_grid_b_first_list_with_triangle_segment_hit_candidate(&from.x, &to.x, &hitPoint.x, &normal.x, 0, 0, &kind2) == 1) {
        to = hitPoint;
        h->result = 2;
        *done = 1;
        r = 0;
        if (o->kind == 9 && kind2 == 0x81) {
            o->unk188 = 1;
        }
    }
    if (func_00549EA0(0.0f, h, &from.x, &to.x, &stop.x) != 0) {
        h->result = 0;
        r = 0;
        *done = 1;
        to = stop;
    } else if (h->result != 0 && !(h->def->blockMask & (1 << h->result))) {
        dispatch_class_zero_owner_contact_effect_basis_by_scene_event_candidate(h, &hitPoint.x, &point.x, &normal.x, kind2);
    }
    if (disabled_feature_query_zero(0x3D) != 0) {
        flmatInit(mat);
        flSetRenderState(0x1A, (u32)mat);
        line.color[1] = 0xFFFF0000;
        line.color[0] = 0xFFFF0000;
        line.v0 = from;
        line.v1 = to;
        project_and_emit_gouraud_line((WorldLine *)&line);
    }
    if (*done != 0) {
        h->unk28++;
    }
    return r;
}
