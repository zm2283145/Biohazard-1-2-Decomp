#ifndef NETWK_BROWSER_H
#define NETWK_BROWSER_H
/* NETWK.BIN: the browser's work area (0x6A000 bytes; D_0023C08C points at it) and the nodes it keeps there.
 * Members are named by their offset unless the code that uses them shows what they are. */

/* One of the browser's 0x200 work objects: a free list through next, and a doubly linked list per layer (BsWorkMove
 * calls task, PageObj_DrawLayer calls trans). Monster Hunter's BSWK, larger here; unk34 to unk44 are its position
 * and size. */
typedef struct NetBsWork {
    u8 active;                              /* 0x00 */
    u8 drawn;                               /* 0x01: trans is called while set */
    u8 unk2;
    u8 layer;                               /* 0x03 */
    u8 unk4[2];
    s8 unk6;                                /* 0x06 */
    s8 unk7;                                /* 0x07 */
    u8 unk8[2];
    s16 unkA;                               /* 0x0A */
    s16 unkC;                               /* 0x0C */
    s16 unkE;                               /* 0x0E */
    s16 unk10;                              /* 0x10 */
    u8 unk12[2];
    void (*task)(struct NetBsWork *);       /* 0x14 */
    void (*trans)(struct NetBsWork *);      /* 0x18 */
    struct NetBsWork *prev;                 /* 0x1C */
    struct NetBsWork *next;                 /* 0x20 */
    u8 unk24[0x30 - 0x24];
    u8 unk30;                               /* 0x30: frames since the last state */
    u8 unk31[3];
    f32 unk34;                              /* 0x34 */
    f32 unk38;                              /* 0x38 */
    u8 unk3C[4];
    f32 unk40;                              /* 0x40 */
    f32 unk44;                              /* 0x44 */
    u8 unk48[4];
    s32 unk4C;                              /* 0x4C */
    s32 unk50;                              /* 0x50 */
    u8 unk54[0x5D - 0x54];
    s8 unk5D;                               /* 0x5D */
    u8 unk5E[0x80 - 0x5E];
} NetBsWork;

/* A cell of the browser's small heap list (BsMemFree, _inet_mem_get_this_cell). */
typedef struct NetMemCell {
    s32 used;                               /* 0x0 */
    s32 id;                                 /* 0x4 */
    struct NetMemCell *next;                /* 0x8 */
} NetMemCell;

/* One entry of the browser's request queue (bs_request_queue_add), linked from the queue's head at 0x4F694. */
typedef struct NetBsReqHandler {
    u8 unk0[0x35];
    u8 unk35;                               /* 0x35: set to stop a running request */
    u8 unk36[0x64 - 0x36];
    void (*unk64)(struct NetBsReqHandler *);/* 0x64: its step */
} NetBsReqHandler;

typedef struct NetBsReq {
    struct NetBsReq *next;                  /* 0x000 */
    u8 unk4[0x104 - 4];
    s32 state;                              /* 0x104: 3 running, 4 and 5 waiting, 6 cancelled */
    u8 unk108;                              /* 0x108 */
    u8 unk109;                              /* 0x109 */
    u8 unk10A[2];
    u8 unk10C;                              /* 0x10C */
    s8 unk10D;                              /* 0x10D */
    u8 unk10E[2];
    char *unk110;                           /* 0x110 */
    u8 unk114[4];
    NetBsReqHandler *unk118;                /* 0x118 */
    u8 unk11C[0x124 - 0x11C];
    u8 unk124;                              /* 0x124 */
    u8 unk125;                              /* 0x125 */
} NetBsReq;

/* One of the browser's text colour palettes. */
typedef struct {
    u8 used;                                /* 0x0 */
    u8 flag;                                /* 0x1: the base is the colour itself */
    u8 unk2[2];
    u32 color;                              /* 0x4 */
} NetBsColor;

/* An item of the browser's page list (NetBrowserWork.unk5FFC0). */
typedef struct NetBsItem {
    u8 used;                                /* 0x00 */
    u8 unk1;
    u8 type;                                /* 0x02: 4 and 0x13 split the list, 6 and 7 hold a string */
    u8 unk3[0x64 - 3];
    u8 *text;                               /* 0x64 */
} NetBsItem;

