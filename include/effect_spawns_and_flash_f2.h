#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > effect_spawns_and_flash_f2.h */
#ifndef EFFECT_SPAWNS_AND_FLASH_F2_H
#define EFFECT_SPAWNS_AND_FLASH_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "enemy_f2_steps.h"
#include "effect.h"

/* A kind of fragment: its effect and colour. */
typedef struct {
    u8 id;
    u8 colour;
} FragmentKind;

/* The eight kinds a set rolls from. */
typedef struct {
    u8 kind[8];
} FragmentSet;

/* Three colours. */
typedef struct {
    ThreeSizes v[3];
} ThreeTints;

extern u8 D_00363950[];
extern u8 gOptionsHalfRate[];
extern FragmentSet D_00719F20[];
extern FragmentKind D_00719F10[];
extern u8 D_0071F5D2[];    /* the effect of kind 0x92 */

u16 random_number(s32 n);
void Vec3_Add();
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
Obj250L *Effect_AllocForId();
f32 Coll_GetFloorHeight();
void Actor_DrawByKind();
s32 Task_Free();
f32 func_343080(s8 a);
s32 Light_FreeSlot();
void Effect_StepFallAndFade();
void spawn_scaled_effect_by_table(f32 *, s32, f32);
Obj250L *Effect_SpawnStandard();
Obj250L *Effect_Spawn();
void Effect_UpdateStepSplashes();
void Effect_UpdateSimple();
Obj250L *Effect_SpawnSurfaceEffect();

void Effect_SpawnForEnemy(ActorF2 *o);
Obj250L *Effect_SpawnRolledFragment(Vec3 *at, s32 set);
void Task_FlickerLightThenFade(ActorF2 *t);

#endif
#else
/* FILE 2 ONLY | include > effect_spawns_and_flash_f2.h */
#ifndef EFFECT_SPAWNS_AND_FLASH_F2_H
#define EFFECT_SPAWNS_AND_FLASH_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "enemy_f2_steps.h"
#include "effect.h"

/* A kind of fragment: its effect and colour. */
typedef struct {
    u8 id;
    u8 colour;
} FragmentKind;

/* The eight kinds a set rolls from. */
typedef struct {
    u8 kind[8];
} FragmentSet;

/* Three colours. */
typedef struct {
    ThreeSizes v[3];
} ThreeTints;

extern u8 D_00363950[];
extern u8 gOptionsHalfRate[];
extern FragmentSet D_00719F20[];
extern FragmentKind D_00719F10[];
extern u8 D_0071F5D2[];    /* the effect of kind 0x92 */

u16 random_number(s32 n);
void func_003404F0();
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
Obj250L *Effect_AllocForId();
f32 Coll_GetFloorHeight();
void func_00341EB0();
s32 Task_Free();
f32 func_343080(s8 a);
s32 func_00680CA0();
void Effect_StepFallAndFade();
void spawn_scaled_effect_by_table(f32 *, s32, f32);
Obj250L *Effect_SpawnStandard();
Obj250L *Effect_Spawn();
void Effect_UpdateStepSplashes();
void Effect_UpdateSimple();
Obj250L *Effect_SpawnSurfaceEffect();

void Effect_SpawnForEnemy(ActorF2 *o);
Obj250L *Effect_SpawnRolledFragment(Vec3 *at, s32 set);
void Task_FlickerLightThenFade(ActorF2 *t);

#endif
#endif
