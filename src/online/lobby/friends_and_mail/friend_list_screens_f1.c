/* FILE 1 ONLY | online > lobby > friends and mail > friend_list_screens_f1.c */
/* NETWK.BIN, File 1: the friend list's saved friends page and the message list's widgets. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "netwk_ext_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "friend_list_screens_f1_decls.h"

char **D_005DE230[4] = {
    (char **)0x23b490,
    (char **)0x23b494,
    (char **)0x23b498,
    (char **)0x23b49c,
};

char **D_005DE240[4] = {
    (char **)0x23b4a0,
    (char **)0x23b4a4,
    (char **)0x23b4a8,
    (char **)0x23b4ac,
};

s16 D_005E9760[8] = {
    120, 152, 184, 216, 248, 280, 312, 344,
};

s16 D_005E9770[3][2] = {
    {136, 88},
    {336, 88},
    {70, 136},
};

s16 D_005E9780[3][2] = {
    {136, 88},
    {336, 88},
    {70, 136},
};

s16 D_005E9790[2][8] = {
    {128, 160, 192, 224, 256, 288, 320, 352},
    {127, 159, 191, 223, 255, 287, 319, 351},
};

s16 D_005E9C00[4][2] = {
    {48, 68},
    {248, 68},
    {70, 136},
    {60, 108},
};

s16 D_005E9C20[8] = {
    120, 152, 184, 216, 248, 280, 312, 360,
};

char D_005FA340[16] = "%2d";

extern u8 D_005F12C8[];
extern u8 D_005F12D0[];
extern u8 D_005F12D8[];
extern u8 D_005F12E0[];
extern u8 D_005F12E8[];
extern u8 D_005F12F0[];
extern u8 D_005F1300[];
extern u8 D_005F1310[];
extern u8 D_005F1318[];
extern u8 D_00640035[];
extern u8 D_00640070[];
extern u8 D_00640098[];
extern u8 D_006400D8[];
extern u8 D_00640100[];
extern u8 D_006401D8[];

u32 D_005DDC50[12] = {
    0x00001000U, 0x00440030U, (u32)D_005F12C8, 0x00001000U, 0x004400F8U, (u32)D_005F12D0, 0x00001001U, 0x006C0030U,
    (u32)D_005F12D8, 0x00001402U, 0x00460064U, (u32)D_005F12E0,
};

u32 D_005DDC80[4] = {
    0x00001402U, 0x00880046U, (u32)D_005F12E0, 0x00000000U,
};

u32 D_005DDC90[12] = {
    0x00151000U, (u32)D_00640035, (u32)D_005F12E8, 0x00151000U, (u32)D_00640070, (u32)D_005F12C8, 0x00151000U,
    (u32)D_006400D8, (u32)D_005F12D0, 0x00151001U, (u32)D_006401D8, (u32)D_005F12F0,
};

u32 D_005DDCC0[8] = {
    0x00001002U, 0x004001C8U, (u32)D_005F1300, 0x00001002U, 0x004001C8U, (u32)D_005F1310, 0x00000000U, 0x00000000U,
};

u32 D_005DDCE0[14] = {
    0x00001000U, (u32)D_00640098, (u32)D_005F1318, 0x00001001U, (u32)D_00640100, (u32)D_005F12D0, 0x00001001U,
    0x006C003CU, (u32)D_005F12D8, 0x00000000U, 0x00000000U, 0x00000000U, (u32)D_005DDC50, (u32)D_005DDC90,
};

u8 D_005F1310[16] = {
    0x90, 0x6C, 0, 0, 0, 0, 0, 0, 0x49, 0x44, 0x2E, 0, 0, 0, 0, 0,
};

/* Makes the widget that draws the message list (MailList_DrawTexts) for a channel.
   File 1 JP/US only.
   File 1 only. */
void alloc_message_browser_text_cb(s32 chan) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 0;
        t[3] = chan;
        *(void (**)(NetWidget *))(t + 0xC) = MailList_DrawTexts;
    }
}

/* Draws the message list's display list.
   File 1 JP/US only.
   File 1 only. */
void draw_message_browser_resource(void) {
    draw_text_items(D_005DDD1C[0]);
}

