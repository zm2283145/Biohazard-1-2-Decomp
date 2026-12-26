#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > collection.h */
#ifndef COLLECTION_H
#define COLLECTION_H

#include "common.h"

/* DEMO.BIN, File 2 only: the Collection menu's work block (gCollectionWork) and the point shop's screen's
   (gShopWork). */

struct Character;

/* File 2's menu items: 0xE bytes (File 1's 0xC with a word after the flip), drawn by
   draw_collection_layout_spritesF2 and Layout_DrawSpritesOwnTex. */
typedef struct {
    s16 id;             /* 0x0 */
    s8 kind;            /* 0x2 */
    s8 flip;            /* 0x3 */
    s16 unk4;
    s16 x;              /* 0x6 */
    s16 y;              /* 0x8 */
    s16 w;              /* 0xA */
    s16 h;              /* 0xC */
} MenuText2;

/* One of the screen's model slots (0x1468 bytes, as model.h's). */
typedef struct {
    u8 b[0x1468];
} ModelSlot;

/* An entry of the collection's lists. */
typedef struct CollectionEntry {
    u8 unk0[4];
    s32 n;                  /* 0x004 */
    s32 cost;               /* 0x008: in points */
    u8 items[0x20 - 0xC];   /* 0x00C: four bytes each */
    char title[0x40];       /* 0x020 */
    char text[0x100];       /* 0x060 */
} CollectionEntry;          /* 0x160 */

/* A row of the lists at 0x2258, 0x2260 and 0x2268 (0x88 bytes). */
typedef struct CollectionRow {
    u8 unk0[4];
    s32 cost;               /* 0x04 */
    char name[0x40];        /* 0x08 */
    char text[0x40];        /* 0x48 */
} CollectionRow;

/* A slot's picture file (0x50500 bytes). */
typedef struct {
    u8 unk0[0x94];
    u16 w;                  /* 0x94 */
    u16 h;                  /* 0x96 */
    u8 unk98[0x100 - 0x98];
    u8 data[0x50500 - 0x100];
} CollectionPic;

/* An entry of the other lists (0x98 bytes). */
typedef struct {
    u8 unk0[4];
    s32 cost;               /* 0x04 */
    char name[0x10];        /* 0x08 */
    char title[0x40];       /* 0x18 */
    char text[0x40];        /* 0x58 */
} CollectionFile;           /* 0x98 */

