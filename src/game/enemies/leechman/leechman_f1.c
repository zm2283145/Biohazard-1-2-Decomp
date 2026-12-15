/* FILE 1 ONLY | game > enemies > leechman > leechman_f1.c */
/* Leechman (type 27).
 *
 * Its actions are in D_006D6F20: 1 moving (steps in D_006D6F40), 2 attacking, 3 hurt, 4 down or dead, 5 in another room
 * or hidden (steps in jtbl_006D6FB0). It can leave its room and come out again in another one, at one of the points
 * D_006FC040 has for it. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "leechman.h"
#include "object.h"
#include "options.h"
#include "vu0.h"

/* Four angles, copied at once. */
typedef struct {
    s16 v[4];
} Angles;

/* The leechman's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xCD8];
    u8 slots[0x10];          /* 0xCD8 */
    s8 unkCE8;               /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;               /* 0xCFC */
    u8 padCFD[0xD2C - 0xCFD];
    s16 wait;                /* 0xD2C: frames before it leaves its room */
    s16 chaseTime;           /* 0xD2E: frames spent waiting or chasing in this room */
    u8 padD30[0xD32 - 0xD30];
    s8 unkD32;               /* 0xD32: the player it remembers (-1: none) */
    u8 unkD33;               /* 0xD33 */
} Leechman;

extern f32 D_00239E18; /* 2 pi */
extern void *D_0023B00C[];
extern void *D_0023B010[];
extern Vec4f *D_0023B014[];
extern s8 D_0023BE14; /* how many players are in the game */
extern u8 D_0023BF7C; /* frames per game frame */
extern DrawObjFull D_00476DD0[]; /* the players */
extern void (*D_006D6F20[])(Thing *t); /* its actions */
extern u8 D_006D6FC8[];
extern Vec3 D_006D7030;
extern f32 D_006E6D10[];
extern s8 D_006FC010[]; /* per room: how many points it has for a leechman to come out at */
extern u8 D_006FC02B[];
extern s32 D_006FC0AC[];

void build_rotated_actor_displacement_candidate_0062CA30(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
void *create_callback_task(void *owner, void *fn);
void decrement_actor_c2e_timer(Thing *t);
void enqueue_work_pointer_with_tags2_7(void *t);
u8 find_unowned_flagged_resource_id_by_group_and_content_candidate(u8 group, s32 content);
void func_340310(s16 x, s16 y, s16 z, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s16 func_346C50(f32 *from, f32 *to);
void func_00577870(Thing *t, void *defs, void *slots);
void func_0059F200(Thing *t);
s32 get_first_room_owner(u16 room);
s32 is_idle(void);
s32 is_session_submode_1_or_2(void);
void *memset(void *p, s32 c, u32 n);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
s32 refresh_related_target_and_resource_choice_then_return_either_success_candidate(void *o);
s8 reject_room_1b_or_nonvariant_two_room20(u8 group, u16 room);
s32 resolve_resource_byte_id_table16_00551650(u8 id);
s8 return_cached_actor_slot_plus_one(Thing *t);
void select_secondary_actor_initial_motion(Thing *t);
void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 a);
void switch_secondary_actor_to_target_policy_or_substate_seven_candidate(void *o);
void Thing_UpdateTargetRelation(Thing *t, void *target);
void update_actor_peer_flag_mask_and_last_new_flagged_slot(Thing *t);
void update_phase_fractions(DrawObjFull *o);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);

/* Action 1, step 3. Walks along the route points (motion 2) until its wait is over, it finds a target or an item to go
   for, or it runs into what step 13 is for. */
void follow_heading_route_goal_with_limited_turn_and_timed_behavior_refresh_candidate(Thing *t) {
    s32 frames;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 2, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (t->unkBE8[0] != 1 || t->unkBE8[1] != 3) {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, t->unkB9D);
        } else {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->unkB9D);
        }
        break;
    case 1:
        refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->unkB9D);
        t->rot[1] += S16_ClampAbs(func_346C50(t->pos, (f32 *)t->unkC44) - t->rot[1], 0xB6);
        frames = t->unkE - 1;
        t->unkE = frames;
        if ((s16)frames < 0) {
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(t);
        } else if (refresh_related_target_and_resource_choice_then_return_either_success_candidate(t) != 0) {
            switch_secondary_actor_to_target_policy_or_substate_seven_candidate(t);
        } else if (probe_forward_interaction_for_numeric_scenario_28_room_32_and_resource_one((DrawObjFull *)t) != 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 0xD);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_006F4DC0[t->unkBA1].speed);
        break;
    }
}

