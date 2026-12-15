/* GAME.BIN: enemies that wait for their set's trigger before appearing in the room. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 state; /* 0x00 */
    u8 unk1; /* 0x01 */
    u16 yaw; /* 0x02 */
    s32 pos[3]; /* 0x04 */
} RelocRecord; /* 0x10 */

typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;

typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;

extern u8 D_0023BF7C;
extern u8 D_00386310[];
extern u32 D_0048AD90[];
extern u8 D_0048AEB0[];
extern Row60 D_0071A054[];
extern Row60 D_0071A05E[];
extern Row60S D_0071A06E[];
extern Row60 D_0071A071[];
extern Row60 D_0071A073[];
extern Row60 D_0071A075[];

u16 func_001ADEF0(s32 n);
void EvFlag_PutAsOurs(s32 id, s32 on);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 room, u16 variant, u16 slot);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 flag);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
    Thing *t, s32 act, s32 step);

/* An unowned enemy can return at the position and heading saved for this room variant. */
void lookup_room_relocation(Thing *t) {
    RelocRecord *r;

    t->unk54A |= 1;
    t->visible = 0;
    if (D_00386310[t->set] == 0xFF) {
        r = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(
            t->scenario, D_0048AEB0[t->scenario], t->unkBAC[9]);
        if (r != NULL) {
            D_0071A075[t->set].v = 0;
            D_0071A073[t->set].v = r->unk1;
            t->pos[0] = r->pos[0];
            t->pos[1] = r->pos[1];
            t->pos[2] = r->pos[2];
            t->rot[1] = r->yaw;
            t->hp = t->maxHp;
            t->unkD7B = 0;
            t->unkBA5 = 1;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                t, 0xA, r->state);
        }
    }
}

/* Copy the initial set state, then wait out its delay in motion zero. */
void func_0066F7D0(Thing *t) {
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
            t->unkE = (s16)D_0071A071[t->set].v * 60 / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                t, 7, VER(6, 4));
        }
        break;
    }
}

/* The delay runs while the enemy is hidden. Both motions play after it appears. */
void hide_for_triggered_delay_then_motion_36(Thing *t) {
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
            t->unkE = (s16)D_0071A071[t->set].v * 60 / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->visible = 1;
            func_00678E60(t, VER(0x36, 0x14), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            func_00678E60(t, VER(0x68, 0x37), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                t, 4, 0xC);
        }
        break;
    }
}

/* The set delays the entrance. The enemy's own timer controls when to set the event flag and leave the sequence. */
void run_triggered_motion_36_8_57_58_chain_then_publish_flag_and_exit(Thing *t) {
    u8 flag;
    u32 word;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        t->unkC37 = 0;
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A071[t->set].v * 60 / D_0023BF7C;
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->visible = 1;
            func_00678E60(t, VER(0x36, 0x14), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            func_00678E60(t, VER(8, 3), 0);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, VER(0x57, 0x32), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            t->unkE = t->unkBAC[6] * 60 / D_0023BF7C;
            func_00678E60(t, VER(0x58, 0x33), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 5:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            t->act[2]++;
            flag = t->unkBAC[5];
            word = D_0048AD90[flag >> 5];
            if (!(word & (1U << (flag & 0x1F)))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            func_00678E60(t, VER(0x68, 0x37), 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 6:
        t->unkC94 &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                t, 4, 0xC);
        }
        break;
    }
}

/* Start at a random frame as soon as the set triggers. The timer runs while the enemy is visible. */
void wait_hidden_for_trigger(Thing *t) {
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
        /* fall through */
    case 1:
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            t->visible = 1;
            t->unkE = (s16)D_0071A071[t->set].v * 60 / D_0023BF7C;
            func_00679280(t, VER(0x61, 0x2F), 0, (f32)(func_001ADEF0(1) % 70));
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
