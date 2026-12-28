// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > enemies > giant moth > moth_f1.c */
/* GAME.BIN: the giant moth (enemy type 9, model E09).
 *
 * It clings to a wall or flies. t->posture says which: 0 on the wall, 1 in the air. t->act[0] is its action, t->act[1]
 * the step of that action and t->act[2] where in the step it is:
 *
 *   action 0  Moth_Init
 *   action 1  Moth_Move    step 0 Moth_Idle, 1 Moth_LeaveWall, 2 Moth_FlyAndPerch, 3 Moth_SwoopAcrossPit, 4 Moth_GlideToSentPose
 *   action 2  Moth_Attack  (its step, Moth_DiveAttack, is not decompiled yet)
 *   action 3  Moth_Hurt    steps 0 to 2 hit on the wall, 3 to 5 hit in the air, 6 Moth_DieInAir, 7 Moth_DieOnWall
 *   action 4  Moth_Gone
 *
 * The functions are in the game's order. The ones still missing are marked where they belong. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"

/* Four angles, copied at once. */
typedef struct {
    s16 v[4];
} Vec4s;

/* A thing as the moth uses it: its own fields start at 0xCD8. */
typedef struct {
    u8 thing[ENM(0xCD8)];
    u8 slots[0x10];    /* 0xCD8 */
    s8 unkCE8;         /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;         /* 0xCFC */
    u8 padCFD[3];
    f32 wallNormal[3]; /* 0xD00 */
    f32 wallPoint[3];  /* 0xD0C */
    u8 padD18[0xD24 - 0xD18];
    Vec3 lastPos;      /* 0xD24 */
    u8 padD30;
    s8 effectTimer;    /* 0xD31 */
} Moth;

/* A point or direction. */
typedef struct {
    f32 x, y, z, w;
} V4;

/* Three walls of four corners each. */
typedef struct {
    f32 v[3][12];
} QuadSet;

/* Where a colour comes from: two pointers to four floats. */
typedef struct {
    Vec4f *unk0;
    Vec4f *unk4;
} ColorSource;

extern void *D_0023AB50[];
extern void *D_0023AB58[];
extern void *D_0023AB5C[];
extern u8 gFrameStep; /* frames per game frame */
extern u16 gOptionsScenario[]; /* the scenario, then the room */
extern void (*D_006D8B60[])(Thing *t); /* its actions */
extern void (*D_006D8B80[])(Thing *t); /* the steps of action 1 */
extern void (*jtbl_23A968)(Thing *t);  /* the steps of action 2 */
extern void (*jtbl_006D8C20[])(Thing *t); /* the steps of action 3 */
extern void (*jtbl_23A96C)(Thing *t);  /* the steps of action 4 */
extern ColorSource *D_006F4CA4[];
extern EnemySet gEnemySets[];

void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 get_triangle_normal(const f32 *a, const f32 *b, const f32 *c, f32 *n);
u8 NormalClipCheckF3(const f32 *a, const f32 *b, const f32 *c, const f32 *p);
void *memset(void *p, s32 c, u32 n);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Thing_UpdateTargetRelation(Thing *t, void *target);
s32 Thing_PickTarget(Thing *t, s32 range);
void activate_actor_animation_track_banks(Thing *t);
void Char_RotatedDisplacement(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
void Enemy_DecayKnockDown(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 a, s32 b, f32 range);
s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, u32 mask, s32 a, s32 *kind);
void Effect_Spawn82Cluster(Thing *t, s32 mode);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
f32 func_003400C0(s16 angle);
f32 func_00340100(s16 angle);
void func_00340310(s16 x, s16 y, s16 z, f32 *m);
void func_3404F0(f32 *out, f32 *a, f32 *b);
s32 func_00346C50(f32 *from, f32 *to);
s32 func_346C50(f32 *from, f32 *to);
void Shot_Create();
void Enemy_RunKnockbacks();
s16 Enemy_RandomWaitFrames(void);
void Enemy_UpdatePlayerInterest(Thing *t, f32 a, s32 b, f32 c, s32 d);

