/* FILE 2 ONLY | online > lobby > friends and mail > user_search_f2.c */
/* NETWK.BIN, File 2: the user search, opened from the plaza menu and from the received mail screen: three ids to look
   for, where each found user is with their message, and joining a user found in another lobby. */
#include "common.h"
#include "menu_ver.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"
#include "netwk_f2_mail.h"

extern u8 D_0062EE3F[], D_0062EE40[];
void UserSearch_CopyPlace();
void UserSearch_GetPlace(u8 *, u16 *, u16 *, u8 *);

extern char D_006AE3E1[], D_006AE3E9[];
s32 cursor_nav_byte(void *, s32, s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void clear_overlay_callback_pool(void);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);
NetWidget *allocate_first_free_overlay_callback(void);
extern u8 f2_D_005FE688[];
s32 f2_func_005CFBF0(NetF2Work *w, u8 *step);
s32 func_005D0380(NetF2Work *w, u8 *step);
s32 JoinFound_Run(s32 unused, NetF2Dialog *dlg);
void JoinFound_StepCheckEntry();
extern u8 ClassInfo_by39[], gLobbyArea[], gLobbyFloor[], gLobbyRecords[];
void UserSearch_StepAsk();
void UserSearch_StepKeepPlace();
void UserSearch_StepStartSearch(NetF2Work *, NetF2Dialog *);
void UserSearch_StepKeepFailure(NetF2Work *, NetF2Dialog *);
void create_predefined_modal_text_callback(s32);
void *memcpy(void *, const void *, unsigned int);

s32 MsgDialog_ShowResult();
s32 MsgDialog_TakeResult();
s32 func_005D05E0();
s32 Lobby_LeaveForChosen();
s32 name_entry_kbd_menu3();
s32 Lobby_FindBlocker();
s32 Lobby_EnterChosenClass(void *);

NetMenuPos f2_D_005EBF80[4] = {
    { 0, 0 },
    { 40, 64 },
    { 40, 96 },
    { 40, 128 },
};

/* Opens the user search from the plaza menu: restarts it and makes it the screen's page.
   File 2 only. */
void UserSearch_OpenFromMenu(NetF2Work *work) {
    UserSearch_Open();
    work->unk1 = 2;
    work->step = 0;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
}

/* Takes the server's answer to a search that comes without a message: keeps where the user is.
   File 2 only. */
void UserSearch_TakeResults(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 0x24) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            D_0062EE34[0] = 2;
            UserSearch_CopyPlace((u8 *)D_0062EE38, D_0062EE3A, D_0062EE3C, D_0062EE3F);
        } else {
            D_0062EE34[0] = 1;
        }
    }
}

/* Runs the user search inside another screen's dialog; when it ends, that dialog goes back to its first state.
   File 2 only. */
s32 UserSearch_RunInDialog(NetF2Work *work, NetF2Dialog *d) {
    if (UserSearch_Step(work) != 0) {
        d->state = 0;
        d->step = 0;
    }
    return -1;
}

/* Takes the server's answer to a user search: where the user is and their message, or the server's own message.
   File 2 only. */
