/* BOTH GAMES | online > lobby > friends and mail > friend_list_screens.c */
/* NETWK.BIN: the friend list screens: their widgets and cursor, and the helpers that search and count the saved
   names. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

extern u8 D_005F1258[];
extern u8 D_005F1268[];
extern u8 D_005F12E8[];
extern u8 D_005F1310[];
extern u8 D_005F1418[];
extern u8 D_00640035[];
extern u8 D_00640098[];
extern u8 D_00640100[];
extern u8 D_006401C8[];
#ifdef VERSION_F2
extern u8 D_006401E0[];

extern u8 f2_D_005EF690[];

extern u8 f2_D_005EFA20[];

extern u8 f2_D_00640035[];

extern u8 f2_D_00640098[];

extern u8 f2_D_00640100[];

extern u8 f2_D_006401C8[];
#endif

char D_005F12C8[] = "ID";

char D_005F12D0[16] =
    "HN\0\0\0\0\0\0"
    "MESSAGE";

#ifndef VERSION_F2
char D_005F1300[16] = "\223o\230^\220l\220\224  ";

char D_005F1420[16] = "    \202\240\202\306";
#endif

char D_005F1430[24] = "\220l\223o\230^\202\305\202\253\202\334\202\267\201B";

char D_005F1448[] = "\223o\230^\220\330\202\350\221\326\202\246";

#ifdef VERSION_F2
char f2_D_005EFA40[16] = "    \202\240\202\306";

u32 D_005DDEA0[32] = {
    0x00001001U, 0x01700030U, (u32)D_00640100, 0x00001001U, 0x01700030U, (u32)D_005F1418, 0x00001001U,
    0x01700030U, (u32)f2_D_005EFA40, 0x00001001U, 0x01700030U, (u32)D_005F1430, 0x00001001U, 0x004001C8U,
    (u32)D_005F1310, 0x00001001U, 0x004001C8U, (u32)D_005F1418, 0x00151000U, (u32)f2_D_00640035,
    (u32)D_005F12E8, 0x00151000U, (u32)f2_D_00640098, (u32)D_005F12C8, 0x00151000U, (u32)f2_D_00640100,
    (u32)D_005F12D0, 0x00151001U, (u32)f2_D_006401C8, (u32)D_005F1448, 0x00000000U, 0x00000000U,
};
#else
u32 D_005DDEA0[32] = {
    0x00001001U, 0x01700030U, (u32)D_005F1418, 0x00001001U, 0x01700030U, (u32)D_005F1310, 0x00001001U,
    0x01700030U, (u32)D_005F1420, 0x00001001U, 0x01700030U, (u32)D_005F1430, 0x00001001U, 0x004001C8U,
    (u32)D_005F1300, 0x00001001U, 0x004001C8U, (u32)D_005F1310, 0x00151000U, (u32)D_00640035,
    (u32)D_005F12E8, 0x00151000U, (u32)D_00640098, (u32)D_005F12C8, 0x00151000U, (u32)D_00640100,
    (u32)D_005F12D0, 0x00151001U, (u32)D_006401C8, (u32)D_005F1448, 0x00000000U, 0x00000000U,
};
#endif

char D_005F1458[] = "\223o\230^\215\317\202\335";

char D_005F1468[] = " HN\225\317\215X";

u32 D_005DDF20[12] = {
    0x00001001U, 0x000001CBU, (u32)D_005F1268, 0x00001001U, 0x000001D6U, (u32)D_005F1258, 0x00001001U,
    0x000001D6U, (u32)D_005F1458, 0x00001001U, 0x000001D6U, (u32)D_005F1468,
};

char D_005F1470[16] = "CHARACTER";

#ifndef VERSION_F2
char D_005F1480[16] = "\226\337    \202\351";
#endif

char D_005F1490[24] = "\203\201\203\223\203o\201[\202\315\202\242\202\334\202\271\202\361";

#ifdef VERSION_F2
char f2_D_005EFAA0[16] = "\226\337    \202\351";

u32 D_005DDF50[16] = {
    0x00151000U, 0x003C0048U, (u32)D_005F12D0, 0x00151000U, 0x003C0120U, (u32)D_005F12C8, 0x00151000U,
    0x003C01D8U, (u32)D_005F1470, 0x000F1001U, 0x016F0120U, (u32)f2_D_005EFAA0, 0x00001201U, 0x017000F8U,
    (u32)D_005F1490, 0x00000000U,
};
#else
u32 D_005DDF50[16] = {
    0x00151000U, 0x003C0048U, (u32)D_005F12D0, 0x00151000U, 0x003C0120U, (u32)D_005F12C8, 0x00151000U,
    0x003C01D8U, (u32)D_005F1470, 0x000F1001U, 0x016F0120U, (u32)D_005F1480, 0x00001201U, 0x017000F8U,
    (u32)D_005F1490, 0x00000000U,
};

u32 D_005DDF90[4] = {
    0x000F1001U, 0x016F0120U, (u32)D_005F1480, 0x00000000U,
};
#endif

char D_005F14A8[] = "\202\240\202\350";

#ifdef VERSION_F2
u32 D_005F14B0[8] = {
    0xB582C882U, 0x00000000U, 0xBE8CAD94U, 0xA68E5C95U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#else
char D_005F14B0[16] = "\202\310\202\265";
#endif

u32 D_005DDFA0[8] = {
    0x00001201U, 0x00720130U, (u32)D_005F14A8, 0x00001201U, 0x00720130U, (u32)D_005F14B0, 0x00000000U,
    0x00000000U,
};

#ifdef VERSION_F2
char D_005EFAF0[40] = "OFF\202\311\202\267\202\351\202\306\203`\203\203\203b\203g\224\255\214\276\202"
    "\360\225\\\216\246\202\265\202\334\202\271\202\361";

u32 D_005DC660[16] = {
    0x00151000U, (u32)f2_D_00640035, (u32)D_005F12E8, 0x00151000U, (u32)f2_D_00640098, (u32)D_005F12C8,
    0x00151000U, (u32)f2_D_00640100, (u32)D_005F12D0, 0x00151000U, (u32)D_006401E0, (u32)D_006401C8,
    0x00151201U, 0x016F0036U, (u32)D_005EFAF0, 0x00000000U,
};

char D_005EFB18[] = "\202n\202m";

char f2_D_005EFB20[16] = "\202n\202e\202e";

u32 D_005DC6A0[8] = {
    0x00001001U, 0x000001F0U, (u32)D_005EFB18, 0x00001001U, 0x000001ECU, (u32)f2_D_005EFB20, 0x00000000U,
    0x00000000U,
};

u32 D_005DC6C0[16] = {
    0x00001001U, 0x0040020AU, (u32)D_005F1418, 0x00001401U, 0x003E0038U, (u32)f2_D_005EF690, 0x00001401U,
    0x00C8003CU, (u32)D_00640035, 0x00001401U, 0x00C800B0U, (u32)f2_D_005EFA20, 0x00001401U, 0x00C8018EU,
    (u32)D_00640098, 0x00000000U,
};

u32 f2_D_005DC630[4] = {
    0x000F1001U, 0x016F0120U, (u32)f2_D_005EFAA0, 0x00000000U,
};
#endif

s16 D_005E9C40[8] = {
    124, 156, 188, 220, 252, 284, 316, 0,
};

s16 D_005E9C30[8] = {
    120, 152, 184, 216, 248, 280, 312, 0,
};

#ifndef VERSION_F2
char D_005F12E0[16] =
    "DUMMY\0\0\0"
    "No.";

char D_005F12F0[16] = "\203v\203\214\203C\211\361\220\224";
#endif

#ifdef VERSION_F2
char D_005EF8D0[8] = "DUMMY";

u8 D_005F12E8[8] = {
    0x4E, 0x6F, 0x2E, 0, 0, 0, 0, 0,
};
#endif

#ifdef VERSION_F2
u8 f2_D_005EFA20[32] = {
    0x48, 0x4E, 0x3A, 0, 0, 0, 0, 0, 0x43, 0x48, 0x41, 0x52, 0x41, 0x43, 0x54, 0x45, 0x52, 0x3A, 0, 0, 0, 0, 0, 0,
    0x94, 0xAD, 0x8C, 0xBE, 0x8E, 0xD2, 0x20, 0,
};
#endif

/* Shows the mark beside a row (one of two pictures by the row's flag) when the list has that row, otherwise hides
   it.
   Both games. */
