/* FILE 1 ONLY | game > enemies > zombie > zombie_23_f1.c */
/* GAME.BIN (File 1): guarded drafts, second set. Each sits under NON_MATCHING with one line on what differs; the
   original assembly still builds. */

#include "common.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"

/* An enemy as the hit-reaction code sees it. */
typedef struct HitThing {
    s8 active;              /* 0x000 */
    s8 visible;             /* 0x001 */
    u8 type;                /* 0x002 */
    u8 pad3;
    u8 unk4;                /* 0x004: 6 and 9 are the two kinds with their own reaction */
    u8 pad5[3];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 pad0C[0x38 - 0xC];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x115 - 0x94];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *held;             /* 0x11C: the object it is holding or held by */
    u8 pad120[0x138 - 0x120];
    s32 unk138;             /* 0x138 */
    u8 pad13C[4];
    u8 unk140;              /* 0x140: how it was hit: 1 or 2 count as a hard hit */
    u8 handler;             /* 0x141: its entry in D_006F74F0 */
    u8 pad142;
    u8 unk143;              /* 0x143: bit 4 raises the alarm */
    u8 pad144[0x544 - 0x144];
    s16 hp;                 /* 0x544 */
    u8 pad546[0xB1E - 0x546];
    u8 unkB1E;              /* 0xB1E: 1 hit by the held object, 6 hit */
    u8 behind;              /* 0xB1F: the held object is behind it */
    u8 padB20[0xB24 - 0xB20];
    struct HitThing *unkB24;    /* 0xB24: the one that hit it */
    u8 padB28[0xB98 - 0xB28];
    u8 set;                 /* 0xB98: its entry in D_0071A030 */
    u8 padB99[2];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[2];
    u8 unkB9E;              /* 0xB9E */
    u8 padB9F[0xBA3 - 0xB9F];
    u8 unkBA3;              /* 0xBA3 */
    u8 padBA4[0xBE8 - 0xBA4];
    u8 lastAct[2];          /* 0xBE8: action and step before this update */
    u8 padBEA[0xCEF - 0xBEA];
    u8 unkCEF;              /* 0xCEF */
    u8 padCF0[0xD1C - 0xCF0];
    u8 slots[0x10];         /* 0xD1C */
} HitThing;

extern void (*D_006F74F0[])(HitThing *t, u8 a);
extern u8 D_0071A075[];
extern u8 D_0023AD28;
void *Thing_GetHeldObject(HitThing *t);
s32 func_00346C50(f32 *from, f32 *to);
void clear_class_zero_actor_d2c_word_candidate(void *o);
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(HitThing *t, void *held, s16 lim);
s32 test_actor_state_outside_specific_primary_three_four_actions_candidate(HitThing *t);
void func_00554600(HitThing *t, s32 n);
void Net_ReportHit(HitThing *t);
void enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(HitThing *t);
s8 enter_hit_response_state(HitThing *t);
void enter_actor_primary_four_response(HitThing *t);
s32 test_actor_primary_three_substates_two_three_four_six_eight_candidate(HitThing *t);
s32 test_hit_response_below_limit(HitThing *t);
s32 test_actor_primary_four_substates_zero(HitThing *t);
s32 test_actor_primary_four_motion_frame_transition_windows_candidate(HitThing *t);
s32 test_actor_nonpositive_health_and_roster_status_one_candidate(HitThing *t);
void refresh_actor_control_and_store_explicit_substate_candidate(HitThing *t, u8 motion);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(void *t, s8 n);
void initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(u8 *args, u8 *slots);

/* Marks the one that hit `t` (if any) as having hit, so the hit is reported once. */
#define REPORT_HIT(t) \
    do { \
        if ((t)->unkB24 != NULL) { \
            (t)->unkB24->unkB1E = 6; \
            (t)->unkB1E = 6; \
        } \
        Net_ReportHit(t); \
    } while (0)

/* Reacts to a hit on an enemy that is in a hit-reaction action: reports the hit, takes its damage and picks its next
   reaction from its action and step. Always returns 1. */