/* Runs the leechman for one frame: remembers where it was, answers a hit, sends it to action 5 when it is past step 0
   in another room than its set says, runs its action, moves it by its motion and tells the other players what
   changed. */
void update_secondary_actor(Thing *t) {
    Leechman *leech = (Leechman *)t;
    s32 r;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Angles *)t->prevRot = *(Angles *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (*(s16 *)t->unkC > 0) {
        (*(s16 *)t->unkC)--;
    }
    if (t->unk13F != 0) {
        r = Leechman_TakeHit(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                func_0059F200(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    if (t->scenario != D_0071A030[t->set].room && t->act[0] != 5 && t->act[1] != 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[3] = 0;
        t->act[2] = 0;
    }
    D_006D6F20[t->act[0]](t);
    if (t->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
    update_actor_peer_flag_mask_and_last_new_flagged_slot(t);
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006D6FC8, leech->slots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    send_once_actor_event_from_four_scenario_tables_candidate(t, 3);
    /* match: the original tests the result and does nothing with it. */
    if (is_session_submode_1_or_2() == 1) {
        return;
    }
}

/* In scenario 0x1C, room 0x20, on the machine that runs the room: whether the leechman walks into the room's object
   with entry 1 of the model table. */
s32 probe_forward_interaction_for_numeric_scenario_28_room_32_and_resource_one(DrawObjFull *o) {
    Vec3 p = D_006D7030;

    if (D_00306590.scenario != 0x1C || o->unk1E2 != 0x20) {
        return 0;
    }
    if (D_0048BF60.unk1D != get_first_room_owner(o->unk1E2)) {
        return 0;
    }
    flvecRotY(&p.x, D_00239E18 * (s32)(u16)o->unk92 / 65536.0f);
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

/* Whether it should leave its room (action 1, step 11); only the machine that runs the room decides. It leaves when no
   player is there, when an item of kind 0x3200 lies in other rooms it can come out in but not in this one, when the
   player it remembers is in such a room, or when its wait is over. */
s32 decide_room_resource_action_from_owner_peer_presence_and_candidate_rooms(Thing *t) {
    s32 i;
    s32 found = 0;
    DrawObjFull *p = D_00476DD0;
    s32 hit;
    s32 room;

    if (t->unkB9A == 0) {
        return 0;
    }
    if (D_0048BF60.unk1D != get_first_room_owner(t->scenario)) {
        return 0;
    }
    if (t->unk520 == 5) {
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++, p++) {
        if (p->active != 0 && p->visible != 0 && Char_IsOutOfGame(p, 0) == 0 && p->unk1E2 == t->scenario) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        return 1;
    }
    hit = 0;
    for (room = 1; room < 35; room++) {
        if (D_006FC010[room] != 0 && reject_room_1b_or_nonvariant_two_room20(t->unkBA9, room) == 0 &&
            find_unowned_flagged_resource_id_by_group_and_content_candidate(room, 0x3200) != 0) {
            hit = 1;
            if (room == t->scenario) {
                hit = 2;
                break;
            }
        }
    }
    if (hit == 1) {
        return 1;
    }
    if (return_cached_actor_slot_plus_one(t) != 0) {
        return 1;
    }
    return ((Leechman *)t)->wait < 0;
}

/* Action 5, step 3. Comes out in a room: hidden 221 above point unkBAC[0] for a while, then it appears with motion 5
   and idles. */
void reenter_secondary_actor_from_cached_room_point_selector_after_policy_delay_candidate(Thing *t) {
    Leechman *leech = (Leechman *)t;
    ReenterDelays delays;
    s8 point;
    u8 room;

    t->unk54A |= 0xD;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unkC82 = 1;
        if (D_006FC010[t->scenario] > 0) {
            room = t->scenario;
            delays = D_0023A8A8;
            point = t->unkBAC[0];
            copy_room_position_candidate_when_signed_index_in_range_candidate(t->pos, room, point);
            t->pos[1] += 221.0f;
            t->unkE = delays.frames[admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate(
                (s8)t->scenario, point)];
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x35);
        } else {
            t->act[2] = 0xFF;
        }
        leech->wait = 3600 / D_0023BF7C;
        if (leech->unkD33 == 0) {
            func_00542390(t);
        }
        break;
    case 1:
        t->unkC82 = 1;
        if (--t->unkE < 0) {
            t->act[2]++;
            t->visible = 1;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 5, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            D_0071A030[t->set].unk2A = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(t);
        }
        break;
    }
}

/* Action 0. Sets a new leechman up and starts the action its set asks for: hidden or in another room (action 5), down
   (action 4) or up and about (action 1). */
void initialize_secondary_actor_5cb710_material_motion_defaults_and_room_restore_candidate(Thing *t) {
    Leechman *leech = (Leechman *)t;
    Vec4f *src;
    u8 c;

    func_340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023B00C[0];
    t->unk1D8 = D_0023B010[0];
    src = D_0023B014[0];
    t->unkC70 = *src;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 0xB;
    t->unk552 = 0x15;
    leech->unkCE8 = 0;
    leech->unkCFC = 0;
    memset(t->unkBE8, 0, 4);
    memset(t->unkC, 0, 8);
    t->unkBD0 = 150.0f;
    t->unkBCC = 150.0f;
    t->unkC90 = 0x10000;
    t->unkC8C = 0x10000;
    t->unkBDA = 0x2D8;
    t->unkBDC = 0x71C;
    t->unkC37 = 0;
    leech->wait = 3600 / D_0023BF7C;
    leech->unkD32 = -1;
    if (t->def < 8) {
        t->unkAA8 = D_006E6D10[t->def];
    } else {
        t->unkAA8 = 0;
    }
    c = t->set;
    if (D_0071A030[c].room != D_00306590.unk1C) {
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
        if (D_0071A030[c].unk45 & 3) {
            t->act[0] = 4;
            t->act[1] = t->unkB9E;
            t->act[2] = 5;
            t->act[3] = 0;
            if (t->act[1] != 0 && t->act[1] != 2 && t->act[1] != 4 && t->act[1] != 6) {
                t->act[1] = 0;
            }
            func_0059F200(t);
            t->unkC36 = 1;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            if (t->hp <= 0) {
                t->hp = t->maxHp;
            }
            func_0059F200(t);
            t->unkC36 = 1;
        }
    }
    select_secondary_actor_initial_motion(t);
    if (leech->unkD33 == 0) {
        func_00542390(t);
    }
    create_callback_task(t, update_phase_fractions);
    if (is_idle() == 1) {
        D_006FC02B[0] = 0;
        D_006FC0AC[0] = 0;
    }
}

/* Action 1. Updates target awareness, checks whether it should leave the room, and runs its movement step. */
void Leechman_RunAction1(Thing *t) {
    Leechman *leech = (Leechman *)t;

    func_00604750(t, t->sightRange, t->sightAngle, t->unkBD0, 0x15);
    if (t->always != 0 && t->act[1] >= 0 && t->act[1] < 4) {
        leech->wait--;
    } else if (t->act[1] >= 4 && t->act[1] < 7) {
        DrawObjFull *target = t->target;
        u8 found = refresh_related_target_and_resource_choice_then_return_either_success_candidate(t);

        if (t->always != 0 && D_0048BF60.unk1D == get_first_room_owner(t->room) && t->act[2] != 0 && target != NULL) {
            if ((target->status & 2) && (target->flags & 0x10000) && t->room != 0x20) {
                s32 i;
                s32 count = 0;

                /* match: Leechman_RunAction1 loads the 4-byte player count word with lw; line 213 reads s8. */
                for (i = 0; i < *(s32 *)&D_0023BE14; i++) {
                    DrawObjFull *p = &D_00476DD0[i];

                    if (Char_IsOutOfGame(p, 0) == 0 && p->isNpc != 0 && p != target && t->room == p->room) {
                        count++;
                    }
                }
                if (count > 0) {
                    save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 11);
                    return;
                }
            } else {
                if (found == 0 && return_cached_actor_slot_plus_one(t) != 0) {
                    save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 11);
                    return;
                }
                if (leech->chaseTime > 7200 / D_0023BF7C) {
                    save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 11);
                    return;
                }
            }
        }
    }
    if (t->act[1] == 10) {
        t->unkC37 = 0;
    } else {
        t->unkC37 = 1;
    }
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    D_006D6F40[t->act[1]](t);
}

/* Action 1, step 0. Stands still (motion 0) until its wait is over or it finds a target or an item to go for. From
   act[2] 5 or 10 it plays motion 10 or 11 first. */
void tick_idle_motion_zero_with_boundary_timer_and_target_refresh_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2) {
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
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 10:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 11, 0.0f);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}
