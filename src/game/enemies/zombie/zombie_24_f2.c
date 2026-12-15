/* FILE 2 ONLY | game > enemies > zombie > zombie_24_f2.c */
/* Zombie (type 1). */

#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"

s16 func_00346C50(const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, Vec3 *a, s16 ang, Vec3 *c, Vec3 *b);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

/* The members of a File 2 thing that thing.h places elsewhere. */
typedef struct {
    u8 pad0[0xC60];
    f32 route[3]; /* 0xC60 */
} ThingF2Route;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern u8 D_00386310[];
typedef struct {
    s32 v;
    u8 pad[0x5C];
} Row60W;
extern Row60W D_0071A040[];
extern Row60W D_0071A044[];
extern Row60W D_0071A048[];
void func_006050D0(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(Thing *t);
extern u8 D_0023BF7C;
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;
extern Row60 D_0071A05E[];
extern Row60 D_0071A071[];
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60 D_0071A054[];
extern Row60 D_0071A073[];
extern Row60S D_0071A06E[];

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
        func_003404F0(((ThingF2Route *)t)->route, &c.x, &b.x);
        t->unk9A = func_00346C50(t->pos, &c.x);
    } else {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    func_00678E60(t, 2, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Reappearance tick (act[2] 0, 1, 5): parks the actor at its row's stored position, then, when the room owner
   allows and the slot is free, refills hp, shows it and enters state 1 with the saved action 0x18. */
void func_0066EE30(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    D_0071A075[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        t->visible = 0;
        func_006050D0(t);
        func_00678E60(t, 0, 0);
        t->pos[0] = D_0071A040[t->set].v;
        t->pos[1] = D_0071A044[t->set].v;
        t->pos[2] = D_0071A048[t->set].v;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
            if (D_00386310[t->set] == 0xFF) {
                D_0071A075[t->set * 0x60] = 0;
                t->hp = t->maxHp;
                t->visible = 1;
                t->unkC2E = 0;
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x18);
            }
        }
        break;
    case 5:
        t->act[2] = 1;
        t->visible = 0;
        break;
    }
}

/* Fade-out tick (act[2] 0 to 3 and 5): starts motion 0x13, counts 20 frames, then lowers the colour bytes by 8 per
   frame until zero and hides the actor. */
void func_0066EFE0(Thing *t) {
    u8 c;

    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    D_0071A075[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x14;
        func_006050D0(t);
        func_00678E60(t, 0x13, 0);
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++;
            t->visible = 0;
            reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(t);
        } else {
            t->color[0] -= 8;
        }
        c = t->color[0];
        t->color[2] = c;
        t->color[1] = c;
        t->color[3] = c;
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    case 5:
        t->act[2] = 3;
        t->visible = 0;
        func_00678E60(t, 0x13, 0);
        break;
    }
}

/* Hidden-actor wait (act[2] 0 to 2): copies the record's row values, keeps the actor hidden until its row is set,
   waits the row's seconds, then saves the state and enters state 7/6. */
void func_0066F7D0(Thing *t) {
    s16 secs;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        t->visible = 0;
        D_0071A054[t->set].v = D_0071A073[t->set].v;
        D_0071A06E[t->set].v = D_0071A071[t->set].v % 8;
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->visible = 0;
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            secs = D_0071A071[t->set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 4);
        }
        break;
    }
}

/* Hides the actor until its record row is set and the row's seconds pass, then plays motion 0x14 and motion 0x37
   and enters state 4/0xC. */
void hide_for_triggered_delay_then_motion_36(Thing *t) {
    s16 secs;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            secs = D_0071A071[t->set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->visible = 1;
            func_00678E60(t, 0x14, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            func_00678E60(t, 0x37, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
        }
        break;
    }
}

/* Wait step (act[2] 0 to 2): keeps the actor hidden until its record row is set, waits the row's number of seconds,
   then enters state 2/0xB. */
void func_00673430(Thing *t) {
    s16 secs;

    t->unk54A = 0xD;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++;
    case 1:
        t->visible = 0;
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            secs = D_0071A071[t->set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->visible = 1;
            t->act[0] = 2;
            t->act[1] = 0xB;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
