/* BOTH GAMES | include > player_25_f1_decls.h */
#ifndef PLAYER_25_F1_DECLS_H
#define PLAYER_25_F1_DECLS_H

#include "common.h"
#include "game_types.h"
#include "item.h"
#include "npc.h"

u32 mflRetrieve(s32 handle);
extern ActionWeaponRow gWeapons[];
extern s16 D_0023BF0C;
void Grid_ResetRequest(u8 id);
void Grid_DecrementCount(u8 id);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Zone_CheckFloorSwitches(DrawObjFull *o);
void Char_RemapStep(DrawObjFull *o);
void Char_UpdateHeldItem(DrawObjFull *o);
void Char_UpdateHeadLook();
void Char_UpdateFace(DrawObjFull *o);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, s16 holder);
ItemInfo *ItemSlot_GetInfo(u8 i);
void func_001AF000(s32 kind, void *buf, s32 a, s32 size);
void actor_command_post_update_original_noop(Npc *n);
void publish_zero_actor_transition_payload_candidate(u8 id);
void Npc_SendActionToOthers(Npc *o, u8 kind);
typedef struct {
    u16 id;
    u8 pad2;
    u8 healthBand;
    u8 healthFraction;
    u8 flagByte;
    u8 speedBand;
    u8 pad7;
    f32 turnRate;
} CustomRecord;
typedef struct {
    s16 lo;
    s16 hi;
} HealthBand;
typedef struct {
    u8 pad0[2];
    u8 byte2;
    u8 byte3;
    f32 size;
    f32 value;
    u8 padC[8];
} CustomIdRow;
typedef struct {
    s32 dist;
    u8 unk4[0x18 - 4];
    s32 fine;
    s32 caution;
    s32 danger;
    s32 status1;
    s32 status2;
} PlayRecord;
typedef struct {
    u16 v;
    u8 pad[0x10DE];
} SlotHalf;
typedef struct {
    u8 v;
    u8 pad[0x10DF];
} SlotByte;
typedef struct {
    s32 v;
    u8 pad[0x10DC];
} SlotValue;
extern CustomRecord D_00358F00[];
extern HealthBand D_006E6C10[];
extern CustomIdRow gNpcModelTable[];
extern PlayRecord gScoreRecords;
extern SlotHalf D_00476FB2[];
extern SlotByte D_00477DC0[];
extern SlotHalf D_00477E5A[];
extern SlotValue D_00477E5C[];

#endif
