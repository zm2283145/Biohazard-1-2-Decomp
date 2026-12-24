/* BOTH GAMES | include > nearness_lists.h */
#ifndef NEARNESS_LISTS_H
#define NEARNESS_LISTS_H

#include "common.h"
#include "object.h"
#include "npc.h"
#include "thing.h"

#ifdef VERSION_F2
#define gCharRelations D_387890
#define gEnemiesNearPlayer D_385860
#define gPlayersNearEnemy D_3856D0
#define gEnemiesNearNpc D_3854D0
#define gNpcsNearEnemy D_3852D0
#define gPlayerNpcRelations D_3859F0
#define gNpcsNearPlayer D_385280
#define gPlayersNearNpc D_385230
extern Relation D_387890[8][8];
extern u8 D_385860[8][50];
extern u8 D_3856D0[50][8];
extern u8 D_3854D0[10][50];
extern u8 D_3852D0[50][10];
extern Relation D_3859F0[8][10];
extern u8 D_385280[8][10];
extern u8 D_385230[10][8];
#else
#define gCharRelations D_386110
#define gEnemiesNearPlayer D_3840E0
#define gPlayersNearEnemy D_383F50
#define gEnemiesNearNpc D_383D50
#define gNpcsNearEnemy D_383B50
#define gPlayerNpcRelations D_384270
#define gNpcsNearPlayer D_383B00
#define gPlayersNearNpc D_383AB0
extern Relation D_386110[8][8];
extern u8 D_3840E0[8][50];
extern u8 D_383F50[50][8];
extern u8 D_383D50[10][50];
extern u8 D_383B50[50][10];
extern Relation D_384270[8][10];
extern u8 D_383B00[8][10];
extern u8 D_383AB0[10][8];
#endif

#define Geom_HeadingTo func_00346C50

/* A model, as its bones are read here. */
typedef struct {
    u8 unk0[0x820];
    u8 *bones[128];         /* 0x820 */
} SkeletonModel;

/* Where a thing stands. */
typedef struct {
    u8 unk0[0x38];
    Vec3 pos;               /* 0x38 */
} PlacedThing;

extern DrawObjFull gPlayers[8];
extern Npc gNpcPool[10];
extern Thing gEnemyPool[50];

s32 is_session_offline(void);
f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2);
s16 Geom_HeadingTo(f32 *from, f32 *to);
s8 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 kind, s32 a, s32 *which);
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 kind, s32 skip);
void Rel_SortByDistance(f32 *dist, s32 n, u8 *ids);

#endif