s32 Moth_TakeHit(Thing *t);
s32 Moth_ProbeWall(Thing *t, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach);
void Moth_StayOutsideWalls(Thing *t);
void Moth_ChangeAction(Thing *t);
void Moth_FinishIdle(void *t);
void Moth_KeepMotion(Thing *t, s32 motion);
void Moth_SetAction(Thing *t, s32 act, s32 step);
void Moth_SetMotion(Thing *t, s32 motion);
void Moth_SideStep(Thing *t, s32 falling);
void Moth_StartTimers(Thing *t);
void Moth_EmitEffectAndShot(Thing *t);
s32 Moth_HurtMotion(Thing *t);

void Moth_Attack(Enemy *t);
void Moth_Gone(Enemy *t);
void Moth_Hurt(Enemy *t);
void Moth_Init(Enemy *t);
void Moth_Move(Enemy *t);

u8 D_006D8B50[16] = {
    112, 23, 166, 14, 6, 0, 144, 232, 90, 241, 6, 0,
    0, 0, 0, 0,
};

/* Actions. */
void (*D_006D8B60[5])(Enemy *t) = {
    (void (*)(Enemy *t))Moth_Init, (void (*)(Enemy *t))Moth_Move, (void (*)(Enemy *t))Moth_Attack,
    (void (*)(Enemy *t))Moth_Hurt, (void (*)(Enemy *t))Moth_Gone,
};

s32 D_006D8C40[8] = {
    1, 1, 1, 1, 2, 3, 5, 6,
};

/* Moth_StayOutsideWalls tests these three vertical quads in room 0x18.
   Each pair of XYZ points runs from the top of a wall to the bottom. */
QuadSet D_006D8C60 = { {
    {
        2210.0f, -980.0f, 2460.0f, 2210.0f, -1400.0f, 2460.0f,
        2390.0f, -980.0f, 2460.0f, 2390.0f, -1400.0f, 2460.0f,
    },
    {
        2106.0f, -980.0f, 3102.0f, 2106.0f, -1400.0f, 3102.0f,
        1996.0f, -980.0f, 2992.0f, 1996.0f, -1400.0f, 2992.0f,
    },
    {
        2606.0f, -980.0f, 2992.0f, 2606.0f, -1400.0f, 2992.0f,
        2486.0f, -980.0f, 3102.0f, 2486.0f, -1400.0f, 3102.0f,
    },
} };

#include "hit_shapes.h"

void Moth_DieInAir();
void Moth_DieOnWall(Enemy *t);
void Moth_FlyAndPerch();
void Moth_GlideToSentPose(Enemy *t);
void Moth_HurtInAir(Enemy *t);
void Moth_HurtInAir2(Enemy *t);
void Moth_HurtInAir3(Enemy *t);
void Moth_HurtOnWall(Enemy *t);
void Moth_Idle(Enemy *t);
void Moth_KnockedOffWall(Enemy *t);
void Moth_KnockedOffWallFast(Enemy *t);
void Moth_LeaveWall(Enemy *t);
void Moth_SwoopAcrossPit();

/* Movement. */
void (*D_006D8B80[5])(Enemy *t) = {
    (void (*)(Enemy *t))Moth_Idle, (void (*)(Enemy *t))Moth_LeaveWall, (void (*)(Enemy *t))Moth_FlyAndPerch,
    (void (*)(Enemy *t))Moth_SwoopAcrossPit, (void (*)(Enemy *t))Moth_GlideToSentPose,
};