s32 func_00678750(HitThing *t) {
    HitThing *held;
    void (*handler)(HitThing *, u8);
    u8 result;
    s32 hardHit = 0;
    s8 finished = 0;
    u8 motion;

    held = Thing_GetHeldObject(t);
    t->held = held;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        if (held != NULL && (held->type == 0 || held->type == 1)) {
            held->unkB1E = 6;
        }
    }
    if (held != NULL) {
        t->behind = (u32)(u16)((u16)((s16)func_00346C50(t->pos, held->pos) - t->yaw) + 0x4000) >> 15;
    } else {
        t->behind = 0;
    }
    handler = D_006F74F0[t->handler];
    if (t->unkB9B & 1) {
        handler(t, 0x11);
    } else {
        handler(t, 1);
    }
    if (t->unk138 > 0) {
        clear_class_zero_actor_d2c_word_candidate(held);
    }
    result = apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, held, 1000);
    if ((t->unk4 == 6 || t->unk4 == 9) && result == 2) {
        result = 0;
    }
    if (test_actor_state_outside_specific_primary_three_four_actions_candidate(t) != 0 && (t->unk143 & 0x10)) {
        if (!(D_0071A075[t->set * 0x60] & 8)) {
            func_00554600(t, 3);
        }
        D_0071A075[t->set * 0x60] |= 8;
    }
    t->lastAct[0] = t->act[0];
    t->lastAct[1] = t->act[1];

    if (t->act[0] == 2) {
        t->flags115 |= 1;
        switch (t->act[1]) {
        case 0:
        case 1:
            if (t->act[2] < 6) {
                REPORT_HIT(t);
                if (result) {
                    enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
                } else {
                    hardHit = enter_hit_response_state(t);
                }
            } else if (result) {
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else if ((t->unkCEF != 0 && t->unk140 == 1) || t->unk140 == 2) {
                hardHit = enter_hit_response_state(t);
            } else {
                t->unkCEF = 1;
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
            break;
        case 2:
            if (t->act[2] < 4) {
                REPORT_HIT(t);
                if (result) {
                    enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
                } else {
                    hardHit = enter_hit_response_state(t);
                }
            } else if (result) {
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
            break;
        case 8:
            if (t->act[2] < 5) {
                REPORT_HIT(t);
                t->hp = 0;
                result = 1;
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
                return 1;
            }
            break;
        default:
            if (result) {
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else {
                hardHit = enter_hit_response_state(t);
            }
            break;
        }
    } else if (t->act[0] == 3) {
        if (test_actor_primary_three_substates_two_three_four_six_eight_candidate(t) != 0) {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
        } else if (result) {
            enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
        } else if (test_hit_response_below_limit(t) != 0) {
            hardHit = enter_hit_response_state(t);
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
        }
    } else if (t->act[0] == 4) {
        if (test_actor_primary_four_substates_zero(t) != 0) {
            if (result == 1) {
                enter_actor_primary_four_response(t);
            } else {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
        } else if (test_actor_primary_four_motion_frame_transition_windows_candidate(t) != 0) {
            if (result) {
                enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
            } else if (t->unk140 == 1 || t->unk140 == 2) {
                hardHit = enter_hit_response_state(t);
            } else {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
        } else if (result) {
            enter_actor_primary_four_response(t);
            finished = 1;
        } else if (t->unk140 == 2) {
            enter_actor_primary_four_response(t);
            hardHit = 1;
            finished = 1;
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
        }
    } else {
        if (result) {
            enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(t);
        } else {
            hardHit = enter_hit_response_state(t);
            if (t->unk4 == 6 || t->unk4 == 9) {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(&D_0023AD28, t->slots);
            }
        }
    }

    if (result == 1) {
        if (t->unk4 == 6) {
            motion = 8;
        } else if (t->unk4 == 9) {
            motion = 9;
        } else if (test_actor_nonpositive_health_and_roster_status_one_candidate(t) != 0) {
            if (t->unkBA3 == 1) {
                motion = 0xB;
            } else {
                motion = 0xA;
            }
        } else if (t->unkBA3 == 1) {
            motion = 2;
        } else {
            motion = 0;
        }
        refresh_actor_control_and_store_explicit_substate_candidate(t, motion);
        D_0071A075[t->set * 0x60] = 1;
    } else if (result == 2 || hardHit != 0) {
        if (t->unk4 == 6) {
            t->act[0] = 3;
            t->act[1] = 6;
        } else {
            D_0071A075[t->set * 0x60] = 2;
            t->unkB9E = t->unkBA3 == 1 ? 2 : 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 9);
        }
    }
    if (t->act[0] == 4) {
        t->act[3] = finished;
    }
    return 1;
}

/* An enemy as the wait-time code sees it. */
typedef struct {
    u8 pad0[4];
    u8 unk4;                /* 0x04 */
    u8 pad5[3];
    u8 act[4];              /* 0x08: action, its step and sub-steps */
    s16 unkC;               /* 0x0C: a second countdown */
    s16 timer;              /* 0x0E: frames to wait */
    u8 pad10[0x9A - 0x10];
    s16 unk9A;              /* 0x09A */
    u8 pad9C[0x544 - 0x9C];
    s16 hp;                 /* 0x544 */
    u8 pad546[0xB9B - 0x546];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[0xC2A - 0xB9C];
    u8 unkC2A;              /* 0xC2A */
} WaitThing;

extern u8 D_0023BF7C;           /* frames per game frame */
u16 random_number(s32 n);
s16 func_00603480(void);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(WaitThing *t, u8 kind);
void randomize_actor_primary_one_substate_d_counter_when_related_and_phase_zero_candidate(WaitThing *t);
/* Sets an enemy's wait before its next move from its action and step: a fixed, random or difficulty-scaled number of
   frames (-1 when a downed fighter should not wait at all). */
#ifdef NON_MATCHING /* REG-ONLY, 95 words off, confidence high: asm read in full; the divisions by the frame-rate byte and the signed remainders compile to different shift and compare sequences; next: try the remainders on s32 temporaries */
void func_006782F0(WaitThing *t) {
    u8 step;

    t->timer = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0x19:
        case 0:
            t->timer = func_00603480();
            break;
        case 0x1A:
        case 1:
            t->timer = (random_number(1) % 600 + 300) / D_0023BF7C;
            break;
        case 8:
        case 7:
        case 3:
        case 2:
            t->timer = (random_number(1) & 1) + 2;
            break;
        case 0xD:
            t->timer = (random_number(1) & 1) + 2;
            t->timer |= (s16)((random_number(1) & 7) << 8);
            break;
        case 6:
            t->unkC = 60 / D_0023BF7C;
            t->timer = random_number(1) % 4 * 30 + 60;
            break;
        case 0x1C:
            t->unkC = 180 / D_0023BF7C;
            t->timer = random_number(1) % 5 * 30 + 120;
            break;
        case 4:
            t->unkC = random_number(1) & 7;
            t->timer = (random_number(1) & 1) + 2;
            break;
        case 0xA:
            t->unkC = random_number(1) & 7;
            t->timer = random_number(1) % 4 * 30 + 90;
            break;
        case 0x18:
            t->timer = 30;
            break;
        case 0x1D:
            t->unkC = t->unk9A;
            break;
        case 0x1F:
            t->unkC = 120 / D_0023BF7C;
            t->timer = ((random_number(1) & 3) * 60 + 60) / D_0023BF7C;
            break;
        case 0x24:
            t->timer = 120 / D_0023BF7C;
            break;
        }
        break;
    case 2:
        switch (t->act[1]) {
        case 0:
        case 1:
            t->unkC = (random_number(1) & 3) + 4;
            break;
        }
        break;
    case 4:
        if (t->unk4 == 6) {
            t->timer = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
            break;
        }
        step = t->act[1];
        if ((t->unkB9B & 1) && t->hp < 0 && (step == 0 || step == 2)) {
            t->act[2] = step >> 1;
            t->act[1] = 7;
        } else if ((step < 4 && (step & 1) == 0) || step == 9) {
            if (t->hp > 0) {
                t->timer = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
            } else {
                t->timer = -1;
            }
        }
        break;
    }
    randomize_actor_primary_one_substate_d_counter_when_related_and_phase_zero_candidate(t);
}
#endif
#undef MATS_SLOT
s32 func_00346C50(f32 *from, f32 *to);

extern u8 D_0023BF7C;
u16 random_number(s32 n);
