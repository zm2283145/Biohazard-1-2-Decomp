/* FILE 2 ONLY | game > enemies > targeting > targeting_f2.c */
/* Angles, distances and choosing who to attack. */

#include "common.h"
#include "actord.h"
#include "gamedecl.h"
#include "thing.h"
#include "enemy.h"
#include "vu0.h"

/* How well an enemy knows each player, NPC and enemy: a row of ten for each kind. */
typedef struct ScoreTable {
    u8 pad0[0xC00];
    s16 value[16][10]; /* 0xC00 */
} ScoreTable;

extern u32 D_0073C200[];
extern u8 gNpcPool[][0x1180];
extern f32 D_24B130;
extern f32 D_24B134;
extern f32 D_24B13C;
extern u8 D_24B144;
extern u8 D_24B148;
extern EnemySet gEnemySets[];
extern ActorD gPlayers[];
extern ActorD *gEnemyList;
extern u8 D_00766730[];

void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
/* match: the angle parameter is declared s16 here (the definition takes s32), which gives the original's argument
   order. */
void write_length10_yaw_forward_xz_leaving_y_unchanged_candidate(f32 *out, s32 unused1, s32 unused2, s16 ang);
f32 flSin(f32 x);
s32 func_00611900(Thing *t, void *p, s32 a, s32 b, f32 c);
s32 Enemy_IsRunByThisMachine(Thing *t);
s32 Char_IsOutOfGame(ActorD *p, s32 a);
f32 Thing_MeasureNpcDistance(ActorD *t, s8 n);
s32 test_actor_category_two_substate_forty_one_candidate(ActorD *a);

/* The angle, seen from above, from the enemy's heading to the direction of (x, z): positive one way round, negative the
   other.
   File 2 only. */
s16 Enemy_GetAngleToPoint(ActorD *a, f32 x, f32 z) {
    f32 cosA;
    f32 sinA;
    f32 rad;
    f32 dx;
    f32 dz;
    f32 to[3];
    f32 fwd[3];
    f32 out[3];
    s16 angle;

    to[0] = x - a->pos[0];
    to[1] = 0.0f;
    to[2] = z - a->pos[2];
    dx = to[0];
    dz = to[2];
    write_length10_yaw_forward_xz_leaving_y_unchanged_candidate(out, 5, 0, a->rot[1]);
    fwd[0] = out[0];
    fwd[1] = 0.0f;
    fwd[2] = out[2];
    flvecNormalize(to);
    flvecNormalize(fwd);
    angle = flConvertRtoS(flArcCos(flvecInnerProduct(to, fwd)));
    rad = flConvertStoR((u16)a->rot[1]);
    cosA = flCos(rad);
    sinA = flSin(rad);
    if (cosA * dx - sinA * dz < 0.0f) {
        angle = 0x10000 - angle;
    }
    return angle;
}

/* How far to turn from one angle towards another this time: step, or a single unit once less than step is left; 0 when
   they are equal.
   File 2 only. */
s16 Enemy_GetTurnStep(s16 cur, u16 target, s16 step) {
    u16 d = target - cur;

    if (d == 0) {
        return 0;
    }
    if (d >= 0x8000) {
        if (step < d) {
            return -step;
        }
        return -1;
    }
    if (step < d) {
        return step;
    }
    step = 1;
    return step;
}

/* Whether t notices p, when t is ours to run; 0 otherwise.
   File 2 only. */
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c) {
    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    return func_00611900(t, p, a, b, c);
}

/* Empty function.
   File 2 only. */
void func_00612140(void) {
}

/* Looks through the ten NPCs for the nearest one that a knows well enough (0xC14 above limit) and keeps it as the best
   target (its number in D_24B148, its distance in D_24B130). A nearer one only replaces the first found when a has flag
   0x40 or the height between them is under 170.
   File 2 only. */
void update_nearest_npc_choice(ActorD *a, s16 limit) {
    ActorD *npc;
    s16 j;
    f32 dist;

    for (j = 0; j < 10; j++) {
        npc = (ActorD *)gNpcPool[j];
        if (Char_IsOutOfGame(npc, 0) == 0) {
            if (limit < a->unkC00[1][j]) {
                D_24B134 = Thing_MeasureNpcDistance(a, j);
                if (D_24B148 == 0x7F) {
                    D_24B148 = j;
                    D_24B144 = 1;
                    D_24B130 = D_24B134;
                } else {
                    dist = D_24B134;
                    if (!(D_24B130 <= dist)) {
                        D_24B13C = npc->pos[1] - a->pos[1];
                        if (D_24B13C < 0.0f) {
                            D_24B13C = D_24B13C * -1.0f;
                        }
                        if ((a->unkCB0 & 0x40) || D_24B13C < 170.0f) {
                            D_24B148 = j;
                            D_24B130 = dist;
                            D_24B144 = 1;
                        }
                    }
                }
            }
        }
    }
}

