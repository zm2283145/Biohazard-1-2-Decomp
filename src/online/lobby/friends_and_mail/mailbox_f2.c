/* FILE 2 ONLY | online > lobby > friends and mail > mailbox_f2.c */
/* NETWK.BIN, File 2: the received mail screen, opened from the floor menu. It lists up to 8 received mails with a
   write mail row and a user search row below them. A picked mail can have its sender blocked, be answered, or have its
   sender added to the friend list. */
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2_screens.h"

extern u8 D_005FE658[];
s32 Mailbox_StepBuildList(NetF2Work *work, NetF2Dialog *d);
s32 Mailbox_StepList();
s32 Mailbox_StepBuildMessageMenu(NetF2Work *w, NetF2Dialog *d);
s32 Mailbox_StepMessageMenu();
s32 Mailbox_StepWriteMail(u8 *w, NetF2Dialog *d);
s32 Mailbox_StepUserSearch(NetF2Work *work, NetF2Dialog *d);
s32 WriteMail_RunInDialog();
s32 Mailbox_StepBlockSender();
s32 Mailbox_StepAddSenderToFriends();
void FriendData_CopyToTemp(void);
s32 ui_alloc_render_record(void *, s32);
void Mailbox_BuildWidgets(u8 *owner, s8 kind);
extern u8 D_0062EBB0[];
extern WidgetDef *D_005EBDA0[];
extern s16 D_005EBDB0[];

/* Opens the received mail screen from the floor menu, at its first step.
   File 2 only. */
void Mailbox_Open(NetF2Work *w) {
    w->unk1 = 3;
    memset(D_005FE658, 0, 0x18);
}

#pragma push
#pragma opt_propagation off /* match: keeps the step pointer in a register */
/* Runs one frame of the received mail screen: the step it is on.
   File 2 only. */
s32 Mailbox_Run(u8 *w) {
    u8 *step = D_005FE658;
    s32 r = 0;

    switch (step[0]) {
    case 0:
        r = Mailbox_StepBuildList((NetF2Work *)w, (NetF2Dialog *)step);
        break;
    case 1:
        r = Mailbox_StepList(w, step);
        break;
    case 2:
        r = Mailbox_StepBuildMessageMenu((NetF2Work *)w, (NetF2Dialog *)step);
        break;
    case 3:
        r = Mailbox_StepMessageMenu(w, step);
        break;
    case 4:
        r = Mailbox_StepWriteMail(w, (NetF2Dialog *)step);
        break;
    case 5:
        r = Mailbox_StepUserSearch((NetF2Work *)w, (NetF2Dialog *)step);
        break;
    case 6:
        r = WriteMail_RunInDialog(w, step);
        break;
    case 7:
        r = Mailbox_StepBlockSender(w, step);
        break;
    case 8:
        r = Mailbox_StepAddSenderToFriends(w, step);
        break;
    }
    return r;
}

#pragma pop

/* Leaves the received mail screen for the floor menu.
   File 2 only. */
void Mailbox_Close(NetF2Work *work) {
    work->unk1 = 0;
    work->step = 0;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
}

/* Puts the cursor on the first mail, or on the write mail row when there is none, and builds the list.
   File 2 only. */
s32 Mailbox_StepBuildList(NetF2Work *work, NetF2Dialog *d) {
    d->state++;
    if (FIELD(work, u8, 0x9C6) != 0) {
        d->sel = 0;
    } else {
        d->sel = 8;
    }
    d->top = 0;
    FIELD(d, s16, 0xE) = 0;
    FriendData_CopyToTemp();
    Mailbox_BuildWidgets((u8 *)d, 0);
    ui_alloc_render_record(d, 0);
    return -1;
}

/* After a short wait, builds the menu for the mail picked.
   File 2 only. */
s32 Mailbox_StepBuildMessageMenu(NetF2Work *w, NetF2Dialog *d) {
    d->timer--;
    if (d->timer >= 0) {
        return -1;
    }
    d->state++;
    d->unk14 = 0;
    Mailbox_BuildWidgets((u8 *)d, 1);
    ui_alloc_render_record(d, 1);
    d->top = 1;
    spawn_menu_widgets_from_table(9, 1, &d->top, 3);
    return -1;
}

/* Keeps the cursor on a kept mail or a row below the list: up from there goes to the last mail, down past the last
   mail leaves the list.
   File 2 only. */
s32 Mailbox_ClampCursor(u8 idx, u8 cur) {
    if (idx < 8) {
        if (idx < cur) {
            s32 n = D_0062EBB0[0];

            if (n != 0) {
                if ((u8)n - 1 < idx) {
                    return (u8)n - 1;
                }
            } else {
                return 8;
            }
        } else if (cur < idx) {
            s32 n = D_0062EBB0[0];

            if (n != 0 && (u8)n - 1 < idx) {
                return 8;
            }
        }
    }
    return idx;
}

/* Runs the write mail screen; when it ends, goes back to the menu of the mail picked.
   File 2 only. */
s32 Mailbox_StepWriteMail(u8 *w, NetF2Dialog *d) {
    if (WriteMail_Step(w, 0) != 0) {
        d->state = 2;
        d->step = 0;
    }
    return -1;
}

/* Runs the user search screen; when it ends, goes back to the mail list.
   File 2 only. */
s32 Mailbox_StepUserSearch(NetF2Work *work, NetF2Dialog *d) {
    if (UserSearch_Step(work) != 0) {
        d->state = 0;
        d->step = 0;
    }
    return -1;
}

/* Builds the widgets of the received mail screen from one of its two tables.
   File 2 only. */
void Mailbox_BuildWidgets(u8 *owner, s8 kind) {
    WidgetDef *d;
    NetWidget *o;

    clear_overlay_callback_pool();
    for (d = D_005EBDA0[kind]; d->kind >= 0; d++) {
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
        o->x = D_005EBD40[d->pos].x;
        o->y = D_005EBD40[d->pos].y;
    }
    spawn_room_header_widget(0xD);
    enable_special_black_overlay_pass();
}

/* Widget callback: the cursor beside the chosen row (8 is write mail, 9 is user search), with its scrolling shine.
   File 2 only. */
void Mailbox_DrawCursor(NetWidget *w) {
    NetF2Dialog *d = w->unk10;

    if (w->step == 0) {
        w->step++;
        if (w->unk3 != 0) {
            w->flags |= 0x400;
            w->colour = 0xFF804000;
            w->fadeSpeed = 1;
        }
    }
    w->drawn = 1;
    if (d->sel == 8 || d->sel == 9) {
        w->pic = 0x7D;
        w->x = 0xD0;
    } else {
        w->pic = 0x6D;
        w->x = 0x28;
    }
    w->y = D_005EBDB0[d->sel];
    if (w->unk3 != 0) {
        *(u16 *)&w->pic += 1;
        w->unk42 = 0;
        w->unk44 = 0x40;
        w->unk46 = 0x40;
        w->fade = w->fade - w->fadeSpeed;
        w->fade &= 0x3F;
    }
}
