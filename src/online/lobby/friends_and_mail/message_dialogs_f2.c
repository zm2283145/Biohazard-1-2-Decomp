/* FILE 2 ONLY | online > lobby > friends and mail > message_dialogs_f2.c */
/* NETWK.BIN, File 2: the friends page's dialog (asking the server where a friend is), the user search's steps (finding
   which lobby each of three ids is in), and the widgets of their lists. */
#include "common.h"
#include "netwk_ver.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "netwk_f2_mail.h"
#include "collection_f2.h"
#include "keyboard_functions.h"
#include "lobby_friends_and_mail_f2_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "message_dialogs_f2_decls.h"

void UserSearch_Send(u8 *, void *);
s32 MsgDialog_StepMenu(NetF2Work *, NetF2Dialog *);
void ui_alloc_render_record(NetF2Dialog *, s32);

s16 D_005EBAF0[8] = {
    120, 152, 184, 216, 248, 280, 312, 360,
};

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
            r = FriendPage_StepDelete((NetF2Work *)w, d);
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
#if !defined(NETFRONT_REGIONAL)
        cursor_nav_byte(d->unkE, 1, 3);
#endif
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

/* Dialog part: the question whether to delete the chosen friend. Yes takes the friend out of the list (the rows
   after it move up), saves the settings file and moves the cursor back onto the list; a failed save puts the old
   list back. Always returns -1.
   File 2 only. */
s32 FriendPage_StepDelete(NetF2Work *w, NetF2Dialog *d) {
    s32 r;
    s32 pos;
    s32 next;

    switch (d->step) {
    case 0:
        d->step++;
        w->yesNoCursor = 1;
        d->timer = 0x10;
        spawn_message_widget_with_data(0x3C, &w->yesNoCursor, &tmp_friend_data[d->top + d->sel]);
        memset(&w->edit, 0, F2_WEST(0x9D, 0xA5));
        strncpy(w->edit.id, tmp_friend_data[d->top + d->sel].id, NETF2_ID_LEN);
        strncpy(w->edit.name, tmp_friend_data[d->top + d->sel].name, 0x10);
        break;
    case 1:
        if (--d->timer <= 0) {
            d->step++;
        }
        break;
    case 2:
        if (input_cancel_pressed() != 0) {
            request_bank12_sound_by_event(2);
            w->unk45A = 1;
            d->state = 1;
            d->step = 0;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x3C);
        } else if (input_confirm_pressed() != 0) {
            d->step++;
            w->questionUp = 1;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else {
            Cursor_NavRepeat(&w->yesNoCursor, 1, 3);
        }
        break;
    case 3:
        d->timer--;
        if (d->timer < 0) {
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x3C);
            if (w->yesNoCursor == 0) {
                d->step = 4;
            } else {
                d->step = 6;
                d->sub = 2;
                w->unk45A = 1;
            }
        }
        break;
    case 4:
        /* match: the row and the one after it as two locals (written in one expression the sum adds the other way) */
        pos = d->top + d->sel;
        next = pos + 1;
        memcpy(&tmp_friend_data[pos], &tmp_friend_data[next], (0x32 - next) * F2_WEST(0x30, 0x38));
        memset(&tmp_friend_data[0x31], 0, sizeof(NetF2Friend));
        d->step++;
        d->sub = 0;
        w->unk45A = 0;
        copy_temp_friends_to_cnfile();
        break;
    case 5:
        if ((r = SaveNetFile_ForLobby()) != 0) {
            if (r < 0) {
                d->sub = 10;
                FriendData_CopyToTemp();
                d->state = 1;
                d->step = 0;
                d->sub = 0;
                w->unk45A = 1;
                FriendMarks_Update(tmp_friend_data);
            } else {
                d->sub = 3;
                restore_friends_from_temp();
                d->step = 6;
                d->sub = 0;
                w->unk45A = 1;
                FriendMarks_Update(tmp_friend_data);
            }
        }
        break;
    case 6:
        switch (d->sub) {
        case 0:
            d->sub++;
            d->count--;
            if ((s8)d->count <= 0) {
                d->count = 0;
                d->top = 0;
                d->sel = 0;
                w->unk443 = 1;
            } else {
                pos = d->sel + d->top * 8;
                if (pos < 8) {
                    d->top = 0;
                    if (d->sel >= d->count) {
                        d->sel = d->count - 1;
                    }
                } else if (d->count - 8 < pos) {
                    d->top--;
                    if ((s8)d->top < 0) {
                        d->top = 0;
                    }
                }
            }
            d->timer = 0x4C;
            create_predefined_modal_text_callback(-0x7D);
            break;
        case 1:
            if (--d->timer <= 0) {
                d->sub++;
                d->timer = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            break;
        case 2:
            if (--d->timer <= 0) {
                d->state = 1;
                d->step = 0;
            }
            break;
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
            if (NETF2_TARGET_KEY(w->target[w->unk13F0])[0] != 0) {
                break;
            }
            w->unk13F0++;
        }
        d->sub = 1;
        start_request_timeout();
        w->request = 0x1E;
        LobbyReq_SearchUser(NETF2_TARGET_KEY(w->target[w->unk13F0]), UserSearch_TakeAnswer);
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
void LobbyChoice_TakeEntry(NetF2Work *w, NetF2Dialog *d) {
    w->cur.cls = w->entry[d->sel].cls;
    w->cur.area = w->entry[d->sel].area;
    w->cur.floor = w->entry[d->sel].floor;
    w->cur.unk6 = w->entry[d->sel].unk6;
    w->cur.kind = w->entry[d->sel].kind;
    memcpy(w->cur.name, w->entry[d->sel].name, 0x81);
    memcpy(w->edit.id, w->target[d->sel].id, NETF2_ID_LEN);
    memcpy(w->edit.name, w->target[d->sel].name, 0x10);
    w->yesNoCursor = 1;
    w->questionUp = 0;
    create_modal_with_choice_cursor(-0x50, &w->yesNoCursor);
    d->step++;
    d->sub = 0;
}
