/* BOTH GAMES | include > netwk_browser.h */
#ifndef NETWK_BROWSER_H
#define NETWK_BROWSER_H
/* NETWK.BIN: the browser's work area (0x6A000 bytes; gBrowserWork points at it) and the nodes it keeps there.
 * Members are named by their offset unless the code that uses them shows what they are. */

#include "menu_ver.h"

/* The buttons of NetBrowserWork.padPressed that the browser tests. Confirm and cancel are the menus' buttons
   (menu_ver.h), which the regional builds moved. */
#include "netwk_ver.h"
#define BROWSER_PAD_UP 0x1          /* the four directions, from the pad's d-pad or its stick */
#define BROWSER_PAD_DOWN 0x2
#define BROWSER_PAD_LEFT 0x4
#define BROWSER_PAD_RIGHT 0x8
#define BROWSER_PAD_CANCEL PAD_BACK    /* backs out of a dialog, or stops a load */
#define BROWSER_PAD_CONFIRM PAD_OK   /* chooses the item in front of the pointer */
#define BROWSER_PAD_RELOAD 0x100    /* reloads a page with the RELOAD style (Dialog_PageStep; MH2's PAD_SQUARE) */
#define BROWSER_PAD_FORWARD F2_WEST(0x200, 0x20) /* (the circle button on File 2's US and PAL discs, where triangle backs out) goes forward in the history on a FORWARD-style page (MH2's PAD_TRIANGLE) */
/* The four buttons that scroll the page by 20 (Page_ScrollInput; MH2's R2, L2, R1 and L1) */
#define BROWSER_PAD_SCROLL_RIGHT 0x40
#define BROWSER_PAD_SCROLL_LEFT 0x80
#define BROWSER_PAD_SCROLL_DOWN 0x400
#define BROWSER_PAD_SCROLL_UP 0x800
#define BROWSER_PAD_START 0x8000    /* with a page's <GAME-STYLE> CANCEL: cancels the page's load */

/* A stick's 16 directions as a step of -1, 0 or 1 (copied to the stack whole): Dialog_ChoiceStep's step up or down a
   list, Page_ScrollInput's step across and down the page. */
typedef struct StickSteps {
    s8 v[16];
} StickSteps;

/* One of the browser's 0x200 work objects: a free list through next, and a doubly linked list per layer (BsWorkMove
 * calls task, PageObj_DrawLayer calls trans). Monster Hunter's BSWK, larger here; unk34 to unk44 are its position
 * and size. */
