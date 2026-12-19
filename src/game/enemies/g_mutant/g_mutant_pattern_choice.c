// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > g mutant > g_mutant_pattern_choice.c */
/* The G-Mutant: setting its motion and hit effect, choosing the next step of its pattern, and the test for its death
   route. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "g_mutant.h"

extern void *gHitEffects[];
extern s16 gLoopIndex; /* a shared loop counter */
extern u8 D_006E0690[][5]; /* per variation: each layer's motion bank */
extern void *D_0023BF24; /* who hit it */
extern u8 D_006E0710[][6]; /* the patterns: steps of action 1, 0xFF ends one */
extern u16 D_0070BF30[];

void clear_class_zero_actor_d2c_word_candidate(void *o);
void activate_actor_animation_track_banks(Thing *t);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
                                                                                         u32 blend, f32 start);
void effect_family_noop(Thing *t, s32 a, s32 b, s32 c, s32 d);
s32 GMutant_GetKeepChanceFromHealth(Thing *t);
u8 Nav_NeighbourToward(u8 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);

/* NOT USED BY FILE 2: its own is in game/enemies/g_mutant/g_mutant_set_motion_f2.c. */
/* Starts a motion with the motion banks of one variation on its layers.
   File 1 only. */
void GMutant_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
        t->layers[gLoopIndex].unk10[0xB] = D_006E0690[set][gLoopIndex];
    }
    initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/g_mutant/g_mutant_hit_effect_f2.c. */
/* Runs the effect of the hit it took and resets the record the attacker keeps for the hit.
   File 1 only. */
void GMutant_RunHitEffect(Thing *t) {
    ((void (*)(Thing *, u8))gHitEffects[t->parts2[1]])(t, 0x1D);
    effect_family_noop(t, 0, 6, 6, 0);
    clear_class_zero_actor_d2c_word_candidate(D_0023BF24);
}

/* Starts action 1 at the next step of its pattern, with a random wait and the next route point in the direction it
   faces. Step 5 or 6 is kept with a chance that depends on its health (GMutant_GetKeepChanceFromHealth) and passed over
   otherwise.
   Both games. */
#ifdef NON_MATCHING /* 23 instructions differ: t and the chance swap s0 and s1 */
void GMutant_StartNextPatternStep(Thing *t) {
    u8 chance;

    if (GMutant_IdleIfNotRoomOwner(t)) {
        return;
    }
    t->act[0] = 1;
    t->act[1] = D_006E0710[FIELD(t, u8, 0xD23)][FIELD(t, u8, 0xD24)];
    t->act[2] = 0xFF;
    t->act[3] = 0;
    t->timer0 = D_0070BF30[random_number(1) & 7];
    t->nextNode = Nav_NeighbourToward(t->unkC44, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
    GMutant_StepPatternCursor(t);
    chance = GMutant_GetKeepChanceFromHealth(t);
loop:
    if ((t->act[1] == 5 || t->act[1] == 6) && random_number(1) % 100 >= chance) {
        GMutant_StepPatternCursor(t);
        goto loop;
    }
}
#endif

/* Tells whether it is in step 2 at phase 2 or 3, or in step 4 at phase 0 or 1. The name is a guess.
   Both games. */
s32 GMutant_IsInDeathRouteStep(Thing *t) {
    if (t->act[1] == 2 && (t->act[2] == 2 || t->act[2] == 3)) {
        return 1;
    }
    if (t->act[1] == 4 && t->act[2] <= 1) {
        return 1;
    }
    return 0;
}
