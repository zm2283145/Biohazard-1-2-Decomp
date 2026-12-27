/* BOTH GAMES | game > enemies > targeting > targeting_3.c */
/* Angles, distances and choosing who to attack: noticing a player, random waits and starting a motion. */

#include "common.h"
#include "enemy_motion.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0;
    u8 nlayers;         /* 0x1 */
} MotionSet;

extern u8 gFrameStep;           /* frames per game frame (1, or 2 at 30 fps) */
extern s8 D_0023BF84[4];        /* per player, times t got close */
extern s16 D_006F78D0[8];       /* frame counts to pick from */

void configure_actor_animation_track_candidate(Thing *t, MotionSet *ms, s32 frame, u16 layer, f32 start, f32 blend);
s32 test_current_session_mode_equals_one_candidate(Thing *t);
void Enemy_ScoreAllTargets(Thing *t, f32 c, u32 a, f32 d, s32 b);

/* Wait after a hit, in seconds, chosen by difficulty and kind before applying the weapon's percentage. */
u8 D_006F7740[4][8][8] = {
#ifdef VERSION_F2
    {
        { 2, 2, 3, 3, 4, 4, 5, 8 },
        { 3, 3, 4, 4, 5, 5, 6, 12 },
        { 5, 5, 6, 6, 7, 7, 8, 16 },
        { 7, 7, 8, 8, 9, 9, 10, 18 },
        { 10, 10, 11, 11, 12, 12, 13, 20 },
        { 12, 12, 13, 13, 14, 14, 15, 25 },
        { 120, 130, 140, 145, 150, 160, 170, 180 },
        { 180, 190, 200, 205, 210, 220, 230, 240 },
    },
    {
        { 0, 0, 1, 1, 2, 2, 3, 6 },
        { 1, 1, 2, 2, 3, 3, 4, 8 },
        { 3, 3, 4, 4, 5, 5, 6, 12 },
        { 5, 5, 6, 6, 7, 7, 8, 16 },
        { 7, 7, 8, 8, 9, 9, 10, 18 },
        { 10, 10, 11, 11, 12, 12, 13, 22 },
        { 120, 130, 140, 145, 150, 160, 170, 180 },
        { 180, 190, 200, 205, 210, 220, 230, 240 },
    },
    {
        { 0, 0, 0, 0, 0, 0, 0, 3 },
        { 1, 1, 1, 2, 2, 2, 3, 5 },
        { 2, 2, 3, 3, 4, 4, 5, 8 },
        { 3, 3, 4, 4, 5, 5, 6, 10 },
        { 5, 5, 6, 6, 7, 8, 8, 14 },
        { 10, 10, 11, 11, 12, 12, 12, 20 },
        { 120, 130, 140, 145, 150, 160, 170, 180 },
        { 180, 190, 200, 205, 210, 220, 230, 240 },
    },
    {
        { 0, 0, 0, 0, 0, 0, 0, 2 },
        { 1, 1, 1, 1, 2, 2, 2, 5 },
        { 2, 2, 3, 3, 4, 4, 5, 8 },
        { 3, 3, 4, 4, 5, 5, 6, 10 },
        { 5, 5, 6, 6, 7, 8, 8, 14 },
        { 10, 10, 11, 11, 12, 12, 12, 20 },
        { 120, 130, 140, 145, 150, 160, 170, 180 },
        { 180, 190, 200, 205, 210, 220, 230, 240 },
    },
#else
    {
        { 0, 0, 0, 0, 0, 0, 0, 0 },
        { 2, 2, 3, 3, 3, 4, 4, 4 },
        { 5, 5, 5, 6, 6, 6, 7, 7 },
        { 8, 8, 8, 9, 9, 9, 10, 10 },
        { 10, 10, 10, 11, 11, 11, 12, 12 },
        { 60, 65, 70, 80, 90, 100, 110, 120 },
        { 120, 130, 140, 145, 150, 160, 170, 180 },
        { 180, 190, 200, 205, 210, 220, 230, 240 },
    },
    {
        { 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 1, 1, 2, 2, 2, 3, 3 },
        { 4, 4, 4, 5, 5, 5, 6, 6 },
        { 6, 6, 6, 7, 7, 7, 8, 8 },
        { 8, 8, 8, 9, 9, 9, 10, 10 },
        { 60, 65, 70, 80, 90, 100, 110, 120 },
        { 120, 130, 140, 145, 150, 160, 170, 180 },
        { 180, 190, 200, 205, 210, 220, 230, 240 },
    },
    {
        { 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 1, 1, 1, 2, 2, 2, 2 },
        { 2, 2, 3, 3, 4, 4, 5, 5 },
        { 5, 5, 6, 6, 6, 7, 7, 8 },
        { 8, 8, 8, 9, 9, 9, 10, 10 },
        { 60, 65, 70, 80, 90, 100, 110, 120 },
        { 120, 130, 140, 145, 150, 160, 170, 180 },
        { 180, 190, 200, 205, 210, 220, 230, 240 },
    },
    {
        { 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 1, 1, 1, 1, 1, 1 },
        { 1, 1, 2, 2, 3, 3, 4, 4 },
        { 4, 4, 4, 4, 5, 5, 5, 5 },
        { 6, 6, 6, 7, 7, 8, 9, 10 },
        { 60, 65, 70, 80, 90, 100, 110, 120 },
        { 120, 130, 140, 145, 150, 160, 170, 180 },
        { 180, 190, 200, 205, 210, 220, 230, 240 },
    },
#endif
};

