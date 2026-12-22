/* FILE 2 ONLY | online > lobby > friends and mail > message_dialogs_f2.c */
/* NETWK.BIN, File 2: the friends page's dialog (asking the server where a friend is), the user search's steps (finding
   which lobby each of three ids is in), and the widgets of their lists. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "netwk_f2_mail.h"
void List_BuildSearchRows(NetF2Dialog *, s32);

extern u8 D_006AE410[];
extern u16 D_006AE418[], D_006AE41A[];
typedef struct { u8 unk0[8]; s8 on; u8 unk9; s16 frames; } F2Mark; /* 0xC */
typedef struct { u8 step; u8 unk1[3]; s32 timer; } F2SendState;
extern NetF2Work gNetFront;
extern F2Mark f2_D_006AE420[];
extern F2SendState D_006AE400[];
extern NetF2Dialog D_005FE640[];
extern s16 D_005EBAEC[], D_005EBAF0[];

void start_request_timeout(void);
void UserSearch_Send(u8 *, void *);
void UserSearch_TakeResults();
s32 FriendPage_BuildRows(NetF2Work *, NetF2Dialog *);
s32 MsgTarget_StepFriendPicker(NetF2Work *, NetF2Dialog *);
s32 MsgDialog_StepMenu(NetF2Work *, NetF2Dialog *);
s32 func_005CC360(NetF2Work *, NetF2Dialog *);
s32 MsgTarget_TakeFriend(NetF2Work *, NetF2Dialog *);
s32 UserSearch_RunInDialog(NetF2Work *, NetF2Dialog *);
s32 WriteMail_RunThenRestart();
void spawn_menu_widgets_from_table(s32, s32, void *, s8);
s32 cursor_nav_byte(void *, s32, s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void request_modal_close_by_id_or_all_marker(s32);
void create_modal_with_choice_cursor(s32, void *);
int LobbyReq_SearchUser(char *id, void (*done)());
void UserSearch_TakeAnswer();
void FriendData_CopyToTemp(void);
void clear_overlay_callback_pool(void);
void ui_alloc_render_record(NetF2Dialog *, s32);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);

/* Asks the server where a friend is (the picker starts this for a shown row with no answer from the last 90
   seconds) and marks the row with the result.
   File 2 only. */
void FriendCheck_Run(void) {
    F2SendState *st = D_006AE400;

    switch (st->step) {
    case 0:
        if (gNetFront.unk44F != 0) {
            st->step = 1;
        }
        break;
    case 1:
        start_request_timeout();
        st->step = 2;
        st->timer = 0x708;
        gNetFront.request = 0x24;
        gNetFront.unk1044 = 0;
        UserSearch_Send(D_006AE410, UserSearch_TakeResults);
        break;
    case 2:
        if (gNetFront.unk1044 == 1) {
            D_006AE41A[0] = 2;
            f2_D_006AE420[D_006AE418[0]].frames = 0x1518;
            f2_D_006AE420[D_006AE418[0]].unk9 = 2;
            st->step = 0;
            gNetFront.unk44F = 0;
        } else if (gNetFront.unk1044 == 2) {
            D_006AE41A[0] = gNetFront.cur.kind;
            f2_D_006AE420[D_006AE418[0]].frames = 0x1518;
            if (D_006AE41A[0] == 0) {
                f2_D_006AE420[D_006AE418[0]].unk9 = 1;
            } else {
                f2_D_006AE420[D_006AE418[0]].unk9 = 3;
            }
            st->step = 0;
            gNetFront.unk44F = 0;
        }
        break;
    }
}

/* Runs the friends page (unk1 9): its state picks the part to run (start, friend picker, menu, and four more), and a
   part that returns 1 closes it.
   File 2 only. */
void FriendPage_Run(NetFrontWork *w) {
    s32 r;
    NetF2Dialog *d;

    switch (w->step) {
    case 0:
        w->step++;
        memset(D_005FE640, 0, sizeof(NetF2Dialog));
    case 1:
        d = D_005FE640;
        switch (D_005FE640[0].state) {
        case 0:
            r = FriendPage_BuildRows((NetF2Work *)w, d);
            break;
        case 1:
            r = MsgTarget_StepFriendPicker((NetF2Work *)w, d);
            break;
        case 2:
            r = MsgDialog_StepMenu((NetF2Work *)w, d);
            break;
        case 3:
            r = func_005CC360((NetF2Work *)w, d);
            break;
        case 4:
            r = MsgTarget_TakeFriend((NetF2Work *)w, d);
            break;
        case 5:
            r = UserSearch_RunInDialog((NetF2Work *)w, d);
            break;
        case 6:
            r = WriteMail_RunThenRestart((NetF2Work *)w, d);
            break;
        }
        switch (r) {
        case 0:
            break;
        case -1:
            break;
        case 1:
            w->unk1 = 0;
            w->step = 0;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            break;
        }
        break;
    }
}

/* Dialog part: shows the dialog's menu; confirm goes on to part 4 after 8 frames, cancel goes back to the start.
   File 2 only. */
