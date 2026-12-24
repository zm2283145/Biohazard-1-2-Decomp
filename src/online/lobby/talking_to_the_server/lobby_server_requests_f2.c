/* FILE 2 ONLY | online > lobby > talking to the server > lobby_server_requests_f2.c */
/* NETWK.BIN, File 2: requests to the lobby server and the reading of its answers: rooms' and lobbies' data, personal
   records, user searches, chat messages, server notices and the download list. */
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "common.h"
#include "netwk_f2_screens.h"


/* one downloadable file as File 2's list gives it: the size, and where it comes from (floats to the copy, as
   in File 1's ObDlRow) */
typedef struct { f32 f0, f1, f2; } F2DlRow;
extern F2DlRow f2_D_005FF660[];
extern s32 D_003065F4[];
s32 cnLBS_Get_FileDownloadInfo();
int memcpy();           /* declared this way: the original loads the source before the length */
extern s32 gAnnexPlayerCount[];
s32 Cnet_GetAnnexPlayerCount(s32 *);
extern s32 D_0064C69E[];
void func_00557670(void);
extern u16 D_0064C6DC[], D_0064C6DE[], D_00638E5C[];
extern u8 D_0064C6E0[];
void func_00557770(void);
extern u8 D_0064C4E8[];
s32 Lbs_AnswerMatchRecord();
extern u8 D_0064C608[], D_0064C60A[];
extern u16 D_0064C696[], D_0064C69A[];
extern s8 D_0064C69C[];

/* File 2's records are 3 columns (0x118 bytes each, 0xC08 a row) at CnetSys_w + 0x33544. */
#define TWIN_RECORD(a, b) ((u8 *)&CnetSys_w + 0x33544 + (a) * 0xC08 + (b) * 0x118)
extern u8 D_00638E42[];
extern u32 f2_D_00671A20[], f2_D_00671A24[];
extern s32 D_00671A20[];
extern s32 D_00671A24[];
extern s32 D_0063C54C[];
#define CNET_ROOM_SIZE 0x164
typedef struct { u8 pad0[0x4746]; u16 list[0x164 / 2]; } TwinRoomList;
extern u16 D_0064FF3E[];
extern u8 D_006500CE[];
extern s32 D_0064FF40[];
extern u8 D_00654904[];
extern u8 D_00654905[];
extern s32 D_00654906[];
extern u16 D_0067E498[];
extern u16 D_0067E49A[];
extern u16 D_0067E49C[];
extern u8 D_0067E49F[];
int func_0055F710(int);
s32 func_703A40();
extern s32 D_006850D0[];
extern s32 D_0066BE14[];

/* Copies the files already received into one buffer.
   File 2 only. */
