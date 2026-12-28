/* FILE 1 ONLY | game > enemies > type 30 > type_30_7_f1.c */
/* GAME.BIN (File 1): actor setup and drop routines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

/* Four floats copied as one value. */
typedef struct {
    f32 v[4];
} Vec4f;

/* The members of an enemy that object.h does not name yet: its alignment mode (0xBA3), the look bytes or previous
   action at 0xBE8, its targets' metrics with the row and column in use, its saved state (0xC2B), its flags (0xC94),
   the wall point and normal it moves onto and the surface it drops to. */
typedef struct {
    u8 pad0[0xAC];
    f32 fallSpeed;           /* 0xAC */
    u8 padB0[0xD0 - 0xB0];
    f32 gravity;             /* 0xD0 */
    u8 padD4[0x551 - 0xD4];
    s8 unk551;               /* 0x551 */
    u8 unk552;               /* 0x552 */
    s8 unk553;               /* 0x553 */
    u8 pad554[VER(0xBA3, 0xBA3) - VER(0x554, 0x554)];
    u8 alignMode;            /* 0xBA3 */
    u8 padBA4;
    s8 unkBA5;               /* 0xBA5 */
    u8 padBA6[0xBE8 - 0xBA6];
    u8 look[4];              /* 0xBE8 */
    u8 padBEC[0xBF8 - 0xBEC];
    s16 metric[2][10];       /* 0xBF8 */
    u8 padC20[0xC25 - 0xC20];
    u8 metricRow;            /* 0xC25 */
    u8 metricCol;            /* 0xC26 */
    u8 unkC27;               /* 0xC27 */
    u8 padC28[0xC2B - 0xC28];
    u8 unkC2B;               /* 0xC2B */
    u8 padC2C[0xC36 - 0xC2C];
    s8 unkC36;               /* 0xC36 */
    u8 padC37[0xC40 - 0xC37];
    f32 dropHeight;          /* 0xC40 */
    u8 padC44[0xC70 - 0xC44];
    Vec4f unkC70;            /* 0xC70 */
    u8 padC80[0xC89 - 0xC80];
    s8 unkC89;               /* 0xC89 */
    s8 unkC8A;               /* 0xC8A */
    u8 padC8B[0xC94 - 0xC8B];
    u32 flags;               /* 0xC94 */
    u8 padC98[0xCE8 - 0xC98];
    s8 unkCE8;               /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;               /* 0xCFC */
    u8 padCFD[0xD00 - 0xCFD];
    f32 hitNormal[3];        /* 0xD00 */
    union {
        f32 hitPoint[3];
        u8 unkD0C[2];
    } uD0C;                  /* 0xD0C */
    u8 padD18[0xD2C - 0xD18];
    f32 surfaceOfs;          /* 0xD2C */
    u8 padD30;
    s8 unkD31;               /* 0xD31 */
} ActorView;
extern s32 D_0023AC38[];
extern s32 D_0023AC3C[];
extern u8 gEnemySetTimer[];
extern Vec4f *D_0023AC40[];
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(DrawObjFull *o, s16 motion, f32 start, f32 blend);
void Enemy30_SetStepTimers();
void Enemy_ForgetTargets();
void func_00340310(s16 x, s16 y, s16 z, f32 *m);
void *memset(void *p, s32 c, u32 n);
f32 read_category_resource_float_at_bba_index(DrawObjFull *o);

Vec4f D_006DBE20 = { { 0.0f, 0.0f, 10.0f, 30.0f } };

#include "hit_shapes.h"

ShadowDef D_006DBDB0 = {
    HIT_SHAPE_SPHERE, 30, { 3, NO_BONE }, { NO_BONE, NO_BONE },
};

typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;

ActorHitSphere D_006DBDF0[] = {
    { { 0.0f, 0.0f, 0.0f }, 20.0f, 3 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

/* Sets up a 0x60BD20-group actor: its rotation matrix, shadow, collision and look state and the scale of its category,
   then action 1 when its saved state is set, else hidden in action 5.
   File 1 only. */
void initialize_actor_60bd20(DrawObjFull *o) {
    ActorView *v = (ActorView *)o;
    f32 scale;

    func_00340310(o->unk90, o->unk92, o->unk94, (f32 *)o->unk50);
    o->visible = 1;
    v->unk553 = 1;
    o->moveScale = 1.0f;
    FIELD(o, u8, ENM(0xC80)) = 0;
    o->motion = -1;
    o->unk1A8 = D_0023AC38[0];
    o->unk1D8 = D_0023AC3C[0];
    v->unkC70 = *D_0023AC40[0];
    *(Vec4f *)&o->unk1AC = v->unkC70;
    *(Vec4f *)&o->unk1BC = *(Vec4f *)&o->unk1AC;
    v->flags |= 0x201;
    o->collMask = 0x20FFFF;
    *(s32 *)o->unk194 = 0;
    v->unk551 = 3;
    v->unk552 = 0xB;
    v->unkCE8 = 0;
    v->unkCFC = 0;
    memset(v->look, 0, 4);
    memset(&o->timer0, 0, 8);
    v->uD0C.unkD0C[0] = 0;
    v->uD0C.unkD0C[1] = 0;
    gEnemySetTimer[o->character] = 0xFF;
    scale = read_category_resource_float_at_bba_index(o);
    o->scale[2] = scale;
    o->scale[1] = scale;
    o->scale[0] = scale;
    v->unkC27 = 0;
    if (v->unkC2B != 0) {
        o->act[0] = 1;
        o->act[1] = 1;
        v->unkC2B = 1;
    } else {
        o->act[0] = 5;
        o->act[1] = 0;
        v->unkC2B = 0;
        o->visible = 0;
    }
    configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0, 0.0f, 0.0f);
    o->act[2] = 0;
    o->act[3] = 0;
    Enemy_ForgetTargets(o);
    Enemy30_SetStepTimers(o);
    v->unkC36 = 1;
}
