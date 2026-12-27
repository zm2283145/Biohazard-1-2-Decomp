#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > options.h */
#ifndef OPTIONS_H
#define OPTIONS_H

#include "common.h"

/* The game's settings and per-session state (0xE0 bytes, cleared in gameinit.c). Field names
   are what the code does with them so far. */
typedef struct {
    u8 inGame;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 sound;           /* 0x05: 0/1 (stereo/mono?) */
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 bgmVol;          /* 0x09: 0-7 */
    u8 seVol;           /* 0x0A: 0-7 */
    u8 unkB;
    u8 halfRate;
    u8 unkD;
    u8 unkE;
    s8 unkF;            /* 0x0F: narrower screen (0x200 wide) */
    u8 unk10[5];
    u8 unk15;           /* 0x15: 1 runs SUBMAIN's update_movie each frame */
    u8 fontReady;           /* 0x16 */
    s8 useArchives;           /* 0x17: 1 (always, set in set_up_files_and_sound): files come from the AFS archives by
                                 name; 0: loose files under data/rom (development) */
    u8 unk18;
    u8 unk19;
    u16 scenario;       /* 0x1A: the scenario (r%03d files; numbers in enums/scenario.h) */
    u16 room;          /* 0x1C: the room (second number of r%03d%02d%02d) */
    u16 roomVariant;
    u16 unk20;
    u16 nextRoom;
    u16 unk24;
    u16 unk26;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 fontLoaded;
    u8 buttonType;           /* below 6 */
    s8 adjustX;         /* 0x2D: screen position, -10..10 */
    s8 adjustY;         /* 0x2E */
    u8 vibration;       /* 0x2F: 0/1 */
    u8 brightness;      /* 0x30: 0x38..0xA4, default 0x80 */
    u8 unk31;
    u8 online;          /* 0x32: 1 online (loads NETAQ.BIN), 0 offline (SINGLE.BIN) */
    u8 unk33[5];
    u8 ovl54;           /* 0x38: overlay loaded at 0x540000 */
    u8 ovl82;           /* 0x39: overlay loaded at 0x820000 */
    u8 sessionReady;
    s8 unk3B;           /* 0x3B: 1 or 2 while a game runs */
    u8 unk3C;
    u8 language;        /* 0x3D: indexes every per-language text table; 0 loads r%03d.bin, else the "u" files */
    u8 unk3E;
    u8 adxBusy;         /* 0x3F: an ADX stream is reading */
#ifdef VERSION_F2
    u8 f2_unk40[0x10];  /* File 2 only: its offsets from here on are File 1's + 0x10 */
#endif
    u8 unk40[2];
    u8 filter;          /* 0x42: the texture filter mode (SetFilterMode) */
    u8 unk43[2];
    u8 unk45;           /* 0x45: 1 draws the screen effects (Shadow_DrawQueued) */
    u16 unk_46;                      /* 0x46 / 0x56 */
    s32 unk48;          /* 0x48: a work area (the message area is 0x236000 after it) */
    s32 workMemory;          /* 0x4C: a big work area (in game: +0x2CF000 is the frame's scratch) */
    u8 unk50[0x54 - 0x50];
    u16 fontTbp;        /* 0x54: GS page for the font's glyphs */
    u16 unk_56;                      /* 0x56 / 0x66 */
    u8 unk58[4];
    s32 rdtSize;        /* 0x5C: the room's .rdt file */
    u8 *unk60;          /* 0x60: (the same work memory as unk4C; the room's .rdt) */
    u8 *script;         /* 0x64: the room script buffer (r%03d.evb) */
    u8 *unk68;          /* 0x68: work memory (+0x40000: the messages' data, offline) */
    u8 *unk6C;          /* 0x6C: work memory (the messages' data and files, the other mode) */
    u8 unk70[0x78 - 0x70];
    u8 *speech;         /* 0x78: the room's speech data (sp/spm files) */
    s32 *message;       /* 0x7C: the room's messages (r%03d.bin) */
    void *unk_80;                    /* 0x80 / 0x90 */
    u8 *unk84;          /* 0x84: 0xA8 entries of 0x70 bytes */
#ifdef VERSION_F2
    u8 *roomBuf;        /* File 2: the word before File 1's offset + 0x10 (select_room_archive) */
    u8 f2_unk9C[4];
#else
    u8 unk88[0x8C - 0x88];
    u8 *roomBuf;        /* 0x8C */
#endif
    u8 *mapBuf;         /* 0x90: the room map file (Map_LoadFile) */
    u8 unk94[0x98 - 0x94];
    u8 *door;           /* 0x98: the scenario's door%03d.dat (0x4000 bytes) */
    u8 unk9C[0xA0 - 0x9C];
    u8 *fontBuf;        /* 0xA0: where the font file is loaded */
    u8 *rtp;            /* 0xA4: the room's r%02d.rtp */
    u8 *voice;          /* 0xA8: the players' voice partitions (0x10C0 bytes each) */
    s8 *emSet;          /* 0xAC: the room's enemy placements (r%02d.epp) */
    u8 *charData;       /* 0xB0: 0x1324 bytes per character (D_0023BCD0 points here) */
    u8 unkB4;
    u8 unkB5;
} Options;

