/* FILE 2 ONLY | online > lobby > friends and mail > write_mail_f2.c */
/* NETWK.BIN, File 2: writing a mail. Its menu has three recipients, the text and send. A recipient is picked from the
   friend list or typed by id; the text is typed on the software keyboard; sending adds a sent or failed line. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_mail.h"
extern NetF2Work gNetFront;
s32 spawn_menu_widgets_from_table(s32, s32, void *, s8);

s32 WriteMail_Step(u8 *w, s32 unk);
extern u8 D_005FE670[];
s32 WriteMail_StepSetup(s32 unused, u8 *step);
s32 WriteMail_StepMenu(NetF2Work *w, NetF2Dialog *d);
s32 WriteMail_StepConfirmSend(u8 *w, u8 *step);
s32 WriteMail_TypeText(NetF2Work *w, NetF2Dialog *d);
s32 func_005CF030(u8 *w, u8 *step);
s32 WriteMail_StepConfirmRemoveRecipient(u8 *w, u8 *step);
extern char D_006AE3E1[], D_006AE3E9[];
s32 cursor_nav_byte(void *, s32, s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void SoftKeyboard_pos_set(f32, s32);
void SoftKeyboard_set();
extern s32 gNetPad[], gNetPadPressed[], gNetPadRepeat[];
extern u8 D_0062E673[];
s32 SoftKeyboard_move(char *, s32, s32);
void SoftKeyboard_exit(void);
extern char f2_D_005FD1E0[], D_005FD1F8[], D_005FD208[];
extern char **D_005DCDC8[], **D_005DCEDC[];
char *strcat(char *, const char *);
int sprintf(char *, const char *, ...);
void Message_StripTags(char *, char *);
void clear_overlay_callback_pool(void);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);
NetWidget *allocate_first_free_overlay_callback(void);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
extern char **D_005DCEE4[], **D_005DCEE8[];
extern u8 f2_D_005FE6A0[];
extern u8 D_006AE3E0[];
s32 FriendList_StepQuestion(NetF2Work *w, NetF2Dialog *d, NetF2Target *to);
s32 Recipient_PickFriend(NetF2Work *w, NetF2Dialog *d, NetF2Target *to);
s32 Recipient_TypeId(NetF2Work *w, NetF2Dialog *d, NetF2Target *to);
s32 Recipient_StepOpenFriendList();
s32 FriendPicker_Step();
void FriendCheck_Reset(void);
s32 FriendRows_Build(void *, s32);
s32 MsgTarget_StepNameEntry();

NetMenuPos D_005EBEF0[4] = {
    { 0, 0 },
    { 40, 64 },
    { 40, 96 },
    { 40, 128 },
};

char f2_D_005FD1E0[24] = "\201yID:%s HN:%s\201z<BR>";

char D_005FD1F8[] = "\201yID:%s\201z<BR>";

char D_005FD208[] = "<BR><BR>";

/* Runs write mail inside another screen's dialog; when it ends, that dialog goes back to its first state.
   File 2 only. */
s32 WriteMail_RunInDialog(NetF2Work *w, NetF2Dialog *d) {
    if (WriteMail_Step((u8 *)w, 0) != 0) {
        d->state = 0;
        d->step = 0;
    }
    return -1;
}

/* Puts write mail back to its first step.
   File 2 only. */
void WriteMail_Open(void) {
    memset(D_005FE670, 0, 0x18);
}

#pragma push
#pragma opt_propagation off /* match: keeps the step pointer in a register */
/* Runs one frame of the write mail screen: its menu, a recipient, the text, sending.
   File 2 only. */
s32 WriteMail_Step(u8 *w, s32 unk) {
    u8 *step = D_005FE670;
    s32 r = 0;

    switch (step[0]) {
    case 0:
        r = WriteMail_StepSetup((s32)w, (u8 *)step);
        break;
    case 1:
        r = WriteMail_StepMenu((NetF2Work *)w, (NetF2Dialog *)step);
        break;
    case 2:
        r = WriteMail_StepConfirmSend(w, step);
        break;
    case 3:
        r = WriteMail_TypeText((NetF2Work *)w, (NetF2Dialog *)step);
        break;
    case 4:
        r = func_005CF030(w, step);
        break;
    case 5:
        r = WriteMail_StepConfirmRemoveRecipient(w, step);
        break;
    }
    return r;
}

#pragma pop

/* The write mail menu: rows 0 to 2 are the recipients, 3 the text, 4 send (refused with no recipient); cancel
   leaves, the 0x200 button opens more on a filled recipient.
   File 2 only. */
