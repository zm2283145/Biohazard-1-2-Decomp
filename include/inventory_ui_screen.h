#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > inventory_ui_screen.h */
#ifndef INVENTORY_UI_SCREEN_H
#define INVENTORY_UI_SCREEN_H

#include "common.h"
#include "menu_ver.h"
#include "map_view.h"

/* One cell of an item list on the inventory screen (stride 0x98): a player's pocket or a room storage slot. */
typedef struct InvCell {
    u8 present;         /* 0x00: 0 for an empty cell */
    u8 id;              /* 0x01: the item */
    u16 content;        /* 0x02: what the item holds (its ammo or a file's number) */
    s16 count;          /* 0x04: the quantity */
    s16 unk6;
    char name[0x40];    /* 0x08 */
    s32 flags;          /* 0x48: item_shows_count reads them */
    u8 itemId;          /* 0x4C: the item's type */
    u8 fromScene;       /* 0x4D: a room's own item, named by the room's scene record */
    u8 loadKind;
    s8 unk4F;           /* 0x4F */
    u8 unk50[4];
    char text[0x40 + INVCELL_EXTRA]; /* 0x54: what the item is */
    u8 *icon;           /* 0x94: its icon's record (draw_item_icon_entry) */
} InvCell;

/* The item lists of the in-game menu: what each player carries, the room's storage, and where the cursors are. It is
   the part of the menu's state (Menu, below) that starts 0x10 bytes in; the game reaches it through the pointer
   gUiScreen, which init_in_game_menu sets. The item screen, the file list, the file reader and the storage box each
   use their own members. One layout for both games. Unknown members are named by offset; offsets count from the
   start of this struct, so add 0x10 for the place in Menu. */
typedef struct UiScreen {
    u8 unk0;                /* 0x0000 */
    u8 unk1;                /* 0x0001: set to 0 when the item screen or the box closes */
    u8 unk2[3];
    u8 sel;                 /* 0x0005: the player whose items are shown */
    u16 itemSpin;           /* 0x0006: the turn of the item's 3D picture: +0x100 each frame, 0x10000 a full turn */
    s16 messageTimer;       /* 0x0008: frames the message page stays (150) */
    u8 unkA[0x11 - 0xA];
    u8 cursor;              /* 0x0011 */
    u8 slot;                /* 0x0012: the highlighted slot */
    u8 unk13;
    u8 players[4];          /* 0x0014: the players in the list (0xFF: none) */
    u8 unk18[0x20 - 0x18];
    InvCell items[4][12];   /* 0x0020: each player's pockets (0x720 bytes a player) */
    InvCell offeredCell;        /* 0x1CA0: the cell the screen picks for the local player */
    InvCell storage[32];    /* 0x1D38: the room's storage slots; the first is the one drawn for the local player */
    u8 step;                /* 0x3038: the screen's step */
    u8 unk3039;
    u8 unk303A;             /* 0x303A */
    u8 unk303B;             /* 0x303B: 3 or 2 while the screen mode changes (reset_item_screen_marks) */
    u8 actionRow;           /* 0x303C: the row the cursor is on in the list of things to do with an item */
    u8 questionCursor;      /* 0x303D: the answer the cursor is on in a two-answer question: 0 the first, 1 the
                               second (up and down move it) */
    u8 unk303E;
    u8 unk303F;             /* 0x303F */
    u8 *selectedRecord;     /* 0x3040: the selected cell's record (its text at +8) */
    s16 unk3044;            /* 0x3044 */
    s16 unk3046;            /* 0x3046 */
    s16 unk3048;            /* 0x3048 */
    u8 unk304A[2];
    u16 storageCursor[4];   /* 0x304C: (storage box) the selected item per player */
    u8 unk3054[0x306A - 0x3054];
    u8 canTake;             /* 0x306A: whether the item to be picked up fits where the cursor is */
    u8 unk306B;             /* 0x306B */
    u8 unk306C[2];
    s8 unk306E;             /* 0x306E */
    u8 unk306F[2];
    u8 unk3071;             /* 0x3071 */
    u8 unk3072;
    u8 wordsWait;          /* 0x3073: frames before the page writes its words */
    s8 unk3074;             /* 0x3074 */
    s8 unk3075;             /* 0x3075 */
    u8 row;                 /* 0x3076: (lists) the selected row of the visible window (0 to 5) */
    u8 unk3077;             /* 0x3077 */
    s16 fileCount;          /* 0x3078: how many files the room has (count_found_files) */
    s16 entryCount;         /* 0x307A: (lists) the number of entries */
    s16 scroll;             /* 0x307C: (lists) the first entry of the visible window */
    u8 pageCount;           /* 0x307E: (file reader) the pages of the open file */
    u8 page;                /* 0x307F: (file reader) the page being read */
    u8 title[0x3100 - 0x3080];  /* 0x3080: (file reader) the open file's title */
    s32 *pages;             /* 0x3100: (file reader) start offsets of the file's pages in the text bank */
    u8 *bankEnd;            /* 0x3104: (file reader) end of the text bank */
    u8 unk3108;             /* 0x3108 */
    u8 itemCursor[4];       /* 0x3109: per player, the item cursor */
    u8 unk310D;             /* 0x310D */
    char names[4][10];      /* 0x310E: per player, the name shown over the pockets */
    u8 unk3136[2];
} UiScreen;                 /* 0x3138 bytes */