/* The enemy's waitRow chooses which eight waits to draw from. */
s16 D_006F7840[8][8] = {
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 8, 8, 10, 10, 14, 14, 16, 20 },
};

s16 D_006F78D0[8] = { 2, 2, 3, 3, 4, 4, 5, 6 };

#define NORMAL_EIGHT 100, 100, 100, 100, 100, 100, 100, 100

#define NORMAL_SIXTEEN NORMAL_EIGHT, NORMAL_EIGHT

u8 D_006F79E0[256] = {
    /* 0x00 */ 100, 110, 100, 100, 100, 100, 100, 100, NORMAL_EIGHT,
#ifdef VERSION_F2
    /* 0x10 */ NORMAL_EIGHT, 100, 100, 100, 100, 100, 100, 132, 100,
#else
    /* 0x10 */ NORMAL_SIXTEEN,
#endif
    /* 0x20 */ NORMAL_SIXTEEN,
#ifdef VERSION_F2
    /* 0x30 */ 100, 100, 244, 100, 100, 100, 100, 100, NORMAL_EIGHT,
#else
    /* 0x30 */ NORMAL_SIXTEEN,
#endif
    /* 0x40 */ NORMAL_SIXTEEN,
    /* 0x50 */ NORMAL_SIXTEEN,
    /* 0x60 */ NORMAL_SIXTEEN,
#ifdef VERSION_F2
    /* 0x70 */ 100, 100, 100, 100, 100, 132, 100, 100, NORMAL_EIGHT,
#else
    /* 0x70 */ 100, 100, 100, 100, 100, 44, 100, 100, NORMAL_EIGHT,
#endif
    /* 0x80 */ NORMAL_SIXTEEN,
    /* 0x90 */ NORMAL_SIXTEEN,
    /* 0xA0 */ NORMAL_SIXTEEN,
    /* 0xB0 */ NORMAL_SIXTEEN,
    /* 0xC0 */ NORMAL_SIXTEEN,
    /* 0xD0 */ NORMAL_SIXTEEN,
    /* 0xE0 */ NORMAL_SIXTEEN,
    /* 0xF0 */ NORMAL_SIXTEEN,
};

/* Runs Enemy_ScoreAllTargets, which works out how well t knows each player (unkBF8). Offline, a zombie (type 1) gets to know
   player unkC26 well (4000 or more) three times at most; after that it forgets the player each time.
   Both games. */
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b) {
    if (test_current_session_mode_equals_one_candidate(t) != 0) {
        switch (t->kind) {
        case 1:
            if (D_0023BF84[t->targetIndex] >= 3) {
                t->interest[0][t->targetIndex] = 0;
            } else {
                Enemy_ScoreAllTargets(t, c, a, d, b);
                if (t->interest[0][t->targetIndex] >= 4000) {
                    D_0023BF84[t->targetIndex]++;
                }
            }
            break;
        default:
            Enemy_ScoreAllTargets(t, c, a, d, b);
            break;
        }
    } else {
        Enemy_ScoreAllTargets(t, c, a, d, b);
    }
}

/* Picks one of kind's eight waits at random by difficulty, scaled by the hit-weapon percentage, in game frames.
   Both games. */
s16 Enemy_ScaleDifficultyWait(Thing *t, u8 kind) {
    u16 r = random_number(1) & 7;
    f32 b;
    f32 a;
    s16 n;

    a = D_006F7740[gGameDifficulty[0] & 3][kind][r];
    a *= 60.0f;
    b = D_006F79E0[t->parts2[2]];
    b /= 100.0f;
    a *= b;
    n = a;
    n /= gFrameStep;
    if (n == 0) {
        n = 1;
    }
    return n;
}

/* One of kind's eight frame counts (D_006F7840) at random, in game frames (at least 1).
   Both games. */
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 kind) {
    u16 r = random_number(1);
    s16 n = D_006F7840[kind][r & 7];

    n /= gFrameStep;
    if (n == 0) {
        n = 1;
    }
    return n;
}

