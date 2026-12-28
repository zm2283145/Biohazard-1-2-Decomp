/* BOTH GAMES | game > enemies > queen leech > queen_leech.c */
/* Queen leech (type 19), both games: a boss that watches from one place, attacks with its mouth, spits shots and
   moves a tail.
 *
 * QueenLeech_Update runs one function per action, and that calls the step in act[1]:
 *   Action 1, waiting and watching (QueenLeech_RunMovingAction): 0 and 1 WaitIdleStep, 2 AlertStep, 3 WatchTargetStep,
 *     4 WatchPlayersStep, 5 EnterAttackStep, 6 the step that watches the players while it is invulnerable
 *     (in queen_leech_helpers_f1.c and queen_leech_helpers_f2.c).
 *   Action 2, attacking (QueenLeech_RunAttackAction): 0 AttackWithWindupStep, 1 and 3 AttackStep, 2 SpitStep.
 *   Action 3, hurt (QueenLeech_RunHurtAction): 2 StaggerStep (queen_leech_stagger_and_glide.c), the others
 *     QueenLeech_Flinch (queen_leech_flinch.c).
 *   Action 4, dying: QueenLeech_PlayDeath. Action 5, gliding back to its saved place: QueenLeech_GlideToSavedSpotStep.
 * QueenLeech_ChooseStep, QueenLeech_TryAttack and QueenLeech_PickAttackByDistance decide what it does next;
 * QueenLeech_AnswerHit decides how it reacts to a hit. */

#include "common.h"
#include "thing.h"
#include "ver.h"
#include "object.h"
#include "script.h"
#include "gamedecl.h"
#include "actord.h"
#include "enemy_ai.h"
#include "hit_shapes.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#endif

/* How one joint of the leech sways: its phase, the angles it is at, its speed and acceleration, and the bone it
   turns. */
typedef struct {
    u8 phase;
    s8 delay;
    Rot4 angles;
    Rot4 speed;
    Rot4 acceleration;
    u8 bone;
    u8 pad1B;
} JointSwing;

extern JointSwing D_00720130[16];
extern void (*jtbl_006FB890[])(Thing *t);
extern void (*jtbl_006FB8B0[])(Thing *t);
extern void (*jtbl_006FB8C0[])(Thing *);
extern s16 D_006FBA98[16];
void QueenLeech_StartMotion(Thing *t, s32 motion, u32 blend, s32 unused, f32 start);
void QueenLeech_ChooseNext(Thing *t, s32 mode);
void QueenLeech_PickRandomAction(Thing *t);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 gate_related_actor_admission_by_room_owner_authority_candidate(f32 range, Thing *t, s32 a, s32 b, s32 c);
s32 Enemy_IsRunByThisMachine(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);

typedef struct {
    s16 frame;
    u16 pad[2];
} MotionRow;

extern MotionRow D_006FBA74[];
extern u8 D_0023AFE8[8];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

extern s16 D_0023AFF0[4];
u8 QueenLeech_PickAttackByDistance(Thing *t, f32 dist);

void QueenLeech_AttackStep(Enemy *t);
void QueenLeech_AttackWithWindupStep(Enemy *t);
void QueenLeech_SpitStep(Enemy *t);

/* Attacks. */
void (*jtbl_006FB8B0[4])(Enemy *t) = {
    (void (*)(Enemy *t))QueenLeech_AttackWithWindupStep, (void (*)(Enemy *t))QueenLeech_AttackStep,
    (void (*)(Enemy *t))QueenLeech_SpitStep, (void (*)(Enemy *t))QueenLeech_AttackStep,
};

EffectOffset D_006FB8E0[8] = {
    { 30, -170}, {-25, -150}, { 40, -130}, {-28, -160},
    {-42, -180}, { 37, -175}, {-30, -190}, { 28, -245},
};

/* QueenLeech_ChooseStep selects a pair of rows by motion, then uses the
   second row of that pair when a player is within reach. */
u8 D_006FB900[4][8] = {
    {0, 0, 0, 0, 4, 4, 4, 4},
    {3, 3, 3, 3, 3, 3, 3, 3},
    {4, 4, 4, 4, 4, 4, 4, 4},
    {4, 4, 4, 4, 4, 4, 4, 0},
};

void QueenLeech_AlertStep(Enemy *t);
void QueenLeech_EnterAttackStep(Enemy *t);
void QueenLeech_Flinch();
void QueenLeech_GlideToSavedSpotStep();
void QueenLeech_Init(Enemy *t);
void QueenLeech_PlayDeath(Enemy *t);
void QueenLeech_RunAttackAction(Enemy *t);
void QueenLeech_RunHurtAction(Enemy *t);
void QueenLeech_RunMovingAction(Enemy *t);
void QueenLeech_StaggerStep();
void QueenLeech_WaitIdleStep(Enemy *t);
void QueenLeech_WatchPlayersInvulnerable();
void QueenLeech_WatchPlayersStep(Enemy *t);
void QueenLeech_WatchTargetStep(Enemy *t);

