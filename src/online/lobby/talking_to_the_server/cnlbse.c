/* BOTH GAMES | online > lobby > talking to the server > cnlbse.c */
/* NETWK.BIN: the lobby client's requests about plazas, lobbies, rooms and their annexes, and the server's answers.
 * - Plazas, lobbies and rooms: asking for their counts, names, user numbers, status and explanations
 *   (__cnet_SendReq_PieceCount on), entering and leaving them, and the answers with their member lists.
 * - A new room: creating it, then burst job 6 (__cnet_bgProg_RoomSetRule), which sends its name, password and rules.
 * - Matches: the match entry lists and their answers and notices.
 * - The login: cnLBS_LoginLobbyServer starts it; the answers with the user id, the first data and the patch data,
 *   and the echo the server sends back.
 * - Downloads: asking for a part of a file (__cnet_SendReq_DlData).
 * Each sender starts a message with its command index (SetSendCommand), adds the data and writes it to the socket.
 * Start at cnLBS_LoginLobbyServer for the login, or __cnet_SendReq_PieceCount for the plaza, lobby and room requests.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbse.c. __cnet_SendReq_PieceCount,
 * __cnet_SendReq_PieceName,
 * __cnet_SendReq_PieceJoinUser and __cnet_SendReq_PieceStatus are from its Monster Hunter G files
 * src/mhg/lobby/cnet/cnlbse_p15.c, cnlbse_p16.c, cnlbse_p34.c and cnlbse_p35.c. */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_ver.h"

/* The server's answer to registering the player's details (mini data): gives the result to the request's callback.
   Both games. */
void _cnet_RecvFromLbs_AnswerMiniDataRegist(void) {
    _cnet_Return_CallBack(0);
}

/* _cnet_CallBack_Result_RoomSetFinish: lobby client, call back result room set finish.
   The answer to burst job 6's last room setting: marks the step done (1) or failed (2).
   Both games. */
// src: MH1 0x005A83A0
void _cnet_CallBack_Result_RoomSetFinish(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[6].res = 1;
        return;
    }
    CnetSys_w.burst[6].res = 2;
}

/* Reads the game being joined; there is nothing to read.
   Both games. */
// src: MH1 0x005A8FC0
void __cnet_Recv_GameJoin(void) {
}

/* Reads a count of plazas, lobbies or rooms from the packet.
   Both games. */
// src: MH1 0x005A8FD0
void __cnet_Recv_NumOfPiece(u16 *d) {
    GetRecvData16(d, recv_work);
}

void __cnet_Recv_AnnexMember();
/* _cnet_RecvFromLbs_AnswerAnnexEntry: message from the lobby server, answer annex entry.
   The server's answer to entering the annex: gives the result to the request's callback.
   Both games. */
void _cnet_RecvFromLbs_AnswerAnnexEntry(void) {
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_AnswerAnnexMember: message from the lobby server, answer annex member.
   The server's answer with the annex's members: reads them and reports to the request's callback.
   Both games. */
// src: MH1 0x005A94A0 (same shape as MH1's _cnet_RecvFromLbs_AnswerAnnexMember; calls __cnet_Recv_AnnexMember)
void _cnet_RecvFromLbs_AnswerAnnexMember(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_AnnexMember();
    }
    _cnet_Return_CallBack(0);
}

/* Someone came into the annex: reads who it was.
   Both games. */
// src: MH1 0x005A9530
void _cnet_RecvFromLbs_NoticeAnnexCommer(void) {
    _sub_InOutRoomMember(4);
}

void __cnet_Recv_LobbyMember();
/* _cnet_RecvFromLbs_AnswerLobbyMember: message from the lobby server, answer lobby member.
   The server's answer with the lobby's members: reads them and reports to the request's callback.
   Both games. */
