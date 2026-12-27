/* BOTH GAMES | game > sound > sound.c */
/* Sound. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "ver.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "vu0.h"

extern u16 gFrameCounter;          /* the frame counter */
void Enemy_SelectDoorModelAtFrame(s32 frame, Thing *t, f32 speed);
s32 Enemy_PlayVariedSoundAtFrame(s32 frame, Thing *t, s32 sound, s32 vary,
    f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
void crossing_gated_surface_audio_and_bank_one_variant_candidate(s32 frame, Thing *t, s32 kind, f32 speed);
void Enemy_SpawnFloorEffectAtFrame(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed);
void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range,
    f32 speed);
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);

/* The switches' keyframes (a value at a frame) and timed events. */
typedef struct {
    f32 v;
    s32 t;
} SwitchKey;

#define RPART(k) ((Mat44 *)(r + (k) * 0x40 + 0xB20))

/* A task (create_callback_task's) that turns room model `model` by the keyframes D_0023AB00 (with
   D_0023AB04's timing) while go is 1, then puts the model's matrix back. */
typedef struct {
    u8 unk0[6];
    u8 model;           /* 0x06 */
    u8 unk7;
    u8 state;           /* 0x08 */
    u8 unk9[3];
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    s16 go;             /* 0x10 */
    u8 unk12[0x30 - 0x12];
    Mat44 mtx;          /* 0x30 */
} TurnTask;

/* The room's animated textures and such (D_00470090). */
extern u8 D_00470090[0x6D40];
extern SwitchKey *D_0023AB00;
extern SwitchKey *D_0023AB04;
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void unbind_model_slot_and_clear_external_pose_pointer(u8 k);
void animate_z_rotation_child_using_split_curve_and_time_tables_candidate(TurnTask *t);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);

typedef struct {
    u8 unk0[VER(0xB20, 0xB20)];
    Mat44 pose[1];
} PoseTab;

