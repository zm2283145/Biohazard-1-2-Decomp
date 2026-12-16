/* BOTH GAMES | game > enemies > common > common.c */
/* What enemies share: distances, picking a target, getting up again. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "ver.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "enemy_splash.h"
#include "sce.h"

typedef struct {
    f32 dist;           /* 0x0 */
    u16 angle;          /* 0x4 */
    s8 hidden;          /* 0x6 */
    s8 unk7;            /* 0x7 */
} Relation;

/* The start every character shares. */
typedef struct {
    s8 active;
    s8 visible;
    u8 type;            /* 0x2: 0 a player, 1 an NPC */
    s8 index;           /* 0x3: in its pool */
} ObjHead;

extern Relation D_00385490[8][50];      /* players to things */
extern Relation D_003844F0[10][50];     /* NPCs to things */
extern DrawObjFull D_00476DD0[];        /* the players */
extern Npc D_003E8230[];                /* the NPCs */
extern u16 D_3844F4[][200];

/* How far player p is from t. */
f32 Thing_GetPlayerDistance(Thing *t, s8 p) {
    if (t == NULL) {
        return 0.0f;
    }
    return D_00385490[p & 3][t->index].dist;
}

/* How far player p is from t: measured afresh when t's flag 0x40 is set and the player is not
   at t's height, else from the relation table. */
f32 Thing_MeasurePlayerDistance(Thing *t, s8 p) {
    f32 dx;
    f32 dz;

    if (t == NULL) {
        return 0.0f;
    }
    if ((t->unkC94 & 0x40) && t->pos[1] != D_00476DD0[p].unk38[1]) {
        dx = D_00476DD0[p].unk38[0] - t->pos[0];
        dz = D_00476DD0[p].unk38[2] - t->pos[2];
        return func_00341860(dx * dx + dz * dz);
    }
    return D_00385490[p & 3][t->index].dist;
}

/* Which way player p is from t, from t's facing away. */
u16 Thing_GetPlayerBackAngle(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return D_00385490[p & 3][t->index].angle + 0x8000;
}

/* Which way player p is from t, relative to its heading. */
u16 Thing_GetPlayerAngle(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return D_00385490[p & 3][t->index].angle + 0x8000 - t->rot[1];
}

/* Player p's direction from t, as the relation table has it. */
u16 Thing_GetPlayerDirection(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return D_00385490[p & 3][t->index].angle;
}

/* Whether player p is hidden from t. */
u8 Thing_IsPlayerHidden(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return D_00385490[p & 3][t->index].hidden;
}

/* How far NPC n is from t. */
f32 Thing_GetNpcDistance(Thing *t, s8 n) {
    if (t == NULL) {
        return 0.0f;
    }
    return D_003844F0[n][t->index].dist;
}

/* The same for NPC n. */
f32 Thing_MeasureNpcDistance(Thing *t, s8 n) {
    f32 dx;
    f32 dz;

    if (t == NULL) {
        return 0.0f;
    }
    if ((t->unkC94 & 0x40) && t->pos[1] != D_003E8230[n].unk38[1]) {
        dx = D_003E8230[n].unk38[0] - t->pos[0];
        dz = D_003E8230[n].unk38[2] - t->pos[2];
        return func_00341860(dx * dx + dz * dz);
    }
    return D_003844F0[n][t->index].dist;
}

/* Which way NPC n is from t, relative to its heading. */
u16 Thing_GetNpcAngle(Thing *t, s8 n) {
    if (t == NULL) {
        return 0;
    }
    return D_003844F0[n][t->index].angle + 0x8000 - t->rot[1];
}

/* Returns the direction of player k from the thing, relative to its heading and turned half a circle, from the table of
   directions; its own target direction while flag 0x80 is set, 0 for no thing. */
u16 read_secondary_relative_bearing_or_actor_override_candidate(Thing *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if ((o->unkC94 & 0x80) != 0) {
        return o->unkBD8;
    }
    return D_3844F4[k][o->index * 4] + 0x8000 - o->rot[1];
}

/* Updates t's distance (keeping last frame's) and direction to target. */
void Thing_UpdateTargetRelation(Thing *t, ObjHead *target) {
    if (target != NULL) {
        t->unkC3C = t->unkBD4;
        if (target->type == 0) {
            t->unkBD4 = Thing_GetPlayerDistance(t, target->index);
            t->unkBD8 = Thing_GetPlayerAngle(t, target->index);
        } else if (target->type == 1) {
            t->unkBD4 = Thing_GetNpcDistance(t, target->index);
            t->unkBD8 = Thing_GetNpcAngle(t, target->index);
        }
    }
}