/* After a hit. */
void (*jtbl_006D8C20[8])(Enemy *t) = {
    (void (*)(Enemy *t))Moth_HurtOnWall, (void (*)(Enemy *t))Moth_KnockedOffWall,
    (void (*)(Enemy *t))Moth_KnockedOffWallFast, (void (*)(Enemy *t))Moth_HurtInAir,
    (void (*)(Enemy *t))Moth_HurtInAir2, (void (*)(Enemy *t))Moth_HurtInAir3, (void (*)(Enemy *t))Moth_DieInAir,
    (void (*)(Enemy *t))Moth_DieOnWall,
};

ShadowDef D_006DAF40 = {
    HIT_SHAPE_SPHERE, 60, { 25, NO_BONE }, { NO_BONE, NO_BONE },
    { { 0.0f, 0.0f, -20.0f } },
};

/* D_006F4CA4 points at these through 0x23AB60 and 0x23AB64. */
Vec4f D_006DB020 = { { 0.0f, 0.0f, -25.0f, 70.0f } };

Vec4f D_006DB030 = { { 0.0f, 0.0f, -25.0f, 45.0f } };

typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;

ActorHitSphere D_006DAF80[] = {
    { { 0.0f, 0.0f, 0.0f }, 100.0f, 26 },
    { { 0.0f, 0.0f, 0.0f },  -1.0f,  0 },
};

ActorHitSphere D_006DAFB0[] = {
    { {   0.0f,  15.0f, -10.0f }, 50.0f, 25 },
    { { -15.0f, -10.0f, -15.0f }, 50.0f, 32 },
    { { -15.0f, -10.0f, -15.0f }, 50.0f, 36 },
    { {   0.0f,  15.0f, -10.0f }, 40.0f, 27 },
    { {   0.0f,   0.0f,   0.0f }, -1.0f,  0 },
};

/* match: gives its argument back, so that it is loaded first (Moth_GlideToSentPose).
   File 1 only. */
static inline s32 IdS32(s32 v) {
    return v;
}

/* Runs the moth for one frame.
   File 1 only. */
void Moth_Update(Thing *t) {
    Moth *moth = (Moth *)t;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Vec4s *)t->prevRot = *(Vec4s *)t->rot;
    t->moveFlags = 0;
    t->noFloor = 1;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    Thing_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0 && Moth_TakeHit(t) != 0) {
        Moth_StartTimers(t);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
    t->unkC29 = t->posture;
    t->hitShape = D_0023AB58[0];
    t->unkC70 = *D_006F4CA4[0]->unk0;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    D_006D8B60[t->act[0]](t);
    if (t->unkC82 == 0) {
        Char_RotatedDisplacement(t);
    }
    Moth_StayOutsideWalls(t);
    moth->lastPos = *(Vec3 *)t->pos;
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~1;
        t->enemyFlags &= ~0x200;
    }
    Moth_EmitEffectAndShot(t);
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006D8B50, moth->slots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
}

/* Action 0. Places the moth: hidden and dead when its record says so, else 300 above the floor, and on the wall ahead
   of it when there is one within 5000.
   File 1 only. */
void Moth_Init(Thing *t) {
    Moth *moth = (Moth *)t;
    u8 floorKind;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->unkC89 = 0;
    t->unkC8A = 7;
    t->enemyFlags |= 0x201;
    t->shadowDef = D_0023AB50[0];
    t->hitShape = D_0023AB58[0];
    t->unkC70 = *D_006F4CA4[0]->unk0;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    moth->unkCE8 = 0;
    moth->unkCFC = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (gEnemySets[t->set].dead & 3) {
        Moth_SetMotion(t, 0x1E);
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        t->hp = 0;
        return;
    }
    t->act[0] = 1;
    if (t->posture == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 2;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
        t->pos[1] = -900.0f;
    } else {
        t->pos[1] = 300.0f + Coll_GetFloorHeight(t->pos, &floorKind, 0xFF);
    }
    if (t->posture == 0) {
        if (Moth_ProbeWall(t, moth->wallNormal, moth->wallPoint, 0, 5000.0f) != 0) {
            t->moveFlags |= 1;
            func_3404F0(t->pos, moth->wallPoint, moth->wallNormal);
        }
    }
    t->lookBone = 0x16;
    t->unk551 = 0x19;
    moth->effectTimer = 15;
    Moth_StartTimers(t);
    t->tellOthers = 1;
}