void update_unread_marker(s8 *w) {
    switch (w[4]) {
    case 0:
        w[4]++;
    case 1:
        if (D_0062EBB0[0] > w[3]) {
            w[1] = 1;
            if (D_0062EBB4[w[3] * US_F1(0xA5, 0x9D)] == 0) {
                *(s16 *)(w + 0x22) = BY_GAME(0x7A, 0x82);
            } else {
                *(s16 *)(w + 0x22) = BY_GAME(0x7B, 0x83);
            }
        } else {
            w[1] = 0;
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

s32 find_empty_name_slot(ObSlot30 *, u8);

/* Puts name and comment in a list of 50 rows: 0 if the name was there, 1 if a free row was taken, -1 if none.
   Both games. */
s32 FriendList_PutName(NetFriendRow *list, char *name, char *comment) {
    s32 i;
    s32 isNew;

    if ((i = find_first_name_row((NetListName *)list, 0x32, NET_KEY_OFS != 0 ? comment : name)) != -1) {
        isNew = 0;
    } else if ((i = find_empty_name_slot((ObSlot30 *)list, 0x32)) != -1) {
        isNew = 1;
        strcpy(list[i].name, name);
        list[i].unk18 = 0;
    } else {
        return -1;
    }
    strncpy(list[i].comment, comment, 0x10);
    return isNew;
}

/* Adds one to the counter of the friend with this name unless it is at -1; returns 1 if the friend is in the list,
   else -1.
   Both games. */
s32 FriendList_CountName(NetFriendRow *list, char *name) {
    s32 i = find_first_name_row((NetListName *)list, 0x32, name);

    if (i != -1) {
        if (list[i].unk18 != -1) {
            list[i].unk18++;
        }
        return 1;
    }
    return -1;
}

/* Returns 0 when the name is among the 50 pending names or is our own name, otherwise 1.
   Both games. */
extern char D_0062FC14[];
s32 FriendList_IsNewName(char *name) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (strncmp((char *)&D_006A7330[i] + NET_KEY_OFS, name, NET_KEY_LEN) == 0) {
            return 0;
        }
        if (strcmp(F1_US(D_0062FC0C, D_0062FC14), name) == 0) {
            return 0;
        }
    }
    return 1;
}

/* Counts the rows in use from the start of a list; it stops at the first unused row.
   Both games. */
s32 count_nonempty_names(ObSlot30 *p, u8 n) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < n; i++) {
        if (p[i].used == 0) {
            break;
        }
        count++;
    }
    return count;
}

