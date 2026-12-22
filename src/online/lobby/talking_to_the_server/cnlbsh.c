/* BOTH GAMES | online > lobby > talking to the server > cnlbsh.c */
/* NETWK.BIN: the lobby client's packet writer and readers: starting a message, adding bytes, words and strings, the
 * encoding of a packet, and reading the same back from a received one; also logging out and the server's notices.
 * Start at SetSendCommand, which begins nearly every message.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbsh.c. */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"

/* cnLBS_LogoutLobbyServer: lobby server request, logout lobby server.
   Logs out of the lobby server; cb is the callback. Returns the request's slot, -1 when none is free.
   Both games. */
// src: MH1 0x005AD7E0
int cnLBS_LogoutLobbyServer(int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendSet_Logout();
        return slot;
    }
    return -1;
}

/* _cnet_RecvFromLbs_AnswerLogOut: message from the lobby server, answer log out.
   The answer to request 0x6002: gives the result to the request's callback.
   Both games. */
// src: MH1 0x005AD8A0 (same shape as _cnet_RecvFromLbs_AnswerShutDown)
void _cnet_RecvFromLbs_AnswerLogOut(void) {
    CNET_RES res;

    if (CnetSys_w.rcat == 2) {
        if (CnetSys_w.rres == 0) {
            res.val = 0;
        } else {
            res.val = -1;
            __cnet_Recv_ServerMessage();
        }
        __cnetSub_Return_BgProcess(CNET_RES_PASS(res), 1, 0);
    }
}

/* _cnet_RecvFromLbs_AnswerShutDown: message from the lobby server, answer shut down.
   The answer to the shutdown request (0x6006): gives the result to the request's callback.
   Both games. */
// src: MH1 0x005AD9C0
void _cnet_RecvFromLbs_AnswerShutDown(void) {
    CNET_RES res;

    if (CnetSys_w.rcat == 2) {
        if (CnetSys_w.rres == 0) {
            res.val = 0;
        } else {
            res.val = -1;
            __cnet_Recv_ServerMessage();
        }
        __cnetSub_Return_BgProcess(CNET_RES_PASS(res), 1, 0);
    }
}

/* _cnet_RecvFromLbs_NoticeShutDown: message from the lobby server, notice shut down.
   The server shuts down: keeps its message and raises event 2.
   File 1 only. */
// src: MH1 0x005ADAC0
void _cnet_RecvFromLbs_NoticeShutDown(void) {
    __cnet_Recv_ServerMessage();
    _cnetEvent_JumpCallBack(2, 0);
}

/* _cnet_RecvFromLbs_NoticeShutDownOpponent: message from the lobby server, notice shut down opponent.
   Notice 0x6004, another player was cut off: raises event 6.
   Both games. */
// src: MH1 0x005ADAF0
void _cnet_RecvFromLbs_NoticeShutDownOpponent(void) {
    _cnetEvent_JumpCallBack(6, 0);
}

/* _cnet_RecvFromLbs_NoticeMatchCancel: message from the lobby server, notice match cancel.
   The match is cancelled: keeps the server's message and raises event 7.
   Both games. */
// src: MH1 0x005ADB00
void _cnet_RecvFromLbs_NoticeMatchCancel(void) {
    __cnet_Recv_ServerMessage();
    _cnetEvent_JumpCallBack(7, 0);
}

/* _cnet_RecvFromLbs_NoticeLobbyFull: message from the lobby server, notice lobby full.
   The lobby is full: keeps the server's message and raises event 8.
   Both games. */
// src: MH1 0x005ADB30
void _cnet_RecvFromLbs_NoticeLobbyFull(void) {
    __cnet_Recv_ServerMessage();
    _cnetEvent_JumpCallBack(8, 0);
}