/* Actions. */
void (*D_006FB870[6])(Enemy *t) = {
    (void (*)(Enemy *t))QueenLeech_Init, (void (*)(Enemy *t))QueenLeech_RunMovingAction,
    (void (*)(Enemy *t))QueenLeech_RunAttackAction, (void (*)(Enemy *t))QueenLeech_RunHurtAction,
    (void (*)(Enemy *t))QueenLeech_PlayDeath, (void (*)(Enemy *t))QueenLeech_GlideToSavedSpotStep,
};

/* Movement. */
void (*jtbl_006FB890[7])(Enemy *t) = {
    (void (*)(Enemy *t))QueenLeech_WaitIdleStep, (void (*)(Enemy *t))QueenLeech_WaitIdleStep,
    (void (*)(Enemy *t))QueenLeech_AlertStep, (void (*)(Enemy *t))QueenLeech_WatchTargetStep,
    (void (*)(Enemy *t))QueenLeech_WatchPlayersStep, (void (*)(Enemy *t))QueenLeech_EnterAttackStep,
    (void (*)(Enemy *t))QueenLeech_WatchPlayersInvulnerable,
};

/* After a hit. */
void (*jtbl_006FB8C0[7])(Enemy *) = {
    (void (*)(Enemy *))QueenLeech_Flinch, (void (*)(Enemy *))QueenLeech_Flinch,
    (void (*)(Enemy *))QueenLeech_StaggerStep, (void (*)(Enemy *))QueenLeech_Flinch,
    (void (*)(Enemy *))QueenLeech_Flinch, (void (*)(Enemy *))QueenLeech_Flinch, (void (*)(Enemy *))QueenLeech_Flinch,
};

u32 D_006FBAB0[8] = {
    0x000000CAU, 0x00CB0000U, 0x00000000U, 0x000000D2U, 0x00D30000U, 0x00000000U, 0x000000D4U, 0x00C90000U,
};

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;
} ThingMotion6;

/* Queen Leech, type 19. */
ThingMotion6 D_006FBA70[10] = {
    { 0, 0, 100 }, { 0, 0, 101 }, { 0, 0, 102 }, { 0, 0, 103 },
    { 0, 0, 104 }, { 0, 0, 110 }, { 0, 0, 111 }, { 0, 0, 112 },
    { 0, 0, 200 }, { 0, 0, 201 },
};

#ifndef VERSION_F2
extern Vec4f *D_0023AC00[];
extern Vec4f*D_006DE9A0[];
extern unsigned char D_0023A7E0[];
extern unsigned char D_0023A7E4[];
extern unsigned char D_0023A848[];
extern unsigned char D_0023A920[];
extern unsigned char D_0023AAD8[];
extern unsigned char D_0023AB18[];
extern unsigned char D_0023AB28[];
extern unsigned char D_0023AB60[];
extern unsigned char D_0023AB70[];
extern unsigned char D_0023AC28[];
extern unsigned char D_0023AC40[];
extern unsigned char D_0023AC44[];
extern unsigned char D_0023AC70[];
extern unsigned char D_0023AC88[];
extern unsigned char D_0023ACA0[];
extern unsigned char D_0023ACAC[];
extern unsigned char D_0023ACD4[];
extern unsigned char D_0023AFD4[];
extern unsigned char D_0023B008[];
extern unsigned char D_0023B014[];
extern unsigned char D_0023B098[];
extern unsigned char D_0023B0C8[];
extern unsigned char D_0023B0F0[];
extern unsigned char D_006DF6E0[];
extern unsigned char D_006E04D0[];
extern unsigned char D_00707E80[];
#endif
extern unsigned char gDefaultEnemyDraw[];
#ifdef VERSION_F2
extern Vec4f *D_0023AC00[];
extern unsigned char D_002496F8[];
extern unsigned char D_00249700[];
extern unsigned char D_00249AE8[];
extern unsigned char D_00249B00[];
extern unsigned char D_00249B10[];
extern unsigned char D_0023AB70[];
extern unsigned char D_0023AC28[];
extern unsigned char D_0023AC40[];
extern unsigned char D_00249C3C[];
extern unsigned char D_00249C70[];
extern unsigned char D_00249CA8[];
extern unsigned char D_00249CC0[];
extern unsigned char D_00249CCC[];
extern unsigned char D_00249D08[];
extern unsigned char D_0024A008[];
extern unsigned char D_0024A070[];
extern unsigned char D_0024A078[];
extern unsigned char D_0024A3FC[];
extern unsigned char D_0024A608[];
extern unsigned char D_0071A090[];
extern unsigned char D_0071F920[];
extern unsigned char D_00720A40[];
extern unsigned char D_006E04D0[];
extern unsigned char D_0073C500[];
extern unsigned char D_0073E250[];
extern unsigned char D_0074CC00[];
#endif

