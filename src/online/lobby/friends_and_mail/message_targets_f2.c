/* FILE 2 ONLY | online > lobby > friends and mail > message_targets_f2.c */
/* NETWK.BIN, File 2: the message target dialogs: the name entry's result, the friend picker and its frame. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
extern u8 gNetFront[];
s32 sprintf(char *dst, const char *fmt, ...);
void *memset(void *dst, int c, u32 n);
#include "netwk_f2.h"
#include "netwk_f2_mail.h"
void List_BuildSearchRows(NetF2Dialog *, s32);

typedef struct { u8 unk0[NETF2_ID_LEN]; u8 on; u8 unk9; s16 frames; } F2Timer;

extern NetF2Friend tmp_friend_data[];
extern F2Timer f2_D_006AE420[];
extern NetF2Target D_006AE3E0;

s32 Recipient_Pick(NetF2Work *, NetF2Target *);
void clear_overlay_callback_pool(void);
void List_BuildOwnedRows(NetF2Dialog *, s32);
void ui_alloc_render_record(NetF2Dialog *, s32);
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
void *strncpy(void *dst, const void *src, u32 n);
void *memset(void *, int, unsigned int);
void FriendCheck_SetNext(void *, s32);
void FriendCheck_Run(void);
void Menu_MoveListCursor(s16 *, s16 *, u8, s32, s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
void request_modal_close_by_id_or_all_marker(s32);
void create_predefined_modal_text_callback(s32);
extern u8 gNetUsbKey[], gNetUsbMods[];

s16 f2_D_005EBE00[2][20] = {
    { 72, 104, 136, 168, 200, 232, 264, 296, 336, 376, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 71, 103, 135, 167, 199, 231, 263, 295, 335, 375, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

s16 f2_D_005EBF00[64] = {
    64, 96, 128, 192, 352, 0, 0, 0, 132, 0, 256, 0,
    -8880, 92, 133, 0, 0, 0, 0, 0, 256, 1, 0, 0,
    0, 0, 256, 2, 0, 0, 0, 0, 256, 3, 0, 0,
    0, 0, 109, 0, 0, 0, 4032, 93, 109, 0, 256, 0,
    4032, 93, 255, 0, 0, 0, 4304, 93, -1, 0, 0, 0,
    0, 0, 0, 0,
};

char D_005FD0F0[16] = {
    37, 50, 100, 0, 0, 0, 0, 0, 37, 52, 100, 0, 0, 0, 0, 0,
};

char f2_D_005FD100[16] = {
    -111, -105, 32, 32, -112, 77, 0, 0, -116, -97, 32, 32, -115, -11, 0, 0,
};

char D_005FD110[16] = "\201yID:%s HN:%s\201z";

char D_005FD120[16] = "\201yID:%s\201z";

s16 gMailListColumnX[2][3] = {
    { 153, 257, 57 },
    { 152, 256, 56 },
};

/* Steps the friend picker of the message screen. While a friend's place is being asked for, only that is stepped;
   otherwise the first shown row whose answer has run out starts one. Confirm takes the chosen friend as the target,
   cancel leaves (returns 1), and another button goes to the dialog's part 3 (not traced).
   File 2 only. */
s32 MsgTarget_StepFriendPicker(NetF2Work *w, NetF2Dialog *d) {
    s32 i;
    s32 m;
    s32 n;

    if (w->unk44F == 0) {
        n = d->count;
        m = n;
        if (m > 7) {
            m = 7;
        }
        for (i = 0; i < m; i++) {
            if (f2_D_006AE420[d->top + i].frames <= 0) {
                FriendCheck_SetNext(F2_WEST(&tmp_friend_data[d->top + i], (void *)tmp_friend_data[d->top + i].name), (s8)(d->top + i));
                return 0;
            }
        }
    } else {
        FriendCheck_Run();
        return 0;
    }
    if (n != 0) {
        Menu_MoveListCursor(&d->top, &d->sel, n, 7, 0);
    }
    if (d->count != 0 && input_pressed(PAD_OK) != 0) {
        d->state++;
        d->step = 0;
        request_bank12_sound_by_event(1);
        strncpy(w->edit.id, tmp_friend_data[d->top + d->sel].id, NETF2_ID_LEN);
        strncpy(w->edit.name, tmp_friend_data[d->top + d->sel].name, 0x10);
    } else if (input_pressed(PAD_BACK) != 0) {
        request_bank12_sound_by_event(2);
        return 1;
    } else if (d->count != 0 && input_pressed(F2_WEST(0x200, 0x20)) != 0) {
        d->state = 3;
        d->step = 0;
        d->sub = 0;
        request_bank12_sound_by_event(1);
    }
    return -1;
}