/* Returns the first row whose name matches the first 8 characters of the given name, or -1.
   Both games. */
s32 find_first_name_row(NetListName *list, u8 count, char *name) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (list[i].name[NET_KEY_OFS] != 0 && strncmp((char *)list[i].name + NET_KEY_OFS, name, NET_KEY_LEN) == 0) {
            return i;
        }
    }
    return -1;
}

/* Returns the first unused row of the list, or -1 when every row is in use.
   Both games. */
s32 find_empty_name_slot(ObSlot30 *p, u8 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        if (p[i].used == 0) {
            return i;
        }
    }
    return -1;
}

/* Returns 1 when any of the 50 pending names is in state 1, else 2 when any is in state 3, else 0.
   Both games. */
s32 classify_pending_names(void) {
    s32 i;
    s32 found;

    for (found = 0, i = 0; i < 50; i++) {
        if (D_006A7330[i].unk18 == 1) {
            return 1;
        }
        if (D_006A7330[i].unk18 == 3) {
            found = 1;
        }
    }
    return found ? 2 : 0;
}

void show_friend_row();
void UserList_DrawLine();
void draw_friend_list_heading();

/* The friend list's widgets: its frame, a mark and a cursor for each of up to 7 friends (the front work's count,
   0x8D5), the two scroll arrows and, with friends, the menu.
   Both games. */
