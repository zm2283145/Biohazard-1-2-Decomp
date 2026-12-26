/* BOTH GAMES | online > lobby > talking to the server > lbs_send_rule.c */
/* NETWK.BIN: lobby server client: the record of the match just played, for the server (0x6138). */
#include "common.h"
#include "netwk_ver.h"

/* The match just played, as SubtitlePack_Append (netwk) fills it when the game ends: the fields the message sends. */
typedef struct {
    u8 unk0, unk1, unk2, unk3;
    u32 unk4;                       /* 0x4 */
    u32 unk8;                       /* 0x8 */
    u8 unkC, unkD, unkE;            /* 0xC: one for each of the three other players */
    u8 unkF, unk10, unk11;          /* 0xF: their characters */
    char id0[8];                    /* 0x12: their ids, 6 characters and the end */
    char id1[8];                    /* 0x1A */
    char id2[8];                    /* 0x22 */
    char name0[0x11];               /* 0x2A: their names */
    char name1[0x11];               /* 0x3B */
    char name2[0x11];               /* 0x4C */
    char unk5D[0x10];               /* 0x5D */
    u8 unk6D;                       /* 0x6D: 0 when there is nothing to report */
    u8 unk6E[2];
    u16 unk70[8];                   /* 0x70 */
    u8 unk80[4];
} NetMatchRecord;                   /* 0x84 bytes */

extern NetMatchRecord D_0064CA94[];
extern u8 send_work[];
#ifdef VERSION_F2
extern u8 D_0066A802[], D_0066A803[];
void Request_SetResult(void *, s32);
#define SetSendResult(w, r) Request_SetResult(w, r)
#else
void SetSendResult(void *, s32);
#endif

void SetSendCommand(void *, s32);
void SetSendData8(void *, s32);
void SetSendData16(void *, s32);
void SetSendData32(void *, u32);
void SetSendStringData2(void *, char *, s32);
void SetSendCommandLen(void *);
void Write_Socket(void *);
u32 strlen(const char *);

#pragma push
#pragma opt_propagation off
/* Lbs_AnswerMatchRecord: lobby server answer match record.
   Answers the server's 0x6138 with the match record, or with result 0xFF when there is none.
   match: with copy propagation on, mwcc reads the first field by address instead of through r
   Both games. */
void Lbs_AnswerMatchRecord(void) {
    NetMatchRecord *r = D_0064CA94;

    SetSendCommand(send_work, 0x19);
    if (r->unk6D != 0) {
        SetSendData16(send_work, BY_GAME(0x3456, 0x4567));
        SetSendStringData2(send_work, r->unk5D, 0xF);
#ifdef VERSION_F2
        SetSendData8(send_work, D_0066A802[0]);
        SetSendData8(send_work, D_0066A803[0]);
#else
        SetSendData8(send_work, 0);
        SetSendData8(send_work, 0);
#endif
        SetSendData8(send_work, r->unk6D);
        SetSendData8(send_work, r->unk0);
        SetSendData8(send_work, r->unk1);
        SetSendData8(send_work, r->unk2);
        SetSendData8(send_work, r->unk3);
        SetSendData32(send_work, r->unk4);
        SetSendData32(send_work, r->unk8);
        SetSendData8(send_work, r->unkC);
        SetSendData8(send_work, r->unkF);
        SetSendStringData2(send_work, r->id0, 6);
        SetSendStringData2(send_work, r->name0, (u16)strlen(r->name0));
        SetSendData8(send_work, r->unkD);
        SetSendData8(send_work, r->unk10);
        SetSendStringData2(send_work, r->id1, 6);
        SetSendStringData2(send_work, r->name1, (u16)strlen(r->name1));
        SetSendData8(send_work, r->unkE);
        SetSendData8(send_work, r->unk11);
        SetSendStringData2(send_work, r->id2, 6);
        SetSendStringData2(send_work, r->name2, (u16)strlen(r->name2));
        SetSendData16(send_work, r->unk70[0]);
        SetSendData16(send_work, r->unk70[1]);
        SetSendData16(send_work, r->unk70[2]);
        SetSendData16(send_work, r->unk70[3]);
        SetSendData16(send_work, r->unk70[4]);
        SetSendData16(send_work, r->unk70[5]);
        SetSendData16(send_work, r->unk70[6]);
        SetSendData16(send_work, r->unk70[7]);
    } else {
        SetSendResult(send_work, 0xFF);
    }
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
}
#pragma pop
