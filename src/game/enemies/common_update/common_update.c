/* BOTH GAMES | game > enemies > common update > common_update.c */
/* What every enemy shares: holding on to a target, the knock-down counter, moving by a motion's step, unpacking
 * messages from other machines, and the per-type handler tables.
 *
 * Taking a new target when hit, adding to the knock-down counter and counting it down, and the unpacking of the
 * interest rows are the first functions. The four per-type handler tables are run by Enemy_RunKindHandler1 to 4;
 * what each phase is, is not known. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "vu0.h"
#include "gamedecl.h"

s32 Enemy_IsRunByThisMachine(Thing *t);
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
void Enemy_ForgetTargets(Thing *t);

extern EnemySet gEnemySets[];
extern Npc gNpcPool[];
extern u8 D_006F7B20[];
extern u8 gFrameStep;
extern DrawObjFull gPlayers[];
extern s16 D_006F6EE0[][8];
s16 func_00346C50(const f32 *a, const f32 *b);
u8 Thing_TurnBy(void *t, s16 diff, s16 step);

typedef struct {
    s16 a[4];
} Angles;
extern u8 D_00719F80[];
extern u8 gEnemySetTimer[];
extern u8 D_006F75E0[4][8][8];
extern u8 D_006F76E0[][8];

extern void (*D_006DCE20[])(Thing *t);
#ifdef VERSION_F2
extern void (*jtbl_0074E600[])(Thing *t);
#endif
extern void (*D_006DC970[])(Thing *t);
extern void (*D_006DCB00[])(Thing *t);
extern void (*D_006DCC90[])(Thing *t);
extern void (*D_006DD850[])(DrawObjFull *o);

void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 is_locally_controlled_actor(DrawObjFull *o);

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/enemy_switch_target_f2.c. */
/* With a chance of the given number in 32, an enemy that this machine runs turns on whoever hit it: if that is a
   player or NPC in its room, in the game and not poisoned, it becomes the target, the set's follow flag goes up and
   the hold timers start. Returns 1 when it did.
   File 1 only. */
s32 Enemy_SwitchTargetToAttacker(Thing *t, u8 chance) {
    DrawObjFull *target;

    if (!(u8)Enemy_IsRunByThisMachine(t)) {
        return 0;
    }
    if (t->enemyFlags & 0x20) {
        return 0;
    }
    if (t->scripted == 1) {
        return 0;
    }
    if ((random_number(1) & 0x1F) >= chance) {
        return 0;
    }
    target = (DrawObjFull *)t->attacker;
    if (target->room != t->scenario) {
        return 0;
    }
    if (target->type != 0 && target->type != 1) {
        return 0;
    }
    if (target->active == 0) {
        return 0;
    }
    if (Char_IsOutOfGame(target, 0)) {
        return 0;
    }
    if (test_actor_category_two_substate_forty_one_candidate(target)) {
        return 0;
    }
    if (target->status & 8) {
        return 0;
    }
    t->target = target;
    t->enemyFlags |= 0x20;
    gEnemySets[t->set].dead |= 0x20;
    Enemy_ForgetTargets(t);
    t->targetIndex = target->kind;
    if (target->type == 0) {
        t->target = &gPlayers[target->index];
        t->unkC25 = 0;
    } else {
        t->target = &gNpcPool[target->index];
        t->unkC25 = 1;
    }
    t->interest[(u8)t->unkC25][t->targetIndex] = 0x1FFF;
    t->unkC30 = (s16)D_006F7B20[t->kind] * (s16)(60 / gFrameStep);
    FIELD(t, s16, VER(0xC32, 0xC50)) = 300 / gFrameStep;
    return 1;
}

/* Turns an actor toward a point by at most the given step.
   File 1 only. */
void Actor_TurnTowardPoint(DrawObjFull *o, f32 *to, s16 step) {
    Thing_TurnBy(o, func_00346C50(o->pos, to) - o->unk92, step);
}

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/common_update_f2.c. */
/* Starts the next step of one enemy with the position and angles of another, and writes the position to its enemy set.
   File 1 only. */
void Enemy_CopyPoseAndAdvanceStep(DrawObjFull *src, DrawObjFull *dst) {
    EnemySet *set;

    dst->act[1]++;
    *(Vec3 *)dst->pos = *(Vec3 *)src->pos;
    *(Angles *)&dst->unk90 = *(Angles *)&src->unk90;
    set = &gEnemySets[dst->character];
    /* @bug: the x coordinate is stored three times; y and z never reach the set. */
    set->pos[0] = dst->pos[0];
    set->pos[1] = dst->pos[0];
    set->pos[2] = dst->pos[0];
}

