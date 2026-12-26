#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > menus_collection_types.h */
#ifndef MENUS_COLLECTION_TYPES_H
#define MENUS_COLLECTION_TYPES_H

#include "common.h"
#include "demoui.h"

typedef struct {
    s32 base;               /* 0x00 */
    s32 n;                  /* 0x04 */
    s32 unk8;
    s32 unkC;
    u8 *rec;                /* 0x10 */
} PackTable;

typedef struct {
    u16 unk0;
    u16 n;                  /* 0x2 */
    u16 unk4;
    s16 id;                 /* 0x6 */
} UnlockItem;

typedef struct {
    u16 id;
    u16 unk2;
} RecordLine;

typedef struct {
    s16 x;
    s16 y;
} MenuPos;

typedef struct {
    s16 x;
    s16 y;
} PagePos;

/* A record's pictures (gSoundTracks by its id): its pages and each page's picture. */
typedef struct {
    s16 pages;              /* 0x0 */
    s16 moves;              /* 0x2: 0 the first page is shown by itself */
    s16 pic[1];             /* 0x4 */
} RecordPics;

typedef struct {
    s16 page;
    s16 unk2;
} RecordPage;

typedef struct {
    u16 x, y, w, h;
} MenuRect;

/* A record's pages (14 bytes). */
typedef struct {
    s16 id;             /* the picture (gPictureSprites) */
    s16 n;              /* its sprites */
} PagePic;

typedef struct {
    u16 count;          /* 0x0: pages */
    PagePic page[3];    /* 0x2 */
} RecordPages;          /* 0xE */

/* The records' list window's lists (0x7A bytes each). */
typedef struct {
    s16 n;
    s16 id[0x3C];
} RecordList;

/* The groups shown (0x7A bytes each; gMovieGroupLists views them from count). */
typedef struct {
    s16 id;                 /* 0x0: -1 free */
    s16 count;              /* 0x2 */
    s16 line[0x3B];         /* 0x4 */
} RecordGroup;

/* A box of the menu's background: what to draw, its place and its size. */
typedef struct {
    s16 v[3];
    s16 x;                  /* 0x6 */
    s16 y;                  /* 0x8 */
    s16 w;                  /* 0xA */
    s16 h;                  /* 0xC */
} MenuBox;

/* The subtitle files added to others. */
typedef struct {
    s32 b;
    s32 c;
    s32 d;                  /* -1: the movie's own */
} SubtitleAdd;

typedef struct {
    u8 unk0[0x14];
    u8 sound;               /* 0x14 */
    u8 bgmVol;              /* 0x15 */
    u8 seVol;               /* 0x16 */
    u8 unk2C;               /* 0x17 */
    u8 vibration;           /* 0x18 */
    u8 brightness;          /* 0x19 */
    s8 adjustX;             /* 0x1A */
    s8 adjustY;             /* 0x1B */
    s8 unk3D;               /* 0x1C */
} SavedOptions;

typedef struct {
    u8 unk0[8];
    s8 state;               /* 0x8 */
    u8 unk9;
    s8 back;                /* 0xA: nonzero steps to the previous row or entry */
    s8 wrapped;             /* 0xB: set when an entry moves around the end */
    u8 unkC[0x14 - 0xC];
    s32 unk14;              /* 0x14 */
    u8 unk18[0x2D98 - 0x18];
    UiElem elems[0x1A];     /* 0x2D98 */
    u8 unk34E8[0x759C - 0x34E8];
    s32 unk759C;            /* 0x759C */
    u8 unk75A0[0x77CC - 0x75A0];
    s32 place[10];          /* 0x77CC: each entry's place on the wheel */
    f32 from[10];           /* 0x77F4: where its move starts */
    f32 to[10];             /* 0x781C: and ends */
    s32 phase[10];          /* 0x7844: each move's easing angle */
    f32 angle[10];          /* 0x786C */
    s32 phaseStep[10];      /* 0x7894 */
    f32 step[10];           /* 0x78BC: per frame */
    s32 near[10];           /* 0x78E4: the move is shorter than 100 */
    s32 n;                  /* 0x790C: entries */
    s32 unk7910;            /* 0x7910 */
    u8 unk7914[0x8B40 - 0x7914];
    s32 count[8];           /* 0x8B40: as PickWork's */
    s32 shown;              /* 0x8B60: the row's count on show */
    u8 unk8B64[0xACF4 - 0x8B64];
    s32 unkACF4;            /* 0xACF4: as RowsWork's */
} WheelListWork;

