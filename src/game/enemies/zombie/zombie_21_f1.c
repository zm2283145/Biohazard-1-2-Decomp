// cc: mwcps2-3.0b52-030722 -O3
/* FILE 1 ONLY | game > enemies > zombie > zombie_21_f1.c */
/* File 1 game overlay: the two timed entrances of an enemy that waits hidden for its row flag or an event flag. */
#include "thing.h"
#include "gamedecl.h"

extern u8 D_0023BF7C;          /* frames per game frame */
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u32 D_0048AD90[];       /* the event flags */

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
u16 random_number(s32 n);
void EvFlag_PutAsOurs();
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void func_00678E60(Thing *t, s32 motion, s32 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate();
void func_00679370(Thing *t, s32 motion, s32 mode);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);

/* The entrance's own byte: its wait in seconds or its event flag. */
typedef struct {
    u8 pad0[0xBB1];
    u8 value; /* 0xBB1 */
} EntranceThing;

/* Action handler: step 0 hides the actor and, once its row flag is set, takes the delay from the row and publishes the action record; step 1 counts the delay down, then shows the actor and either jumps to step 3 (stage values all 1) or starts motion 8 with a time from the byte at 0xBB1; steps 2 to 5 run the animation and chain motion 8, motion 0x68 and the return to action 4 step 0xC. */
void func_00673030(Thing *t) {
    s16 left;
    u8 who;
    s16 delay;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A05E[t->set * 0x60] != 0) {
            t->act[2]++;
            who = t->set;
            delay = D_0071A071[who * 0x60];
            t->unkE = delay * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1, delay, who);
        }
        break;
    case 1:
        left = t->unkE - 1;
        t->unkE = left;
        if (left <= 0) {
            t->visible = 1;
            if (D_003065AA[0] == 1 && D_003065AA[1] == 1 && D_003065AA[2] == 1) {
                t->act[2] = 3;
                func_00678E60(t, 0x36, 0);
            } else {
                t->act[2]++;
                t->unkE = ((EntranceThing *)t)->value * 0x3C / D_0023BF7C;
                func_00679370(t, 8, 0);
                activate_actor_animation_track_banks(t);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        left = t->unkE - 1;
        t->unkE = left;
        if (left <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 8, 0);
        }
        break;
    case 4:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 0x68, 0);
        }
        break;
    case 5:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
        }
        break;
    }
}

static inline s32 EvFlagIsSet(s32 id) {
    u8 b = id;
    u32 word = D_0048AD90[b >> 5];
    return (word & (1 << (b & 0x1F))) != 0;
}

/* Action handler: step 0 shows the actor, jumps to step 3 when its event flag is already set, otherwise starts motion 0x58 at a random frame; step 1 waits for the row flag, then sets the timer from the row; step 2 counts the timer down, raises the event flag and starts motion 0x59; step 3 waits for the animation, then enters state 1. */
void func_00673560(Thing *t) {
    s16 left;
    u8 flag;
    s32 id;

    t->unk54A = 0xD;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        if (((EntranceThing *)t)->value != 0) {
            if (EvFlagIsSet(((EntranceThing *)t)->value)) {
                t->act[2] = 3;
                func_00678E60(t, 0, 0);
                clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
                break;
            }
        }
        func_00679280(t, 0x58, 0, (f32)(s32)(random_number(1) % 0x50));
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (D_0071A05E[t->set * 0x60] != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A071[t->set * 0x60] * 0x3C / D_0023BF7C;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        left = t->unkE - 1;
        t->unkE = left;
        if (left <= 0) {
            t->act[2]++;
            id = ((EntranceThing *)t)->value;
            if (id != 0) {
                flag = id;
                if (!EvFlagIsSet(flag)) {
                    EvFlag_PutAsOurs(flag, 1);
                }
            }
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
            func_00678E60(t, 0x59, 0);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 1);
        }
        break;
    }
}