/* Stores one byte of a table of control bytes; the only caller is a script command.
   Both games. */
void store_shared_control_byte_by_low8_index_candidate(u8 index, u8 value) {
    D_00719F80[index] = value;
}

/* Sets the timer of an enemy set to one of eight values from the table of difficulty and enemy type, picked at random.
   File 1 only. */
void EnemySet_StartRandomTimer(u8 owner, u8 kind) {
    u8 r = random_number(1) & 7;

    gEnemySetTimer[owner] = D_006F75E0[gGameDifficulty[0] & 3][kind][r];
}

/* Moves an actor by what its motion moves it this frame, turned by its angles, scaled along x and z unless the
   no-scale flag is set, and times its speed factor.
   Both games. */
void Actor_MoveByMotionStep(DrawObjFull *o) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    func_00340310(o->unk90, o->unk96, o->unk94, (Mat44 *)m);
    if (!(o->moveFlags & 8)) {
        flmatMakeScale(s, o->scale[0], 1.0f, o->scale[2]);
        flmatMul2(m, s);
    }
    o->moveFlags &= ~8;
    flvecApplyMat33(v, (f32 *)o->unk4E4, m);
    v[0] *= o->moveScale;
    v[1] *= o->moveScale;
    v[2] *= o->moveScale;
    o->pos[0] += v[0];
    o->pos[1] += v[1];
    o->pos[2] += v[2];
}

/* Makes the enemy hold on to its target and returns for how many frames: one of eight numbers of seconds, picked at
   random from one of four rows.
   Both games. */
s16 Enemy_HoldTargetForRandomFrames(Thing *t) {
    s16 a;
    s16 b;

    t->enemyFlags |= 0x20;
    a = D_006F76E0[random_number(2) & 3][random_number(0) & 7];
    b = 60 / gFrameStep;
    return a * b;
}

/* Returns the first of the four players listed for the enemy that is in play, or 0 if there is none.
   File 1 only. */
u8 Enemy_FindFirstPlayerInPlay(Thing *t) {
    s16 i;

    for (i = 0; i < 4; i++) {
        u8 id = t->unkBB6[i];

        if (gPlayers[id].active != 0) {
            return id;
        }
    }
    return 0;
}

/* Tells whether the enemy's set is in another room than the one now loaded.
   Both games. */
s32 Enemy_IsSetInOtherRoom(DrawObjFull *o) {
    return gOptions.room != gEnemySets[o->character].room;
}

#ifdef VERSION_F2
extern u16 D_007374B0[][8];

/* Adds a hit to the enemy's knock-down counter: 200 for enemy type 43 in any variant but its first, otherwise the
   table's points for the difficulty and the kind of hit (File 2 also scales them by the hit's strength).
   Enemy_DecayKnockDown counts it down.
   File 2 only. */
s32 Enemy_AddKnockDown(Thing *t) {
    s16 c;

    if (t->kind == 0x2B && t->def != 0) {
        t->knockDown += 200;
    } else {
        c = FIELD(t, s16, 0xC52);
        if (c > 0) {
            t->knockDown = t->knockDown + (s16)(c * D_007374B0[gGame.difficulty & 3][t->unkC28] / 100);
            /* match: an integer address, so the store does not share the address of the read. */
            *(s16 *)((s32)t + 0xC52) = 0;
        }
    }
    return 1;
}
#else
/* Adds a hit to the enemy's knock-down counter: 200 for enemy type 43 in any variant but its first, otherwise the
   table's points for the difficulty and the kind of hit (File 2 also scales them by the hit's strength).
   Enemy_DecayKnockDown counts it down.
   File 1 only. */
s32 Enemy_AddKnockDown(Thing *t) {
    if (t->damage > 0x28) {
        if (t->kind == 0x2B && t->def != 0) {
            t->knockDown += 200;
        } else {
            t->knockDown = t->knockDown + D_006F6EE0[gGame.difficulty & 3][t->unkC28];
        }
        return 1;
    }
    return 0;
}
#endif

/* Counts the knock-down counter down to 0, one point every other frame.
   Both games. */
void Enemy_DecayKnockDown(Thing *t) {
    if (t->knockDown != 0 && (gGame.playFrames & 1)) {
        t->knockDown--;
        if (t->knockDown <= 0) {
            t->knockDown = 0;
        }
    }
}

/* Rebuilds the enemy's interest in each player and NPC from the four packed words of a message: the table row in the
   top 3 bits, the value in the middle and the column in the low 4 bits. Everything else becomes 0.
   Both games. */
