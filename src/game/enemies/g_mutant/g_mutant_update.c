/* BOTH GAMES | game > enemies > g mutant > g_mutant_update.c */
/* G-Mutant (type 29): per-frame update. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
void GMutant_Update(Thing *t);
#include "g_mutant_swell_joints.h"

#define gGMutantActions VER_LABEL(D_006E04E0, D_00721240)

typedef struct {
    s16 r[4];
} Rot4;

typedef struct {
    u8 pad0[0x116];
    u8 unk116;                              /* 0x116 */
    u8 pad117[0x13F - 0x117];
    u8 unk13F;                              /* 0x13F */
    u8 pad140[ENM_VER(0xBCC, 0xBE4) - 0x140];
    f32 unkBCC;                             /* 0xBCC / 0xBE4 */
    f32 unkBD0;                             /* 0xBD0 / 0xBE8 */
    f32 targetDist;                         /* 0xBD4 / 0xBEC */
    u8 padBD8[ENM_VER(0xC26, 0xC43) - (ENM_VER(0xBCC, 0xBE4) + 12)];
    u8 unkC26;                              /* 0xC26 / 0xC43 */
    u8 padC27[ENM_VER(0xC30, 0xC4E) - (ENM_VER(0xC26, 0xC43) + 1)];
    s16 unkC30;                             /* 0xC30 / 0xC4E */
    u8 padC32[ENM_VER(0xC82, 0xC9E) - (ENM_VER(0xC30, 0xC4E) + 2)];
    u8 unkC82;                              /* 0xC82 / 0xC9E */
    u8 padC83[ENM_VER(0xC8C, 0xCA8) - (ENM_VER(0xC82, 0xC9E) + 1)];
    s32 unkC8C;                             /* 0xC8C / 0xCA8 */
    u8 padC90[ENM_VER(0xD08, 0xD20) - (ENM_VER(0xC8C, 0xCA8) + 4)];
    s32 unkD08;                             /* 0xD08 / 0xD20 */
    u8 padD0C[ENM_VER(0xD10, 0xD28) - (ENM_VER(0xD08, 0xD20) + 4)];
    s16 unkD10;                             /* 0xD10 / 0xD28 */
    u8 padD12[ENM_VER(0xD14, 0xD2C) - (ENM_VER(0xD10, 0xD28) + 2)];
    s16 unkD14;                             /* 0xD14 / 0xD2C */
    u8 padD16[ENM_VER(0xD18, 0xD30) - (ENM_VER(0xD14, 0xD2C) + 2)];
    s16 unkD18;                             /* 0xD18 / 0xD30 */
    u8 padD1A[ENM_VER(0xD21, 0xD39) - (ENM_VER(0xD18, 0xD30) + 2)];
    u8 unkD21;                              /* 0xD21 / 0xD39 */
    u8 unkD22;                              /* 0xD22 / 0xD3A */
    u8 padD23[ENM_VER(0xD25, 0xD3D) - (ENM_VER(0xD21, 0xD39) + 2)];
    u8 unkD25;                              /* 0xD25 / 0xD3D */
    u8 unkD26;                              /* 0xD26 / 0xD3E */
    u8 padD27[ENM_VER(0xD29, 0xD41) - (ENM_VER(0xD25, 0xD3D) + 2)];
    s8 unkD29;                              /* 0xD29 / 0xD41 */
    s8 unkD2A;                              /* 0xD2A / 0xD42 */
} GMutantUpdView;

extern Thing *D_0023BF28;
extern f32 D_0023BF20;
extern s16 gLoopIndex;
extern u8 D_0023AD08[4];
extern void (*gGMutantActions[])(Thing *);
extern DrawObjFull gPlayers[];
extern u8 gFrameStep;

