/* BOTH GAMES | online > lobby > talking to the server > lb_cli.c */
/* NETWK.BIN: what the lobby client knows of the plaza, lobby and room chosen, and two notices about rooms.
 * Each function stands alone; read them in any order.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_cli.c. */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"


extern u8 ClassInfo_by39[];         /* the number chosen at each lobby level, 4 bytes apart */
extern NetPlazaInfo PlazaInfo[];
extern s8 D_0062E238[], D_0062E239[];
extern s16 D_0062E23C[];
extern u8 gLobbyEntryKind[];             /* how the lobby was entered */

/* cnLbc_CheckInFloorOrder: lobby client, check in floor order.
   Returns the number chosen at a lobby level: 0 plaza, 1 lobby, 2 room.
   Both games. */
// src: MH1 0x005C09B0
s32 cnLbc_CheckInFloorOrder(s32 level) {
    s32 r;

    switch (level & 0xFF) {
    case 0:
        r = ClassInfo_by39[0];
        break;
    case 1:
        r = ClassInfo_by39[4];
        break;
    case 2:
        r = ClassInfo_by39[8];
        break;
    }
    return r;
}

s32 lookup_id_to_byte(s32);

/* Returns one of the three values the offline game takes back when the online play ends
   (start_game_from_lobby keeps them at D_002F88B8, D_002F88C0 and D_002F88BC). The front end's byte 9
   chooses how: when set, value 0 is the entry the id at 0xC finds in the id table gNpcIdRecords (the table File 2's
   character choice lists; 0 when it is not there), value 1 is the id itself and value 2 is 0; when clear, value 0 is
   the id, value 1 is 0 and value 2 is byte 8. What the three values mean to the offline game is not known yet, so
   the name is a placeholder.
   Both games. */
s32 get_selected_room_field(s32 field) {
    s32 value;

    switch (field) {
    case 0:
        if (D_0062E239[0] != 0) {
            value = lookup_id_to_byte(D_0062E23C[0]);
            if (value == 999) {
                return 0;
            }
            return value;
        }
        return D_0062E23C[0];
    case 1:
        if (D_0062E239[0] != 0) {
            return D_0062E23C[0];
        }
        return 0;
    case 2:
        if (D_0062E239[0] != 0) {
            return 0;
        }
        return D_0062E238[0];
    }
    return 0;
}

/* Notice: reads the property of the room the server has just named into its PlazaInfo entry.
   Both games. */
// src: MH1 0x005C1570
void CallBack_Event_RoomProperty(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    cnLBS_Get_RoomProperty(room, &PlazaInfo[room - 1].unk14);
}

/* Notice: reads the five counts of the room the server has just named into its PlazaInfo entry.
   Both games. */
// src: MH1 0x005C1600
void CallBack_Event_RoomCapacity(void) {
    u16 room;
    NetPlazaInfo *info;

    cnetGet_Room_LastRecvNumber(&room);
    info = &PlazaInfo[room - 1];
    cnLBS_Get_RoomJoinInfo(room, &info->unk4, &info->unk6, &info->unk8, &info->unkA, &info->unkC);
}

/* True when the lobby was entered in a way (gLobbyEntryKind) that level lets through: 1 only way 1, 2 ways 1 and 3, 3 all
   three. The lobby shows the server's top information by this, with the level that comes with it.
   Both games. */
s32 check_top_information_level(s32 level) {
    switch (level & 0xFF) {
    case 0:
        return 0;
    case 1:
        if (gLobbyEntryKind[0] == 1) {
            return 1;
        }
        break;
    case 2:
        if (gLobbyEntryKind[0] == 1) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 3) {
            return 1;
        }
        break;
    case 3:
        if (gLobbyEntryKind[0] == 1) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 3) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 2) {
            return 1;
        }
        break;
    }
    return 0;
}
