/* BOTH GAMES | online > lobby > talking to the server > cnlbs.c */
/* NETWK.BIN: most of the lobby client. Each request has three parts: a cnLBS_ function the game calls, which books a
 * request slot or starts a background job (CnetSys_w.burst); a __cnet_SendReq_ function that writes the message; and a
 * _cnet_RecvFromLbs_ handler the server's answer runs, which keeps what came back in CnetSys_w and reports to the
 * caller's callback. What it holds:
 * - the login user's id, handle and mini data (cnetGet_Login_);
 * - plazas, lobbies and rooms: their counts, names, status, explanations and members, the jobs that read them all
 *   (__cnet_bgProg_ReadPlazaAllocation, _ReadLobbyAllocation and _ReadRoomAllocation), entering and leaving, and
 *   the room's rules;
 * - the annex, and matches (entry, battle code, game rule, server address);
 * - mail (__cnet_SendReq_SendMail, cnLBS_Get_RecvMessage), the player search (cnLBS_Get_SerchUserPlace) and chat
 *   binaries sent to one user (cnLBS_Send_ChatBinaryTU);
 * - registering and changing the player's personal data (cnLBS_RegistPersonalData, burst job 9);
 * - the end of a patch (__cnet_Send_PatchFinish) and the server's admin messages.
 * Start at func_00558210, which runs one frame of the connection.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbs.c. */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_browser.h"
#include "netwk_front.h"
#include "netwk_ver.h"

/* Copies a login user's id. */
int cnetGet_Login_UserID(int i, char *d) {
    strcpy(d, CnetSys_w.login_users[(u8)i].id);
    return 0;
}

/* Copies a login user's handle name. */
int cnetGet_Login_UserHandle(int i, char *d) {
    strcpy(d, CnetSys_w.login_users[(u8)i].handle);
    return 0;
}

/* Copies a login user's mini data. */
int cnetGet_Login_UserMiniData(int i, char *d) {
    memcpy(d, CnetSys_w.login_users[(u8)i].mini, 0xF0);
    return 0;
}

/* Copies out the details of the player chosen to log in with (the chosen user's entry of the login users). */
int cnetGet_Login_DecideUserMiniData(void *d) {
    memcpy(d, CnetSys_w.login_users[3].mini, 0xF0);
    return 0;
}

s32 func_005BB620(s32 sock, u8 *header, u8 *data, s32 size);
void __cnetSub_RecvThreeData(void);
void __cnetSub_Run_BgProcess(void);
/* One frame of the lobby connection: takes up to four packets from the socket and runs the requests; 1 when
 * a packet came in. */
s32 func_00558210(s32 sock) {
    s32 i;
    s32 got;

    if (CnetSys_w.active == 0) {
        return 0;
    }
    CnetSys_w.sock = sock;
    got = 0;
    i = 0;
    CnetSys_w.rcnt++;
    for (i = 0; i < 4; i++) {
        CnetSys_w.rlen = func_005BB620(CnetSys_w.sock, recv_header, recv_work, 0x600);
        switch (CnetSys_w.rlen) {
        default:
            got = 1;
            __cnetSub_RecvThreeData();
            break;
        case 0:
        case -1:
            break;
        }
    }
    __cnetSub_Run_BgProcess();
    return got;
}

/* Copies the server's last message. */
int cnLBS_Get_ServerMessage(char *d) {
    strcpy(d, CnetSys_w.srvmsg);
    return 0;
}

/* Asks the server to change the player's personal data; cb gets the answer. Returns the request's slot, -1 when none is
   free. */
// src: MH1 0x005A3400 (same shape as MH1's cnLBS_RequestPersonalDataChange; calls __cnet_SendReq_PersonalDataChange)
int cnLBS_RequestPersonalDataChange(int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PersonalDataChange();
        return slot;
    }
    return -1;
}

void __cnet_bgProg_ReadPlazaAllocation();
/* Burst job 9's callback: the answer to changing or registering the personal data moves the job on. */
void _cnet_CallBack_Result_PersonalDataChange(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[9].res = 1;
        return;
    }
    CnetSys_w.burst[9].res = 2;
}

int cnLBS_RequestPersonalDataChange();

/* Burst job 9's steps: asks to change the personal data, sends each part of it, then tells the job's callback how it
   went. */
// src: MH1 0x005E7210 (same shape as __cnet_bgProg_RegistPersonalData; calls cnLBS_RequestPersonalDataChange)
void __cnet_bgProg_RegistPersonalData(void) {
    CNET_BURST *b = &CnetSys_w.burst[9];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->res = 0;
            cnLBS_RequestPersonalDataChange((int)_cnet_CallBack_Result_PersonalDataChange);
            break;
        case 1:
            if (b->res == 1) {
                b->x21++;
            } else if (b->res == 2) {
                b->x21 = 5;
            }
            break;
        case 2:
            b->x21++;
            b->res = 0;
            cnLBS_Send_PersonalData((int)_cnet_CallBack_Result_PersonalDataChange);
            break;
        case 3:
            if (b->res == 1) {
                b->x21++;
            } else if (b->res == 2) {
                b->x21 = 5;
            }
            break;
        case 4:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        case 5:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        }
    }
}

/* Starts burst job 2, which reads what was asked for (val's bits) about every plaza; cb hears each step. Returns -1
   while the job is running. */
// src: MH1 0x005A3B00 (same shape as MH1's cnLBS_Read_PlazaAllocation; calls __cnet_bgProg_ReadPlazaAllocation)
int func_005596D0(int unused, int val, int cb) {
    if (CnetSys_w.burst[2].state == 0) {
        CnetSys_w.burst[2].cb = (void *)cb;
        CnetSys_w.burst[2].val = val & 0xF;
        CnetSys_w.burst[2].state = 1;
        CnetSys_w.burst[2].run = __cnet_bgProg_ReadPlazaAllocation;
        CnetSys_w.burst[2].x21 = 0;
        return 0;
    }
    return -1;
}

void __cnet_Recv_RoomMember();
int __cnet_SendReq_RoomJoinInfo();
void __cnet_bgProg_ReadLobbyAllocation();
/* The server answers with the number of plazas. */
void _cnet_RecvFromLbs_AnswerPlazaNumOfPlaza(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_NumOfPiece(&CNET_F1(u16, 0x488c));
    }
    _cnet_Return_CallBack(0);
}

/* Copies out the number of players in a plaza. */
int func_005599A0(int idx, u16 *d) {
    *d = CnetSys_w.plaza[(u16)idx - 1].ja;
    return 0;
}

void __cnet_Recv_PieceJoinUser();
#ifdef VERSION_F2
void f2_func_0055E350(s32 n, u16 *id, u16 *vals);
#endif
#pragma push
#pragma optimization_level 4 /* match: File 2 reloads nothing it already holds */
/* The server tells how many users a plaza has. */
void _cnet_RecvFromLbs_BothPlazaJoinUser(void) {
    u16 id;
#ifdef VERSION_F2
    struct { u16 ja, jb; } ja;
#else
    u16 ja;
#endif

    if (CnetSys_w.rres == 0) {
#ifdef VERSION_F2
        f2_func_0055E350(2, &id, &ja.ja);
        CnetSys_w.plaza[id - 1].id = id;
        CnetSys_w.plaza[id - 1].ja = ja.ja;
        CnetSys_w.plaza[id - 1].jb = ja.jb;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja.ja;
        CnetSys_w.last_jb = ja.jb;
#else
        __cnet_Recv_PieceJoinUser(&id, &ja);
        CnetSys_w.plaza[id - 1].id = id;
        CnetSys_w.plaza[id - 1].ja = ja;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja;
#endif
        CnetSys_w.plaza[id - 1].flags |= 1;
    }
    _cnet_Return_CallBack(0xf);
}
#pragma pop

/* Refreshes the lobby list: starts burst job 3 for the items the bit mask asks for; the callback gets the result. */
int func_00559DC0(int unused, int val, int cb) {
    if (CnetSys_w.burst[3].state == 0) {
        CnetSys_w.burst[3].cb = (void *)cb;
        CnetSys_w.burst[3].val = val & 0xF;
        CnetSys_w.burst[3].state = 1;
        CnetSys_w.burst[3].run = __cnet_bgProg_ReadLobbyAllocation;
        CnetSys_w.burst[3].x21 = 0;
        return 0;
    }
    return -1;
}

/* The server answers with the number of lobbies. */
void _cnet_RecvFromLbs_AnswerLobbyNumOfLobby(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_NumOfPiece(&CNET_F1(u16, 0x488e));
    }
    _cnet_Return_CallBack(0);
}

/* Joined users of a lobby from its table entry (n - 1). */
int func_0055A090(int idx, u16 *d) {
    *d = CnetSys_w.lobby[(u16)idx - 1].ja;
    return 0;
}

#pragma push
#pragma optimization_level 4 /* match: File 2 reloads nothing it already holds */
/* The server tells how many users a lobby has. */
void _cnet_RecvFromLbs_BothLobbyJoinUser(void) {
    u16 id;
#ifdef VERSION_F2
    struct { u16 ja, jb; } ja;
#else
    u16 ja;
#endif

    if (CnetSys_w.rres == 0) {
#ifdef VERSION_F2
        f2_func_0055E350(2, &id, &ja.ja);
        CnetSys_w.lobby[id - 1].id = id;
        CnetSys_w.lobby[id - 1].ja = ja.ja;
        CnetSys_w.lobby[id - 1].jb = ja.jb;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja.ja;
        CnetSys_w.last_jb = ja.jb;
#else
        __cnet_Recv_PieceJoinUser(&id, &ja);
        CnetSys_w.lobby[id - 1].id = id;
        CnetSys_w.lobby[id - 1].ja = ja;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja;
#endif
        CnetSys_w.lobby[id - 1].flags |= 1;
    }
    _cnet_Return_CallBack(0x14);
}
#pragma pop

