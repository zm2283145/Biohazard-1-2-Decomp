/* BOTH GAMES | include > menus_title_screen_types.h */
#ifndef MENUS_TITLE_SCREEN_TYPES_H
#define MENUS_TITLE_SCREEN_TYPES_H

#include "common.h"
#include "demoui.h"
#include "sprite2d.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 unk4;
} PageWork;

typedef struct {
    s8 state;           /* 0x00 */
    s8 sub;             /* 0x01 */
    s8 step;            /* 0x02 */
    s8 unk3;            /* 0x03 */
    s8 unk4;            /* 0x04 */
    u8 unk5;
    s8 unk6;            /* 0x06 */
    u8 unk7;
    s16 timer;           /* 0x08: timer */
    s16 unkA;           /* 0x0A */
    u8 cursor;            /* 0x0C */
    u8 subSel;          /* 0x0D: the costume (or extra character) picked for the character at the cursor */
    u8 rowSel;          /* 0x0E: the row picked on the difficulty and partner screens (difficulty: gBootInfo[2]) */
    u8 rows;            /* 0x0F: how many rows that screen shows (2, more when unlocked) */
    s32 tex[16];        /* 0x10: texture handles (six from demo_com.tex) */
    u16 held;           /* 0x50 */
    u16 pressed;        /* 0x52 */
    u16 repeat;         /* 0x54: pressed or repeating */
    u16 heldStick;      /* 0x56: with the left stick as the d-pad */
    u16 pressedStick;   /* 0x58 */
    u16 any;            /* 0x5A */
    s32 skip;           /* 0x5C: start was pressed */
    s32 pulsePhase;          /* 0x60 */
    s32 chosenEntry;          /* 0x64 */
    s32 savedChoice;          /* 0x68 */
    s32 unk6C;          /* 0x6C */
    s32 launch;         /* 0x70: set to start the chosen game at the end of the frame (start_chosen_game) */
#ifdef VERSION_F2
    u8 visible[16];     /* 0x74: menu pictures shown */
    s32 itemTex[16];    /* 0x84: their textures */
#else
    u8 visible[13];     /* 0x74: menu pictures shown */
    u8 unk81[3];
    s32 itemTex[13];    /* 0x84: their textures */
    u8 unkB8[0xC];
#endif
    Sprite2D items[10]; /* 0xC4: 0 background, 1 frame, 2 flash, 3 logo, 4.. the menu entries */
    u8 unk18C[0x204 - 0x18C];
    s16 sel;            /* 0x204: entry being highlighted */
    s16 blink;          /* 0x206 */
    u8 unk208[4];
    s32 entryCount;     /* 0x20C: entries on the main menu: 5, or 6 with the hard disk install */
    s32 demo;           /* 0x210: attract movie to play next */
    u8 unk214[0x224 - 0x214];
#ifdef VERSION_F2
    s8 f2_unk224[4];    /* File 2's is 0x228 bytes (0x225: Title_CheckButtonCode's step) */
#endif
} TitleWork;

