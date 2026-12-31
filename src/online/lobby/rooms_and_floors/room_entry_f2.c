/* FILE 2 ONLY | online > lobby > rooms and floors > room_entry_f2.c */
/* NETWK.BIN, File 2: making and entering an online room: the room screen's steps, its answers and its widgets. */
#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"

void NetFront_ResetBackground();
extern volatile s16 D_0062E234[];  /* match: read again for each member */
extern s16 D_0062E23C[];
extern u8 D_00306645[], D_005FFF42[];
void build_play_statistics();
void PersonalData_RequestSendF2(NetMiniData *, s32, void *);
void on_user_mini_data_answer(NetResult res);
void on_room_entry_answer(NetResult res);
s32 guard_selected_room_status(void);
void Room_RequestLists(void);
void Room_RequestLeave(void *);
void func_005D2F90(NetResult res);
void func_005D2D10(NetResult res);

/* The entries of the list the room is made from (NetListView's, whose kind and sub are read as s8 here). */
typedef struct {
    u8 unk0[2];
    s8 kind;                    /* 0x2 */
    s8 sub;                     /* 0x3 */
} F2Pick;

void Room_StepReadMembers();
void Room_StepStartChoice();
void Room_StepReturnToPlaza();
void Room_StepLeave();
void RoomSlots_DrawMember(NetWidget *);
void RoomSlots_DrawBlinkMark(NetWidget *);

/* Closes the user search and restarts the page it was opened from: from its first step (how 0) or at its step 6
   (how 1). No call passes how 2, which sets unkE 3 and clears the row cursor (unk8FF).
   File 2 only. */
void UserSearch_Close(NetF2Work *work, s32 how) {
    work->unk1 = 0;
    if (how != 2) {
        if (how != 1) {
            work->step = 0;
            work->step2 = 0;
            work->step3 = 0;
            work->step4 = 0;
            return;
        }
        work->step = 0;
        work->step2 = 6;
        work->step3 = 0;
        work->step4 = 0;
        return;
    }
    work->step = 3;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
    work->menuCursor = 0;
    work->unk900 = work->unk44C;
    work->unk901 = 0;
}

/* Goes back into the room screen at its third step, or at its fourth when how is 0.
   File 2 only. */
void RoomEntry_Restart(NetF2Work *work, s32 how) {
    if (how == 0) {
        work->unk1 = 0;
        work->step = 3;
        work->step2 = 3;
        work->step3 = 0;
        work->step4 = 0;
    } else {
        work->unk1 = 0;
        work->step = 3;
        work->step2 = 2;
        work->step3 = 0;
        work->step4 = 0;
        work->unk443 = 1;
        work->unk4AF = 1;
    }
    NetFront_ResetBackground(work);
    work->unk45D = 2;
    work->unk13F7 = 0;
}

/* File 2's steps for making and entering a room: sends the room's settings, enters it, waits for the answer, then
   asks for the match entry and the room's place.
   File 2 only. */
void Room_StepMakeAndEnter(NetFrontWork *w) {
    NetMiniData *room;
    s32 n;

    switch (w->step3) {
    case 0:
        start_request_timeout();
        w->awaitedRequest = 0xD;
        room = (NetMiniData *)((u8 *)w + F2_WEST(0x1C40, 0x1E50));
        memset(room, 0, sizeof(NetMiniData));
        build_play_statistics(room);
        room->id = D_0062E23C[0];
        room->kind = ((F2Pick *)w->unk18)[D_0062E234[0]].kind;
        room->sub = ((F2Pick *)w->unk18)[D_0062E234[0]].sub;
        room->scenario = D_00306645[0];
        PersonalData_RequestSendF2(room, sizeof(NetMiniData), on_user_mini_data_answer);
        w->step3++;
        w->unk456 = 0;
        break;
    case 1:
    case 3:
    case 6:
    case 8:
        wait_request_or_leave();
        break;
    case 2:
        start_request_timeout();
        w->awaitedRequest = 0x11;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, on_room_entry_answer);
        w->step3++;
        w->unk974 = 0x708;
        break;
    case 4:
        if (guard_selected_room_status() != 0) {
            w->step3++;
        } else {
            w->unk974--;
            n = w->unk979;
            if (n == 0) {
                Room_RequestLists();
            } else if ((s8)n == 1 || (s8)n == 2) {
                w->step3++;
            } else if (w->unk974 <= 0) {
                w->step3++;
#if defined(NETFRONT_REGIONAL)
                /* the wait ran out: the US and PAL discs close the room */
                { int UsLobby_CloseRoom(int property, void (*cb)()); UsLobby_CloseRoom(0, 0); }
#endif
            }
        }
        break;
    case 5:
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x14;
        n = cnLbc_CheckInFloorOrder(2);
        n--;
        w->unk97C[n] = 1;
        Room_RequestLeave(func_005D2F90);
        break;
    case 7:
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, func_005D2D10);
        break;
    }
}

/* Runs the step of the wait in a room: reading the members, the start choice, going back to the plaza, leaving.
   File 2 only. */
void Room_RunWaiting(NetF2Work *w, s32 busy) {
    switch (w->step2) {
    case 0:
        Room_StepReadMembers(w, busy);
        break;
    case 1:
#ifdef VERSION_F2_PAL
        Room_StepStartChoice(w);
#else
        if (busy == 0) {
            Room_StepStartChoice(w);
        }
#endif
        break;
    case 2:
        Room_StepReturnToPlaza(w);
        break;
    case 3:
        Room_StepLeave(w);
        break;
    }
}

/* Does nothing: an empty function the game keeps.
   File 2 only. */
void func_005D2B80(void) {
}

/* Does nothing: an empty function the game keeps.
   File 2 only. */
void func_005D2B90(void) {
}

/* Takes the server's answer to a room request: moves on and records whether it worked.
   File 2 only. */
void Room_TakeEnterLevelsAnswer(NetResult res) {
    NetF2Work *w = (NetF2Work *)gNetFront;

    if (gNetFront[0] != 6 && w->request == 0x23) {
        w->request = 0;
        w->step3++;
        if (res.val == 0) {
            w->unk98F = 1;
        } else {
            w->unk98F = 2;
        }
    }
}

/* Makes the room screen's widgets for owner: one, then two numbered ones.
   File 2 only. */
void Room_UiBuildTasks(void *owner) {
    NetWidget *w;
    s32 i;

    w = allocate_first_free_overlay_callback();
    if (w != 0) {
        w->inUse = 1;
        w->drawn = 1;
        w->task = RoomSlots_DrawMember;
        w->pic = 0x121;
        w->unk10 = owner;
        w->unk34 = -0x1F;
        for (i = 0; i < 2; i++) {
            w = allocate_first_free_overlay_callback();
            w->inUse = 1;
            w->drawn = 1;
            w->channel = i;
            w->unk3 = 0;
            w->pic = i + 0xD9;
            w->task = RoomSlots_DrawBlinkMark;
            w->unk10 = owner;
            w->unk34 = -0x1F;
        }
    }
}