/* Action 1. Looks at its target and runs the step.
   File 1 only. */
void Moth_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x16);
    D_006D8B80[t->act[1]](t);
}

/* Action 1, step 0. Rests on the wall until its timer runs out, and looks for someone to attack meanwhile.
   File 1 only. */
void Moth_Idle(Thing *t) {
    t->moveFlags |= 5;
    t->hitShape = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->timer1 < 0) {
                Moth_ChangeAction(t);
            }
        }
        break;
    case 2:
        if (--*(s16 *)t->unkC < 0) {
            if (Thing_PickTarget(t, 250) != 0) {
                Moth_FinishIdle(t);
            } else {
                t->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 1. Drops sideways off the wall, turns round and starts to fly.
   File 1 only. */
void Moth_LeaveWall(Thing *t) {
    t->hitShape = D_0023AB5C[0];
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SideStep(t, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            /* match: written as a plain sum; += compiles to one add of -0x8000. */
            t->rot[1] = t->rot[1] + 0x8000;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks(t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Not decompiled yet: Moth_FlyAndPerch and Moth_SwoopAcrossPit (action 1, steps 2 and 3). */

/* Action 1, step 4. Glides to a stored place and heading over 20 frames, then goes back to what it was doing.
   File 1 only. */
void Moth_GlideToSentPose(Thing *t) {
    s32 frames;

    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->slideTime = 20;
        t->slideStep[0] = t->slideStep[0] / (f32)t->slideTime;
        t->slideStep[1] = t->slideStep[1] / (f32)t->slideTime;
        t->slideStep[2] = t->slideStep[2] / (f32)t->slideTime;
        t->slideTurn = t->slideTurn / IdS32(t->slideTime);
        Moth_SetMotion(t, 5);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_3404F0(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        frames = t->slideTime - 1;
        t->slideTime = frames;
        if ((s16)frames <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->timer1 = t->unkCC8;
        }
        break;
    }
}

/* Action 2. Attacks.
   File 1 only. */
void Moth_Attack(Thing *t) {
    (&jtbl_23A968)[t->act[1]](t);
}

/* Not decompiled yet: Moth_DiveAttack (action 2, step 0). */

/* Action 3. Answers a hit.
   File 1 only. */
void Moth_Hurt(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_006D8C20[t->act[1]](t);
}

/* Action 3, step 0. A light hit on the wall: flinches away from the attacker, drops off and flies.
   File 1 only. */
void Moth_HurtOnWall(Thing *t) {
    Thing *attacker = t->attacker;
    s16 side;

    t->hitShape = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        side = (s16)func_00346C50(t->pos, attacker->pos) - t->rot[1];
        if (side >= 0) {
            Moth_SetMotion(t, 8);
        } else {
            Moth_SetMotion(t, 9);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                t->act[2]++;
                Moth_SideStep(t, 0);
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x8000;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks(t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 1. A harder hit on the wall: slides down it, then drops off and flies, or dies.
   File 1 only. */
void Moth_KnockedOffWall(Thing *t) {
    t->hitShape = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0xA);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            Moth_SetMotion(t, 0xC);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        t->pos[1] = t->pos[1] - 4.0f;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                t->act[2]++;
                Moth_SideStep(t, 1);
            }
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks(t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 2. The hardest hit on the wall: as Moth_KnockedOffWall, sliding twice as fast.
   File 1 only. */
void Moth_KnockedOffWallFast(Thing *t) {
    t->hitShape = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0xB);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            Moth_SetMotion(t, 0xC);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        t->pos[1] = t->pos[1] - 8.0f;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                t->act[2]++;
                Moth_SideStep(t, 1);
            }
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks(t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 3. A light hit in the air: reels, then flies on or dies.
   File 1 only. */
void Moth_HurtInAir(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, Moth_HurtMotion(t));
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                Moth_SetMotion(t, 5);
                activate_actor_animation_track_banks(t);
                Moth_SetAction(t, 1, 2);
            }
        }
        break;
    }
}

/* Action 3, step 4. The game has a separate, identical function for a harder hit in the air.
   File 1 only. */
void Moth_HurtInAir2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, Moth_HurtMotion(t));
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                Moth_SetMotion(t, 5);
                activate_actor_animation_track_banks(t);
                Moth_SetAction(t, 1, 2);
            }
        }
        break;
    }
}

