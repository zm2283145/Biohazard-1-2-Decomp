/* FILE 2 ONLY | include > guide_and_count_jobs_f2.h */
#ifndef GUIDE_AND_COUNT_JOBS_F2_H
#define GUIDE_AND_COUNT_JOBS_F2_H

#include "options.h"
#include "item.h"
#include "common.h"
#include "thing.h"
#include "actor_f2.h"
#include "room_model_and_choice_jobs_f2.h"

/* A partner, as far as what stops it. */
typedef struct {
    u8 unk0[0xBE8];
    u8 talk;            /* 0xBE8 */
    u8 unkBE9[0x10BA - 0xBE9];
    u16 ctl;            /* 0x10BA */
} PartnerStops;

/* The work of the job that waits for steps: the items it last saw. */
typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[7];
    s16 wait;           /* 0x0C */
    u8 unkE[0x60 - 0xE];
    u16 ids[8];         /* 0x60 */
} GuideWork;

/* The arguments of a job that watches a door, and what it held before. */
typedef struct {
    s32 flag;           /* 0x00 */
    s32 halfFlag;       /* 0x04 */
    s32 at;             /* 0x08 */
    s32 room;           /* 0x0C */
    s32 slot;           /* 0x10 */
    s32 unk14;
    u32 half;           /* 0x18 */
    s32 last;           /* 0x1C */
} DoorWatchArgs;

/* A counter of a player. */
typedef struct {
    s32 v;
    s32 unk4;
} PlayerCounter;

/* Twelve rows of eight zones; & 0x80 only for a character who is not held. */
typedef struct {
    u8 v[12][8];
} ZonePickTable;

/* A room: its first row and how many follow. */
typedef struct {
    u8 room;            /* 0x00 */
    u8 first;           /* 0x01 */
    u8 count;           /* 0x02 */
} ZonePickRoom;

/* The rooms, the last with room 0. */
typedef struct {
    ZonePickRoom v[10];
} ZonePickRooms;

/* A row of a list that ends below 0. */
typedef struct {
    s16 v;              /* 0x00 */
    s16 unk2;
    s32 unk4[4];
} ShortListRow;

/* Two rows. */
typedef struct {
    ShortListRow rows[2];
} ShortList;

extern u32 D_00751088[];
extern EnemySet gEnemySets[];
extern u32 gEventFlags[];
extern s16 D_004776E0[][32];
extern Vec3 D_0074E0D0[];
extern DrawObjFull gPlayers[];
extern u8 D_0049135E[];
extern u8 D_49010C[];
extern s32 D_0048BF78[];
extern PlayerCounter D_0048BF00[];
extern PlayerCounter D_491234[];
extern ZonePickTable D_00750BF0;
extern ZonePickTable D_00750C50;
extern ZonePickTable D_00750CB0;
extern ZonePickTable D_00750D10;
extern ZonePickRooms D_00750D70;
extern u8 gGameDifficulty[];
extern u16 gOptionsRoom[];
extern u8 D_00750550[];
extern u8 D_00750580[];
extern u8 D_007505D0[];
extern u8 D_00750600[];
extern u8 D_00750620[];
extern u8 D_00750650[];
extern u8 D_00750690[];
extern u8 D_00750730[];
extern u8 D_00750760[];
extern const ShortList D_00750FE0;

s32 func_006AC490();
u8 Char_FindItemSlot();
void func_005B2C80(f32 *pos, f32 scale, s32 turn, s32 kind, s32 on);
void request_bank2_sound_remapped(f32 *pos, s32 id);
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(Job *j);
u16 random_number(s32 n);
s32 Enemy_IsInListedTypes(u16 idx);
s32 is_session_offline(void);
s32 func_0065CD90();
void Sound_StartEffectTasks();
s32 Task_Free();

s32 Job_CheckGuideStep(GuideWork *j, s32 step);
void Job_WatchDoorDamage(Job *j);
void Job_FlagPlayersLowInRooms(Job *job);
u8 EnemySets_CountListed(s32 *all, s32 *gone);
void Job_SetFlagsWhenListedGone(Job *j);
void Job_CountTimeLeft(void *who);
void Job_EnableZonesOfRoom(Job *j);
void Task_StartRoomSounds(Job *j);
void Job_WalkThroughList(Job *j);

Obj250L *Effect_SpawnStandard();
void Job_SpawnEffectOnRoomPlayers(Job *j);

#endif