typedef struct NetBrowserWork {
    u8 unk00000[0x4BF5C];
    u8 unk4BF5C[0x1000];                    /* 0x4BF5C */
    u8 unk4CF5C[0x100];                     /* 0x4CF5C: the base address of relative links (BsUrlBaseSet) */
    u8 unk4D05C[0x4DB70 - 0x4D05C];
    NetMemCell cells[0x200];                /* 0x4DB70 */
    u8 unk4F370[0x4F47C - 0x4F370];         /* 0x4F370: a name cache (NameCache_Release) */
    u8 unk4F47C[0x4F588 - 0x4F47C];         /* 0x4F47C: a second name cache, also handed to drain_used_browser_decoded_resource */
    u8 unk4F588[0x4F694 - 0x4F588];         /* 0x4F588: the page history (bs_route_queue_back, _forward) */
    u8 unk4F694[0x4F7A0 - 0x4F694];         /* 0x4F694: the request queue (bs_request_queue_add) */
    u8 unk4F7A0[0x4F8A4 - 0x4F7A0];         /* 0x4F7A0 */
    u16 unk4F8A4;                           /* 0x4F8A4: bit 0x20 set: the quit page was asked for */
    u8 unk4F8A6[0x4F97C - 0x4F8A6];
    u8 unk4F97C[0x4FF6C - 0x4F97C];         /* 0x4F97C: BsUrlSet's work, then the blocks D_0023C090 and D_0023C094
                                             * point at (0x4F980 and 0x4FF48, func_005749A0) */
    NetBsWork works[0x200];                 /* 0x4FF6C */
    NetBsWork *freeWorks;                   /* 0x5FF6C */
    NetBsWork *layers[9];                   /* 0x5FF70 */
    NetBsWork *tails[9];                    /* 0x5FF94 */
    u8 unk5FFB8[8];
    s32 unk5FFC0[0x1F4];                    /* 0x5FFC0 */
    u8 unk60790[0x607C0 - 0x60790];
    s32 pageTex[0x80];                      /* 0x607C0: PageTex_Get */
    s8 pageTexCount;                        /* 0x609C0 */
    u8 unk609C1[0x60DC4 - 0x609C1];
    u8 unk60DC4;                            /* 0x60DC4: cleared when the account page window is put up (File 2's Browser_OpenAccount) */
    u8 unk60DC5;                            /* 0x60DC5: set while the page keeps its address pairs */
    u8 unk60DC6[0x60DCA - 0x60DC6];
    u8 unk60DCA;                            /* 0x60DCA */
    u8 unk60DCB[0x60DCD - 0x60DCB];
    u8 unk60DCD;                            /* 0x60DCD: counted up on each page open */
    u8 unk60DCE[0x60DCF - 0x60DCE];
    u8 texCount;                            /* 0x60DCF: the page textures in texHandle (as MH2's BrowserWork.texCount) */
    u8 cmdBuf[0x8000];                      /* 0x60DD0: the draw commands' strings (as MH2's BrowserWork.cmdBuf) */
    char *unk68DD0;                         /* 0x68DD0: the page to parse */
    u8 *cmdPtr;                             /* 0x68DD4: the write position in cmdBuf */
    u32 texHandle[20];                      /* 0x68DD8: the page textures, as MH2's BrowserWork.texHandle */
    s16 texWidth[20];                       /* 0x68E28: their sizes (draw_browser_dynamic_graphic_rectangle draws a whole texture) */
    s16 texHeight[20];                      /* 0x68E50 */
    u16 focus;                              /* 0x68E78 (as MH2's BrowserWork.focus) */
    s8 unk68E7A;                            /* 0x68E7A: which account fields the page edits (func_005D57A0) */
    s8 unk68E7B;                            /* 0x68E7B: func_005D5960's step */
    u8 unk68E7C[0x68E7E - 0x68E7C];
    u8 unk68E7E;                            /* 0x68E7E: this and the bytes after it: a state per dialog object */
    u8 unk68E7F;                            /* 0x68E7F */
    u8 unk68E80;
    u8 unk68E81;
    u8 unk68E82;                            /* 0x68E82 */
    u8 unk68E83;                            /* 0x68E83 */
    u8 unk68E84;                            /* 0x68E84 */
    u8 unk68E85;                            /* 0x68E85 */
    u8 unk68E86;                            /* 0x68E86 */
    u8 unk68E87;                            /* 0x68E87 */
    u8 unk68E88;
    char kbdText[0x100];                    /* 0x68E89: the software keyboard's text (as MH2's BrowserWork.kbdText) */
    u8 unk68F89[0x68F94 - 0x68F89];
    NetBsColor colors[16];                  /* 0x68F94: the text colours in palettes 0xD on (Browser_ColorSlot) */
    s32 unk69014;                           /* 0x69014 */
    s32 unk69018;                           /* 0x69018 */
    u8 unk6901C[0x6A000 - 0x6901C];
} NetBrowserWork;
typedef char NetBrowserWork_size_check[(sizeof(NetBrowserWork) == 0x6A000) ? 1 : -1];

extern NetBrowserWork *D_0023C08C;

#endif