/* Everything the in-game menu remembers while it is open (gMenu): which page is shown and what step it is at, the
   item lists, the map, this frame's buttons and sticks, the menu's pictures and its short message. Each page of the
   menu (items, map, files, options, the suspend question) uses the first bytes in its own way; a byte with two uses
   has a name for each. init_in_game_menu clears all of it when a game starts. One layout for both games. */
typedef struct Menu {
    u8 step;                /* 0x0000: the step the shown page is at (each page counts its own steps) */
    union {                 /* 0x0001 */
        u8 part;            /* item page: the part of the page that has the controls */
        u8 row;             /* options page: 0 to 7 settings, 8 reset to defaults, 9 the quit question, 10 leave,
                               11 closing */
        u8 suspendChoice;   /* suspend question: the answer under the cursor, 0 yes and 1 no */
    };
    union {                 /* 0x0002 */
        u8 partStep;        /* item page: the step of that part: 0, 2 its cursor, 1, 3 an item */
        u8 phase;           /* options page: 0 browsing, 1 answering the quit question, else the closing countdown */
    };
    u8 choice;              /* 0x0003: options page: the quit answer under the cursor, 0 leave and 1 stay */
    u8 open;                /* 0x0004: which page is open: 0 none, 1 the items, 2 the map (also gOpenMenuPage) */
    u8 listKind;            /* 0x0005: which item list the cursor is in (also gItemListKind) */
    u8 unk6[0x10 - 6];
    UiScreen ui;            /* 0x0010: the item lists; gUiScreen points here */
    MapView map;            /* 0x3148: the opened map; gMapDefinition points here */
    f32 textWidth;          /* 0x32BC: how wide the text is: 1, or 0.8 on the narrower screen */
    u16 pressed;            /* 0x32C0: buttons that went down this frame */
    u16 held;               /* 0x32C2: buttons that are down (the two the button setting swaps already swapped) */
    u16 repeat;             /* 0x32C4: buttons that went down, or have been held long enough to count again */
    s16 rx;                 /* 0x32C6: right stick, sideways */
    s16 lx;                 /* 0x32C8: left stick, sideways */
    s16 ry;                 /* 0x32CA: right stick, up and down */
    s16 ly;                 /* 0x32CC: left stick, up and down */
    u16 rmag;               /* 0x32CE: how far the right stick is pushed */
    u16 lmag;               /* 0x32D0: how far the left stick is pushed */
    u8 unk32D2[2];
    u32 tex[4];             /* 0x32D4: the menu's four loaded pictures (texture handles) */
    u8 unk32E4[0x3300 - 0x32E4];
    s32 messageTimer;       /* 0x3300: frames the short message stays on screen */
    char message[0x33B4 - 0x3304];  /* 0x3304: the short message under the item lists */
    u8 itemModelShown;      /* 0x33B4: whether the turning model of an item is shown (also gItemModelShown) */
    u8 drawRegistered;      /* 0x33B5: whether the menu's drawing is hooked into the frame (also gMenuDrawRegistered) */
    u8 canCombine;          /* 0x33B6: whether the item to be picked up combines with the one the cursor is on */
    u8 answer;              /* 0x33B7: the answer chosen to a question: 0 or 1 */
    u8 cellListKind;        /* 0x33B8: (also gCellListKind) */
    u8 unk33B9;
    u8 itemRow;             /* 0x33BA: the row of the carried items the cursor is on */
    u8 unk33BB;
    u8 boxRow;              /* 0x33BC: item box: the row the cursor is on (also gBoxShownRow) */
    u8 boxItem;             /* 0x33BD: item box: the carried item the cursor is on */
    u8 page;                /* 0x33BE: the page shown: 0, 1 or 2 */
    u8 lastPage;            /* 0x33BF: the page shown before this one */
    u8 changePage;          /* 0x33C0: set by the page buttons: MENU_PAGE_NEXT or MENU_PAGE_PREVIOUS */
    u8 autosave;            /* 0x33C1: suspend question: gAutosaveOn when the save started */
    u8 unk33C2[0x3444 - 0x33C2];
} Menu;                     /* 0x3444 bytes */

