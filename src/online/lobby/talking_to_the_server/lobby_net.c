/* BOTH GAMES | online > lobby > talking to the server > lobby_net.c */
/* NETWK.BIN: the lobby client's callbacks, request slots and message helpers, with Monster Hunter 2's types: the
 * game registers a callback per event (cnLBS_Set_CallBackNoticeEvent), a request books a slot
 * (__cnetSub_Set_BgProcess) and its answer runs the slot's callback. Also the request to leave the annex
 * (cnLBS_Read_CurrentPlace, under a name that does not fit it yet). Start at __cnetSub_Set_BgProcess.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_net.c, and cnLBS_Read_CurrentPlace from its
 * src/lobby/net_level1_users_reply.c. */
#define LobbyMsg_GetU16 GetRecvData16
#define LobbyMsg_GetU32 GetRecvData32
#define LobbyMsg_GetU8 GetRecvData8
#define LobbyMsg_RecvU16 __cnet_Recv_Word
/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define LobbyPkt_Begin Mcs_SetSendCommand
#define LobbyPkt_BeginCmd SetSendCommand
#define LobbyPkt_End SetSendCommandLen
#define LobbyPkt_PutBytes SetSendStringData
#define LobbyPkt_PutU16 SetSendData16
#define LobbyPkt_PutU32 SetSendData32
#define LobbyPkt_PutU8 SetSendData8
#define LobbyPkt_Send Write_Socket
#define LobbyPkt_SetError SetSendResult
#define gLobbyPkt send_work
#define gLobbyRecvData recv_work
#define gLobbyRecvHdr recv_header
#define gNetHandlers pFunc
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"
#include "netwk_ver.h"

extern void (*gNetHandlers[])(NetMsg m, NetMsg *pm);

extern LobbyNet gLobbyNet;
extern LobbyHdr gLobbyRecvHdr;

/* Keeps the handler of event route. */
// src: MH2 0x00718470
// src: MH1 0x005AD140
void cnLBS_Set_CallBackNoticeEvent(s32 route, void (*handler)(NetMsg, NetMsg *)) {
    gNetHandlers[route] = handler;
}

/* Calls the handler of event route, if there is one, with kind 1 and the event. */
// src: MH2 0x00718490
// src: MH1 0x005AD160
void _cnetEvent_JumpCallBack(s32 route, s32 unused) {
    NetMsg msg;

    msg.flag = route;
    msg.kind = 1;
    if (gNetHandlers[(u16)route] != NULL) {
        gNetHandlers[(u16)route](msg, NULL);
    }
}

/* Frees every request slot. */
// src: MH2 0x00718570
// src: MH1 0x005AD240
void cnLBS_Init_LobbyBgProcess(void) {
    memset(gLobbyNet.req, 0, sizeof(gLobbyNet.req));
}

/* Takes a free request slot for a request about to be sent, with the callbacks of its reply; returns the slot, -1 if
   none is free. */
// src: MH2 0x007185B0
// src: MH1 0x005AD280
s32 __cnetSub_Set_BgProcess(u8 state, void (*onTick)(s32), void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    for (i = 0; i < NET_REQ_COUNT; i++) {
        if (gLobbyNet.req[i].state == NET_REQ_FREE) {
            gLobbyNet.req[i].state = state;
            gLobbyNet.req[i].unk19 = 0;
            gLobbyNet.req[i].onReply = onReply;
            gLobbyNet.req[i].onTick = onTick;
            return i;
        }
    }
    return -1;
}

/* The number of free request slots. */
// src: MH2 0x00718860
// src: MH1 0x005AD500
s32 __cnetSub_Get_RestBgWork(void) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < NET_REQ_COUNT; i++) {
        if (gLobbyNet.req[i].state == NET_REQ_FREE) {
            n++;
        }
    }
    return n;
}

/* Logs out of the lobby server (0x6002); returns the packet's sequence number. */
// src: MH2 0x00718C00
// src: MH1 0x005AD850
s32 __cnet_SendSet_Logout(void) {
    s32 seq;

    seq = LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_LOBBY_LEAVE);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
    return seq;
}

/* Asks the server to shut the connection down (0x6006); returns the packet's sequence number. */
// src: MH2 0x00718D20
// src: MH1 0x005AD970
s32 __cnet_SendSet_ShutDown(void) {
    s32 seq;

    seq = LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_LOGOUT);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
    return seq;
}

