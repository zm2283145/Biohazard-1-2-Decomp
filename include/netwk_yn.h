/* BOTH GAMES | include > netwk_yn.h */
#ifndef NETWK_YN_H
#define NETWK_YN_H
/* NETWK.BIN: the network settings overlay's work area, which gNetSettingsWork points at. The number editor's members
 * follow Monster Hunter 2's YnWork (mh2-decomp include/yn.h), 4 bytes later here, and the list's step to the slot
 * 8 bytes later; other members are named by offset. */

/* One entry of the list of connection settings. */
typedef struct YnEntry {
    s32 state;          /* 2: not usable */
    s32 id;             /* -1: empty */
    char *name;
    char *vendor;
    u8 *config;         /* the settings read from the entry, or 0 */
} YnEntry;

/* A memory card check in progress: of both slots, of the current slot, or of its settings directory. */
typedef struct YnCardCheck {
    s8 state;       /* 0x0: the step of the slot checks */
    s8 loadState;   /* 0x1: the step of the directory listing */
    u8 okSlots;     /* 0x2: bit slot + 1 for each slot with card type 1 or 2 */
    u8 slots3;      /* 0x3: bit slot + 1 for each slot with card type 3 */
    s8 slot0Done;   /* 0x4: 1 once slot 0's card type is known (the check goes on to slot 1) */
    s8 slot;        /* 0x5: yn_mc_set_current / yn_mc_get_current */
} YnCardCheck;

typedef struct ObYnWork {
    u8 unk00[8];
    s32 unk8;           /* 0x8 */
    s32 unkC;           /* 0xC */
    s8 listDetail;      /* 0x10: the list's detail level: 2 from its first step; the 16 bytes from here are cleared
                           together (MH2 YnWork.listDetail) */
    s8 unk11;           /* 0x11 */
    s8 unk12;           /* 0x12 */
    s8 cursor;          /* 0x13: the settings list's cursor, an entry (MH2 YnWork.cursor) */
    s8 listTop;         /* 0x14: the first entry the list shows (MH2 YnWork.listTop) */
    s8 proxyCursor;     /* 0x15: the proxy menu's cursor: proxy use = 1 - it (MH2 YnWork.proxyCursor) */
    s8 menuCursor;      /* 0x16: the menu's cursor (MH2 YnWork.menuCursor) */
    s8 unk17;           /* 0x17 */
    s8 unk18;           /* 0x18 */
    s8 unk19;           /* 0x19 */
    s8 unk1A;           /* 0x1A */
    u8 unk1B;
    s8 unk1C;           /* 0x1C */
    s8 unk1D;           /* 0x1D: how many device rows are scrolled off the top */
    s8 unk1E;           /* 0x1E: the first settings entry the list shows */
    s8 unk1F;           /* 0x1F */
    s8 step;            /* 0x20: the list's step (MH2 YnWork.step) */
    s8 backStep;        /* 0x21: the step to go back to after a message (MH2 YnWork.backStep) */
    s8 textMode;        /* 0x22: the text mode, yn_get_halftype (MH2 YnWork.textMode) */
    s8 unk23;           /* 0x23 */
    s8 entryCount;      /* 0x24: how many settings entries there are (MH2 YnWork.entryCount) */
    u8 cardSlots;       /* 0x25: which memory card slots hold a card, a bit each (MH2 YnWork.cardSlots) */
    s8 slot;            /* 0x26: the slot in use (MH2 YnWork.slot) */
    u8 unk27;           /* 0x27 */
    u8 unk28;           /* 0x28 */
    u8 timer;           /* 0x29: counts frames; the cursor blinks on bit 0x20 (MH2 YnWork.timer) */
    u8 unk2A[2];
    s8 scanStep;        /* 0x2C: the card scan's step (MH2 YnWork.scanStep) */
    u8 triedSlots;      /* 0x2D: the slots the connect scan tried, a bit each (MH2 YnWork.triedSlots) */
    u8 changed;         /* 0x2E: 1: the chosen settings differ from the saved ones; the screen returns it + 1 (MH2
                           YnWork.changed) */
    u8 scanSlot;        /* 0x2F: the slot the card scan looks at (MH2 YnWork.scanSlot) */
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
    s8 screen;          /* 0x4D: which screen's fields are drawn (MH2 YnWork.screen) */
    s8 msg;             /* 0x4E: the message or dialog on screen (MH2 YnWork.msg) */
    u8 help;            /* 0x4F: the help line, an index into D_005ECA20 and D_005ECAC0 (MH2 YnWork.help) */
    u8 helpVariant;     /* 0x50: added to help (MH2 YnWork.helpVariant) */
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
    s32 proxyUse;       /* 0xED0: the proxy settings start here (MH2 YnWork.proxy, a YnProxy): use one */
    u16 proxyHttpPort;  /* 0xED4 */
    u8 unkED6[2];       /* 0xED6: the HTTPS port */
    u8 proxyHttp;       /* 0xED8: the HTTP proxy's address, a 0x100-byte text from here */
    u8 unkED9[0x10D8 - 0xED9];
    YnCardCheck cardCheck;  /* 0x10D8 */
    u8 unk10DE[0x1180 - 0x10DE];
    u8 unk1180[0x1AEC0 - 0x1180];   /* 0x1180: the settings file's entries */
    s32 state;          /* 0x1AEC0: the main state machine, as MH2's YnWork.state */
} ObYnWork;

extern ObYnWork *gNetSettingsWork;

/* Three members of netcnf.data[n] (YnNetcnf at the work's 0x1180), read from at = the work plus n settings
   (n * 0x1340): the first telephone number's first letter, the interface type and the PPPoE byte. match: the File 2
   code adds them up this way (offset first); the member access adds in another order. */
#define HAS_PHONE(at) (*(s8 *)((at) + 0xB700))
#define IFC_TYPE(at) (*(s32 *)((at) + 0xC200))
#define PPPOE(at) (*(u8 *)((at) + 0xC225))

/* One line of a settings screen's text: x = -1 centres it (yn_center_x gives the x). */
typedef struct YnLine {
    s16 x;
    s16 y;
    char *text;
} YnLine;

extern ObYnWork *gNetSettingsWork;
#endif
