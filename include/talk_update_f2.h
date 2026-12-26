/* FILE 2 ONLY | include > talk_update_f2.h */
#ifndef TALK_UPDATE_F2_H
#define TALK_UPDATE_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "effect.h"

/* A character, as far as what it says. */
typedef struct {
    u8 unk0[3];
    u8 kind;            /* 0x03 */
    u8 unk4[0x1DE];
    u16 room;           /* 0x1E2 */
    u8 unk1E4[0xBC8];
    s8 unkDAC;
    s8 unkDAD;
    u8 unkDAE[0x1A];
    s32 calm;           /* 0xDC8 */
    u8 unkDCC[0x18];
    s32 unkDE4;
    u8 unkDE8[0x2D4];
    u8 said;            /* 0x10BC */
    u8 unk10BD[0x43];
} TalkChar;

extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;
extern u8 gGamePlayerNo[];
extern u32 D_0048C020[];
extern u32 D_003135F8[];
extern Npc *gNpcList;
extern s16 D_00730730[];
extern PlayerByte D_47CADC[];
extern PlayerByte D_47CADD[];
extern PlayerWord D_47CB14[];

s32 is_session_offline();
s32 Talk_CheckInput();
s32 func_006AC490();
f32 Virus_GetPercent();
void Talk_UpdateChar();
void Talk_AfterLine();
void Talk_ScanIdleEntries();
void Speech_UpdateAll();
void Talk_CountSaid();

void Talk_Update(void);

#endif