extern Menu gMenu;

/* Menu.changePage: which way the page buttons asked to go (cycle_ui_subpage acts on it and clears it). */
#define MENU_PAGE_NEXT 1
#define MENU_PAGE_PREVIOUS 2

/* The steps of the menu's two list pages, the special items and the files (Menu.step). */
enum MenuListStep {
    MENULIST_STEP_SET_UP = 0,   /* the highlight goes to the first row */
    MENULIST_STEP_WAIT = 1,     /* the list is empty */
    MENULIST_STEP_BROWSE = 2,   /* the player moves the highlight */
    MENULIST_STEP_SHOWN = 3     /* the chosen entry is shown by itself */
};

/* A list page shows six rows; this is the bottom one (UiScreen.row counts from 0). */
#define MENULIST_LAST_ROW 5

/* How many special items the list would hold with the leftover "show all" switch on. */
#define SPECIAL_ITEM_TOTAL 0x104

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > inventory_ui_screen.h */
#ifndef INVENTORY_UI_SCREEN_H
#define INVENTORY_UI_SCREEN_H

#include "common.h"
#include "menu_ver.h"
#include "map_view.h"

/* One cell of an item list on the inventory screen (stride 0x98): a player's pocket or a room storage slot. */
typedef struct InvCell {
    u8 present;         /* 0x00: 0 for an empty cell */
    u8 id;              /* 0x01: the item */
    u16 content;        /* 0x02: what the item holds (its ammo or a file's number) */
    s16 count;          /* 0x04: the quantity */
    s16 unk6;
    char name[0x40];    /* 0x08 */
    s32 flags;          /* 0x48: item_shows_count reads them */
    u8 itemId;          /* 0x4C: the item's type */
    u8 fromScene;       /* 0x4D: a room's own item, named by the room's scene record */
    u8 unk4E;
    s8 unk4F;           /* 0x4F */
    u8 unk50[4];
    char text[0x40 + INVCELL_EXTRA]; /* 0x54: what the item is */
    u8 *icon;           /* 0x94: its icon's record (draw_item_icon_entry) */
} InvCell;

/* The item lists of the in-game menu: what each player carries, the room's storage, and where the cursors are. It is
   the part of the menu's state (Menu, below) that starts 0x10 bytes in; the game reaches it through the pointer
   D_0023BFBC, which init_in_game_menu sets. The item screen, the file list, the file reader and the storage box each
   use their own members. One layout for both games. Unknown members are named by offset; offsets count from the
   start of this struct, so add 0x10 for the place in Menu. */