/* A lobby's status from its table entry (n - 1). */
int func_0055A1D0(int idx, u8 *d) {
    *d = CnetSys_w.lobby[(u16)idx - 1].status;
    return 0;
}

/* Copies out a lobby's explanation text. */
int func_0055A310(int idx, char *d) {
    strcpy(d, CnetSys_w.lobby[(u16)idx - 1].explain);
    return 0;
}

/* The server answers with the number of rooms. */
void _cnet_RecvFromLbs_AnswerRoomNumOfRoom(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_NumOfPiece(&CNET_F1(u16, 0x4890));
    }
    _cnet_Return_CallBack(0);
}

/* Joined users of a room from its table entry (n - 1). */
int func_0055A700(int idx, u16 *d) {
    *d = CnetSys_w.room[(u16)idx - 1].ja;
    return 0;
}

#pragma push
#pragma optimization_level 4 /* match: File 2 reloads nothing it already holds */
/* The server tells how many users a room has. */
void _cnet_RecvFromLbs_BothRoomJoinUser(void) {
    u16 id;
#ifdef VERSION_F2
    struct { u16 ja, jb; } ja;
#else
    u16 ja;
#endif

    if (CnetSys_w.rres == 0) {
#ifdef VERSION_F2
        f2_func_0055E350(2, &id, &ja.ja);
        CnetSys_w.room[id - 1].id = id;
        CnetSys_w.room[id - 1].ja = ja.ja;
        CnetSys_w.room[id - 1].jb = ja.jb;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja.ja;
        CnetSys_w.last_jb = ja.jb;
#else
        __cnet_Recv_PieceJoinUser(&id, &ja);
        CnetSys_w.room[id - 1].id = id;
        CnetSys_w.room[id - 1].ja = ja;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja;
#endif
        CnetSys_w.room[id - 1].flags |= 1;
    }
    _cnet_Return_CallBack(0x19);
}
#pragma pop

/* Copies out a room's status byte (the name is wrong and waits for the callers' owner: Capcom's is
   cnLBS_Get_RoomStatus). */
int cnLBS_Read_PlazaName(int idx, u8 *d) {
    *d = CnetSys_w.room[(u16)idx - 1].status;
    return 0;
}

/* Copies a room's name from its table entry (n - 1). */
int func_0055A980(int idx, char *d) {
    strcpy(d, CnetSys_w.room[(u16)idx - 1].name);
    return 0;
}

/* Asks the server how full a room is (its five counts); the callback gets the answer. Returns the request's slot, -1
   when none is free. */
// src: MH1 0x005A5070 (same shape as MH1's cnLBS_Read_RoomJoinInfo; calls __cnet_SendReq_RoomJoinInfo)
int func_0055AB90(int room, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RoomJoinInfo(room);
        return slot;
    }
    return -1;
}

int __cnet_SendReq_SetRoomProperty();
/* Asks the server to set the property of the room the player made; the callback gets the answer. Returns the request's
   slot, -1 when none is free. */
// src: MH1 0x005A5740 (same shape as MH1's cnLBS_Set_RoomProperty; calls __cnet_SendReq_SetRoomProperty)
int func_0055B230(int property, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_SetRoomProperty(property);
        return slot;
    }
    return -1;
}

int __cnet_SendReq_NumOfRule();
/* A user came into or left the lobby, room or annex: reads the user's record and reports the event by kind.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005AC9A0 (same shape as _sub_InOutRoomMember)
void _sub_InOutRoomMember(kind)
int kind;
{
    int r;

    if (CnetSys_w.rres == 0) {
        memset(&CnetSys_w.leave_user, 0, 0x10C);
        r = GetRecvDataOption3(&CnetSys_w.leave_user, 8, recv_work);
        switch (kind & 0xFF) {
        case 0:
        case 2:
        case 4:
            r = GetRecvDataOption3(&CnetSys_w.leave_user.b[8], 0x10, r);
            GetRecvDataOption3(&CnetSys_w.leave_user.b[0x1C], 0xF0, r);
            break;
        }
    }
    if (CnetSys_w.rcat == 0x10) {
        switch (kind & 0xFF) {
        case 0:
            _cnet_Return_CallBack(0x26);
            break;
        case 1:
            _cnet_Return_CallBack(0x27);
            break;
        case 2:
            _cnet_Return_CallBack(0x1F);
            break;
        case 3:
            _cnet_Return_CallBack(0x20);
            break;
        case 4:
            _cnet_Return_CallBack(0x24);
            break;
        case 5:
            _cnet_Return_CallBack(0x25);
            break;
        }
    }
}

/* Asks the server how many rules a room has; the callback gets the answer. Returns the request's slot, -1 when none is
   free. */
// src: MH1 0x005A5B30 (same shape as MH1's cnLBS_Read_RoomRuleCount; calls __cnet_SendReq_NumOfRule)
int cnLBS_Read_RoomRuleCount(int room, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_NumOfRule(room);
        return slot;
    }
    return -1;
}

int __cnet_SendReq_RoomNamePermission();
/* Asks the server whether a room's name may be changed; the callback gets the answer. Returns the request's slot, -1
   when none is free. */
// src: MH1 0x005A5B30 (same shape as MH1's cnLBS_Read_RoomRuleCount; calls __cnet_SendReq_RoomNamePermission)
int cnLBS_Read_RoomNamePermission(int room, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RoomNamePermission(room);
        return slot;
    }
    return -1;
}

/* Copies out whether a room has a password (the name is wrong and waits for the callers' owner: Capcom's is
   cnLBS_Get_RoomPasswordInfo). */
int cnLBS_Get_LobbyStatus(int idx, u8 *d) {
    *d = CnetSys_w.room[(u16)idx - 1].pwinfo;
    return 0;
}

void __cnet_Recv_WordByte(u16 *, u8 *);

/* A room's password information from the lobby server: kept in the room's entry (marked received with flag 0x10) and
   as the last item received. */
// src: MH1 _cnet_RecvFromLbs_BothRoomPasswordInfo
void _cnet_RecvFromLbs_BothRoomPasswordInfo(void) {
    u8 pw;
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_WordByte(&id, &pw);
        {
            u32 room = id;
            u32 info = pw;

            CnetSys_w.room[room - 1].pwinfo = info;
            CnetSys_w.room[room - 1].flags |= 0x10;
            CnetSys_w.last_id = room;
            CnetSys_w.last_pwinfo = info;
        }
    }
    _cnet_Return_CallBack(0x1E);
}

/* Copies member idx of the room's list: id, handle name and mini data. */
// src: MH1 0x005BE290 (same shape as cnLBS_Get_RoomMemberList)
int func_0055BA20(int idx, char *id, char *name, void *mini) {
    u8 *t = (u8 *)&CnetSys_w + (u16)idx * CNET_MEMBER_SIZE;

    strcpy(id, t + 0x3efc);
    strcpy(name, t + 0x3f04);
    memcpy(mini, t + 0x3f18, 0xF0);
    return 0;
}

/* The server's answer with a room's members: reads them and reports to the request's callback. */
// src: MH1 0x005A6150 (same shape as MH1's _cnet_RecvFromLbs_AnswerSearchUser; calls __cnet_Recv_RoomMember)
void _cnet_RecvFromLbs_AnswerRoomMember(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_RoomMember();
    }
    _cnet_Return_CallBack(0);
}

void __cnet_Recv_ByteString();
int __cnet_SendReq_RuleListHeadWord();
/* Asks the server for the caption of one of a room's rules; the callback gets the answer. Returns the request's slot,
   -1 when none is free. */
// src: MH1 0x005A6330 (same shape as MH1's cnLBS_Read_RoomRuleCaption; calls __cnet_SendReq_RuleListHeadWord)
int func_0055BD80(int room, int rule, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RuleListHeadWord(room, rule);
        return slot;
    }
    return -1;
}

int __cnet_SendReq_RuleNumOfChoice();
/* Asks the server how many choices one of a room's rules has; the callback gets the answer. Returns the request's slot,
   -1 when none is free. */
// src: MH1 0x005A63B0 (same shape as MH1's cnLBS_Read_RoomRuleChoiceCount; calls __cnet_SendReq_RuleNumOfChoice)
int func_0055BE00(int room, int rule, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RuleNumOfChoice(room, rule);
        return slot;
    }
    return -1;
}

int __cnet_SendReq_RuleListNow();
/* Asks the server which choice one of a room's rules has now; the callback gets the answer. Returns the request's slot,
   -1 when none is free. */
// src: MH1 0x005A6430 (same shape as MH1's cnLBS_Read_RoomRuleNow; calls __cnet_SendReq_RuleListNow)
int func_0055BE80(int room, int rule, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RuleListNow(room, rule);
        return slot;
    }
    return -1;
}

/* The answer with the number of rules in the room: keeps it and reports to the request's callback. */
void _cnet_RecvFromLbs_AnswerRoomNumOfRule(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_Byte(&CNET_F1(u8, 0x9256));
    }
    _cnet_Return_CallBack(0);
}