/* The task as the wheel functions read it: the entry at the cursor and the costume picked. */
typedef struct {
    u8 unk0[0xC];
    u8 first;               /* 0xC */
    u8 unkD;                /* 0xD */
} WheelState;

typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x20 - 6];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[4];
    s32 unk34;
    u8 unk38[0x60 - 0x38];
    s32 unk60;
    u8 unk64[4];
    s32 unk68;
    u8 unk6C[0x15C - 0x6C];
    s32 wait;           /* 0x15C */
    u8 unk160[0x624 - 0x160];
} PageMenu;

typedef struct {
    s16 v[6];
} Item12;

/* A text's place and width. */
typedef struct {
    s16 x, y, w;
} TextSpan;

/* A player's record counts in the system save (0x964 apart). */
typedef struct {
    u16 count[6];
    u8 unkC[0x964 - 0xC];
} PlayCounts;

typedef struct {
    u16 x, y, w, h;
} UiBox;

/* A movie the shop plays (gShopMovieScenes, five bytes each): its scenario group, then the four numbers that
   MovieSubtitles_Start and start_recorded_scene take. */
typedef struct {
    s8 group;
    u8 a, b, c, d;
} ShopShow;

/* The choice screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0;
    u8 chosen;              /* 0x1: sel's box is lit */
    u8 unk2[2];
    u16 sel;                /* 0x4 */
    u8 unk6[0x170 - 6];
    s32 nChoices;           /* 0x170 */
    s32 other;              /* 0x174: the second layout */
} ChoiceWork;

typedef struct {
    s32 tex;            /* 0x0: its texture (rescache id - 0x2600) */
    u16 u, v, w, h;     /* 0x4 */
} MenuFont;             /* 0xC */

typedef struct {
    s16 id;             /* 0x0: the picture (font entry) */
    s8 kind;            /* 0x2: 0 a picture, else a filled box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
    s16 w;              /* 0x8 */
    s16 h;              /* 0xA */
} MenuText;             /* 0xC */

typedef struct {
    u8 unk0[4];
    u16 pick;           /* 0x04: the records menu's line */
    u8 unk6[0x18 - 6];
    s32 tex[0x10];      /* 0x18 */
    s32 unk58;          /* 0x58 */
    u8 unk5C[4];
    s32 unk60;          /* 0x60 */
    u8 unk64[0x154 - 0x64];
    s32 wait;           /* 0x154: frames left */
    u8 unk158[4];
    s32 unk15C;         /* 0x15C */
} MenuWork;

/* An entry of the records lists (0x14 bytes). */
typedef struct {
    s8 who;             /* 0x00: -1: all three */
    u8 unk1;
    u16 bit;            /* 0x02: its flag */
    s32 cost;           /* 0x04: the points to buy it */
    u8 unk8[0x10 - 8];
    u16 id;             /* 0x10 */
    u8 unk12[2];
} RecordEntry;

/* The sound screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[3];
    u16 line;               /* 0x6 */
    u8 unk8[0x14 - 8];
    u8 sound;               /* 0x14 */
    u8 bgmVol;              /* 0x15 */
    u8 seVol;               /* 0x16 */
    u8 unk17[0x168 - 0x17];
    s32 timer;              /* 0x168 */
} SoundWork;

/* The files that unlock things (D_0035A080, id 999 ends them). */
typedef struct {
    u16 id;
    u8 unk2[0xA];
} UnlockFile;               /* 0xC */

/* A list's scroll bar for page kind (0-4): its line count (0x158), the bar's share of 200 (13 lines show) and
   its step per line. */
typedef struct {
    u8 unk0[0x158];
    s32 lines;          /* 0x158 */
    u8 unk15C[0x170 - 0x15C];
    f32 bar;            /* 0x170 */
    f32 step;           /* 0x174 */
} MenuList;

