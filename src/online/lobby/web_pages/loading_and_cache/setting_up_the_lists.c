/* BOTH GAMES | online > lobby > web pages > loading and cache > setting_up_the_lists.c */
/* NETWK.BIN: sets up the browser's node lists. */
#include "common.h"
#include "netwk_browser.h"

/* A node of each of the browser's lists; every one starts with the link to the next. */
typedef struct PageNode {
    struct PageNode *next;
    u8 unk4[0x10C - 4];
    u8 *buffer;                     /* 0x10C: its 0x8000 bytes of page data */
    u8 unk110[4];
} PageNode;

typedef struct ImageNode {
    struct ImageNode *next;
    u8 unk4[0x11C - 4];
} ImageNode;

typedef struct HistoryNode {
    struct HistoryNode *next;
    u8 unk4[0x10C - 4];
} HistoryNode;

typedef struct RequestNode {
    struct RequestNode *next;
    u8 unk4[0x128 - 4];
} RequestNode;

/* Where the lists and their buffers sit in the browser's work area. */
typedef struct {
    u8 unk0[0x4A83C];
    RequestNode requests[20];       /* 0x4A83C */
} BrowserRequests;

extern PageNode *D_0023C074;
extern ImageNode *D_0023C070;
extern HistoryNode *D_0023C06C;
extern u8 *D_0023C068;
extern u8 *D_0023C064;
extern HistoryNode *BcRoute_cur;     /* the history's current page */
extern u8 BcCurrentPage[0x14];

void *memset(void *, int, u32);
void clear_browser_base_url_scratch_buffer(void);
void func_0056E280(void);

#define BASE ((u8 *)D_0023C08C)
#define REQUESTS (((BrowserRequests *)D_0023C08C)->requests)

/* Empties the browser's page, image, history and request lists and links their free nodes. */
void BrowserCache_Init(void) {
    s32 i;

    D_0023C074 = (PageNode *)(BASE + 0x46000);
    D_0023C070 = (ImageNode *)(BASE + 0x4633C);
    D_0023C06C = (HistoryNode *)(BASE + 0x486BC);
    D_0023C068 = BASE + 0x4A83C;
    D_0023C064 = BASE + 0x2A000;
    memset(D_0023C074, 0, 0x33C);
    *(PageNode **)D_0023C08C->unk4F370 = D_0023C074;
    for (i = 0; i < 2; i++) {
        D_0023C074[i].next = &D_0023C074[i + 1];
    }
    for (i = 0; i < 3; i++) {
        D_0023C074[i].buffer = BASE + (i << 15) + 0x2E000;
    }
    memset(D_0023C070, 0, 0x2380);
    *(ImageNode **)D_0023C08C->unk4F47C = D_0023C070;
    for (i = 0; i < 31; i++) {
        D_0023C070[i].next = &D_0023C070[i + 1];
    }
    memset(D_0023C06C, 0, 0x2180);
    *(HistoryNode **)D_0023C08C->unk4F588 = D_0023C06C;
    BcRoute_cur = D_0023C06C;
    for (i = 0; i < 31; i++) {
        D_0023C06C[i].next = &D_0023C06C[i + 1];
    }
    memset(BASE + 0x4A83C, 0, 0x1720);
    *(u8 **)D_0023C08C->unk4F694 = BASE + 0x4A83C;
    for (i = 0; i < 19; i++) {
        REQUESTS[i].next = &REQUESTS[i + 1];
    }
    memset(BcCurrentPage, 0, 0x14);
    clear_browser_base_url_scratch_buffer();
    func_0056E280();
}