f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void Enemy_DecayKnockDown(Thing *t);
void GMutant_NextStaggerMotion(Thing *t);
void Enemy_UpdatePlayerInterest(Thing *t, f32 a, s32 b, f32 c, s32 d);
void GMutant_TakeHit(Thing *t);
void GMutant_RunPendingCues(Thing *t);
void GMutant_MoveByMotionStep(Thing *t);
void *memset(void *p, s32 c, u32 n);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void GMutant_StepBoneRecoil(Thing *t);
s32 GMutant_CanAct(Thing *t);
s8 GMutant_LookBehind(Thing *t);
s32 GMutant_IsOneWaiting(void);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
s32 GMutant_MoveWaitingOne(f32 *pos, s16 yaw, s32 mode);
void Effect_SpawnFloorBurst(Thing *t, f32 *pos, s32 mode);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);
void GMutant_SendAction(Thing *t);

void GMutant_Attack();
void GMutant_Dead();
void GMutant_FollowTarget();
void GMutant_GlideToSentPose();
void GMutant_Hurt();
void GMutant_Init();
void GMutant_Move();

#ifdef VERSION_F2
/* Actions. */
void (*D_00721240[7])(Enemy *) = {
    (void (*)(Enemy *))GMutant_Init, (void (*)(Enemy *))GMutant_Move, (void (*)(Enemy *))GMutant_Attack,
    (void (*)(Enemy *))GMutant_Hurt, (void (*)(Enemy *))GMutant_Dead, (void (*)(Enemy *))GMutant_FollowTarget,
    (void (*)(Enemy *))GMutant_GlideToSentPose,
};
#else
/* Actions. */
void (*D_006E04E0[7])(Enemy *) = {
    (void (*)(Enemy *))GMutant_Init, (void (*)(Enemy *))GMutant_Move, (void (*)(Enemy *))GMutant_Attack,
    (void (*)(Enemy *))GMutant_Hurt, (void (*)(Enemy *))GMutant_Dead, (void (*)(Enemy *))GMutant_FollowTarget,
    (void (*)(Enemy *))GMutant_GlideToSentPose,
};
#endif

#ifndef VERSION_F2
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;
} ThingMotion6;

typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;
#endif

#ifndef VERSION_F2
/* G mutant, type 29. */
ThingMotion6 D_006DF5E0[34] = {
    { 0, 0, 100 }, { 0, 0, 105 }, { 0, 0, 110 }, { 0, 0, 115 },
    { 0, 0, 120 }, { 0, 0, 121 }, { 0, 0, 104 }, { 1, 0, 200 },
    { 2, 0, 201 }, { 0, 0, 300 }, { 0, 0, 301 }, { 0, 0, 302 },
    { 0, 0, 303 }, { 0, 0, 304 }, { 0, 0, 305 }, { 0, 0, 306 },
    { 0, 0, 307 }, { 0, 0, 317 }, { 0, 0, 310 }, { 0, 0, 319 },
    { 0, 0, 312 }, { 0, 0, 323 }, { 0, 0, 316 }, { 0, 0, 101 },
    { 0, 0, 102 }, { 0, 0, 103 }, { 0, 0, 320 }, { 0, 0, 321 },
    { 0, 0, 322 }, { 0, 0, 313 }, { 0, 0, 314 }, { 0, 0, 315 },
    { 0, 0, 318 }, { 0, 0, 311 },
};

CategoryMot12F1 D_006DF6F0[79] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 102, 102 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 103, 103 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 104, 104 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 105, 105 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 152, 152 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 153, 153 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 154, 154 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 155, 155 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 156, 156 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 157, 157 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 158, 158 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 159, 159 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 160, 160 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 161, 161 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 162, 162 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 163, 163 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 164, 164 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 165, 165 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 166, 166 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 167, 167 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 168, 168 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 169, 169 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 170, 170 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 171, 171 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 172, 172 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 173, 173 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 174, 174 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 318, 318 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 319, 319 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 320, 320 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 314, 314 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 315, 315 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 322, 322 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 324, 324 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 312, 312 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 313, 313 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 316, 316 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 323, 323 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 325, 325 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 321, 321 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 250, 250 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 251, 251 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 252, 252 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 253, 253 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 254, 254 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 255, 255 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 256, 256 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 400, 400 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 401, 401 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 402, 402 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 403, 403 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 404, 404 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 405, 405 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 406, 406 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 500, 500 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 501, 501 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 502, 502 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 504, 504 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 504, 504 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 510, 510 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 511, 511 },
};
#endif