OFFSET_CHECK(Options, scenario, 0x1A);

extern Options gOptions;
/* gOptions' old name: files other jobs are still editing use it. Delete this line once they have merged and a
   search of src for the old name finds nothing (api-run/rewrite/reports/issues-names-for-lead.tsv). */

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > options.h */
#ifndef OPTIONS_H
#define OPTIONS_H

#include "common.h"

/* The game's settings and per-session state (0xE0 bytes, cleared in gameinit.c). Field names
   are what the code does with them so far. */
typedef struct {
    u8 inGame;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 sound;           /* 0x05: 0/1 (stereo/mono?) */
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 bgmVol;          /* 0x09: 0-7 */
    u8 seVol;           /* 0x0A: 0-7 */
    u8 unkB;
    u8 halfRate;
    u8 unkD;
    u8 unkE;
    s8 unkF;            /* 0x0F: narrower screen (0x200 wide) */
    u8 unk10[5];
    u8 unk15;           /* 0x15: 1 runs SUBMAIN's update_movie each frame */
    u8 fontReady;           /* 0x16 */
    s8 useArchives;           /* 0x17: 1 (always, set in set_up_files_and_sound): files come from the AFS archives by
                                 name; 0: loose files under data/rom (development) */
    u8 unk18;
    u8 unk19;
    u16 scenario;       /* 0x1A: the scenario (r%03d files; numbers in enums/scenario.h) */
    u16 room;          /* 0x1C: the room (second number of r%03d%02d%02d) */
    u16 roomVariant;
    u16 unk20;
    u16 nextRoom;
    u16 unk24;
    u16 unk26;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 fontLoaded;
    u8 buttonType;           /* below 6 */
    s8 adjustX;         /* 0x2D: screen position, -10..10 */
    s8 adjustY;         /* 0x2E */
    u8 vibration;       /* 0x2F: 0/1 */
    u8 brightness;      /* 0x30: 0x38..0xA4, default 0x80 */
    u8 unk31;
    u8 online;          /* 0x32: 1 online (loads NETAQ.BIN), 0 offline (SINGLE.BIN) */
    u8 unk33[5];
    u8 ovl54;           /* 0x38: overlay loaded at 0x540000 */
    u8 ovl82;           /* 0x39: overlay loaded at 0x820000 */
    u8 sessionReady;
    s8 unk3B;           /* 0x3B: 1 or 2 while a game runs */
    u8 unk3C;
    u8 language;        /* 0x3D: indexes every per-language text table; 0 loads r%03d.bin, else the "u" files */
    u8 unk3E;
    u8 adxBusy;         /* 0x3F: an ADX stream is reading */
#ifdef VERSION_F2
    u8 f2_unk40[0x10];  /* File 2 only: its offsets from here on are File 1's + 0x10 */
#endif
    u8 unk40[2];
    u8 filter;          /* 0x42: the texture filter mode (SetFilterMode) */
    u8 unk43[2];
    u8 unk45;           /* 0x45: 1 draws the screen effects (Shadow_DrawQueued) */
    u16 unk_46;                      /* 0x46 / 0x56 */
    s32 unk48;          /* 0x48: a work area (the message area is 0x236000 after it) */
    s32 workMemory;          /* 0x4C: a big work area (in game: +0x2CF000 is the frame's scratch) */
    u8 unk50[0x54 - 0x50];
    u16 fontTbp;        /* 0x54: GS page for the font's glyphs */
    u16 unk_56;                      /* 0x56 / 0x66 */
    u8 unk58[4];
    s32 rdtSize;        /* 0x5C: the room's .rdt file */
    u8 *unk60;          /* 0x60: (the same work memory as unk4C; the room's .rdt) */
    u8 *script;         /* 0x64: the room script buffer (r%03d.evb) */
    u8 *unk68;          /* 0x68: work memory (+0x40000: the messages' data, offline) */
    u8 *unk6C;          /* 0x6C: work memory (the messages' data and files, the other mode) */
    u8 unk70[0x78 - 0x70];
    u8 *speech;         /* 0x78: the room's speech data (sp/spm files) */
    s32 *message;       /* 0x7C: the room's messages (r%03d.bin) */
    void *unk_80;                    /* 0x80 / 0x90 */
    u8 *unk84;          /* 0x84: 0xA8 entries of 0x70 bytes */
#ifdef VERSION_F2
    u8 *roomBuf;        /* File 2: the word before File 1's offset + 0x10 (select_room_archive) */
    u8 f2_unk9C[4];
#else
    u8 unk88[0x8C - 0x88];
    u8 *roomBuf;        /* 0x8C */
#endif
    u8 *mapBuf;         /* 0x90: the room map file (Map_LoadFile) */
    u8 unk94[0x98 - 0x94];
    u8 *door;           /* 0x98: the scenario's door%03d.dat (0x4000 bytes) */
    u8 unk9C[0xA0 - 0x9C];
    u8 *fontBuf;        /* 0xA0: where the font file is loaded */
    u8 *rtp;            /* 0xA4: the room's r%02d.rtp */
    u8 *voice;          /* 0xA8: the players' voice partitions (0x10C0 bytes each) */
    s8 *emSet;          /* 0xAC: the room's enemy placements (r%02d.epp) */
    u8 *charData;       /* 0xB0: 0x1324 bytes per character (D_0023BCD0 points here) */
    u8 unkB4;
    u8 unkB5;
} Options;