/* Takes another enemy as the best target when a knows it well enough (0xC28 above limit): kind 2 and the enemy of set
   0xC43.
   File 2 only. */
void Enemy_PickEnemyTarget(ActorD *a, s16 limit) {
    if (a->unkC28 > limit) {
        D_24B144 = 2;
        D_24B148 = gEnemySets[a->unkC43].obj;
    }
}

/* Whether enemy a can pick player slot: 1 when they are in the same room and the player is in the game, without
   status 8 or flag 0x10000, not in motion 10 or (as character 2) 0x41, with byte 0xBE8 clear and not fully
   transparent; otherwise -1.
   File 2 only. */
s32 func_006128C0(ActorD *a, s16 slot) {
    ActorD *e = &gPlayers[slot];

    if (e->room != a->room) {
        return -1;
    }
    if (Char_IsOutOfGame(e, 0) != 0) {
        return -1;
    }
    if (e->unkBB8.word & 8) {
        return -1;
    }
    if (test_actor_category_two_substate_forty_one_candidate(e) != 0) {
        return -1;
    }
    if (e->unkBBC.word & 0x10000) {
        return -1;
    }
    if (e->motionKind == 0xA) {
        return -1;
    }
    if (e->unkBE8 != 0) {
        return -1;
    }
    if ((e->unkCF0 & 0xFF000000) == 0) {
        return -1;
    }
    return 1;
}

/* Lists the enemies in use: the numbers of the first ten at D_00766730, and 0xFF in the rest of its 40 bytes.
   File 2 only. */
void Enemy_ListActive(void) {
    ActorD *e = gEnemyList;
    s8 i;
    s8 j;
    u8 n;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            D_00766730[i * 10 + j] = 0xFF;
        }
    }
    n = 0;
    for (; e != NULL; e = e->next) {
        if (e->active != 0) {
            D_00766730[n++] = e->index;
            if (n >= 10) {
                break;
            }
        }
    }
}

#ifdef NON_MATCHING   /* 34 instructions against 35, 33 differ: the address is worked out in another order */
/* Lowers how well t knows a player, NPC or enemy, by a step that shrinks as kind's divisor grows; it goes back to 0
   when it leaves 0 to 0x1FFF.
   File 2 only. */
void Enemy_FadeAwareness(ScoreTable *t, s32 unused, u8 kind, u8 row, u8 col) {
    s16 *p = &t->value[row][col];

    *p -= (s16)(0x9C4 / D_0073C200[kind & 7] + 1);
    if (*p < 0 || *p >= 0x2000) {
        *p = 0;
    }
}
#endif

/* Whether the direction from a to the point, plus half of range, is within range: a view range wide round heading 0
   (a's own heading is left out).
   File 2 only. */
s32 Enemy_IsPointInHeadingRange(ActorD *a, f32 *to, u32 range) {
    s16 ang[4];

    Geom_PitchAndHeadingTo(ang, a->pos, to);
    return range >= (u16)((u16)ang[1] + (u16)(range >> 1));
}

#ifdef NON_MATCHING   /* 11 of 41 instructions differ: the yaw, 0x10000 and the angle are in other registers */
/* Where the direction from `from` to `to` lies in a's view, range wide: 0xFFFF for an all-round view (0x10000),
   0x8002 or 0x8001 in view on one side of its heading or the other, 2 or 1 out of view on those sides.
   File 2 only. */
s32 Enemy_GetViewSide(ActorD *a, f32 *from, f32 *to, u32 range) {
    u16 ang[4];
    u32 half;
    u32 d;

    if (range == 0x10000) {
        return 0xFFFF;
    }
    Geom_PitchAndHeadingTo((s16 *)ang, from, to);
    half = range >> 1;
    d = (u16)(ang[1] + (u16)(0x10000 - (u16)a->rot[1]));
    if (d < half) {
        return 0x8002;
    }
    if (0x10000 - half < d) {
        return 0x8001;
    }
    if ((s32)d >= 0x8000) {
        return 1;
    }
    return 2;
}
#endif