void Download_TakeFiles(NetResult res) {
    u8 count;
    F2DlRow *rows;
    u8 *p;
    s32 i;

    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            cnLBS_Get_FileDownloadInfo(&count, &rows);
            for (i = 0; i < count; i++) {
                f2_D_005FF660[i] = *rows;
                rows++;
            }
            memset((u8 *)D_003065F4[0], 0, 0x2100);
            p = (u8 *)D_003065F4[0];
            for (i = 0; i < count; i++) {
                memcpy(p, *(void **)&f2_D_005FF660[i].f2, *(s32 *)&f2_D_005FF660[i].f0);
                ((NetF2Work *)gNetFront)->file[i] = p;
                p = (u8 *)(((s32)p + *(s32 *)&f2_D_005FF660[i].f0 + 0x3F) & -0x40);
            }
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else if (res.val == -1) {
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

/* Copies a halfword of the lobby work to gAnnexPlayerCount.
   File 2 only. */
void copy_lobby_halfword(void) {
    Cnet_GetAnnexPlayerCount(gAnnexPlayerCount);
}

/* Reads the connection pair from the reply, sends it back and asks for the next step.
   File 2 only. */
void Cnet_SendConnPair(void) {
    GetRecvData16(D_0064C69E, recv_work);
    __cnet_SendSet_ConnectionPair();
    func_00557670();
}

/* Cnet_TakeEcho: lobby client, take echo.
   Takes the server's echo, as Monster Hunter's network library does, then answers it.
   File 2 only. */
void Cnet_TakeEcho(void) {
    s32 t = (D_0064C6DC[0] * 0x10) & 0xFFFF;

    D_0064C6DE[0] += t;
    D_0064C6E0[0]++;
    if (D_0064C6E0[0] < 4) {
        __cnet_SendReq_EchoPacket(t);
        return;
    }
    D_00638E5C[0] = (u32)D_0064C6DE[0] >> 2;
    __cnet_SendSet_FirstData(t);
    func_00557770();
}

/* _cnet_RecvFromLbs_AnswerBillEstimate: message from the lobby server, answer bill estimate.
   Does nothing: an empty function the game keeps.
   File 2 only. */
void _cnet_RecvFromLbs_AnswerBillEstimate(void) {
}

/* Cnet_SendPhone: lobby client, send phone.
   Sends the telephone number (cnet).
   File 2 only. */
void Cnet_SendPhone(void) {
    __cnet_SendSet_TelephoneNumber();
}

/* Does nothing: an empty function the game keeps.
   File 2 only. */
void func_005565B0(void) {
}

/* Lbs_SendMatchRecord: lobby server send match record.
   Answers the server's request 0x6138 with the match record.
   File 2 only. */
void Lbs_SendMatchRecord(void) {
    if (D_0064C4E8[0] != 0) {
        Lbs_AnswerMatchRecord();
    }
}

/* Reads a personal record from the reply, with the option lists read for every row (the shared copy is
   _cnet_RecvFromLbs_AnswerPersonalRecordData, in cnlbsg.c).
   File 2 only. */
void Record_ReadPersonal(void) {
    u8 a;
    u8 b;
    int r;
    s32 i;
    u8 *p;

    if (D_0064C608[0] != 0) {
        if (D_0064C696[0] == 2 && D_0064C69C[0] == 0) {
            r = GetRecvData8(&b, GetRecvData8(&a, recv_work));
            p = TWIN_RECORD(a, b);
            p[0] = a;
            p[1] = b;
            r = GetRecvData8(p + 0xC, GetRecvData32(p + 8, GetRecvData32(p + 4, GetRecvData32(p + 0x10, r))));
            r = GetRecvData32(p + 0x1C, GetRecvData32(p + 0x18, GetRecvData32(p + 0x14, r)));
            r = GetRecvData32(p + 0x28, GetRecvData32(p + 0x24, GetRecvData32(p + 0x20, r)));
            if (D_0064C69A[0] > 0x27) {
                for (i = 0; i < 3; i++) {
                    r = GetRecvData8(p + 0x76 + i, GetRecvData8(p + 0x73 + i, r));
                    r = GetRecvDataOption3(p + 0x91 + i * 0x11, 0x10, GetRecvDataOption3(p + 0x79 + i * 8, 8, r));
                }
                for (i = 0; i < 3; i++) {
                    r = GetRecvData8(p + 0xC7 + i, GetRecvData8(p + 0xC4 + i, r));
                    r = GetRecvDataOption3(p + 0xE2 + i * 0x11, 0x10, GetRecvDataOption3(p + 0xCA + i * 8, 8, r));
                }
            }
        }
        D_0064C60A[0]++;
    }
}

/* Reads a personal record's text and six bytes from the reply (the shared copy is
   _cnet_RecvFromLbs_AnswerPersonalRecordVide, in cnlbsg.c).
   File 2 only. */
void Record_ReadPersonalText(void) {
    u8 a;
    u8 b;
    int r;
    u8 *p;

    if (D_0064C608[0] != 0) {
        if (D_0064C696[0] == 2 && D_0064C69C[0] == 0) {
            r = GetRecvData8(&b, GetRecvData8(&a, recv_work));
            p = TWIN_RECORD(a, b);
            r = GetRecvData8(p + 0x6E, GetRecvData8(p + 0x6D, GetRecvDataString(p + 0x2C, r)));
            GetRecvData8(p + 0x72, GetRecvData8(p + 0x71, GetRecvData8(p + 0x70, GetRecvData8(p + 0x6F, r))));
        }
        D_0064C60A[0]++;
    }
}

/* Sends the lobby server the command that follows the connection pair.
   File 2 only. */
void func_00557670(void) {
    SetSendCommand(send_work, 0x23);
    SetSendData8(send_work, D_00638E42[0]);
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
}

/* Reads a server notice, or reports the server's message.
   File 2 only. */
void Notice_Read(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        if (CnetSys_w.rres == 0) {
            GetRecvData32(f2_D_00671A24, GetRecvData32(f2_D_00671A20, recv_work));
            res.val = 0;
            res.id = 0xC;
            CnetSys_w.burst[0].cb(res, &res);
            return;
        }
        __cnet_Recv_ServerMessage();
        _cnetEvent_JumpCallBack(2, 0);
    }
}

/* Gives the first value of the last server notice.
   File 2 only. */
void ServerNotice_GetFirst(s32 *out) {
    *out = D_00671A20[0];
}

/* Gives the second value of the last server notice.
   File 2 only. */
void func_00557760(s32 *out) {
    *out = D_00671A24[0];
}

/* Receives the server's message and signals event 2.
   File 2 only. */
void Lbs_RecvServerMsg(void) {
    __cnet_Recv_ServerMessage();
    _cnetEvent_JumpCallBack(2, 0);
}

/* Records the result of a send request.
   File 2 only. */
void Request_SetResult(void *request, s8 result) {
    FIELD(request, s8, 0xC) = result;
}

/* Reads how many pieces a reply has, when it has no error, and returns to its caller.
   File 2 only. */
void func_00559300(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_NumOfPiece(D_0063C54C);
    }
    _cnet_Return_CallBack(0);
}