OFFSET_CHECK(Options, scenario, 0x1A);

extern Options gOptions;
/* gOptions' old name: files other jobs are still editing use it. Delete this line once they have merged and a
   search of src for the old name finds nothing (api-run/rewrite/reports/issues-names-for-lead.tsv). */

#endif

#else
#ifndef OPTIONS_H
#define OPTIONS_H

#include "common.h"

/* The game's settings and per-session state (0xE0 bytes, cleared in gameinit.c). Field names
   are what the code does with them so far. */
typedef struct {
    u8 inGame;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 sound;           /* 0x05: 0/1 (stereo/mono?) */
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 bgmVol;          /* 0x09: 0-7 */
    u8 seVol;           /* 0x0A: 0-7 */
    u8 unkB;
    u8 halfRate;
    u8 unkD;
    u8 unkE;
    s8 unkF;            /* 0x0F: narrower screen (0x200 wide) */
    u8 unk10[5];
    u8 unk15;           /* 0x15: 1 runs SUBMAIN's update_movie each frame */
    u8 fontReady;           /* 0x16 */
    s8 useArchives;           /* 0x17: 1 (always, set in set_up_files_and_sound): files come from the AFS archives by
                                 name; 0: loose files under data/rom (development) */
    u8 unk18;
    u8 unk19;
    u16 scenario;       /* 0x1A: the scenario (r%03d files; numbers in scenarios.h) */
    u16 room;          /* 0x1C: the room (second number of r%03d%02d%02d) */
    u16 roomVariant;
    u16 unk20;
    u16 nextRoom;
    u16 unk24;
    u16 unk26;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 fontLoaded;
    u8 buttonType;           /* below 6 */
    s8 adjustX;         /* 0x2D: screen position, -10..10 */
    s8 adjustY;         /* 0x2E */
    u8 vibration;       /* 0x2F: 0/1 */
    u8 brightness;      /* 0x30: 0x38..0xA4, default 0x80 */
    u8 unk31;
    u8 online;          /* 0x32: 1 online (loads NETAQ.BIN), 0 offline (SINGLE.BIN) */
    u8 unk33[5];
    u8 ovl54;           /* 0x38: overlay loaded at 0x540000 */
    u8 ovl82;           /* 0x39: overlay loaded at 0x820000 */
    u8 sessionReady;
    s8 unk3B;           /* 0x3B: 1 or 2 while a game runs */
    u8 unk3C;
    union { u8 language; u8 unk3D; }; /* 0x3D */
    u8 unk3E;
    u8 adxBusy;         /* 0x3F: an ADX stream is reading */
#ifdef VERSION_F2
    u8 f2_unk40[0x10];  /* File 2 only: its offsets from here on are File 1's + 0x10 */
#endif
    u8 unk40[2];
    u8 filter;          /* 0x42: the texture filter mode (SetFilterMode) */
    u8 unk43[2];
    u8 unk45;           /* 0x45: 1 draws the screen effects (func_003479E0) */
    u16 unk_46;                      /* 0x46 / 0x56 */
    s32 unk48;          /* 0x48: a work area (the message area is 0x236000 after it) */
    s32 workMemory;          /* 0x4C: a big work area (in game: +0x2CF000 is the frame's scratch) */
    u8 unk50[0x54 - 0x50];
    u16 fontTbp;        /* 0x54: GS page for the font's glyphs */
    u16 unk_56;                      /* 0x56 / 0x66 */
    u8 unk58[4];
    s32 rdtSize;        /* 0x5C: the room's .rdt file */
    u8 *unk60;          /* 0x60: (the same work memory as unk4C; the room's .rdt) */
    u8 *script;         /* 0x64: the room script buffer (r%03d.evb) */
    u8 *unk68;          /* 0x68: work memory (+0x40000: the messages' data, offline) */
    u8 *unk6C;          /* 0x6C: work memory (the messages' data and files, the other mode) */
    u8 unk70[0x78 - 0x70];
    u8 *speech;         /* 0x78: the room's speech data (sp/spm files) */
    s32 *message;       /* 0x7C: the room's messages (r%03d.bin) */
    void *unk_80;                    /* 0x80 / 0x90 */
    u8 *unk84;          /* 0x84: 0xA8 entries of 0x70 bytes */
#ifdef VERSION_F2
    u8 *roomBuf;        /* File 2: the word before File 1's offset + 0x10 (select_room_archive) */
    u8 f2_unk9C[4];
#else
    u8 unk88[0x8C - 0x88];
    u8 *roomBuf;        /* 0x8C */
#endif
    u8 *mapBuf;         /* 0x90: the room map file (Map_LoadFile) */
    u8 unk94[0x98 - 0x94];
    u8 *door;           /* 0x98: the scenario's door%03d.dat (0x4000 bytes) */
    u8 unk9C[0xA0 - 0x9C];
    u8 *fontBuf;        /* 0xA0: where the font file is loaded */
    u8 *rtp;            /* 0xA4: the room's r%02d.rtp */
    u8 *voice;          /* 0xA8: the players' voice partitions (0x10C0 bytes each) */
    s8 *emSet;          /* 0xAC: the room's enemy placements (r%02d.epp) */
    u8 *charData;       /* 0xB0: 0x1324 bytes per character (D_0023BCD0 points here) */
    u8 unkB4;
    u8 unkB5;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    u8 unkB6[0xC9 - 0xB6];
    u8 unkC9;           /* 0xD9 */
    u8 unkCA[0xCE - 0xCA];
    u8 unkCE;           /* 0xDE: 1: 50 Hz, which counts unkCF up each frame (File 1: 0xCE) */
    u8 unkCF;           /* 0xDF: 0 to 4 */
    u8 unkD0[2];
    u8 setupState;      /* 0xE2: the PAL games' first screens (setup_screens_pal.c): the step */
    u8 setupStep;       /* 0xE3: the step inside it */
    s16 setupPage;      /* 0xE4 */
    s16 setupLine;      /* 0xE6: the chosen line */
    s16 setupTimer;     /* 0xE8 */
    u8 unkDA[0xEC - 0xDA];
    u8 unkEC;           /* 0xFC: the ninth saved option */
#ifdef VERSION_F2_PAL
    s32 fontBlock;      /* 0x100: the second font's memory handle */
    s32 unkF4;          /* 0x104: cleared with it */
#endif
#elif defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    u8 unkB6[0xCE - 0xB6];
    u8 unkCE;           /* 1: count unkCF up each frame */
    u8 unkCF;           /* 0 to 4 */
#ifdef VERSION_F1_PAL
    u8 unkD0[2];
    u8 setupState;      /* 0xD2: the PAL games' first screens (setup_screens_pal.c): the step */
    u8 setupStep;       /* 0xD3: the step inside it */
    s16 setupPage;      /* 0xD4 */
    s16 setupLine;      /* 0xD6: the chosen line */
    s16 setupTimer;     /* 0xD8 */
#endif
#endif
} Options;

OFFSET_CHECK(Options, scenario, 0x1A);

extern Options gOptions;
/* gOptions' old name: files other jobs are still editing use it. Delete this line once they have merged and a
   search of src for the old name finds nothing (api-run/rewrite/reports/issues-names-for-lead.tsv). */

#endif

#endif