typedef struct {
    s32 mode;               /* 0x0000 */
    u8 unk4[4];
    u8 step;                /* 0x0008: the step */
    u8 unk9[3];
    s32 sel;                /* 0x000C */
    s32 unk10;              /* 0x0010 */
    u8 unk14[0x24 - 0x14];
    s32 waitFrames;         /* 0x0024: frames to wait */
    u8 unk28[0x34 - 0x28];
    u16 pressed;            /* 0x0034: pad buttons */
    u16 held;               /* 0x0036: held buttons (Viewer_UpdateCamera) */
    u16 unk38;              /* 0x0038: more buttons (the task's 0x5A) */
    u16 stick;              /* 0x003A: the left stick as d-pad bits */
    u8 unk3C;               /* 0x003C */
    u8 unk3D;               /* 0x003D */
    u8 unk3E;               /* 0x003E: entries in unkAC..., and the models shown */
    u8 unk3F;               /* 0x003F */
    void *memory;           /* 0x0040: its memory */
    CollectionPic *pics;    /* 0x0044 */
    CollectionEntry *entries;   /* 0x0048: the list shown */
    s32 unk4C;              /* 0x004C */
    s32 unk50;              /* 0x0050 */
    s32 unk54;              /* 0x0054 */
    s32 unk58;              /* 0x0058 */
    s32 unk5C;              /* 0x005C */
    u8 unk60[8];
    u16 w[8];               /* 0x0068: per slot, its picture's size */
    u16 h[8];               /* 0x0078 */
    f32 x;                  /* 0x0088: the picture's place */
    f32 y;                  /* 0x008C */
    f32 zoom;               /* 0x0090: the zoom asked for */
    f32 shown;              /* 0x0094: the zoom it is shown at */
    f32 unk98;              /* 0x0098 */
    s32 unk9C;              /* 0x009C */
    s32 unkA0;              /* 0x00A0 */
    u32 tint;               /* 0x00A4: the picture's colour while it fades */
    u8 unkA8;               /* 0x00A8 */
    u8 unkA9[3];
    u8 unkAC[8];            /* 0x00AC: the entry's four bytes per item */
    u8 unkB4[8];
    u8 unkBC[8];
    u8 unkC4[8];
    u8 unkCC;               /* 0x00CC */
    u8 unkCD;
    u8 unkCE;
    u8 unkCF;               /* 0x00CF: a part of the model file's name (format_motion_file_name) */
    u8 unkD0;               /* 0x00D0: another, for kinds 1 and 4 of unkD2 */
    u8 unkD1;
    u8 unkD2;               /* 0x00D2: (0-4) */
    u8 unkD3;               /* 0x00D3: with unkD2, picks modelFile */
    u8 unkD4;
    u8 unkD5;               /* 0x00D5 */
    u8 unkD6;
    u8 unkD7;
    u8 unkD8;
    u8 unkD9;
    u8 unkDA;
    u8 modelFile;           /* 0x00DB: which model file (format_motion_file_name) */
    u16 unkDC;              /* 0x00DC */
    u16 unkDE;              /* 0x00DE */
    s16 motion;             /* 0x00E0: the models' motion (Viewer_StepMotion) */
    u16 unkE2;              /* 0x00E2 */
    u16 unkE4;              /* 0x00E4 */
    u8 unkE6[2];
    s32 motionLoaded;       /* 0x00E8: set once load_motion_file has the file in */
    u8 unkEC[0x16C - 0xEC];
    u8 motionMem[0x20B4 - 0x16C]; /* 0x016C: the models' motion memory */
    ModelSlot *slots;       /* 0x20B4: eight of them */
    struct Character *objs;   /* 0x20B8: eight characters */
    s32 drawPass;           /* 0x20BC: the draw pass */
    s32 unk20C0;            /* 0x20C0 */
    s32 drawBuffer;         /* 0x20C4: a draw buffer */
    f32 dist;               /* 0x20C8: eye's distance from D_00568730 */
    f32 unk20CC[3];         /* 0x20CC */
    f32 eye[3];             /* 0x20D8 */
    f32 cameraOffset[3];    /* 0x20E4: added to unk20CC and eye for the camera */
    s32 requestQueued;      /* 0x20F0: a request is queued */
    s32 unk20F4;            /* 0x20F4 */
    s32 unk20F8;            /* 0x20F8 */
    s32 requestSlot;        /* 0x20FC: its slot */
    u8 slotState[8];        /* 0x2100: per slot: 1 asked, 2 done */
    void *adxf;             /* 0x2108 */
    s32 sectors;            /* 0x210C */
    u8 *dest;               /* 0x2110: where it goes */
    u8 *readBuffer;         /* 0x2114: the read buffer */
    char name[0x100];       /* 0x2118: the file asked for */
    s32 gsMem;              /* 0x2218: GS memory (a handle) */
    s32 unk221C;            /* 0x221C */
    s32 unk2220;            /* 0x2220 */
    u8 *pixels;             /* 0x2224 */
    u8 *clut;               /* 0x2228 */
    u32 queue[2];           /* 0x222C */
    u32 *drawStart[2];      /* 0x2234: where each packet's drawing part starts */
    s32 queueSide;          /* 0x223C */
    s32 unk2240;            /* 0x2240 */
    u32 *listFile;          /* 0x2244: the loaded list file: pairs of an offset and a count */
    CollectionEntry *unk2248;   /* 0x2248 */
    u32 entryCount;         /* 0x224C: and its count */
    CollectionFile *unk2250;    /* 0x2250 */
    s32 unk2254;            /* 0x2254 */
    CollectionRow *unk2258; /* 0x2258 */
    u32 unk225C;            /* 0x225C */
    CollectionRow *unk2260; /* 0x2260 */
    u32 unk2264;            /* 0x2264 */
    CollectionRow *unk2268; /* 0x2268 */
    u32 unk226C;            /* 0x226C */
    u8 *loadBuffer;         /* 0x2270: a file's load buffer */
    u8 *unk2274;            /* 0x2274: after the file, six arrays of entryCount and unk2254 bytes by turns */
    u8 *unk2278;
    u8 unk227C[0xC];
    u8 *unk2288;
    u8 *unk228C;
    u8 unk2290[0xC];
    u8 *unk229C;
    u8 *unk22A0;
    u8 unk22A4[0xC];
    void *unk22B0;          /* 0x22B0 */
    u8 unk22B4[8];
    s32 workEnd;            /* 0x22BC: the work's end, from its start */
    u8 unk22C0[4];          /* 0x22C0: a notice (0x14 bytes): */
    s32 subtitleLine;       /* 0x22C4: its subtitle's line */
    s16 noticeFrames;       /* 0x22C8: its frames left */
    u8 unk22CA[6];
    s32 lineTexts;          /* 0x22D0: the line's texts */
    s32 unk22D4;            /* 0x22D4: 0, 1, 2 (a movie's sound) or the next subtitle record */
    u8 *subtitleRecords;    /* 0x22D8: the subtitle records */
    s32 *subtitleFile;      /* 0x22DC: the subtitle text file */
    s32 unk22E0;            /* 0x22E0: frames */
    u8 unk22E4[4];
} CollectionWork;         /* 0x22E8 */

