/* BOTH GAMES | include > player_action_30_descriptors_decls.h */
#ifndef PLAYER_ACTION_30_DESCRIPTORS_DECLS_H
#define PLAYER_ACTION_30_DESCRIPTORS_DECLS_H

#include "common.h"
#include "ver.h"

void Char_ClearStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void InteractionJob_FinishForPlayer(DrawObjFull *o);
extern s8 D_0048BF88;
extern u16 D_0023BF0C; /* the last kind sent */
s32 get_first_room_owner(s32 room);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
DrawObjFull *func_00634C00(s32 i);
extern u8 gClaimHolders[];
extern s16 gClaimTimes[];
extern s16 D_0048AE50[];
extern s16 gClaimCounts[];
typedef struct {
    s8 used;
    u8 room;
    u8 unk2[VER(0x16, 0x14)];
    s8 x;
    s8 y;
#ifdef VERSION_F2
    u8 unk18[3];
    u8 unk1B;
    u8 unk1C[0x40 - 0x1C];
#else
    u8 unk1A[0x3C - 0x1A];
#endif
} PlacedSlot;
extern PlacedSlot gRoomObjects[32];

extern u8 D_006D5978[];

extern u8 D_006D5990[];

#define FINISH_ACTION30(a) \

s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);

#endif
