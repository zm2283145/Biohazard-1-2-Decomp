/* BOTH GAMES | online > lobby > talking to the server > cnlbsg.c */
/* NETWK.BIN: more of the lobby client:
 * - the login messages: the key and password pair, the first data, the user id, the echo and login finished;
 * - chat: messages and binaries to everyone or to one user (cnLBS_Get_ChatMessage, cnLBS_Get_ChatBinary);
 * - the player's record: the answers with its header, its data and its text
 *   (_cnet_RecvFromLbs_AnswerPersonalRecordHeader, _Data and _Vide);
 * - patches: the start notice and the patch readers, and the server's request to finish (cnLBS_Get_PatchInformation);
 * - changing the player's personal data (__cnet_SendReq_PersonalDataChange);
 * - matches: joining, sides, the game rule, the battle code, the game server's address and the start
 *   (cnLBS_MatchStart);
 * - the request slots that wait for answers (__cnetSub_Run_BgProcess, _cnet_Return_CallBack).
 * Start at __cnetSub_Run_BgProcess, which steps the waiting requests each frame.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbsg.c. */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_ver.h"

char D_005F2E20[16] = "0";

/* __cnet_SendSet_ConnectionPair: lobby client, send set connection pair.
   Answers the server's 0x6101 with the encoded key and the password of the login.
   Both games. */