/* Takes the name entry's result: updates the friend names of the targets, or fills the chosen one.
   File 2 only. */
s32 func_005CF030(NetF2Work *w, NetF2Dialog *d) {
    s32 i;
    s32 found;

    if (Recipient_Pick(w, &D_006AE3E0) != 0) {
        clear_overlay_callback_pool();
        List_BuildOwnedRows(d, 0);
        ui_alloc_render_record(d, 2);
        d->state = 1;
        d->step = 0;
        d->sub = 0;
        for (i = 0, found = 0; i < 3; i++) {
            if (strcmp(D_006AE3E0.id, w->target[i].id) == 0) {
                if (strcmp(D_006AE3E0.name, w->target[i].name) != 0) {
                    strcpy(w->target[i].name, D_006AE3E0.name);
                }
                found = 1;
            }
        }
        if (D_006AE3E0.id[0] == 0) {
            memset(w->target[d->sel].id, 0, 8);
            memset(w->target[d->sel].name, 0, 0x14);
        }
        if (found == 0) {
            strcpy(w->target[d->sel].id, D_006AE3E0.id);
            strcpy(w->target[d->sel].name, D_006AE3E0.name);
        }
    }
    return 0;
}

/* Widget task: places the frame on the chosen line of the dialog; the fourth line has a different, faint frame.
   File 2 only. */
void MsgDialog_DrawLineFrame(NetWidget *w) {
    NetF2Dialog *d = w->unk10;

    if (w->step == 0) {
        w->step++;
        if (w->unk3 != 0 && d->sel != 3) {
            w->flags |= 0x400;
            w->colour = 0xFF804000;
            w->fadeSpeed = 1;
        }
    }
    w->drawn = 1;
    w->x = 0x28;
    switch (d->sel) {
    case 0:
    case 1:
    case 2:
        w->pic = 0x101;
        break;
    case 3:
        w->pic = 0x103;
        break;
    case 4:
        w->x = 0x100;
        w->pic = 0x7B;
        break;
    }
    w->y = f2_D_005EBF00[d->sel];
    if (w->unk3 != 0) {
        if (d->sel != 3) {
            w->pic = (u16)w->pic + 1;
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
            w->colour = 0xFF804000;
        } else {
            w->colour = 0x32003CFF;
            w->pic = 0x89;
        }
    }
}

/* Takes the name entry's result for the user search's ids, as func_005CF030 does for the message screen.
   File 2 only. */
s32 func_005D0380(NetF2Work *w, NetF2Dialog *d) {
    s32 i;
    s32 found;

    if (Recipient_Pick(w, &D_006AE3E0) != 0) {
        d->state = 1;
        d->step = 0;
        d->sub = 0;
        clear_overlay_callback_pool();
        List_BuildSearchRows(d, 0);
        ui_alloc_render_record(d, 3);
        ui_alloc_render_record(d, 4);
        for (i = 0, found = 0; i < 3; i++) {
            if (strcmp(D_006AE3E0.id, w->target[i].id) == 0) {
                if (strcmp(D_006AE3E0.name, w->target[i].name) != 0) {
                    strcpy(w->target[i].name, D_006AE3E0.name);
                }
                found = 1;
            }
        }
        if (D_006AE3E0.id[0] == 0) {
            memset(w->target[d->sel].id, 0, 8);
            memset(w->target[d->sel].name, 0, 0x14);
        }
        if (found == 0) {
            strcpy(w->target[d->sel].id, D_006AE3E0.id);
            strcpy(w->target[d->sel].name, D_006AE3E0.name);
        }
    }
    return 0;
}

/* Steps the yes or no question about the picked target's lobby, by pad or USB keyboard; yes waits 8 frames and
   shows its message.
   File 2 only. */
