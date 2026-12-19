/* BOTH GAMES | game > enemies > targeting > targeting_3.c */
/* Angles, distances and choosing who to attack: noticing a player, random waits and starting a motion. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

/* A motion of an enemy type: its set (in motions) and the frames its layers start on. */
typedef struct {
    s8 set;
    u8 unk1[7];
    s16 frame1;         /* 0x8: other layers */
    s16 frame0;         /* 0xA: layer 0 */
} ThingMotion;          /* 0xC */

typedef struct {
    u8 unk0;
    u8 nlayers;         /* 0x1 */
} MotionSet;

/* A motion of an enemy type in its short form. */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;          /* 0x4 */
} ThingMotion6;         /* 0x6 */

extern u8 gFrameStep;           /* frames per game frame (1, or 2 at 30 fps) */
extern ThingMotion *gEnemyMotionTables[];       /* by enemy type */
extern s8 D_0023BF84[4];        /* per player, times t got close */
extern s16 D_006F78D0[8];       /* frame counts to pick from */
extern s16 D_006F7840[][8];
extern u8 D_006F7740[4][8][8];
extern u8 D_006F79E0[];

void configure_actor_animation_track_candidate(Thing *t, MotionSet *ms, s32 frame, u16 layer, f32 start, f32 blend);
s32 test_current_session_mode_equals_one_candidate(Thing *t);
void func_00604870(Thing *t, f32 c, s32 a, f32 d, s32 b);

/* Runs func_00604870, which works out how well t knows each player (unkBF8). Offline, a zombie (type 1) gets to know
   player unkC26 well (4000 or more) three times at most; after that it forgets the player each time.
   Both games. */
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b) {
    if (test_current_session_mode_equals_one_candidate(t) != 0) {
        switch (t->kind) {
        case 1:
            if (D_0023BF84[t->targetIndex] >= 3) {
                t->interest[0][t->targetIndex] = 0;
            } else {
                func_00604870(t, c, a, d, b);
                if (t->interest[0][t->targetIndex] >= 4000) {
                    D_0023BF84[t->targetIndex]++;
                }
            }
            break;
        default:
            func_00604870(t, c, a, d, b);
            break;
        }
    } else {
        func_00604870(t, c, a, d, b);
    }
}

#ifdef NON_MATCHING   /* 7 of 77 instructions differ: the two factors' float registers (f1 and f2) are swapped */
/* One of kind's eight waits at random, by the difficulty (D_006F7740, in seconds), scaled by the percentage the
   weapon that hit t has in D_006F79E0, in game frames (at least 1).
   Both games. */
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 kind) {
    u16 r = random_number(1) & 7;
    s16 n = (s16)(s32)(D_006F7740[gGameDifficulty[0] & 3][kind][r] * 60.0f * (D_006F79E0[t->parts2[2]] / 100.0f));

    n /= gFrameStep;
    if (n == 0) {
        n = 1;
    }
    return n;
}
#endif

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