/* A group of a shop list's (0x128 bytes). */
typedef struct {
    s16 id;                 /* 0x000: (-1: unused) */
    s16 n;                  /* 0x002: its rows */
    s16 rows[0x92];         /* 0x004: their gShopMovieScenes entries */
} ShopGroup;                /* 0x128 */

/* An unlocked item listed (RoomScreen_DrawCaption). */
typedef struct {
    s16 id;
    s16 setting;            /* its picked setting */
} ShopShown;

/* The point shop's screen: five lists (unk10) bought from with points. */
typedef struct {
    s32 step;               /* 0x000 */
    s32 next;               /* 0x004: the screen's next state */
    s32 sub;                /* 0x008: this screen's step */
    s32 subStep;            /* 0x00C */
    s32 list;               /* 0x010: the list (0-4) */
    s32 cursor;             /* 0x014: on the yes/no prompt */
    s32 sel;                /* 0x018 */
    s32 timer;              /* 0x01C */
    u8 unk20[4];
    s32 points;             /* 0x024 */
    s32 top;                /* 0x028: sel's page of 16 */
    s32 unk2C;
    u8 unk30[4];
    s32 countEnd;           /* 0x034: where the count stops */
    s32 speed;              /* 0x038: how fast it falls */
    u8 unk3C[0x4C - 0x3C];
    s32 group;              /* 0x04C: the picked group */
    s32 row;                /* 0x050: the picked row of it */
    s32 groupTop;           /* 0x054: group's top */
    s32 rowTop;             /* 0x058: row's top */
    s32 nGroups;            /* 0x05C: how many groups */
    s32 pick;               /* 0x060: the picked unlocked item (of shown) */
    s32 pickTop;            /* 0x064 */
    s32 nShown;             /* 0x068 */
    s32 anim;               /* 0x06C: the window's opening or closing step */
    s32 unk70;              /* 0x070 */
    s32 unk74;              /* 0x074 */
    s32 alpha;              /* 0x078: 0 to 0xFF */
    s32 unk7C;              /* 0x07C */
    s32 unk80;              /* 0x080 */
    s32 unk84;              /* 0x084 */
    u8 unk88[0x90 - 0x88];
    s32 unk90;              /* 0x090 */
    s32 done;               /* 0x094 */
    s32 unk98;              /* 0x098 */
    s32 unk9C;              /* 0x09C */
    u8 unkA0[4];
    s32 entries;            /* 0x0A4: the list's 8-byte entries (their address) */
    s32 n;                  /* 0x0A8 */
    s32 draw;               /* 0x0AC: its drawing is on */
    char text[2][0x100];    /* 0x0B0: the picked entry's two lines */
    s32 cost;               /* 0x2B0 */
    s32 pickedId;           /* 0x2B4: the picked entry's id */
    s32 unk2B8;             /* 0x2B8 */
    s32 unk2BC;             /* 0x2BC */
    ShopGroup groups[7];    /* 0x2C0 */
    ShopShown shown[0xE];   /* 0xAD8 */
} ShopWork;

extern CollectionWork *gCollectionWork;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > collection.h */
#ifndef COLLECTION_H
#define COLLECTION_H

#include "common.h"

/* DEMO.BIN, File 2 only: the Collection menu's work block (gCollectionWork) and the point shop's screen's
   (gShopWork). */

struct Character;

/* File 2's menu items: 0xE bytes (File 1's 0xC with a word after the flip), drawn by
   draw_collection_layout_spritesF2 and Layout_DrawSpritesOwnTex. */
typedef struct {
    s16 id;             /* 0x0 */
    s8 kind;            /* 0x2 */
    s8 flip;            /* 0x3 */
    s16 unk4;
    s16 x;              /* 0x6 */
    s16 y;              /* 0x8 */
    s16 w;              /* 0xA */
    s16 h;              /* 0xC */
} MenuText2;

/* One of the screen's model slots (0x1468 bytes, as model.h's). */
typedef struct {
    u8 b[0x1468];
} ModelSlot;

/* An entry of the collection's lists. */
typedef struct CollectionEntry {
    u8 unk0[4];
    s32 n;                  /* 0x004 */
    s32 cost;               /* 0x008: in points */
    u8 items[0x20 - 0xC];   /* 0x00C: four bytes each */
    char title[0x40];       /* 0x020 */
    char text[0x100];       /* 0x060 */
} CollectionEntry;          /* 0x160 */

/* A row of the lists at 0x2258, 0x2260 and 0x2268 (0x88 bytes). */
typedef struct CollectionRow {
    u8 unk0[4];
    s32 cost;               /* 0x04 */
    char name[0x40];        /* 0x08 */
    char text[0x40];        /* 0x48 */
} CollectionRow;

