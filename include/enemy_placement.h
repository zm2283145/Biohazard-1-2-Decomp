#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > enemy_placement.h */
#ifndef ENEMY_PLACEMENT_H
#define ENEMY_PLACEMENT_H

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VecXyz;

typedef struct {
    u8 active;
    u8 visible;
    u8 type;
    u8 kind;
    u8 pad4[4];
    u8 act[4];
    u8 padC[0x38 - 0xC];
    f32 pos[3];
    u8 pad44[0x92 - 0x44];
    s16 yaw;
    u8 pad94[VER(0x54A, 0x546) - 0x94];
    u16 moveFlags;
    u8 pad54C[VER(0xB38, 0xB50) - (VER(0x54A, 0x546) + 2)];
    s8 scriptStep;
    u8 padB39[3];
    u32 scriptFlags;
    u8 padB40;
    s8 keepScaledMove;
    u8 scriptSub;
    u8 padB43[0xB6C - 0xB43];
    s16 movePitch;
    s16 moveYaw;
    f32 moveDist;
    u16 turnStep;
    u8 padB76[2];
    s32 moveFrames;
} CutsceneActor;

extern Slot1468 D_0042A2C0[];
extern EnemySet gEnemySets[];

void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(DrawObjFull *a);
void Char_RotatedDisplacement(DrawObjFull *a);
void Char_UpdateMatrix(DrawObjFull *a);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
Thing *Enemy_Alloc(s32 type);
/* match: ee-gcc masks u8 args before calling func_001D5100. */
void func_001D5100(u8 n, u8 slot, u8 type, u8 def);
void load_thing_slot_model(u8 n, u8 slot, u8 type, u8 def, s32 shared);
s32 Character_LoadDataBlock(DrawObjFull *t, s8 a, s32 b);
void func_00347580();
void Leechman_UpdatePulses(DrawObjFull *t);

void ScriptedEnemy_Update(CutsceneActor *a);
Thing *Enemy_AllocModelNode(u8 slot, u8 kind, s32 def,
        u8 form);

#endif

#else
#ifndef ENEMY_PLACEMENT_H
#define ENEMY_PLACEMENT_H

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VecXyz;

typedef struct {
    u8 active;
    u8 visible;
    u8 type;
    u8 kind;
    u8 pad4[4];
    u8 act[4];
    u8 padC[0x38 - 0xC];
    f32 pos[3];
    u8 pad44[0x92 - 0x44];
    s16 yaw;
    u8 pad94[VER(0x54A, 0x546) - 0x94];
    u16 moveFlags;
    u8 pad54C[VER(0xB38, 0xB50) - (VER(0x54A, 0x546) + 2)];
    s8 scriptStep;
    u8 padB39[3];
    u32 scriptFlags;
    u8 padB40;
    s8 keepScaledMove;
    u8 scriptSub;
    u8 padB43[0xB6C - 0xB43];
    s16 movePitch;
    s16 moveYaw;
    f32 moveDist;
    u16 turnStep;
    u8 padB76[2];
    s32 moveFrames;
} CutsceneActor;

extern Slot1468 D_0042A2C0[];
extern EnemySet gEnemySets[];

void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(DrawObjFull *a);
void Char_RotatedDisplacement(DrawObjFull *a);
void Char_UpdateMatrix(DrawObjFull *a);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
Thing *Enemy_Alloc(s32 type);
/* match: ee-gcc masks u8 args before calling func_001D5100. */
void func_001D5100(u8 n, u8 slot, u8 type, u8 def);
void load_thing_slot_model(u8 n, u8 slot, u8 type, u8 def, s32 shared);
s32 Character_LoadDataBlock(DrawObjFull *t, s8 a, s32 b);
void func_00347580();
void Leechman_UpdatePulses(DrawObjFull *t);

void ScriptedEnemy_Update(CutsceneActor *a);
Thing *Enemy_AllocModelNode(u8 slot, u8 kind, s32 def, u8 form);

#endif

#endif