void spawn_friend_list_widgets(NetFrontWork *w) {
    NetWidget *o;
    s32 i;
    s32 n;

    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = BY_GAME(0x67, 0x6B);
    o->unk30 = 1;
    o->channel = 0;
    n = (s8)w->unk8D0[5];
    if (n > 7) {
        n = 7;
    }
    for (i = 0; i < n; i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = BY_GAME(0x68, 0x6C);
        o->unk30 = 1;
        o->x = 0x28;
        o->y = D_005E9C30[i];
        o->task = (void *)show_friend_row;
        o->unk3 = i;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = BY_GAME(0x60, 0x64);
        o->unk30 = 1;
        o->task = (void *)UserList_DrawLine;
        o->unk3 = i;
    }
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 0;
    o->pic = BY_GAME(0x69, 0x6D);
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)draw_friend_list_heading;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 0;
    o->pic = BY_GAME(0x6A, 0x6E);
    o->unk30 = 1;
    o->channel = 1;
    o->task = (void *)draw_friend_list_heading;
    if ((s8)w->unk8D0[5] != 0) {
        spawn_menu_widgets_from_table(0xA, 0, (u8 *)&w->unk8D0[BY_GAME(8, 9)], 2);
    }
    spawn_room_header_widget(0xC);
    enable_special_black_overlay_pass();
}

f32 flSin(f32);

/* The friend list's pulsing cursor beside the chosen row: hidden when that friend is busy, shown otherwise; its
   brightness follows a sine wave. The original also tests for a full list, but that test can never hide the
   cursor.
   Both games. */
void animate_friend_cursor(NetWidget *w) {
    s32 n;
    s32 k;
    f32 s;

    switch (w->step) {
    case 0:
        w->step++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->fadeSpeed = 0;
        w->flags |= 0x80;
#ifndef VERSION_F2
        break;
#endif
    case 1:
        n = find_empty_name_slot((ObSlot30 *)tmp_friend_data, 0x32);
        k = (s8)D_0062EB07[0] + D_0062EB06[0];
        if ((u32)D_006A7330[k].unk18 > 1) {
            w->drawn = 0;
        } else if (n == -1) {
            w->drawn = 1;
        /* @bug: n is a free row (0 to 49) or -1 for a full list, and -1 was shown above; 50 - n is never 0, so this
           test never hides the cursor. */
        } else if (0x32 - n == 0) {
            w->drawn = 0;
        } else {
            w->drawn = 1;
        }
        /* match: the row read through the front work, so the store of unk1 reloads it */
        w->y = D_005E9C40[((NetListedView *)gNetFront)->choice];
        *(u16 *)&w->fadeSpeed += 0x400;
        *(u16 *)&w->fadeSpeed &= 0x7FFF;
        if (w->unk9 != 0) {
            w->fadeSpeed = 0x4000;
            w->unk9 = 0;
        }
        s = flSin(kTwoPi * (s32)*(u16 *)&w->fadeSpeed / 65536.0f);
        w->colour &= 0xFFFFFF;
        w->colour |= (u32)(255.0f * s) << 24;
        break;
    }
}