/* A slot's picture file (0x50500 bytes). */
typedef struct {
    u8 unk0[0x94];
    u16 w;                  /* 0x94 */
    u16 h;                  /* 0x96 */
    u8 unk98[0x100 - 0x98];
    u8 data[0x50500 - 0x100];
} CollectionPic;

/* An entry of the other lists (0x98 bytes). */
typedef struct {
    u8 unk0[4];
    s32 cost;               /* 0x04 */
    char name[0x10];        /* 0x08 */
    char title[0x40];       /* 0x18 */
    char text[0x40];        /* 0x58 */
} CollectionFile;           /* 0x98 */

typedef struct {
    s32 mode;               /* 0x0000 */
    u8 unk4[4];
    u8 step;                /* 0x0008: the step */
    u8 unk9[3];
    s32 sel;                /* 0x000C */
    s32 unk10;              /* 0x0010 */
    u8 unk14[0x24 - 0x14];
    s32 waitFrames;         /* 0x0024: frames to wait */
    u8 unk28[0x34 - 0x28];
    u16 pressed;            /* 0x0034: pad buttons */
    u16 held;               /* 0x0036: held buttons (Viewer_UpdateCamera) */
    u16 unk38;              /* 0x0038: more buttons (the task's 0x5A) */
    u16 stick;              /* 0x003A: the left stick as d-pad bits */
    u8 unk3C;               /* 0x003C */
    u8 unk3D;               /* 0x003D */
    u8 unk3E;               /* 0x003E: entries in unkAC..., and the models shown */
    u8 unk3F;               /* 0x003F */
    void *memory;           /* 0x0040: its memory */
    CollectionPic *pics;    /* 0x0044 */
    CollectionEntry *entries;   /* 0x0048: the list shown */
    s32 unk4C;              /* 0x004C */
    s32 unk50;              /* 0x0050 */
    s32 unk54;              /* 0x0054 */
    s32 unk58;              /* 0x0058 */
    s32 unk5C;              /* 0x005C */
    u8 unk60[8];
    u16 w[8];               /* 0x0068: per slot, its picture's size */
    u16 h[8];               /* 0x0078 */
    f32 x;                  /* 0x0088: the picture's place */
    f32 y;                  /* 0x008C */
    f32 zoom;               /* 0x0090: the zoom asked for */
    f32 shown;              /* 0x0094: the zoom it is shown at */
    f32 unk98;              /* 0x0098 */
    s32 unk9C;              /* 0x009C */
    s32 unkA0;              /* 0x00A0 */
    u32 tint;               /* 0x00A4: the picture's colour while it fades */
    u8 unkA8;               /* 0x00A8 */
    u8 unkA9[3];
    u8 unkAC[8];            /* 0x00AC: the entry's four bytes per item */
    u8 unkB4[8];
    u8 unkBC[8];
    u8 unkC4[8];
    u8 unkCC;               /* 0x00CC */
    u8 unkCD;
    u8 unkCE;
    u8 unkCF;               /* 0x00CF: a part of the model file's name (format_motion_file_name) */
    u8 unkD0;               /* 0x00D0: another, for kinds 1 and 4 of unkD2 */
    u8 unkD1;
    u8 unkD2;               /* 0x00D2: (0-4) */
    u8 unkD3;               /* 0x00D3: with unkD2, picks modelFile */
    u8 unkD4;
    u8 unkD5;               /* 0x00D5 */
    u8 unkD6;
    u8 unkD7;
    u8 unkD8;
    u8 unkD9;
    u8 unkDA;
    u8 modelFile;           /* 0x00DB: which model file (format_motion_file_name) */
    u16 unkDC;              /* 0x00DC */
    u16 unkDE;              /* 0x00DE */
    s16 motion;             /* 0x00E0: the models' motion (Viewer_StepMotion) */
    u16 unkE2;              /* 0x00E2 */
    u16 unkE4;              /* 0x00E4 */
    u8 unkE6[2];
    s32 motionLoaded;       /* 0x00E8: set once load_motion_file has the file in */
    u8 unkEC[0x16C - 0xEC];
    u8 motionMem[0x20B4 - 0x16C]; /* 0x016C: the models' motion memory */
    ModelSlot *slots;       /* 0x20B4: eight of them */
    struct Character *objs;   /* 0x20B8: eight characters */
    s32 drawPass;           /* 0x20BC: the draw pass */
    s32 unk20C0;            /* 0x20C0 */
    s32 drawBuffer;         /* 0x20C4: a draw buffer */
    f32 dist;               /* 0x20C8: eye's distance from D_00568730 */
    f32 unk20CC[3];         /* 0x20CC */
    f32 eye[3];             /* 0x20D8 */
    f32 cameraOffset[3];    /* 0x20E4: added to unk20CC and eye for the camera */
    s32 requestQueued;      /* 0x20F0: a request is queued */
    s32 unk20F4;            /* 0x20F4 */
    s32 unk20F8;            /* 0x20F8 */
    s32 requestSlot;        /* 0x20FC: its slot */
    u8 slotState[8];        /* 0x2100: per slot: 1 asked, 2 done */
    void *adxf;             /* 0x2108 */
    s32 sectors;            /* 0x210C */
    u8 *dest;               /* 0x2110: where it goes */
    u8 *readBuffer;         /* 0x2114: the read buffer */
    char name[0x100];       /* 0x2118: the file asked for */
    s32 gsMem;              /* 0x2218: GS memory (a handle) */
    s32 unk221C;            /* 0x221C */
    s32 unk2220;            /* 0x2220 */
    u8 *pixels;             /* 0x2224 */
    u8 *clut;               /* 0x2228 */
    u32 queue[2];           /* 0x222C */
    u32 *drawStart[2];      /* 0x2234: where each packet's drawing part starts */
    s32 queueSide;          /* 0x223C */
    s32 unk2240;            /* 0x2240 */
    u32 *listFile;          /* 0x2244: the loaded list file: pairs of an offset and a count */
    CollectionEntry *unk2248;   /* 0x2248 */
    u32 entryCount;         /* 0x224C: and its count */
    CollectionFile *unk2250;    /* 0x2250 */
    s32 unk2254;            /* 0x2254 */
    CollectionRow *unk2258; /* 0x2258 */
    u32 unk225C;            /* 0x225C */
    CollectionRow *unk2260; /* 0x2260 */
    u32 unk2264;            /* 0x2264 */
    CollectionRow *unk2268; /* 0x2268 */
    u32 unk226C;            /* 0x226C */
    u8 *loadBuffer;         /* 0x2270: a file's load buffer */
    u8 *unk2274;            /* 0x2274: after the file, six arrays of entryCount and unk2254 bytes by turns */
    u8 *unk2278;
    u8 unk227C[0xC];
    u8 *unk2288;
    u8 *unk228C;
    u8 unk2290[0xC];
    u8 *unk229C;
    u8 *unk22A0;
    u8 unk22A4[0xC];
    void *unk22B0;          /* 0x22B0 */
    u8 unk22B4[8];
    s32 workEnd;            /* 0x22BC: the work's end, from its start */
    u8 unk22C0[4];          /* 0x22C0: a notice (0x14 bytes): */
    s32 subtitleLine;       /* 0x22C4: its subtitle's line */
    s16 noticeFrames;       /* 0x22C8: its frames left */
    u8 unk22CA[6];
    s32 lineTexts;          /* 0x22D0: the line's texts */
    s32 unk22D4;            /* 0x22D4: 0, 1, 2 (a movie's sound) or the next subtitle record */
    u8 *subtitleRecords;    /* 0x22D8: the subtitle records */
    s32 *subtitleFile;      /* 0x22DC: the subtitle text file */
    s32 unk22E0;            /* 0x22E0: frames */
    u8 unk22E4[4];
} CollectionWork;         /* 0x22E8 */