/* The server's request 0x6001, whether the line still holds: answers it and notes that it did. */
// src: MH2 0x00718E00
// src: MH1 0x005ADA50
void _cnet_RecvFromLbs_RequestLineCheck(void) {
    __cnet_SendSet_LineCheck();
    gLobbyNet.sentKeepalive = 1;
}

/* Answers 0x6001 (no payload). */
// src: MH2 0x00718E30
// src: MH1 0x005ADA80
void __cnet_SendSet_LineCheck(void) {
    LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_KEEPALIVE_ANSWER);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
}

/* The server's notice 0x6214: event 5 for its handler. */
// src: MH2 0x00718EA0
// src: MH1 0x005A9520
void _cnet_RecvFromLbs_NoticeAnnexLeaver(void) {
    _sub_InOutRoomMember(5);
}

/* Reads a byte of a message; returns the next field. */
// src: MH2 0x00718F10
// src: MH1 0x005ADB60
u8 *LobbyMsg_GetU8(void *dst, u8 *src) {
    *(u8 *)dst = *src;
    return src + 1;
}

/* Reads a big-endian u16 of a message; returns the next field. */
// src: MH2 0x00718F20
// src: MH1 0x005ADB70
u8 *LobbyMsg_GetU16(void *dst, u8 *src) {
    ((u8 *)dst)[1] = src[0];
    ((u8 *)dst)[0] = src[1];
    return src + 2;
}

/* Reads a big-endian u32 of a message; returns the next field. */
// src: MH2 0x00718F40
// src: MH1 0x005ADB90
u8 *LobbyMsg_GetU32(void *dst, u8 *src) {
    ((u8 *)dst)[3] = src[0];
    ((u8 *)dst)[2] = src[1];
    ((u8 *)dst)[1] = src[2];
    ((u8 *)dst)[0] = src[3];
    return src + 4;
}

/* Reads a string (a big-endian u16 length, then the characters) and ends it with a 0; returns the next field. */
// src: MH2 0x00718F70
// src: MH1 0x005ADBC0
u8 *GetRecvDataString(void *dst, u8 *src) {
    u16 n;

    n = (u16)(src[0] << 8) | src[1];
    memcpy(dst, src + 2, n);
    ((u8 *)dst)[n] = 0;
    return src + (n + 2);
}

/* Reads n bytes; returns the next field. */
// src: MH2 0x00718FE0
// src: MH1 0x005ADC30
u8 *GetRecvDataOption(void *dst, u8 *src, u16 n) {
    memcpy(dst, src, n);
    return src + n;
}

/* Reads a big-endian u16 length and that many bytes, of which at most max are kept; returns the next field. */
// src: MH2 0x00719020
// src: MH1 0x005ADC70
u8 *GetRecvDataOption3(void *dst, u16 max, u8 *src) {
    u16 n;
    s32 copy;

    n = (u16)(src[0] << 8) | src[1];
    copy = n;
    if (max < n) {
        copy = max;
    }
    if (copy != 0) {
        memcpy(dst, src + 2, (u16)copy);
    }
    return src + (n + 2);
}

/* Reads the first field of the message received, a u16. */
// src: MH2 0x007190E0
// src: MH1-SYM lobby 0x005ADD30
u8 *LobbyMsg_RecvU16(void *dst) {
    return LobbyMsg_GetU16(dst, gLobbyRecvData);
}

/* Reads the message received as two bytes and a string. */
// src: MH2 0x00719240
u8 *__cnet_Recv_ByteByteString(void *first, void *second, void *third) {
    return GetRecvDataString(third, LobbyMsg_GetU8(second, LobbyMsg_GetU8(first, gLobbyRecvData)));
}

/* Starts a message with its code rather than a command index, with the sequence number of the message received. */
// src: MH2 0x007193A0
// src: MH1 0x005ADFE0
void LobbyPkt_Begin(LobbyPkt *pkt, u16 rawCode) {
    s32 code;

    memset(pkt->data, 0, sizeof(pkt->data));
    code = rawCode;
    pkt->cmd[0] = code >> 8;
    pkt->cmd[1] = code;
    pkt->len = 0;
    pkt->pos = 0;
    pkt->magic = LOBBY_MAGIC_RAW;
    pkt->ff[0] = 255;
    pkt->ff[1] = 255;
    pkt->ff[2] = 255;
    pkt->flag = 0;
    pkt->err = 0;
    memcpy(pkt->echo, gLobbyRecvHdr.echo, 2);
}