s32 WriteMail_StepMenu(NetF2Work *w, NetF2Dialog *d) {
    if (cursor_nav_byte(&d->sel, 4, 2) == 0) {
        if (input_pressed(PAD_OK) != 0) {
            switch (d->sel) {
            case 0:
            case 1:
            case 2:
                d->state = 4;
                d->step = 0;
                MsgTarget_Reset(w);
                request_bank12_sound_by_event(1);
                strcpy(D_006AE3E1, w->target[d->sel].id);
                strcpy(D_006AE3E9, w->target[d->sel].name);
                break;
            case 3:
                d->state = 3;
                request_bank12_sound_by_event(1);
                break;
            case 4:
                if (MsgTarget_AnySet(w) == 0) {
                    request_bank12_sound_by_event(5);
                } else {
                    d->state++;
                    d->step = 0;
                    request_bank12_sound_by_event(1);
                }
                break;
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            return 1;
        } else if (input_pressed(PAD_THIRD) != 0) {
            switch (d->sel) {
            case 0:
            case 1:
            case 2:
                if (NETF2_TARGET_KEY(w->target[d->sel])[0] != 0) {
                    d->state = 5;
                    d->step = 0;
                    request_bank12_sound_by_event(1);
                }
                break;
            }
        }
    }
    return 0;
}

/* Types the mail's text on the software keyboard.
   File 2 only. */
s32 WriteMail_TypeText(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        SoftKeyboard_pos_set(76.0f, 0x118);
        SoftKeyboard_set(0, 0, 0x60, w->unkF6C);
        d->step++;
        break;
    case 1:
#ifdef VERSION_F2_PAL
        switch ((s8)SoftKeyboard_move(w->unkF6C, *(volatile s32 *)&gNetPad[0], gNetPadPressed[0] | gNetPadRepeat[0])) {
#else
        switch ((s8)SoftKeyboard_move(w->unkF6C, gNetPad[0], gNetPadPressed[0] | gNetPadRepeat[0])) {
#endif
        case 0:
            break;
        case 1:
        case -1:
            d->state = 1;
            d->step = 0;
            d->sub = 0;
            D_0062E673[0] = 1;
            SoftKeyboard_exit();
            request_bank12_sound_by_event(1);
            break;
        }
        break;
    }
    return 0;
}

/* Takes the server's answer to sending the mail: adds a sent or a failed line to the result message.
   File 2 only. */
void WriteMail_TakeSendAnswer(NetResult res) {
    char line[0x80];
    char msg[0x80];
    char text[0x80];
    s32 n;

    if ((s8)gNetFront.unk0 != 6 && gNetFront.request == 0x1D) {
        gNetFront.request = 0;
        if (res.val == 0) {
            n = gNetFront.unk13F0;
            if (gNetFront.target[n].name[0] != 0) {
                sprintf(line, f2_D_005FD1E0, gNetFront.target[n].id,
                        gNetFront.target[n].name);
            } else {
                sprintf(line, D_005FD1F8, gNetFront.target[n].id, *D_005DCDC8[0]);
            }
            gNetFront.unk1044 = 2;
            strcat(line, *D_005DCEDC[0]);
        } else {
            n = gNetFront.unk13F0;
            if (gNetFront.target[n].name[0] != 0) {
                sprintf(line, f2_D_005FD1E0, gNetFront.target[n].id,
                        gNetFront.target[n].name, *D_005DCDC8[0]);
            } else {
                sprintf(line, D_005FD1F8, gNetFront.target[n].id, *D_005DCDC8[0]);
            }
            gNetFront.unk1044 = 1;
            cnLBS_Get_ServerMessage(msg);
            memset(text, 0, 0x40);
            Message_StripTags(msg, text);
            strcat(line, text);
        }
        strcat(line, D_005FD208);
        strcat(gNetFront.message, line);
    }
}

/* Builds the widgets of the write mail screen from one of its two tables.
   File 2 only. */
void List_BuildOwnedRows(u8 *owner, s8 kind) {
    WidgetDef *d;
    NetWidget *o;

    clear_overlay_callback_pool();
    for (d = D_0024AB08[kind]; d->kind >= 0; d++) {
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
        o->x = D_005EBEF0[d->pos].x;
        o->y = D_005EBEF0[d->pos].y;
    }
    spawn_room_header_widget(0xD);
    enable_special_black_overlay_pass();
}

/* Widget callback: the two button hints at the bottom of the write mail screen.
   File 2 only. */
void Footer_DrawMessages(NetWidget *w) {
    switch (w->step) {
    case 0:
        w->x = 0x128;
        w->y = 0x195;
        w->drawn = 1;
        w->unk34 = -0x1A;
    case 1:
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        draw_lobby_text(0x3E, 0x198, 2, *D_005DCEE4[0]);
        draw_lobby_text(0x140, 0x198, 2, *D_005DCEE8[0]);
        break;
    }
}

/* 1 when any of the three message targets has an id.
   File 2 only. */
s32 MsgTarget_AnySet(NetF2Work *w) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (NETF2_TARGET_KEY(w->target[i])[0] != 0) {
            found = 1;
        }
    }
    return found;
}