/* The server's answer with a rule's caption: keeps it in the rule table and reports to the request's callback. */
// src: MH1 0x005A6750 (same shape as MH1's _cnet_RecvFromLbs_AnswerRuleListHeadWord; calls __cnet_Recv_ByteString)
void _cnet_RecvFromLbs_AnswerRuleListHeadWord(void) {
    u8 n;
    char buf[0x4E];

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_ByteString(&n, buf);
        strcpy(CnetSys_w.ruletbl.e[n].head, buf);
        CnetSys_w.ruletbl.e[n].flags |= 1;
    }
    _cnet_Return_CallBack(0);
}

/* The server's answer to finishing a new room's settings: gives the result to the request's callback. */
void _cnet_RecvFromLbs_AnswerRoomSetFinish(void) {
    _cnet_Return_CallBack(0);
}

int __cnet_SendReq_RoomRestTime();

/* Asks the server how much time a room has left; the callback gets the answer. Returns the request's slot, -1 when none
   is free. */
// src: MH1 0x005A5070 (same shape as func_0055AB90)
int func_0055C6A0(int room, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RoomRestTime(room);
        return slot;
    }
    return -1;
}

/* Asks how much time the room has left (0x6409); returns the packet's sequence number. */
int __cnet_SendReq_RoomRestTime(int id) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0x84, 0x88));

    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Burst job 2's callback for the plaza count: moves the job on. */
void __cnet_CallBack_Result_Plaza_NumOfPlaza(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[2].res = 1;
        return;
    }
    CnetSys_w.burst[2].res = 2;
}

/* Copies member idx of the annex's list: id, handle name and mini data. */
// src: MH1 0x005BE290 (same shape as cnLBS_Get_RoomMemberList)
int func_0055EDC0(int idx, char *id, char *name, void *mini) {
    u8 *t = (u8 *)&CnetSys_w + (u16)idx * CNET_MEMBER_SIZE;

    strcpy(id, t + 0x433c);
    strcpy(name, t + 0x4344);
    memcpy(mini, t + 0x4358, 0xF0);
    return 0;
}

/* Receives the annex's member list. */
void __cnet_Recv_AnnexMember(void) {
    memset(CnetSys_w.annex_member, 0, 0x440);
    __cnet_Recv_MemberSub(&CnetSys_w.n_annex_member, CnetSys_w.annex_member);
}

/* Receives the lobby's member list. */
void __cnet_Recv_LobbyMember(void) {
    memset(CnetSys_w.lobby_member, 0, 0x440);
    __cnet_Recv_MemberSub(&CnetSys_w.n_lobby_member, CnetSys_w.lobby_member);
}

/* Reads a member list: up to 4 members of 0x110 bytes (id, handle name, mini data), skipping fields past the third. */
void __cnet_Recv_MemberSub(u8 *count, u8 *out) {
    u16 len;
    u8 fields;
    u8 n;
    u8 *cur;
    s32 i;
    s32 j;

    cur = (u8 *)GetRecvData16(&len, recv_work);
    cur = (u8 *)GetRecvData8(&fields, cur);
    cur = (u8 *)GetRecvData8(&n, cur);
    if (n > 4) {
        n = 4;
    }
    *count = n;
    for (i = 0; i < n; i++) {
        cur = (u8 *)GetRecvDataOption3(out, 8, cur);
        cur = (u8 *)GetRecvDataOption3(out + 8, 0x10, cur);
        cur = (u8 *)GetRecvDataOption3(out + 0x1C, 0xF0, cur);
        out += 0x110;
        if (fields > 3) {
            for (j = 0; j < fields - 3; j++) {
                cur = (u8 *)GetRecvData16(&len, cur) + len;
            }
        }
    }
}

/* Mail has come for the player: reads it and raises event 3. */
// src: MH1 0x005A2A20
void _cnet_RecvFromLbs_NoticeMailMessage(void) {
    __cnet_Recv_MailMessage();
    _cnetEvent_JumpCallBack(3, 0);
}

int __cnet_SendReq_SendMail(int arg0, int arg1);

void __cnet_Recv_MailMessage(void);

void __cnet_Recv_SearchUser(void);

/* Sends every part of the player's personal data (name, postcode, address, telephone, age, mail address) and asks to
   register it; cb gets the answer. Returns the request's slot, -1 when none is free.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005A34D0
int cnLBS_Send_PersonalData(cb)
int cb; {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        __cnet_SendSet_PersonalDataName();
        __cnet_SendSet_PersonalDataZip();
        __cnet_SendSet_PersonalDataAddress();
        __cnet_SendSet_PersonalDataTelephone();
        __cnet_SendSet_PersonalDataAge();
        __cnet_SendSet_PersonalDataMailAddress();
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PersonalDataRegisted();
        return slot;
    }
    return -1;
}

void __cnet_SendSet_PersonalDataName(void);

void __cnet_SendSet_PersonalDataZip(void);

void __cnet_SendSet_PersonalDataAddress(void);

void __cnet_SendSet_PersonalDataTelephone(void);

void __cnet_SendSet_PersonalDataAge(void);

void __cnet_SendSet_PersonalDataMailAddress(void);

int __cnet_SendReq_PersonalDataRegisted(void);

void __cnet_ClearEntryFloorInfo(int kind);

void __cnet_ClearEntryFloorInfo(int kind);

/* Asks the server how many users a plaza has; the callback gets the answer. Returns the request's slot, -1 when none is
   free. */
// src: MH1 0x005A3DB0
int cnLBS_Read_PlazaJoinUser(int plaza, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceJoinUser(0, plaza);
        return slot;
    }
    return -1;
}

/* Asks the server for a plaza's status; the callback gets the answer. Returns the request's slot, -1 when none is free.
   */
// src: MH1 0x005A3EB0
int cnLBS_Read_PlazaStatus(int plaza, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceStatus(0, plaza);
        return slot;
    }
    return -1;
}

/* Copies out the status the server last gave for a plaza. */
// src: MH1 0x005A3F30
int cnLBS_Get_PlazaStatus(int idx, u8 *d) {
    *d = CnetSys_w.plaza[(u16)idx - 1].status;
    return 0;
}

/* Asks the server for a plaza's explanation; the callback gets the answer. Returns the request's slot, -1 when none is
   free. */
// src: MH1 0x005A3FF0
int cnLBS_Read_PlazaExplain(int plaza, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceExplain(0, plaza);
        return slot;
    }
    return -1;
}

/* Asks the server how many users a lobby has; the callback gets the answer. Returns the request's slot, -1 when none is
   free. */
// src: MH1 0x005A4540
int cnLBS_Read_LobbyJoinUser(int lobby, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceJoinUser(1, lobby);
        return slot;
    }
    return -1;
}

/* Asks the server for a lobby's status; the callback gets the answer. Returns the request's slot, -1 when none is free.
   */
// src: MH1 0x005A4640
int cnLBS_Read_LobbyStatus(int lobby, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceStatus(1, lobby);
        return slot;
    }
    return -1;
}

/* The server's answer to leaving a lobby: forgets the lobby the player was in when it went well, and reports to the
   request's callback. */
// src: MH1 0x005A49E0
void _cnet_RecvFromLbs_AnswerLobbyExit(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_ClearEntryFloorInfo(1);
    }
    _cnet_Return_CallBack(0);
}

/* Starts burst job 4, which reads what was asked for (val's bits) about every room; cb hears each step. Returns -1
   while the job is running. */
// src: MH1 0x005A4A20
int cnLBS_Read_RoomAllocation(int unused, int val, int cb) {
    if (CnetSys_w.burst[4].state == 0) {
        CnetSys_w.burst[4].cb = (void *)cb;
        CnetSys_w.burst[4].val = val & 0xFF;
        CnetSys_w.burst[4].state = 1;
        CnetSys_w.burst[4].run = __cnet_bgProg_ReadRoomAllocation;
        CnetSys_w.burst[4].x21 = 0;
        return 0;
    }
    return -1;
}

/* Asks the server for a room's name; the callback gets the answer. Returns the request's slot, -1 when none is free. */
// src: MH1 0x005A4D90
int cnLBS_Read_RoomName(int room, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceName(2, room);
        return slot;
    }
    return -1;
}

/* Asks the server for a room's explanation; the callback gets the answer. Returns the request's slot, -1 when none is
   free. */
// src: MH1 0x005A4F10
int cnLBS_Read_RoomExplain(int room, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceExplain(2, room);
        return slot;
    }
    return -1;
}

/* The server's answer to leaving a room: forgets the room the player was in when it went well, and reports to the
   request's callback. */
// src: MH1 0x005A6CE0
void _cnet_RecvFromLbs_BothRoomExit(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_ClearEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

/* Sends a mail message to another player; the answer goes to the request's slot. Returns the slot, -1 when none is
   free. */
// src: MH1-SYM 0x005A2A50 cnLBS_SendMessage has this code (the name waits for the callers' owner)
int func_0055F540(int user_id, int text, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_SendMail(user_id, text);
        return slot;
    }
    return -1;
}

/* Sends the request to enter the room's match (enter 1) or take the entry back (enter 0); returns the packet's
   sequence number. */
// src: MH1 0x005AC010
int __cnet_SendReq_MatchEntry(int enter) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x96, 0x9A)) & 0xFFFF;
    SetSendData8(&send_work, enter);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* The server's answer to setting a room's property: reports it to the request's callback. */
// src: MH1 0x005A5830
void _cnet_RecvFromLbs_AnswerSetRoomProperty(void) {
    _cnet_Return_CallBack(0);
}

/* Someone came into the player's room: reads who it was. */
// src: MH1 0x005A5880
void _cnet_RecvFromLbs_NoticeRoomCommer(void) {
    _sub_InOutRoomMember(2);
}

