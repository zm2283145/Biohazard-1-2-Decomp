/* BOTH GAMES | online > lobby > talking to the server > net_login.c */
/* NETWK.BIN: the messages of logging in to the lobby server.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_login.c. */
#include "capcom/lbnet_proto.h"

/* What 0x614C's answer holds: the top information and who sees it. */
typedef struct {
    u8 level;                       /* 0x0: which players are shown it (check_top_information_level) */
    u8 unk1[3];
    char text[0x1000];              /* 0x4 */
} NetLoginInfo;

/* What the server's 0x6105 holds: a warning to the player and how serious it is. */
typedef struct {
    u8 level;                       /* 0x0: how serious (MH1 tests it with check_warning_level) */
    u16 unk2;                       /* 0x2 */
    char text[0x1000];              /* 0x4 */
} NetLoginNotice;


void *memcpy(void *, const void *, unsigned int);

/* _cnet_RecvFromLbs_NoticeUserId: message from the lobby server, notice user ID.
   The server's notice 0x6131, with the account's users: event 1 for the login's callback.
   Both games. */
// src: MH2 0x007072D0
// src: MH1 0x005AA690
void _cnet_RecvFromLbs_NoticeUserId(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        __cnet_Recv_UserIDandHandle();
        res.val = 0;
        res.id = 1;
        CnetSys_w.burst[0].cb(res, &res);
    }
}

/* The server's notice 0x6104: the login is over.
   Both games. */
// src: MH2 0x00707730
void LobbyNotify_LoginDone(void) {
    if (CnetSys_w.burst[0].state != 0) {
        __cnet_Login_Return();
    }
}

/* __cnet_Login_Return: lobby client, login return.
   Ends the login, with event 0 for its callback.
   Both games. */
// src: MH2 0x00707C30
// src: MH1 0x005AADE0
void __cnet_Login_Return(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        res.val = 0;
        CnetSys_w.burst[0].state = 0;
        res.id = 0;
        CnetSys_w.burst[0].x21 = 0;
        CnetSys_w.burst[0].cb(res, &res);
    }
}

/* _cnet_RecvFromLbs_AnswerTopInformation: message from the lobby server, answer top information.
   The answer to request 0x614C: gathers its parts (up to 1,536 bytes each; the last is marked) and, once it is
   whole, takes a byte and a string out of it.
   Both games. */
void _cnet_RecvFromLbs_AnswerTopInformation(void) {
    NetLoginInfo *info;
    u16 n;
    s32 len;
    int r;

    if (CnetSys_w.rres == 0) {
        if ((u32)CnetSys_w.rlen >= 2) {
            n = 0x600;
        } else {
            n = recv_header[4] << 8;
            n += recv_header[5];
            n -= CnetSys_w.xff0;
        }
        if ((u32)(CnetSys_w.xff4 - CnetSys_w.xff0) <= n) {
            n = CnetSys_w.xff4 - CnetSys_w.xff0 - 1;
        }
        len = n;
        memcpy(CnetSys_w.xff8 + CnetSys_w.xff0, recv_work, len);
        CnetSys_w.xff0 += len;
        if (CnetSys_w.rlen != 1) {
            return;
        }
        info = (NetLoginInfo *)&CnetSys_w.topinfo;
        r = GetRecvData8(&info->level, (u8 *)&CnetSys_w.loginbuf);
        GetRecvDataString(info->text, r);
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_RequestWarningMessage: message from the lobby server, request warning message.
   The server's request 0x6105 during the login: gathers its parts as above and, once it is whole, takes a byte, a
   halfword and two strings out of it, the second over the first; then event 4 for the login's callback.
   match: n is built in three statements; as one expression it is computed in other registers.
   Both games. */
void _cnet_RecvFromLbs_RequestWarningMessage(void) {
    NetLoginNotice *notice;
    u16 n;
    s32 len;
    int r;
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        if ((u32)CnetSys_w.rlen >= 2) {
            n = 0x600;
        } else {
            n = recv_header[4] << 8;
            n += recv_header[5];
            n -= CnetSys_w.xff0;
        }
        if ((u32)(CnetSys_w.xff4 - CnetSys_w.xff0) <= n) {
            n = CnetSys_w.xff4 - CnetSys_w.xff0 - 1;
        }
        len = n;
        memcpy(CnetSys_w.xff8 + CnetSys_w.xff0, recv_work, len);
        CnetSys_w.xff0 += len;
        if (CnetSys_w.rlen == 1) {
            notice = (NetLoginNotice *)&CnetSys_w.warnmsg;
            r = GetRecvData8(&notice->level, (u8 *)&CnetSys_w.loginbuf);
            r = GetRecvData16(&notice->unk2, r);
            r = GetRecvDataString(notice->text, r);
            GetRecvDataString(notice->text, r);
            res.val = 0;
            res.id = 4;
            CnetSys_w.burst[0].cb(res, &res);
        }
    }
}
