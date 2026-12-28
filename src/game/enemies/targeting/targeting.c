// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > targeting > targeting.c */
/* Angles, distances and choosing who to attack. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct {
    f32 v[3];
} ThingVec;

typedef struct {
    f32 v[3];
} SeePos;

extern u8 gNpcPool[][NPC_SIZE];     /* the NPCs */
extern u8 gPlayers[][CHARACTER_SIZE];     /* the players */
extern s8 gFrameStep;
/* The best target found so far: kind (0 a player, 1 an NPC), index (0x7F none) and distance. */
extern u8 D_0023BEEC;
extern u8 D_0023BEF0;
extern f32 D_0023BEE0;
extern s16 D_006F78C0[8];       /* waits to pick from, in 60ths */
extern u8 D_0023AC78[8];

void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
u8 Enemy_IsHiddenFromPlayer(Thing *t, s8 p);
f32 Thing_MeasurePlayerDistance(Thing *t, s8 p);
f32 Thing_MeasureNpcDistance(Thing *t, s8 n);
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void Enemy_PickBestPlayer(Thing *t, s32 range);
void Enemy_PickNpcTarget();
s16 Enemy_GetPlayerAngleOrOverride(Thing *t, s8 p);
u16 Enemy_GetAngleToPlayerOrOverride(Thing *o, s8 k);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
s16 derive_positive_counter(f32 dist, f32 rate, s32 a);
s32 Enemy_ClampTurnOrUnit(s16 from, s16 to, s16 step);
s32 Enemy_IsRunByThisMachine(Thing *t);
s8 Thing_Notices(Thing *t, void *p, s32 a, s32 b, f32 c);
u16 Enemy_GetRawPlayerAngle(Thing *t, s8 p);
f32 func_003400C0(s32 a);
f32 func_00340100(s32 a);

#ifdef VERSION_F2
s16 D_006DC770[6] = {
    0, 0, 10, 0, 1000, 3000,
};
#else
s16 D_006DC770[8] = {
    0, 0, 10, 0, 1000, 3000, 0, 0,
};
#endif

/* Enemy_GetRandomLongWait and Enemy_RandomWaitFrames use the same choices for every enemy. */
s16 D_006F78C0[8] = { 60, 90, 120, 180, 240, 300, 360, 420 };

s32 D_006FB4A0[8] = { 532, 266, 176, 132, 88, 76, 66, 60 };

#ifndef VERSION_F2
u32 D_006FB4C0[8] = { 2, 20, 40, 60, 66, 88, 132, 2500 };
#endif

#ifdef VERSION_F2
u32 D_006FB4C0[8] = {
    2, 20, 40, 60, 66, 88, 132, 2500,
};
#endif

#ifndef VERSION_F2
void Enemy_NoHitEffect();
void Enemy_ShowHitEffect(Enemy *t, u8 enemyType);
#endif