/* The mail list's texts, by the widget's kind: 0 the list (each mail's sender id and name, the chosen one larger and
   lit; "no mail" when empty) with the count of unread mails; 1 the mail being read and 2 the mail being written
   (sender id and name, then the body in four lines of 48 columns).
   File 1 JP/US only.
   File 1 only. */
void MailList_DrawTexts(NetWidget *o) {
    char buf[128];
    char wide[32];
#ifdef VERSION_F1_US    /* match: US File 1 keeps these two in each other's registers */
    s32 k;
    NetLobbySel *sel = gLobbySelection;
#else
    NetLobbySel *sel = gLobbySelection;
    s32 k;
#endif
    NetMailView *w = (NetMailView *)gNetFront;
    NetMailView *m;
    s16 *y;
    s16 *x;
    s32 on;
    s32 c;
    s32 n;
    s32 i;

    switch (o->unk3) {
    case 0:
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        if (w->count == 0) {
            draw_lobby_text(F1_US(0xDD, 0x113), 0xE0, 0, D_005DE224[0][0]);
        } else {
            for (k = 0; k < w->count; k++) {
                if (sel->unk6 == k) {
                    on = 1;
                    ui_draw_set_size(0x12);
                    ui_draw_set_color(0xF);
                } else {
                    on = 0;
                    ui_draw_set_size(0x10);
                    ui_draw_set_color(0);
                }
                /* match: the view moved on by k lines (indexing line[k] adds the array's offset too early) */
                m = (NetMailView *)((u8 *)w + k * sizeof(NetMailLine));
                y = &D_005E9790[on][k];
                x = D_0023B7D8[on];
                draw_lobby_text(x[0], *y, 0, m->line[0].id);
                draw_lobby_text(x[1], *y, 0, m->line[0].name);
            }
        }
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        draw_lobby_text(0x1C8, 0x40, 0, D_005DE2F8[0][0]);
        c = w->count;
        for (i = 0, n = 0; i < c; i++) {
            if (w->line[i].unread != 0) {
                n++;
            }
        }
        sprintf(buf, D_005FA340, n);
        draw_lobby_text(0x1FE, 0x40, 0, buf);
        draw_text_items(D_005DDD18[0]);
        break;
    case 1:
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
        draw_lobby_text(D_005E9770[0][0], D_005E9770[0][1], 0, D_005DE230[0][0]);
        ui_draw_set_color(0xD);
        Text_WidenToDoubleByte(w->open.id, wide);
        draw_lobby_text(D_005E9770[0][0] + 0x3C, D_005E9770[0][1], 0, wide);
        ui_draw_set_color(0x15);
        draw_lobby_text(D_005E9770[1][0], D_005E9770[1][1], 0, D_005DE238[0][0]);
        ui_draw_set_color(0xD);
        draw_lobby_text(D_005E9770[1][0] + 0x3C, D_005E9770[1][1], 0, w->open.name);
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        n = strlen(w->open.text);
        for (i = 0; i < 4; i++) {
            memset(buf, 0, sizeof(buf));
            if (n <= 0) {
                break;
            }
            if (n < 0x30) {
                strncpy(buf, &w->open.text[i * 0x30], n);
            } else {
                strncpy(buf, &w->open.text[i * 0x30], 0x30);
            }
            n -= 0x30;
            draw_lobby_text(D_005E9770[2][0], D_005E9770[2][1] + 22.0f * i, 0, buf);
        }
        break;
    case 2:
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
        draw_lobby_text(D_005E9780[0][0], D_005E9780[0][1], 0, D_005DE230[0][0]);
        ui_draw_set_color(0xD);
        Text_WidenToDoubleByte(w->sent.id, wide);
        draw_lobby_text(D_005E9780[0][0] + 0x3C, D_005E9780[0][1], 0, wide);
        ui_draw_set_color(0x15);
        draw_lobby_text(D_005E9780[1][0], D_005E9780[1][1], 0, D_005DE238[0][0]);
        ui_draw_set_color(0xD);
        strlen(w->sent.name);
        draw_lobby_text(D_005E9780[1][0] + 0x3C, D_005E9780[1][1], 0, w->sent.name);
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        n = strlen(w->sent.text);
        for (i = 0; i < 4; i++) {
            memset(buf, 0, sizeof(buf));
            if (n <= 0) {
                break;
            }
            if (n < 0x30) {
                strncpy(buf, &w->sent.text[i * 0x30], n);
            } else {
                strncpy(buf, &w->sent.text[i * 0x30], 0x30);
            }
            n -= 0x30;
            draw_lobby_text(D_005E9780[2][0], D_005E9780[2][1] + 22.0f * i, 0, buf);
        }
        break;
    }
}