typedef struct {
    u8 unk0[4];
#ifdef VERSION_F2
    TitleWork *title;   /* 0x04: File 2 only; its fields sit 4 higher from here, 0x24 from elems, 0x138 from anim
                           and 0x140 from items */
#endif
    s8 state;           /* 0x04 */
    s8 sel;             /* 0x05: yes/no */
    s8 sub;             /* 0x06 */
    s8 unk7;            /* 0x07 */
    u16 held;           /* 0x08 */
    u16 pressed;        /* 0x0A */
    u16 nav;            /* 0x0C: pressed or repeating */
    u8 unkE[2];
    s32 timer;          /* 0x10 */
    u8 unk14[0xC];
    s32 timer2;         /* 0x20 */
    s32 unk24;
    s32 shown[35];      /* 0x28 */
    s32 unkB4;
    s32 file[35];       /* 0xB8: the save files listed (-1: none) */
    s32 score[35];      /* 0x144: capped at 9999 */
    s32 scenarioNo[35]; /* 0x1D0: the scenario number of each listed file (-1: none) */
    s32 files;          /* 0x25C */
    s32 cur;            /* 0x260 */
    f32 fx[35];         /* 0x264: the wheel's turn */
    f32 tx[35];         /* 0x2F0 */
    s32 angle[35];      /* 0x37C */
    s32 speed[35];      /* 0x408 */
    f32 dx[35];         /* 0x494 */
    f32 dh[35];         /* 0x520 */
    f32 dw[35];         /* 0x5AC */
    f32 dy[35];         /* 0x638 */
    u8 unk6C4[0x750 - 0x6C4];
    s32 order[35];      /* 0x750: the files' places on the wheel */
    s32 order2[35];     /* 0x7DC: during a turn */
    u8 unk868[0x8F4 - 0x868];
    s32 tex[0x1B];      /* 0x8F4: select.tex pictures */
    u8 unk960[0x974 - 0x960];
#ifdef VERSION_F2
    u8 f2_unk974[0x20];
#endif
    UiElem elems[283];  /* 0x974 */
    u8 unk590C[0x7574 - 0x590C];
    s32 extraCount;     /* 0x7574: extra characters unlocked (File 2: 0x7598, the opened unlock files) */
#ifdef VERSION_F2
    s32 f2_unk759C;     /* 0x759C */
#endif
    s32 extras[0x80];   /* 0x7578 (File 2: 0x75A0) */
    u8 unk7778[0x77A0 - 0x7778];
#ifdef VERSION_F2
    u8 f2_unk77C8[4];
    s32 wheel[10];      /* 0x77CC: the wheel entries' places (File 2's wheel has up to ten) */
    f32 cfx[10];        /* 0x77F4: the wheel's turn */
    f32 ctx[10];        /* 0x781C */
    s32 cangle[10];     /* 0x7844 */
    f32 cshown[10];     /* 0x786C: cfx as a whole number, where each entry is drawn */
    s32 cspeed[10];     /* 0x7894 */
    f32 cdx[10];        /* 0x78BC */
    s32 cnear[10];      /* 0x78E4: the entry's move is shorter than 100 */
    s32 wheelCount;     /* 0x790C: entries on the wheel */
    s32 frames;         /* 0x7910 */
    s32 costume[8][8];  /* 0x7914: costumes available, per character (-1 ends the list) */
    s32 costumes[8];    /* 0x7A14 */
#else
    s32 wheel[9];       /* 0x77A0: the characters' places */
    f32 cfx[9];         /* 0x77C4: the wheel's turn */
    f32 ctx[9];         /* 0x77E8 */
    s32 cangle[9];      /* 0x780C */
    s32 cspeed[9];      /* 0x7830 */
    f32 cdx[9];         /* 0x7854 */
    s32 frames;         /* 0x7878 */
    s32 costume[8][3];  /* 0x787C: costumes available, per character */
    s32 costumes[8];    /* 0x78DC */
#endif
    s32 anim[8];        /* 0x78FC: the difficulty/scenario screens' pictures: 1 coming in, 2 going out */
    f32 open[8];        /* 0x791C: how far each is in, 0..1 */
    s32 blink2;         /* 0x793C */
    s32 back;           /* 0x7940: came back from the next step */
#ifdef VERSION_F2
    s32 back2;          /* 0x7A7C: as back, for the second character's pick */
    s32 back3;          /* 0x7A80: as back, for the third character's pick */
#endif
    s8 items[35][64];   /* 0x7944 (File 2: 0x7A84) */
    u8 unk8204[0x8290 - 0x8204];
    s32 itemCount[35];  /* 0x8290 (File 2: 0x83D0) */
    s16 itemBarHeight[35]; /* 0x831C: the item list's scroll bar height, per file (0: no bar) */
    s16 itemBarStep[35];  /* 0x8362: how far the bar moves per line scrolled */
#ifdef VERSION_F2
    s16 extraBarHeight[35]; /* File 2: the second item list's bar, as itemBarHeight and itemBarStep */
    s16 extraBarStep[35];
#endif
    s32 scroll;         /* 0x83A8: item list scroll (File 2: 0x8574) */
    s32 eventsFoundPercent[35];    /* 0x83AC: per file, the percentage of its events found */
    u8 costumeSlotUsed[35][8]; /* 0x8438: per file, which of its eight costume slots hold anything */
    s32 titleCursor;    /* 0x8550: the title cursor, kept while the lists are rebuilt */
    s32 bootFlags;      /* 0x8554: gBootInfo.flags, kept while the lists are rebuilt */
    s32 movieTimer;     /* 0x8558 */
    s32 movieStep;      /* 0x855C */
    s32 idle;           /* 0x8560 */
    s32 moviePlaying;   /* 0x8564: background movie (2: stopped for the restart) */
    s16 blink;          /* 0x8568 */
    u8 unk856A[2];
    s32 saveTex;        /* 0x856C: save.tm2 */
#ifdef VERSION_F2
    s32 f2_unk873C;         /* 0x873C */
    s32 pickList[8][0x20];  /* 0x8740: File 2's ids picked so far, per row (-1: free) */
    s32 pickCount[8];       /* 0x8B40 */
    s32 f2_unk8B60;         /* 0x8B60: entries in the row the extra-entry step moves along */
    s32 f2_unk8B64;         /* 0x8B64: which of the three picks the extra-entry step is for (0 to 2) */
    s32 pickPlace[3];       /* 0x8B68: the wheel place picked for each of the three characters */
    s32 pickRow[3];         /* 0x8B74: and the costume row picked with it */
    s32 extraEntry;         /* 0x8B80: the wheel place of the extra entry, or -1 */
    u8 f2_unk8B84[8];
    s32 extraItems[35][60]; /* 0x8B8C: File 2's second item list, message ids per file (-1 ends it) */
    s32 extraItemCount[35]; /* 0xAC5C */
    s32 extraScroll;    /* 0xACE8: its scroll */
    s32 f2_unkACEC;
    s32 f2_unkACF0;     /* 0xACF0: the partner step goes on to state 0xD instead of starting the game */
    s32 f2_unkACF4;
    s32 f2_unkACF8;
    u8 f2_unkACFC[4];
#endif
} SelectWork;           /* 0x8570 (File 2: 0xAD00) */

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[2];
    s16 unk6;
    s16 unk8;
    s16 unkA;
