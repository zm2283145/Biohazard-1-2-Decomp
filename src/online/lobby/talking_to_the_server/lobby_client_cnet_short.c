/* BOTH GAMES | online > lobby > talking to the server > lobby_client_cnet_short.c */
/* NETWK.BIN: small answers and jobs of the lobby client: entering a plaza, lobby or room, making a room, the
 * permissions for a room's name and password, and the job that reads the player's record.
 * Start at cnLBS_Read_PersonalRecord; its job (__cnet_bgProg_ReadPersonalRecord) and sender
 * (__cnet_SendReq_PersonalRecord) follow. The others stand alone. */
#include "capcom/lbnet_proto.h"
#include "netwk_ver.h"

/* The settings of a room to make: its name, password and rules. */
typedef struct { s8 b[0x6A]; } NetSlotName;

extern NetSlotName D_0064CA2A[];
extern u8 D_006876D8[];             /* how many entries of the player's record to ask for */
extern u8 D_006876D9[];             /* and their numbers */
extern u8 D_0067E7C4[];             /* the player's record: the number of entries, then the entries */

void Lbs_AnswerMatchRecord(void);
void __cnet_bgProg_ReadPersonalRecord(int);
void __cnet_bgProg_RoomSetRule();
/* _cnet_RecvFromLbs_RequestBattleResult: message from the lobby server, request battle result.
   The server's request 0x6138: sends the record of the match just played, during the login only.
   File 1 only. */
void _cnet_RecvFromLbs_RequestBattleResult(void) {
    if (CnetSys_w.burst[0].state != 0) {
        Lbs_AnswerMatchRecord();
    }
}

/* cnLBS_Read_PersonalRecord: lobby server request, read personal record.
   Asks for up to 48 entries (File 2: 11) of the player's record by their numbers, reporting to cb; -1 while this is
   already going on.
   match: D_006876D9 is filled through CnetSys_w; by its own name the store is two instructions shorter.
   Both games. */
s32 cnLBS_Read_PersonalRecord(u8 n, u8 *numbers, void (*cb)()) {
    s32 i;

    if (CnetSys_w.burst[8].state == 0) {
        memset(D_006876D9, 0, BY_GAME(0x30, 0xB));
        memset(D_0067E7C4, 0, BY_GAME(0x690C, 0xC0C));
        if (n > BY_GAME(0x30, 0xB)) {
            n = BY_GAME(0x30, 0xB);
        }
        D_006876D8[0] = n;
        D_0067E7C4[0] = n;
        for (i = 0; i < n; i++) {
            ((u8 *)&CnetSys_w + i)[BY_GAME(0x3C029, 0x36755)] = numbers[i];
        }
        CnetSys_w.burst[8].cb = cb;
        CnetSys_w.burst[8].state = 1;
        CnetSys_w.burst[8].run = __cnet_bgProg_ReadPersonalRecord;
        CnetSys_w.burst[8].x21 = 0;
        return 0;
    }
    return -1;
}

/* __cnet_SendReq_PersonalRecord: request to the lobby server, personal record.
   Asks for one entry of a part of the player's record (request 0x6145).
   Both games. */
