/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_hurt_and_glide_f2.c */
/* The G-Mutant, File 2 only: its hurt steps (GMutant_Flinch, GMutant_HurtHard), dying (GMutant_DieBySide,
   GMutant_Die), choosing a following step, and the glide to a stored pose. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "gamedecl.h"
#include "g_mutant.h"

/* G-Mutant's own fields, and those thing.h does not have for File 2 or has in another place. */
typedef struct {
    u8 thing[0xB37];
    u8 hitSide;              /* 0xB37: the side it was hit on (File 1's unkB1F) */
    u8 padB38[0xC60 - 0xB38];
    u8 route[0xCBC - 0xC60]; /* 0xC60: thing.h's unkC44 */
    f32 goal[3];             /* 0xCBC: the stored place it glides to */
    f32 glide[3];            /* 0xCC8: how far it glides a frame */
    s16 glideFrames;         /* 0xCD4 */
    s16 goalYaw;             /* 0xCD6 */
    s16 glideYaw;            /* 0xCD8: how far it turns a frame */
    u8 goalAct[4];           /* 0xCDA: what it goes back to doing */
    s16 goalC;               /* 0xCDE */
    s16 goalE;               /* 0xCE0 */
    u8 far;                  /* 0xCE2: the stored place is far away */
    u8 padCE3[0xD32 - 0xCE3];
    u8 deathSide;            /* 0xD32: hitSide when it died */
    u8 padD33[0xD3B - 0xD33];
    u8 pattern;              /* 0xD3B */
    u8 patternStep;          /* 0xD3C */
    u8 padD3D[0xD3F - 0xD3D];
    u8 hurtMotion;           /* 0xD3F: which of the eight flinches comes next */
} GMutant;