// src: MH1 0x005AB430
void __cnet_SendSet_ConnectionPair(void) {
    char code[0x10];

    SetSendCommand(&send_work, 0xD);
    mmbbc_encode(code, CnetSys_w.login.key, (((send_work.seq_h << 8) & 0xFFFF) + send_work.seq_l) & 0xFFFF);
    SetSendData16(&send_work, 0xA);
    SetSendStringData(&send_work, code, 0xA);
    SetSendEncodeStringData(&send_work, CnetSys_w.login.pass, strlen(CnetSys_w.login.pass) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* __cnet_SendSet_LoginFinish: lobby client, send set login finish.
   Tells the server that the login is done (0x6141).
   Both games. */
// src: MH1 0x005AB680
void __cnet_SendSet_LoginFinish(void) {
    SetSendCommand(&send_work, 0x1A);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* __cnet_SendSet_TelephoneNumber: lobby client, send set telephone number.
   Answers the server's 0x6102 with the telephone number.
   Both games. */
// src: MH1 0x005AB6C0
void __cnet_SendSet_TelephoneNumber(void) {
    SetSendCommand(&send_work, 0xF);
    SetSendStringData2(&send_work, CnetSys_w.login.tel, strlen(CnetSys_w.login.tel) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Registers the user's mini data (request 0x6190); returns the packet's sequence number.
   Both games. */
// src: MH1 0x005AB720
int __cnet_SendSet_MiniDataRegist(int data, int len) {
    int seq = SetSendCommand(&send_work, 0x21) & 0xFFFF;
    SetSendStringData2(&send_work, data, len);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

extern char D_005F2E20[];

/* __cnet_SendReq_EchoPacket: request to the lobby server, echo packet.
   Sends an echo (request 0x600E) and restarts the count until it comes back.
   Both games. */
// src: MH1 0x005AB7A0
void __cnet_SendReq_EchoPacket(void) {
    CnetSys_w.rcnt = 0;
    SetSendCommand(&send_work, 0xA);
    SetSendStringData2(&send_work, D_005F2E20 /* "0" */, 1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

void __cnet_SendReq_MatchGameRule();

/* Reads the users the login server returned, three at most: the id, handle and mini data of each.
   Both games. */
// src: MH2 NetLogin_ReadCharas
int __cnet_Recv_UserIDandHandle(void) {
    u8 n;
    int i;
    int p;

    memset(CnetSys_w.login_users, 0, sizeof(CnetSys_w.login_users));
    p = GetRecvData8(&n, recv_work);
    if (n > 3) {
        n = 3;
    }
    CnetSys_w.n_login_user = n;
    for (i = 0; i < n; i++) {
        p = GetRecvDataOption3(CnetSys_w.login_users[i].id, 8, p);
        p = GetRecvDataOption3(CnetSys_w.login_users[i].handle, 0x10, p);
        p = GetRecvDataOption3(CnetSys_w.login_users[i].mini, 0xF0, p);
    }
    return 0;
}

/* _cnet_RecvFromLbs_AnswerPersonalDataChange: message from the lobby server, answer personal data change.
   The answer to request 0x6181: reports the result to the request's callback.
   Both games. */
void _cnet_RecvFromLbs_AnswerPersonalDataChange(void) {
    _cnet_Return_CallBack(0);
}

/* Enters the room's match (enter 1) or takes the entry back (enter 0); the callback gets the server's answer.
   Returns the request's slot, -1 when none is free.
   Both games. */
// src: MH1-SYM 0x005ABF90 cnLBS_MatchEntry has this code (the name waits for the callers' owner)
int Lobby_AskMatchEntry(int enter, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_MatchEntry(enter);
        return slot;
    }
    return -1;
}

/* _cnet_RecvFromLbs_MatchBattleCode: message from the lobby server, match battle code.
   The match's answer 0x6915: keeps its string and asks for the game rule.
   Both games. */
// src: MH1 0x005AC690 (same shape as MH1's _cnet_RecvFromLbs_MatchBattleCode; calls __cnet_SendReq_MatchGameRule)
void _cnet_RecvFromLbs_MatchBattleCode(void) {
    CNET_RES res;

    if (CnetSys_w.burst[7].state != 0 && CnetSys_w.rcat != 0x10) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                GetRecvDataString(CNWP(0x30312), recv_work);
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        __cnet_SendReq_MatchGameRule();
    }
}

void __cnet_SendReq_MatchMcsIpAddr();

/* _cnet_RecvFromLbs_MatchGameRule: message from the lobby server, match game rule.
   The match's game rule (0x6914): keeps its string and asks for the game server.
   Both games. */
// src: MH1 0x005AC720 (same shape as MH1's _cnet_RecvFromLbs_MatchGameRule; calls __cnet_SendReq_MatchMcsIpAddr)
void _cnet_RecvFromLbs_MatchGameRule(void) {
    CNET_RES res;

    if (CnetSys_w.burst[7].state != 0 && CnetSys_w.rcat != 0x10) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                GetRecvDataString(CNWP(0x30323), recv_work);
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        __cnet_SendReq_MatchMcsIpAddr();
    }
}

/* The answer to a chat message to one user: reports the result to the request's callback.
   Both games. */
// src: MH1 0x005ABD10
void _cnet_RecvFromLbs_AnswerChatMessageTU(void) {
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_MatchStart: message from the lobby server, match start.
   The match starts: raises event 1.
   Both games. */
// src: MH1 0x005ABF80
void _cnet_RecvFromLbs_MatchStart(void) {
    _cnetEvent_JumpCallBack(1, 0);
}

/* __cnet_SendReq_PersonalDataChange: request to the lobby server, personal data change.
   Asks to change the personal data (request 0x6181); returns the packet's sequence number.
   Both games. */
// src: MH1 0x005A3470
int __cnet_SendReq_PersonalDataChange(void) {
    int seq = SetSendCommand(&send_work, LBS_CMD(0xAD, 0xB1)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* _cnet_RecvFromLbs_NoticePatchStart: message from the lobby server, notice patch start.
   The server starts to send a patch: reads what it is and starts at the beginning of the download buffer.
   Both games. */
// src: MH1 0x005ACC20
void _cnet_RecvFromLbs_NoticePatchStart(void) {
    if (CnetSys_w.burst[0].state != 0) {
        if (CnetSys_w.rcat == 16) {
            __cnet_Recv_PatchStart();
            CnetSys_w.patch_cnt = 0;
            CnetSys_w.x1004 = 0;
            CnetSys_w.patch_ptr = CnetSys_w.login.patch_buf;
            return;
        }
        /* match: this test changes nothing, but without it the compiler drops the original's second comparison */
        if (CnetSys_w.rcat == 2) {
            return;
        }
    }
}

/* Reads a patch's two names, version and size from the received packet.
   Both games. */
// src: MH1 0x005ACCA0
void __cnet_Recv_PatchStart(void) {
    char b[0x18];

    memset(b, 0, 0x18);
    GetRecvData32(&CnetSys_w.patch_size, GetRecvData32(&CnetSys_w.patch_ver,
        GetRecvData16(&CnetSys_w.patch_x, GetRecvDataString(b, recv_work))));
    memset(CnetSys_w.patch_b, 0, sizeof(CnetSys_w.patch_b));
    memcpy(CnetSys_w.patch_b, b, 4);
    memset(CnetSys_w.patch_a, 0, sizeof(CnetSys_w.patch_a));
    memcpy(CnetSys_w.patch_a, b + 4, 0xA);
}

/* Appends a part of a patch to the download buffer.
   Both games. */
// src: MH1 0x005ACD90
void __cnet_Recv_PatchData(void) {
    u16 a;
    u16 b;

    GetRecvDataOption(CnetSys_w.patch_ptr, GetRecvData16(&a, GetRecvData16(&b, recv_work)), a);
    CnetSys_w.patch_ptr += a;
}

/* _cnet_RecvFromLbs_RequestPatchFinish: message from the lobby server, request patch finish.
   The patch is complete: checks its sum and gives the login's callback result 3, or 9 when it is wrong.
   Both games. */
// src: MH1 0x005ACEB0
void _cnet_RecvFromLbs_RequestPatchFinish(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        if (__cnet_CheckCheckSum(CnetSys_w.login.patch_buf, CnetSys_w.patch_ver, CnetSys_w.patch_size) != 0) {
            res.val = 0;
            res.id = 3;
            CnetSys_w.burst[0].cb(res, &res);
            return;
        }
        res.val = -1;
        res.id = 9;
        CnetSys_w.burst[0].cb(res, &res);
    }
}

/* cnLBS_Get_PatchInformation: lobby server request, get patch information.
   Gives the patch's version and its two names.
   Both games. */
// src: MH1 0x005ACFC0
int cnLBS_Get_PatchInformation(u8 *p) {
    memset(p, 0, 0x1C);
    strncpy(p + 4, CnetSys_w.patch_a, 0xA);
    strncpy(p + 0x14, CnetSys_w.patch_b, 4);
    *(int *)p = CnetSys_w.patch_ver;
    return 0;
}

/* Ends a received packet: a notice raises event arg, an answer gives the result to the request's callback.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005AD1B0
void _cnet_Return_CallBack(arg)
int arg; {
    CNET_RES res;

    if (CnetSys_w.rcat == 0x10) {
        if (arg != 0) {
            _cnetEvent_JumpCallBack(arg, 0);
        }
        return;
    }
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

/* Clears the burst slots.
   Both games. */
// src: MH1 0x005AD260
void cnLBS_Init_LobbyBgBurstProcess(void) {
    memset(CnetSys_w.burst, 0, sizeof(CnetSys_w.burst));
}

/* Frees a request's slot and calls its callback: mode 1 finds it by the packet's sequence number, mode 2 takes slot.
   Returns the slot, -1 when there is none.
   Both games. */
// src: MH1 0x005AD310
#if defined(VERSION_F1_US) || defined(CNET_WEST_F2)
/* US File 1 takes the result by address, copies it, and matches the reply's command as well as its sequence. */
int __cnetSub_Return_BgProcess(CNET_RES *pres, int mode, int slot) {
    CNET_RES res = *pres;

    if (mode == 1) {
        for (slot = 0; slot < 128; slot++) {
            if (mode == 1 && CnetSys_w.rseq == CnetSys_w.bg[slot].cmd && (u16)CnetSys_w.rcmd == CnetSys_w.bg[slot].rcmd) {
                CnetSys_w.bg[slot].state = 0;
                CnetSys_w.bg[slot].x19 = 0;
                CnetSys_w.bg[slot].rcmd = 0;
                if (CnetSys_w.bg[slot].done != 0) {
                    CnetSys_w.bg[slot].done(&res, &res);
                }
                return slot;
            }
        }
    } else if (mode == 2) {
        CnetSys_w.bg[slot].state = 0;
        CnetSys_w.bg[slot].x19 = 0;
        if (CnetSys_w.bg[slot].done != 0) {
            CnetSys_w.bg[slot].done(&res, &res);
        }
        return slot;
    }
    return -1;
}
#else
int __cnetSub_Return_BgProcess(CNET_RES res, int mode, int slot) {
    if (mode == 1) {
        for (slot = 0; slot < 128; slot++) {
            /* match: the mode is known here; without the second test the original's comparison is missing */
            if (mode == 1 && CnetSys_w.rseq == CnetSys_w.bg[slot].cmd) {
                CnetSys_w.bg[slot].state = 0;
                CnetSys_w.bg[slot].x19 = 0;
                if (CnetSys_w.bg[slot].done != 0) {
                    CnetSys_w.bg[slot].done(res, &res);
                }
                return slot;
            }
        }
    } else if (mode == 2) {
        CnetSys_w.bg[slot].state = 0;
        CnetSys_w.bg[slot].x19 = 0;
        if (CnetSys_w.bg[slot].done != 0) {
            CnetSys_w.bg[slot].done(res, &res);
        }
        return slot;
    }
    return -1;
}
#endif

/* Runs the requests and burst jobs that have work to do each frame.
   Both games. */
// src: MH1 0x005AD440
void __cnetSub_Run_BgProcess(void) {
    int i;

    for (i = 0; i < 128; i++) {
        if (CnetSys_w.bg[i].state == 2) {
            if (CnetSys_w.bg[i].cb != 0) {
                CnetSys_w.bg[i].cb(i);
            }
        }
    }
    for (i = 0; i < CNET_BURSTS; i++) {
        if (CnetSys_w.burst[i].state == 1) {
            if (CnetSys_w.burst[i].run != 0) {
                CnetSys_w.burst[i].run(i);
            }
        }
    }
}

/* __cnet_SendReq_MatchRejection: request to the lobby server, match rejection.
   Refuses the match (0x6918); returns the packet's sequence number.
   Both games. */
// src: MH1 0x005ACB00
int __cnet_SendReq_MatchRejection(void) {
    int seq = SetSendCommand(&send_work, LBS_CMD(0xA8, 0xAC)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* match: a seven-byte result; with the eight bytes of CNET_RES _cnet_RecvFromLbs_MatchJoin and _MatchPlSide differ */
typedef struct { s8 val; u8 pad[6]; } R7;

/* _cnet_RecvFromLbs_AnswerPersonalRecordHeader: message from the lobby server, answer personal record header.
   The header of the player's record: how many parts it has, 2 at least, and their types.
   Both games. */
// src: MH1 0x005AAFC0
void _cnet_RecvFromLbs_AnswerPersonalRecordHeader(void) {
    u8 n;
    int r;
    int i;

    if (CnetSys_w.burst[8].state != 0) {
        if (CnetSys_w.rcat == 2 && CnetSys_w.rres == 0) {
            r = GetRecvData8(&n, recv_work);
            if (n > 2) {
                CNW(u8, 0x30CAC) = n;
                for (i = 0; i < n; i++) {
                    r = GetRecvData8(CNWP(0x30CAD) + i, r);
                }
            } else {
                CNW(u8, 0x30CAC) = 2;
            }
            CNW(s8, 0x30CAD) = 1;
            CNW(s8, 0x30CAE) = 0x11;
        }
        CnetSys_w.burst[8].res = 1;
    }
}

/* _cnet_RecvFromLbs_AnswerPersonalRecordData: message from the lobby server, answer personal record data.
   One entry of the player's record: its numbers and, for part 1, the ids and handles of two groups of three users.
   File 1 only. */
// src: MH1 0x005AB0C0
void _cnet_RecvFromLbs_AnswerPersonalRecordData(void) {
    u8 a;
    u8 b;
    int r;
    int i;
    u8 *p;

    if (CnetSys_w.burst[8].state != 0) {
        if (CnetSys_w.rcat == 2 && CnetSys_w.rres == 0) {
            r = GetRecvData8(&b, GetRecvData8(&a, recv_work));
            p = CNWP(0x30CB8) + a * 0x3480 + b * 0x118;
            p[0] = a;
            p[1] = b;
            r = GetRecvData32(p + 0x28, GetRecvData32(p + 0x24, GetRecvData32(p + 0x20, GetRecvData32(p + 0x1C,
                GetRecvData32(p + 0x18, GetRecvData32(p + 0x14, GetRecvData8(p + 0xC, GetRecvData32(p + 8,
                GetRecvData32(p + 4, GetRecvData32(p + 0x10, r))))))))));
            if (a == 1) {
                if (CnetSys_w.rseq2 > 0x27) {
                    for (i = 0; i < 3; i++) {
                        r = GetRecvDataOption3(p + 0x91 + i * 0x11, 0x10, GetRecvDataOption3(p + 0x79 + i * 8, 8,
                            GetRecvData8(p + 0x76 + i, GetRecvData8(p + 0x73 + i, r))));
                    }
                    for (i = 0; i < 3; i++) {
                        r = GetRecvDataOption3(p + 0xE2 + i * 0x11, 0x10, GetRecvDataOption3(p + 0xCA + i * 8, 8,
                            GetRecvData8(p + 0xC7 + i, GetRecvData8(p + 0xC4 + i, r))));
                    }
                }
            }
        }
        CnetSys_w.burst[8].res++;
    }
}

/* The text and six bytes of one entry of the player's record.
   File 1 only. */
// src: MH1 0x005AB310
void _cnet_RecvFromLbs_AnswerPersonalRecordVide(void) {
    u8 a;
    u8 b;
    int r;
    u8 *p;

    if (CnetSys_w.burst[8].state != 0) {
        if (CnetSys_w.rcat == 2 && CnetSys_w.rres == 0) {
            r = GetRecvData8(&b, GetRecvData8(&a, recv_work));
            p = CNWP(0x30CB8) + a * 0x3480 + b * 0x118;
            GetRecvData8(p + 0x72, GetRecvData8(p + 0x71, GetRecvData8(p + 0x70, GetRecvData8(p + 0x6F,
                GetRecvData8(p + 0x6E, GetRecvData8(p + 0x6D, GetRecvDataString(p + 0x2C, r)))))));
        }
        CnetSys_w.burst[8].res++;
    }
}

/* __cnet_SendSet_FirstData: lobby client, send set first data.
   Answers the server's 0x6103 with the first data of the login.
   Both games. */
// src: MH1 0x005AB4F0
void __cnet_SendSet_FirstData(void) {
    CNET_FIRSTDATA *first = &CnetSys_w.firstdata;

    SetSendCommand(&send_work, 0x11);
    SetSendData8(&send_work, ((u8 *)first)[0]);
    SetSendData8(&send_work, ((u8 *)first)[1]);
    SetSendData8(&send_work, ((u8 *)first)[2]);
    SetSendStringData2(&send_work, &first->h[2], 0xA);
    SetSendData16(&send_work, (u16)first->h[10]);
    SetSendData16(&send_work, (u16)first->h[11]);
    SetSendData16(&send_work, (u16)first->h[12]);
    SetSendData16(&send_work, (u16)first->h[13]);
    SetSendData16(&send_work, (u16)first->h[14]);
    SetSendData16(&send_work, (u16)first->h[15]);
    SetSendData16(&send_work, (u16)first->h[16]);
    SetSendData16(&send_work, (u16)first->h[17]);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* __cnet_SendReq_UserID: request to the lobby server, user ID.
   Sends the id and handle of the user who logs in (request 0x6132).
   Both games. */
// src: MH1 0x005AB600
void __cnet_SendReq_UserID(void) {
    SetSendCommand(&send_work, 0x16);
    SetSendStringData2(&send_work, CnetSys_w.login_users[3].id, 6);
    SetSendStringData2(&send_work, CnetSys_w.login_users[3].handle, strlen(CnetSys_w.login_users[3].handle) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Reads the id the server gives the user who logs in.
   Both games. */
// src: MH1 0x005AB8D0
int __cnet_Recv_UserID(void) {
    GetRecvDataOption3(CnetSys_w.login_users[3].id, 8, &recv_work);
    return 0;
}

/* __cnet_SendSet_ChatMessage: lobby client, send set chat message.
   Sends a chat line: len bytes of text, then its kind.
   Both games. */
// src: MH1 0x005AB960
void __cnet_SendSet_ChatMessage(int kind, int text, int len) {
    SetSendCommand(&send_work, LBS_CMD(0xDE, 0xE3));
    SetSendStringData2(&send_work, text, len);
    SetSendData8(&send_work, kind);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* cnLBS_MatchStart: lobby server request, match start.
   Asks the server to start the match (0x6508).
   Both games. */
// src: MH1 0x005AC090
int cnLBS_MatchStart(void) {
    SetSendCommand(&send_work, LBS_CMD(0x9C, 0xA0));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return 0;
}

/* Starts to read the match's information in burst slot 7; -1 when it is already running.
   Both games. */
// src: MH1 0x005AC0D0
int cnLBS_Read_MatchInfomation(int cb) {
    if (CnetSys_w.burst[7].state == 0) {
        memset(&CnetSys_w.matchinfo, 0, sizeof(CnetSys_w.matchinfo));
        __cnet_SendReq_MatchJoin();
        CnetSys_w.burst[7].cb = (void *)cb;
        CnetSys_w.burst[7].state = 1;
        CnetSys_w.burst[7].x21 = 0;
        CnetSys_w.burst[7].run = 0;
        return 0;
    }
    return -1;
}

/* _cnet_RecvFromLbs_MatchJoin: message from the lobby server, match join.
   The number of players in the match (0x6911): keeps it and asks for the player's own side.
   Both games. */
// src: MH1 0x005AC150
void _cnet_RecvFromLbs_MatchJoin(void) {
    u8 v;
    R7 res;

    if (CnetSys_w.burst[7].state != 0) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                __cnet_Recv_Byte(&v);
                CNW(u8, 0x30310) = v;
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        __cnet_SendReq_MatchPlSide(0);
    }
}

/* The player's side in the match (0x6912), from 1: keeps it from 0 and asks about the first player.
   Both games. */
// src: MH1 0x005AC1E0
void _cnet_RecvFromLbs_MatchPlSide(void) {
    u8 v;
    R7 res;

    if (CnetSys_w.burst[7].state != 0) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                __cnet_Recv_Byte(&v);
                if (v != 0) {
                    v -= 1;
                }
                CNW(u8, 0x30311) = v;
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        pl_infoget_ctr = 1;
        __cnet_SendReq_MatchOpponentInfo(1);
    }
}

/* The game server's address and port (0x6916): keeps them and ends the match information.
   Both games. */
// src: MH1 0x005AC7B0
void _cnet_RecvFromLbs_MatchGameServerAddr(void) {
    CNET_RES res;

    if (CnetSys_w.burst[7].state != 0) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                res.val = 0;
                GetRecvDataString(CnetSys_w.gsport, GetRecvDataString(CnetSys_w.gsaddr, recv_work));
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        res.val = 0;
        __cnet_Return_MatchInformation(res);
    }
}

/* __cnet_SendReq_MatchJoin: request to the lobby server, match join.
   Asks how many players the match has (request 0x6911); returns the packet's sequence number.
   Both games. */
// src: MH1 0x005AC8D0
int __cnet_SendReq_MatchJoin(void) {
    int seq = SetSendCommand(&send_work, LBS_CMD(0x9E, 0xA2)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for the player's side in the match (request 0x6912).
   Both games. */
// src: MH1 0x005AC920
void __cnet_SendReq_MatchPlSide(int side) {
    SetSendCommand(&send_work, LBS_CMD(0xA0, 0xA4));
    SetSendData8(&send_work, side);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Asks for the information of one player of the match (request 0x6913).
   Both games. */
// src: MH1 0x005AC980
void __cnet_SendReq_MatchOpponentInfo(int index) {
    SetSendCommand(&send_work, LBS_CMD(0xA4, 0xA8));
    SetSendData8(&send_work, index);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Copies out the match's information.
   Both games. */
// src: MH1 0x005ACB50
int cnLBS_Get_MatchInfomation(CNET_W5D4 *d) {
    *d = CnetSys_w.matchinfo;
    return 0;
}

/* cnLBS_Get_GameServerAddress: lobby server request, get game server address.
   Gives the game server's address and its port, the port in network byte order.
   Both games. */
// src: MH1 0x005ACB90
void cnLBS_Get_GameServerAddress(u32 *addr, u16 *port) {
    int p;
    u32 v;
    u32 a, b, c;
    a = CnetSys_w.gsaddr[0];
    b = (CnetSys_w.gsaddr[1] << 8) & 0xFF00;
    a = a | b;
    c = (CnetSys_w.gsaddr[2] << 16) & 0xFF0000;
    c = c | a;
    v = (CnetSys_w.gsaddr[3] << 24) & 0xFF000000;
    v = v | c;
    *addr = v;
    p = (CnetSys_w.gsport[1] + (CnetSys_w.gsport[0] << 8)) & 0xFFFF;
    *port = (p << 8 & 0xFF00) | (p >> 8 & 0xFF);
}

/* cnLBS_Get_ChatMessage: lobby server request, get chat message.
   Copies out the received chat message.
   Both games. */
// src: MH1 0x005AB920
void cnLBS_Get_ChatMessage(CNET_CHAT *d) {
    *d = CnetSys_w.chat;
}

/* _cnet_RecvFromLbs_NoticeChatMessage: message from the lobby server, notice chat message.
   A chat message: keeps the sender, the text and its last four bytes and raises event 5.
   Both games. */
// src: MH1 0x005AB9F0
void _cnet_RecvFromLbs_NoticeChatMessage(void) {
    memset(&CnetSys_w.chat, 0, sizeof(CnetSys_w.chat));
    GetRecvData8(&CnetSys_w.chat.d, GetRecvData8(&CnetSys_w.chat.c, GetRecvData8(&CnetSys_w.chat.b,
        GetRecvData8(&CnetSys_w.chat.a, GetRecvDataOption3(CnetSys_w.chat.msg, 0x100,
        GetRecvDataOption3(CnetSys_w.chat.x, 0x10, GetRecvDataOption3(CnetSys_w.chat.from, sizeof(CnetSys_w.chat.from), recv_work)))))));
    _cnetEvent_JumpCallBack(5, 0);
}

/* cnLBS_Get_ChatBinary: lobby server request, get chat binary.
   Copies out the received binary message.
   Both games. */
// src: MH1 0x005ABAC0
void cnLBS_Get_ChatBinary(CNET_CHATBIN *d) {
    *d = CnetSys_w.chatbin;
}

/* _cnet_RecvFromLbs_NoticeChatBinary: message from the lobby server, notice chat binary.
   A binary message: keeps the sender and the data and raises event 0xC.
   File 1 only. */
// src: MH1 0x005ABB70
void _cnet_RecvFromLbs_NoticeChatBinary(void) {
    GetRecvDataOption3(&CnetSys_w.chatbin.b[CNET_CHATBIN_ID], 0x300, GetRecvDataOption3(&CnetSys_w.chatbin, CNET_CHATBIN_ID, &recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

/* A chat message from one user: keeps the sender, the text and its last four bytes and raises event 0x2A.
   Both games. */
// src: MH1 0x005ABD20
void _cnet_RecvFromLbs_NoticeChatMessageTU(void) {
    memset(&CnetSys_w.chat, 0, sizeof(CnetSys_w.chat));
    GetRecvData8(&CnetSys_w.chat.d, GetRecvData8(&CnetSys_w.chat.c, GetRecvData8(&CnetSys_w.chat.b,
        GetRecvData8(&CnetSys_w.chat.a, GetRecvDataOption3(CnetSys_w.chat.msg, 0x100,
        GetRecvDataOption3(CnetSys_w.chat.x, 0x10, GetRecvDataOption3(CnetSys_w.chat.from, sizeof(CnetSys_w.chat.from), recv_work)))))));
    _cnetEvent_JumpCallBack(0x2A, 0);
}

/* __cnet_Return_MatchInformation: lobby client, return match information.
   Ends the match information and calls its callback; on an error the match is refused first.
   Both games. */
// src: MH1 0x005AC860
void __cnet_Return_MatchInformation(CNET_RES res) {
    if (res.val == -1) {
        __cnet_SendReq_MatchRejection();
    }
    if (CnetSys_w.burst[7].cb != 0) {
        CnetSys_w.burst[7].state = 0;
        CnetSys_w.burst[7].x21 = 0;
        CnetSys_w.burst[7].cb(res, &res);
    }
}