void name_entry_kbd_menu3(NetF2Work *w, NetF2Dialog *d) {
    switch (d->sub) {
    case 0:
        if (input_pressed(0x40004) != 0 || gNetUsbKey[0] == 0x50 || (gNetUsbKey[0] == 0x2B && (gNetUsbMods[0] & 0x22))) {
            if (w->yesNoCursor != 0) {
                request_bank12_sound_by_event(0);
            }
            w->yesNoCursor = 0;
        } else if (input_pressed(0x80008) != 0 || gNetUsbKey[0] == 0x4F || gNetUsbKey[0] == 0x2B) {
            if (w->yesNoCursor == 0) {
                request_bank12_sound_by_event(0);
            }
            w->yesNoCursor = 1;
        } else if (input_confirm_pressed() != 0) {
            if (w->yesNoCursor == 0) {
                d->sub++;
                w->questionUp = 1;
                d->timer = 8;
                request_bank12_sound_by_event(1);
                request_modal_close_by_id_or_all_marker(0x4C);
                w->unk45A = 0;
            } else {
                d->state = 1;
                d->step = 0;
                d->sub = 0;
                request_bank12_sound_by_event(2);
                request_modal_close_by_id_or_all_marker(0x4C);
            }
        } else if (input_cancel_pressed() != 0) {
            if (w->yesNoCursor == 0) {
                request_bank12_sound_by_event(2);
            }
            w->yesNoCursor = 1;
        }
        break;
    case 1:
        d->timer--;
        if (d->timer <= 0) {
            d->step++;
            d->sub = 0;
            d->timer = 0x2E;
            create_predefined_modal_text_callback(0x34);
        }
        break;
    }
}

#include "netwk_widget.h"
extern u8 gNetFront[];
s32 sprintf(char *dst, const char *fmt, ...);
void *memset(void *dst, int c, u32 n);
void draw_tagged_text_default_font(u8 *text, f32 x, f32 y, f32 z);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
u32 strlen(const char *);
void ui_draw_set_size(s32);
void ui_draw_set_color(s16);
extern char **D_005DCDC4[], **D_005DCDE8[], **D_005DCDEC[], **D_005DCE98[];
extern DrawItem *D_005DC254[];
extern s16 D_005EBDD8[3][2];
extern s16 gMailListColumnX[2][3];
extern s16 f2_D_005EBE00[2][20];
extern char D_005FD0F0[], D_005FD0F8[], D_005FD108[], f2_D_005FD100[], D_005FD110[], D_005FD120[];

#pragma push
#pragma optimization_level 4
/* Widget task of the mail screens' texts, by the widget's number: 0 the received list (number, sender's id and name,
   the unread count and the two rows below), 1 the mail being read, 2 the mail being written (its targets, its body
   and the send row), 3 its targets and the next row, 4 each target's lobby.
   File 2 only.
   match: built at optimisation level 4, as the original keeps a target's address (w + k * 29) from the id test for
   the whole body and across the calls; at level 3 the body works it out again. The targets' lobby loop starts
   `k = 0, line = 0` (level 4 copies the second zero in that order).
   File 2 only. */