s32 MsgDialog_StepMenu(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        spawn_menu_widgets_from_table(0x11, 0, d->unkE, *(s8 *)&d->count);
        d->step++;
        break;
    case 1:
        cursor_nav_byte(d->unkE, 1, 3);
        if (input_pressed(PAD_OK) != 0) {
            d->step++;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_pressed(PAD_BACK) != 0) {
            d->state = 0;
            d->step = 0;
            w->unk443 = 1;
            request_bank12_sound_by_event(2);
        }
        break;
    case 2:
        d->timer--;
        if (d->timer < 0) {
            d->state = 4;
            d->step = 0;
        }
        break;
    }
    return -1;
}

/* Widget task of the dialog's list: the first two widgets mark the chosen line (the second one scrolls), the others
   are the lines, hidden past the end of the list or under the mark.
   File 2 only. */
void MsgDialog_DrawList(NetWidget *w) {
    NetF2Dialog *d = w->unk10;

    if (d->count != 0) {
        switch (w->unk3) {
        case 0:
            w->y = D_005EBAF0[d->sel];
            w->drawn = 1;
            break;
        case 1:
            if (w->step == 0) {
                w->flags |= 0x400;
                w->colour = 0xFF804000;
                w->fadeSpeed = 1;
                w->step++;
            }
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
            w->y = D_005EBAF0[d->sel];
            w->drawn = 1;
            break;
        default:
            w->y = D_005EBAEC[w->unk3];
            if (w->unk3 - 2 == d->sel) {
                w->drawn = 0;
            } else {
                w->drawn = 1;
            }
            if (w->unk3 - 2 >= d->count) {
                w->drawn = 0;
            }
            break;
        }
        w->x = 0x28;
        w->unk42 = 0;
    } else {
        w->drawn = 0;
    }
}

/* Starts the user search: clears where the user was found and the kept results, reloads the friend list copy, builds
   the screen's widgets and moves on.
   File 2 only. */
s32 f2_func_005CFBF0(NetF2Work *w, NetF2Dialog *d) {
    memset(&w->cur, 0, sizeof(w->cur) + sizeof(w->unk10D2));
    memset(w->entry, 0, sizeof(w->entry));
    FriendData_CopyToTemp();
    clear_overlay_callback_pool();
    List_BuildSearchRows(d, 0);
    ui_alloc_render_record(d, 3);
    ui_alloc_render_record(d, 4);
    d->u.mark[0] = 0;
    d->u.mark[1] = 0;
    d->u.mark[2] = 0;
    d->state++;
    return 0;
}

/* Target search step: asks the server which lobby the next of the three targets is in, then marks the target's row
   by the answer; with no target left it goes back to the list.
   File 2 only. */
void UserSearch_StepAsk(NetF2Work *w, NetF2Dialog *d) {
    switch (d->sub) {
    case 0:
        w->unk1044 = 0;
        for (;;) {
            if (w->unk13F0 > 2) {
                d->state = 1;
                d->step = 0;
                d->sub = 0;
                request_bank12_sound_by_event(4);
                return;
            }
            if (w->target[w->unk13F0].id[0] != 0) {
                break;
            }
            w->unk13F0++;
        }
        d->sub = 1;
        start_request_timeout();
        w->request = 0x1E;
        LobbyReq_SearchUser(w->target[w->unk13F0].id, UserSearch_TakeAnswer);
        break;
    case 1:
        if (w->unk1044 != 0) {
            d->sub = 0;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
            if (w->unk1044 == 1) {
                d->step = 3;
                d->u.mark[w->unk13F0] = -1;
            } else {
                d->step = 2;
                d->u.mark[w->unk13F0] = 1;
            }
        }
        break;
    }
}

/* Keeps the place the server found for the current target and goes on to the next target.
   File 2 only. */
void UserSearch_StepKeepPlace(NetF2Work *w, NetF2Dialog *d) {
    w->entry[w->unk13F0].cls = w->cur.cls;
    w->entry[w->unk13F0].area = w->cur.area;
    w->entry[w->unk13F0].floor = w->cur.floor;
    w->entry[w->unk13F0].unk6 = w->cur.unk6;
    w->entry[w->unk13F0].kind = w->cur.kind;
    memcpy(w->entry[w->unk13F0].name, w->cur.name, 0x81);
    w->unk13F0++;
    d->step = 1;
    d->sub = 0;
}

/* Takes the picked entry back as the chosen lobby with its target, and asks the yes/no question.
   File 2 only. */
void func_005D05E0(NetF2Work *w, NetF2Dialog *d) {
    w->cur.cls = w->entry[d->sel].cls;
    w->cur.area = w->entry[d->sel].area;
    w->cur.floor = w->entry[d->sel].floor;
    w->cur.unk6 = w->entry[d->sel].unk6;
    w->cur.kind = w->entry[d->sel].kind;
    memcpy(w->cur.name, w->entry[d->sel].name, 0x81);
    memcpy(w->edit.text + 1, w->target[d->sel].id, 8);
    memcpy(w->edit.text + 9, w->target[d->sel].name, 0x10);
    w->yesNoCursor = 1;
    w->questionUp = 0;
    create_modal_with_choice_cursor(-0x50, &w->yesNoCursor);
    d->step++;
    d->sub = 0;
}