/* The records screens' view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0;
    u8 step;                /* 0x1 */
    u8 unk2[2];
    u16 kind;               /* 0x4: single play, network play or the third */
    u16 page;               /* 0x6: its category, 0 to 4 */
    u16 scroll;             /* 0x8: the first line shown */
    u8 unkA[0x158 - 0xA];
    s32 lines;              /* 0x158 */
} RecordsScreenWork;

/* The settings screens' view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 step;                /* 0x2 */
    u8 unk3;
    u8 unk4[2];
    u16 line;               /* 0x6: the picked line */
    u16 unk8;
    u16 unkA;
    u8 sound;               /* 0xC: mono or stereo */
    u8 bgmVol;              /* 0xD */
    u8 seVol;               /* 0xE */
    u8 padType;             /* 0xF: controller layout A to F */
    u8 vibration;           /* 0x10 */
    u8 brightness;          /* 0x11: being set */
    s8 adjustX;             /* 0x12: the screen position being set */
    s8 adjustY;             /* 0x13 */
    u8 savedBrightness;     /* 0x14: as it was on entry */
    u8 unk15;
    u8 unk16[0x15C - 0x16];
    s32 unk15C;             /* 0x15C */
    s32 timer;              /* 0x160: frames left in the step */
} SettingsScreenWork;

/* The options screen's work (gDemoWork, at the task's 0x224). */
typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x18 - 6];
    s32 unk18;          /* 0x18: the textures */
    s32 unk1C;
    s32 unk20;
    u8 unk24[0x154 - 0x24];
    s32 timer;          /* 0x154: frames left in the step */
    u8 unk158[4];
    s32 unk15C;
    u8 unk160[0x168 - 0x160];
    s32 itemCount;      /* 0x168: lines to pick from */
    s32 extended;       /* 0x16C: set when the longer list is shown */
    u8 unk170[0x17C - 0x170];
    s32 unk17C;         /* 0x17C: frames counted while unk15C is set (and flag 0x52 clear) */
    s32 unk180;
    u8 unk184[4];
} OptionWork;           /* 0x188 */

/* The records screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0;
    u8 step;                /* 0x1 */
    u8 unk2[2];
    u16 pick;               /* 0x4 */
    u16 unk6;
    u16 unk8;
    u8 unkA[0x160 - 0xA];
    s32 count;              /* 0x160 */
    u8 unk164[0x178 - 0x164];
    f32 knob;               /* 0x178 */
    f32 per;                /* 0x17C */
    u8 unk180[0x198 - 0x180];
    s32 unk198[2];          /* 0x198: per player */
    s32 unk1A0[2];          /* 0x1A0: per player */
    s32 unk1A8;
    s32 unk1AC;
    s32 list[0xB];          /* 0x1B0: the player's opened entries */
    s32 nList;              /* 0x1DC */
    s32 unk1E0;
    s32 unk1E4;
    u8 unk1E8[4];
    s32 nRows;              /* 0x1EC */
    s32 unk1F0;
    s32 unk1F4;
    u8 unk1F8[4];
    s32 rows[0x104];        /* 0x1FC: the items listed */
    u8 unk60C[4];
    s32 unk610;
    s32 unk614;
} RecordWork;

/* The sound settings screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[3];
    u16 line;               /* 0x6: the picked line */
    u8 unk8[0x17 - 8];
    u8 unk17;               /* 0x17: below 6 */
    u8 vibration;           /* 0x18 */
    u8 unk19[0x168 - 0x19];
    s32 timer;              /* 0x168 */
} SettingWork;

/* The save-data screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 yes;                 /* 0x3: which answer Card_SetUpScreenF2's question starts on */
    u8 unk4[2];
    u16 line;               /* 0x6: 0 and 1 ask, 2 the setting */
    u8 unk8[0x164 - 8];
    s32 unk164;             /* 0x164 */
    s32 timer;              /* 0x168 */
    u8 unk16C[0x190 - 0x16C];
    s32 unk190;             /* 0x190 */
} DataWork;

/* A yes/no step in the screen's work (gDemoWork). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 step;                /* 0x2 */
    u8 yes;                 /* 0x3 */
    u8 unk4[2];
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 unkC[0x164 - 0xC];
    s32 unk164;
    s32 timer;              /* 0x168 */
} ConfirmWork;