/* Puts the choice of a message target (Recipient_Pick) back to its first part and clears the target.
   File 2 only. */
void MsgTarget_Reset(void) {
    memset(f2_D_005FE6A0, 0, 0x18);
    memset(D_006AE3E0, 0, sizeof(NetF2Target));
}

#pragma push
#pragma opt_propagation off /* match: keeps the step pointer in a register */
/* Fills one recipient id: asks from the friend list or typed, then runs that way.
   File 2 only. */
s32 Recipient_Pick(NetF2Work *w, NetF2Target *to) {
    NetF2Dialog *d = (NetF2Dialog *)f2_D_005FE6A0;
    s32 r = 0;

    switch (d->state) {
    case 0:
        r = FriendList_StepQuestion(w, d, to);
        break;
    case 1:
        r = Recipient_PickFriend(w, d, to);
        break;
    case 2:
        r = Recipient_TypeId(w, d, to);
        break;
    }
    return r;
}

#pragma pop

/* Picks the recipient from the friend list: opens the list, then runs the picker. */
/* @bug: r is not set when the step is neither 0 nor 1.
   File 2 only. */
s32 Recipient_PickFriend(NetF2Work *w, NetF2Dialog *d, NetF2Target *to) {
    s32 r;

    switch (d->step) {
    case 0:
        r = Recipient_StepOpenFriendList(w, d, to);
        break;
    case 1:
        r = FriendPicker_Step(w, d, to);
        break;
    }
    return r != 0;
}

/* Builds the friend list rows and widgets for picking.
   File 2 only. */
s32 Recipient_StepOpenFriendList(NetF2Work *work, NetF2Dialog *d) {
    clear_overlay_callback_pool();
    FriendRows_Build(d, 1);
    d->step++;
    d->sel = 0;
    d->top = 0;
    spawn_menu_widgets_from_table(0x23, 0, d, d->count);
    FriendCheck_Reset();
    return 0;
}

/* Types the recipient's id: opens the software keyboard, then follows it.
   File 2 only. */
s32 Recipient_TypeId(NetF2Work *w, NetF2Dialog *d, NetF2Target *to) {
    switch (d->step) {
    case 0:
        return MsgTarget_OpenKeyboard(w, d, to);
    case 1:
        return MsgTarget_StepNameEntry(w, d, to);
    }
    return 0;
}

/* Opens the software keyboard on a message target's id and goes on a step.
   File 2 only. */
s32 MsgTarget_OpenKeyboard(NetF2Work *w, NetF2Dialog *d, NetF2Target *to) {
    d->step++;
    d->sub = 0;
    SoftKeyboard_pos_set(76.0f, 0x118);
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    SoftKeyboard_set(1, 0, 0xF, to->name);
#else
    SoftKeyboard_set(1, 6, 6, to->id);
#endif
    return 0;
}

/* Takes the friend picked from the list as the recipient.
   File 2 only. */
s32 MsgTarget_TakeFriend(NetF2Work *work, NetF2Dialog *dlg) {
    work->unk443 = 1;
#if defined(NETFRONT_REGIONAL)
    /* the US and PAL discs have no mail: always the player search */
    dlg->state = 5;
    dlg->step = 0;
    UserSearch_Open();
    strncpy(work->target[0].id, work->edit.id, NETF2_ID_LEN);
    strncpy(work->target[0].name, work->edit.name, 0x10);
#else
    if (*(s16 *)dlg->unkE == 0) {
        dlg->state = 6;
        dlg->step = 0;
        WriteMail_Open();
        strncpy(work->target[0].id, work->edit.id, 8);
        strncpy(work->target[0].name, work->edit.name, 0x10);
    } else {
        dlg->state = 5;
        dlg->step = 0;
        UserSearch_Open();
        strncpy(work->target[0].id, work->edit.id, 8);
        strncpy(work->target[0].name, work->edit.name, 0x10);
    }
#endif
    memset(&work->target[1], 0, sizeof(NetF2Target));
    memset(&work->target[2], 0, sizeof(NetF2Target));
    return -1;
}

/* The same as WriteMail_RunInDialog, for a second caller.
   File 2 only. */
s32 WriteMail_RunThenRestart(u8 *w, NetF2Dialog *d) {
    if (WriteMail_Step(w, 0) != 0) {
        d->state = 0;
        d->step = 0;
    }
    return -1;
}

/* First step of write mail: clears the widgets and builds the screen's rows.
   File 2 only. */
s32 WriteMail_StepSetup(s32 unused, u8 *step) {
    *step += 1;
    clear_overlay_callback_pool();
    List_BuildOwnedRows(step, 0);
    ui_alloc_render_record((s32)step, 2);
    return 0;
}