#ifdef VERSION_F2
Vec4f **gEnemyDrawValues[68] = {
    (Vec4f **)D_00249CCC, (Vec4f **)D_006E04D0, (Vec4f **)D_00249CC0, (Vec4f **)D_002496F8,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_00249C70, (Vec4f **)D_0024A070, (Vec4f **)D_0073E250,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_00249700, (Vec4f **)D_00249AE8, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_00249C3C, (Vec4f **)D_006E04D0, (Vec4f **)D_00720A40,
    (Vec4f **)D_0024A008, (Vec4f **)D_0023AC28, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_00249B10,
    (Vec4f **)D_0023AB70, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_0024A078,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_00249D08, (Vec4f **)D_0023AC40,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_00249CA8, (Vec4f **)D_0073C500, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_0071F920, (Vec4f **)D_006E04D0, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_0071A090, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)D_0074CC00, (Vec4f **)D_0024A608, (Vec4f **)D_00249B00, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_0024A3FC, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, D_0023AC00, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_00720A40,
    (Vec4f **)D_00249CC0, NULL, NULL,
};
#else
Vec4f **gEnemyDrawValues[64] = {
    (Vec4f **)D_0023ACAC, (Vec4f **)D_006E04D0, (Vec4f **)D_0023ACA0, (Vec4f **)D_0023A7E0,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_0023AC70, (Vec4f **)D_0023B098, (Vec4f **)D_0023B0F0,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_0023AB60, (Vec4f **)D_0023A848, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)D_0023A7E4, (Vec4f **)D_0023AAD8, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)D_0023AC44, (Vec4f **)D_006E04D0, (Vec4f **)D_006DF6E0, (Vec4f **)D_0023B008, (Vec4f **)D_0023AC28,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_0023AB28, (Vec4f **)D_0023AB70, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_0023B0C8, (Vec4f **)D_0023B014, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)D_0023ACD4, (Vec4f **)D_0023AC40, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_0023AC88,
    (Vec4f **)D_0023AFD4, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_006DE9A0,
    (Vec4f **)D_006E04D0, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)D_0023A920, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)D_00707E80, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)D_0023AB18, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, D_0023AC00,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw,
    (Vec4f **)gDefaultEnemyDraw, (Vec4f **)gDefaultEnemyDraw, NULL, NULL, NULL,
};
#endif

