/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_menu_f2.c */
/* NETWK.BIN, File 2: the menu shown inside a plaza: one row for each lobby to enter, then the received mail, friends,
   players, user search, shared menu and personal data pages (PlazaMenu_TakeChoice), and its widgets. */
#include "common.h"
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"

typedef struct { s16 pic; s16 unk2; s16 unk4; } F2DetailDef;
typedef struct { char id[8]; s8 on; u8 unk9; s16 frames; } F2Mark; /* 0xC */

extern u8 D_0062EBB0[];
extern u8 gLobbyFloor[], gLobbyArea[];
extern u16 D_0062B672[];
extern u16 f2_D_005E8170[][2], f2_D_005E8172[][2];
extern u16 D_005E81D0[], D_005E81E8[], D_005E81F8[], D_005E8218[];
extern s16 D_005E8208[];
extern char f2_D_005F8E08[], f2_D_005F8E10[];  /* "%4d人" ("%4d people"), "???" */
extern s8 gNetFront[];
extern s8 gChatFocus[];
extern u16 gLobbyCount[];
extern u8 gLobbyRowScenarios[8];
extern u8 ClassInfo_by39[];
extern F2Mark f2_D_006AE420[50];
char *func_001C1EC0(u8);
NetWidget *allocate_first_free_overlay_callback(void);
void release_overlay_callback_record(NetWidget *);
void Panel_StartRow(s32, s32, s8 *);
void PlazaMenu_DrawLobbyTab();
void LobbyList_DrawCursor(NetWidget *);
void Panel_Setup();
void spawn_room_header_widget(s32);
void spawn_clock_widget(void);
void enable_special_black_overlay_pass(void);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
void PlazaList_ReadPlayerCounts(u8, u16 *);
int sprintf(char *, const char *, ...);
void ChatWindow_DrawRowsF2(s32);
void LobbyListScreen_Open(NetF2Work *);
void Mailbox_Open(NetF2Work *);
void FriendPage_Open(NetF2Work *);
void PlayerList_Reset(NetF2Work *);
void UserSearch_OpenFromMenu(NetF2Work *);
void MenuScreen_Open(NetF2Work *);
void PersonalData_Open(NetF2Work *);
s32 find_first_name_row(NetF2Friend *, s32, F2Mark *);
s32 FriendTimers_Find(F2Mark *, NetF2Friend *);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void PlazaMenu_DrawPlayerCounts(NetWidget *w);

extern u8 D_005EC360[];
extern u8 D_005F1418[];
extern u8 D_005EF978[];
extern u8 D_005EF988[];
extern u8 D_005EF998[];
extern u8 D_005EF9A8[];
extern u8 D_00640035[];
extern u8 D_00640098[];
extern u8 D_00600030[];
extern u8 D_00600094[];
extern u8 D_0060015C[];
extern u8 f2_D_005E01F0[];
extern u8 f2_D_005EF690[];
extern u8 f2_D_005EFA20[];

char D_005EF930[16] = "\203v\203\214\203C\222\206";