/* Action 3, step 5. And another for the hardest.
   File 1 only. */
void Moth_HurtInAir3(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, Moth_HurtMotion(t));
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                Moth_SetMotion(t, 5);
                activate_actor_animation_track_banks(t);
                Moth_SetAction(t, 1, 2);
            }
        }
        break;
    }
}

/* Not decompiled yet: Moth_DieInAir (action 3, step 6: it dies in the air). */

/* Action 3, step 7. Dies on the wall: slides down, drops off, then dies as it does in the air.
   File 1 only. */
void Moth_DieOnWall(Thing *t) {
    t->hitShape = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0xA);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Moth_SetMotion(t, 0xC);
        }
        break;
    case 2:
        t->pos[1] -= 4.0f;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Moth_SideStep(t, 1);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks(t);
            t->act[0] = 3;
            t->act[1] = 6;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 4. Dead and gone.
   File 1 only. */
void Moth_Gone(Thing *t) {
    (&jtbl_23A96C)[t->act[1]](t);
}

/* Action 4, step 0. Hides the moth and takes it out of play.
   File 1 only. */
void Moth_Hide(Thing *t) {
    t->visible = 0;
    t->moveFlags = 0x1F;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
}

/* Remembers the action and starts action 1: leaving the wall if it was idle, else idling.
   File 1 only. */
void Moth_ChangeAction(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->prevAct[1] == 0) {
        t->nextStep = 1;
    } else {
        t->nextStep = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Moth_StartTimers(t);
    t->tellOthers = 1;
}

/* Moth_ChangeAction, once it has seen a target.
   File 1 only. */
void Moth_FinishIdle(void *t) {
    Moth_ChangeAction(t);
}

/* Chooses what a flying moth does next: attacks a target in reach, else flies on (step 2 or 3, at random).
   File 1 only. */
void Moth_ChooseAction(Thing *t) {
    Thing *target = t->target;
    s32 code;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (target == NULL || t->interest[(u8)t->unkC25][t->targetIndex] < 250) {
        if (!(random_number(1) & 3)) {
            t->act[0] = 1;
            t->act[1] = 3;
        } else {
            t->act[0] = 1;
            t->act[1] = 2;
        }
    } else {
        code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x2AA8, 0x16, 400.0f);
        switch (code) {
        case 1:
        case 2:
            if (random_number(1) & 3) {
                t->act[0] = 1;
                t->act[1] = 2;
            } else {
                t->act[0] = 1;
                t->act[1] = 3;
            }
            break;
        case 3:
            if ((((DrawObjFull *)target)->status & 0x02000178) || target->act[0] == 5) {
                t->act[0] = 1;
                t->act[1] = 2;
            } else if (t->hp <= t->maxHp / 5) {
                t->act[0] = 2;
                t->act[1] = 0;
            }
            break;
        case 4:
            if ((((DrawObjFull *)target)->status & 0x02000178) || target->act[0] == 5) {
                t->act[0] = 1;
                t->act[1] = 2;
            } else {
                t->act[0] = 2;
                t->act[1] = 0;
            }
            break;
        }
    }
    Moth_StartTimers(t);
    t->tellOthers = 1;
}

/* Starts an action at a step.
   File 1 only. */
