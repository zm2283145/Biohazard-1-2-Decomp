/* FILE 2 ONLY | online > lobby > rooms and floors > room_list_records_f2.c */
/* NETWK.BIN, File 2: filling the plaza, lobby and room rows from what the server sent (names, status, player counts,
   password information), and the widgets and replies of those screens. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"

s32 Cnet_GetPlazaPlayerCounts(u16 room, u16 n, u16 *out);
extern s8 gServerMessageBlocked[];

/* Bytes per room in the lobby tables (PlazaInfo and the tables of its size), and per room in CnetSys_w. */
#define PLAZA_RECORD_SIZE 0x15C
extern u8 D_0062CAE0[];
int Lobby_ReadPlazaJoinedUsers();
extern u8 gLobbyRecords[];
int Lobby_ReadLobbyJoinedUsers();
extern u8 PlazaInfo[];
int Lobby_ReadRoomName();
int Lobby_ReadRoomJoinedUsers();
extern s8 f2_D_0062E24B[];
extern s32 D_0062E682[];
extern s32 D_0062E684[];
void RoomScreen_DrawCaption(NetWidget *w);
extern u8 f2_D_0062E234[];
extern s8 gNetFrontStep[], gNetFrontStep2[];
void draw_caption_text(u8, u8, u8);

/* Reads a plaza's two player counts, which the plaza list adds up.
   File 2 only. */
void PlazaList_ReadPlayerCounts(u8 room, u16 *score) {
    Cnet_GetPlazaPlayerCounts(room, 2, score);
    if (score[0] > 9999) {
        score[0] = 9999;
    }
    if (score[1] > 9999) {
        score[1] = 9999;
    }
}

/* On the room screens, notes that a member joined or room data arrived; while noted, no server message is fetched.
   File 2 only. */
void RoomScreen_NoteUpdate(void) {
    if (gNetFront[0] == 4 || gNetFront[0] == 0xE) {
        gServerMessageBlocked[0] = 1;
    }
}

/* Reads a plaza's player count.
   File 2 only. */
void PlazaRecord_ReadPlayerCount(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    Lobby_ReadPlazaJoinedUsers(room, D_0062CAE0 + ((room - 1) * PLAZA_RECORD_SIZE) + 2);
}

/* Reads a lobby's player count.
   File 2 only. */
void LobbyRecord_ReadPlayerCount(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    Lobby_ReadLobbyJoinedUsers(room, gLobbyRecords + ((room - 1) * PLAZA_RECORD_SIZE) + 2);
}

/* Copies a room's name into its row.
   File 2 only. */
void RoomRecord_ReadName(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    Lobby_ReadRoomName(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 0x18);
}

/* Reads a room's status byte.
   File 2 only. */
void RoomRecord_ReadStatus(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    cnLBS_Get_RoomStatus(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 0xE);
}

/* Reads a room's player count.
   File 2 only. */
void RoomRecord_ReadPlayerCount(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    Lobby_ReadRoomJoinedUsers(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 2);
}

/* Reads a room's password information.
   File 2 only. */
void RoomRecord_ReadPasswordInfo(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    cnLBS_Get_RoomPasswordInfo(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 0xF);
}

/* Takes the server's answer on the screen inside a plaza: the first time, fetches the server's message.
   File 2 only. */
void PlazaScreen_TakeNotice(CNET_RES_IN(res)) {
    if (gNetFront[0] != 6 && gNetFront[0] == 2 && f2_D_0062E24B[0] == 0) {
        f2_D_0062E24B[0] = 1;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
}

/* On screens 4 and 14, copies the two counts of players entered for the match, held for the room whose number the
   server sent last, into D_0062E682 and D_0062E684. Nothing is sent to the server.
   File 2 only. */
void RoomScreen_ReadJoinCount(void) {
    u16 room;

    if ((gNetFront[0] == 4) || (gNetFront[0] == 0xE)) {
        cnetGet_Room_LastRecvNumber(&room);
        cnLBS_Get_MatchEntryJoinUser(room, D_0062E682, D_0062E684);
    }
}

/* Starts a widget that draws one row of the side panel.
   File 2 only. */
void Panel_StartRow(s8 unk3, s8 unk38, s32 unk10) {
    NetWidget *widget;

    widget = allocate_first_free_overlay_callback();
    if (widget != NULL) {
        widget->drawn = 0;
        widget->task = RoomScreen_DrawCaption;
        widget->unk3 = unk3;
        widget->unk38 = unk38;
        widget->unk10 = (void *)unk10;
    }
}

/* Widget callback: the caption line for the chosen row.
   File 2 only. */
void RoomScreen_DrawCaption(NetWidget *w) {
    u8 *row = w->unk10;
    u8 table, idx;

    if (gNetFront[0] == 0xE && gNetFrontStep[0] == 3 && gNetFrontStep2[0] == 1) {
        draw_caption_text(w->unk38, 5, f2_D_0062E234[0]);
    } else {
        table = w->unk3;
        if (row == 0) {
            idx = 0;
        } else {
            idx = *row;
        }
        draw_caption_text(table, 5, idx);
    }
}