/* Draws a message's screen: the sender, the date and subject, then the body, four lines of 48 columns or the
   page draw_tagged_text_default_font draws.
   File 1 JP/US only.
   File 1 only. */
void MailView_Draw(void) {
    char buf[128];
    u8 *w = (u8 *)gNetFront;
    s32 i;
    s32 n;

    ui_draw_set_size(0x14);
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    draw_lobby_text(D_005E9C00[0][0], D_005E9C00[0][1], 0, D_005DE234[0][0]);
    ui_draw_set_size(0x12);
    ui_draw_set_color(0x10);
#ifdef VERSION_F1_US    /* US File 1 shows only who the mail is to, with no id line and no second label */
    draw_lobby_text(D_005E9C00[1][0], D_005E9C00[1][1] + 2, 0, (char *)gNetFront + NFU(0xF12));
#else
    Text_WidenToDoubleByte(D_0062F13A, buf);
    draw_lobby_text(D_005E9C00[0][0] + 0x34, D_005E9C00[0][1] + 2, 0, buf);
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    draw_lobby_text(D_005E9C00[1][0], D_005E9C00[1][1], 0, D_005DE23C[0][0]);
    ui_draw_set_color(0x11);
    ui_draw_set_size(0x12);
    strlen(D_0062F142);
    draw_lobby_text(D_005E9C00[1][0] + 0x34, D_005E9C00[1][1] + 2, 0, D_0062F142);
#endif
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    draw_lobby_text(D_005E9C00[3][0], D_005E9C00[3][1], 0, D_005DE240[0][0]);
    if (D_0062EB0C[0] == 0) {
        ui_draw_set_color(0);
        ui_draw_set_size(0x14);
        n = strlen((char *)w + NFU(0xF26));
        for (i = 0; i < 4; i++) {
            memset(buf, 0, 0x80);
            if (n <= 0) {
                break;
            }
            if (n < 0x30) {
                strncpy(buf, (char *)w + i * 0x30 + NFU(0xF26), n);
            } else {
                strncpy(buf, (char *)w + i * 0x30 + NFU(0xF26), 0x30);
            }
            n -= 0x30;
            draw_lobby_text(D_005E9C00[2][0], D_005E9C00[2][1] + 22.0f * i, 0, buf);
        }
    } else {
        draw_tagged_text_default_font(70.0f, 136.0f, 0.0f, w + F1_US(0xFB0, 0x1008));
    }
}

/* Draws the friend list's saved friends: its title and up to seven rows of number, name, comment and counter from the
   row shown first, the chosen row lit.
   File 1 JP/US only.
   File 1 only. */
void FriendList_DrawSaved(void) {
    u8 *title = D_005DDD14[0];
    char buf[128];
    s32 i;
    s8 *list = (s8 *)gLobbySelection;
    s16 *y;

    draw_text_items(title);
    sprintf(buf, D_005FA7D8, *(char **)(title + 0x38), list[5], *(char **)(title + 0x44));
    draw_text_item(title + 0x30, buf);
    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    if (list[5] == 0) {
        draw_lobby_text(F1_US(0xF8, 0xEF), 0xC8, 0, D_005DE1FC[0][0]);
        return;
    }
    for (i = 0; i < 7; i++) {
        if (list[5] >= 7 || i < list[5]) {
#ifdef VERSION_F1_US    /* US File 1 lists the second text only, with no id column */
            ui_draw_set_color(0x11);
            memset(buf, 0, 0x40);
            strncpy(buf, ((NetFriendRow *)tmp_friend_data)[i + list[7]].comment, 0x10);
            y = &D_005E9C10[i];
            draw_lobby_text(0x98, *y, 0, buf);
#else
            ui_draw_set_color(0x10);
            memset(buf, 0, 0x40);
            strncpy(buf, ((NetFriendRow *)tmp_friend_data)[i + list[7]].name, NET_ID_LEN);
            y = &D_005E9C10[i];
            draw_lobby_text(0x70, *y, 0, buf);
            ui_draw_set_color(0x11);
            memset(buf, 0, 0x40);
            strncpy(buf, ((NetFriendRow *)tmp_friend_data)[i + list[7]].comment, 0x10);
            draw_lobby_text(0xD8, *y, 0, buf);
#endif
            if (D_0062EB06[0] == i) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            sprintf(buf, D_005FA7E0, i + 1 + list[7]);
            draw_lobby_text(F1_US(0x40, 0x49), *y, 0, buf);
            sprintf(buf, D_005FA7E8, ((NetFriendRow *)tmp_friend_data)[i + list[7]].unk18, (s8 *)D_005DE200[0][0]);
            draw_lobby_text(F1_US(0x1F2, 0x1B8), *y, 0, buf);
        }
    }
}