/* One of D_006F78D0's frame counts at random, in game frames (at least 1).
   Both games. */
s16 Enemy_RandomWaitFrames(void) {
    s16 n = D_006F78D0[random_number(1) & 7];

    n /= gFrameStep;
    if (n == 0) {
        n = 1;
    }
    return n;
}

/* NOT USED BY FILE 2: its own is in game/enemies/targeting/targeting_5_f2.c. */
/* Starts motion from frame start on every layer of t that isn't held (byte 0x1B of the layer), blending by blend.
   File 1 only. */
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
                                                                                         u32 blend, f32 start) {
    s16 i;
    s16 *f;

    f = &((ThingMotion6 *)gEnemyMotionTables[t->kind])[motion].frame;
    for (i = 0; i < t->anims->per; i++) {
        if (t->layers[i].unk10[0xB] == 0) {
            configure_actor_animation_track_candidate(t, (MotionSet *)t->anims, *f, i, start, blend);
            t->layers[i].motion = *f;
        }
    }
}

#ifdef VERSION_F1

typedef struct { u8 pad[0x820]; Mat44 *bones[1]; } EnemyBoneModelView;
extern s16 D_0023BF04;
extern s16 D_0023BF08;
extern s16 D_0070F540[2][10];
extern DrawObjFull gPlayers[];
extern Npc gNpcPool[];
u8 Char_IsOutOfGame(void *o, s32 a);
f32 Thing_MeasurePlayerDistance(Thing *t, s8 p);
f32 Thing_MeasureNpcDistance(Thing *t, s8 n);
void Enemy_DecayInterest(Thing *t, u32 dist, u8 kind, u8 group, u8 slot);
void Enemy_ScoreTargetInView(Thing *t, Thing *target, f32 c, u32 a, f32 d, f32 *bonePos, u8 group, u8 slot);

void Enemy_ScoreAllTargets(Thing *t, f32 c, u32 a, f32 d, s32 b) {
    s8 i;
    s8 j;
    Mat44 boneMtx;
    f32 bonePos[3];
    DrawObjFull *p;

    if ((u8)t->scripted == 1 || a == 0) {
        return;
    }
    if (t->enemyFlags & 0x20) {
        if (--t->unkC30 >= 0) {
            for (i = 0; i < 4; i++) {
                t->interest[0][i] = 0;
            }
            for (i = 0; i < 10; i++) {
                t->interest[1][i] = 0;
            }
            t->interest[0][t->targetIndex & 3] = 0x1FFF;
            if (--t->unkC32 < 0) {
                t->unkC32 = 0;
            }
            return;
        }
        t->enemyFlags &= ~0x20;
        t->unkC30 = 0;
    }
    t->unkC32 = 0;
    boneMtx = *((Mat44 **)((u8 *)t->model + 0x820))[(u8)b];
    bonePos[0] = boneMtx.m[3][0];
    D_0023BF08 = -1;
    bonePos[1] = boneMtx.m[3][1];
    bonePos[2] = boneMtx.m[3][2];
    D_0023BF04 = 0x7FFF;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 10; j++) {
            D_0070F540[i][j] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        p = &gPlayers[i];
        if (Char_IsOutOfGame(p, 0) || p->motionKind == 10 || (p->status & 8)) {
            t->interest[0][i] = 0;
        } else if (p->room != t->scenario || p->visible == 0) {
            if ((u8)t->unkB9A != 0) {
                Enemy_DecayInterest(t, (u32)Thing_MeasurePlayerDistance(t, i), t->unkC8A, 0, i);
            } else {
                t->interest[0][i] = 0;
            }
        } else {
            Enemy_ScoreTargetInView(t, (Thing *)p, c, a, d, bonePos, 0, i);
        }
    }
    if ((u8)t->unkBA4 != 0) {
        for (i = 0; i < 10; i++) {
            p = (DrawObjFull *)&gNpcPool[i];
            if (p->active == 0 || (p->status & 0x80)) {
                t->interest[1][i] = 0;
            } else if (p->room != t->scenario || p->visible == 0) {
                if ((u8)t->unkB9A != 0) {
                    Enemy_DecayInterest(t, (u32)Thing_MeasureNpcDistance(t, i), t->unkC8A, 1, i);
                } else {
                    t->interest[1][i] = 0;
                }
            } else {
                if (Char_IsOutOfGame(p, 0)) {
                    return;
                }
                Enemy_ScoreTargetInView(t, (Thing *)p, c, a, d, bonePos, 1, i);
            }
        }
    }
}

#endif