void Moth_SetAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Moth_StartTimers(t);
    t->tellOthers = 1;
}

/* Does nothing: what is left of it only reads t->act[2].
   File 1 only. */
/* match: volatile keeps the read; an empty switch or if on the step compiles to nothing.
   File 1 only. */
static void Moth_Unused(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

/* Sets the timers for the action it is starting: idling and leaving the wall take a random time.
   File 1 only. */
void Moth_StartTimers(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = D_006D8C40[random_number(1) & 7];
            break;
        case 1:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
    Moth_Unused(t);
}

/* Not decompiled yet: Moth_TakeHit (takes a hit; not 0 when the action changed). */

/* Chooses the step of action 3 for a hit it survives, by how hard it was (parts2[0], 0 to 2). Returns 0.
   File 1 only. */
s32 Moth_ChooseHurtStep(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->parts2[0]) {
    case 0:
        if (t->posture == 1) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->posture == 1) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->posture == 1) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
    return 0;
}

/* Chooses the step of action 3 for a hit that kills it: in the air or on the wall.
   File 1 only. */
void Moth_ChooseDeathStep(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->posture) {
    case 1:
        t->act[1] = 6;
        break;
    case 0:
        t->act[1] = 7;
        break;
    }
}

/* Starts a motion unless it is playing already, blending into it when moving or gone.
   File 1 only. */
void Moth_SetMotion(Thing *t, s32 motion) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1 || t->act[0] == 4) {
            blend = 5.0f * gFrameStep;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, 0.0f, blend);
    }
}

/* Starts a motion without blending, or plays it on when it is playing already.
   File 1 only. */
void Moth_KeepMotion(Thing *t, s32 motion) {
    if (t->motion != motion) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, 0.0f, 0.0f);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* The motion for a hit in the air: by how hard it was, where it landed and which side the attacker is on.
   File 1 only. */
s32 Moth_HurtMotion(Thing *t) {
    Thing *attacker = t->attacker;
    s32 angle;
    s32 side;

    angle = ((u16)func_346C50(t->pos, attacker->pos) - t->rot[1]) & 0xFFFF;
    if (angle >= 0x1555 && angle < 0x6AAC) {
        side = 1;
    } else if (angle >= 0x9555 && angle < 0xEAAC) {
        side = 2;
    } else {
        side = 0;
    }
    switch (t->parts2[0]) {
    case 0:
        side += 0xF;
        break;
    case 1:
        if (t->hitWhere & 8) {
            side += 0x12;
        } else {
            side += 0x15;
        }
        break;
    case 2:
        if (t->hitWhere & 8) {
            side += 0x18;
        } else {
            side += 0x1B;
        }
        break;
    }
    return side;
}

/* Drops off the wall to whichever side has more room (other motions when it is falling already).
   File 1 only. */
void Moth_SideStep(Thing *t, s32 falling) {
    f32 rightHit[3];
    f32 leftHit[3];
    f32 normal[3];
    f32 right;
    f32 left;
    f32 dx;
    f32 dz;

    right = left = 1000.0f;
    if (Moth_ProbeWall(t, normal, rightHit, 0x4000, 1000.0f) != 0) {
        dx = rightHit[0] - t->pos[0];
        dz = rightHit[2] - t->pos[2];
        right = Math_SafeSqrt(dx * dx + dz * dz);
    }
    if (Moth_ProbeWall(t, normal, leftHit, -0x4000, 1000.0f) != 0) {
        dx = leftHit[0] - t->pos[0];
        dz = leftHit[2] - t->pos[2];
        left = Math_SafeSqrt(dx * dx + dz * dz);
    }
    if (!(right < left)) {
        if (falling != 0) {
            Moth_SetMotion(t, 0xD);
        } else {
            Moth_SetMotion(t, 2);
        }
        activate_actor_animation_track_banks(t);
        return;
    }
    if (falling != 0) {
        Moth_SetMotion(t, 0xE);
    } else {
        Moth_SetMotion(t, 3);
    }
    activate_actor_animation_track_banks(t);
}

