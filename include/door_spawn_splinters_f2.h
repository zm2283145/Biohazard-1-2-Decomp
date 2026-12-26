#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > door_spawn_splinters_f2.h */
#ifndef DOOR_SPAWN_SPLINTERS_F2_H
#define DOOR_SPAWN_SPLINTERS_F2_H

#include "effect.h"
#include "common.h"
#include "vu0.h"

/* Where the splinters start. */
typedef struct {
    f32 v[10][3];
} SplinterSpots;

/* How large the face of each kind of door is. */
typedef struct {
    s32 v[5][3];
} DoorFaceSizes;

extern SplinterSpots D_00719E50;
extern DoorFaceSizes D_00719ED0;
extern u8 D_0071F602[];

f32 flConvertStoR(u32);
u16 random_number();
void Effect_StartTurnedDelayed(f32 *at, s32 kind, f32 scale);
Obj250L*Effect_SpawnStandard();
Obj250L*Effect_SpawnRolledFragment();
void func_005B0DC0();

void Door_SpawnSplinters(f32 *pos, f32 scale, s32 turn, s32 kind, s32 on);

#endif
#endif
