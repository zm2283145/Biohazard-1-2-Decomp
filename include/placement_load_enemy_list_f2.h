#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > placement_load_enemy_list_f2.h */
#ifndef PLACEMENT_LOAD_ENEMY_LIST_F2_H
#define PLACEMENT_LOAD_ENEMY_LIST_F2_H

#include "common.h"
#define ROOM_ACTOR_ID_IS_INT
#include "gamedecl.h"

/* An enemy in the list of the file. */
typedef struct {
    u8 unk0[2];
    u8 unk02;
    u8 unk03;
    u8 unk04;
    u8 unk05;
    u8 unk6[2];
    s32 unk08;
    s32 unk0C;
    s32 pos[3];         /* 0x10 */
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 unk1F;
    u8 unk20;
    s8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27[10];
    u8 unk31;
    u8 unk32;
    u8 unk33;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    u8 unk38;
    u8 unk39;
    u8 unk3A;
    u8 unk3B;
    u8 unk3C;
    u8 unk3D;
    u8 unk3E;
    u8 unk3F;
    u8 unk40;
    u8 unk41;
    u8 unk42;
    u8 unk43;
    u8 unk44;
    u8 unk45;
    u8 unk46;
    u8 unk47;
    u8 unk48;
    u8 unk49;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
    u8 unk4D;
    u8 u4E[0x12];       /* 0x4E */
} EnemyListRow;

/* An enemy as the game keeps it. */
typedef struct {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03;
    u8 unk04;
    u8 unk05;
    u8 unk6[2];
    s32 unk08;
    s32 unk0C;
    s32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C */
    s16 hpMax;          /* 0x1E */
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 u23[3];          /* 0x23 */
    u8 unk26;
    u8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F[10];
    u8 unk39;
    s8 unk3A;
    u8 unk3B;
    s16 unk3C;
    u8 u3E[3];          /* 0x3E */
    u8 unk41;
    u8 unk42;
    u8 unk43;
    u8 unk44;
    u8 unk45;
    u8 unk46;
    u8 unk47;
    u8 unk48;
    u8 unk49;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 unk4F;
    u8 unk50;
    u8 unk51;
    u8 unk52;
    u8 unk53;
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u8 unk58;
    u8 unk59;
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E;
    u8 unk5F;
} EnemySetRow;

extern EnemySetRow gEnemySets[];
extern u8 gEnemySetTimer[];
extern u8 D_007200B0[];
extern u8 D_00720030[];
extern s16 D_00735310[][4][8];
extern s16 D_00736390[][4][8];
extern u8 D_00249F98[];
extern EnemyListRow *gOptionsWorkMemory[];
extern u16 gOptionsScenario[];
extern u8 D_0049135E[];
extern const char D_0070BFB0[];
extern const char D_0070BFE0[];

void *memset(void *, s32, u32);
int sprintf(char *, const char *, ...);
s32 is_session_offline(void);
u16 random_number(s32);
u16 Enemy_GetBitMask();
u8 Session_IsOfflineGame(void);
void Enemy_FindRouteIndex();
void func_1B2A80(void);

void Placement_LoadEnemyList(void);

#endif
#endif