u32 f2_D_005DC3C0[12] = {
    0x02001201U, 0x00170182U, (u32)D_005F1418, 0x02001201U, 0x00170182U, (u32)D_005EF930, 0x02001202U,
    0x00170138U, (u32)D_005EC360, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_005EF950[32] = "\225\224\211\256\203G\203\212\203A\202\360\221I\221\360\202\265\202\304\202\255"
    "\202\276\202\263\202\242\201B";

char f2_D_005EF940[16] = "\214\273\215\335\202\314\216Q\211\301\220l\220\224";

u32 D_005DC3F0[12] = {
    0x00001000U, 0x00C001D0U, (u32)f2_D_005EF940, 0x00001001U, 0x00D00218U, (u32)D_005F1418, 0x00001002U,
    0x01700030U, (u32)D_005EF950, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_005EF970[4] = {
    0xC2897395U, 0x00000000U, 0xAB82F38BU, 0x00000000U,
};

u32 D_005EF990[4] = {
    0xF5889E96U, 0x00000000U, 0x80835183U, 0x00008692U,
};

char D_005EF9B0[16] = "\225\241\224\324\225s";

char D_005EF9C0[24] = "No.  TITLE & SCENARIO";

char D_005EF9D8[] = "HEADS";

u32 f2_D_005EF980[4] = {
    0xE892DD90U, 0x00008692U, 0x578FE595U, 0x00008692U,
};

u32 f2_D_005EF9A0[4] = {
    0xFA954A8AU, 0x00008692U, 0x8F8CF08FU, 0x00007395U,
};

char f2_D_005EF9E0[56] = "\220V\202\265\202\255\225\224\211\256\202\360\215\354\202\351\217\352\215"
    "\207\202\315\201u\213\363\202\253\201v\202\360\221I\202\361\202\305\202\255\202\276\202\263\202"
    "\242\201B";

char f2_D_005F0060[16] = "<END>";

u32 f2_D_005DC420[56] = {
    0x00021200U, 0x007401F0U, (u32)D_005EF970, 0x00001200U, 0x007401F0U, (u32)D_005EF978, 0x00121200U,
    0x007401F0U, (u32)f2_D_005EF980, 0x00151200U, 0x007401F0U, (u32)D_005EF988, 0x00131200U, 0x007401F0U,
    (u32)D_005EF990, 0x00131200U, 0x007401F0U, (u32)D_005EF998, 0x00131200U, 0x007401F0U,
    (u32)f2_D_005EF9A0, 0x00021200U, 0x007401F0U, (u32)D_005EF9A8, 0x00021200U, 0x007401F0U,
    (u32)D_005EF9B0, 0x00001200U, 0x00B80218U, (u32)D_005F1418, 0x00001200U, 0x005E0036U, (u32)D_005F1418,
    0x00041200U, 0x005E017EU, (u32)D_005F1418, 0x00001400U, 0x00750060U, (u32)D_005F1418, 0x00001000U,
    (u32)f2_D_005F0060, (u32)D_005F1418, 0x00001000U, (u32)f2_D_005E01F0, (u32)D_005F1418, 0x00151000U,
    0x00430036U, (u32)D_005EF9C0, 0x00151000U, 0x004301F0U, (u32)D_005EF9D8, 0x00001001U, 0x01780030U,
    (u32)f2_D_005EF9E0, 0x00000000U, 0x00000000U,
};

u32 f2_D_005DC500[16] = {
    0x00001001U, 0x0040020AU, (u32)D_005F1418, 0x00001401U, 0x003E0038U, (u32)f2_D_005EF690, 0x00001401U,
    (u32)D_00600030, (u32)D_00640035, 0x00001401U, (u32)D_00600094, (u32)f2_D_005EFA20, 0x00001401U,
    (u32)D_0060015C, (u32)D_00640098, 0x00000000U,
};

NetListLine *D_005DC700[4] = {
    (NetListLine *)f2_D_005DC3C0, (NetListLine *)D_005DC3F0, (NetListLine *)f2_D_005DC420,
    (NetListLine *)f2_D_005DC500,
};

F2DetailDef D_005E8150[3] = {
    { 52, -58, 1 },
    { 55, -26, 0 },
    { 53, -26, 0 },
};

char f2_D_005F8DF8[] = "%4d%s(%s%4d%s)";

u8 D_00640035[4] = {
    0x49, 0x44, 0x3A, 0,
};

/* Takes the menu choice: row 0 asks the server to enter the first lobby; the other lobby rows go to
   LobbyListScreen_Open; the rows after them open the mailbox, the friends page, the players page, the user search,
   the menu screen or the personal data.
   File 2 only. */
void PlazaMenu_TakeChoice(NetF2Work *w) {
    s32 n;

    if (w->menuCursor == 0) {
        w->step = 4;
        w->step2 = 0;
        w->step3 = 0;
        return;
    }
    n = gLobbyCount[0];
    if (n > 6) {
        n = 6;
    }
    if ((s8)w->menuCursor < n) {
        w->unk6 = gLobbyRowScenarios[(s8)w->menuCursor];
        w->picks = w->menuCursor;
        LobbyListScreen_Open(w);
    } else {
        w->unk1046 = w->menuCursor;
        switch (w->menuCursor - n) {
#if defined(NETFRONT_REGIONAL)
        /* the US and PAL menu has no mailbox and no menu screen */
        case 0:
            FriendPage_Open(w);
            break;
        case 1:
            PlayerList_Reset(w);
            break;
        case 2:
            UserSearch_OpenFromMenu(w);
            break;
        case 3:
            PersonalData_Open(w);
            break;
#else
        case 0:
            Mailbox_Open(w);
            break;
        case 1:
            FriendPage_Open(w);
            break;
        case 2:
            PlayerList_Reset(w);
            break;
        case 3:
            UserSearch_OpenFromMenu(w);
            break;
        case 4:
            MenuScreen_Open(w);
            break;
        case 5:
            PersonalData_Open(w);
            break;
#endif
        }
    }
}

/* Builds the floor menu's widgets.
   File 2 only. */
void PlazaMenu_Build(NetF2Work *w) {
    s32 i;
    NetWidget *t;

    for (i = 0; i < F2_WEST(3, 2); i++) {
        t = allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->inUse = 1;
        t->drawn = 1;
        t->pic = D_005E8150[i].pic;
        t->unk34 = D_005E8150[i].unk2;
        t->unk30 = D_005E8150[i].unk4;
        t->channel = i;
        t->task = PlazaMenu_DrawPlayerCounts;
    }
    Panel_StartRow(0xE, 0xF, &w->menuCursor);
    for (i = 0; i < 2; i++) {
        t = allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->inUse = 1;
        t->task = Panel_Setup;
        t->unk3 = i;
    }
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->unk3 = 1;
    t->task = LobbyList_DrawCursor;
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->task = LobbyList_DrawCursor;
    for (i = 0; i < F2_WEST(12, 10); i++) {
        t = allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->inUse = 1;
        t->task = PlazaMenu_DrawLobbyTab;
        t->unk3 = i;
    }
    spawn_room_header_widget(5);
    spawn_clock_widget();
    enable_special_black_overlay_pass();
}

/* Widget task: the first widget prints the plaza's two player counts, the second is shown on screens 2 and 14.
   File 2 only. */
void PlazaMenu_DrawPlayerCounts(NetWidget *w) {
    char buf[0x5C];
    s32 k;
    u16 score[2];

    switch (w->step) {
    case 0:
        w->step++;
    case 1:
        k = w->channel;
        if (k == 0) {
            NetListLine *l = D_005DC700[0];

            ui_draw_set_size(l->size);
            ui_draw_set_color((s8)l->unk2);
            PlazaList_ReadPlayerCounts(ClassInfo_by39[0], score);
#if defined(NETFRONT_REGIONAL)
            sprintf(buf, f2_D_005F8DF8, l[0].text, score[0], l[1].text, score[1]);
#else
            sprintf(buf, f2_D_005F8DF8, score[0], l[0].text, l[1].text, score[1], l[0].text);
#endif
            draw_lobby_text(l->x, l->y, l->align, buf);
            ChatWindow_DrawRowsF2(0);
        } else if ((u8)k == 1) {
            if (gChatFocus[0] == 0 && (gNetFront[0] == 2 || gNetFront[0] == 0xE)) {
                w->drawn = 1;
                w->pic = 0x37;
            } else {
                w->drawn = 0;
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* Widget task of the menu's tabs. Tabs 0 to 5 are the lobby rows: tab 0 shows the first lobby's player count, tabs 1
   to 5 the row's scenario name or ???. Once a room number is set, the picked lobby's tab gets another picture and no
   text. Tab 6 shows whether there is received mail; tabs 7 to 11 are only drawn.
   File 2 only. */
void PlazaMenu_DrawLobbyTab(NetWidget *w) {
    char buf[0x40];
    s32 i;
    s32 n;

    switch (w->step) {
    case 0:
        w->step++;
        w->inUse = 1;
        w->drawn = 1;
        w->x = f2_D_005E8170[w->unk3][0];
        w->y = f2_D_005E8172[w->unk3][0];
        w->pic = D_005E81D0[w->unk3];
    case 1:
        if (w->unk3 == 6) {
            for (i = 0, n = 0; i < D_0062EBB0[0]; i++) {
                if ((u8)((NetF2Work *)gNetFront)->line[i].unread != 0) {
                    n++;
                }
            }
            if (n != 0) {
                w->pic = 0x10A;
            } else {
                w->pic = 0x109;
            }
        }
        if (w->unk3 < 6) {
            if (gLobbyRowScenarios[w->unk3] != 0xFF && gLobbyRowScenarios[w->unk3] != 0) {
                if (gLobbyFloor[0] != 0 && gLobbyArea[0] - 1 == w->unk3) {
                    w->x = D_005E8208[w->unk3] + 6;
                    w->y = 0x146;
                    w->pic = D_005E81F8[w->unk3];
                } else {
                    w->x = f2_D_005E8170[w->unk3][0];
                    w->y = f2_D_005E8172[w->unk3][0];
                    w->pic = D_005E81D0[w->unk3];
                    if (w->unk3 == 0) {
                        /* match: the floor read again through a pointer; a plain gLobbyFloor[0] reuses the first load
                           */
                        if (*(u8 *)&gLobbyFloor[0] != 0) {
                            w->drawn = 0;
                        } else {
                            w->drawn = 1;
                            ui_draw_set_size(0x12);
                            ui_draw_set_color(0);
                            sprintf(buf, f2_D_005F8E08, D_0062B672[0]);
                            draw_lobby_text(D_005E8218[w->unk3], 0x172, 0, buf);
                        }
                    } else {
                        ui_draw_set_size(0x12);
                        ui_draw_set_color(0);
                        if (gLobbyArea[0] - 1 != w->unk3) {
                            draw_lobby_text(D_005E8218[w->unk3], 0x172, 0, func_001C1EC0(gLobbyRowScenarios[w->unk3]));
                        } else {
                            draw_lobby_text(D_005E8218[w->unk3], 0x172, 0, f2_D_005F8E10);
                        }
                    }
                }
            } else {
                w->x = D_005E8208[w->unk3];
                w->y = 0x145;
                w->pic = D_005E81E8[w->unk3];
                if (w->unk3 != 0) {
                    ui_draw_set_size(0x12);
                    ui_draw_set_color(0);
                    draw_lobby_text(D_005E8218[w->unk3], 0x172, 0, f2_D_005F8E10);
                }
            }
        }
        break;
    }
}

/* Moves the friend marks to their friend's new place in the list and gives new friends a mark.
   @bug: spins for ever when a new friend's place already holds a mark.
   File 2 only. */
void FriendMarks_Update(NetF2Friend *list) {
    s32 i;
    s32 j;
    NetF2Friend *f;

    for (i = 0; i < 50; i++) {
        F2Mark *t = &f2_D_006AE420[i];

        if (t->on != 0) {
            j = find_first_name_row(list, 50, t);
            if (j == -1) {
                memset(t, 0, sizeof(F2Mark));
            } else if (i != j) {
                memcpy(&f2_D_006AE420[j], t, sizeof(F2Mark));
                memset(t, 0, sizeof(F2Mark));
            }
        }
    }
    for (i = 0, f = list; i < 50; i++, f++) {
        if (f->id[0] != 0 && FriendTimers_Find(f2_D_006AE420, f) == -1) {
            F2Mark *t = &f2_D_006AE420[i];
            s8 *on = &t->on;

            if (*on != 0) {
                for (;;) {
                }
            }
            *on = 1;
            t->unk9 = 0;
            t->frames = 0;
            memcpy(t, f, 8);
        }
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u16 f2_D_005E8170[12][2] = {
    { 80, 320 },
    { 196, 320 },
    { 268, 320 },
    { 340, 320 },
    { 412, 320 },
    { 484, 320 },
    { 560, 320 },
    { 560, 264 },
    { 560, 216 },
    { 560, 168 },
    { 560, 120 },
    { 560, 72 },
};

u16 D_005E81D0[64] = {
    273, 274, 275, 276, 277, 278, 265, 264, 263, 262, 261, 260, 299, 299, 300, 298, 302, 301, 0, 0, 294, 294, 295,
    293, 297, 296, 0, 0, 86, 202, 274, 346, 418, 490, 0, 0, 66, 202, 274, 346, 418, 490, 0, 0, 0x7C7C, 0x7C80, 0x7F7E,
    0x8280, 135, 0, 0, 0, 88, 144, 200, 256, 312, 0, 0, 0, 0, 0, 0, 0,
};

char f2_D_005F8E08[] = "%4d\220l";

char f2_D_005F8E10[16] = "???";