/* The brightness screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[0x19 - 3];
    u8 brightness;          /* 0x19: the value being set */
    u8 unk1A[0x1D - 0x1A];
    u8 previous;            /* 0x1D: the value on entry */
    u8 unk1E;
    u8 unk1F[0x164 - 0x1F];
    s32 unk164;             /* 0x164 */
    s32 timer;              /* 0x168 */
} BrightnessWork;

/* The screen position screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[0x1A - 3];
    s8 adjustX;             /* 0x1A */
    s8 adjustY;             /* 0x1B */
    u8 unk1C[0x164 - 0x1C];
    s32 unk164;             /* 0x164 */
    s32 timer;              /* 0x168 */
} AdjustWork;

typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x20 - 6];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    u8 unk38[0x15C - 0x38];
    s32 timer;          /* 0x15C: frames left in the step */
    u8 unk160[0x170 - 0x160];
    s32 itemCount;      /* 0x170: lines to pick from */
    s32 extended;       /* 0x174: set when the longer list is shown */
    u8 unk178[0x184 - 0x178];
    s32 unk184;
    s32 unk188;
    u8 unk18C[4];
    s32 unk190;
    s32 unk194;
} OptionMenu;

/* The brightness screen's view of gDemoWork. */
typedef struct {
    u8 unk0[0x19];
    u8 brightness;          /* 0x19: being set */
} BrightMenu;

/* The demo overlay's screen work (gDemoWork; File 1 0x0023BE40, File 2 0x0024B08C): each menu screen lays out its own
   work there, so it is one of these at a time. */
typedef union DemoScreenWork {
    MenuWork menu;
    MenuList list;
    RecordsScreenWork records;
    SettingsScreenWork settings;
    OptionWork option;
    SoundWork sound;
    ChoiceWork choice;
    SavedOptions saved;
    RecordWork record;
    SettingWork setting;
    DataWork data;
    ConfirmWork confirm;
    BrightnessWork brightness;
    AdjustWork adjust;
    PageMenu page;
    OptionMenu optionMenu;
    BrightMenu brightMenu;
} DemoScreenWork;

extern DemoScreenWork *gDemoWork;

#endif
#else
/* BOTH GAMES | include > menus_collection_types.h */
#ifndef MENUS_COLLECTION_TYPES_H
#define MENUS_COLLECTION_TYPES_H

#include "common.h"
#include "demoui.h"

typedef struct {
    s32 base;               /* 0x00 */
    s32 n;                  /* 0x04 */
    s32 unk8;
    s32 unkC;
    u8 *rec;                /* 0x10 */
} PackTable;

typedef struct {
    u16 unk0;
    u16 n;                  /* 0x2 */
    u16 unk4;
    s16 id;                 /* 0x6 */
} UnlockItem;

typedef struct {
    u16 id;
    u16 unk2;
} RecordLine;

typedef struct {
    s16 x;
    s16 y;
} MenuPos;

typedef struct {
    s16 x;
    s16 y;
} PagePos;

/* A record's pictures (gSoundTracks by its id): its pages and each page's picture. */
typedef struct {
    s16 pages;              /* 0x0 */
    s16 moves;              /* 0x2: 0 the first page is shown by itself */
    s16 pic[1];             /* 0x4 */
} RecordPics;

typedef struct {
    s16 page;
    s16 unk2;
} RecordPage;

typedef struct {
    u16 x, y, w, h;
} MenuRect;

/* A record's pages (14 bytes). */
typedef struct {
    s16 id;             /* the picture (gPictureSprites) */
    s16 n;              /* its sprites */
} PagePic;

typedef struct {
    u16 count;          /* 0x0: pages */
    PagePic page[3];    /* 0x2 */
} RecordPages;          /* 0xE */

/* The records' list window's lists (0x7A bytes each). */
typedef struct {
    s16 n;
    s16 id[0x3C];
} RecordList;

/* The groups shown (0x7A bytes each; gMovieGroupLists views them from count). */
typedef struct {
    s16 id;                 /* 0x0: -1 free */
    s16 count;              /* 0x2 */
    s16 line[0x3B];         /* 0x4 */
} RecordGroup;

/* A box of the menu's background: what to draw, its place and its size. */
typedef struct {
    s16 v[3];
    s16 x;                  /* 0x6 */
    s16 y;                  /* 0x8 */
    s16 w;                  /* 0xA */
    s16 h;                  /* 0xC */
} MenuBox;