/* Someone left the player's room: reads who it was. */
// src: MH1 0x005A5890
void _cnet_RecvFromLbs_NoticeRoomLeaver(void) {
    _sub_InOutRoomMember(3);
}

void _sub_InOutRoomMember();

/* Starts burst job 5, which reads all of the given room's rules; cb hears each step. Returns 0 when started, -1 while
   the job is already running. */
// src: MH1 0x005A5AD0
int cnLBS_Read_RoomRuleAllocation(int room, int cb) {
    if (CnetSys_w.burst[5].state == 0) {
        CnetSys_w.burst[5].cb = (void *)cb;
        CnetSys_w.burst[5].x14 = room & 0xFFFF;
        CnetSys_w.burst[5].state = 1;
        CnetSys_w.burst[5].run = __cnet_bgProg_ReadRoomRule;
        CnetSys_w.burst[5].x21 = 0;
        return 0;
    }
    return -1;
}

/* Sends the request for a room's member list; returns the packet's sequence number. */
// src: MH1 0x005A60E0
int __cnet_SendReq_RoomMember(int room) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x86, 0x8A)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* The server's answer to a player search: reads where the player is and reports to the request's callback. */
// src: MH1 0x005A2D10
void _cnet_RecvFromLbs_AnswerSearchUser(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_SearchUser();
    }
    _cnet_Return_CallBack(0);
}

/* The server's answer to jumping back to the top page: forgets the plaza, lobby and room the player was in, and reports
   to the request's callback. */
// src: MH1 0x005A6290
void _cnet_RecvFromLbs_AnswerTopPageJump(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_ClearEntryFloorInfo(0);
        __cnet_ClearEntryFloorInfo(1);
        __cnet_ClearEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

/* The server's notice or answer about joining a game: reports it with event 13. */
// src: MH1 0x005A66D0
void _cnet_RecvFromLbs_BothGameJoin(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_GameJoin();
    }
    _cnet_Return_CallBack(0xD);
}

/* The server took a plaza away: keeps its message and raises event 9. */
// src: MH1 0x005A6D20
void _cnet_RecvFromLbs_NoticePlazaRemove(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_ServerMessage();
    }
    _cnetEvent_JumpCallBack(9, 0);
}

/* The server took a lobby away: keeps its message and raises event 10. */
// src: MH1 0x005A6D60
void _cnet_RecvFromLbs_NoticeLobbyRemove(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_ServerMessage();
    }
    _cnetEvent_JumpCallBack(0xA, 0);
}

/* The server took a room away: keeps its message and raises event 11. */
// src: MH1 0x005A6DA0
void _cnet_RecvFromLbs_NoticeRoomRemove(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_ServerMessage();
    }
    _cnetEvent_JumpCallBack(0xB, 0);
}

void _cnet_CallBack_Result_PersonalDataChange(CNET_RES res);

/* The answer to one of burst job 2's plaza requests: tells the job's callback and marks the step done (1) or failed
   (2). */
// src: MH1 0x005A6E60
void _cnet_CallBack_Result_Plaza_PlazaStatus(CNET_RES res) {
    CNET_RES r;

    if (res.val == 0) {
        r.val = 2;
        r.id = 0xB;
        CnetSys_w.burst[2].cb(r, &r);
        CnetSys_w.burst[2].res = 1;
        return;
    }
    CnetSys_w.burst[2].res = 2;
}

/* The answer to burst job 3's lobby count request: marks the step done (1) or failed (2). */
// src: MH1 0x005A7240
void _cnet_CallBack_Result_LobbyCount(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[3].res = 1;
        return;
    }
    CnetSys_w.burst[3].res = 2;
}

/* The answer to one of burst job 3's lobby requests: tells the job's callback and marks the step done (1) or failed
   (2). */
// src: MH1 0x005A7280
void _cnet_CallBack_Result_LobbyAllocation(CNET_RES res) {
    CNET_RES r;

    if (res.val == 0) {
        r.val = 2;
        r.id = 0xB;
        CnetSys_w.burst[3].cb(r, &r);
        CnetSys_w.burst[3].res = 1;
        return;
    }
    CnetSys_w.burst[3].res = 2;
}

/* The answer to burst job 4's room count request: marks the step done (1) or failed (2). */
// src: MH1 0x005A7660
void _cnet_CallBack_Result_Room_NumOfRoom(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[4].res = 1;
        return;
    }
    CnetSys_w.burst[4].res = 2;
}

/* The answer to one of burst job 4's room requests: tells the job's callback and marks the step done (1) or failed (2).
   */
// src: MH1 0x005A76A0
void _cnet_CallBack_Result_RoomJoinJoinUser(CNET_RES res) {
    CNET_RES r;

    if (res.val == 0) {
        r.val = 2;
        r.id = 0xB;
        CnetSys_w.burst[4].cb(r, &r);
        CnetSys_w.burst[4].res = 1;
        return;
    }
    CnetSys_w.burst[4].res = 2;
}

/* The server's answer to entering a match: gives the result to the request's callback. */
void _cnet_RecvFromLbs_MatchEntry(void) {
    _cnet_Return_CallBack(0);
}

void request_bank12_sound_by_event();

/* Plays the cancel sound (sound 2 of bank 12). */
void func_0058D450(void) {
    request_bank12_sound_by_event(2);
}


/* The server's answer with which choices of a rule go with which: keeps them in the rule table and reports to the
   request's callback. */
void _cnet_RecvFromLbs_AnswerRuleControl(void) {
    u8 rule;
    u8 ch;
    u8 *src;
    int i;
    int n;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_RuleControl(&rule, &ch, &src);
        n = *src;
        src++;
        for (i = 0; i < n; i++) {
            CnetSys_w.ruletbl.e[rule].tri[ch][i].a = src[0];
            CnetSys_w.ruletbl.e[rule].tri[ch][i].b = src[1];
            CnetSys_w.ruletbl.e[rule].tri[ch][i].c = src[2];
            src += 3;
        }
        CnetSys_w.ruletbl.e[rule].tcnt[ch] = n;
        CnetSys_w.ruletbl.e[rule].cflag[ch] |= 2;
    }
    _cnet_Return_CallBack(0);
}

void timeout_counter_reset(void);
void func_005D29E0();
void func_0034AAE0(void);
void clear_overlay_callback_pool(void);
void clear_lobby_avatar_slots(void);
void ui_sound_play_a(s32, s32);
void timeout_counter_tick();
s32 read_profile_record_byte_two_when_valid(s32);
extern u8 D_0062DCBC[];
int cnLBS_LobbyEntry();
void func_005D2AF0();

/* The reply with the opponent's profile (3 strings, 2 bytes): fills the slot idx of the match's player table (File 1 and 2 stride 0x148, MH1's 0x98), then asks for the next one. From MH1's cnlbs_nm.c. */
typedef struct { s8 val; u8 pad[6]; } R7;
/* MH1's names for the data and the two requests these two replies end on; the game's lists name them so. */
extern u8 pl_infoget_ctr;
/* The answer with one player of the match: keeps their id, handle and details, then asks for the next player; after
   the last one it asks for the players' status. A failure goes to burst job 7's callback. */
// src: MH1 cnlbs_nm.c _cnet_RecvFromLbs_MatchOpponentInfo
void _cnet_RecvFromLbs_MatchOpponentInfo(void) {
    u8 idx;
    R7 r;
    u8 *p;

    if (CNW(u8, 0xF34) != 0 && CnetSys_w.rcat != 0x10) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                p = CNWP(0x30310);
                GetRecvData8(p + (idx - 1) * 0x148 + 0x259, GetRecvDataString(p + (idx - 1) * 0x148 + 0x220, GetRecvDataString(p + (idx - 1) * 0x148 + 0x130, GetRecvDataString(p + (idx - 1) * 0x148 + 0x11C, GetRecvDataString(p + (idx - 1) * 0x148 + 0x114, GetRecvData8(p + (idx - 1) * 0x148 + 0x25A, GetRecvData8(&idx, recv_work)))))));
                (p + idx * 0x148)[0x110] = idx;
            } else {
                r.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(r);
                return;
            }
        }
        pl_infoget_ctr++;
        if (pl_infoget_ctr <= CNW(u8, 0x30310)) {
            __cnet_SendReq_MatchOpponentInfo(pl_infoget_ctr);
            return;
        }
        pl_infoget_ctr = 1;
        __cnet_SendReq_MatchOpponentStatus(1);
    }
}

/* The answer with one player's status in the match: keeps it and asks for the next player's; after the last one it
   asks for the battle code. A failure goes to burst job 7's callback. */
// src: MH1-SYM _cnet_RecvFromLbs_MatchOpponentStatus has this code
void _cnet_RecvFromLbs_MatchOpponentStatus(void) {
    u8 idx;
    R7 res;
    u8 *p;

    if (CNW(u8, 0xF34) != 0 && CnetSys_w.rcat != 0x10) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                p = CNWP(0x30310);
                GetRecvData32(p + (idx - 1) * 0x148 + 0x254, GetRecvData32(p + (idx - 1) * 0x148 + 0x250, GetRecvData32(p + (idx - 1) * 0x148 + 0x24C, GetRecvData32(p + (idx - 1) * 0x148 + 0x248, GetRecvData32(p + (idx - 1) * 0x148 + 0x244, GetRecvData16(p + (idx - 1) * 0x148 + 0x240, GetRecvData8(&idx, recv_work)))))));
                (p + idx * 0x148)[0x110] = idx;
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        pl_infoget_ctr++;
        if (pl_infoget_ctr <= CNW(u8, 0x30310)) {
            __cnet_SendReq_MatchOpponentStatus(pl_infoget_ctr);
            return;
        }
        __cnet_SendReq_MatchBattleCode();
    }
}

