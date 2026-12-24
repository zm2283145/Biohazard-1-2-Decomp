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
            if (D_0062EBB4[w[3] * 0x9D] == 0) {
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
s32 FriendList_IsNewName(char *name) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (strncmp((char *)&D_006A7330[i], name, 8) == 0) {
            return 0;
        }
        if (strcmp(D_0062FC0C, name) == 0) {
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
                sprintf(buf, D_005FA808, line[0].text, (s8)D_0062EB05[0], line[1].text, line[2].text, (s16)page,
                        line[3].text);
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