extern u8 D_0023ACD8[8];
extern u8 D_0023ACE0[8];
extern Thing *D_24B17C; /* who hit it */
extern s16 gLoopIndex; /* a shared loop counter */
extern u8 D_006E0730[][6]; /* the patterns: steps of action 5, 0xFF ends one */
extern u16 D_0070BF30[];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(Thing *t);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
void func_003404F0(f32 *out, f32 *a, f32 *b);
u8 Nav_NeighbourToward(u8 *out, f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
void Player_CountHit(Thing *t);
void *Enemy_FindAttacker(Thing *t);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

/* The separate patterns for following the player. */
u8 D_006E0730[4][6] = {
    {0, 2, 0, 2, 1, 0xFF},
    {0, 2, 0, 2, 1, 0xFF},
    {0, 2, 0, 2, 1, 0xFF},
    {0, 2, 0, 2, 1, 0xFF},
};

/* Returns its argument; it exists only so the compiler reads the divisor first, as the original does.
   File 2 only. */
/* match: reads the divisor first, as the original does */
static inline s16 S16Val(s16 v) {
    return v;
}

/* Action 3, step 0: flinches from a hit with one of eight motions, taken in turn from the table for the side it was
   hit on, then picks the next action.
   File 2 only. */
void GMutant_Flinch(Thing *t) {
    GMutant *g = (GMutant *)t;
    s32 motion;

    switch (t->act[2]) {
    case 0xFF:
        g->hurtMotion++;
        g->hurtMotion &= 7;
        t->tellOthers = 0x11;
    /* falls through into step 0 */
    case 0:
        D_24B17C = Enemy_FindAttacker(t);
        t->attacker = D_24B17C;
        GMutant_RunHitEffect(t);
        t->act[2] = 1;
        if (g->hitSide == 1) {
            motion = D_0023ACD8[g->hurtMotion];
        } else {
            motion = D_0023ACE0[g->hurtMotion];
        }
        GMutant_SetMotion(t, motion, 0, 0.0f, 0.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 3, step 1: a harder hit: plays motion 0xF or 0x10, by the side it was hit on, then picks the next action.
   File 2 only. */
void GMutant_HurtHard(Thing *t) {
    GMutant *g = (GMutant *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x11;
    /* falls through into step 0 */
    case 0:
        D_24B17C = Enemy_FindAttacker(t);
        t->attacker = D_24B17C;
        GMutant_RunHitEffect(t);
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        if (g->hitSide == 1) {
            GMutant_SetMotion(t, 0xF, 0, 0.0f, 0.0f);
        } else {
            GMutant_SetMotion(t, 0x10, 0, 0.0f, 0.0f);
        }
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 4, all steps but 1: dies. Counts the kill for the attacker, takes its health and its set's away and falls
   with motion 0x20 or 0x21, by the side it was hit on. Then stays there.
   File 2 only. */
void GMutant_DieBySide(Thing *t) {
    GMutant *g = (GMutant *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x46;
    /* falls through into step 0 */
    case 0:
        GMutant_RunHitEffect(t);
        Player_CountHit(D_24B17C);
        t->act[2] = 1;
        t->hasGoal = 0;
        t->hp = -1;
        gEnemySets[t->set].hp = -1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        g->deathSide = g->hitSide;
        if (g->hitSide == 1) {
            GMutant_SetMotion(t, 0x20, 0, 0.0f, 0.0f);
        } else {
            GMutant_SetMotion(t, 0x21, 0, 0.0f, 0.0f);
        }
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        break;
    case 1:
        t->moveFlags |= 5;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 4, step 1: dies as in GMutant_DieBySide, with motion 0x13.
   File 2 only. */
void GMutant_Die(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x46;
    /* falls through into step 0 */
    case 0:
        GMutant_RunHitEffect(t);
        Player_CountHit(D_24B17C);
        t->act[2] = 1;
        t->hasGoal = 0;
        t->hp = -1;
        gEnemySets[t->set].hp = -1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        GMutant_SetMotion(t, 0x13, 0, 0.0f, 7.0f);
        break;
    default:
        t->moveFlags |= 5;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Starts action 5 at the next step of its pattern (a new random pattern after the 0xFF that ends one), with a random
   wait and the next route point in the direction it faces.
   File 2 only. */
void GMutant_StartFollowPattern(Thing *t) {
    GMutant *g = (GMutant *)t;

    t->act[0] = 5;
    t->act[1] = D_006E0730[g->pattern][g->patternStep];
    t->act[2] = 0xFF;
    t->act[3] = 0;
    if (t->act[1] == 0xFF) {
        g->pattern = random_number(1) & 3;
        g->patternStep = 0;
        t->act[1] = D_006E0730[g->pattern][0];
    }
    g->patternStep++;
    /* @bug: the test is the wrong way round: a step below 6 goes back to 0, so a pattern is not played through. */
    if (g->patternStep < 6) {
        g->patternStep = 0;
    }
    *(u16 *)t->unkC = D_0070BF30[random_number(1) & 7];
    t->nextNode = Nav_NeighbourToward(g->route, t->pos, (s8)t->node, 0, (s8)t->unkB9D, t->rot[1]);
}

/* Action 6: glides over 20 frames to the pose that was stored for it (motion 3 from far away, else motion 2), then
   goes back to what it was doing.
   File 2 only. */
void GMutant_GlideToSentPose(Thing *t) {
    GMutant *g = (GMutant *)t;
    s16 n;

    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        g->glideFrames = 20;
        g->glide[0] = g->glide[0] / (f32)g->glideFrames;
        g->glide[1] = g->glide[1] / (f32)g->glideFrames;
        g->glide[2] = g->glide[2] / (f32)g->glideFrames;
        g->glideYaw = g->glideYaw / S16Val(g->glideFrames);
        if (g->far != 0) {
            GMutant_SetMotion(t, 3, 0, 0.0f, 10.0f);
            activate_actor_animation_track_banks(t);
        } else {
            GMutant_SetMotion(t, 2, 0, 0.0f, 10.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, g->glide, t->pos);
        t->rot[1] = t->rot[1] + g->glideYaw;
        n = g->glideFrames - 1;
        g->glideFrames = n;
        if (n <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)g->goal;
            t->rot[1] = g->goalYaw;
            t->act[0] = g->goalAct[0];
            t->act[1] = g->goalAct[1];
            t->act[2] = g->goalAct[2];
            t->act[3] = g->goalAct[3];
            *(s16 *)t->unkC = g->goalC;
            t->timer1 = g->goalE;
        }
        break;
    }
}