/* The subtitle files added to others. */
typedef struct {
    s32 b;
    s32 c;
    s32 d;                  /* -1: the movie's own */
} SubtitleAdd;

typedef struct {
    u8 unk0[0x14];
    u8 sound;               /* 0x14 */
    u8 bgmVol;              /* 0x15 */
    u8 seVol;               /* 0x16 */
    u8 unk2C;               /* 0x17 */
    u8 vibration;           /* 0x18 */
    u8 brightness;          /* 0x19 */
    s8 adjustX;             /* 0x1A */
    s8 adjustY;             /* 0x1B */
    s8 unk3D;               /* 0x1C */
} SavedOptions;

typedef struct {
    u8 unk0[8];
    s8 state;               /* 0x8 */
    u8 unk9;
    s8 back;                /* 0xA: nonzero steps to the previous row or entry */
    s8 wrapped;             /* 0xB: set when an entry moves around the end */
    u8 unkC[0x14 - 0xC];
    s32 unk14;              /* 0x14 */
    u8 unk18[0x2D98 - 0x18];
    UiElem elems[0x1A];     /* 0x2D98 */
    u8 unk34E8[0x759C - 0x34E8];
    s32 unk759C;            /* 0x759C */
    u8 unk75A0[0x77CC - 0x75A0];
    s32 place[10];          /* 0x77CC: each entry's place on the wheel */
    f32 from[10];           /* 0x77F4: where its move starts */
    f32 to[10];             /* 0x781C: and ends */
    s32 phase[10];          /* 0x7844: each move's easing angle */
    f32 angle[10];          /* 0x786C */
    s32 phaseStep[10];      /* 0x7894 */
    f32 step[10];           /* 0x78BC: per frame */
    s32 near[10];           /* 0x78E4: the move is shorter than 100 */
    s32 n;                  /* 0x790C: entries */
    s32 unk7910;            /* 0x7910 */
    u8 unk7914[0x8B40 - 0x7914];
    s32 count[8];           /* 0x8B40: as PickWork's */
    s32 shown;              /* 0x8B60: the row's count on show */
    u8 unk8B64[0xACF4 - 0x8B64];
    s32 unkACF4;            /* 0xACF4: as RowsWork's */
} WheelListWork;

/* The task as the wheel functions read it: the entry at the cursor and the costume picked. */
typedef struct {
    u8 unk0[0xC];
    u8 first;               /* 0xC */
    u8 unkD;                /* 0xD */
} WheelState;

typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x20 - 6];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[4];
    s32 unk34;
    u8 unk38[0x60 - 0x38];
    s32 unk60;
    u8 unk64[4];
    s32 unk68;
    u8 unk6C[0x15C - 0x6C];
    s32 wait;           /* 0x15C */
    u8 unk160[0x624 - 0x160];
} PageMenu;

typedef struct {
    s16 v[6];
} Item12;

/* A text's place and width. */
typedef struct {
    s16 x, y, w;
} TextSpan;

/* A player's record counts in the system save (0x964 apart). */
typedef struct {
    u16 count[6];
    u8 unkC[0x964 - 0xC];
} PlayCounts;

typedef struct {
    u16 x, y, w, h;
} UiBox;

/* A movie the shop plays (gShopMovieScenes, five bytes each): its scenario group, then the four numbers that
   MovieSubtitles_Start and start_recorded_scene take. */
typedef struct {
    s8 group;
    u8 a, b, c, d;
} ShopShow;

/* The choice screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0;
    u8 chosen;              /* 0x1: sel's box is lit */
    u8 unk2[2];
    u16 sel;                /* 0x4 */
    u8 unk6[0x170 - 6];
    s32 nChoices;           /* 0x170 */
    s32 other;              /* 0x174: the second layout */
} ChoiceWork;

typedef struct {
    s32 tex;            /* 0x0: its texture (rescache id - 0x2600) */
    u16 u, v, w, h;     /* 0x4 */
} MenuFont;             /* 0xC */

typedef struct {
    s16 id;             /* 0x0: the picture (font entry) */
    s8 kind;            /* 0x2: 0 a picture, else a filled box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
    s16 w;              /* 0x8 */
    s16 h;              /* 0xA */
} MenuText;             /* 0xC */