/* Places the friend list's cursor widgets: the arrow and the shine at the chosen row, and a mark at each row's place;
   hidden when the list is empty.
   File 1 JP/US only.
   File 1 only. */
void func_005B9290(NetWidget *w) {
    if (*(s8 *)D_0062EB05 != 0) {
        switch (w->unk3) {
        case 0:
            w->y = D_005E9C20[D_0062EB06[0]];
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
            w->y = D_005E9C20[D_0062EB06[0]];
            w->drawn = 1;
            break;
        default:
            w->y = D_005E9C1C[w->unk3];
            if (w->unk3 - 2 == D_0062EB06[0]) {
                w->drawn = 0;
            } else {
                w->drawn = 1;
            }
            if (w->unk3 - 2 >= *(s8 *)D_0062EB05) {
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

/* Lights the widget when the lobby selection is on its entry (widget 0 for selection 3 and 1, widget 2 for 4, 2 and
   1).
   File 1 JP/US only.
   File 1 only. */
void FriendWidget_Light(s8 *w) {
    s8 *sel = (s8 *)gLobbySelection;
    s32 n;

    if (w[4] == 0) {
        *(s32 *)(w + 0x2C) = 0x32003CFF;
        w[4]++;
    }
    w[1] = 0;
    n = w[3];
    if (n == 0) {
        if (sel[0] == 3 && sel[1] == 1) {
            w[1] = 1;
        }
    } else if ((s8)n == 2) {
        if (sel[0] == 4 && sel[1] == 2 && sel[2] == 1) {
            w[1] = 1;
        }
    }
}

/* Places the row's cursor beside the chosen row and scrolls its shine.
   File 1 JP/US only.
   File 1 only. */
void update_friend_selection_frame(s8 *w) {
    if (w[4] == 0) {
        w[4]++;
        if (w[3] != 0) {
            *(u16 *)(w + 0x24) |= 0x400;
            *(s32 *)(w + 0x2C) = 0xFF804000;
            *(s16 *)(w + 0x3A) = 1;
        }
    }
    if (D_0062EBB0[0] == 0) {
        w[1] = 0;
    } else {
        w[1] = 1;
        *(s16 *)(w + 0x22) = 0x69;
        *(s16 *)(w + 0x26) = 0x28;
        *(s16 *)(w + 0x28) = D_005E9760[D_0062EB06[0]];
    }
    if (w[3] != 0) {
        *(u16 *)(w + 0x22) += 1;
        *(s16 *)(w + 0x42) = 0;
        *(s16 *)(w + 0x44) = 0x40;
        *(s16 *)(w + 0x46) = 0x40;
        *(s16 *)(w + 0x40) = *(s16 *)(w + 0x40) - *(s16 *)(w + 0x3A);
        *(s16 *)(w + 0x40) &= 0x3F;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char **D_005DE200[12] = {
    (char **)0x23b460, (char **)0x23b464, (char **)0x23b468, (char **)0x23b46c, (char **)0x23b470, (char **)0x23b474,
    (char **)0x23b478, (char **)0x23b47c, (char **)0x23b480, (char **)0x23b484, (char **)0x23b488, (char **)0x23b48c,
};

s16 D_005E9C10[8] = {
    127, 159, 191, 223, 255, 287, 319, 0,
};

char D_005FA7D8[] = "%s%2d%s";

char D_005FA7E0[16] = {
    37, 100, 0, 0, 0, 0, 0, 0, 37, 52, 100, 37, 115, 0, 0, 0,
};

extern u32 D_005DDCE0[];
extern u8 D_005DDCF8[];

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

void *D_005DDD18[2] = {
    (void *)D_005DDCE0, (void *)D_005DDCF8,
};