void func_005CDE80(NetWidget *o) {
    char buf[128];
    s32 k;
    NetF2Work *w = (NetF2Work *)gNetFront;
    NetF2Dialog *d = o->unk10;
    s16 *y;
    s16 *x;
    s32 on;
    s32 n;
    s32 len;
    DrawItem *e;
    s32 i;
    s32 line;

    switch (o->unk3) {
    case 0:
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        if (w->mailCount == 0) {
            draw_lobby_text(0xDD, 0xA7, 0, *D_005DCDC4[0]);
        } else {
            for (k = 0; k < w->mailCount; k++) {
                if (d->sel == k) {
                    on = 1;
                    ui_draw_set_size(0x12);
                    ui_draw_set_color(0xF);
                } else {
                    on = 0;
                    ui_draw_set_size(0x10);
                    ui_draw_set_color(0);
                }
                sprintf(buf, D_005FD0F0, k + 1);
                y = &f2_D_005EBE00[on][k];
                x = gMailListColumnX[on];
                draw_lobby_text(x[2], *y, 0, buf);
                ui_draw_set_size(0x14);
                ui_draw_set_color(0x15);
                draw_lobby_text(x[0], *y, 0, *D_005DCDE8[0]);
                ui_draw_set_color(0x10);
                draw_lobby_text(x[0] + 0x28, *y, 0, w->line[k].id);
                ui_draw_set_color(0x15);
                draw_lobby_text(gMailListColumnX[on][1], *y, 0, *D_005DCDEC[0]);
                ui_draw_set_color(0xD);
                draw_lobby_text(gMailListColumnX[on][1] + 0x28, *y, 0, w->line[k].name);
            }
        }
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        draw_lobby_text(0x1C8, 0x17, 2, *D_005DCE98[0]);
        for (k = 0, n = 0; k < w->mailCount; k++) {
            if (w->line[k].unread != 0) {
                n++;
            }
        }
        sprintf(buf, D_005FD0F8, n);
        draw_lobby_text(0x1FE, 0x17, 2, buf);
        e = D_005DC254[0];
        for (i = 0; i < 2; i++) {
            if (d->sel == i + 8) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            len = strlen(e->ptr);
            draw_lobby_text(0x140 - (s32)((u32)len / 2 * 18) / 2, f2_D_005EBE00[0][i + 8], 0, e->ptr);
            e++;
        }
        break;
    case 1:
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
        draw_lobby_text(D_005EBDD8[0][0], D_005EBDD8[0][1], 0, *D_005DCDE8[0]);
        ui_draw_set_color(0x10);
        draw_lobby_text(D_005EBDD8[0][0] + 0x28, D_005EBDD8[0][1], 0, w->edit.id);
        ui_draw_set_color(0x15);
        draw_lobby_text(D_005EBDD8[1][0], D_005EBDD8[1][1], 0, *D_005DCDEC[0]);
        ui_draw_set_color(0xD);
        draw_lobby_text(D_005EBDD8[1][0] + 0x28, D_005EBDD8[1][1], 0, w->edit.name);
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        len = strlen(w->edit.text);
        for (i = 0; i < 4; i++) {
            memset(buf, 0, sizeof(buf));
            if (len <= 0) {
                break;
            }
            if (len < 0x30) {
                strncpy(buf, &w->edit.text[i * 0x30], len);
            } else {
                strncpy(buf, &w->edit.text[i * 0x30], 0x30);
            }
            len -= 0x30;
            draw_lobby_text(D_005EBDD8[2][0], D_005EBDD8[2][1] + 22.0f * i, 0, buf);
        }
        break;
    case 2:
    case 3:
        for (k = 0; k < 3; k++) {
            if (w->target[k].id[0] != 0) {
                ui_draw_set_size(0x14);
                ui_draw_set_color(0x15);
                draw_lobby_text(D_005EBDD8[0][0], D_005EBDD8[0][1] + k * 0x20, 0, *D_005DCDE8[0]);
                ui_draw_set_color(0x10);
                draw_lobby_text(D_005EBDD8[0][0] + 0x28, D_005EBDD8[0][1] + k * 0x20, 0, w->target[k].id);
                ui_draw_set_color(0x15);
                draw_lobby_text(D_005EBDD8[1][0], D_005EBDD8[1][1] + k * 0x20, 0, *D_005DCDEC[0]);
                ui_draw_set_color(0xD);
                strlen(w->target[k].name);
                draw_lobby_text(D_005EBDD8[1][0] + 0x28, D_005EBDD8[1][1] + k * 0x20, 0, w->target[k].name);
            }
        }
        if (o->unk3 == 2) {
            ui_draw_set_size(0x14);
            ui_draw_set_color(0);
            len = strlen(w->unkF6C);
            for (i = 0; i < 4; i++) {
                memset(buf, 0, sizeof(buf));
                if (len <= 0) {
                    break;
                }
                if (len < 0x30) {
                    strncpy(buf, &w->unkF6C[i * 0x30], len);
                } else {
                    strncpy(buf, &w->unkF6C[i * 0x30], 0x30);
                }
                len -= 0x30;
                draw_lobby_text(D_005EBDD8[2][0], D_005EBDD8[2][1] + 22.0f * i, 0, buf);
            }
            sprintf(buf, f2_D_005FD100);
            if (d->sel == 4) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
        } else {
            sprintf(buf, D_005FD108);
            if (d->sel == 3) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
        }
        ui_draw_set_size(0x12);
        draw_lobby_text(0x124, 0x168, 0, buf);
        break;
    case 4:
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        for (k = 0, line = 0; k < 3; k++) {
            if (w->entry[k].name[0] != 0) {
                ui_draw_set_size(0x12);
                if (w->target[k].name[0] != 0) {
                    sprintf(buf, D_005FD110, w->target[k].id, w->target[k].name);
                } else {
                    sprintf(buf, D_005FD120, w->target[k].id, w->target[k].name);
                }
                draw_lobby_text(D_005EBDD8[2][0], D_005EBDD8[2][1] + 22.0f * line, 0, buf);
                draw_tagged_text_default_font((u8 *)w->entry[k].name, D_005EBDD8[2][0],
                                              D_005EBDD8[2][1] + 22.0f * (line + 1), 0.0f);
                line += 2;
            }
        }
        break;
    }
}
#pragma pop

#undef D_005DBC18
typedef struct {
    s8 kind;
    s8 pad1;
    s8 style;
    s8 pad3;
    s16 x;
    s16 y;
    char *text;
} LobbyModalLineF2;
LobbyModalLineF2 D_005DBC18[1] = {
    { 1, 24, 0, 2, 310, 76, "" },
};

#undef f2_D_005EBDE0
u32 f2_D_005EBDE0[2] = {
    0x00C80046U, 0x00000000U,
};