/* A group of a shop list's (0x128 bytes). */
typedef struct {
    s16 id;                 /* 0x000: (-1: unused) */
    s16 n;                  /* 0x002: its rows */
    s16 rows[0x92];         /* 0x004: their gShopMovieScenes entries */
} ShopGroup;                /* 0x128 */

/* An unlocked item listed (RoomScreen_DrawCaption). */
typedef struct {
    s16 id;
    s16 setting;            /* its picked setting */
} ShopShown;

/* The point shop's screen: five lists (unk10) bought from with points. */
typedef struct {
    s32 step;               /* 0x000 */
    s32 next;               /* 0x004: the screen's next state */
    s32 sub;                /* 0x008: this screen's step */
    s32 subStep;            /* 0x00C */
    s32 list;               /* 0x010: the list (0-4) */
    s32 cursor;             /* 0x014: on the yes/no prompt */
    s32 sel;                /* 0x018 */
    s32 timer;              /* 0x01C */
    u8 unk20[4];
    s32 points;             /* 0x024 */
    s32 top;                /* 0x028: sel's page of 16 */
    s32 unk2C;
    u8 unk30[4];
    s32 countEnd;           /* 0x034: where the count stops */
    s32 speed;              /* 0x038: how fast it falls */
    u8 unk3C[0x4C - 0x3C];
    s32 group;              /* 0x04C: the picked group */
    s32 row;                /* 0x050: the picked row of it */
    s32 groupTop;           /* 0x054: group's top */
    s32 rowTop;             /* 0x058: row's top */
    s32 nGroups;            /* 0x05C: how many groups */
    s32 pick;               /* 0x060: the picked unlocked item (of shown) */
    s32 pickTop;            /* 0x064 */
    s32 nShown;             /* 0x068 */
    s32 anim;               /* 0x06C: the window's opening or closing step */
    s32 unk70;              /* 0x070 */
    s32 unk74;              /* 0x074 */
    s32 alpha;              /* 0x078: 0 to 0xFF */
    s32 unk7C;              /* 0x07C */
    s32 unk80;              /* 0x080 */
    s32 unk84;              /* 0x084 */
    u8 unk88[0x90 - 0x88];
    s32 unk90;              /* 0x090 */
    s32 done;               /* 0x094 */
    s32 unk98;              /* 0x098 */
    s32 unk9C;              /* 0x09C */
    u8 unkA0[4];
    s32 entries;            /* 0x0A4: the list's 8-byte entries (their address) */
    s32 n;                  /* 0x0A8 */
    s32 draw;               /* 0x0AC: its drawing is on */
    char text[2][0x100];    /* 0x0B0: the picked entry's two lines */
    s32 cost;               /* 0x2B0 */
    s32 pickedId;           /* 0x2B4: the picked entry's id */
    s32 unk2B8;             /* 0x2B8 */
    s32 unk2BC;             /* 0x2BC */
    ShopGroup groups[7];    /* 0x2C0 */
    ShopShown shown[0xE];   /* 0xAD8 */
} ShopWork;