/* Cnet_GetPlazaName: lobby client, get plaza name.
   Copies plaza n's name into dst.
   File 2 only. */
s32 Cnet_GetPlazaName(s32 room, char *dst) {
    strcpy(dst, (u8 *)&CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x48BE);
    return 0;
}

/* Cnet_GetPlazaPlayerCounts: lobby client, get plaza player counts.
   Copies the first n player counts of a plaza into out.
   File 2 only. */
s32 Cnet_GetPlazaPlayerCounts(u16 room, u16 n, u16 *out) {
    s32 i;

    for (i = 0; i < n; i++) {
        out[i] = ((TwinRoomList *)((u8 *)&CnetSys_w + room * 0x164))->list[i];
    }
    return 0;
}

/* Cnet_GetPlazaExplanation: lobby client, get plaza explanation.
   Copies plaza n's explanation into dst.
   File 2 only. */
s32 Cnet_GetPlazaExplanation(s32 room, char *dst) {
    strcpy(dst, (u8 *)&CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x4902);
    return 0;
}

/* Lbs_GetLobbyCount: lobby server get lobby count.
   Gives the number of lobbies received.
   File 2 only. */
s32 Lbs_GetLobbyCount(u16 *out) {
    *out = D_0064FF3E[0];
    return 0;
}

/* Cnet_GetLobbyName: lobby client, get lobby name.
   Copies lobby n's name into dst.
   File 2 only. */
s32 Cnet_GetLobbyName(s32 room, char *dst) {
    strcpy(dst, (u8 *)&CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x56A6);
    return 0;
}

/* Cnet_GetLobbyStatus: lobby client, get lobby status.
   Gives lobby n's status byte.
   File 2 only. */
s32 Cnet_GetLobbyStatus(s32 room, u8 *out) {
    *out = *(D_006500CE + ((room & 0xFFFF) * CNET_ROOM_SIZE));
    return 0;
}

/* Cnet_GetLobbyExplanation: lobby client, get lobby explanation.
   Copies lobby n's explanation into dst.
   File 2 only. */
s32 Cnet_GetLobbyExplanation(s32 room, char *dst) {
    strcpy(dst, (u8 *)&CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x56EA);
    return 0;
}

/* Reply handler: reads how many lobbies there are.
   File 2 only. */
void Cnet_RecvLobbyCount(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_NumOfPiece(D_0064FF40);
    }
    _cnet_Return_CallBack(0);
}

/* Reads one setting from the reply, when it has no error, and returns to its caller.
   File 2 only. */