#ifndef VERSION_F2
void (*gHitEffects[22])(Enemy *t, u8 enemyType) = {
    (void (*)(Enemy *t, u8 enemyType))Enemy_NoHitEffect, (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect,
    (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect, (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect,
    (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect, (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect,
    (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect, (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect,
    (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect, (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect,
    (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect, (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect,
    (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect, (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect,
    (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect, (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect,
    (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect, (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect,
    (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect, (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect,
    (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect, (void (*)(Enemy *t, u8 enemyType))Enemy_ShowHitEffect,
};
#endif

#ifdef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F2;
#endif

#ifdef VERSION_F2
CategoryMot8F2 D_0071E470[26] = {
    { 2, { 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0 }, 104, 104 },
    { 2, { 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0 }, 105, 105 },
    { 2, { 0, 0, 0 }, 157, 157 },
    { 2, { 0, 0, 0 }, 158, 158 },
    { 2, { 0, 0, 0 }, 153, 153 },
    { 2, { 0, 0, 0 }, 154, 154 },
    { 2, { 0, 0, 0 }, 155, 155 },
    { 2, { 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0 }, 152, 152 },
    { 2, { 0, 0, 0 }, 107, 107 },
    { 2, { 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0 }, 220, 220 },
    { 2, { 0, 0, 0 }, 221, 221 },
    { 2, { 0, 0, 0 }, 224, 224 },
    { 2, { 0, 0, 0 }, 205, 205 },
    { 2, { 0, 0, 0 }, 206, 206 },
    { 2, { 0, 0, 0 }, 207, 207 },
    { 2, { 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0 }, 106, 106 },
    { 2, { 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0 }, 220, 220 },
    { 2, { 0, 0, 0 }, 222, 222 },
};
#endif

/* v limited to -lim..lim.
   Both games. */
s16 S16_ClampAbs(s16 v, s16 lim) {
    if (v >= 0) {
        return (v <= lim) ? v : lim;
    } else {
        s16 n = -lim;
        return (v >= n) ? v : n;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/targeting/targeting_6_f2.c. */
/* Whether t notices player or NPC p: within far, inside t's view of width range and not hidden (unless it is within 300
   and has status 0x20000000). Never one out of the game, with status 8 or, as character 2, in motion 0x41.
   File 1 only. */
s8 Thing_Notices(Thing *t, void *p, s32 range, s32 b, f32 far) {
    DrawObjFull *o = p;
    f32 d;

    if (Char_IsOutOfGame(o, 0)) {
        return 0;
    }
    if (o->status & 8) {
        return 0;
    }
    if (test_actor_category_two_substate_forty_one_candidate(o)) {
        return 0;
    }
    if (range == 0) {
        return 0;
    }
    switch (o->type) {
    case 0:
        d = Thing_MeasurePlayerDistance(t, o->kind);
        break;
    case 1:
        d = Thing_MeasureNpcDistance(t, o->kind);
        break;
    }
    if (!(far < d)) {
        if (Thing_IsInView(t, o->pos, range)) {
            if (!(300.0f < d) && (o->status & 0x20000000)) {
                return 1;
            }
            if (Enemy_IsHiddenFromPlayer(t, o->kind) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* Turns v by t's angles into out.
   Both games. */
void Thing_RotateVector(Thing *t, f32 *v, f32 *out) {
    f32 m[16];
    ThingVec a;
    ThingVec r;

    a = *(ThingVec *)v;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    flvecApplyMat33(r.v, a.v, m);
    *(ThingVec *)out = r;
}

/* Picks t's target among those it knows well enough (unkBF8 above range): a player (unkBA4 0), a player before an NPC
   (1) or an NPC before a player (2). Keeps its direction and distance; returns 0 when there is none.
   File 1 only. */
#ifdef VERSION_F2
void update_nearest_npc_choice(Thing *t, s32 limit);
void Enemy_FadeAwareness(Thing *t, u32 dist, u8 kind, u8 row, u8 col);
#define Enemy_PickNpcTarget update_nearest_npc_choice
#define Enemy_DecayInterest Enemy_FadeAwareness
void Enemy_PickEnemyTarget(Thing *t, s32 range);
extern u8 gEnemyPool[][0xDB0];
#endif
/* Both games. */
s32 Thing_PickTarget(Thing *t, s32 range) {
    if (t->scripted == 1) {
        return 0;
    }
    D_0023BEEC = 0;
    D_0023BEE0 = 99999904;
    D_0023BEF0 = 0x7F;
    switch (t->targetChoice) {
    case 0:
        Enemy_PickBestPlayer(t, range);
        break;
    case 1:
        Enemy_PickBestPlayer(t, range);
        if (D_0023BEF0 == 0x7F) {
            Enemy_PickNpcTarget(t, range);
        }
        break;
    case 2:
        Enemy_PickNpcTarget(t, range);
        if (D_0023BEF0 == 0x7F) {
            Enemy_PickBestPlayer(t, range);
        }
        break;
#ifdef VERSION_F2
    case 3:
        Enemy_PickEnemyTarget(t, range);
        break;
    case 4:
        Enemy_PickBestPlayer(t, range);
        if (D_0023BEF0 == 0x7F) {
            Enemy_PickEnemyTarget(t, range);
        }
        if (D_0023BEF0 == 0x7F) {
            Enemy_PickNpcTarget(t, range);
        }
        break;
    case 5:
        Enemy_PickEnemyTarget(t, range);
        if (D_0023BEF0 == 0x7F) {
            Enemy_PickNpcTarget(t, range);
        }
        break;
#endif
    }
    if (D_0023BEF0 == 0x7F) {
        return 0;
    }
    t->unkC25 = D_0023BEEC;
    t->targetIndex = D_0023BEF0;
#ifdef VERSION_F2
    switch (D_0023BEEC) {
    case 0:
        t->target = gPlayers[D_0023BEF0];
        t->targetAngle = Enemy_GetPlayerAngleOrOverride(t, gPlayers[D_0023BEF0][3]);
        t->targetDist = Thing_MeasurePlayerDistance(t, gPlayers[D_0023BEF0][3]);
        break;
    case 1:
        t->target = gNpcPool[D_0023BEF0];
        t->targetAngle = Enemy_GetAngleToPlayerOrOverride(t, gNpcPool[D_0023BEF0][3]);
        t->targetDist = Thing_MeasureNpcDistance(t, gNpcPool[D_0023BEF0][3]);
        break;
    case 2:
        t->target = gEnemyPool[D_0023BEF0];
        break;
    }
#else
    if (D_0023BEEC == 0) {
        t->target = gPlayers[D_0023BEF0];
        t->targetAngle = Enemy_GetPlayerAngleOrOverride(t, gPlayers[D_0023BEF0][3]);
        t->targetDist = Thing_MeasurePlayerDistance(t, gPlayers[D_0023BEF0][3]);
    } else {
        t->target = gNpcPool[D_0023BEF0];
        t->targetAngle = Enemy_GetAngleToPlayerOrOverride(t, gNpcPool[D_0023BEF0][3]);
        t->targetDist = Thing_MeasureNpcDistance(t, gNpcPool[D_0023BEF0][3]);
    }
#endif
    t->enemyFlags |= 0x800;
    return 1;
}

/* Makes t forget everyone it knows about (unkBF8, and unkC30).
   Both games. */
void Enemy_ForgetTargets(Thing *t) {
    s16 i;
    s16 j;

    for (i = 0; i < VER(2, 3); i++) {
        for (j = 0; j < 10; j++) {
            t->interest[i][j] = 0;
        }
    }
    t->unkC30 = 0;
}

/* Whether the point to is inside t's view, range wide (0x10000: all round).
   Both games. */
s32 Thing_IsInView(Thing *t, f32 *to, u32 range) {
    s16 ang[4];
#ifdef VERSION_F2
    u32 half;
    u16 d;
#else
    u32 d;
#endif

    if (range == 0x10000) {
        return 1;
    }
    Geom_PitchAndHeadingTo(ang, t->pos, to);
#ifdef VERSION_F2
    half = range >> 1;
    d = ang[1];
    d += 0x10000 - (u16)t->rot[1];
    if (d < half) {
        return 1;
    }
    if (d > 0x10000 - half) {
        return -1;
    }
    return 0;
#else
    if ((u32)(u16)t->rot[1] < (u16)ang[1]) {
        d = (u16)ang[1] - (u16)t->rot[1];
        if (d > 0x8000) {
            d = 0x10000 - (u16)ang[1];
        }
    } else {
        d = (u16)t->rot[1] - (u16)ang[1];
        if (d > 0x8000) {
            d = 0x10000 - (u16)t->rot[1];
        }
    }
    return d <= range >> 1;
#endif
}

/* How far t turns towards pos now: every `frames` calls, or at once when pos is out of its view (unkC83) or byte
   0x16C is set, a step that is smaller the further away pos is; 0 in between.
   File 1 only. */
s32 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, SeePos *pos, s32 a,
                                                                                 u16 view, s8 frames) {
    SeePos p = *pos;
    s16 ang[4];
    s16 step;
    f32 dx;
    f32 dz;
    f32 d;

    t->targetHidden = 0;
    if (!Thing_IsInView(t, p.v, view)) {
        t->targetHidden = 1;
        t->timer3 = 1;
    }
    if (t->parts2[0x16C - 0x140]) {
        t->timer3 = 1;
    }
    if (--t->timer3 <= 0) {
        dx = p.v[0] - t->pos[0];
        dz = p.v[2] - t->pos[2];
        d = Math_SafeSqrt(dx * dx + dz * dz);
        t->timer3 = frames;
        step = derive_positive_counter(d, D_00239CD0, a);
        Geom_PitchAndHeadingTo(ang, t->pos, p.v);
        t->targetAngle = ang[1];
        return Enemy_ClampTurnOrUnit(t->rot[1], t->targetAngle,
                step);
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/enemies/targeting/targeting_f2.c. */
/* Whether t notices p, when t is ours to run; 0 otherwise.
   File 1 only. */
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c) {
    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    return Thing_Notices(t, p, a, b, c);
}

/* The direction from player target to t: the relation table's, turned round.
   Both games. */
s16 flip_cached_target_bearing_half_turn_and_return_signed16_candidate(Thing *t, Thing *target) {
    return (s16)Enemy_GetRawPlayerAngle(t, (s8)target->kind) ^ -0x8000;
}

#ifndef VERSION_F2 /* File 2 has its own copy of this function, in hit_effect_f2.c */

/* A hit point: the model part the effect goes on and how far from it. */
typedef struct {
    u8 part;
    s8 offset;
} HitPointF1;

extern HitPointF1 gEnemyHitPoints[][3][4];
extern HitPointF1 gQueenLeechHitPoints[][4];
extern HitPointF1 gGMutantHitPoints[][4];
extern HitPointF1 gThanatosHitPoints[][4];
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Mat_MakeBasisZAxisZY(void *m, const void *dir, const void *up);
void Effect_SpawnContactByKind(s32 a, Mat44 *m, f32 *pos, s32 b);
void spawn_effect_b9_burst(Thing *t, f32 *pos);

/* Puts the hit effect on one of four places of the hit motion's part (at random), turned to face back along the hit
   in the horizontal plane. The queen leech, the G mutant and Thanatos (in its second form) have their own places.
   Some enemies change the effect by what hit them and how they reacted; the leechman also bursts.
   File 1 only. */
void Enemy_ShowHitEffect(Thing *t, u8 enemyType) {
    f32 pos[3];
    f32 dir[4];
    f32 out[4];
    f32 ofs[4];
    f32 up[4];
    Mat44 m;
    Mat44 **parts;
    u8 r;
    s32 effect;

    r = random_number(1) & 3;
    parts = (Mat44 **)((u8 *)t->model + 0x820);
    ofs[1] = 0.0f;
    switch (enemyType) {
    case 0x13:
        m = *parts[gQueenLeechHitPoints[t->hitMotion][r].part];
        ofs[2] = gQueenLeechHitPoints[t->hitMotion][r].offset;
        ofs[1] /= 2.0f;
        break;
    case 0x1D:
        m = *parts[gGMutantHitPoints[t->hitMotion][r].part];
        ofs[2] = gGMutantHitPoints[t->hitMotion][r].offset;
        break;
    case 0x2B:
        if (t->def != 0) {
            m = *parts[gThanatosHitPoints[t->hitMotion][r].part];
            ofs[2] = gThanatosHitPoints[t->hitMotion][r].offset;
        } else {
            m = *parts[gEnemyHitPoints[enemyType][t->hitMotion][r].part];
            ofs[2] = gEnemyHitPoints[enemyType][t->hitMotion][r].offset;
        }
        break;
    default:
        m = *parts[gEnemyHitPoints[enemyType][t->hitMotion][r].part];
        ofs[2] = gEnemyHitPoints[enemyType][t->hitMotion][r].offset;
        break;
    }
    pos[0] = m.m[3][0];
    pos[1] = m.m[3][1];
    pos[2] = m.m[3][2];
    ofs[0] = 0.0f;
    if (t->unkC29 == 1 || t->unkC29 == 2) {
        ofs[1] = 2.0f * ofs[2];
        ofs[2] = 0.0f;
    } else if (t->hitWhere == 2) {
        ofs[2] *= -1.0f;
    }
    Thing_RotateVector(t, ofs, out);
    pos[0] += out[0];
    pos[1] += out[1];
    pos[2] += out[2];
    dir[0] = -1.0f * t->hitDir[0];
    dir[1] = -1.0f * t->hitDir[1];
    dir[2] = -1.0f * t->hitDir[2];
    flmatInit(&m);
    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;
    /* match: the cast keeps the compiler from saving the address of dir[1] across flmatInit. */
    ((f32 *)dir)[1] = 0.0f;
    Mat_MakeBasisZAxisZY(&m, dir, up);

    effect = t->hitKind;
    if (effect == 9 && t->kind != 1) {
        effect = 3;
    }
    switch (t->kind) {
    case 1:
        if (effect == 9) {
            effect = 7;
        } else if (effect == 3 && t->hitMotion == 0 && t->hitStrength == 2) {
            effect = 7;
        }
        break;
    case 6:
    case 7:
    case 0xA:
    case 0x12:
    case 0x24:
        if (effect == 1 || effect == 3) {
            effect = 8;
        }
        break;
    case 0x1B:
        spawn_effect_b9_burst(t, pos);
        break;
    case 0x2B:
        if (t->def != 0 && effect != 6) {
            if (t->hitMotion == 4) {
                effect = 12;
            } else {
                effect = 11;
            }
        }
        break;
    }
    Effect_SpawnContactByKind((s32)t, &m, pos, effect);
}
#endif
/* One of D_006F78C0's waits at random, in game frames (at least 1).
   Both games. */
s16 Enemy_GetRandomLongWait(void) {
    s16 n = D_006F78C0[random_number(1) & 7];

    n /= (u8)gFrameStep;
    if (n == 0) {
        n = 1;
    }
    return n;
}

extern s32 D_006FB4A0[];
extern f32 D_00239CD0;
extern s16 D_0070F540[2][10];

s32 func_00605490(u8 i, u8 mask);

/* Never called, so it is left out of the game. It has to be compiled before func_00605140 all the same: once the
   compiler has turned a float into a double in this file, it orders the start of func_00605140 the way the game has it
   (target is copied to $s3 before the division, and scale to $f20 after it).
   Both games. */
static double scale_as_double(f32 scale) {
    return scale;
}

/* Scores a visible target in D_0070F540[group][slot] and adds the clamped delta (0 to 0x1FFF) to t->interest[group][slot],
   weighting 400 - 2 * dist / D_006FB4A0[a] by character/NPC preference, motionGroup flags (unkC23) and scale.
   Both games. */
void func_00605140(Thing *t, DrawObjFull *target, u32 dist, u8 a, u8 group, u8 slot, f32 scale) {
    s32 score;
    u32 c;
    u8 flags;
    f32 w1;
    f32 w2;

    dist = (s32)(dist << 1) / D_006FB4A0[a];
    score = 400 - dist;
    if (score < 0) {
        score = 1;
    }
    if (FIELD(target, u8, 2) == 0) {
        if (target->character == 2) {
            w1 = D_00239CD0;
        } else if (func_00605490(target->character, (u8)t->unkC22) != 0) {
            w1 = 1.5f;
        } else {
            w1 = 1.0f;
        }
        c = (u8)VER_LABEL(t->unkC20, t->f2_unkC28[0x14]);     /* File 2 keeps the two weights one byte earlier */
        w2 = (f32)c;
        w2 /= 10.0f;
        if (w1 == 0.0f || w2 == 0.0f) {
            return;
        }
        score = (s32)((f32)score * ((w1 + w2) / 2.0f));
    } else {
        c = (u8)VER_LABEL(t->unkC21, t->unkC20);
        w2 = (f32)c / 10.0f;
        if (w2 == 0.0f) {
            return;
        }
        w1 = (f32)score;
        w1 *= (1.0f + w2) / 2.0f;
        score = (s32)w1;
    }
    flags = (u8)t->unkC23;
    if (flags & 1) {
        if (FIELD(target, u8, CHR_VER(0xB99, 0xBB1)) == 0) {
            score *= 1.5;
        } else if (flags & 4) {
            score = -score;
        }
    }
    if (flags & 2) {
        if (FIELD(target, u8, CHR_VER(0xB99, 0xBB1)) == 1) {
            score *= 1.5;
        } else if (flags & 4) {
            score = -score;
        }
    }
    score *= scale;
    D_0070F540[group][slot] = score;
    t->interest[group][slot] += (s16)score;
    if (score >= 0) {
        if (t->interest[group][slot] > 0x1FFF) {
            t->interest[group][slot] = 0x1FFF;
        }
    } else {
        if (t->interest[group][slot] < 0) {
            t->interest[group][slot] = 0;
        }
    }
}

/* Whether entry i of D_0023AC78 has any of mask's bits.
   Both games. */
s32 func_00605490(u8 i, u8 mask) {
    return (D_0023AC78[i] & mask) != 0;
}

extern u32 D_006FB4C0[];

/* Lowers how well t knows a player (group 0) or NPC (group 1), by a step that shrinks as the divisor grows; it goes
   back to 0 when it leaves 0 to 0x1FFF.
   Both games. */
void Enemy_DecayInterest(Thing *t, u32 dist, u8 divisorIdx, u8 group, u8 slot) {
    dist = 2500;
#ifdef VERSION_F2
    dist /= D_006FB4C0[divisorIdx & 7];
#else
    dist /= D_006FB4C0[divisorIdx];
#endif
    t->interest[group][slot] -= (s16)(dist + 1);
    if (t->interest[group][slot] < 0 || t->interest[group][slot] > 0x1FFF) {
        t->interest[group][slot] = 0;
    }
}

/* Writes a step of 10 units in direction ang to out's x and z; y stays as it was.
   Both games. */
void write_length10_yaw_forward_xz_leaving_y_unchanged_candidate(f32 *out, s32 unused1, s32 unused2, s32 ang) {
    out[0] = 10.0f * func_003400C0(ang);
    out[2] = 10.0f * func_00340100(ang);
}

extern EnemySet gEnemySets[];
extern s16 D_006DC770[];
extern u8 D_0023BEFC;
extern u8 D_0023BF00;
extern s16 D_0023BF08;
extern u8 D_0023BEF4;
extern u8 D_0023BEF8;
extern s16 D_0023BF04;
s16 Enemy_GetAngleToPoint(void *t, f32 x, f32 z);
void func_00605140(Thing *t, DrawObjFull *target, u32 dist, u8 a, u8 group, u8 slot, f32 scale);
void Enemy_DecayInterest(Thing *t, u32 dist, u8 kind, u8 group, u8 slot);

/* Updates t's interest in target from proximity, sight cone and close range, or decays it when unseen.
   Both games. */
void Enemy_ScoreTargetInView(Thing *t, Thing *target, f32 c, u32 a, f32 d, f32 *bonePos, u8 group, u8 slot) {
    f32 dist;
    s16 bonus;
    s16 ang;

    dist = Thing_MeasurePlayerDistance(t, target->kind);
    if (dist <= 800.0f) {
        if ((bonus = D_006DC770[((DrawObjFull *)target)->unkD10[0]]) != 0) {
            t->interest[group][slot] += bonus * gEnemySets[t->set].unk5B[1];
            if (t->interest[group][slot] > 0x1FFF) {
                t->interest[group][slot] = 0x1FFF;
            }
        }
    }
    if (Enemy_IsHiddenFromPlayer(t, target->kind) == 0 &&
        !(c < dist) &&
        (u8)test_actor_category_two_substate_forty_one_candidate((DrawObjFull *)target) == 0 &&
        !(((DrawObjFull *)target)->status & VER(0x20000000, 0x800))) {
        ang = Enemy_GetAngleToPoint(t, target->pos[0], target->pos[2]);
        if ((u16)((u16)ang + (u16)(a >> 1)) <= a) {
            func_00605140(t, (DrawObjFull *)target, (u32)dist, t->unkC89, group, slot, 1.0f);
            if ((u8)t->unkC23 & (group + 1)) {
                if (D_0023BF08 < target->hp) {
                    D_0023BF00 = group;
                    D_0023BEFC = slot;
                    D_0023BF08 = target->hp;
                }
                if (D_0023BF04 > target->hp) {
                    D_0023BEF8 = group;
                    D_0023BEF4 = slot;
                    D_0023BF04 = target->hp;
                }
            }
        } else if (!(d < dist)) {
            func_00605140(t, (DrawObjFull *)target, (u32)dist, t->unkC89, group, slot, 2.0f);
        } else {
            Enemy_DecayInterest(t, (u32)dist, t->unkC8A, group, slot);
        }
    } else {
        Enemy_DecayInterest(t, (u32)dist, t->unkC8A, group, slot);
    }
}

#ifndef VERSION_F2
/* The first index is the enemy type. */
HitPointF1 gEnemyHitPoints[62][3][4] = {
    {
        { { 0x0D, 8 }, { 0x0E, 8 }, { 5, 8 }, { 9, 8 } },
        { { 5, 10 }, { 9, 10 }, { 6, 10 }, { 0x0A, 10 } },
        { { 0x11, 10 }, { 0x14, 10 }, { 0x12, 10 }, { 0x15, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x10, 8 }, { 6, 8 }, { 0x0B, 8 }, { 0x10, 8 } },
        { { 0x14, 10 }, { 0x18, 10 }, { 0x15, 10 }, { 0x19, 10 } },
        { { 0x14, 10 }, { 0x18, 10 }, { 0x15, 10 }, { 0x19, 8 } },
    },
    {
        { { 0, 8 }, { 0, 8 }, { 0, 8 }, { 0, 8 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 10 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x0A, 8 }, { 0x0A, 8 }, { 0x0A, 8 }, { 0x0A, 8 } },
        { { 0x0A, 10 }, { 0x0A, 10 }, { 0x0A, 10 }, { 0x0A, 10 } },
        { { 0x0A, 10 }, { 0x0A, 10 }, { 0x0A, 10 }, { 0x0A, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 3, 8 }, { 0x22, 8 }, { 3, 8 }, { 0x22, 8 } },
        { { 3, 10 }, { 0x22, 10 }, { 3, 10 }, { 0x22, 10 } },
        { { 3, 10 }, { 0x22, 10 }, { 3, 10 }, { 0x22, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 4, 10 }, { 4, 10 }, { 4, 10 }, { 4, 10 } },
        { { 4, 10 }, { 4, 10 }, { 4, 10 }, { 4, 10 } },
        { { 4, 10 }, { 4, 10 }, { 4, 10 }, { 4, 10 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0, 8 }, { 0, 8 }, { 0, 8 }, { 0, 8 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 10 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 8 } },
    },
    {
        { { 2, 8 }, { 2, 8 }, { 2, 8 }, { 2, 8 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 10 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x0B, 8 }, { 0x0C, 8 }, { 0x0C, 8 }, { 0x0D, 8 } },
        { { 3, 10 }, { 4, 10 }, { 5, 10 }, { 8, 10 } },
        { { 0x10, 10 }, { 0x13, 10 }, { 0x11, 10 }, { 0x14, 8 } },
    },
    {
        { { 0x0E, 8 }, { 0x0E, 8 }, { 0x0E, 8 }, { 0x0E, 8 } },
        { { 9, 10 }, { 8, 10 }, { 0x0C, 10 }, { 0x0A, 10 } },
        { { 5, 10 }, { 7, 10 }, { 5, 10 }, { 7, 10 } },
    },
    {
        { { 0x10, 8 }, { 0x11, 8 }, { 4, 8 }, { 0x0A, 8 } },
        { { 7, 10 }, { 0x0D, 10 }, { 0x14, 10 }, { 0x19, 10 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 8 } },
    },
    {
        { { 0x11, 16 }, { 0x11, 16 }, { 0x12, 16 }, { 0x13, 16 } },
        { { 0x11, 16 }, { 0x11, 16 }, { 0x12, 16 }, { 0x13, 16 } },
        { { 0x11, 16 }, { 0x11, 16 }, { 0x12, 16 }, { 0x13, 16 } },
    },
    {
        { { 0x0E, 8 }, { 0x0E, 8 }, { 0x0D, 8 }, { 0x0D, 8 } },
        { { 4, 10 }, { 0x14, 10 }, { 6, 10 }, { 0x0A, 10 } },
        { { 0x16, 10 }, { 0x19, 10 }, { 0x17, 10 }, { 0x1A, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x12, 8 }, { 0x12, 8 }, { 0x11, 8 }, { 0x11, 8 } },
        { { 6, 10 }, { 5, 10 }, { 8, 10 }, { 0x0D, 10 } },
        { { 0x16, 10 }, { 0x1A, 10 }, { 0x18, 10 }, { 0x1C, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 3, 8 }, { 0x0A, 8 }, { 0x0B, 8 }, { 0x0C, 8 } },
        { { 3, 10 }, { 0x0A, 10 }, { 0x0B, 10 }, { 0x0C, 10 } },
        { { 3, 10 }, { 0x0A, 10 }, { 0x0B, 10 }, { 0x0C, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x0F, 8 }, { 0x10, 8 }, { 0x11, 8 }, { 0x12, 8 } },
        { { 7, 10 }, { 0x0B, 10 }, { 4, 10 }, { 0x1C, 10 } },
        { { 0x17, 10 }, { 0x1A, 10 }, { 0x28, 10 }, { 0x1C, 8 } },
    },
    {
        { { 0x14, 8 }, { 0x14, 8 }, { 0x15, 8 }, { 0x15, 8 } },
        { { 3, 10 }, { 4, 10 }, { 8, 10 }, { 0x0E, 10 } },
        { { 0x17, 10 }, { 0x18, 10 }, { 0x1B, 10 }, { 0x1C, 8 } },
    },
    {
        { { 0, 8 }, { 0, 8 }, { 0, 8 }, { 0, 8 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 10 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 8 } },
    },
    {
        { { 0, 8 }, { 0, 8 }, { 0, 8 }, { 0, 8 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 10 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 8 } },
    },
    {
        { { 0x18, 8 }, { 0x19, 8 }, { 5, 8 }, { 0x0F, 8 } },
        { { 8, 10 }, { 0x12, 10 }, { 0x0B, 10 }, { 0x15, 10 } },
        { { 0x23, 10 }, { 0x24, 10 }, { 0x25, 10 }, { 0x24, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x0A, 10 }, { 6, 10 }, { 9, 10 }, { 5, 10 } },
        { { 2, 20 }, { 2, 20 }, { 0x0D, 20 }, { 0x0F, 20 } },
        { { 0x14, 10 }, { 0x12, 10 }, { 0x15, 20 }, { 0x21, 20 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 5, 10 }, { 6, 10 }, { 9, 10 }, { 0x0A, 10 } },
        { { 0x0C, 20 }, { 0x0C, 20 }, { 0x0C, 20 }, { 0x0C, 20 } },
        { { 0x13, 18 }, { 0x14, 18 }, { 0x15, 18 }, { 0x16, 18 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0, 8 }, { 0, 8 }, { 0, 8 }, { 0, 8 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 10 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 8 } },
    },
    {
        { { 0, 8 }, { 0, 8 }, { 0, 8 }, { 0, 8 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 10 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0, 8 }, { 0, 8 }, { 0, 8 }, { 0, 8 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 10 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 3, 8 }, { 4, 8 }, { 5, 8 }, { 6, 8 } },
        { { 3, 10 }, { 4, 10 }, { 5, 10 }, { 6, 10 } },
        { { 3, 10 }, { 4, 10 }, { 5, 10 }, { 6, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
    {
        { { 0, 8 }, { 0, 8 }, { 0, 8 }, { 0, 8 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 10 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 8 } },
    },
    {
        { { 3, 8 }, { 3, 8 }, { 3, 8 }, { 3, 8 } },
        { { 3, 10 }, { 3, 10 }, { 3, 10 }, { 3, 10 } },
        { { 3, 10 }, { 3, 10 }, { 3, 10 }, { 3, 8 } },
    },
    {
        { { 0, 8 }, { 0, 8 }, { 0, 8 }, { 0, 8 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 10 } },
        { { 0, 10 }, { 0, 10 }, { 0, 10 }, { 0, 8 } },
    },
    {
        { { 0x15, 8 }, { 0x15, 8 }, { 0x14, 8 }, { 0x14, 8 } },
        { { 0x0B, 10 }, { 0x0A, 10 }, { 0x11, 10 }, { 0x0D, 10 } },
        { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
    },
};

/* G mutant (0x1D) */
HitPointF1 gGMutantHitPoints[6][4] = {
    { { 0x33, 10 }, { 0x34, 10 }, { 0x35, 10 }, { 0x35, 10 } },
    { { 0x38, 0 }, { 0x3A, 0 }, { 0x3B, 0 }, { 0x3C, 0 } },
    { { 0x46, 20 }, { 0x46, 20 }, { 0x46, 20 }, { 0x46, 20 } },
    { { 0x50, 10 }, { 0x51, 10 }, { 0x52, 10 }, { 0x1F, 10 } },
    { { 0x22, 0 }, { 0x24, 0 }, { 0x25, 0 }, { 0x28, 0 } },
    { { 6, 8 }, { 5, 8 }, { 9, 8 }, { 0x0A, -10 } },
};

/* Thanatos (0x2B) with a nonzero def */
HitPointF1 gThanatosHitPoints[5][4] = {
    { { 5, 10 }, { 6, 10 }, { 9, 10 }, { 0x0A, 10 } },
    { { 0x0E, 48 }, { 0x0E, 48 }, { 0x0E, 48 }, { 0x0E, 48 } },
    { { 0x0C, 20 }, { 0x0C, 20 }, { 0x0C, 20 }, { 0x0C, 20 } },
    { { 0x13, 18 }, { 0x14, 18 }, { 0x15, 18 }, { 0x16, 18 } },
    { { 0x11, 10 }, { 0x11, 10 }, { 0x11, 10 }, { 0x11, 10 } },
};

/* Queen leech (0x13) */
HitPointF1 gQueenLeechHitPoints[5][4] = {
    { { 0x21, 20 }, { 0x21, 20 }, { 0x21, 20 }, { 0x21, 20 } },
    { { 2, 100 }, { 0x0B, 100 }, { 0x0C, 100 }, { 0x14, 100 } },
    { { 0x0C, 90 }, { 0x0C, 90 }, { 0x0C, 90 }, { 0x0C, 90 } },
    { { 0x26, 38 }, { 0x26, 38 }, { 0x26, 38 }, { 0x26, 38 } },
    { { 0x10, 70 }, { 0x11, 60 }, { 0x10, 70 }, { 0x11, 60 } },
};
#endif