/* Draws the friend list's captions: the count of names shown, the page and the number of friends saved; its second
   widget is the shine that pulses over the chosen row.
   Both games. */
void draw_friend_list_heading(NetWidget *w) {
    char buf[0x80];
    NetListLine *line;
    s32 page;

    switch (w->step) {
    case 0:
        w->step++;
        if ((s8)D_0062EB05[0] != 0) {
            w->drawn = 1;
        } else {
            w->drawn = 0;
        }
        if (w->channel != 0) {
            w->flags |= 0x400;
            w->colour = 0xFF804000;
            w->fadeSpeed = 1;
        }
    case 1:
        w->x = 0x28;
        w->y = D_005E9C50[D_0062EB06[0]];
        if (w->channel == 0) {
            line = D_005DDFD0[0];
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            if ((page = D_0062EB14[0]) != 0) {
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
                /* the US and PAL discs' page line has two words fewer */
                sprintf(buf, D_005FA808, line[0].text, (s8)D_0062EB05[0], (s16)page, line[3].text);
#else
                sprintf(buf, D_005FA808, line[0].text, (s8)D_0062EB05[0], line[1].text, line[2].text, (s16)page,
                        line[3].text);
#endif
            } else {
                sprintf(buf, D_005FA818, line[0].text, (s8)D_0062EB05[0], line[1].text, D_005DE1D4[0][0]);
            }
            draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
            ui_draw_set_size(line[4].size);
            ui_draw_set_color((s8)line[4].unk2);
            sprintf(buf, D_005FA828, line[4].text, count_nonempty_names((ObSlot30 *)tmp_friend_data, 0x32), line[5].text);
            draw_lobby_text(line[4].x, line[4].y, line[4].align, buf);
            for (line += 6;; line++) {
                ui_draw_set_size(line->size);
                ui_draw_set_color((s8)line->unk2);
                draw_lobby_text(line->x, line->y, line->align, line->text);
                if ((s8)line->unk0 != 0) {
                    break;
                }
            }
        } else {
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
        break;
    }
}

/* Shows the row's picture.
   Both games. */
void show_friend_row(u8 *o) {
    s8 k = o[4];

    switch (k) {
    case 0:
        o[4] = k + 1;
    case 1:
        o[1] = 1;
        break;
    case 2:
        break;
    }
}

extern u32 D_005DDEA0[];
extern u32 D_005DDF20[];
extern u32 D_005DDF50[];
#ifdef VERSION_F2
extern u32 D_005DDFA0[];

extern u32 D_005DC660[];

extern u32 D_005DC6A0[];

extern u32 D_005DC6C0[];

extern u32 f2_D_005DC630[];
#else
extern u32 D_005DDF90[];

extern u32 D_005DDFA0[];
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
NetListLine *D_005DDFD0[8] = {
    (NetListLine *)D_005DDEA0, (NetListLine *)D_005DDF20, (NetListLine *)D_005DDF50, (NetListLine *)f2_D_005DC630,
    (NetListLine *)D_005DDFA0, (NetListLine *)D_005DC660, (NetListLine *)D_005DC6A0, (NetListLine *)D_005DC6C0,
};
#else
NetListLine *D_005DDFD0[8] = {
    (NetListLine *)D_005DDEA0, (NetListLine *)D_005DDF20, (NetListLine *)D_005DDF50, (NetListLine *)D_005DDF90,
    (NetListLine *)D_005DDFA0, NULL, NULL, NULL,
};
#endif

s16 D_005E9C50[8] = {
    120, 152, 184, 216, 248, 280, 312, 0,
};

char D_005FA808[] = "%s%4d%s%s%2d%s";

char D_005FA818[] = "%s%4d%s    %s";

char D_005FA828[] = "%s%2d%s";

#ifdef VERSION_F2
#undef D_005EF8F8
u32 D_005EF8F8[2] = {
    0x5E986F93U, 0x94906C90U,
};
#endif