extern CollectionWork *gCollectionWork;

#endif

#else
#ifndef COLLECTION_H
#define COLLECTION_H

#include "common.h"

/* DEMO.BIN, File 2 only: the Collection menu's work block (gCollectionWork) and the point shop's screen's
   (gShopWork). */

struct Character;

/* File 2's menu items: 0xE bytes (File 1's 0xC with a word after the flip), drawn by func_0054BDB0 and
   func_0054C050. */
typedef struct {
    s16 id;             /* 0x0 */
    s8 kind;            /* 0x2 */
    s8 flip;            /* 0x3 */
    s16 unk4;
    s16 x;              /* 0x6 */
    s16 y;              /* 0x8 */
    s16 w;              /* 0xA */
    s16 h;              /* 0xC */
} MenuText2;

/* One of the screen's model slots (0x1468 bytes, as model.h's). */
typedef struct {
    u8 b[0x1468];
} ModelSlot;

/* An entry of the collection's lists. */
typedef struct CollectionEntry {
    u8 unk0[4];
    s32 n;                  /* 0x004 */
    s32 cost;               /* 0x008: in points */
    u8 items[0x20 - 0xC];   /* 0x00C: four bytes each */
    char title[0x40];       /* 0x020 */
    char text[0x100];       /* 0x060 */
} CollectionEntry;          /* 0x160 */

/* A row of the lists at 0x2258, 0x2260 and 0x2268 (0x88 bytes). */
typedef struct CollectionRow {
    u8 unk0[4];
    s32 cost;               /* 0x04 */
    char name[0x40];        /* 0x08 */
    char text[0x40];        /* 0x48 */
} CollectionRow;

/* A slot's picture file (0x50500 bytes). */
typedef struct {
    u8 unk0[0x94];
    u16 w;                  /* 0x94 */
    u16 h;                  /* 0x96 */
    u8 unk98[0x100 - 0x98];
    u8 data[0x50500 - 0x100];
} CollectionPic;

/* An entry of the other lists (0x98 bytes). */
typedef struct {
    u8 unk0[4];
    s32 cost;               /* 0x04 */
    char name[0x10];        /* 0x08 */
    char title[0x40];       /* 0x18 */
    char text[0x40];        /* 0x58 */
} CollectionFile;           /* 0x98 */