typedef struct UiScreen {
    u8 unk0;                /* 0x0000 */
    u8 unk1;                /* 0x0001: set to 0 when the item screen or the box closes */
    u8 unk2[3];
    u8 sel;                 /* 0x0005: the player whose items are shown */
    u16 itemSpin;           /* 0x0006: the turn of the item's 3D picture: +0x100 each frame, 0x10000 a full turn */
    u8 unk8[0x11 - 8];
    u8 cursor;              /* 0x0011 */
    u8 slot;                /* 0x0012: the highlighted slot */
    u8 unk13;
    u8 players[4];          /* 0x0014: the players in the list (0xFF: none) */
    u8 unk18[0x20 - 0x18];
    InvCell items[4][12];   /* 0x0020: each player's pockets (0x720 bytes a player) */
    InvCell unk1CA0;        /* 0x1CA0: the cell the screen picks for the local player */
    InvCell storage[32];    /* 0x1D38: the room's storage slots; the first is the one drawn for the local player */
    u8 step;                /* 0x3038: the screen's step */
    u8 unk3039;
    u8 unk303A;             /* 0x303A */
    u8 unk303B;             /* 0x303B: 3 or 2 while the screen mode changes (reset_item_screen_marks) */
    u8 actionRow;           /* 0x303C: the row the cursor is on in the list of things to do with an item */
    u8 questionCursor;      /* 0x303D: the answer the cursor is on in a two-answer question: 0 the first, 1 the
                               second (up and down move it) */
    u8 unk303E;
    u8 unk303F;             /* 0x303F */
    u8 *selectedRecord;     /* 0x3040: the selected cell's record (its text at +8) */
    s16 unk3044;            /* 0x3044 */
    s16 unk3046;            /* 0x3046 */
    s16 unk3048;            /* 0x3048 */
    u8 unk304A[2];
    u16 storageCursor[4];   /* 0x304C: (storage box) the selected item per player */
    u8 unk3054[0x306A - 0x3054];
    u8 canTake;             /* 0x306A: whether the item to be picked up fits where the cursor is */
    u8 unk306B;             /* 0x306B */
    u8 unk306C[2];
    s8 unk306E;             /* 0x306E */
    u8 unk306F[2];
    u8 unk3071;             /* 0x3071 */
    u8 unk3072;
    u8 unk3073;             /* 0x3073 */
    s8 unk3074;             /* 0x3074 */
    s8 unk3075;             /* 0x3075 */
    u8 row;                 /* 0x3076: (lists) the selected row of the visible window (0 to 5) */
    u8 unk3077;             /* 0x3077 */
    s16 fileCount;          /* 0x3078: how many files the room has (count_found_files) */
    s16 entryCount;         /* 0x307A: (lists) the number of entries */
    s16 scroll;             /* 0x307C: (lists) the first entry of the visible window */
    u8 pageCount;           /* 0x307E: (file reader) the pages of the open file */
    u8 page;                /* 0x307F: (file reader) the page being read */
    u8 title[0x3100 - 0x3080];  /* 0x3080: (file reader) the open file's title */
    s32 *pages;             /* 0x3100: (file reader) start offsets of the file's pages in the text bank */
    u8 *bankEnd;            /* 0x3104: (file reader) end of the text bank */
    u8 unk3108;             /* 0x3108 */
    u8 itemCursor[4];       /* 0x3109: per player, the item cursor */
    u8 unk310D;             /* 0x310D */
    char names[4][10];      /* 0x310E: per player, the name shown over the pockets */
    u8 unk3136[2];
} UiScreen;                 /* 0x3138 bytes */

/* Everything the in-game menu remembers while it is open (D_00720BE0): which page is shown and what step it is at, the
   item lists, the map, this frame's buttons and sticks, the menu's pictures and its short message. Each page of the
   menu (items, map, files, options, the suspend question) uses the first bytes in its own way; a byte with two uses
   has a name for each. init_in_game_menu clears all of it when a game starts. One layout for both games. */