/* Looks for a wall within reach, at an angle to its heading. Returns 1 and where it is when there is one.
   File 1 only. */
s32 Moth_ProbeWall(Thing *t, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    s16 yaw;

    yaw = t->rot[1] + yawOffset;
    to[0] = reach * func_003400C0(yaw);
    to[2] = reach * func_00340100(yaw);
    to[1] = 0;
    func_3404F0(to, to, t->pos);
    if (Grid_ShortenSegment(
            t->pos, to, hit, normal, 0x20FFFF, 0, &kind) != 0 && !(kind & 2)) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* In scenario 0x23, room 0x18, pushes the moth back out when its step crossed one of three fixed walls.
   File 1 only. */
/* match: dy, q2, q1 and q are kept in pointers so &dir.y takes s3 and the corner pointers take s2, s1 and s0. */
void Moth_StayOutsideWalls(Thing *t) {
    Vec3 dir;
    Vec3 rel;
    Vec3 hit;
    Vec3 start;
    Vec3 normal;
    QuadSet quads = D_006D8C60;
    f32 at;
    f32 along;
    f32 den;
    u16 i;
    f32 *dy;
    f32 *q2;
    f32 *q1;
    f32 *q;

    if ((gOptionsScenario[0] != 0x23) || (gOptionsScenario[1] != 0x18)) {
        return;
    }
    start = ((Moth *)t)->lastPos;
    Vec3_Sub(&dir.x, t->pos, &start.x);
    for (i = 0, dy = &dir.y; i < 3; i++) {
        q = quads.v[i];
        q2 = q + 6;
        q1 = q + 3;
        if (get_triangle_normal(q, q1, q2, &normal.x) != 1) {
            continue;
        }
        if (flvecInnerProduct(&normal.x, &dir.x) >= 0.0f) {
            continue;
        }
        Vec3_Sub(&rel.x, q, &start.x);
        along = flvecInnerProduct(&rel.x, &normal.x);
        den = flvecInnerProduct(&dir.x, &normal.x);
        hit.x = start.x + dir.x * along / den;
        hit.y = start.y + *dy * along / den;
        hit.z = start.z + dir.z * along / den;
        if (dir.x != 0.0f) {
            at = (hit.x - start.x) / dir.x;
        } else if (*dy != 0.0f) {
            at = (hit.y - start.y) / *dy;
        } else {
            at = (hit.z - start.z) / dir.z;
        }
        if (at <= 0.0f || !(at <= 1.0f)) {
            continue;
        }
        if (NormalClipCheckF3(q, q1, q2, &hit.x) != 0 || NormalClipCheckF3(q1, q + 9, q2, &hit.x) != 0) {
            Vec3_Scale(&normal.x, &normal.x, 20.0f);
            func_003404F0(t->pos, &hit.x, &normal.x);
            return;
        }
    }
}

/* Every 60 frames while idle and every 15 otherwise, spawns an effect, fires a shot from bone 3 and requests a sound.
   File 1 only. */
void Moth_EmitEffectAndShot(Thing *t) {
    Moth *moth = (Moth *)t;
    s32 mode;
    s32 timer;

    timer = t->act[0];
    switch (timer) {
    case 1:
        if (t->act[1] > 0) {
            mode = 0;
            timer = 15;
        } else {
            mode = 0;
            timer = 60;
        }
        break;
    case 2:
    case 3:
        mode = 1;
        timer = 15;
        break;
    default:
        return;
    }
    if (--moth->effectTimer <= 0) {
        moth->effectTimer = timer;
        Effect_Spawn82Cluster(t, mode);
        Shot_Create(t, t->mtx, ((Mat44 **)t->model->blockTable)[3]->m[3], t->rot, 5, 0);
        request_spatial_actor_sound_bank12(t, 8, 0);
    }
}