typedef struct {
    s32 mode;               /* 0x0000 */
    u8 unk4[4];
    u8 unk8;                /* 0x0008: the step */
    u8 unk9[3];
    s32 sel;                /* 0x000C */
    s32 unk10;              /* 0x0010 */
    u8 unk14[0x24 - 0x14];
    s32 unk24;              /* 0x0024: frames to wait */
    u8 unk28[0x34 - 0x28];
    u16 pressed;            /* 0x0034: pad buttons */
    u16 unk36;              /* 0x0036: held buttons (func_005488F0) */
    u16 unk38;              /* 0x0038: more buttons (the task's 0x5A) */
    u16 stick;              /* 0x003A: the left stick as d-pad bits */
    u8 unk3C;               /* 0x003C */
    u8 unk3D;               /* 0x003D */
    u8 unk3E;               /* 0x003E: entries in unkAC..., and the models shown */
    u8 unk3F;               /* 0x003F */
    void *unk40;            /* 0x0040: its memory */
    CollectionPic *pics;    /* 0x0044 */
    CollectionEntry *entries;   /* 0x0048: the list shown */
    s32 unk4C;              /* 0x004C */
    s32 unk50;              /* 0x0050 */
    s32 unk54;              /* 0x0054 */
    s32 unk58;              /* 0x0058 */
    s32 unk5C;              /* 0x005C */
    u8 unk60[8];
    u16 w[8];               /* 0x0068: per slot, its picture's size */
    u16 h[8];               /* 0x0078 */
    f32 x;                  /* 0x0088: the picture's place */
    f32 y;                  /* 0x008C */
    f32 zoom;               /* 0x0090: the zoom asked for */
    f32 shown;              /* 0x0094: the zoom it is shown at */
    f32 unk98;              /* 0x0098 */
    s32 unk9C;              /* 0x009C */
    s32 unkA0;              /* 0x00A0 */
    u32 tint;               /* 0x00A4: the picture's colour while it fades */
    u8 unkA8;               /* 0x00A8 */
    u8 unkA9[3];
    u8 unkAC[8];            /* 0x00AC: the entry's four bytes per item */
    u8 unkB4[8];
    u8 unkBC[8];
    u8 unkC4[8];
    u8 unkCC;               /* 0x00CC */
    u8 unkCD;
    u8 unkCE;
    u8 unkCF;               /* 0x00CF: a part of the model file's name (format_motion_file_name) */
    u8 unkD0;               /* 0x00D0: another, for kinds 1 and 4 of unkD2 */
    u8 unkD1;
    u8 unkD2;               /* 0x00D2: (0-4) */
    u8 unkD3;               /* 0x00D3: with unkD2, picks unkDB */
    u8 unkD4;
    u8 unkD5;               /* 0x00D5 */
    u8 unkD6;
    u8 unkD7;
    u8 unkD8;
    u8 unkD9;
    u8 unkDA;
    u8 unkDB;               /* 0x00DB: which model file (format_motion_file_name) */
    u16 unkDC;              /* 0x00DC */
    u16 unkDE;              /* 0x00DE */
    s16 unkE0;              /* 0x00E0: the models' motion (func_00549290) */
    u16 unkE2;              /* 0x00E2 */
    u16 unkE4;              /* 0x00E4 */
    u8 unkE6[2];
    s32 unkE8;              /* 0x00E8: set once load_motion_file has the file in */
    u8 unkEC[0x16C - 0xEC];
    u8 unk16C[0x20B4 - 0x16C];  /* 0x016C: the models' motion memory */
    ModelSlot *slots;       /* 0x20B4: eight of them */
    struct Character *objs;   /* 0x20B8: eight characters */
    s32 unk20BC;            /* 0x20BC: the draw pass */
    s32 unk20C0;            /* 0x20C0 */
    s32 unk20C4;            /* 0x20C4: a draw buffer */
    f32 dist;               /* 0x20C8: eye's distance from D_00568730 */
    f32 unk20CC[3];         /* 0x20CC */
    f32 eye[3];             /* 0x20D8 */
    f32 unk20E4[3];         /* 0x20E4: added to unk20CC and eye for the camera */
    s32 unk20F0;            /* 0x20F0: a request is queued */
    s32 unk20F4;            /* 0x20F4 */
    s32 unk20F8;            /* 0x20F8 */
    s32 unk20FC;            /* 0x20FC: its slot */
    u8 unk2100[8];          /* 0x2100: per slot: 1 asked, 2 done */
    void *adxf;             /* 0x2108 */
    s32 sectors;            /* 0x210C */
    u8 *unk2110;            /* 0x2110: where it goes */
    u8 *unk2114;            /* 0x2114: the read buffer */
    char name[0x100];       /* 0x2118: the file asked for */
    s32 unk2218;            /* 0x2218: GS memory (a handle) */
    s32 unk221C;            /* 0x221C */
    s32 unk2220;            /* 0x2220 */
    u8 *pixels;             /* 0x2224 */
    u8 *clut;               /* 0x2228 */
    u32 queue[2];           /* 0x222C */
    u32 *unk2234[2];        /* 0x2234: where each packet's drawing part starts */
    s32 queueSide;          /* 0x223C */
    s32 unk2240;            /* 0x2240 */
    u32 *unk2244;           /* 0x2244: the loaded list file: pairs of an offset and a count */
    CollectionEntry *unk2248;   /* 0x2248 */
    u32 unk224C;            /* 0x224C: and its count */
    CollectionFile *unk2250;    /* 0x2250 */
    s32 unk2254;            /* 0x2254 */
    CollectionRow *unk2258; /* 0x2258 */
    u32 unk225C;            /* 0x225C */
    CollectionRow *unk2260; /* 0x2260 */
    u32 unk2264;            /* 0x2264 */
    CollectionRow *unk2268; /* 0x2268 */
    u32 unk226C;            /* 0x226C */
    u8 *unk2270;            /* 0x2270: a file's load buffer */
    u8 *unk2274;            /* 0x2274: after the file, six arrays of unk224C and unk2254 bytes by turns */
    u8 *unk2278;
    u8 unk227C[0xC];
    u8 *unk2288;
    u8 *unk228C;
    u8 unk2290[0xC];
    u8 *unk229C;
    u8 *unk22A0;
    u8 unk22A4[0xC];
    void *unk22B0;          /* 0x22B0 */
    u8 unk22B4[8];
    s32 unk22BC;            /* 0x22BC: the work's end, from its start */
    u8 unk22C0[4];          /* 0x22C0: a notice (0x14 bytes): */
    s32 unk22C4;            /* 0x22C4: its subtitle's line */
    s16 unk22C8;            /* 0x22C8: its frames left */
    u8 unk22CA[6];
    s32 unk22D0;            /* 0x22D0: the line's texts */
    s32 unk22D4;            /* 0x22D4: 0, 1, 2 (a movie's sound) or the next subtitle record */
    u8 *unk22D8;            /* 0x22D8: the subtitle records */
    s32 *unk22DC;           /* 0x22DC: the subtitle text file */
    s32 unk22E0;            /* 0x22E0: frames */
    u8 unk22E4[4];
} CollectionWork;         /* 0x22E8 */