typedef struct Menu {
    u8 step;                /* 0x0000: the step the shown page is at (each page counts its own steps) */
    union {                 /* 0x0001 */
        u8 part;            /* item page: the part of the page that has the controls */
        u8 row;             /* options page: 0 to 7 settings, 8 reset to defaults, 9 the quit question, 10 leave,
                               11 closing */
        u8 suspendChoice;   /* suspend question: the answer under the cursor, 0 yes and 1 no */
    };
    union {                 /* 0x0002 */
        u8 partStep;        /* item page: the step of that part: 0, 2 its cursor, 1, 3 an item */
        u8 phase;           /* options page: 0 browsing, 1 answering the quit question, else the closing countdown */
    };
    u8 choice;              /* 0x0003: options page: the quit answer under the cursor, 0 leave and 1 stay */
    u8 open;                /* 0x0004: which page is open: 0 none, 1 the items, 2 the map (also gOpenMenuPage) */
    u8 listKind;            /* 0x0005: which item list the cursor is in (also gItemListKind) */
    u8 unk6[0x10 - 6];
    UiScreen ui;            /* 0x0010: the item lists; D_0023BFBC points here */
    MapView map;            /* 0x3148: the opened map; gMapDefinition points here */
    u8 unk32BC[4];
    u16 pressed;            /* 0x32C0: buttons that went down this frame */
    u16 held;               /* 0x32C2: buttons that are down (the two the button setting swaps already swapped) */
    u16 repeat;             /* 0x32C4: buttons that went down, or have been held long enough to count again */
    s16 rx;                 /* 0x32C6: right stick, sideways */
    s16 lx;                 /* 0x32C8: left stick, sideways */
    s16 ry;                 /* 0x32CA: right stick, up and down */
    s16 ly;                 /* 0x32CC: left stick, up and down */
    u16 rmag;               /* 0x32CE: how far the right stick is pushed */
    u16 lmag;               /* 0x32D0: how far the left stick is pushed */
    u8 unk32D2[2];
    u32 tex[4];             /* 0x32D4: the menu's four loaded pictures (texture handles) */
    u8 unk32E4[0x3300 - 0x32E4];
    s32 messageTimer;       /* 0x3300: frames the short message stays on screen */
    char message[0x33B4 - 0x3304];  /* 0x3304: the short message under the item lists */
    u8 itemModelShown;      /* 0x33B4: whether the turning model of an item is shown (also D_00723F94) */
    u8 drawRegistered;      /* 0x33B5: whether the menu's drawing is hooked into the frame (also D_00723F95) */
    u8 canCombine;          /* 0x33B6: whether the item to be picked up combines with the one the cursor is on */
    u8 answer;              /* 0x33B7: the answer chosen to a question: 0 or 1 */
    u8 cellListKind;        /* 0x33B8: (also D_00723F98) */
    u8 unk33B9;
    u8 itemRow;             /* 0x33BA: the row of the carried items the cursor is on */
    u8 unk33BB;
    u8 boxRow;              /* 0x33BC: item box: the row the cursor is on (also D_00723F9C) */
    u8 boxItem;             /* 0x33BD: item box: the carried item the cursor is on */
    u8 page;                /* 0x33BE: the page shown: 0, 1 or 2 */
    u8 lastPage;            /* 0x33BF: the page shown before this one */
    u8 changePage;          /* 0x33C0: set by the page buttons: MENU_PAGE_NEXT or MENU_PAGE_PREVIOUS */
    u8 autosave;            /* 0x33C1: suspend question: gAutosaveOn when the save started */
    u8 unk33C2[0x3444 - 0x33C2];
} Menu;                     /* 0x3444 bytes */

extern Menu D_00720BE0;

/* Menu.changePage: which way the page buttons asked to go (cycle_ui_subpage acts on it and clears it). */
#define MENU_PAGE_NEXT 1
#define MENU_PAGE_PREVIOUS 2

/* The steps of the menu's two list pages, the special items and the files (Menu.step). */
enum MenuListStep {
    MENULIST_STEP_SET_UP = 0,   /* the highlight goes to the first row */
    MENULIST_STEP_WAIT = 1,     /* the list is empty */
    MENULIST_STEP_BROWSE = 2,   /* the player moves the highlight */
    MENULIST_STEP_SHOWN = 3     /* the chosen entry is shown by itself */
};

/* A list page shows six rows; this is the bottom one (UiScreen.row counts from 0). */
#define MENULIST_LAST_ROW 5

/* How many special items the list would hold with the leftover "show all" switch on. */
#define SPECIAL_ITEM_TOTAL 0x104

#endif

#else
/* BOTH GAMES | include > inventory_ui_screen.h */
#ifndef INVENTORY_UI_SCREEN_H
#define INVENTORY_UI_SCREEN_H

#include "common.h"
#include "menu_ver.h"

/* One cell of an item list on the inventory screen (stride 0x98): a player's pocket or a room storage slot. */
typedef struct InvCell {
    u8 present;         /* 0x00: 0 for an empty cell */
    u8 id;              /* 0x01: the item */
    u16 content;        /* 0x02: what the item holds (its ammo or a file's number) */
    s16 count;          /* 0x04: the quantity */
    s16 unk6;
    char name[0x40];    /* 0x08 */
    s32 flags;          /* 0x48: item_shows_count reads them */
    u8 itemId;          /* 0x4C: the item's type */
    union {
        u8 unk4D[2];
        struct {
            u8 fromScene; /* 0x4D: a room's own item, named by the room's scene record */
            u8 unk4E;
        };
    };
    s8 unk4F;           /* 0x4F */
    u8 unk50[4];
    char text[0x40 + INVCELL_EXTRA]; /* 0x54: what the item is */
    u8 *icon;           /* 0x94: its icon's record */
} InvCell;

/* The in-game menu's state, reached through D_0023BFBC (File 2's own files call it D_0023BFBC; the game's code addresses
   it through $gp). The item screen, the file list, the file reader and the storage box each use their own part of it.
   One layout for both games: every member below is read or written at the same offset by code built for both games,
   or by code of one game whose members do not overlap another's. Unknown members are named by offset. */