f32 gEnemySpeeds[32][3] = {
    { 0.3f, 0.3f, 0.3f },
    { 0.5f, 0.5f, 0.5f },
    { 0.8f, 0.8f, 0.8f },
    { 1.0f, 1.0f, 1.0f },
    { 1.2f, 1.2f, 1.2f },
    { 1.4f, 1.4f, 1.4f },
    { 1.6f, 1.6f, 1.6f },
    { 1.8f, 1.8f, 1.8f },
    { 0.7f, 0.7f, 1.0f },
    { 0.75f, 0.75f, 1.0f },
    { 0.8f, 0.8f, 1.0f },
    { 0.85f, 0.85f, 1.0f },
    { 0.9f, 0.9f, 1.0f },
    { 0.95f, 0.95f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 1.05f, 1.05f, 1.0f },
    { 1.1f, 1.1f, 1.0f },
    { 1.15f, 1.15f, 1.0f },
    { 1.2f, 1.2f, 1.0f },
    { 1.25f, 1.25f, 1.0f },
    { 1.3f, 1.3f, 1.0f },
    { 1.35f, 1.35f, 1.0f },
    { 1.4f, 1.4f, 1.0f },
    { 1.45f, 1.45f, 1.0f },
    { 1.5f, 1.5f, 1.0f },
    { 1.55f, 1.55f, 1.0f },
    { 0.3f, 0.3f, 1.0f },
    { 0.4f, 0.4f, 1.0f },
    { 0.5f, 0.5f, 1.0f },
    { 0.6f, 0.6f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
};

/* Runs the queen leech for one frame: its current action, the delay before its next sound and the swaying of its
   eight pairs of joints.
   Both games. */
void QueenLeech_Update(Thing *t) {
    LeechTail *v = (LeechTail *)t;
    JointSwing *joint;

    t->moveFlags = 0x10;
    t->tellOthers = 0;
    t->enemyFlags &= ~1;
    v->step3Phase = 0;
    t->noFloor = 1;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->rootMove[0] = t->rootMove[1] = t->rootMove[2] = 0.0f;
    if ((D_0023BF8C = t->target) != NULL) {
        t->targetDist = Thing_GetPlayerDistance(t, (s8)D_0023BF8C->kind);
    }
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
    if (t->act[0] != 0 && t->act[0] != 4 && t->hitPending) {
        QueenLeech_AnswerHit(t);
    }
    if (v->step0Timer > 0) {
        v->step0Timer--;
    }
    if (v->step2Timer > 0) {
        v->step2Timer--;
    }
    Enemy_DecayKnockDown(t);
    D_006FB870[t->act[0]](t);
    if (t->unkC82 == 0) {
        GMutant_MoveByMotionStep(t);
    } else {
        memset(t->vel, 0, 12);
    }
    if (v->soundTimer != 0 && --v->soundTimer <= 0) {
        request_spatial_actor_sound_bank12((DrawObjFull *)t, v->soundId, 0);
        v->soundTimer = 0;
    }
    enqueue_work_pointer_with_tags2_7(t);
    /* The odd joints swing independently. The preceding even joint mirrors each one. */
    if (t->act[0] != 4 && t->active) {
        for (D_0023BF94 = 1; D_0023BF94 < 16; D_0023BF94 += 2) {
            QueenLeech_StepJointSwing(t, D_0023BF94);
        }
        for (D_0023BF94 = 1; D_0023BF94 < 16; D_0023BF94 += 2) {
            joint = &D_00720130[D_0023BF94];
            apply_three_signed_angles_to_selected_model_node_matrix40((DrawObjFull *)t, joint->bone, joint->angles.v);
        }
        for (D_0023BF94 = 0; D_0023BF94 < 16; D_0023BF94 += 2) {
            joint = &D_00720130[D_0023BF94];
            joint->angles = joint[1].angles;
            joint->angles.v[0] = -joint->angles.v[0];
            joint->angles.v[1] = -joint->angles.v[1];
            joint->angles.v[2] = -joint->angles.v[2];
            apply_three_signed_angles_to_selected_model_node_matrix40((DrawObjFull *)t, joint->bone, joint->angles.v);
        }
    }
#ifdef VERSION_F2
    t->params[8] = *(u8 *)&t->tellOthers;
#endif
    QueenLeech_SendActionOnline(t);
    if (t->act[0] != 4) {
        t->pos[1] = 20.0f + v->floorHeight;
    }
    D_0071A04C[t->set].hp = t->hp;
}

/* Sets the queen leech up: it picks its first target and starts in its pose and colours, 20 units above the floor.
   Both games. */
void QueenLeech_Init(Thing *t) {
    LeechTail *v = (LeechTail *)t;
    u8 kind;
    DrawObjFull *actor;
    u8 player;

    if (t->hp <= 0) {
        t->visible = 0;
        t->act[0] = 4;
        t->act[1] = 0;
        /* Both stores go to the same substep in each game. */
        t->act[2] = 99;
        t->act[2] = 99;
        return;
    }
    actor = (DrawObjFull *)t;
    set_push_wall(0, &actor);
    player = Enemy_FindFirstPlayerInPlay(t);
    t->target = D_0023BF8C = &gPlayers[player];
    t->targetIndex = D_0023BF8C->kind;
    t->targetDist = (f32)99999999;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    QueenLeech_ChooseStep(t);
    t->visible = 1;
    t->castsShadow = 0;
    t->enemyFlags |= 0x201;
    QueenLeech_StartMotion(t, 0, 0, 0, 0.0f);
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->unkC82 = 0;
    v->unkCF5 = 0;
    t->knockDown = 0;
    t->enemyFlags = 0;
#ifdef VERSION_F2
    v->step0Timer = 0;
    v->step2Timer = 0;
#endif
    t->nextNode = 0;
    t->node = 0;
    t->maxHp = t->hp;
    v->floorHeight = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
    t->pos[1] = 20.0f + v->floorHeight;
    for (D_0023BF94 = 0; D_0023BF94 < t->anims->per; D_0023BF94++) {
        t->motionTracks[D_0023BF94].unk1B = 0;
    }
    t->shadowDef = D_0023AFF8[0];
    t->hitShape = D_0023B000[0];
    t->unkC70 = **D_006F4CCC[0];
    *(Vec4f *)t->sphere = t->unkC70;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 12;
    t->lookBone = 0;
    D_0023BF98 = (DrawObjFull *)t;
    v->effectCount = random_number(0) & 0x7F;
    QueenLeech_InitTailSwing(t);
    construct_actor_attached_type32_effect_unless_definition_excludes_candidate(t, 0);
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
}

/* Action 1 (waiting and watching): runs the step in act[1].
   Both games. */
void QueenLeech_RunMovingAction(Thing *t) {
    jtbl_006FB890[t->act[1]](t);
}

/* Action 1, steps 0 and 1. Plays its waiting motion for a random time, then picks a new target; goes for a target
   that comes within range by picking a random attack.
   Both games. */
void QueenLeech_WaitIdleStep(Thing *t) {
    LeechTail *v = (LeechTail *)t;
    u8 motion;

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x3D;
    case 0:
        t->act[2] = 1;
        v->soundId = 3;
        v->soundTimer = 10 / gFrameStep;
        motion = D_0023AFD8[t->act[1]];
        t->timer1 = D_0023AFF0[random_number(1) & 3];
        t->timer1 /= gFrameStep;
        if ((u16)t->motionTracks[0].motion != D_006FBA74[motion].frame) {
            QueenLeech_StartMotion(t, D_0023AFD8[t->act[1]], 10, 0, 0.0f);
            return;
        }
        t->timer3 = 1;
        break;
    case 1:
        if (--t->timer1 <= 0) {
            QueenLeech_ChooseNext(t, 1);
        }
        if (Thing_PickTarget(t, 250) &&
            gate_related_actor_admission_by_room_owner_authority_candidate(1100.0f, t, (s32)D_0023BF8C, 0x2AA8, 0)) {
            QueenLeech_PickRandomAction(t);
            return;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
}

/* Action 1, step 2. Raises itself (motion 2, then 3) and picks a new target when its motion's mark comes; goes for
   a target that comes within range by picking a random attack.
   Both games. */
void QueenLeech_AlertStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x3D;
    case 0:
        t->act[2] = 1;
        if ((u16)t->motionTracks[0].motion != 0x66) {
            QueenLeech_StartMotion(t, 2, 0xA, 0, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            break;
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]) > 0) {
            t->act[2]++;
            QueenLeech_StartMotion(t, 3, 0xA, 0, 0.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
        if ((s8)t->motionTracks[0].event & 0x40) {
            QueenLeech_ChooseNext(t, 0);
        }
        if (Thing_PickTarget(t, 0xFA) != 0) {
            if (gate_related_actor_admission_by_room_owner_authority_candidate(1100.0f, t, (s32)D_0023BF8C, 0x2AA8,
                                                                               0) != 0) {
                QueenLeech_PickRandomAction(t);
                return;
            }
        }
        break;
    }
}

/* Action 1, step 3. Watches (motion 6) and picks a new target when it loses interest; goes for a target that comes
   within range by picking a random attack.
   Both games. */
void QueenLeech_WatchTargetStep(Thing *t) {
    LeechTail *v = (LeechTail *)t;

    if (((s16 *)t->interest)[t->targetIndex] < 0xFA) {
        QueenLeech_ChooseNext(t, 1);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
    case 0:
        t->act[2] = 1;
        v->soundId = 3;
        v->soundTimer = 0xA / gFrameStep;
        if (D_006FBA98[0] != (u16)t->motionTracks[0].motion) {
            QueenLeech_StartMotion(t, 6, 0xA, 0, 0.0f);
        }
        return;
    case 1:
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][1]);
        if (Thing_PickTarget(t, 0xFA) != 0) {
            if (gate_related_actor_admission_by_room_owner_authority_candidate(1100.0f, t, (s32)D_0023BF8C, 0x2AA8,
                                                                               0) != 0) {
                QueenLeech_PickRandomAction(t);
                return;
            }
        }
        break;
    }
}