/* Sets the packet's category.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005AE070
void SetSendCategory(w, v)
SEND_WORK *w;
s8 v; {
    w->cat = v;
}

/* Appends a string to the packet, encoded, after its length and sum.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005AE1C0
void SetSendStringData2(w, src, len)
SEND_WORK *w;
char *src;
int len; {
    char buf[0x108];
    int n;

    n = lbs_encode_ex(buf, src, (((w->seq_h << 8) & 0xFFFF) + w->seq_l) & 0xFFFF, len & 0xFFFF, CnetSys_w.xfee);
    SetSendData16(w, ((u16)len + 2) & 0xFFFF);
    SetSendData16(w, n & 0xFFFF);
    SetSendStringData(w, buf, len);
}

/* Appends a string to the packet, encoded, after its length and sum; the same code as SetSendStringData2.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005AE260
void SetSendEncodeStringData(w, src, len)
SEND_WORK *w;
char *src;
int len; {
    char buf[0x108];
    int n;

    n = lbs_encode_ex(buf, src, (((w->seq_h << 8) & 0xFFFF) + w->seq_l) & 0xFFFF, len & 0xFFFF, CnetSys_w.xfee);
    SetSendData16(w, ((u16)len + 2) & 0xFFFF);
    SetSendData16(w, n & 0xFFFF);
    SetSendStringData(w, buf, len);
}

/* Sends the packet, its 12-byte header included.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005AE300
void Write_Socket(w)
SEND_WORK *w; {
    CpInetTcpSend(CnetSys_w.sock, &w->magic, (s16)(w->total + 0xC));
}

int __cnet_SendReq_RoomSetFinish(void);

/* cnLBS_Set_RoomRuleFinish: lobby server request, set room rule finish.
   Ends the settings of a new room; cb is the callback. Returns the request's slot, -1 when none is free.
   Both games. */
// src: MH1 0x005A53E0 (same shape as cnLBS_LogoutLobbyServer)
int cnLBS_Set_RoomRuleFinish(int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RoomSetFinish();
        return slot;
    }
    return -1;
}

/* Reads the server's message from the received packet.
   Both games. */
// src: MH1 0x005ADCE0
void __cnet_Recv_ServerMessage(void) {
    memset(CnetSys_w.srvmsg, 0, sizeof(CnetSys_w.srvmsg));
    GetRecvDataOption3(CnetSys_w.srvmsg, sizeof(CnetSys_w.srvmsg), recv_work);
}

/* Starts a packet: command cmd's code and category, and the next sequence number (an answer repeats the request's).
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005ADEE0
u16 SetSendCommand(w, cmd)
SEND_WORK *w;
int cmd; {
    int c;

    memset(w->data, 0, sizeof(w->data));
    c = cmd & 0xFFFF;
    w->cmd_h = lbs_command_tbl_h[c];
    w->cmd_l = lbs_command_tbl_l[c];
    w->cat = lbs_category_tbl[c];
    w->total = 0;
    w->len = 0;
    w->magic = 0x81;
    if (w->cat == 2) {
        send_work.seq_h = recv_header[6];
        send_work.seq_l = recv_header[7];
    } else {
        seq_no++;
        w->seq_h = (int)seq_no >> 8;
        w->seq_l = seq_no;
    }
    w->x0D = 0xFF;
    w->x0E = 0xFF;
    w->x0F = 0xFF;
    w->x0C = 0;
    return seq_no;
}

/* Encodes len bytes with the 8-byte key string, the key and their position; returns the sum of the plain bytes, -1
   without a buffer.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005AE320
int lbs_encode_ex(out, in, key, len, extra)
u8 *out;
u8 *in;
int key;
int len;
int extra; {
    u8 c;
    int i;
    int sum = 0;

    if (out == 0 || in == 0) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        c = *in;
        *out = c ^ encrypt_str[i & 7] ^ (extra + ((key & 0xFF) + i));
        sum += c;
        in++;
        out++;
    }
    return sum & 0x7FFF;
}

/* Reads a byte from the received packet.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005ADD20
void __cnet_Recv_Byte(dst)
void *dst; {
    GetRecvData8(dst, recv_work);
}

/* Reads two halfwords from the received packet.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005ADE10
void __cnet_Recv_WordWord(first, second)
void *first;
void *second; {
    GetRecvData16(second, GetRecvData16(first, recv_work));
}

/* Reads a halfword and a word from the received packet.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005ADE50
void __cnet_Recv_WordLong(first, second)
void *first;
void *second; {
    GetRecvData32(second, GetRecvData16(first, recv_work));
}

/* Reads a halfword and a byte from the received packet.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005ADDD0 (same shape as __cnet_Recv_WordLong)
void __cnet_Recv_WordByte(first, second)
void *first;
void *second; {
    GetRecvData8(second, GetRecvData16(first, recv_work));
}