/* Sets a reply's error byte: 255 refuses the server's request. */
// src: MH2 0x00719440
// src: MH1 0x005AE080
void LobbyPkt_SetError(LobbyPkt *pkt, u8 err) {
    pkt->err = err;
}

/* Ends the message: puts the payload's size in its header. */
// src: MH2 0x00719450
// src: MH1 0x005AE090
void LobbyPkt_End(LobbyPkt *pkt) {
    pkt->size[0] = pkt->pos >> 8;
    pkt->size[1] = pkt->pos;
}

/* Appends a byte to the payload.
   match: data[pos] is written as an offset from the packet's start, so that the two are added in the original's
   order */
// src: MH2 0x00719470
// src: MH1 0x005AE0B0
void LobbyPkt_PutU8(LobbyPkt *pkt, u8 value) {
    *((u8 *)pkt + pkt->pos + 16) = value;
    pkt->len++;
    pkt->pos++;
}

/* Appends a big-endian u16 to the payload. */
// src: MH2 0x007194A0
// src: MH1 0x005AE0E0
void LobbyPkt_PutU16(LobbyPkt *pkt, u16 value) {
    s32 wide = value;
    u8 *dst = &pkt->data[pkt->pos];

    dst[0] = wide >> 8;
    dst[1] = wide;
    pkt->len += 2;
    pkt->pos += 2;
}

/* Appends a big-endian u32 to the payload. */
// src: MH2 0x007194E0
// src: MH1 0x005AE120
void LobbyPkt_PutU32(LobbyPkt *pkt, u32 value) {
    u8 *dst = &pkt->data[pkt->pos];

    dst[0] = value >> 24;
    dst[1] = value >> 16;
    dst[2] = value >> 8;
    dst[3] = value;
    pkt->len += 4;
    pkt->pos += 4;
}

/* Appends n bytes to the payload as they are. */
// src: MH2 0x00719520
// src: MH1 0x005AE160
void LobbyPkt_PutBytes(LobbyPkt *pkt, void *src, u16 n) {
    memcpy(&pkt->data[pkt->pos], src, n);
    pkt->len += n;
    pkt->pos += n;
}

#define gLobbyCmdFlag lbs_category_tbl
#define gLobbyCmdHandler D_005E1540
#define gLobbyCmdHi lbs_command_tbl_h
#define gLobbyCmdKind D_005E1340
#define gLobbyCmdLo lbs_command_tbl_l
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"
#include "netwk_ver.h"

extern void (*gLobbyCmdHandler[])(void);
extern u8 gLobbyCmdHi[];
extern u8 gLobbyCmdLo[];
extern u8 gLobbyCmdKind[];
extern u8 gLobbyCmdFlag[];

/* Runs the handler of a message: the first entry of the command tables that is one to receive, with this code and
   category. Returns 1 when there was one. */
// src: MH2 0x007188F0 (same shape as __cnet_RecvFromLbs)
s32 __cnet_RecvFromLbs(u16 cmd, s32 kind, u8 flag) {
    s32 i;
    u16 code;

    for (i = 0; i < BY_GAME(0xF7, 0xFE); i++) {
        code = gLobbyCmdHi[i] << 8;
        code |= gLobbyCmdLo[i];
        if (gLobbyCmdKind[i] != LOBBY_KIND_SEND && cmd == code && gLobbyCmdFlag[i] == flag &&
            gLobbyCmdHandler[i] != NULL) {
            gLobbyCmdHandler[i]();
            return 1;
        }
    }
    return 0;
}

/* Shuts the connection down (0x6006); onReply gets the answer. Returns the request's slot, -1 if none is free. */
// src: MH2 0x00718B90
s32 LobbyReq_LobbyLeave(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendSet_ShutDown();
        return i;
    }
    return -1;
}

/* Leaves the annex (message 0x6211); onReply gets the server's answer. Returns the request's slot, -1 if none is
   free. The name is MH1's for a function of the same shape that asks something else; the right name waits for the
   callers' owner. */
// src: MH2 0x00705130
s32 cnLBS_Read_CurrentPlace(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_AnnexExit();
        return i;
    }
    return -1;
}
