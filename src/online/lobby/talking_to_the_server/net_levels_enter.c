/* BOTH GAMES | online > lobby > talking to the server > net_levels_enter.c */
/* NETWK.BIN: entering a plaza, a lobby or a room.
 * Start at cnLBS_PlazaEntry; the lobby and room ones follow the same pattern.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_levels_enter.c. */
#include "capcom/lbnet.h"

/* The plaza, lobby and room chosen while the request to enter it is out. */
extern s8 D_0064FF42[], D_0064FF43[], D_0064FF44[];

int __cnetSub_Set_BgProcess();
/* As these callers see them: the ids are passed as they came. The definitions take int. */
int __cnet_SendReq_AppointJump(u16 plaza, u16 lobby, u16 room);
int __cnet_SendReq_PieceEntry(int kind, u16 id);
int __cnet_SendReq_RoomCreate(u16 id);
int __cnet_SendReq_RoomEntry(u16 id, int password);

/* Keeps id as the plaza (level 0), lobby (1) or room (2) being entered.
   match: static, so that its callers keep values in a2 across the call, as the original does.
   Both games. */
// src: MH1 0x005A39D0
static void __cnet_KeepEntryFloorInfo(s32 level, u16 id) {
    switch (level & 0xFF) {
    case 0:
        D_0064FF42[0] = id;
        break;
    case 1:
        D_0064FF43[0] = id;
        break;
    case 2:
        D_0064FF44[0] = id;
        break;
    }
}

/* cnLBS_PlazaEntry: lobby server request, plaza entry.
   Enters plaza id (request 0x6207); done gets the reply. This and the four below return the request's slot, -1 if none
   is free.
   Both games. */
int cnLBS_PlazaEntry(u16 id, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);
    u16 seq;

    if (slot != -1) {
        seq = __cnet_SendReq_PieceEntry(0, id);
        __cnet_KeepEntryFloorInfo(0, id);
        CnetSys_w.bg[slot].cmd = seq;
        return slot;
    }
    return -1;
}

/* cnLBS_LobbyEntry: lobby server request, lobby entry.
   Enters lobby id (request 0x6305).
   Both games. */
int cnLBS_LobbyEntry(u16 id, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);
    u16 seq;

    if (slot != -1) {
        seq = __cnet_SendReq_PieceEntry(1, id);
        __cnet_KeepEntryFloorInfo(1, id);
        CnetSys_w.bg[slot].cmd = seq;
        return slot;
    }
    return -1;
}

/* cnLBS_RoomCreate: lobby server request, room create.
   Creates room id (request 0x6407).
   Both games. */
int cnLBS_RoomCreate(u16 id, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);
    u16 seq;

    if (slot != -1) {
        seq = __cnet_SendReq_RoomCreate(id);
        __cnet_KeepEntryFloorInfo(2, id);
        CnetSys_w.bg[slot].cmd = seq;
        return slot;
    }
    return -1;
}

/* cnLBS_RoomEntry: lobby server request, room entry.
   Enters room id with a password (request 0x6406).
   Both games. */
int cnLBS_RoomEntry(u16 id, int password, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);
    u16 seq;

    if (slot != -1) {
        seq = __cnet_SendReq_RoomEntry(id, password);
        __cnet_KeepEntryFloorInfo(2, id);
        CnetSys_w.bg[slot].cmd = seq;
        return slot;
    }
    return -1;
}

/* LobbyReq_EnterLevels: lobby request, enter levels.
   Jumps to a plaza, lobby and room at once (request 0x6209).
   Both games. */
// src: MH2 0x00704430
int LobbyReq_EnterLevels(u16 plaza, u16 lobby, u16 room, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        __cnet_KeepEntryFloorInfo(0, plaza);
        __cnet_KeepEntryFloorInfo(1, lobby);
        __cnet_KeepEntryFloorInfo(2, room);
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_AppointJump(plaza, lobby, room);
        return slot;
    }
    return -1;
}