void func_0055B2B0(void) {
    u8 value;

    if (D_0064C69C[0] == 0) {
        __cnet_Recv_Byte(&value);
        D_00654904[0] = value;
    }
    _cnet_Return_CallBack(0);
}

/* Reads a second setting from the reply, when it has no error, and returns to its caller.
   File 2 only. */
void func_0055B3E0(void) {
    u8 value;

    if (D_0064C69C[0] == 0) {
        __cnet_Recv_Byte(&value);
        D_00654905[0] = value;
    }
    _cnet_Return_CallBack(0);
}

/* Reads a third setting from the reply, when it has no error, and returns to its caller.
   File 2 only. */
void func_0055BDF0(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_Byte(D_00654906);
    }
    _cnet_Return_CallBack(0);
}

/* Does nothing: an empty function the game keeps.
   File 2 only. */
void func_0055C220(void) {
}

/* Does nothing: an empty function the game keeps.
   File 2 only. */
void func_0055C230(void) {
}

/* Reads an id and then n values from the reply.
   File 2 only. */
void Reply_ReadIdAndValues(u16 n, u16 *id, u16 *vals) {
    int r = GetRecvData16(id, recv_work);
    s32 i;

    for (i = 0; i < n; i++) {
        r = GetRecvData16(vals, r);
        vals++;
    }
}

/* Writes where the user searched for was found: the three lobby levels and the kind.
   File 2 only. */
void UserSearch_GetPlace(u16 *cls, u16 *area, u16 *floor, u8 *kind) {
    *cls = D_0067E498[0];
    *area = D_0067E49A[0];
    *floor = D_0067E49C[0];
    *kind = D_0067E49F[0];
}

/* Sends the user search request to the lobby server.
   File 2 only. */
int UserSearch_Send(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_0055F710(arg0);
        return slot;
    }
    return -1;
}

/* Gives the found user's plaza, lobby, room and kind.
   File 2 only. */
void UserSearch_CopyPlace(u16 *cls, u16 *area, u16 *floor, u8 *kind) {
    *cls = D_0067E498[0];
    *area = D_0067E49A[0];
    *floor = D_0067E49C[0];
    *kind = D_0067E49F[0];
}

/* Reads where a searched user was found from the reply: the three lobby levels and the kind.
   File 2 only. */
void UserSearch_ReadPlace(void) {
    GetRecvData8(D_0067E49F,
                 GetRecvData16(D_0067E49C, GetRecvData16(D_0067E49A, GetRecvData16(D_0067E498, recv_work))));
}

/* Receives the patch data when the server has a patch.
   File 2 only. */
void Patch_Recv(void) {
    if (D_0064C4E8[0] != 0) {
        __cnet_Recv_PatchData();
    }
}

/* Does nothing: an empty function the game keeps.
   File 2 only. */
void func_005607A0(void) {
}

/* Does nothing: an empty function the game keeps.
   File 2 only. */
void func_00560960(void) {
}

/* Does nothing: an empty function the game keeps.
   File 2 only. */
void func_00560970(void) {
}

/* Runs a network library hook.
   File 2 only. */
void func_00560980(void) {
    func_703A40();
}

/* Does nothing: an empty function the game keeps.
   File 2 only. */
void func_00560990(void) {
}

/* Sends a chat message (cnet).
   File 2 only. */
void Chat_Send(void) {
    __cnet_SendSet_ChatMessage();
}

/* Reads a two-part reply and signals that a server notice has come.
   File 2 only. */
void func_00560B80(void) {
    GetRecvDataOption3(D_0066BE14, 0x300, GetRecvDataOption3(D_006850D0, 8, recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

/* Reads a two-part reply and signals that a server notice has come, for the second kind of notice.
   File 2 only. */
void func_00560DE0(void) {
    GetRecvDataOption3(D_0066BE14, 0x300, GetRecvDataOption3(D_006850D0, 8, recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

/* Does nothing: an empty function the game keeps.
   File 2 only. */
void func_00561B20(void) {
}

/* Receives the server's message and returns to the caller waiting for it.
   File 2 only. */
void Lbs_RecvServerMsgCb(void) {
    __cnet_Recv_ServerMessage();
    _cnet_Return_CallBack(0x2B);
}