void Enemy_UnpackInterestRows(Thing *t, u16 *words) {
    s16 i;
    s16 k;
    s32 v;
    u16 w;
    u16 row;

    for (i = 0; i < 4; i++) {
        t->interest[0][i] = 0;
    }
    for (i = 0; i < 10; i++) {
        t->interest[1][i] = 0;
    }
    for (k = 0; k < 4; k++, words++) {
        v = *words;
        if (v != 0) {
            w = v;
            row = (u32)(u16)(w & 0xE000) >> 13;
            t->interest[row][w & 0xF] = w & 0x1FF0;
        }
    }
}

/* Says whether an enemy may act on a message of the given class. Only enemy type 1 ever refuses: classes 1 to 3 in
   action 7 or once its set is marked dead, and class 1 in action 5 too. Nothing calls it, so the name is a guess.
   File 1 only. */
s32 Enemy_CanActOnMessageClass(EnemySet *set, Thing *t, u8 cls) {
    if (t == NULL) {
        return 1;
    }
    if (cls == 0) {
        return 1;
    }
    if (cls == 1) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (set->dead & 1) {
                return 0;
            }
            if (t->act[0] == 5) {
                return 0;
            }
        }
        return 1;
    }
    if (cls == 2) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (set->dead & 1) {
                return 0;
            }
        }
        return 1;
    }
    if (cls == 3) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (set->dead & 1) {
                return 0;
            }
        }
    }
    return 1;
}

/* Does nothing and returns 0; it sits beside the four per-type handler dispatchers, probably as an entry of their
   tables.
   File 1 only. */
s32 Enemy_ZeroHandlerA(void) {
    return 0;
}

/* Does nothing; it sits beside the four per-type handler dispatchers, probably as an entry of their tables.
   File 1 only. */
void Enemy_EmptyHandlerA(void) {
}

/* Runs the handler that the first per-type table holds for the enemy's type. Which phase of the enemy's update it is
   is not known.
   File 1 only. */
void Enemy_RunKindHandler1(Thing *t) {
    D_006DC970[t->kind](t);
}

/* Does nothing; probably an entry of the second per-type handler table.
   File 1 only. */
void Enemy_EmptyHandlerB(void) {
}

/* Runs the handler that the second per-type table holds for the enemy's type. Which phase of the enemy's update it is
   is not known.
   File 1 only. */
void Enemy_RunKindHandler2(Thing *t) {
    D_006DCB00[t->kind](t);
}

/* Does nothing and returns 0; probably an entry of the third per-type handler table.
   File 1 only. */
s32 Enemy_ZeroHandlerB(void) {
    return 0;
}

/* Runs the handler that the third per-type table holds for the enemy's type. Which phase of the enemy's update it is
   is not known.
   File 1 only. */
void Enemy_RunKindHandler3(Thing *t) {
    D_006DCC90[t->kind](t);
}

/* Does nothing; probably an entry of the fourth per-type handler table.
   File 1 only. */
void Enemy_EmptyHandlerC(void) {
}

/* Runs the handler that the fourth per-type table holds for the enemy's type (File 2 has a table of its own). Which
   phase of the enemy's update it is is not known.
   Both games. */
void Enemy_RunKindHandler4(Thing *t) {
#ifdef VERSION_F2
    jtbl_0074E600[t->kind](t);
#else
    D_006DCE20[t->kind](t);
#endif
}

/* Tells whether the enemy's interest in its target, a player, has reached 4000 (enemy type 1) or 250 (the others).
   Both games. */
s32 Enemy_IsInterestedInPlayerTarget(s32 unused, Thing *t) {
    DrawObjFull *target = t->target;
    s32 limit;

    if (target == NULL) {
        return 0;
    }
    if (target->type != 0) {
        return 0;
    }
    if (t->kind == 1) {
        limit = 4000;
    } else {
        limit = 250;
    }
    if (t->interest[0][target->kind] < limit) {
        return 0;
    }
    return 1;
}

/* Action 5 of a character or NPC: sets its status flags, on the first frame lets go of the direction it kept since the
   camera cut when this machine plays it, and runs the step from the table.
   File 1 only. */
void Actor_RunActionFive(DrawObjFull *o) {
    o->status |= 0x20000;
    o->status |= 0x2000000;
    o->unkBD0 = 0;
    o->status |= 0x200;
    o->moveFlags |= 0x4000;
    if (o->act[2] == 0) {
        o->flags |= 0x400000;
        if (is_locally_controlled_actor(o) == 1) {
            o->keepDirection = 0;
        }
    }
    D_006DD850[o->act[1]](o);
}
