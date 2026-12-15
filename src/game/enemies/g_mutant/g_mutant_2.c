// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > g mutant > g_mutant_2.c */
/* G-Mutant (type 29): starting its motions and its patterns of action 1. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

extern void *D_006F74F0[];
extern s16 D_0023BF30; /* a shared loop counter */
extern u8 D_006E0690[][5]; /* per variation: each layer's motion bank */
extern void *D_0023BF24; /* who hit it */
extern u8 D_006E0710[][6]; /* the patterns: steps of action 1, 0xFF ends one */
extern u16 D_0070BF30[];

void clear_class_zero_actor_d2c_word_candidate(void *o);
void activate_actor_animation_track_banks(Thing *t);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
                                                                                         u32 blend, f32 start);
void effect_family_noop(Thing *t, s32 a, s32 b, s32 c, s32 d);
s32 func_00656040(Thing *t);
void resolve_state_one_pattern_sentinel_and_update_literal_cursor(Thing *t);
s32 func_00659F10(Thing *t);
u8 Nav_NeighbourToward(u8 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/g_mutant/g_mutant_7_f2.c. */
/* Starts a motion, with the motion banks of one variation on its layers. */
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
        t->layers[D_0023BF30].unk10[0xB] = D_006E0690[set][D_0023BF30];
    }
    initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/g_mutant/g_mutant_4_f2.c. */
/* Runs the effect of the hit it took (D_006F74F0 by parts2[1]) and clears the attacker's frame count (unkD2C). */
void func_00659BF0(Thing *t) {
    ((void (*)(Thing *, u8))D_006F74F0[t->parts2[1]])(t, 0x1D);
    effect_family_noop(t, 0, 6, 6, 0);
    clear_class_zero_actor_d2c_word_candidate(D_0023BF24);
}

/* Starts action 1 at the next step of its pattern, with a random wait and the next route point in the direction it
   faces. Steps 5 and 6 are passed over at a chance that depends on its health
   (func_00659F10). */
#ifdef NON_MATCHING /* 23 instructions differ: t and the chance swap s0 and s1 */
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t) {
    u8 chance;

    if (func_00656040(t)) {
        return;
    }
    t->act[0] = 1;
    t->act[1] = D_006E0710[FIELD(t, u8, 0xD23)][FIELD(t, u8, 0xD24)];
    t->act[2] = 0xFF;
    t->act[3] = 0;
    FIELD(t, u16, 0xC) = D_0070BF30[random_number(1) & 7];
    t->unkC9B = Nav_NeighbourToward(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
    resolve_state_one_pattern_sentinel_and_update_literal_cursor(t);
    chance = func_00659F10(t);
loop:
    if ((t->act[1] == 5 || t->act[1] == 6) && random_number(1) % 100 >= chance) {
        resolve_state_one_pattern_sentinel_and_update_literal_cursor(t);
        goto loop;
    }
}
#endif

/* Whether it is in step 2 at act[2] 2 or 3, or in step 4 at act[2] 0 or 1. */
s32 test_reaction_substate_and_phase_for_alternate_death_route(Thing *t) {
    if (t->act[1] == 2 && (t->act[2] == 2 || t->act[2] == 3)) {
        return 1;
    }
    if (t->act[1] == 4 && t->act[2] <= 1) {
        return 1;
    }
    return 0;
}