typedef struct NetBsWork {
    u8 active;                              /* 0x00 */
    u8 drawn;                               /* 0x01: trans is called while set */
    u8 unk2;
    u8 layer;                               /* 0x03 */
    u8 unk4[2];
    s8 step;                                /* 0x06 */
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
    u8 cancel;                              /* 0x35: set to stop a running request (HttpReq.cancel) */
    u8 unk36[0x64 - 0x36];
    void (*run)(struct NetBsReqHandler *);  /* 0x64: its step (HttpReq.run, which is at 0x78 in the library's copy) */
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

/* An item of the browser's page list (NetBrowserWork.pageObj). */
typedef struct NetBsItem {
    u8 used;                                /* 0x00 */
    u8 unk1;
    u8 type;                                /* 0x02: 4 and 0x13 split the list, 6 and 7 hold a string */
    u8 unk3[0x60 - 3];
    u8 *title;                              /* 0x60: the page's title, or 0 */
    u8 *text;                               /* 0x64: the text of what the pointer is on */
} NetBsItem;

typedef struct NetBrowserWork {
    u8 unk00000[0x1A000];                   /* 0x00000: the browser's own heap (Browser_InitHeap) */
    u8 imgHeap[0x10000];                    /* 0x1A000: the heap pictures are unpacked in (Img_InitHeap) */
    /* 0x2A000: CONN_BUF_SIZE bytes, the requests' reply buffer (as MH2's connBuf); BcImageBuf points here
       (BrowserCache_Init) */
    u8 connBuf[0x2E000 - 0x2A000];
    u8 pageBuf[3][0x8000];                  /* 0x2E000: the data of the three cached pages (BrowserCache_Init) */
    u8 pageNodes[0x33C];                    /* 0x46000: three page nodes of 0x114 bytes each */
    u8 imgNodes[0x2380];                    /* 0x4633C: 32 picture nodes of 0x11C bytes */
    u8 histNodes[0x2180];                   /* 0x486BC: 32 history nodes of 0x10C bytes */
    NetBsReq reqNodes[20];  /* 0x4A83C: the request nodes, linked into a free chain (BrowserCache_Init) */
    u8 formData[0x1000];  /* 0x4BF5C: the form's query, name=value pairs joined by & (as MH2's BrowserWork.formData) */
    u8 baseUrl[0x100];  /* 0x4CF5C: the base address of relative links (BsUrlBaseSet; MH2's baseUrl) */
    u8 urlLower[0x100];  /* 0x4D05C: an address in lower case, to read its scheme (address_schemes.c) */
    u8 errorText[0x200];                    /* 0x4D15C */
    u8 errorPage[0x800];  /* 0x4D35C: the page memory:// number 0 reads (Browser_Start points memPage[0] here) */
    u8 *memPage[3];  /* 0x4DB5C: the pages of memory:// addresses (as MH2's BrowserWork.memPage) */
    u8 unk4DB68[0x4DB70 - 0x4DB68];
    NetMemCell cells[0x200];                /* 0x4DB70 */
    u8 pageList[0x10C];  /* 0x4F370: the page cache's list head (NameCache_Release; MH2's pageList) */
    /* 0x4F47C: the picture cache's list head (also handed to ImgCache_FreeUsed) */
    u8 imgList[0x10C];
    u8 histList[0x10C];                     /* 0x4F588: the page history's list head (bs_route_queue_back, _forward) */
    u8 reqList[0x10C];                      /* 0x4F694: the request queue's list head (bs_request_queue_add) */
    char startUrl[0x100];                   /* 0x4F7A0: the address the browser started with (Browser_TakeStartUrl) */
    u16 padHeld;                            /* 0x4F8A0: the buttons held this frame (as MH2's BrowserWork.padHeld) */
    u16 padPrevHeld;                        /* 0x4F8A2: and the frame before */
    u16 padPressed;                         /* 0x4F8A4: the buttons newly pressed this frame (BROWSER_PAD_*) */
    u16 padReleased;                        /* 0x4F8A6: the buttons let go this frame (as MH2's padReleased) */
    /* Browser_ReadPad sets the four below each frame, as MH2's members of the same names. */
    u8 stickTilt;   /* 0x4F8A8: the first stick's tilt, 0 to 3 (Input.right); nonzero stops the pointer's move */
    u8 stickDir;                            /* 0x4F8A9: and its direction in 16 steps (List_MoveCursor) */
    u8 stick2Tilt;                          /* 0x4F8AA: the second stick's tilt, 0 to 3 (Input.left) */
    u8 stick2Dir;                           /* 0x4F8AB: and its direction */
    u8 unk4F8AC[0x4F8B9 - 0x4F8AC];
    u8 exitArgs;  /* 0x4F8B9: the n of the page style EXIT:n, read by the parser (as MH2's exitArgs) */
    u8 unk4F8BA[0x4F97C - 0x4F8BA];
    u8 urlWork[0x4FF6C - 0x4F97C];         /* 0x4F97C: BsUrlSet's work, then the blocks gBrowserState and gBrowserSub
                                             * point at (0x4F980 and 0x4FF48, Browser_SetWorkArea) */
    NetBsWork works[0x200];                 /* 0x4FF6C */
    NetBsWork *freeWorks;                   /* 0x5FF6C */
    NetBsWork *layers[9];                   /* 0x5FF70 */
    NetBsWork *tails[9];                    /* 0x5FF94 */
    u8 unk5FFB8[8];
    s32 pageObj[500];  /* 0x5FFC0: the page's objects in draw-command order (BrowserObj pointers) */
    u8 unk60790[0x607C0 - 0x60790];
    s32 pageTex[0x80];                      /* 0x607C0: PageTex_Get */
    s8 pageTexCount;                        /* 0x609C0 */
    u8 unk609C1[0x60BC4 - 0x609C1];
    u8 personalEdit[0x1D0];                 /* 0x60BC4: the account's edit copy (gPersonalDataEdit points here) */
    u8 unk60D94[0x60DC4 - 0x60D94];
    u8 freedObjs;  /* 0x60DC4: objects freed by their own step; cleared when the dialogs open (as MH2's freedObjs) */
    u8 fixedRoute;  /* 0x60DC5: set while the page's route is one of the fixed index pages (Page_ParseStep) */
    u8 unk60DC6;
    u8 atMmbbUrl;  /* 0x60DC7: the start address is one of the two the account texts hold (Browser_TakeStartUrl) */
    u8 loginPosted;  /* 0x60DC8: the session's ids were posted (Link_Follow; MH2's loginPosted); File 2 ends the browser
                      * with -100 when it is set */
    s8 gameMenuNo;  /* 0x60DC9: the n of a mmbb://GAME_MENU_n link (Link_Follow; MH2's gameMenuNo) */
    u8 endReason;  /* 0x60DCA: why the browser ends: 1 network error, 2 left by the user, 3 the retry failed */
    u8 firstPage;                           /* 0x60DCB: 1 until the first page is shown (return_to_start_address) */
    u8 tries;  /* 0x60DCC: the page's load tries (return_to_start_address, retry_page_load) */
    u8 startPosts;  /* 0x60DCD: counted up each time the session address is posted (MH2's startPosts) */
    u8 texFailOnce;  /* 0x60DCE: 1: a failed image may fail the page once (CheckAllImages; MH2's texFailOnce) */
    u8 texCount;  /* 0x60DCF: the page textures in texHandle (as MH2's BrowserWork.texCount) */
    u8 cmdBuf[0x8000];                      /* 0x60DD0: the draw commands' strings (as MH2's BrowserWork.cmdBuf) */
    char *pageData;                         /* 0x68DD0: the page to parse (as MH2's BrowserWork.pageData) */
    u8 *cmdPtr;                             /* 0x68DD4: the write position in cmdBuf */
    u32 texHandle[20];                      /* 0x68DD8: the page textures, as MH2's BrowserWork.texHandle */
    u16 texWidth[20];                       /* 0x68E28: their sizes (Page_DrawImage draws a whole texture) */
    u16 texHeight[20];                      /* 0x68E50 */
    u16 focus;                              /* 0x68E78 (as MH2's BrowserWork.focus) */
    union { s8 loginSave; s8 unk68E7A; };
    union { s8 keepLoginStep; s8 unk68E7B; };
    union { struct { u8 stickFirst; u8 stickReleased; }; u8 unk68E7C[2]; };
    u8 dlgBackImgState;  /* 0x68E7E: this and the eight bytes after it: a state per dialog object (DlgBackImg_Update) */
    u8 dlgPageState;                        /* 0x68E7F: the page's own window (DlgPage_Update) */
    u8 dlgVScrollState;                     /* 0x68E80: the right bar (DlgVScroll_Update) */
    u8 dlgHScrollState;                     /* 0x68E81: the bottom bar (DlgHScroll_Update) */
    u8 dlgStatusState;                      /* 0x68E82: the line under the bottom bar (DlgStatus_Update) */
    u8 dlgMenuState;                        /* 0x68E83: the menu (DlgMenu_Update) */
    u8 dlgInputState;                       /* 0x68E84: the soft keyboard (DlgInput_Update) */
    u8 dlgBoxKind;                          /* 0x68E85: the dialog box shown, BDLG_KIND_* (Browser_OpenDialog) */
    u8 dlgPointerState;                     /* 0x68E86: the pointer (DlgPointer_Update) */
    union { u8 errorKind; u8 unk68E87; };
    u8 cursorOnLink;  /* 0x68E88: 1: the focus moved onto an item (PageObj_Activate); the pointer's start clears it */
    char kbdText[0x100];                    /* 0x68E89: the software keyboard's text (as MH2's BrowserWork.kbdText) */
    u8 unk68F89[0x68F90 - 0x68F89];
    s32 netError;  /* 0x68F90: set when the network fails (Browser_CheckConnection), cleared in Browser_Start */
    NetBsColor colors[16];                  /* 0x68F94: the text colours in palettes 0xD on (Browser_ColorSlot) */
    s32 refreshTimer;  /* 0x69014: frames until the page's META refresh loads its address (Browser_Timers) */
    s32 pressTimer;  /* 0x69018: frames a pressed arrow or button stays drawn pressed after a move (Browser_Timers) */
    s32 unk6901C;  /* 0x6901C: set to 3 when a browser that is on its first step is left (release_page_for_quit) */
    u8 unk69020[0x6A000 - 0x69020];
} NetBrowserWork;
typedef char NetBrowserWork_size_check[(sizeof(NetBrowserWork) == 0x6A000) ? 1 : -1];

extern NetBrowserWork *gBrowserWork;

#endif