/* A group of a shop list's (0x128 bytes). */
typedef struct {
    s16 id;                 /* 0x000: (-1: unused) */
    s16 n;                  /* 0x002: its rows */
    s16 rows[0x92];         /* 0x004: their D_00567F00 entries */
} ShopGroup;                /* 0x128 */

/* An unlocked item listed (RoomScreen_DrawCaption). */
typedef struct {
    s16 id;
    s16 unk2;               /* its picked setting */
} ShopShown;

/* The point shop's screen: five lists (unk10) bought from with points. */
typedef struct {
    s32 step;               /* 0x000 */
    s32 next;               /* 0x004: the screen's next state */
    s32 sub;                /* 0x008: this screen's step */
    s32 subStep;            /* 0x00C */
    s32 unk10;              /* 0x010: the list (0-4) */
    s32 cursor;             /* 0x014: on the yes/no prompt */
    s32 sel;                /* 0x018 */
    s32 timer;              /* 0x01C */
    u8 unk20[4];
    s32 points;             /* 0x024 */
    s32 top;                /* 0x028: sel's page of 16 */
    u8 unk2C[0x34 - 0x2C];
    s32 unk34;              /* 0x034: where the count stops */
    s32 speed;              /* 0x038: how fast it falls */
    u8 unk3C[0x4C - 0x3C];
    s32 unk4C;              /* 0x04C: the picked group */
    s32 unk50;              /* 0x050: the picked row of it */
    s32 unk54;              /* 0x054: unk4C's top */
    s32 unk58;              /* 0x058: unk50's top */
    s32 unk5C;              /* 0x05C: how many groups */
    s32 pick;               /* 0x060: the picked unlocked item (of shown) */
    s32 pickTop;            /* 0x064 */
    s32 nShown;             /* 0x068 */
    s32 anim;               /* 0x06C: the window's opening or closing step */
    s32 unk70;              /* 0x070 */
    s32 unk74;              /* 0x074 */
    s32 unk78;              /* 0x078: 0 to 0xFF */
    s32 unk7C;              /* 0x07C */
    s32 unk80;              /* 0x080 */
    s32 unk84;              /* 0x084 */
    u8 unk88[0x90 - 0x88];
    s32 unk90;              /* 0x090 */
    s32 done;               /* 0x094 */
    s32 unk98;              /* 0x098 */
    s32 unk9C;              /* 0x09C */
    u8 unkA0[4];
    s32 unkA4;              /* 0x0A4: the list's 8-byte entries (their address) */
    s32 n;                  /* 0x0A8 */
    s32 draw;               /* 0x0AC: its drawing is on */
    char text[2][0x100];    /* 0x0B0: the picked entry's two lines */
    s32 cost;               /* 0x2B0 */
    s32 unk2B4;             /* 0x2B4: the picked entry's id */
    s32 unk2B8;             /* 0x2B8 */
    s32 unk2BC;             /* 0x2BC */
    ShopGroup groups[7];    /* 0x2C0 */
    ShopShown shown[0xE];   /* 0xAD8 */
} ShopWork;

extern CollectionWork *gCollectionWork;

#endif

#endif