// src: MH1 0x005A96C0 (same shape as MH1's _cnet_RecvFromLbs_AnswerLobbyMember; calls __cnet_Recv_LobbyMember)
void _cnet_RecvFromLbs_AnswerLobbyMember(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_LobbyMember();
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_NoticeLobbyLeaver: message from the lobby server, notice lobby leaver.
   Someone left the lobby: reads who it was.
   Both games. */
// src: MH1 0x005A9860
void _cnet_RecvFromLbs_NoticeLobbyLeaver(void) {
    _sub_InOutRoomMember(1);
}

/* Someone came into the lobby: reads who it was.
   Both games. */
// src: MH1 0x005A9870
void _cnet_RecvFromLbs_NoticeLobbyCommer(void) {
    _sub_InOutRoomMember(0);
}

/* cnLBS_Read_TimingValue: lobby server request, read timing value.
   Enters the annex (message 0x6210); the callback gets the server's answer. Returns the request's slot, -1 when none
   is free. The name is MH1's for a function of the same shape that asks something else; the right name waits for the
   callers' owner.
   Both games. */
// src: MH1 0x005A9E70 has the same shape (it sends 0x6890)
int cnLBS_Read_TimingValue(int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_AnnexEntry();
        return slot;
    }
    return -1;
}

/* __cnet_SendReq_AnnexEntry: request to the lobby server, annex entry.
   Sends the request to enter the annex (0x6210); returns the packet's sequence number.
   Both games. */
// src: guess in Capcom's pattern; MH1 0x005A9F50 has the same shape (it sends 0x6890)
int __cnet_SendReq_AnnexEntry(void) {
    int cmd = SetSendCommand(&send_work, LBS_CMD(0xD3, 0xD8)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* _cnet_RecvFromLbs_RequestConnectionPair: message from the lobby server, request connection pair.
   The server asks for the login key: keeps its number and answers with the encoded key and password.
   File 1 only. */
// src: MH1 0x005AA590
void _cnet_RecvFromLbs_RequestConnectionPair(void) {
    GetRecvData16(CNWP(0xFEE), &recv_work);
    __cnet_SendSet_ConnectionPair();
}

/* _cnet_RecvFromLbs_RequestFirstData: message from the lobby server, request first data.
   The server asks for the login's first data: sends echoes first when the line is to be timed, else the data.
   Both games. */
// src: MH1 0x005AA5C0
void _cnet_RecvFromLbs_RequestFirstData(void) {
    if (CNW(u8, 0x1034) != 0) {
        __cnet_SendReq_EchoPacket();
        return;
    }
    __cnet_SendSet_FirstData();
}

/* cnLBS_Send_UserMiniData: lobby server request, send user mini data.
   Registers the player's mini data with the server. Returns the request's slot, -1 when none is free.
   File 1 only. */
// src: MH1 0x005AA790
int cnLBS_Send_UserMiniData(int data, int len, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendSet_MiniDataRegist(data, len);
        return slot;
    }
    return -1;
}

/* cnLBS_Read_MatchEntryJoinUser: lobby server request, read match entry join user.
   Asks the server which users wait to enter a room's match; the callback gets the answer. Returns the request's slot,
   -1 when none is free.
   Both games. */
// src: MH1 0x005A5070 (same shape as cnLBS_Read_RoomJoinInfo)
int cnLBS_Read_MatchEntryJoinUser(int room, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_MatchEntryUser(room);
        return slot;
    }
    return -1;
}

int cnLBS_Set_RoomRuleFinish();
int __cnet_SendReq_RoomSetName();
int __cnet_SendReq_RoomSetPassword();
int __cnet_SendReq_RoomSetRule();

/* Burst job 6's steps: sends the new room's name, its password (when there is one and the server allows it) and each
   rule the server allows to be set, then says it is finished and reports how it went. Outbreak keeps the room's
   settings where MH1 keeps CNET_RULE, without the explanation: the name at unk_0x137A, the password at 0x41 and the
   chosen value of each rule from 0x4A. The rule count is ruletbl.unk_0x2, which bounds the loop here.
   Both games. */