/* Action 1, steps 4 and 6. Keeps its watching motion (2, then 3) going; when a player comes within 1100 it gets
   ready (step 5), else it attacks whatever target the room allows.
   Both games. */
void QueenLeech_WatchPlayersStep(Thing *t) {
    f32 speed;
    u8 player;

    if (t->act[1] == 6) {
        speed = 1.5f;
    } else {
        speed = gEnemySpeeds[t->speedRow][0];
    }
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->tellOthers = 0x40;
    case 0:
        if (t->act[1] == 6) {
            t->knockDown = 0;
        }
        switch ((u16)t->motionTracks[0].motion) {
        case 0x66:
            t->act[2] = 1;
            break;
        case 0x67:
            t->act[2] = 2;
            break;
        default:
            t->act[2] = 1;
            QueenLeech_StartMotion(t, 2, 10, 0, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        tick_actor_animation_tracks_candidate(t, speed);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, speed);
        if (t->motionTracks[0].event & 0x40) {
            player = QueenLeech_FindPlayerWithin(t, 1100.0f);
            switch (player) {
            case 0:
            case 0xFF:
                t->act[2]++;
                QueenLeech_StartMotion(t, 3, 10, 0, 0.0f);
                break;
            default:
                t->act[0] = 1;
                t->act[1] = 5;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                break;
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, speed);
        player = QueenLeech_FindPlayerWithin(t, 1100.0f);
        if (player != 0xFF && player != 0) {
            t->act[0] = 1;
            t->act[1] = 5;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        if (Thing_PickTarget(t, 250) &&
            gate_related_actor_admission_by_room_owner_authority_candidate(1100.0f, t, (s32)D_0023BF8C, 0x2AA8, 0)) {
            QueenLeech_PickRandomAction(t);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}

/* Action 1, step 5. Finishes the motion it is playing, then plays motion 7 (ready to strike) and attacks a player
   in reach; goes back to watching (step 4) when no player is within 1100.
   Both games. */
void QueenLeech_EnterAttackStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
    case 0:
        switch ((u16)t->motionTracks[0].motion) {
        case 0x66:
            if (tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]) > 0) {
                t->act[2] = 2;
                QueenLeech_StartMotion(t, 7, 10, 0, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else {
                t->act[2] = 1;
            }
            break;
        case 0x67:
            t->act[2] = 2;
            QueenLeech_StartMotion(t, 7, 10, 0, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            break;
        case 0x70:
            t->act[2] = 2;
            tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
            break;
        default:
            t->act[2] = 1;
            QueenLeech_StartMotion(t, 2, 10, 0, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            break;
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
        if (t->motionTracks[0].event & 0x40) {
            t->act[2]++;
            QueenLeech_StartMotion(t, 7, 10, 0, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
        Thing_PickTarget(t, 250);
        if (QueenLeech_TryAttack(t)) {
            return;
        }
        if ((u8)QueenLeech_FindPlayerWithin(t, 1100.0f) == 0) {
            t->act[0] = 1;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 2 (attacking): runs the step in act[1].
   Both games. */
void QueenLeech_RunAttackAction(Thing *t) {
    jtbl_006FB8B0[t->act[1]](t);
}

/* Action 2, step 0. Attacks with a wind-up (motion 12), then the strike motion; this attack starts a 6-second
   cooldown for itself.
   Both games. */
void QueenLeech_AttackWithWindupStep(Thing *t) {
    LeechTail *v = (LeechTail *)t;

    if (t->act[1] == 3) {
        v->step3Phase = 1;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->tellOthers = 0x4A;
    case 0:
        t->act[2]++;
        QueenLeech_StartMotion(t, 12, 10, 0, 0.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][2]);
        if (t->motionTracks[0].event & 0x40) {
            t->act[2]++;
            QueenLeech_StartMotion(t, D_0023AFE8[t->act[1]], 10, 0, 0.0f);
            v->soundId = 2;
            v->soundTimer = 10 / gFrameStep;
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            t->unkC37 = random_number(1) & 7;
        }
        return;
    case 2:
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][2]);
        if (t->motionTracks[0].event & 0x40) {
            if (t->act[1] == 0) {
                v->step0Timer = 360 / gFrameStep;
            }
            QueenLeech_ChooseNext(t, 0);
        }
        break;
    }
}

/* Action 2, steps 1 and 3. Attacks without a wind-up: plays the strike motion for its step and tells the others,
   then picks the next step when it ends.
   Both games. */
void QueenLeech_AttackStep(Thing *t) {
    LeechTail *v = (LeechTail *)t;
    u8 motion;

    if (t->act[1] == 3) {
        v->step3Phase = 1;
    }
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->act[2] = 0;
        t->tellOthers = 0x4A;
    case 0:
        t->act[2]++;
        if (t->act[1] == 3) {
            v->step3Phase = 2;
        }
        motion = D_0023AFE8[t->act[1]];
        if ((u16)t->motionTracks[0].motion == D_006FBA74[motion].frame) {
            tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][2]);
        } else {
            QueenLeech_StartMotion(t, motion, 0xA, 0, 0.0f);
        }
        v->soundId = 2;
        v->soundTimer = 0xA / gFrameStep;
        t->unkC37 = random_number(1) & 7;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][2]);
        if ((s8)t->motionTracks[0].event & 0x40) {
            if (t->act[1] == 0) {
                v->step0Timer = 0x168 / gFrameStep;
            }
            QueenLeech_ChooseNext(t, 0);
        }
        break;
    }
}

/* Action 2, step 2. Plays its motion and, at its 50th frame, fires four shots from one point of its body; when the
   motion ends it goes back to waiting and picks the next step.
   Both games. */
void QueenLeech_SpitStep(Thing *t) {
    LeechTail *v = (LeechTail *)t;
    s32 i;
    f32 *pos;

    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->act[2] = 0;
        t->tellOthers = 0x4A;
    case 0:
        t->act[2]++;
        QueenLeech_StartMotion(t, D_0023AFE8[t->act[1]], 10, 0, 0.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
        if (!(t->motionTracks[0].frame < 50.0f)) {
            t->act[2]++;
            pos = ((FlBone **)t->model->blockTable)[17]->world[3];
            pos[1] += 90.0f;
            pos[2] -= 90.0f;
            i = 0;
            do {
                Shot_Create((DrawObjFull *)t, t->mtx, pos, t->rot, VER(11, 6), i);
                i = (u8)(i + 1);
            } while (i < 4);
            v->effectCount++;
            v->effectCount &= 0x7F;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]) > 0) {
            v->step2Timer = 180 / gFrameStep;
            t->act[0] = 1;
            t->act[1] = D_0023AFE0[random_number(1) & 7];
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 3 (hurt): marks its enemy set as hurt, remembers who hurt it and runs the step in act[1].
   Both games. */
void QueenLeech_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    D_0023BF88 = t->partner;
    jtbl_006FB8C0[t->act[1]](t);
}

/* The queen leech plays its two death motions, moving to its final place in the second and setting off pairs of
   effects around it.
   Both games. */
void QueenLeech_PlayDeath(Thing *t) {
    f32 pos[3];
    f32 scale[3];
    u8 finished;
    s32 sound;
    s32 effect;

    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    D_0023BF88 = (Character *)t->partner;
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
        Player_CountHit(D_0023BF88);
        /* fall through */
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x46;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        t->hasGoal = 0;
#ifdef VERSION_F2
        t->rot[1] = -0x8000;
#endif
        t->hp = -1;
        D_0071A04C[t->set].hp = -1;
        t->timer0 = 90 / gFrameStep;
        t->pickup = random_number(1) & 7;
        t->timer3 = 1;
#ifndef VERSION_F2
        /* File 1 writes the set health again after the random choice. */
        D_0071A04C[t->set].hp = -1;
#endif
        QueenLeech_StartMotion(t, 13, 0, 0, 0.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        break;
    case 1:
        finished = 0;
        if (--t->timer0 <= 0) {
            finished = 1;
        }
        if (tick_actor_animation_tracks_candidate(t, D_00239D4C)) {
            finished = 1;
        }
        if (finished) {
            t->act[2]++;
            QueenLeech_StartMotion(t, 14, 10, 0, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
#ifndef VERSION_F2
            func_005457D0(0x13, 0);
#endif
            clear_push_wall(0);
            t->act[3] = 1;
            t->timer0 = 1;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, D_00239D4C);
        if (!(t->motionTracks[0].frame < 334.0f)) {
            t->act[2]++;
            t->moveFlags |= 7;
        }
        break;
    case 3:
        t->moveFlags |= 7;
        if (tick_actor_animation_tracks_candidate(t, D_00239D4C)) {
            t->act[2] = 99;
            t->visible = 0;
#ifndef VERSION_F2
            func_005457D0(0x13, 1);
#endif
            clear_push_wall(0);
        }
        break;
    default:
        t->moveFlags |= 7;
        break;
    }
    /* The timer at 0xC switches from the motion timeout to the delay before moving. */
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        if (--t->timer0 < 0) {
            t->act[3]++;
            t->moveFlags |= 7;
            t->pos[0] = 5800.0f;
            t->pos[1] = -950.0f;
            t->pos[2] = 4525.0f;
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        }
        break;
    default:
        t->moveFlags |= 7;
        break;
    }
    if (D_006FBA74[14].frame == (u16)t->motionTracks[0].motion) {
        if (!(t->motionTracks[0].frame < 160.0f) && t->motionTracks[0].frame <= 340.0f && --t->timer3 <= 0) {
            sound = 0;
            t->timer3 = (random_number(1) & 7) + 10;
            scale[0] = 2.0f;
            scale[1] = 2.0f;
            scale[2] = 2.0f;
            t->pickup &= 7;
            effect = t->pickup;
            pos[0] = t->pos[0] + D_006FB8E0[effect].x;
            pos[1] = 100.0f + t->pos[1];
            pos[2] = t->pos[2] + D_006FB8E0[effect].z;
            Effect_SpawnSurfaceEffectOnFloor(pos, scale, 1);
            Effect_SpawnSurfaceEffectOnFloor(pos, scale, 4);
            sound += random_number(1) & 1;
            request_spatial_actor_sound_bank12((DrawObjFull *)t, sound, 0);
            t->pickup++;
            if (t->pickup >= 7) {
                t->pickup = random_number(1) & 7;
            }
        }
        if (Enemy_TickEverySecond(t)) {
            t->tellOthers = 0x59;
        }
    }
}

/* The queen leech picks its next step from its target and the motion it is playing, trying an attack on a nearby
   player first.
   Both games. */
void QueenLeech_ChooseStep(Thing *t) {
    u8 row;
    u16 motion;

    if (test_actor_category_two_substate_forty_one_candidate(D_0023BF8C) ||
        Char_IsOutOfGame(D_0023BF8C, 0) || (D_0023BF8C->unkBA0 & 8)) {
        t->act[0] = 1;
        t->act[1] = 4;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        return;
    }
    if (D_006FBA74[10].frame == (u16)t->motionTracks[0].motion) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        return;
    }
    if (QueenLeech_TryAttack(t)) {
        return;
    }
    motion = t->motionTracks[0].motion;
    if ((u32)(motion - 0x66) <= 1U || motion == 0x70) {
        if (QueenLeech_FindPlayerWithin(t, 800.0f)) {
            row = 3;
        } else {
            row = 2;
        }
    } else {
        if (QueenLeech_FindPlayerWithin(t, 500.0f)) {
            row = 1;
        } else {
            row = 0;
        }
    }
    D_0023BF90 = random_number(1) & 7;
    t->act[0] = 1;
    t->act[1] = D_006FB900[row][D_0023BF90];
    t->act[2] = 0xFF;
    t->act[3] = 0;
}

/* Looks for one of the four players the actor can pick that is in the game and close enough, and enters the action
   chosen by QueenLeech_PickAttackByDistance with that player as its target.
   Both games. */
s32 QueenLeech_TryAttack(Thing *t) {
    s16 i;
    DrawObjFull *p;
    u8 r;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        p = &gPlayers[t->unkBB6[i]];
        if (p->status == VER(0x178, 0x1C8)) {
            continue;
        }
        if (Char_IsOutOfGame(p, 0) == 0) {
            r = QueenLeech_PickAttackByDistance(t, t->targetDist);
            if (r != 0xFF) {
                t->act[0] = 2;
                t->act[1] = r;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                t->targetIndex = i;
                t->target = &gPlayers[t->unkBB6[i]];
                return 1;
            }
        }
    }
    return 0;
}