void __cnet_SendReq_PersonalRecord(s32 part, s32 entry) {
    SetSendCommand(&send_work, BY_GAME(0x25, 0x29));
    SetSendData8(&send_work, part);
    SetSendData8(&send_work, entry);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Clears the start of the lobby work, the request slots and the jobs.
   Both games. */
s32 reset_net_session_state(void) {
    CnetSys_w.active = 0;
    CnetSys_w.x14 = 0;
    CNET_F1(s32, 0x4) = 0;
    CNET_F1(s32, 0x8) = 0;
    CNET_F1(s16, 0x10) = 0;
    CNET_F1(s16, 0x12) = 0;
    CNET_F1(s32, 0xC) = 0;
    CNET_F1(s8, 0x1469) = 0;
    cnLBS_Init_LobbyBgProcess();
    cnLBS_Init_LobbyBgBurstProcess();
    return 0;
}

/* _cnet_RecvFromLbs_AnswerPlazaEntry: message from the lobby server, answer plaza entry.
   The answer to request 0x6207: the player is in the plaza asked for.
   Both games. */
void _cnet_RecvFromLbs_AnswerPlazaEntry(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_SetEntryFloorInfo(0);
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_AnswerPlazaExit: message from the lobby server, answer plaza exit.
   The answer to request 0x6306: the player has left the plaza.
   Both games. */
void _cnet_RecvFromLbs_AnswerPlazaExit(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_ClearEntryFloorInfo(0);
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_AnswerLobbyEntry: message from the lobby server, answer lobby entry.
   The answer to request 0x6305: the player is in the lobby asked for.
   Both games. */
void _cnet_RecvFromLbs_AnswerLobbyEntry(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_SetEntryFloorInfo(1);
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_AnswerRoomCreate: message from the lobby server, answer room create.
   The answer to request 0x6407: the player is in the room made.
   Both games. */
void _cnet_RecvFromLbs_AnswerRoomCreate(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_SetEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

/* Keeps the settings of the room to make and starts the job that sends them, reporting to cb; -1 while it is already
   going on.
   Both games. */
s32 create_slot_sm_arm(NetSlotName *settings, void (*cb)()) {
    D_0064CA2A[0] = *settings;
    if (CnetSys_w.burst[6].state == 0) {
        CnetSys_w.burst[6].cb = cb;
        CnetSys_w.burst[6].state = 1;
        CnetSys_w.burst[6].run = __cnet_bgProg_RoomSetRule;
        CnetSys_w.burst[6].x21 = 0;
        return 0;
    }
    return -1;
}

/* _cnet_RecvFromLbs_AnswerRoomEntry: message from the lobby server, answer room entry.
   The answer to request 0x6406: the player is in the room asked for.
   Both games. */
void _cnet_RecvFromLbs_AnswerRoomEntry(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_SetEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_AnswerRoomNamePermission: message from the lobby server, answer room name permission.
   The answer to request 0x6601: keeps its byte as the permission for a room's name.
   File 1 only. */
void _cnet_RecvFromLbs_AnswerRoomNamePermission(void) {
    u8 permission;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_Byte(&permission);
        CnetSys_w.ruletbl.name_perm = permission;
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_AnswerRoomPasswordPermission: message from the lobby server, answer room password permission.
   The answer to request 0x6602: keeps its byte as the permission for a room's password.
   File 1 only. */
void _cnet_RecvFromLbs_AnswerRoomPasswordPermission(void) {
    u8 permission;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_Byte(&permission);
        CnetSys_w.ruletbl.pw_perm = permission;
    }
    _cnet_Return_CallBack(0);
}

/* The job cnLBS_Read_PersonalRecord starts. Step 1 asks for one entry a frame: both parts of it in File 1; File 2 asks for part 0
   only and by its place in the list. Step 2 waits for all the answers, which res counts, and step 3 reports.
   Both games. */
void __cnet_bgProg_ReadPersonalRecord(int slot) {
    CNET_RES res;
    s32 i;
    u8 *number;
    u8 k;
    CNET_BURST *job = &CnetSys_w.burst[8];

    if (job->state != 0) {
        switch (job->x21) {
        case 0:
            job->x21++;
            job->res = 0;
            job->a0C = 0;
            break;
        case 1:
#ifdef VERSION_F2
            k = job->a0C;
            __cnet_SendReq_PersonalRecord(0, k);
            job->a0C++;
            k++;
            if (k >= D_006876D8[0]) {
                job->x21++;
            }
#else
            i = job->a0C;
            number = &D_006876D9[i];
            __cnet_SendReq_PersonalRecord(0, *number);
            __cnet_SendReq_PersonalRecord(1, *number);
            job->a0C++;
            if (i + 1 >= D_006876D8[0]) {
                job->x21++;
            }
#endif
            break;
        case 2:
            if (job->res >= BY_GAME(D_006876D8[0] * 2, D_006876D8[0])) {
                job->x21++;
            }
            break;
        case 3:
            job->state = 0;
            job->x21 = 0;
            res.val = 0;
            job->cb(res, &res);
            break;
        }
    }
}