void __cnet_bgProg_RoomSetRule(void) {
    CNET_RES res;
    s32 i;
    CNET_BURST *const b = &CnetSys_w.burst[6];
    void (*cb)();

    if (b->state != 0) switch (b->x21) {
    case 0:
        b->x21 = 2;
        b->res = 0;
        __cnet_SendReq_RoomSetName(CnetSys_w.unk_0x137A);
        if (((char *)CnetSys_w.unk_0x137A)[0x41] != 0 && CnetSys_w.ruletbl.pw_perm == 1) {
            __cnet_SendReq_RoomSetPassword(&CnetSys_w.unk_0x137A[0x41]);
        }
        break;
    case 2:
        b->x21 = 4;
        for (i = 0; i < CnetSys_w.ruletbl.unk_0x2; i++) {
            if (CnetSys_w.ruletbl.e[i].perm == 1) {
                __cnet_SendReq_RoomSetRule(i & 0xFF, CnetSys_w.unk_0x137A[0x4A + i]);
            }
        }
        break;
    case 1:
    case 3:
        break;
    case 4:
        b->x21++;
        cnLBS_Set_RoomRuleFinish(_cnet_CallBack_Result_RoomSetFinish);
        break;
    case 5:
        if (b->res == 1) {
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            cb = b->cb;
            cb(res, &res, b);
        } else if (b->res == 2) {
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            cb = b->cb;
            cb(res, &res, b);
        }
        break;
    }
}

/* LobbyPkt_TownMsgTo: lobby packet, town message to.
   Asks for the name of one of a rule's choices (0x6608); returns the packet's sequence number.
   Both games. */
