/* FILE 2 ONLY | include > zone_flag_and_reaction_f2.h */
#ifndef ZONE_FLAG_AND_REACTION_F2_H
#define ZONE_FLAG_AND_REACTION_F2_H

#include "common.h"
#include "object.h"
#include "row_views_f2.h"
#include "options.h"
#include "job.h"
#include "game.h"

/* A zone that sets a flag: which one, how, and for whom. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[8];
    s32 flag;           /* 0x40 */
    s32 how;            /* 0x44 */
    s32 unk48;
    s32 whose;          /* 0x4C */
    s32 who50;          /* 0x50 */
    s32 not54;          /* 0x54 */
    u16 text;           /* 0x58 */
} FlagZoneF2;

/* A zone that makes a character react. */
typedef struct {
    u8 unk0[0x20];
    s32 top;            /* 0x20 */
    u8 unk24[0x10];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[0x10];
    s32 heading;        /* 0x48 */
    s32 kind;           /* 0x4C */
    u8 unk50[8];
    s32 room;           /* 0x58 */
    s32 spot;           /* 0x5C */
    s32 slot;           /* 0x60 */
} ReactionZone;

/* A character, as far as the reaction that waits for it. */
typedef struct {
    u8 unk0[0xAB8];
    u8 pending;         /* 0xAB8 */
    u8 action;          /* 0xAB9 */
    u8 atDoor;          /* 0xABA */
    u8 slot;            /* 0xABB */
    f32 to[3];          /* 0xABC */
    s32 heading;        /* 0xAC8 */
} WaitingReaction;

/* A zone that shows a line: which one, by what flag, and how often. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[4];
    u8 on;              /* 0x3C */
    u8 unk3D[0x50 - 0x3D];
    u16 msg;            /* 0x50 */
    u16 flag;           /* 0x52 */
    u16 msg2;           /* 0x54 */
    u16 arg;            /* 0x56 */
    u16 msgBy[8];       /* 0x58 */
    s16 max;            /* 0x68 */
    s16 count;          /* 0x6A */
    u8 snd;             /* 0x6C */
    u8 mask;            /* 0x6D */
    u8 once;            /* 0x6E */
    u8 unk6F;
    s32 val;            /* 0x70 */
    s32 mode;           /* 0x74 */
} MessageZoneF2;

extern Vec3 D_006D6D80;
extern Vec3 D_006D77A0;
extern Vec3 D_006D77B8;
extern Vec3 D_006D77D0;
extern RoomModelMats D_00470090;
extern u8 D_004912D5[];
extern u8 D_004912D7[];
extern s16 D_003137C0[];
extern s16 D_003137C2[];
extern void (*D_00718820[])();
extern void (*D_0071881C[])();
extern void (*D_0071882C[])();
extern u8 D_00490109[];
extern u8 D_00308096[];
extern DrawObjFull gPlayers[];

void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
s32 is_session_offline(void);
s32 is_locally_controlled_actor();
/* match: declared here with a short line number, as the original's caller saw it. */
void TimedText_ShowMode0WithPriority(u16 text, s32 life, s32 prio);
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_003404F0();
void flvecCopy();
f32 flvecInnerProduct();
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate();
s32 Map_IsLevelShown(s32 n);
void Map_ShowLevel(u32 n);
s32 FlagBank_Test(u32 n);
void FlagBank_Set(u32 n);
void TimedText_ShowMode2Delayed(s32 a, s32 b, s32 c);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);

void Zone_SetFlagOnEntry(void *zone);
void Zone_StartReactionOnTouch(ReactionZone *z);
void Zone_ShowMessageOnEntryF2(MessageZoneF2 *z);

#endif