/* Rates how far the target stands from the actor: returns the action step to take (1, 2 or 3), 0 when none or 0xFF
   when the target is too far (or the room does not allow it).
   Both games. */
u8 QueenLeech_PickAttackByDistance(Thing *t, f32 dist) {
    LeechTail *v = (LeechTail *)t;
    u16 motion;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0xFF;
    }
    if (t->pos[2] < 0xF14) {
        return 2;
    }
    if (!(dist <= 0x44C)) {
        return 0xFF;
    }
    motion = t->motionTracks[0].motion;
    if ((u32)(motion - 0x66) <= 1U || motion == 0x70) {
        if (dist <= 700.0f) {
            return 1;
        }
        if (dist <= 900.0f) {
            return 3;
        }
        return 0xFF;
    }
    if (v->step0Timer == 0 && dist <= 700.0f) {
        return 0;
    }
    if (v->step2Timer <= 0) {
        return 2;
    }
    return 0;
}

/* Works out how the queen leech answers a hit, writes its new health back to the room and picks how it reacts.
   Both games. */
s32 QueenLeech_AnswerHit(Thing *t) {
    LeechTail *v = (LeechTail *)t;
    u16 motion;
    u8 mode;
    s8 result;

    D_0023BF88 = Enemy_FindAttacker(t);
    t->partner = D_0023BF88;
    if (D_0023BF88->type == 0) {
        motion = t->motionTracks[0].motion;
        if ((u32)(motion - 0x66) <= 1U || motion == 0x70) {
            mode = classify_substate_eighty_bcd_modes_into_one_two_three_candidate(D_0023BF88);
            if (mode == 2 || mode == 0) {
                t->hitPending = 0;
                return 0;
            }
        }
    }
    result = Enemy_ApplyHitDamage(t, D_0023BF88, 1000);
    gHitEffects[t->hitKind](t, 0x13);
    D_0071A04C[t->set].hp = t->hp;
    clear_class_zero_actor_d2c_word_candidate(D_0023BF88);
    if (result == 1) {
        t->noHitTimer = 0xFF;
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Player_CountHit(D_0023BF88);
        return 0;
    }
    QueenLeech_ClearHitKind(t);
    v->response = Enemy_AddKnockDown(t);
    switch (t->hitStrength) {
    case 0:
        if (result == 2) {
            t->act[0] = 1;
            t->act[1] = 6;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return 1;
        }
        return 0;
    case 1:
        t->timer2 = 8 / gFrameStep;
        t->contactFlags |= 1;
        t->act[0] = 3;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (result == 2) {
            t->act[0] = 1;
            t->act[1] = 6;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        t->timer2 = 8 / gFrameStep;
        t->contactFlags |= 1;
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (result == 2) {
            t->act[0] = 1;
            t->act[1] = 6;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    default:
        t->act[1] = 0;
        break;
    }
    return 1;
}

/* When this console does not run the queen leech (another player's does), puts it in its waiting action with a
   random wait and returns 1; else returns 0.
   Both games. */
s32 QueenLeech_YieldToRoomOwner(Thing *t) {
    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->timer1 = D_0023AFF0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        return 1;
    }
    return 0;
}

/* Clears how it was hit when it is in one of its four watching motions.
   Both games. */
void QueenLeech_ClearHitKind(Thing *t) {
    u16 m;

    if (t->parts2[8] != 2) {
        m = t->motionTracks[0].motion;
        if (m == 0x66 || (u32)(m - 0xC8) <= 1U || m == 0xD3) {
            t->parts2[0] = 0;
        }
    }
}

/* Tells whether the queen leech has a saved place to glide back to.
   Both games. */
s32 QueenLeech_HasSavedPlace(u8 *o) {
    return FIELD(o, u8, VER(0xCC2, 0xCDA)) == 1;
}
