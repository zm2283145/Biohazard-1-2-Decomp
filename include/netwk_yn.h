#ifndef NETWK_YN_H
#define NETWK_YN_H
/* NETWK.BIN: the network settings overlay's work area, which D_0023C224 points at. The number editor's members
 * follow Monster Hunter 2's YnWork (mh2-decomp include/yn.h), 4 bytes later here; other members are named by offset. */

/* One entry of the list of connection settings. */
typedef struct YnEntry {
    s32 state;          /* 2: not usable */
    s32 id;             /* -1: empty */
    char *name;
    char *vendor;
    u8 *config;         /* the settings read from the entry, or 0 */
} YnEntry;

typedef struct ObYnWork {
    u8 unk00[8];
    s32 unk8;           /* 0x8 */
    s32 unkC;           /* 0xC */
    s8 unk10;           /* 0x10 */
    s8 unk11;           /* 0x11 */
    s8 unk12;           /* 0x12 */
    s8 unk13;           /* 0x13 */
    s8 unk14;           /* 0x14 */
    s8 unk15;           /* 0x15 */
    s8 unk16;           /* 0x16 */
    s8 unk17;           /* 0x17 */
    s8 unk18;           /* 0x18 */
    s8 unk19;           /* 0x19 */
    s8 unk1A;           /* 0x1A */
    u8 unk1B;
    s8 unk1C;           /* 0x1C */
    s8 unk1D;           /* 0x1D: how many device rows are scrolled off the top */
    s8 unk1E;           /* 0x1E: the first settings entry the list shows */
    s8 unk1F;           /* 0x1F */
    s8 unk20;           /* 0x20 */
    s8 unk21;           /* 0x21 */
    s8 unk22;           /* 0x22 */
    s8 unk23;           /* 0x23 */
    s8 unk24;           /* 0x24: how many settings entries there are */
    u8 unk25;           /* 0x25: which memory card slots hold a card */
    s8 unk26;           /* 0x26: the slot in use */
    u8 unk27;           /* 0x27 */
    u8 unk28;           /* 0x28 */
    u8 unk29;           /* 0x29 */
    u8 unk2A[2];
    s8 unk2C;           /* 0x2C */
    u8 unk2D;
    u8 unk2E;           /* 0x2E */
    u8 unk2F;
    s32 unk30;          /* 0x30 */
    u8 unk34[0x40 - 0x34];
    s8 numDigitPos;     /* 0x40 */
    s8 numEditing;      /* 0x41 */
    u16 numBackup;      /* 0x42: the value before the edit */
    u16 *numTarget;     /* 0x44: the number being edited */
    u16 numStep;        /* 0x48: the digit being changed */
    s8 unk4A;           /* 0x4A: which screen's parts are drawn */
    s8 buttonSet;           /* 0x4B: which set of buttons the screen shows */
    u8 unk4C;
    s8 unk4D;           /* 0x4D: which screen's fields are drawn */
    s8 unk4E;           /* 0x4E: the message or dialog on screen */
    u8 unk4F;           /* 0x4F */
    u8 unk50;           /* 0x50 */
    u8 unk51[0x258 - 0x51];
    YnEntry entries[4]; /* 0x258 */
    u8 unk2A8[0x4B5 - 0x2A8];
    u8 unk4B5;          /* 0x4B5 */
    u8 unk4B6;          /* 0x4B6 */
    u8 unk4B7;          /* 0x4B7 */
    u8 unk4B8;          /* 0x4B8 */
    u8 unk4B9[0x4BC - 0x4B9];
    u8 unk4BC;          /* 0x4BC */
    u8 unk4BD[0x6BC - 0x4BD];
    u8 unk6BC;          /* 0x6BC */
    u8 unk6BD[0xABC - 0x6BD];
    u8 addrs[0xAD0 - 0xABC];    /* 0xABC: the address fields, four bytes each */
    u8 unkAD0;          /* 0xAD0 */
    u8 unkAD1[0xED0 - 0xAD1];
    s32 unkED0;         /* 0xED0 */
    u16 unkED4;         /* 0xED4 */
    u8 unkED6[2];
    u8 unkED8;          /* 0xED8 */
    u8 unkED9[0x1180 - 0xED9];
    u8 unk1180[0x1AEC0 - 0x1180];   /* 0x1180: the settings file's entries */
    s32 state;          /* 0x1AEC0: the main state machine, as MH2's YnWork.state */
} ObYnWork;

extern ObYnWork *D_0023C224;

/* One line of a settings screen's text: x = -1 centres it (yn_center_x gives the x). */
typedef struct YnLine {
    s16 x;
    s16 y;
    char *text;
} YnLine;

#endif
