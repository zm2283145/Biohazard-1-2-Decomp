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
#include "g_mutant_pattern.h"
#include "vu0.h"

extern void *gHitEffects[];
extern s16 gLoopIndex; /* a shared loop counter */
extern u8 D_006E0690[][5]; /* per variation: each layer's motion bank */
extern void *D_0023BF24; /* who hit it */

void clear_class_zero_actor_d2c_word_candidate(void *o);
void activate_actor_animation_track_banks(Thing *t);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
                                                                                         u32 blend, f32 start);
void effect_family_noop(Thing *t, s32 a, s32 b, s32 c, s32 d);

GMutantRecoilPreset D_006E0580[34] = {
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { -2000, -937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { -2000, -937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
    { 1500, 937, 6 },
};

#ifndef VERSION_F2
/* Motion bank of each layer, by variation. */
u8 D_006E0690[3][5] = {
    { 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 0, 1, 1, 1, 1 },
};
#endif

u16 D_0070BF30[64] = {
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
};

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

/* Steps up to two active bone-recoil slots on the G-mutant, tilting each bone away from the local hit direction and
   decaying the angles back to zero.
   Both games. */
void GMutant_StepBoneRecoil(GMutantRecoilView *t) {
    Vec3 localDir;
    f32 inv[16];
    s8 i;
    f32 ax;
    f32 az;
    f32 *pz;

    for (i = 0, pz = &localDir.z; i < 2; i++) {
        switch (t->recoil[i].phase) {
        case 0:
            return;
        case 1:
            if (--t->recoil[i].timer == 0) {
                t->recoil[i].phase++;
            }
            break;
        case 2:
            flmatInvert(inv, t->e.mtx);
            flvecApplyMat33(&localDir.x, t->e.hitDir, inv);
            t->recoil[i].phase++;
            ax = localDir.x;
            az = *pz;
            if (ax < 0.0f) {
                ax *= -1.0f;
            }
            if (az < 0.0f) {
                az *= -1.0f;
            }
            t->recoil[i].angX = D_006E0580[t->recoil[i].boneIdx].a;
            t->recoil[i].angY = D_006E0580[t->recoil[i].boneIdx].b;
            if (ax > az) {
                t->recoil[i].angX = (s16)(s32)((f32)t->recoil[i].angX * localDir.x);
                t->recoil[i].angY = (s16)(s32)((f32)t->recoil[i].angY * *pz);
            } else {
                t->recoil[i].angY = (s16)(s32)((f32)t->recoil[i].angY * localDir.x);
                t->recoil[i].angX = (s16)(s32)((f32)t->recoil[i].angX * *pz);
            }
            t->recoil[i].stepX = -(t->recoil[i].angX / D_006E0580[t->recoil[i].boneIdx].frames);
            t->recoil[i].stepY = -(t->recoil[i].angY / D_006E0580[t->recoil[i].boneIdx].frames);
            t->recoil[i].stepX /= (s16)gFrameStep;
            t->recoil[i].stepY /= (s16)gFrameStep;
            break;
        case 3:
            t->recoil[i].angX += t->recoil[i].stepX;
            t->recoil[i].angY += t->recoil[i].stepY;
            if (t->recoil[i].stepX > 0) {
                if (t->recoil[i].angX >= 0) {
                    t->recoil[i].angX = 0;
                }
            } else {
                if (t->recoil[i].angX <= 0) {
                    t->recoil[i].angX = 0;
                }
            }
            if (t->recoil[i].stepY > 0) {
                if (t->recoil[i].angY >= 0) {
                    t->recoil[i].angY = 0;
                }
            } else {
                if (t->recoil[i].angY <= 0) {
                    t->recoil[i].angY = 0;
                }
            }
            if (t->recoil[i].angX == 0 && t->recoil[i].angY == 0) {
                t->recoil[i].phase = 0;
                return;
            }
            break;
        }
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(
            (Thing *)t, t->recoil[i].boneIdx, &t->recoil[i].angX);
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/g_mutant/g_mutant_hit_effect_f2.c. */
/* Runs the effect of the hit it took and resets the record the attacker keeps for the hit.
   File 1 only. */
void GMutant_RunHitEffect(Thing *t) {
    ((void (*)(Thing *, u8))gHitEffects[t->parts2[1]])(t, 0x1D);
    effect_family_noop(t, 0, 6, 6, 0);
    clear_class_zero_actor_d2c_word_candidate(D_0023BF24);
}

/* Starts the next pattern step with a random wait and a route node ahead.
   On steps 5 and 6, a failed health roll advances the cursor and repeats the
   test. The step itself only changes at the end marker (0xFF).
   Both games. */
void GMutant_StartNextPatternStep(Thing *t) {
    PatternView *v = (PatternView *)t;
    u16 chance;

    if (GMutant_IdleIfNotRoomOwner(t)) {
        return;
    }
    t->act[0] = 1;
    t->act[1] = D_006E0710[v->pattern][v->cursor];
    t->act[2] = 0xFF;
    t->act[3] = 0;
    t->timer0 = D_0070BF30[random_number(1) & 7];
    t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
    GMutant_StepPatternCursor(t);
    chance = GMutant_GetKeepChanceFromHealth(t);

checkStep:
    if (t->act[1] == 5 || t->act[1] == 6) {
        s32 roll = random_number(1) % 100;

        if (chance <= roll) {
            GMutant_StepPatternCursor(t);
            goto checkStep;
        }
    }
}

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