/* Runs the G-Mutant for a frame: refreshes its target distance and player interest, runs its current action and frame
   cues, swells its joints, spawns a waiting G-Larva on its timer, plays queued sounds, and sends its action online.
   Both games. */
void GMutant_Update(Thing *t) {
    GMutantUpdView *g = (GMutantUpdView *)t;
    s16 ang[4];
    s8 behind;
    u8 slot;
    u8 joint;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    g->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x201;
    if ((D_0023BF28 = t->target) != NULL) {
        g->targetDist = Thing_GetPlayerDistance(t, (s8)D_0023BF28->kind);
    }
    Enemy_DecayKnockDown(t);
    GMutant_NextStaggerMotion(t);
    if (t->act[0] != 3 && t->act[0] != 4) {
        Enemy_UpdatePlayerInterest(t, g->unkBCC, g->unkC8C, g->unkBD0, 0x35);
    }
    if (t->act[0] != 0 && t->act[0] != 4 && g->unk13F != 0) {
        GMutant_TakeHit(t);
    }
    if (g->unkC30 != 0) {
        D_0023BF20 = 1.5f;
    } else {
        D_0023BF20 = 1.0f;
    }
    gGMutantActions[t->act[0]](t);
    g->unkD22 = g->unkD21;
    GMutant_RunPendingCues(t);
    if (g->unkC82 == 0) {
        GMutant_MoveByMotionStep(t);
    } else {
        memset((u8 *)t + 0xC0, 0, 0xC);
    }
    enqueue_work_pointer_with_tags2_7(t);
    GMutant_StepBoneRecoil(t);
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    for (gLoopIndex = 0; gLoopIndex < 0x16; gLoopIndex++) {
        GMutant_SwellJoint(t, (u8)gLoopIndex);
    }
    if (GMutant_CanAct(t) && t->act[0] != 3 && t->act[0] != 4) {
        behind = GMutant_LookBehind(t);
        if (--g->unkD10 <= 0) {
            if ((s8)GMutant_IsOneWaiting() == 0) {
                g->unkD10 = g->unkD18;
            } else {
                g->unkD21 |= 4;
                g->unkD10 = g->unkD18;
                g->unkD25 = random_number(1) & 3;
                if (behind < 0) {
                    g->unkD26 = g->unkC26;
                }
                t->tellOthers = 0x12;
            }
        }
    }
    slot = D_0023AD08[g->unkD25];
    D_00710100[slot].stopFlag = 1;
    D_00710100[slot].stepIdx = 0;
    Geom_PitchAndHeadingTo(ang, gPlayers[g->unkD26].pos, t->pos);
    joint = D_006E06A0[slot].joint;
    if (g->unkD29 != 0 && --g->unkD29 <= 0) {
        GMutant_MoveWaitingOne(&((FlBone **)t->model->blockTable)[joint]->world[3][0], ang[1], 1);
        g->unkD08 = 5;
        g->unkD14 = 20 / gFrameStep;
    }
    if (g->unkD2A != 0 && --g->unkD2A <= 0) {
        Effect_SpawnFloorBurst(t, &((FlBone **)t->model->blockTable)[joint]->world[3][0], 1);
    }
    if (g->unk116 != 0) {
        g->unkD08 = 11;
        g->unkD14 = 2 / gFrameStep;
    }
    if (g->unkD14 != 0 && --g->unkD14 <= 0) {
        request_spatial_actor_sound_bank12(t, g->unkD08, 0);
        if (g->unkD08 == 5 || g->unkD08 == 2) {
            request_spatial_actor_sound_bank12(t, 6, 0);
        }
        g->unkD14 = 0;
    }
    if (g->unkC30 != 0) {
        if (--g->unkC30 == 0) {
            if (t->act[0] == 2) {
                g->unkC30 = 1;
            }
        }
    } else {
        t->enemyFlags &= ~0x20;
    }
#ifdef VERSION_F2
    FIELD(t, u8, 0xBCC) = FIELD(t, u8, 0xC54);
#endif
    GMutant_SendAction(t);
}