#ifndef VERSION_F2
u32 D_006DA3C0[28] = {
    0x00000000U, 0x00000005U, 0xBE31919BU, 0x00000006U, 0xBFB2E1A4U, 0x00000008U, 0xBFE0C986U, 0x0000000BU,
    0xC0279731U, 0x0000000FU, 0xC0AA1A80U, 0x00000016U, 0xC14537AAU, 0x00000021U, 0xC1C86B80U, 0x00000031U,
    0xC21DBFDEU, 0x00000042U, 0xC230F8E2U, 0x00000048U, 0xC2401094U, 0x0000004FU, 0xC245E3B5U, 0x00000055U,
    0xC2480000U, 0x0000005AU, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006DA430[32] = {
    0x00000000U, 0x00000000U, 0xBEBA14ADU, 0x00000002U, 0xC020C964U, 0x00000005U, 0xC0466751U, 0x00000009U,
    0xC09FD2CEU, 0x0000000EU, 0xC121815AU, 0x00000015U, 0xC18C464AU, 0x0000001CU, 0xC1F97972U, 0x00000026U,
    0xC239E974U, 0x0000002FU, 0xC281DE5EU, 0x00000038U, 0xC2A710E0U, 0x00000042U, 0xC2B59336U, 0x00000049U,
    0xC2BFC4A4U, 0x0000004FU, 0xC2C66419U, 0x00000055U, 0xC2C80000U, 0x0000005AU, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006DA4B0[32] = {
    0xC2480000U, 0x00000005U, 0xC246A6E7U, 0x00000006U, 0xC23C2B60U, 0x00000007U, 0xC23A5289U, 0x0000000CU,
    0xC2319C07U, 0x00000016U, 0xC22734C4U, 0x0000001CU, 0xC217D004U, 0x00000022U, 0xC202C420U, 0x00000028U,
    0xC1DB97E1U, 0x0000002DU, 0xC15C6411U, 0x00000038U, 0xC0F883C7U, 0x0000003EU, 0xC05C8327U, 0x00000045U,
    0xBFA3AA2EU, 0x0000004CU, 0xBED23A08U, 0x00000055U, 0x80000000U, 0x0000005AU, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006DA530[36] = {
    0xC2C80000U, 0x00000000U, 0xC2C73F37U, 0x00000001U, 0xC2C1E0CCU, 0x00000002U, 0xC2BF86F4U, 0x00000009U,
    0xC2B68CFBU, 0x00000012U, 0xC2A86F4CU, 0x0000001AU, 0xC2932F2DU, 0x00000021U, 0xC278412DU, 0x00000027U,
    0xC24C6379U, 0x0000002CU, 0xC21BE28DU, 0x00000032U, 0xC1EA6A74U, 0x00000038U, 0xC18CA868U, 0x00000040U,
    0xC10B5B23U, 0x00000047U, 0xC00A5E2DU, 0x00000050U, 0xBED4C426U, 0x00000056U, 0x80000000U, 0x0000005AU,
    0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
};

SwitchKey *D_006DA5C0[4] = {
    (SwitchKey *)D_006DA3C0, (SwitchKey *)D_006DA430, (SwitchKey *)D_006DA4B0, (SwitchKey *)D_006DA530,
};

u32 D_006DA5D0[16] = {
    0x00000000U, 0x00000000U, 0xBE32B8C7U, 0x00000001U, 0xBE20D994U, 0x00000002U, 0x3C8EF998U, 0x00000005U,
    0x3D0EFAA4U, 0x00000006U, 0x00000000U, 0x00000008U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
};

u32 D_006DA610[32] = {
    0x00000000U, 0x00000000U, 0x3E32B8C7U, 0x00000002U, 0x3E0EFA1EU, 0x00000004U, 0x3E0E9574U, 0x00000008U,
    0x3E1F3FD9U, 0x0000000DU, 0x3E444674U, 0x00000010U, 0x3E81BE90U, 0x00000013U, 0x3EBA452CU, 0x00000016U,
    0x3F0A70D2U, 0x00000019U, 0x3F464DC2U, 0x0000001CU, 0x3F9E09ABU, 0x0000001FU, 0x3FC90FD8U, 0x00000020U,
    0x3FC54070U, 0x00000021U, 0x3FC5701EU, 0x00000022U, 0x3FC90FD8U, 0x00000023U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006DA690[20] = {
    0x00000000U, 0x00000000U, 0xBBC82E02U, 0x00000008U, 0xBBE4C0DFU, 0x0000000FU, 0xBBAB92C0U, 0x00000017U,
    0x00000000U, 0x0000001EU, 0x3BC82E02U, 0x00000026U, 0x3BE4C0DFU, 0x0000002DU, 0x3BAB92C0U, 0x00000034U,
    0x00000000U, 0x0000003CU, 0x00000000U, 0xFFFFFFFFU,
};

SwitchKey *D_006DA6E0[44] = {
    (SwitchKey *)D_006DA5D0, (SwitchKey *)D_006DA610, (SwitchKey *)D_006DA690, NULL, NULL, NULL,
    (SwitchKey *)0x3db2b884, (SwitchKey *)0x5, (SwitchKey *)0xbd567770, (SwitchKey *)0x8, (SwitchKey *)0x3d567770,
    (SwitchKey *)0xb, NULL, (SwitchKey *)0xf, NULL, (SwitchKey *)0xffffffff, NULL, NULL, (SwitchKey *)0x3d567770,
    (SwitchKey *)0x4, (SwitchKey *)0xbd7a365d, (SwitchKey *)0x6, (SwitchKey *)0x3c8ef998, (SwitchKey *)0x9,
    (SwitchKey *)0xbc0efbb1, (SwitchKey *)0xb, NULL, (SwitchKey *)0xf, NULL, (SwitchKey *)0xffffffff, NULL, NULL,
    NULL, NULL, (SwitchKey *)0xbcd67770, (SwitchKey *)0x1, (SwitchKey *)0xbc0efbb1, (SwitchKey *)0x2,
    (SwitchKey *)0xbc8ef998, (SwitchKey *)0x3, NULL, (SwitchKey *)0x6, NULL, (SwitchKey *)0xffffffff,
};
#endif

/* Plays the sounds of six motions of a related actor as their listed frames pass.
   File 1 only. */
void Sound_PlayMotionCrossings(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x6E:
        if (gGame.playFrames & 1) {
            Enemy_PlaySoundAtFrame(0xC, t, 0, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(0xC, t, 1, 0, speed);
        }
        Enemy_PlayVariedSoundAtFrame(0xC, t, 0, 1, speed);
        break;
    case 0x70:
        Enemy_PlaySoundAtFrame(0, t, 2, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x52, t, 3, 2, speed);
        break;
    case 0x12E:
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(2, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        break;
    }
}

/* File 1 only. */
void animate_z_rotation_child_using_split_curve_and_time_tables_candidate(TurnTask *t) {
    s8 j;
    u8 *r;
    SwitchKey *k;
    SwitchKey *e;
    f32 f;
    Mat44 m;

    r = D_00470090;
    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = *(Mat44 *)((u32)(t->model << 6) + (u32)r + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = D_0023AB00 + t->key;
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            e = D_0023AB04 + t->key;
            f += k[0].v;
            t->frame++;
            if (e[1].t <= t->frame) {
                t->key++;
                e++;
            }
            if (e[1].t < 0) {
                t->go = 0;
                t->state = 0;
            }
            func_00340310(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit((f32 *)&t->mtx);
            flmatMul33((f32 *)&t->mtx, (f32 *)RPART(t->model), (f32 *)&m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->model);
        ((PoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t);
        break;
    }
}

extern SwitchKey *D_006DA5C0[];

/* A task that slides room model `model` along Z by curve D_006DA5C0[curve], waits unk12 frames, slides it by the
   next curve but one, and tells its parent (HandshakeTask's acked) after each. */
typedef struct {
    u8 unk0[4];
    u8 curve;           /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06 */
    u8 unk7;
    u8 state;           /* 0x08 */
    u8 unk9[2];
    u8 unkB;            /* 0x0B */
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    s16 unk10;
    s16 wait;           /* 0x12 */
    u8 unk14[0x28 - 0x14];
    u8 *parent;         /* 0x28 */
    u8 unk2C[4];
    Mat44 mtx;          /* 0x30 */
} SlideTask;

/* Task_MoveFourRoomParts' child: slides room model `model` along Z by curve D_006DA5C0[curve] (twice a pass at half
   rate), tells the parent, waits `wait` frames, tells it again, slides it by curve + 2, tells it a third time and
   ends.
   File 1 only. */
void RoomPart_SlideZWithAcks(SlideTask *t) {
    s8 j;
    u8 *r;
    SwitchKey *k;
    f32 f;
    f32 z;
    u8 *parent;

    r = D_00470090;
    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = *(Mat44 *)((u32)(t->model << 6) + (u32)r + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->model, &t->mtx);
        break;
    case 1:
    case 3:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            k = D_006DA5C0[t->curve] + t->key;
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            if (k[1].t < 0) {
                t->state++;
                if ((parent = t->parent) != NULL) {
                    parent[0x89]++;
                }
            }
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            z = RPART(t->model)->m[3][2];
            t->mtx.m[3][2] = z + f;
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            if ((parent = t->parent) != NULL) {
                parent[0x89]++;
            }
            t->state++;
            t->frame = 0;
            t->key = 0;
            t->curve += 2;
        }
        break;
    case 4:
        unbind_model_slot_and_clear_external_pose_pointer(t->model);
        Task_Free(t);
        break;
    }
}

extern SwitchKey *D_006DA6E0[];

/* A child task that turns room model `model` around X by curve D_006DA6E0[curve] once its parent sets curve below 3
   (3 means idle). When curve 1 ends it plays sound 0x18 and puts the matrix back and ends; any other curve starts it
   over from the model's matrix. unkB is cleared at each curve's end.
   File 1 only. */
void RoomPart_TurnXOnSignal(SlideTask *t) {
    s8 j;
    u8 *r;
    SwitchKey *k;
    f32 f;
    Mat44 m;

    r = D_00470090;
    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->curve = 3;
        t->mtx = *(Mat44 *)((u32)(t->model << 6) + (u32)r + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->curve >= 3) {
                continue;
            }
            k = D_006DA6E0[t->curve] + t->key;
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            if (k[1].t < 0) {
                if (t->curve == 1) {
                    t->state++;
                    request_bank2_sound_remapped(NULL, 0x18);
                } else {
                    t->state = 0;
                    t->curve = 3;
                }
                t->unkB = 0;
            }
            func_00340310(flConvertRtoS(f) & 0xFFFF, 0, 0, &m);
            flmatInit((f32 *)&t->mtx);
            flmatMul33((f32 *)&t->mtx, (f32 *)RPART(t->model), (f32 *)&m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->model);
        ((PoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass.
   File 1 only. */
void dispatch_actor_key_1f2_frame_crossing_sound_and_collision_schedules_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x66:
        Enemy_PlaySoundAtFrame(8, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0x14, 0, speed);
        Enemy_PlaySoundAtFrame(0x66, t, 0x17, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(8, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 0, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(8, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0, 0, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x10, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 1, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0xC, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0x10, t, 9, 0, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(0x10, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0xA, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x2E, t, 0, 0x67, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(8, t, 0xA, 0, speed);
        if (t->act[0] == 7) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x86, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 2, 0, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(6, t, 0, 0x63, speed);
        }
        break;
    case 0x137:
        Enemy_PlaySoundAtFrame(0x1C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0x12, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, 0x66, speed);
        break;
    case 0x138:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x9C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0xAE, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xC4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xD6, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0x13, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x9C, t, 0, 0x65, speed);
        break;
    case 0x139:
        Enemy_PlaySoundAtFrame(0x14, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x64, speed);
        break;
    case 0x13A:
        Enemy_PlaySoundAtFrame(0x1C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 0, 0x7F, speed);
        break;
    case 0x190:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        if (t->act[0] == 7) {
            Enemy_SelectDoorModelAtFrame(0x28, t, speed);
        }
        break;
    case 0x191:
    case 0x192:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 0, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 0, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 4, 0, speed);
        break;
    case 0x197:
        Enemy_PlaySoundAtFrame(6, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 4, 0, speed);
        break;
    case 0x19A:
        Enemy_PlaySoundAtFrame(0x34, t, 5, 0, speed);
        break;
    case 0x19C:
        Enemy_PlaySoundAtFrame(8, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 4, 0, speed);
        break;
    case 0x19D:
        Enemy_PlaySoundAtFrame(8, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 4, 0, speed);
        break;
    }
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of the 61c3e0 actor's secondary motions as their listed frames pass.
   File 1 only. */
void dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x6E:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        break;
    case 0x6F:
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(4, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0xA, 0, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x4E, t, 0xB, 4, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(6, t, 2, 2, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(6, t, 7, 2, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(6, t, 7, 2, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(0, t, 5, 2, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(0xE, t, 4, 2, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(0x16, t, 4, 2, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(0, t, 5, 2, speed);
        break;
    }
}
#endif
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of fourteen primary motions as their listed frames pass.
   File 1 only. */
void request_sound_crossings_for_fourteen_primary_clip_ids_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x69:
        Enemy_PlaySoundAtFrame(6, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 8, 0, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x21, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 1, 0, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 2, 0, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 0, speed);
        break;
    case 0xFB:
        Enemy_PlaySoundAtFrame(0, t, 0, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0xA, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 1, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        Enemy_PlaySoundAtFrame(0, t, 6, 0, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(0x26, t, 0, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(2, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0xC, 0, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 1, 0, speed);
        break;
    }
}
#endif

/* Plays the sounds of thirty-seven motions of the actor as their listed frames pass, and spatial sound 0x11 every 30
   frames.
   File 1 only. */
void dispatch_thirty_seven_motion_audio_schedules_and_periodic_event11_candidate(Thing *t, f32 speed) {
    if (gFrameCounter % 30 == 0) {
        request_spatial_actor_sound_bank12(t, 0x11, 0);
    }

    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x14, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0xA8, t, 0x13, 6, speed);
        break;
    case 0x65:
        Enemy_PlaySoundAtFrame(0x18, t, 0x13, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0x13, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xC, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xCC, t, 3, speed);
        break;
    case 0x78:
        Enemy_PlaySoundAtFrame(0x70, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0xFA, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x1AE, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x50, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x84, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xBE, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x106, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x15A, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x1B0, t, 3, speed);
        break;
    case 0x79:
        Enemy_PlaySoundAtFrame(0x12, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0xAC, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x22, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x3E, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x54, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x76, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x92, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xB4, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xCE, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xEC, t, 1, speed);
        break;
    case 0x7A:
        Enemy_PlaySoundAtFrame(0, t, 0x13, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x20, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4A, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x60, t, 1, speed);
        break;
    case 0x7B:
        Enemy_PlaySoundAtFrame(0x50, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x7A, t, 0, speed);
        break;
    case 0x7C:
        Enemy_PlaySoundAtFrame(0x28, t, 0x13, 6, speed);
        break;
    case 0x7D:
        Enemy_PlaySoundAtFrame(0x12, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 3, speed);
        break;
    case 0x7E:
        Enemy_PlaySoundAtFrame(0x12, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x3C, t, 3, speed);
        break;
    case 0x7F:
        Enemy_PlaySoundAtFrame(0xC, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 0, speed);
        break;
    case 0x80:
        Enemy_PlaySoundAtFrame(0x38, t, 8, 0, speed);
        break;
    case 0x81:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(8, t, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0x13, 6, speed);
        break;
    case 0x82:
        Enemy_PlaySoundAtFrame(0, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 3, speed);
        break;
    case 0x83:
        Enemy_PlaySoundAtFrame(0x3C, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xD8, t, 3, speed);
        break;
    case 0xC8:
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x20, t, 0xB, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x2C, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4C, t, 0, speed);
        break;
    case 0xCA:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xC, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x14, t, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0xE, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x1C, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x36, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4A, t, 0, speed);
        break;
    case 0xCC:
        Enemy_PlaySoundAtFrame(0x18, t, 0xD, 0, speed);
        break;
    case 0xCD:
        Enemy_PlaySoundAtFrame(0x28, t, 0xD, 0, speed);
        break;
    case 0xCE:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x16, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x2E, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4E, t, 0, speed);
        break;
    case 0xCF:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x16, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x20, t, 0, speed);
        break;
    case 0xD0:
        Enemy_PlaySoundAtFrame(0x22, t, 0xD, 0, speed);
        break;
    case 0xD1:
        Enemy_PlaySoundAtFrame(0x16, t, 0xD, 0, speed);
        break;
    case 0xD2:
        Enemy_PlaySoundAtFrame(0x32, t, 6, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x40, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x5A, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x78, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xD0, t, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0xA, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x7E, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x9C, t, 3, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(0xA, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x8C, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x46, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x60, t, 0, speed);
        break;
    case 0x12E:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xC, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x20, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x46, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x74, t, 0, speed);
        Enemy_PlaySoundAtFrame(0x86, t, 0x13, 6, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(0x28, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x24, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x3A, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x6C, t, 0, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x1C, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x36, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4E, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x80, t, 2, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x86, t, 2, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x19, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x2E, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x6A, t, 4, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x84, t, 2, speed);
        break;
    case 0x132:
    case 0x133:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x22, t, 4, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x50, t, 2, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(2, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 0x12, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(0x16, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0x12, 0, speed);
        break;
    case 0x136:
    case 0x137:
        Enemy_PlaySoundAtFrame(0xA, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0x13, 6, speed);
        break;
    }
}

/* Requests the sounds of motion 0x66: one when it starts and one at its frame 12.
   Both games. */
void dispatch_motion66_audio_with_520_duplicate_marker_candidate(Thing *t, f32 speed) {
    u16 motion = t->layers[0].motion;

    switch (motion) {
    case 0x66:
        if (t->motion != motion) {
            t->motion = motion;
            Enemy_PlaySoundAtFrame(0, t, 2, 3, speed);
        }
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        break;
    }
}

/* Plays the sounds of an actor motion list as their listed frames pass; motion 0x134 depends on its health.
   File 1 only. */
void func_006999A0(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0xA0:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 0, 2, speed);
        break;
    case 0xA1:
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        break;
    case 0xA2:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 2, 0, speed);
        break;
    case 0xA3:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 2, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x54, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        break;
    case 0xFB:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x42, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 3, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0x2C, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(2, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    case 0x134:
        if (t->hp > 0) {
            Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        }
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    }
}

/* Plays the sounds, surface effects and events of the 6ce actor's motions as their listed frames pass.
   File 1 only. */
void dispatch_actor_6ce_motion_sound_surface_and_event_crossings_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x76, t, 0, 2, speed);
        break;
    case 0x6F:
    case 0x70:
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        break;
    case 0xC8:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xE, t, 0, 0x54, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(4, t, 3, 2, speed);
        Enemy_PlaySoundAtFrame(0x54, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0x58, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x6A, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0xD8, t, 0xB, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x60, t, 0, 0x55, speed);
        Enemy_SpawnFloorEffectAtFrame(0x6E, t, 3, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x8C, t, 3, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0xB4, t, 3, 0, 4, speed);
        break;
    case 0xD2:
        Enemy_PlaySoundAtFrame(0xA, t, 3, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(0, t, 2, 0, 0xE, speed);
        break;
    case 0xD3:
        Enemy_PlaySoundAtFrame(0x1A, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x3E, t, 0, 0x6B, speed);
        break;
    case 0xD4:
        Enemy_PlaySoundAtFrame(0x28, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 0xB, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(0x96, t, 2, 0, 0xE, speed);
        break;
    case 0xD5:
        Enemy_PlaySoundAtFrame(0x1E, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0xB, 0, speed);
        break;
    case 0xD6:
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(0x5A, t, 2, 0, 0xE, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x58, t, 0, 0x6B, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0xB, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(4, t, 6, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(4, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0xB, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(4, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(6, t, 2, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 3, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 0x1A, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 1, 0, 3, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 1, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 1, 0, 0x1A, speed);
        break;
    }
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of the 6d actor's primary motions as their listed frames pass.
   File 1 only. */
void dispatch_actor_6d_motion_primary_track_sound_crossings_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0, t, 0xB, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0, 2, speed);
        break;
    case 0xCD:
        Enemy_PlaySoundAtFrame(0xC, t, 2, 0, speed);
        break;
    case 0xCE:
    case 0xCF:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0x10, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7E, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x98, t, 2, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(0x2A, t, 5, 0, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(0x14, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 2, 0, speed);
        break;
    case 0x191:
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 4, 0, speed);
        break;
    case 0x192:
        Enemy_PlaySoundAtFrame(0x16, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 4, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 0, 2, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(0x36, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x76, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB2, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0xC0, t, 4, 0, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0xA, 0, speed);
        break;
    case 0x199:
        Enemy_PlaySoundAtFrame(8, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 4, 0, speed);
        break;
    }
}
#endif
