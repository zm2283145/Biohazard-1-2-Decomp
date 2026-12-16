/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_5_f1.c */
/* Mutant shark Neptune (type 26). */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "neptune_shark.h"

/* Neptune's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0x115];
    u8 unk115;               /* 0x115: (flags) */
} Neptune;

extern s16 D_0023B0B0[4]; /* by the side it was hit on: how fast it turns */
extern u8 D_0023BF7C; /* frames per game frame */
extern void *D_0023BFA8; /* who hit it */
extern void (*D_006F74F0[])(Thing *, s32); /* the effects of the kinds of hits */
extern EnemySet D_0071A030[];

s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, void *o, s16 lim);
void clear_class_zero_actor_d2c_word_candidate(void *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, u8 kind);
u16 random_number(s32 n);
int is_session_submode_1_or_2(void);
void Player_CountHit(void *o);
u16 return_cached_target_bearing_relative(Thing *t, void *o);
void set_actor_6ce_descriptor_after_track_count_scan_candidate(Thing *t, s32 motion, s32 a, s32 b, f32 start);
void *Thing_GetHeldObject(Thing *t);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Places it at x 450, with the z of the thing in D_0023BFAC, or two times in three a random z from 5700 up to 7600. */
#ifdef NON_MATCHING /* 9 words: the random numbers are in other registers, an argument is set an instruction later */
void set_start_position(Thing *t) {
    u32 pick;
    u32 n;

    FIELD(t, u32, 0x38) = 0x43E10000;
    t->pos[2] = D_0023BFAC->pos[2];
    t->rot[1] = 0x4000;
    pick = ((random_number(1) & 0xFFFF) % 3U) & 0xFFFF;
    if (pick != 0) {
        n = ((random_number(1) & 0xFFFF) % 20U) & 0xFFFF;
        t->pos[2] = (f32)0x1644 + 100.0f * (f32)n;
    }
}
#endif

/* Action 3, steps 0 to 2. Flinches from a hit: motion 0xC, or 0xD after the hardest (step 2), then starts over. */
void func_0069B720(Thing *t) {
    s32 motion;

    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x3E;
        }
        t->act[2] = 1;
        t->unk9A = D_0023B0B0[t->unkB1F];
        switch (t->act[1]) {
        case 0:
        case 1:
            motion = 0xC;
            break;
        case 2:
            motion = 0xD;
            break;
        }
        /* match: one argument more than the function takes, as in the original */
        set_actor_6ce_descriptor_after_track_count_scan_candidate(t, motion, 0xA, 0, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            reset_actor_6ce_route_shape(t);
        }
        break;
    }
}

/* Starts action 1 at step 0, or at step 1 when unk4 is not 0. */
void select_actor_6ce_primary_one_variant(Thing *t) {
    if (t->unk4 == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    } else {
        t->act[0] = 1;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    }
}

/* Starts action 1 at step 0, or action 2 at step 1 when unk4 is not 0. */
void select_actor_6ce_variant_primary_one(Thing *t) {
    if (t->unk4 == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    } else {
        t->act[0] = 2;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    }
}

/* Takes a hit: remembers the attacker and the side it came from (unkB1F, in quarter turns), takes the damage off and
   starts action 3 at the step for how hard it was (parts2[0]). Returns 0, with action 4 started, when the hit kills
   it. */
s32 func_0069BBE0(Thing *t) {
    s8 result;

    D_0023BFA8 = Thing_GetHeldObject(t);
    t->attacker = D_0023BFA8;
    t->unkB1F = (u16)((u32)(u16)(return_cached_target_bearing_relative(t, D_0023BFA8) & 0xC000) >> 14);
    *(s16 *)t->unk10 = 8 / D_0023BF7C;
    ((Neptune *)t)->unk115 |= 1;
    result = apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, D_0023BFA8, 1000);
    D_006F74F0[t->parts2[1]](t, 0x1A);
    D_0071A030[t->set].hp = t->hp;
    clear_class_zero_actor_d2c_word_candidate(D_0023BFA8);
    if (result == 1) {
        t->unk32 = 0xFF;
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Player_CountHit(D_0023BFA8);
        return 0;
    }
    switch (t->parts2[0]) {
    case 0:
        break;
    case 1:
        t->act[0] = 3;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        break;
    case 2:
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        break;
    }
    return 1;
}

/* In an online session, tells the other players about the shark's new action. */
void forward_actor_6f18a0_transition_one(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    }
}

/* Action 4: plays its death motion (14 then 15), counts a kill for the target and floats up 20 units after 50
   frames. */
void Neptune_DieAndFloat(Thing *t) {
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
        Player_CountHit(D_0023BFAC);
        /* fall through */
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x46;
        }
        t->act[2] = 1;
        t->act[3] = 1;
        t->hp = -1;
        D_0071A030[t->set].hp = -1;
        t->timer0 = 50;
        t->shadowDef = NULL;
        set_actor_6ce_descriptor_after_track_count_scan_candidate(t, 14, 10, 0, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_00239D14) != 0) {
            t->act[2] = 99;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(t, 15, 10, 0, 0.0f);
        }
        break;
    default:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        if (--t->timer0 <= 0) {
            t->act[3]++;
            t->accel[0] = D_00239CF0;
            t->accel[1] = D_00239E38;
            t->accel[2] = 20.0f + t->pos[1];
        }
        break;
    case 2:
        t->noFloor = 1;
        t->pos[1] += t->accel[0];
        t->vel[1] += t->accel[1];
        if (t->accel[2] <= t->pos[1]) {
            t->act[3]++;
            t->pos[1] = t->accel[2];
        }
        break;
    default:
        t->noFloor = 1;
        break;
    }
}