typedef struct {
    u8 unk0[4];
    u16 pick;           /* 0x04: the records menu's line */
    u8 unk6[0x18 - 6];
    s32 tex[0x10];      /* 0x18 */
    s32 unk58;          /* 0x58 */
    u8 unk5C[4];
    s32 unk60;          /* 0x60 */
    u8 unk64[0x154 - 0x64];
    s32 wait;           /* 0x154: frames left */
    u8 unk158[4];
    s32 unk15C;         /* 0x15C */
} MenuWork;

/* An entry of the records lists (0x14 bytes). */
typedef struct {
    s8 who;             /* 0x00: -1: all three */
    u8 unk1;
    u16 bit;            /* 0x02: its flag */
    s32 cost;           /* 0x04: the points to buy it */
    u8 unk8[0x10 - 8];
    u16 id;             /* 0x10 */
    u8 unk12[2];
} RecordEntry;

/* The sound screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[3];
    u16 line;               /* 0x6 */
    u8 unk8[0x14 - 8];
    u8 sound;               /* 0x14 */
    u8 bgmVol;              /* 0x15 */
    u8 seVol;               /* 0x16 */
    u8 unk17[0x168 - 0x17];
    s32 timer;              /* 0x168 */
} SoundWork;

/* The files that unlock things (D_0035A080, id 999 ends them). */
typedef struct {
    u16 id;
    u8 unk2[0xA];
} UnlockFile;               /* 0xC */

/* A list's scroll bar for page kind (0-4): its line count (0x158), the bar's share of 200 (13 lines show) and
   its step per line. */
typedef struct {
    u8 unk0[0x158];
    s32 lines;          /* 0x158 */
    u8 unk15C[0x170 - 0x15C];
    f32 bar;            /* 0x170 */
    f32 step;           /* 0x174 */
} MenuList;

/* The records screens' view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0;
    u8 step;                /* 0x1 */
    u8 unk2[2];
    u16 kind;               /* 0x4: single play, network play or the third */
    u16 page;               /* 0x6: its category, 0 to 4 */
    u16 scroll;             /* 0x8: the first line shown */
    u8 unkA[0x158 - 0xA];
    s32 lines;              /* 0x158 */
} RecordsScreenWork;

/* The settings screens' view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 step;                /* 0x2 */
    u8 unk3;
    u8 unk4[2];
    u16 line;               /* 0x6: the picked line */
    u16 unk8;
    u16 unkA;
    u8 sound;               /* 0xC: mono or stereo */
    u8 bgmVol;              /* 0xD */
    u8 seVol;               /* 0xE */
    u8 padType;             /* 0xF: controller layout A to F */
    u8 vibration;           /* 0x10 */
    u8 brightness;          /* 0x11: being set */
    s8 adjustX;             /* 0x12: the screen position being set */
    s8 adjustY;             /* 0x13 */
    u8 savedBrightness;     /* 0x14: as it was on entry */
    u8 unk15;
    u8 unk16[0x15C - 0x16];
    s32 unk15C;             /* 0x15C */
    s32 timer;              /* 0x160: frames left in the step */
} SettingsScreenWork;

/* The options screen's work (gDemoWork, at the task's 0x224). */
typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x18 - 6];
    s32 unk18;          /* 0x18: the textures */
    s32 unk1C;
    s32 unk20;
    u8 unk24[0x154 - 0x24];
    s32 timer;          /* 0x154: frames left in the step */
    u8 unk158[4];
    s32 unk15C;
    u8 unk160[0x168 - 0x160];
    s32 itemCount;      /* 0x168: lines to pick from */
    s32 extended;       /* 0x16C: set when the longer list is shown */
    u8 unk170[0x17C - 0x170];
    s32 unk17C;         /* 0x17C: frames counted while unk15C is set (and flag 0x52 clear) */
    s32 unk180;
    u8 unk184[4];
} OptionWork;           /* 0x188 */