void UserSearch_TakeAnswer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 0x1E) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            D_0062EE34[0] = 2;
            UserSearch_GetPlace((u8 *)D_0062EE38, D_0062EE3A, D_0062EE3C, D_0062EE3F);
            cnLBS_Get_SerchUserPlaceMessage(D_0062EE40);
        } else {
            D_0062EE34[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Puts the user search back to its first step.
   File 2 only. */
void UserSearch_Open(void) {
    memset(f2_D_005FE688, 0, 0x18);
}

#pragma push
#pragma opt_propagation off /* match: keeps the step pointer in a register */
/* Runs one frame of the user search: its menu, the search, and joining a found user.
   File 2 only. */
s32 UserSearch_Step(NetF2Work *w) {
    u8 *step = f2_D_005FE688;
    s32 r = 0;

    switch (step[0]) {
    case 0:
        r = f2_func_005CFBF0(w, step);
        break;
    case 1:
        r = UserSearch_StepMenu((NetF2Work *)w, (NetF2Dialog *)step);
        break;
    case 2:
        r = UserSearch_RunSearch(w, (NetF2Dialog *)step);
        break;
    case 3:
        r = func_005D0380(w, step);
        break;
    case 4:
        r = JoinFound_Run((s32)w, (NetF2Dialog *)step);
        break;
    }
    return r;
}
#pragma pop

/* The search menu, three ids and send: confirm edits an id or starts the search, cancel leaves, and on a found user
   in another lobby the join button (0x200) asks to go there.
   File 2 only. */
s32 UserSearch_StepMenu(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        cursor_nav_byte(&d->sel, 3, 2);
        if (input_pressed(PAD_OK) != 0) {
            if (d->sel == 3 && MsgTarget_AnySet(w) == 0) {
                request_bank12_sound_by_event(5);
            } else {
                d->step++;
                d->sub = 0;
                d->unk14 = 1;
                d->timer = 8;
                request_bank12_sound_by_event(1);
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            return 1;
        } else if (d->sel < 3 && input_pressed(0x200) != 0 && (s8)w->unk0 != 4) {
            if (UserSearch_IsJoinable(w, d) == 0) {
                request_bank12_sound_by_event(5);
            } else {
                d->state = 4;
                d->step = 0;
                d->sub = 0;
            }
        }
        break;
    case 1:
        if (--d->timer <= 0) {
            if (d->sel == 3) {
                d->state++;
                d->step = 0;
                d->sub = 0;
            } else {
                d->state = 3;
                d->step = 0;
                d->sub = 0;
                MsgTarget_Reset(w);
                strcpy(D_006AE3E1, w->target[d->sel].id);
                strcpy(D_006AE3E9, w->target[d->sel].name);
            }
        }
        break;
    }
    return 0;
}

/* Returns 1 when the chosen result was found in a lobby other than the current one, so the player can join them
   there.
   File 2 only. */
s32 UserSearch_IsJoinable(NetF2Work *w, NetF2Dialog *d) {
    s32 n = d->sel;
    s32 r = 0;

    if (d->u.mark[n] > 0) {
        if (w->entry[n].kind == 3 && (w->entry[n].cls != ClassInfo_by39[0] || w->entry[n].area != gLobbyArea[0] ||
                                      w->entry[n].floor != gLobbyFloor[0])) {
            r = 1;
        }
    }
    return r;
}

/* Looks for the three ids one after another: the step the dialog is on.
   File 2 only. */
s32 UserSearch_RunSearch(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        UserSearch_StepStartSearch(w, d);
        break;
    case 1:
        UserSearch_StepAsk(w, d);
        break;
    case 2:
        UserSearch_StepKeepPlace(w, d);
        break;
    case 3:
        UserSearch_StepKeepFailure(w, d);
        break;
    }
    return 0;
}

/* Empties the results, shows the searching box and waits a moment.
   File 2 only. */
void UserSearch_StepStartSearch(NetF2Work *w, NetF2Dialog *d) {
    switch (d->sub) {
    case 0:
        w->unk13F0 = 0;
        d->sub++;
        d->timer = 0x10;
        create_predefined_modal_text_callback(0x64);
        memset(w->entry, 0, sizeof(w->entry));
        break;
    case 1:
        if (--d->timer < 0) {
            d->step++;
            d->sub = 0;
        }
        break;
    }
}

/* Keeps the server's failure text as the row of the id just searched, then goes to the next id.
   File 2 only. */
void UserSearch_StepKeepFailure(NetF2Work *w, NetF2Dialog *d) {
    memcpy(w->entry[w->unk13F0].name, w->message, 0x81);
    w->unk13F0++;
    d->step = 1;
    d->sub = 0;
}

/* Makes the rows of the user search list, with its own heading.
   File 2 only. */
void List_BuildSearchRows(u8 *owner, s8 kind) {
    WidgetDef *d;
    NetWidget *o;

    clear_overlay_callback_pool();
    for (d = D_0024AB0C[kind]; d->kind >= 0; d++) {
        o = allocate_first_free_overlay_callback();
        if (o == 0) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = d->kind;
        o->task = d->fn;
        o->unk3 = d->chan;
        o->unk10 = owner;
        o->x = f2_D_005EBF80[d->pos].x;
        o->y = f2_D_005EBF80[d->pos].y;
    }
    spawn_room_header_widget(0x12);
    enable_special_black_overlay_pass();
}

/* Goes to a found user: the step the dialog is at (question, check, enter).
   File 2 only. */
s32 JoinFound_Run(s32 unused, NetF2Dialog *dlg) {
    switch (dlg->step) {
    case 0:
        func_005D05E0();
        break;
    case 1:
        name_entry_kbd_menu3();
        break;
    case 2:
        JoinFound_StepCheckEntry();
        break;
    case 3:
        MsgDialog_TakeResult();
        break;
    case 4:
        MsgDialog_ShowResult();
        break;
    case 5:
        Lobby_LeaveForChosen();
        break;
    }
    return 0;
}

/* After a short wait, checks what bars entry to the found user's plaza; enters when nothing does.
   File 2 only. */
void JoinFound_StepCheckEntry(NetF2Work *work, NetF2Dialog *dlg) {
    s32 result;

    dlg->timer--;
    if (dlg->timer <= 0) {
        dlg->step++;
        result = Lobby_FindBlocker();
        if (result == 0) {
            Lobby_EnterChosenClass(work);
            return;
        }
        work->unk1044 = result + 2;
    }
}