#ifdef VERSION_F2
    u8 f2_unkC[8];      /* File 2: the saved options are at 0x14 */
#endif
    u8 sound;           /* 0x0C: the options the demo saved (Title_RestoreDemoOptions puts them back) */
    u8 bgmVol;          /* 0x0D */
    u8 seVol;           /* 0x0E */
    u8 unk2C;           /* 0x0F: Options.unk2C */
    u8 vibration;       /* 0x10 */
    u8 brightness;      /* 0x11 */
    s8 adjustX;         /* 0x12 */
    s8 adjustY;         /* 0x13 */
    u8 unk14[4];
    s32 tex2;           /* 0x18: copies of the title's textures 2 and 3 */
    s32 tex3;           /* 0x1C */
    s32 unk20;          /* 0x20: the sliding puzzle's picture */
#ifdef VERSION_F2
    s32 f2_pics[3];     /* File 2: unk20 and these hold the task's textures 5 to 8 */
    u8 unk24[0x58 - 0x30];
#else
    u8 unk24[0x58 - 0x24];
#endif
    s32 state;          /* 0x58: the puzzle's step (run_sliding_puzzle) */
    s32 wait;           /* 0x5C */
    s32 frame;          /* 0x60: the corner's frame shows */
    s32 picture;        /* 0x64: which of the nine */
    s32 five;           /* 0x68: a 5 by 5 grid of 32 pixel tiles (else 4 by 4 of 40) */
    s32 n;              /* 0x6C: tiles a side */
    s32 home[5][5];     /* 0x70: the solved grid */
    s32 grid[5][5];     /* 0xD4: per cell, its tile (-1: the hole) */
    s16 u;              /* 0x138: the picture's corner in the texture */
    s16 v;              /* 0x13A */
    u8 unk13C[0x188 - 0x13C];
#ifdef VERSION_F2
    u8 f2_unk188[0x198 - 0x190];    /* File 2's offsets from here */
    s32 hits0;                      /* 0x198: Records_GetClearRate(0), here func_350660 */
    s32 hits1;                      /* 0x19C: the same for 1 */
    s32 perShot0;                   /* 0x1A0: Records_GetAverageVirusPercent(0), here func_350B80 */
    s32 perShot1;                   /* 0x1A4: the same for 1 */
    u8 f2_unk1A8[0x624 - 0x1A8];
#endif
} DemoWork;             /* 0x188; File 2: 0x624 */

typedef struct {
    u8 unk0[4];
    s32 room;               /* 0x04 */
    s16 movie;              /* 0x08 */
    s16 scene;              /* 0x0A */
    s8 *voices;             /* 0x0C: id, two numbers; id 0x63 is Movie_QueueContinue */
    s8 *tracks;             /* 0x10 */
} DemoCut;                  /* 0x14 */

/* File 2's mode list step (step_main_menu_list) reads the title task and the select work through these. */
typedef struct {
    u8 unk0[0xE];
    u8 cursor;              /* 0xE */
    u8 count;               /* 0xF: entries in the list */
} ModeListTask;

typedef struct {
    u8 unk0[8];
    s8 screen;              /* 0x8 */
    s8 step;                /* 0x9 */
    u8 unkA[4];
    u16 pressed;            /* 0xE */
    u16 nav;                /* 0x10: pressed or repeating */
    u8 unk12[0x24 - 0x12];
    s32 wait;               /* 0x24 */
    s32 confirmed;          /* 0x28 */
    u8 unk2C[0x998 - 0x2C];
    UiElem elems[0x108];    /* 0x998 */
    u8 unk53D8[0x7A34 - 0x53D8];
    s32 anim[0x14];         /* 0x7A34 */
    u8 unk7A84[0xACEC - 0x7A84];
    s32 unkACEC;            /* 0xACEC */
    s32 unkACF0;            /* 0xACF0 */
    s32 unkACF4;
    s32 unkACF8;            /* 0xACF8 */
} ModeListWork;

#endif