/* match: the burst count is read through this function; with a plain read the compiler puts the count first in the
   room and plaza count products, the original has the room count there. */
static inline u32 U8Val(u8 v) { return v; }

/* MH1's names for the room reads, mapped onto the names the asm calls them by (the same in both games). */
int cnLBS_Read_RoomCount();
int LobbyReq_Level2Name();
int cnLBS_Read_RoomStatus();
int cnLBS_Read_RoomPasswordInfo();
int func_0055F0E0();
int func_0055B090();
int cnLBS_Read_PlazaCount();

/* Burst job 4: reads the number of rooms, then asks about each room, one request at a time, for each item the bit mask
   asks for (name, status, users...), and reports the result. */
// src: MH1-SYM __cnet_bgProg_ReadRoomAllocation has this code
void __cnet_bgProg_ReadRoomAllocation(void) {
    CNET_BURST *b = &CnetSys_w.burst[4];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0: {
            int i;
            int m;
            b->x21++;
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            m = b->val;
            b->cnt = 0;
            for (i = 0; i < 32; i++) {
                if (m & 1) {
                    b->cnt++;
                }
                m >>= 1;
            }
            CNW(u16, 0x1032) = 0;
            CNW(u16, CN_ROOM_COUNT) = 0;
            memset(CnetSys_w.room, 0, 10680);
            cnLBS_Read_RoomCount((int)_cnet_CallBack_Result_Room_NumOfRoom);
            break;
        }
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
                CNW(u16, 0x1032) = U8Val(b->cnt) * CNW(u16, CN_ROOM_COUNT);
                res.val = 2;
                res.id = 0xA;
                b->cb(res, &res);
            } else if (b->res == 2) {
                b->x21 = 6;
            }
            break;
        case 2:
            b->x21++;
            b->res = 0;
            if (CNW(u16, CN_ROOM_COUNT) == 0) {
                b->x21 = 5;
            }
            break;
        case 3: {
            int k;
            int n;
            if (b->res == 2) {
                b->x21 = 6;
                cnLBS_Init_LobbyBgProcess();
                break;
            }
            k = b->a0C;
            if (__cnetSub_Get_RestBgWork() < b->cnt) {
                break;
            }
            if (b->val & 1) {
                LobbyReq_Level2Name((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            if (b->val & 2) {
                cnLBS_Read_RoomStatus((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            if (b->val & 4) {
                cnLBS_Read_RoomName((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            if (b->val & 0x20) {
                func_0055AB90((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            if (b->val & 8) {
                cnLBS_Read_RoomExplain((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            if (b->val & 0x10) {
                cnLBS_Read_RoomPasswordInfo((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            if (b->val & 0x40) {
                func_0055F0E0((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            if (b->val & 0x80) {
                func_0055B090((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            n = k + 1;
            b->a0C++;
            if (n > CNW(u16, CN_ROOM_COUNT) || n > 30) {
                b->x21++;
            }
            break;
        }
        case 4: {
            int i;
            int n;
            int mask;
            int k;
            int ok;
            n = CNW(u16, CN_ROOM_COUNT);
            ok = 1;
            for (k = 0, i = 0; i < 30; i++) {
                k++;
                if (k > n) {
                    break;
                }
                mask = b->val;
                if (mask != (mask & CnetSys_w.room[k - 1].flags)) {
                    ok = 0;
                    break;
                }
            }
            if (b->res == 2) {
                b->x21 = 6;
                cnLBS_Init_LobbyBgProcess();
            } else if (ok != 0) {
                b->x21++;
            }
            break;
        }
        case 5:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        case 6:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        }
    }
}

/* Burst job 2: reads the number of plazas, then asks about each plaza, one request at a time, for each item the bit
   mask asks for, and reports the result. */
// src: MH1-SYM __cnet_bgProg_ReadPlazaAllocation has this code
void __cnet_bgProg_ReadPlazaAllocation(void) {
    CNET_BURST *b = &CnetSys_w.burst[2];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0: {
            int i;
            int m;
            b->x21++;
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            m = b->val;
            b->cnt = 0;
            for (i = 0; i < 32; i++) {
                if (m & 1) {
                    b->cnt++;
                }
                m >>= 1;
            }
            CNW(u16, 0x1032) = 0;
            CNW(u16, 0x404E) = 0;
            memset(CnetSys_w.plaza, 0, BY_GAME(712, 0xDE8));
            cnLBS_Read_PlazaCount((int)__cnet_CallBack_Result_Plaza_NumOfPlaza);
            break;
        }
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
                CNW(u16, 0x1032) = U8Val(b->cnt) * CNW(u16, 0x404E);
                res.val = 2;
                res.id = 0xA;
                b->cb(res, &res);
            } else if (b->res == 2) {
                b->x21 = 6;
            }
            break;
        case 2:
            b->x21++;
            b->res = 0;
            if (CNW(u16, 0x404E) == 0) {
                b->x21 = 5;
            }
            break;
        case 3: {
            int k;
            int n;
            if (b->res == 2) {
                b->x21 = 6;
                cnLBS_Init_LobbyBgProcess();
                break;
            }
            k = b->a0C;
            if (__cnetSub_Get_RestBgWork() < b->cnt) {
                break;
            }
            if (b->val & 1) {
                cnLBS_Read_PlazaJoinUser((u16)k, (int)_cnet_CallBack_Result_Plaza_PlazaStatus);
            }
            if (b->val & 2) {
                cnLBS_Read_PlazaStatus((u16)k, (int)_cnet_CallBack_Result_Plaza_PlazaStatus);
            }
            if (b->val & 4) {
                LobbyReq_Level0Kind((u16)k, (int)_cnet_CallBack_Result_Plaza_PlazaStatus);
            }
            if (b->val & 8) {
                cnLBS_Read_PlazaExplain((u16)k, (int)_cnet_CallBack_Result_Plaza_PlazaStatus);
            }
            n = k + 1;
            b->a0C++;
            if (n > CNW(u16, 0x404E) || n > BY_GAME(2, 10)) {
                b->x21++;
            }
            break;
        }
        case 4: {
            int i;
            int n;
            int mask;
            int k;
            int ok;
            n = CNW(u16, 0x404E);
            ok = 1;
            for (k = 0, i = 0; i < BY_GAME(2, 10); i++) {
                k++;
                if (k > n) {
                    break;
                }
                mask = b->val;
                if (mask != (mask & CnetSys_w.plaza[k - 1].flags)) {
                    ok = 0;
                    break;
                }
            }
            if (b->res == 2) {
                b->x21 = 6;
                cnLBS_Init_LobbyBgProcess();
            } else if (ok != 0) {
                b->x21++;
            }
            break;
        }
        case 5:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        case 6:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        }
    }
}

/* Burst job 3's steps: counts the lobbies, then asks for what was wanted about each one, a few at a time, and reports
   when all have answered. */
void __cnet_bgProg_ReadLobbyAllocation(void) {
    CNET_BURST *b = &CnetSys_w.burst[3];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0: {
            int i;
            int m;
            b->x21++;
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            m = b->val;
            b->cnt = 0;
            for (i = 0; i < 32; i++) {
                if (m & 1) {
                    b->cnt++;
                }
                m >>= 1;
            }
            CNW(u16, 0x1032) = 0;
            CNW(u16, 0x4050) = 0;
            memset(CnetSys_w.lobby, 0, sizeof(CnetSys_w.lobby));
            cnLBS_Read_LobbyCount((int)_cnet_CallBack_Result_LobbyCount);
            break;
        }
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
                CNW(u16, 0x1032) = U8Val(b->cnt) * CNW(u16, 0x4050);
                res.val = 2;
                res.id = 0xA;
                b->cb(res, &res);
            } else if (b->res == 2) {
                b->x21 = 6;
            }
            break;
        case 2:
            b->x21++;
            b->res = 0;
            if (CNW(u16, 0x4050) == 0) {
                b->x21 = 5;
            }
            break;
        case 3: {
            int k;
            int n;
            if (b->res == 2) {
                b->x21 = 6;
                cnLBS_Init_LobbyBgProcess();
                break;
            }
            k = b->a0C;
            if (__cnetSub_Get_RestBgWork() < b->cnt) {
                break;
            }
            if (b->val & 1) {
                cnLBS_Read_LobbyJoinUser((u16)k, (int)_cnet_CallBack_Result_LobbyAllocation);
            }
            if (b->val & 2) {
                cnLBS_Read_LobbyStatus((u16)k, (int)_cnet_CallBack_Result_LobbyAllocation);
            }
            if (b->val & 4) {
                cnLBS_Read_LobbyName((u16)k, (int)_cnet_CallBack_Result_LobbyAllocation);
            }
            if (b->val & 8) {
                cnLBS_Read_LobbyExplain((u16)k, (int)_cnet_CallBack_Result_LobbyAllocation);
            }
            n = k + 1;
            b->a0C++;
            if (n > CNW(u16, 0x4050) || n > CNET_LOBBIES) {
                b->x21++;
            }
            break;
        }
        case 4: {
            int i;
            int n;
            int mask;
            int k;
            int ok;
            n = CNW(u16, 0x4050);
            ok = 1;
            for (k = 0, i = 0; i < CNET_LOBBIES; i++) {
                k++;
                if (k > n) {
                    break;
                }
                mask = b->val;
                if (mask != (mask & CnetSys_w.lobby[k - 1].flags)) {
                    ok = 0;
                    break;
                }
            }
            if (b->res == 2) {
                b->x21 = 6;
                cnLBS_Init_LobbyBgProcess();
            } else if (ok != 0) {
                b->x21++;
            }
            break;
        }
        case 5:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        case 6:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        }
    }
}

int __cnet_SendReq_AnnexJoinUser(void);

/* The server's answer to leaving the annex: gives the result to the request's callback. */
void _cnet_RecvFromLbs_AnswerAnnexExit(void) {
    _cnet_Return_CallBack(0);
}

/* Asks how many players are in the annex; the callback gets the answer. Returns the request's slot, -1 when none is
   free. */
// src: MH1-SYM cnLBS_Read_AnnexJoinUser has this code (the name waits for the callers' owner)
int func_0055EC20(int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_AnnexJoinUser();
        return slot;
    }
    return -1;
}

/* Asks for the game session (0x6915 GAMESESSION). */
// src: MH1 0x005A2EA0 (same shape as MH1's cnLBS_AnswerAdminMessage; sends 0x6915 GAMESESSION (query))
void __cnet_SendReq_MatchBattleCode(void) {
    SetSendCommand(&send_work, BY_GAME(0xA9, 0xAD));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Sends the request to leave the annex (0x6211); returns the packet's sequence number. */
// src: guess in Capcom's pattern; the same shape as MH1 0x005A3470
int __cnet_SendReq_AnnexExit(void) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0xD5, 0xDA)) & 0xFFFF;

    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Asks for a room's property; returns the packet's sequence number. */
// src: MH1 0x005A5170 (same shape as MH1's __cnet_SendReq_RoomJoinInfo)
int __cnet_SendReq_RoomProperty(int room) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x93, 0x97)) & 0xFFFF;

    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* The answer to the registration of the personal data: reports the result to the request's callback. */
void _cnet_RecvFromLbs_AnswerPersonalDataRegisted(void) {
    _cnet_Return_CallBack(0);
}

/* Asks for a room's status; cb is the callback. Returns the request's slot, -1 when none is free. */
// src: MH1 0x005A4D90 (same shape as cnLBS_Read_RoomName)
int cnLBS_Read_RoomStatus(int room, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceStatus(2, room);
        return slot;
    }
    return -1;
}

int __cnet_SendReq_RoomProperty();

/* Sends request 0x6501, which leaves the room; cb is the callback. Returns the request's slot, -1 when none is
   free. */
// src: MH1 0x005A4A80 (same shape as cnLBS_Read_RoomCount)
int func_0055B020(int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceExit(2);
        return slot;
    }
    return -1;
}

/* Asks for a room's property; cb is the callback. Returns the request's slot, -1 when none is free. */
// src: MH1 0x005A5070 (same shape as func_0055AB90)
int func_0055B090(int room, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RoomProperty(room);
        return slot;
    }
    return -1;
}

int __cnet_SendReq_RoomPasswordInfo();

/* Asks for a room's password information; cb is the callback. Returns the request's slot, -1 when none is free. */
// src: MH1 0x005A5070 (same shape as func_0055AB90)
int cnLBS_Read_RoomPasswordInfo(int room, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RoomPasswordInfo(room);
        return slot;
    }
    return -1;
}

/* The name of one choice of a room's rule: stores it in the rule table and marks it received. */
// src: MH1 0x005BEB60 (same shape as _cnet_RecvFromLbs_AnswerRuleListName)
void _cnet_RecvFromLbs_AnswerRuleListName(void) {
    u8 n;
    u8 c;
    char buf[0x4E];

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_ByteByteString(&n, &c, buf);
        strcpy(CnetSys_w.ruletbl.e[n].names + c * 0x41, buf);
        CnetSys_w.ruletbl.e[n].cflag[c] |= 1;
    }
    _cnet_Return_CallBack(0);
}

/* Gives the time the room has left; a is not used. */
s32 func_0055C7C0(u16 a, u16 *out) {
    *out = CnetSys_w.resttime;
    return 0;
}

/* Sends a mail to the user with the 6-byte id user_id (request 0x6704); returns the packet's sequence number. */
// src: MH1 0x005A2B50
int __cnet_SendReq_SendMail(int user_id, int text) {
    int seq = SetSendCommand(&send_work, BY_GAME(0xE6, 0xED)) & 0xFFFF;
    SetSendStringData2(&send_work, user_id, 6);
    SetSendStringData2(&send_work, text, strlen(text) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Searches for the user with the 6-byte id user_id (request 0x6703); returns the packet's sequence number. */
// src: MH1 0x005A2D50
int __cnet_SendReq_SearchUser(int user_id) {
    int seq = SetSendCommand(&send_work, BY_GAME(0xE0, 0xE5)) & 0xFFFF;
    SetSendStringData2(&send_work, user_id, 6);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Starts the registration of the personal data in burst slot 9; -1 when one is already running.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005A3340
int cnLBS_RegistPersonalData(pd, cb)
CNET_PDATA *pd;
int cb; {
    CNET_PDATA tmp;

    tmp = *pd;
    if (CnetSys_w.burst[9].state == 0) {
        CnetSys_w.pdata = tmp;
        CnetSys_w.burst[9].cb = (void *)cb;
        CnetSys_w.burst[9].state = 1;
        CnetSys_w.burst[9].run = (void (*)(int))__cnet_bgProg_RegistPersonalData; /* defined with no argument above */
        CnetSys_w.burst[9].x21 = 0;
        return 0;
    }
    return -1;
}

/* Sends the name of the personal data (0x6182). */
// src: MH1 0x005A3570
void __cnet_SendSet_PersonalDataName(void) {
    CNET_PDATA *pd = &CnetSys_w.pdata;

    SetSendCommand(&send_work, BY_GAME(0xAF, 0xB3));
    SetSendEncodeStringData(&send_work, pd->name, strlen(pd->name) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Sends the postcode of the personal data (0x6183). */
// src: MH1 0x005A35E0
void __cnet_SendSet_PersonalDataZip(void) {
    CNET_PDATA *pd = &CnetSys_w.pdata;

    SetSendCommand(&send_work, BY_GAME(0xB0, 0xB4));
    SetSendEncodeStringData(&send_work, pd->zip, strlen(pd->zip) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Sends the address of the personal data (0x6184). */
// src: MH1 0x005A3650
void __cnet_SendSet_PersonalDataAddress(void) {
    CNET_PDATA *pd = &CnetSys_w.pdata;

    SetSendCommand(&send_work, BY_GAME(0xB1, 0xB5));
    SetSendEncodeStringData(&send_work, pd->address, strlen(pd->address) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Sends the telephone number of the personal data (0x6185). */
// src: MH1 0x005A36C0
void __cnet_SendSet_PersonalDataTelephone(void) {
    CNET_PDATA *pd = &CnetSys_w.pdata;

    SetSendCommand(&send_work, BY_GAME(0xB2, 0xB6));
    SetSendEncodeStringData(&send_work, pd->tel, strlen(pd->tel) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Sends the age of the personal data (0x6186). */
// src: MH1 0x005A3730
void __cnet_SendSet_PersonalDataAge(void) {
    SetSendCommand(&send_work, BY_GAME(0xB3, 0xB7));
    SetSendData8(&send_work, CnetSys_w.pdata.age);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Sends the mail address of the personal data (0x6187). */
// src: MH1 0x005A3780
void __cnet_SendSet_PersonalDataMailAddress(void) {
    CNET_PDATA *pd = &CnetSys_w.pdata;

    SetSendCommand(&send_work, BY_GAME(0xB4, 0xB8));
    SetSendEncodeStringData(&send_work, pd->mail, strlen(pd->mail) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Ends the registration of the personal data (request 0x6188); returns the packet's sequence number. */
// src: MH1 0x005A37F0
int __cnet_SendReq_PersonalDataRegisted(void) {
    int seq = SetSendCommand(&send_work, BY_GAME(0xB5, 0xB9)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Forgets the plaza (kind 0), lobby (1) or room (2) the player is in. */
// src: MH1 0x005A3A30
void __cnet_ClearEntryFloorInfo(int kind) {
    switch (kind & 0xFF) {
    case 0:
        CNW(s8, 0x405E) = 0;
        break;
    case 1:
        CNW(s8, 0x405F) = 0;
        break;
    case 2:
        CNW(s8, 0x4060) = 0;
        break;
    }
}

/* The plaza (kind 0), lobby (1) or room (2) the player asked to enter is now the one the player is in. */
// src: MH1 0x005A3A90
void __cnet_SetEntryFloorInfo(int kind) {
    switch (kind & 0xFF) {
    case 0:
        CNW(u8, 0x405E) = CNW(u8, 0x4054);
        break;
    case 1:
        CNW(u8, 0x405F) = CNW(u8, 0x4055);
        break;
    case 2:
        CNW(u8, 0x4060) = CNW(u8, 0x4056);
        break;
    }
}

/* A plaza's name: stores it in the plaza table and as the last received item. */
// src: MH1 0x005A3CF0
void _cnet_RecvFromLbs_AnswerPlazaName(void) {
    char buf[0x4E];
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceName(&id, buf);
        CnetSys_w.plaza[id - 1].id = id;
        strcpy(CnetSys_w.plaza[id - 1].name, buf);
        CnetSys_w.last_id = id;
        strcpy(CnetSys_w.last_name, buf);
        CnetSys_w.plaza[id - 1].flags |= 4;
    }
    _cnet_Return_CallBack(0xE);
}

/* A plaza's status: stores it in the plaza table and as the last received item. */
// src: MH1 0x005A3F60
void _cnet_RecvFromLbs_BothPlazaStatus(void) {
    u8 st;
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceStatus(&id, &st);
        CnetSys_w.plaza[id - 1].id = id;
        CnetSys_w.plaza[id - 1].status = st;
        CnetSys_w.last_id = id;
        CnetSys_w.last_status = st;
        CnetSys_w.plaza[id - 1].flags |= 2;
    }
    _cnet_Return_CallBack(0x10);
}

/* A plaza's explanation: stores it in the plaza table. */
// src: MH1 0x005A4070
void _cnet_RecvFromLbs_BothPlazaExplain(void) {
    char buf[0x108];
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceExplain(&id, buf);
        CnetSys_w.plaza[id - 1].id = id;
        strcpy(CnetSys_w.plaza[id - 1].explain, buf);
        CnetSys_w.plaza[id - 1].flags |= 8;
    }
    _cnet_Return_CallBack(0x11);
}

/* A lobby's name: stores it in the lobby table and as the last received item. */
// src: MH1 0x005A4480
void _cnet_RecvFromLbs_AnswerLobbyName(void) {
    char buf[0x4E];
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceName(&id, buf);
        CnetSys_w.lobby[id - 1].id = id;
        strcpy(CnetSys_w.lobby[id - 1].name, buf);
        CnetSys_w.last_id = id;
        strcpy(CnetSys_w.last_name, buf);
        CnetSys_w.lobby[id - 1].flags |= 4;
    }
    _cnet_Return_CallBack(0x13);
}

/* A lobby's status: stores it in the lobby table and as the last received item. */
// src: MH1 0x005A46F0
void _cnet_RecvFromLbs_BothLobbyStatus(void) {
    u8 st;
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceStatus(&id, &st);
        CnetSys_w.lobby[id - 1].id = id;
        CnetSys_w.lobby[id - 1].status = st;
        CnetSys_w.last_id = id;
        CnetSys_w.last_status = st;
        CnetSys_w.lobby[id - 1].flags |= 2;
    }
    _cnet_Return_CallBack(0x15);
}

/* Asks for a lobby's explanation; cb is the callback. Returns the request's slot, -1 when none is free. */
// src: MH1 0x005A4780
int cnLBS_Read_LobbyExplain(int lobby, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceExplain(1, lobby);
        return slot;
    }
    return -1;
}

/* A lobby's explanation: stores it in the lobby table. */
// src: MH1 0x005A4800
void _cnet_RecvFromLbs_AnswerLobbyExplain(void) {
    char buf[0x108];
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceExplain(&id, buf);
        CnetSys_w.lobby[id - 1].id = id;
        strcpy(CnetSys_w.lobby[id - 1].explain, buf);
        CnetSys_w.lobby[id - 1].flags |= 8;
    }
    _cnet_Return_CallBack(0x16);
}

/* A room's status: stores it in the room table and as the last received item. */
// src: MH1 0x005A4D00
void _cnet_RecvFromLbs_BothRoomStatus(void) {
    u8 st;
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceStatus(&id, &st);
        CnetSys_w.room[id - 1].id = id;
        CnetSys_w.room[id - 1].status = st;
        CnetSys_w.last_id = id;
        CnetSys_w.last_status = st;
        CnetSys_w.room[id - 1].flags |= 2;
    }
    _cnet_Return_CallBack(0x1A);
}

/* A room's name: stores it in the room table and as the last received item. */
// src: MH1 0x005A4E50
void _cnet_RecvFromLbs_BothRoomName(void) {
    char buf[0x108];
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceName(&id, buf);
        CnetSys_w.room[id - 1].id = id;
        strcpy(CnetSys_w.room[id - 1].name, buf);
        CnetSys_w.last_id = id;
        strcpy(CnetSys_w.last_name, buf);
        CnetSys_w.room[id - 1].flags |= 4;
    }
    _cnet_Return_CallBack(0x18);
}

/* A room's explanation: stores it in the room table. */
// src: MH1 0x005A4FD0
void _cnet_RecvFromLbs_BothRoomExplain(void) {
    char buf[0x108];
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceExplain(&id, buf);
        CnetSys_w.room[id - 1].id = id;
        strcpy(CnetSys_w.room[id - 1].explain, buf);
        CnetSys_w.room[id - 1].flags |= 8;
    }
    _cnet_Return_CallBack(0x1B);
}

/* Gives the five halfwords of a room's join information.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005A50F0
int cnLBS_Get_RoomJoinInfo(idx, a, b, c, d, e)
int idx;
u16 *a;
u16 *b;
u16 *c;
u16 *d;
u16 *e; {
    *a = CnetSys_w.room[(u16)idx - 1].ri[0];
    *b = CnetSys_w.room[(u16)idx - 1].ri[1];
    *c = CnetSys_w.room[(u16)idx - 1].ri[2];
    *d = CnetSys_w.room[(u16)idx - 1].ri[3];
    *e = CnetSys_w.room[(u16)idx - 1].ri[4];
    return 0;
}

/* Gives a room's property. */
// src: MH1 0x005A5610
int cnLBS_Get_RoomProperty(int idx, int *d) {
    *d = CnetSys_w.room[(u16)idx - 1].prop;
    return 0;
}

/* A room's property: stores it in the room table. */
// src: MH1 0x005A56B0
void _cnet_RecvFromLbs_BothRoomProperty(void) {
    u16 id;
    s32 prop;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_WordLong(&id, &prop);
        CnetSys_w.room[id - 1].id = id;
        CnetSys_w.room[id - 1].prop = prop;
        CnetSys_w.last_id = id;
        CnetSys_w.room[id - 1].flags |= 0x80;
    }
    _cnet_Return_CallBack(0x29);
}

/* Copies out the record of the user who left the room. */
// src: MH1 0x005A5840
int cnLBS_Get_RoomLeaveUser(CNET_B5C *d) {
    *d = CnetSys_w.leave_user;
    return 0;
}

/* Asks whether the room's password may be set (0x6602); returns the packet's sequence number. */
// src: MH1 0x005A5DC0
int __cnet_SendReq_RoomPasswordPermission(int room) {
    int seq = SetSendCommand(&send_work, BY_GAME(0x56, 0x5A)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Clears the room's member list and asks for it; cb is the callback. Returns the request's slot, -1 when none is
   free.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int. */
// src: MH1 0x005A5FD0
int cnLBS_Read_RoomMemberList(arg, cb)
int arg;
int cb; {
    int slot;

    memset(CnetSys_w.room_member, 0, sizeof(CnetSys_w.room_member));
    slot = __cnetSub_Set_BgProcess(1, 0, cb);
    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RoomMember(arg);
        return slot;
    }
    return -1;
}

/* The answer to a jump to a chosen place: the player is now in its plaza, lobby and room. */
// src: MH1 0x005A61D0
void _cnet_RecvFromLbs_AnswerAppointJump(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_SetEntryFloorInfo(0);
        __cnet_SetEntryFloorInfo(1);
        __cnet_SetEntryFloorInfo(2);
        __cnet_Recv_ServerMessage();
    }
    _cnet_Return_CallBack(0);
}

/* Sends a binary message to one user (to is the user's 6-byte id); cb is the callback. Returns the request's slot,
   -1 when none is free. */
// src: MH1 0x005ABDE0
int cnLBS_Send_ChatBinaryTU(int to, int data, int len, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendSet_ChatBinaryTU(to, data, len);
        return slot;
    }
    return -1;
}

/* The permission of a room's rule: stores it in the rule table. */
// src: MH1 0x005A67D0
void _cnet_RecvFromLbs_AnswerRuleListPermission(void) {
    u8 n;
    u8 v;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_ByteByte(&n, &v);
        CnetSys_w.ruletbl.e[n].perm = v;
        CnetSys_w.ruletbl.e[n].flags |= 8;
    }
    _cnet_Return_CallBack(0);
}

/* The current choice of a room's rule: stores it in the rule table. */
// src: MH1 0x005A6840
void _cnet_RecvFromLbs_AnswerRuleListNow(void) {
    u8 n;
    u8 v;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_ByteByte(&n, &v);
        CnetSys_w.ruletbl.e[n].now = v;
        CnetSys_w.ruletbl.e[n].flags |= 2;
    }
    _cnet_Return_CallBack(0);
}

/* The number of choices of a room's rule: stores it in the rule table. */
// src: MH1 0x005A68B0
void _cnet_RecvFromLbs_AnswerRuleListNumOf(void) {
    u8 n;
    u8 v;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_ByteByte(&n, &v);
        CnetSys_w.ruletbl.e[n].numof = v;
        CnetSys_w.ruletbl.e[n].flags |= 4;
    }
    _cnet_Return_CallBack(0);
}

/* The time a room has left: stores it. */
// src: MH1 0x005A6DE0
void _cnet_RecvFromLbs_AnswerRoomRestTime(void) {
    u16 t;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_WordWord(&t, &CnetSys_w.resttime);
    }
    _cnet_Return_CallBack(0);
}

/* Sends a binary message to the user with the 6-byte id to (request 0x670D); returns the packet's sequence number. */
int __cnet_SendSet_ChatBinaryTU(int to, int data, int size) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0xF0, 0xF7));

    SetSendStringData2(&send_work, to, 6);
    SetSendStringData2(&send_work, data, size);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* The answer to a binary message to one user: reports the result to the request's callback. */
void _cnet_RecvFromLbs_AnswerChatBinaryTU(void) {
    _cnet_Return_CallBack(0);
}

/* A binary message from one user: keeps the sender and the data and raises event 0xC. */
// src: MH1 0x005ABB70 (same shape as _cnet_RecvFromLbs_NoticeChatBinary)
void _cnet_RecvFromLbs_NoticeChatBinaryTU(void) {
    GetRecvDataOption3(&CnetSys_w.chatbin.b[8], 0x300, GetRecvDataOption3(&CnetSys_w.chatbin, 8, &recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

/* Asks for the game session's information (0x6916 GSINFO). */
// src: MH1 0x005A2EA0 (same shape as MH1's cnLBS_AnswerAdminMessage; sends 0x6916 GSINFO (query))
void __cnet_SendReq_MatchMcsIpAddr(void) {
    SetSendCommand(&send_work, BY_GAME(0xAB, 0xAF));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Asks for the number of players (0x6212 AGLPLAYERCNT); returns the request's command index. */
// src: MH1 0x005A3470 (same shape as MH1's __cnet_SendReq_PersonalDataChange; sends 0x6212 AGLPLAYERCNT (query))
int __cnet_SendReq_AnnexJoinUser(void) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0xD7, 0xDC)) & 0xFFFF;

    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Sets the room's property; returns the packet's sequence number. */
// src: MH1 0x005A5170 (same shape as MH1's __cnet_SendReq_RoomJoinInfo)
int __cnet_SendReq_SetRoomProperty(int property) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x91, 0x95)) & 0xFFFF;

    SetSendData32(&send_work, property);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* A room's join information: stores its five halfwords in the room table. */
// src: MH1 0x005BBB70 (same shape as _cnet_RecvFromLbs_BothRoomJoinInfo)
void _cnet_RecvFromLbs_BothRoomJoinInfo(void) {
    u16 id;
    CNET_PIECE *p;

    if (CnetSys_w.rres == 0) {
        int r = GetRecvData16(&id, recv_work);
        p = &CnetSys_w.room[id - 1];
        GetRecvData16(&p->ri[4], GetRecvData16(&p->ri[2], GetRecvData16(&p->ri[3],
            GetRecvData16(&p->ri[1], GetRecvData16(&p->ri[0], r)))));
        p->flags |= 0x20;
    }
    _cnet_Return_CallBack(0x1D);
}

/* The server's answer to entering a lobby's match entry: gives the result to the request's callback. */
void _cnet_RecvFromLbs_AnswerLobbyMatchEntry(void) {
    _cnet_Return_CallBack(0);
}

/* Asks for the match's game rule (request 0x6914). */
// src: MH1 0x005A2EA0 (same shape as MH1's cnLBS_AnswerAdminMessage; sends 0x6914 GAMEDIFF (query))
void __cnet_SendReq_MatchGameRule(void) {
    SetSendCommand(&send_work, BY_GAME(0xA2, 0xA6));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Ends the settings of a new room (request 0x660C); returns the packet's sequence number. */
// src: MH1 0x005A3470 (same shape as MH1's __cnet_SendReq_PersonalDataChange; sends 0x660C UNKN660C (query))
int __cnet_SendReq_RoomSetFinish(void) {
    int seq = SetSendCommand(&send_work, BY_GAME(0x6C, 0x70)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for a room's join information (request 0x640B); returns the packet's sequence number. */
// src: MH1 0x005A5170 (same shape as MH1's __cnet_SendReq_RoomJoinInfo)
int __cnet_SendReq_RoomJoinInfo(int room) {
    int seq = SetSendCommand(&send_work, BY_GAME(0x88, 0x8C)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Clears the room's member list and reads it from the received packet. */
// src: MH1 0x005A6190 (same shape as MH1's __cnet_Recv_RoomMember)
void __cnet_Recv_RoomMember(void) {
    memset(CnetSys_w.room_member, 0, sizeof(CnetSys_w.room_member));
    __cnet_Recv_MemberSub(&CnetSys_w.n_room_member, CnetSys_w.room_member);
}

/* Asks for the members of the annex (request 0x6213); returns the packet's sequence number. */
// src: MH1 0x005A3470 (same shape as MH1's __cnet_SendReq_PersonalDataChange; sends 0x6213 AGLSTATS (query))
int __cnet_SendReq_AnnexMember(void) {
    int seq = SetSendCommand(&send_work, BY_GAME(0xDA, 0xDF)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks whether the room's name may be changed (0x6601); returns the packet's sequence number. */
// src: MH1 0x005A5170 (same shape as MH1's __cnet_SendReq_RoomJoinInfo)
int __cnet_SendReq_RoomNamePermission(int room) {
    int seq = SetSendCommand(&send_work, BY_GAME(0x54, 0x58)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Answers the server's 0x6125, the end of a patch; returns the packet's sequence number. */
// src: MH1 0x005A3470 (same shape as MH1's __cnet_SendReq_PersonalDataChange; sends 0x6125 PATCHFINISH (answer))
int __cnet_Send_PatchFinish(void) {
    int seq = SetSendCommand(&send_work, BY_GAME(0xBF, 0xC3)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for a room's password information (request 0x6405); returns the packet's sequence number. */
// src: MH1 0x005A5170 (same shape as MH1's __cnet_SendReq_RoomJoinInfo)
int __cnet_SendReq_RoomPasswordInfo(int room) {
    int seq = SetSendCommand(&send_work, BY_GAME(0x81, 0x85)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for the caption of a room's rule (request 0x6604); returns the packet's sequence number. */
int __cnet_SendReq_RuleListHeadWord(int room, int rule) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0x5A, 0x5E));

    SetSendData16(&send_work, room);
    SetSendData8(&send_work, rule);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks how many choices a room's rule has (request 0x6607); returns the packet's sequence number. */
int __cnet_SendReq_RuleNumOfChoice(int room, int rule) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0x60, 0x64));

    SetSendData16(&send_work, room);
    SetSendData8(&send_work, rule);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for the current choice of a room's rule (request 0x6606); returns the packet's sequence number. */
int __cnet_SendReq_RuleListNow(int room, int rule) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0x5E, 0x62));

    SetSendData16(&send_work, room);
    SetSendData8(&send_work, rule);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks whether one of a room's rules may be changed (0x6605); returns the packet's sequence number. */
int LobbyPkt_Level1SetGroupInfo(int room, int rule) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0x5C, 0x60));

    SetSendData16(&send_work, room);
    SetSendData8(&send_work, rule);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks the server for the list of files to download (0x6881); returns the packet's sequence number. */
// src: MH1 0x005A3470 (same shape as MH1's __cnet_SendReq_PersonalDataChange; sends 0x6881 UNKN6881 (query))
int func_005D10B0(void) {
    int seq = SetSendCommand(&send_work, BY_GAME(0xCA, 0xCE)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks how many rules a room has (request 0x6603); returns the packet's sequence number. */
// src: MH1 0x005A5170 (same shape as MH1's __cnet_SendReq_RoomJoinInfo)
int __cnet_SendReq_NumOfRule(int room) {
    int seq = SetSendCommand(&send_work, BY_GAME(0x58, 0x5C)) & 0xFFFF;
    SetSendData16(&send_work, room);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Copies out the received mail: a, b and c may each be 0 when not wanted. */
// src: MH1 0x005A2AD0
void cnLBS_Get_RecvMessage(char *a, char *b, char *c) {
    if (a != 0) {
        strcpy(a, CNWP(0x308E4));
    }
    if (b != 0) {
        strcpy(b, CNWP(0x308EC));
    }
    if (c != 0) {
        strcpy(c, CNWP(0x30900));
    }
}

/* The answer to a sent mail: reports the result to the request's callback. */
void _cnet_RecvFromLbs_AnswerSendMail(void) {
    _cnet_Return_CallBack(0);
}

/* Reads a mail's three strings from the received packet. */
// src: MH1 0x005A2BF0
void __cnet_Recv_MailMessage(void) {
    GetRecvDataString(CNWP(0x30900), GetRecvDataString(CNWP(0x308EC), GetRecvDataString(CNWP(0x308E4), &recv_work)));
}

/* Gives the place of the user a search found: three ids and a byte. */
// src: MH1 0x005A2CC0
void cnLBS_Get_SerchUserPlace(u16 *arg0, u16 *arg1, u16 *arg2, u8 *arg3) {
    *arg0 = CNW(u16, 0x30980);
    *arg1 = CNW(u16, 0x30982);
    *arg2 = CNW(u16, 0x30984);
    *arg3 = CNW(u8, 0x30987);
}

/* Copies out the text that came with the user a search found. */
// src: MH1 0x005E5EC0 (same shape as cnLBS_Get_SerchUserPlaceMessage)
void cnLBS_Get_SerchUserPlaceMessage(char *d) {
    strcpy(d, CNWP(0x30988));
}

/* Reads a user search's answer: the place of the user and a text; the leading string is dropped. */
// src: MH1 0x005A2DC0
void __cnet_Recv_SearchUser(void) {
    char name[9];

    GetRecvDataString(CNWP(0x30988), GetRecvData8(CNWP(0x30987), GetRecvData8(CNWP(0x30986),
        GetRecvData16(CNWP(0x30984), GetRecvData16(CNWP(0x30982), GetRecvData16(CNWP(0x30980),
        GetRecvDataString(&name, recv_work)))))));
}

/* A message from the server's administrator: keeps its two strings and raises event 4. */
// src: MH1 0x005A2E50
void _cnet_RecvFromLbs_RequestAdminMessage(void) {
    GetRecvDataString(CNWP(0x30900), GetRecvDataString(CNWP(0x308EC), &recv_work));
    _cnetEvent_JumpCallBack(4, 0);
}
