/* FILE 2 ONLY | online > lobby > talking to the server > lobby_callbacks_f2.c */
/* NETWK.BIN, File 2: lobby request callbacks of its room screen (screen 0xE). */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"

extern s8 gNetFront[], gNetFrontStep[], gNetFrontStep2[], gNetFrontStep3[];
extern u8 gNetFrontAwaitedRequest[], gLobbyFloor[], gRoomMembers[];
extern NetPlazaInfo PlazaInfo[];
void *memset(void *, int, unsigned int);
void request_modal_close_by_id_or_all_marker(s32);
void reset_to_frontend_mode_11(NetFrontWork *);
void cnLBS_Get_RoomMemberList(u16, char *, char *, u8 *);
void Lobby_ReadRoomJoinedUsers(u16, u8 *);

/* The answer to entering a lobby: on success the lobby screen goes on to its next part, else it closes message 0x4C
   and returns to front-end screen 11.
   File 2 only. */
void LobbyEnter_TakeAnswerF2(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 5) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep[0]++;
        } else {
            request_modal_close_by_id_or_all_marker(0x4C);
            reset_to_frontend_mode_11((NetFrontWork *)gNetFront);
        }
    }
}

/* The answer to the room's member list: clears the four member slots, then fills each with a member's id, handle and
   details.
   File 2 only. */
void RoomMembers_TakeList(NetResult res) {
    s32 i;

    if (gNetFront[0] != 6 && gNetFront[0] == 0xE) {
        gNetFrontStep3[0]++;
        memset(gRoomMembers, 0, F2_WEST(0xEA0, 0xEC0));
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)gNetFront + i * F2_WEST(0x3A8, 0x3B0);

                cnLBS_Get_RoomMemberList(i, (char *)r + F2_WEST(0x2E6C, 0x309C), (char *)r + F2_WEST(0x2E74, 0x30AC), r + F2_WEST(0x2E88, 0x30C0));
            }
        }
    }
}

/* The answer to asking how many players are in a room: stores the count in that room's PlazaInfo entry, or 0 when it
   failed.
   File 2 only. */
void RoomPlayers_TakeCount(NetResult res) {
    if (gNetFront[0] != 6 && gNetFront[0] == 0xE) {
        s32 n;

        gNetFrontStep3[0]++;
        n = gLobbyFloor[0];
        if (res.val == 0) {
            Lobby_ReadRoomJoinedUsers(n, (u8 *)&PlazaInfo[n - 1].unk2);
        } else {
            PlazaInfo[n - 1].unk2 = 0;
        }
    }
}