typedef struct UiScreen {
    union {
        u8 unk0[4];
        struct {
            u8 unk0_b;
            u8 part;
            u8 partStep;
            u8 unk3;
        };
    };
    u8 open;                /* 0x0004 */
    u8 sel;                 /* 0x0005: the player whose items are shown */
    u16 unk6;               /* 0x0006: grows by 0x100 each time the player list is rebuilt */
    u8 unk8[0x11 - 8];
    u8 cursor;              /* 0x0011 */
    u8 slot;                /* 0x0012: the highlighted slot */
    u8 unk13;
    u8 players[4];          /* 0x0014: the players in the list (0xFF: none) */
    u8 unk18[0x20 - 0x18];
    InvCell items[4][12];   /* 0x0020: each player's pockets (0x720 bytes a player) */
    InvCell unk1CA0;        /* 0x1CA0: the cell the screen picks for the local player */
    InvCell storage[32];    /* 0x1D38: the room's storage slots; the first is the one drawn for the local player */
    u8 step;                /* 0x3038: the screen's step */
    u8 unk3039;
    u8 unk303A;             /* 0x303A */
    u8 unk303B;             /* 0x303B: 3 or 2 while the screen mode changes (reset_item_screen_marks) */
    u8 unk303C;             /* 0x303C */
    u8 unk303D;             /* 0x303D */
    u8 unk303E;
    u8 unk303F;             /* 0x303F */
    u8 *selectedRecord;     /* 0x3040: the selected cell's record (its text at +8) */
    s16 unk3044;            /* 0x3044 */
    s16 unk3046;            /* 0x3046 */
    s16 unk3048;            /* 0x3048 */
    u8 unk304A[2];
    u16 storageCursor[4];   /* 0x304C: (storage box) the selected item per player */
    u8 unk3054[0x306A - 0x3054];
    u8 canTake;             /* 0x306A: whether the item to be picked up fits where the cursor is */
    u8 unk306B;             /* 0x306B */
    u8 unk306C[2];
    s8 unk306E;             /* 0x306E */
    u8 unk306F[2];
    u8 unk3071;             /* 0x3071 */
    u8 unk3072;
    u8 unk3073;             /* 0x3073 */
    union {
        u8 unk3074[4];
        struct {
            s8 unk3074_b;
            s8 unk3075;
            u8 row;
            u8 unk3077;
        };
    };             /* 0x3077 */
    s16 fileCount;          /* 0x3078: how many files the room has (count_found_files) */
    s16 entryCount;         /* 0x307A: (lists) the number of entries */
    s16 scroll;             /* 0x307C: (lists) the first entry of the visible window */
    u8 pageCount;           /* 0x307E: (file reader) the pages of the open file */
    u8 page;                /* 0x307F: (file reader) the page being read */
    u8 title[0x3100 - 0x3080];  /* 0x3080: (file reader) the open file's title */
    s32 *pages;             /* 0x3100: (file reader) start offsets of the file's pages in the text bank */
    u8 *bankEnd;            /* 0x3104: (file reader) end of the text bank */
    u8 unk3108;             /* 0x3108 */
    union { u8 itemCursor[4]; u8 unk3109[4]; }; /* 0x3109: per player, the item cursor */
    u8 unk310D;             /* 0x310D */
    u8 unk310E[0x32C0 - 0x310E];
    u16 pad;                /* 0x32C0: buttons pressed */
    u16 held;               /* 0x32C2 */
    u16 repeat;             /* 0x32C4 */
    u8 unk32C6[0x33B6 - 0x32C6];
    u8 canCombine;          /* 0x33B6: whether the item to be picked up combines with the one the cursor is on */
    u8 answer;              /* 0x33B7: the answer chosen: 0 or 1 */
    u8 unk33B8[2];
    u8 itemRow;             /* 0x33BA: the row of the carried items the cursor is on */
    u8 unk33BB;
    u8 boxRow;              /* 0x33BC: (item box) the row the cursor is on */
    u8 boxItem;             /* 0x33BD: (item box) the carried item it is on */
    u8 unk33BE[2];
    u8 changePage;          /* 0x33C0: 1 to go to the page before, 2 to the one after */
} UiScreen;

extern UiScreen *D_0023BFBC;

#endif

#endif