// src: MH1 0x005A8F20 (same shape as MH1's __cnet_SendReq_RuleControl; sends 0x6608 ATTRDESCRIPT (query))
int LobbyPkt_TownMsgTo(int room, int rule, int choice) {
    int seq = SetSendCommand(&send_work, LBS_CMD(0x62, 0x66)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendData8(&send_work, rule);
    SetSendData8(&send_work, choice);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_RoomSetPassword: request to the lobby server, room set password.
   Sends the new room's password (request 0x660A); returns the packet's sequence number.
   Both games. */
// src: MH1 0x005A91F0 (same shape as MH1's __cnet_SendReq_RoomSetName)
int __cnet_SendReq_RoomSetPassword(int password) {
    int seq = SetSendCommand(&send_work, LBS_CMD(0x68, 0x6C)) & 0xFFFF;
    SetSendStringData2(&send_work, password, strlen(password) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_RoomSetRule: request to the lobby server, room set rule.
   Sends the choice for one rule of the new room (request 0x660B); returns the packet's sequence number.
   Both games. */
int __cnet_SendReq_RoomSetRule(int rule, int choice) {
    int seq = (u16)SetSendCommand(&send_work, LBS_CMD(0x6A, 0x6E));

    SetSendData8(&send_work, rule);
    SetSendData8(&send_work, choice);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_AppointJump: request to the lobby server, appoint jump.
   Jumps to a chosen plaza, lobby and room (request 0x6209); returns the packet's sequence number.
   Both games. */
// src: guess in Capcom's pattern: sends 0x6209; MH1 has no such function (same shape as MH1 0x005A8F20)
int __cnet_SendReq_AppointJump(int plaza, int lobby, int room) {
    int seq = SetSendCommand(&send_work, LBS_CMD(0x2D, 0x31)) & 0xFFFF;
    SetSendData16(&send_work, plaza);
    SetSendData16(&send_work, lobby);
    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_RoomSetName: request to the lobby server, room set name.
   Sends the new room's name (request 0x6609); returns the packet's sequence number.
   Both games. */
// src: MH1 0x005A91F0 (same shape as MH1's __cnet_SendReq_RoomSetName)
int __cnet_SendReq_RoomSetName(int name) {
    int seq = SetSendCommand(&send_work, LBS_CMD(0x66, 0x6A)) & 0xFFFF;
    SetSendStringData2(&send_work, name, strlen(name) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_RuleControl: request to the lobby server, rule control.
   Asks for the values of one choice of a room's rule (request 0x660E); returns the packet's sequence number.
   Both games. */
// src: MH1 0x005A8F20 (same shape as MH1's __cnet_SendReq_RuleControl; sends 0x660E ATTRATTRIB (query))
int __cnet_SendReq_RuleControl(int room, int rule, int choice) {
    int seq = SetSendCommand(&send_work, LBS_CMD(0x64, 0x68)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendData8(&send_work, rule);
    SetSendData8(&send_work, choice);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for one part of a downloaded file (request 0x6882): the file's number, where the part starts in the file and
   how many bytes it holds. Returns the packet's sequence number.
   Both games. */
// src: guess in Capcom's pattern: sends 0x6882; MH1 has no such function (same shape as MH1 0x005A8F20)
int __cnet_SendReq_DlData(int file, int offset, int length) {
    int seq = SetSendCommand(&send_work, LBS_CMD(0xCC, 0xD0)) & 0xFFFF;
    SetSendData8(&send_work, file);
    SetSendData32(&send_work, offset);
    SetSendData32(&send_work, length);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for the number of plazas (kind 0, request 0x6203), lobbies (1, 0x6301) or rooms (2, 0x6401); returns the
   packet's sequence number.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MHG 0x005ACED0 (sends 0x6203, 0x6301 or 0x6401: the counts; MH1 puts __cnet_SendReq_PieceCount first in this run)
int __cnet_SendReq_PieceCount(kind)
int kind; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(0x31, 0x35)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(0x45, 0x49)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(0x76, 0x7A)) & 0xFFFF;
        break;
    }
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for the name of a plaza (kind 0, request 0x6204), lobby (1, 0x6302) or room (2, 0x6402); returns the packet's
   sequence number.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MHG 0x005ACF80
int __cnet_SendReq_PieceName(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(0x33, 0x37)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(0x47, 0x4B)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(0x78, 0x7C)) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for the number of users in a plaza (kind 0, request 0x6205), lobby (1, 0x6303) or room (2, 0x6403); returns
   the packet's sequence number.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MHG 0x005AD050
int __cnet_SendReq_PieceJoinUser(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(0x35, 0x39)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(0x49, 0x4D)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(0x7B, 0x7F)) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for the status of a plaza (kind 0, request 0x6206), lobby (1, 0x6304) or room (2, 0x6404); returns the
   packet's sequence number.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MHG 0x005AD120
int __cnet_SendReq_PieceStatus(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(0x38, 0x3C)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(0x4C, 0x50)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(0x7E, 0x82)) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Leaves the plaza (kind 0, request 0x6306), lobby (1, 0x6408) or room (2, 0x6501) the player is in; returns the
   packet's sequence number.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005A8B20
int __cnet_SendReq_PieceExit(kind)
int kind; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(0x3E, 0x42)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(0x43, 0x47)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(0x70, 0x74)) & 0xFFFF;
        break;
    }
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for the explanation of a plaza (kind 0, request 0x620A), lobby (1, 0x6308) or room (2, 0x640D); returns the
   packet's sequence number.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005A88F0
int __cnet_SendReq_PieceExplain(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(0x3B, 0x3F)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(0x4F, 0x53)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(0x8B, 0x8F)) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Enters a plaza (kind 0, request 0x6207), lobby (1, 0x6305) or room (2, 0x6406); returns the packet's sequence
   number.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005A89C0
int __cnet_SendReq_PieceEntry(kind, id)
int kind;
int id; {
    int seq;

    switch (kind & 0xFFFF) {
    case 0:
        seq = SetSendCommand(&send_work, LBS_CMD(0x2F, 0x33)) & 0xFFFF;
        break;
    case 1:
        seq = SetSendCommand(&send_work, LBS_CMD(0x41, 0x45)) & 0xFFFF;
        break;
    case 2:
        seq = SetSendCommand(&send_work, LBS_CMD(0x6E, 0x72)) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Reads a byte and a string from the received packet.
   Both games. */
// src: MH1 0x005ADD50 (same shape as __cnet_Recv_PieceName)
void __cnet_Recv_ByteString(void *a, void *b) {
    GetRecvDataString(b, GetRecvData8(a, recv_work));
}

/* __cnet_SendReq_RoomEntry: request to the lobby server, room entry.
   Enters a room with a password (request 0x6406); returns the packet's sequence number.
   Both games. */
// src: MH1 0x005A8A90
int __cnet_SendReq_RoomEntry(int room, int password) {
    int seq = SetSendCommand(&send_work, LBS_CMD(0x6E, 0x72)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendStringData2(&send_work, password, strlen(password) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Reads an id and a name from the received packet.
   Both games. */
// src: MH1 0x005A8FE0
void __cnet_Recv_PieceName(void *a, void *b) {
    GetRecvDataString(b, GetRecvData16(a, recv_work));
}

/* Reads two halfwords from the received packet.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005A9020 (same shape as __cnet_Recv_WordWord)
void __cnet_Recv_PieceJoinUser(a0, a1)
void *a0;
void *a1; {
    GetRecvData16(a1, GetRecvData16(a0, recv_work));
}

/* Reads an id and a status byte from the received packet.
   Both games. */
// src: MH1 0x005A90B0
void __cnet_Recv_PieceStatus(void *a, void *b) {
    GetRecvData8(b, GetRecvData16(a, recv_work));
}

/* Reads an id and an explanation from the received packet.
   Both games. */
// src: MH1 0x005A90F0
void __cnet_Recv_PieceExplain(void *a, void *b) {
    GetRecvDataString(b, GetRecvData16(a, recv_work));
}

/* __cnet_SendReq_RoomCreate: request to the lobby server, room create.
   Creates a room (request 0x6407); returns the packet's sequence number.
   Both games. */
// src: MH1 0x005A9180
int __cnet_SendReq_RoomCreate(int room) {
    int seq = SetSendCommand(&send_work, LBS_CMD(0x52, 0x56)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser: message from the lobby server, answer lobby match entry user.
   The answer to or notice of 0x640F: keeps its three halfwords.
   Both games. */
// src: MH1 0x005A93E0
void _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser(void) {
    if (CnetSys_w.rres == 0) {
        GetRecvData16(CNWP(0x302F4), GetRecvData16(CNWP(0x302F2), GetRecvData16(CNWP(0x302F0), &recv_work)));
    }
    _cnet_Return_CallBack(0x22);
}

/* _cnet_RecvFromLbs_BothAnnexJoinUser: message from the lobby server, both annex join user.
   The number of users in the annex: keeps it.
   Both games. */
// src: MH1 0x005A9460
void _cnet_RecvFromLbs_BothAnnexJoinUser(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_Word(CNWP(0x302FC));
    }
    _cnet_Return_CallBack(0x23);
}

/* Gives a room's two counts of users entered for the match.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005A9900
int cnLBS_Get_MatchEntryJoinUser(idx, a, b)
int idx;
u16 *a;
u16 *b; {
    if (idx != 0) {
        *a = CnetSys_w.room[(u16)idx - 1].ma;
        *b = CnetSys_w.room[(u16)idx - 1].mb;
    }
    return 0;
}

s32 __cnet_SendReq_AnnexMember(void);

/* Clears the annex's member list and asks for it; cb is the callback. Returns the request's slot, -1 when none is
   free.
   Both games. */
int Annex_RequestMemberList(int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        memset(CnetSys_w.annex_member, 0, sizeof(CnetSys_w.annex_member));
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_AnnexMember();
        return slot;
    }
    return -1;
}

/* _cnet_RecvFromLbs_AnswerMatchEntryUser: message from the lobby server, answer match entry user.
   A room's two counts of users entered for the match: stores them in the room table.
   Both games. */
// src: MH1 0x005A9940
void _cnet_RecvFromLbs_AnswerMatchEntryUser(void) {
    u16 id;

    if (CnetSys_w.rres == 0) {
        GetRecvData16(&CnetSys_w.room[id - 1].mb,
            GetRecvData16(&CnetSys_w.room[id - 1].ma, GetRecvData16(&id, recv_work)));
        CnetSys_w.room[id - 1].flags |= 0x40;
        CnetSys_w.last_id = id;
    }
    _cnet_Return_CallBack(0x21);
}

/* _cnet_RecvFromLbs_NoticeMatchEntryUser: message from the lobby server, notice match entry user.
   The counts of users entered for the match changed in the player's room: stores them in the room table.
   Both games. */
// src: MH1 0x005A9A00
void _cnet_RecvFromLbs_NoticeMatchEntryUser(void) {
    int id;

    if (CnetSys_w.rres == 0) {
        id = CNW(u8, 0x4060);
        GetRecvData16(&CnetSys_w.room[id - 1].mb, GetRecvData16(&CnetSys_w.room[id - 1].ma, recv_work));
        CnetSys_w.last_id = id;
    }
    _cnet_Return_CallBack(0x21);
}

/* A user of the player's room entered for the match: keeps the user's id and type as the room's one member.
   Both games. */
// src: MH1 0x005A9C00
void _cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList(void) {
    u16 id;
    int p;
    u8 *member;

    if (CnetSys_w.rres == 0) {
        memset(CnetSys_w.extra_member, 0, CNET_MEMBER_SIZE);
        p = GetRecvData16(&id, recv_work);
        if (id != CNW(u8, 0x4060)) {
            return;
        }
        member = CnetSys_w.room_member;
        CnetSys_w.n_room_member = 1;
        GetRecvData8(member + CNET_USER_SIZE, GetRecvDataOption3(member, 8, p));
    }
    _cnet_Return_CallBack(0x28);
}

/* cnLBS_Init_LoginLobbyServer: lobby server request, set up login lobby server.
   Clears the request and burst slots, the place the player is in and the battle result.
   Both games. */
// src: MH1 0x005AA0F0
void cnLBS_Init_LoginLobbyServer(void) {
    CNW(s32, 8) = 0;
    CnetSys_w.active = 0;
    memset(CnetSys_w.bg, 0, sizeof(CnetSys_w.bg));
    memset(CnetSys_w.burst, 0, sizeof(CnetSys_w.burst));
    memset(CNWP(0x4058), 0, 0xA);
    memset(&CnetSys_w.batres, 0, 0x84);
}

/* cnLBS_LoginLobbyServer: lobby server request, login lobby server.
   Starts a login to the lobby server in burst slot 0; -1 when one is already running.
   Both games. */
// src: MH1 0x005AA170
int cnLBS_LoginLobbyServer(CNET_LOGIN cfg, int cb) {
    if (CnetSys_w.burst[0].state == 0) {
        CnetSys_w.login = cfg;
        CnetSys_w.x14 = 0;
        CnetSys_w.active = 1;
        CnetSys_w.echo_n = 0;
        CnetSys_w.echo_sum = 0;
        memset(&CnetSys_w.acct, 0, sizeof(CnetSys_w.acct));
        memset(CnetSys_w.login_users, 0, sizeof(CnetSys_w.login_users));
        CnetSys_w.xff0 = 0;
        CnetSys_w.xff4 = 0x1000;
        CnetSys_w.xff8 = CnetSys_w.loginbuf.b;
        memset(&CnetSys_w.warnmsg, 0, sizeof(CnetSys_w.warnmsg));
        memset(&CnetSys_w.loginbuf, 0, sizeof(CnetSys_w.loginbuf));
        CnetSys_w.burst[0].cb = (void *)cb;
        CnetSys_w.burst[0].state = 1;
        CnetSys_w.burst[0].x21 = 0;
        CnetSys_w.burst[0].run = 0;
        return 0;
    }
    return -1;
}

/* cnLBS_Set_LoginFirstData: lobby server request, set login first data.
   Sets the first data sent after the login.
   Both games. */
// src: MH1 0x005AA2D0
int cnLBS_Set_LoginFirstData(CNET_FIRSTDATA *src) {
    CnetSys_w.firstdata = *src;
    return 0;
}

extern char D_005F2E18[];

/* Logs in as the user id with a handle and mini data; id 0 asks the server for a new user.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005AA310
int cnLBS_Send_LoginUserAccount(id, handle, mini)
char *id;
char *handle;
void *mini; {
    int n;

    memset(&CnetSys_w.acct, 0, sizeof(CnetSys_w.acct));
    strncpy(&CnetSys_w.acct.b[8], handle, strlen(handle));
    memcpy(&CnetSys_w.acct.b[0x1C], mini, 0xF0);
    if (id == 0) {
        strncpy(CnetSys_w.login_users[3].id, D_005F2E18 /* "******" */, 6);
        memset(&CnetSys_w.acct, 0, 8);
    } else {
        strncpy(CnetSys_w.login_users[3].id, id, 6);
        strncpy(&CnetSys_w.acct, id, 6);
    }
    n = strlen(handle);
    strncpy(CnetSys_w.login_users[3].handle, handle, n);
    CnetSys_w.login_users[3].handle[n] = 0;
    __cnet_SendReq_UserID();
    return 0;
}

/* cnetGet_Login_NoOfUserAccount: lobby client, get login no of user account.
   The number of users the login server returned.
   Both games. */
// src: MH1 0x005AA430
u8 cnetGet_Login_NoOfUserAccount(void) {
    return CnetSys_w.n_login_user;
}

/* cnetGet_Login_DecideUserID: lobby client, get login decide user ID.
   Copies out the id of the user who logs in (the fourth entry of the user list).
   Both games. */
// src: MH1 0x005AA530
int cnetGet_Login_DecideUserID(char *d) {
    strcpy(d, CnetSys_w.login_users[3].id);
    return 0;
}

/* cnetGet_Login_DecideUserHandle: lobby client, get login decide user handle.
   Copies out the handle of the user who logs in.
   Both games. */
// src: MH1 0x005AA560
int cnetGet_Login_DecideUserHandle(char *d) {
    strcpy(d, CnetSys_w.login_users[3].handle);
    return 0;
}

/* _cnet_RecvFromLbs_AnswerEchoPacket: message from the lobby server, answer echo packet.
   An echo came back: sends the next one, and after the fourth sends the first data with the average time.
   match: both senders take nothing, but the original loads t into the first argument register before each call;
   lbnet_proto.h declares them without a prototype, so passing t compiles.
   File 1 only. */
// src: MH1 0x005AA600
void _cnet_RecvFromLbs_AnswerEchoPacket(void) {
    int t = (CnetSys_w.rcnt * 0x10) & 0xFFFF;

    CnetSys_w.echo_sum += t;
    CnetSys_w.echo_n++;
    if (CnetSys_w.echo_n < 4) {
        __cnet_SendReq_EchoPacket(t);
        return;
    }
    CnetSys_w.firstdata.h[14] = (u32)CnetSys_w.echo_sum >> 2;
    __cnet_SendSet_FirstData(t);
}

/* _cnet_RecvFromLbs_AnswerUserId: message from the lobby server, answer user ID.
   The answer to the user id: gives the decided id and handle to the login's callback (result 2, or 7 on an error).
   Both games. */
// src: MH1 0x005AA6E0
void _cnet_RecvFromLbs_AnswerUserId(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        if (CnetSys_w.rres == 0) {
            __cnet_Recv_UserID();
            cnetGet_Login_DecideUserID(CnetSys_w.decide_id);
            cnetGet_Login_DecideUserHandle(CnetSys_w.decide_handle);
            res.val = 0;
            res.id = 2;
            CnetSys_w.burst[0].cb(res, &res);
            return;
        }
        __cnet_Recv_ServerMessage();
        res.val = -1;
        res.id = 7;
        CnetSys_w.burst[0].cb(res, &res);
    }
}

/* _cnet_RecvFromLbs_NoticePatchData: message from the lobby server, notice patch data.
   A part of a patch: appends it to the download while a login is running.
   File 1 only. */
// src: MH1 0x005ACD60
void _cnet_RecvFromLbs_NoticePatchData(void) {
    if (CnetSys_w.burst[0].state != 0) {
        __cnet_Recv_PatchData();
    }
}

int memcmp(const void *, const void *, int);

/* The entry types of the room's members (the answer to 0x6413): sets the type of each member listed, found by id.
   Both games. */
void _cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList(void) {
    u8 id[8];
    u16 length;
    u8 count;
    u8 type;
    int next;
    s32 i;
    s32 j;

    if (CnetSys_w.rres == 0) {
        next = GetRecvData16(&length, recv_work);
        next = GetRecvData8(&count, next);
        if (count != 0) {
            for (i = 0; i < count; i++) {
                memset(id, 0, 8);
                next = GetRecvDataOption3(id, 8, next);
                next = GetRecvData8(&type, next);
                for (j = 0; j < CNET_MEMBERS; j++) {
                    if (memcmp(id, CnetSys_w.room_member + j * CNET_MEMBER_SIZE, 8) == 0) {
                        CnetSys_w.room_member[j * CNET_MEMBER_SIZE + CNET_USER_SIZE] = type;
                    }
                }
            }
        }
    }
    _cnet_Return_CallBack(0);
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
/* The id cnlbse.c gives the fourth login user. (The six words before it are palette_ng_sub's switch table, which
   its C now makes.) */
char D_005F2E18[8] = "******";
#else
/* D_005F2E00 is the jump table of palette_ng_sub, built from C. */
char D_005F2E18[8] = "******";
#endif