/* t's distance to target, measured (Thing_MeasurePlayerDistance / Thing_MeasureNpcDistance); keeps last frame's. */
f32 Thing_UpdateTargetDistance(Thing *t, ObjHead *target) {
    f32 d = t->unkBD4;

    if (target == NULL) {
        return d;
    }
    t->unkC3C = d;
    if (target->type == 0) {
        d = Thing_MeasurePlayerDistance(t, target->index);
    } else if (target->type == 1) {
        d = Thing_MeasureNpcDistance(t, target->index);
    }
    return d;
}

/* target's direction relative to t's heading. */
s16 Thing_GetTargetAngle(Thing *t, ObjHead *target) {
    s16 a = t->unkBD8;

    if (target == NULL) {
        return a;
    }
    if (target->type == 0) {
        a = Thing_GetPlayerAngle(t, target->index);
    } else if (target->type == 1) {
        a = Thing_GetNpcAngle(t, target->index);
    }
    return a;
}

/* Takes t's candidate target (unkB24) when it is a player or an NPC (its number in unkB1D);
   otherwise clears unkB1E. Returns whether it did. */
s32 Thing_TakeCandidateTarget(Thing *t) {
    ObjHead *p = t->unkB24;
    s32 ok = 0;

    if (p != NULL) {
        if (p->type == 0 || p->type == 1) {
            ok = 1;
        }
    }
    if (ok) {
        t->unkC26 = t->unkB1D;
        t->target = p;
    } else {
        t->unkB1E = 0;
    }
    return ok;
}

/* Whether t and its target both stand on floors whose id has bit 0 clear; File 2 also wants the target's status bit
   0x2000 clear. */
s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t) {
    DrawObjFull *target = t->target;

    if (t == NULL || target == NULL) {
        return 0;
    }
    if (FIELD(t, u16, 0x176) & 1) {
        return 0;
    }
#ifdef VERSION_F2
    if (target->unk176 & 1) {
        return 0;
    }
    return !(target->unkBA0 & 0x2000);
#else
    return !(target->unk176 & 1);
#endif
}

#ifdef VERSION_F1
typedef struct {
    s16 v[4];
} HunterRot4;

typedef struct {
    u8 pad0[0xCD8];
    union {
        Knock hitSlots[2]; /* 0xCD8 */
        struct {
            u8 padCD8[0x10];
            u8 unkCE8;     /* 0xCE8 */
            u8 padCE9[0x13];
            u8 unkCFC;     /* 0xCFC */
        };
    };
    f32 savedPrevY;        /* 0xD00 */
} HunterView;

/* Runs a gamma hunter (type 23) for one frame: refreshes target distance and angle, reacts to hits, steps its action,
   applies root movement, queues it for drawing and syncs action changes online. */
void GammaHunter_Update(Thing *t) {
    HunterView *v = (HunterView *)t;
    ObjHead *target;
    s32 result;

    v->savedPrevY = t->prevPos[1];
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(HunterRot4 *)t->prevRot = *(HunterRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    target = t->target;
    if (target != NULL) {
        t->targetDist = Thing_UpdateTargetDistance(t, target);
        t->targetAngle = Thing_GetTargetAngle(t, target);
    }
    decrement_actor_c2e_timer(t);
    if (t->timer0 > 0) {
        t->timer0--;
    }
    if (t->hitPending != 0) {
        result = func_0057D920(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                func_0057D780(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    query_actor_ground_and_upper_surface_then_select_collision_profile_candidate(t);
    D_006D6230[t->act[0]](t);
    if (t->unkC82 == 0) {
        apply_actor_family_root_delta_through_state_specific_scale_and_rotation_candidate(t);
    } else {
        memset(t->vel, 0, sizeof(t->vel));
    }
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006D62D8, v->hitSlots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    if (is_session_submode_1_or_2() == 1) { /* match: the compare stays with nothing left to skip */
        return;
    }
}

/* Sets up a gamma hunter's collision spheres, shadow, turn speeds and initial or dead pose. */
void GammaHunter_Init(Thing *t) {
    HunterView *v = (HunterView *)t;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1;
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->shadowDef = D_0023AB68[0];
    t->hitShape = D_0023AB6C[0];
    t->unkC70 = *D_0023AB70[0];
    *(Vec4f *)t->sphere = t->unkC70;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->enemyFlags |= 0x40;
    t->enemyFlags |= 0x201;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 5;
    t->lookBone = 0x11;
    v->unkCE8 = 0;
    v->unkCFC = 0;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->turnSpeed = 0xB6;
    t->turnSpeed2 = 0x16C;
    if (D_0071A030[t->set].dead & 3) {
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 5;
        t->act[3] = 0;
        if (t->act[1] != 0 && t->act[1] != 3 && t->act[1] != 6) {
            if (t->inWater != 0) {
                t->act[1] = 0;
            } else {
                t->act[1] = 6;
            }
        }
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        func_0057D780(t);
        t->tellOthers = 1;
    }
    select_actor_resume_motion((DrawObjFull *)t);
    construct_actor_attached_type32_effect_unless_definition_excludes_candidate(t, 2);
}
#endif