/* The records screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0;
    u8 step;                /* 0x1 */
    u8 unk2[2];
    u16 pick;               /* 0x4 */
    u16 unk6;
    u16 unk8;
    u8 unkA[0x160 - 0xA];
    s32 count;              /* 0x160 */
    u8 unk164[0x178 - 0x164];
    f32 knob;               /* 0x178 */
    f32 per;                /* 0x17C */
    u8 unk180[0x198 - 0x180];
    s32 unk198[2];          /* 0x198: per player */
    s32 unk1A0[2];          /* 0x1A0: per player */
    s32 unk1A8;
    s32 unk1AC;
    s32 list[0xB];          /* 0x1B0: the player's opened entries */
    s32 nList;              /* 0x1DC */
    s32 unk1E0;
    s32 unk1E4;
    u8 unk1E8[4];
    s32 nRows;              /* 0x1EC */
    s32 unk1F0;
    s32 unk1F4;
    u8 unk1F8[4];
    s32 rows[0x104];        /* 0x1FC: the items listed */
    u8 unk60C[4];
    s32 unk610;
    s32 unk614;
} RecordWork;

/* The sound settings screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[3];
    u16 line;               /* 0x6: the picked line */
    u8 unk8[0x17 - 8];
    u8 unk17;               /* 0x17: below 6 */
    u8 vibration;           /* 0x18 */
    u8 unk19[0x168 - 0x19];
    s32 timer;              /* 0x168 */
} SettingWork;

/* The save-data screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 yes;                 /* 0x3: which answer func_001C2A50's question starts on */
    u8 unk4[2];
    u16 line;               /* 0x6: 0 and 1 ask, 2 the setting */
    u8 unk8[0x164 - 8];
    s32 unk164;             /* 0x164 */
    s32 timer;              /* 0x168 */
    u8 unk16C[0x190 - 0x16C];
    s32 unk190;             /* 0x190 */
} DataWork;

/* A yes/no step in the screen's work (gDemoWork). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 step;                /* 0x2 */
    u8 yes;                 /* 0x3 */
    u8 unk4[2];
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 unkC[0x164 - 0xC];
    s32 unk164;
    s32 timer;              /* 0x168 */
} ConfirmWork;

/* The brightness screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[0x19 - 3];
    u8 brightness;          /* 0x19: the value being set */
    u8 unk1A[0x1D - 0x1A];
    u8 previous;            /* 0x1D: the value on entry */
    u8 unk1E;
    u8 unk1F[0x164 - 0x1F];
    s32 unk164;             /* 0x164 */
    s32 timer;              /* 0x168 */
} BrightnessWork;

/* The screen position screen's view of the screen work (gDemoWork). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 unk3[0x1A - 3];
    s8 adjustX;             /* 0x1A */
    s8 adjustY;             /* 0x1B */
    u8 unk1C[0x164 - 0x1C];
    s32 unk164;             /* 0x164 */
    s32 timer;              /* 0x168 */
} AdjustWork;

typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x20 - 6];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    u8 unk38[0x15C - 0x38];
    s32 timer;          /* 0x15C: frames left in the step */
    u8 unk160[0x170 - 0x160];
    s32 itemCount;      /* 0x170: lines to pick from */
    s32 extended;       /* 0x174: set when the longer list is shown */
    u8 unk178[0x184 - 0x178];
    s32 unk184;
    s32 unk188;
    u8 unk18C[4];
    s32 unk190;
    s32 unk194;
} OptionMenu;

/* The brightness screen's view of gDemoWork. */
typedef struct {
    u8 unk0[0x19];
    u8 brightness;          /* 0x19: being set */
} BrightMenu;

/* The demo overlay's screen work (gDemoWork; File 1 0x0023BE40, File 2 0x0024B08C): each menu screen lays out its own
   work there, so it is one of these at a time. */
typedef union DemoScreenWork {
    MenuWork menu;
    MenuList list;
    RecordsScreenWork records;
    SettingsScreenWork settings;
    OptionWork option;
    SoundWork sound;
    ChoiceWork choice;
    SavedOptions saved;
    RecordWork record;
    SettingWork setting;
    DataWork data;
    ConfirmWork confirm;
    BrightnessWork brightness;
    AdjustWork adjust;
    PageMenu page;
    OptionMenu optionMenu;
    BrightMenu brightMenu;
} DemoScreenWork;

extern DemoScreenWork *gDemoWork;

#endif
#endif
