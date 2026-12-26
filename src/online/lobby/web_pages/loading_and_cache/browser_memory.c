/* BOTH GAMES | online > lobby > web pages > loading and cache > browser_memory.c */
/* NETWK.BIN: the browser's work area, its heap and its tables of texts. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "web_pages.h"
#include "collection_f2.h"
#include "browser_memory_decls.h"
#include "capcom/browser.h"

/* match: opt_propagation off makes the work pointer be read back from gBrowserWork for memset and the offsets, as the
   original does; with it on, the argument is passed straight through. */
#pragma push
#pragma opt_propagation off
/* Takes work as the browser's work area: clears it and points the browser's other pointers into it.
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_SetWorkArea(NetBrowserWork *work) {
    gBrowserWork = work;
    memset(gBrowserWork, 0, sizeof(NetBrowserWork));
    gBrowserAccount = gAccountTexts;
    gBrowserState = (BrowserState *)(gBrowserWork->urlWork + 4);
    gBrowserSub = (BrowserSub *)&gBrowserWork->urlWork[0x5CC];
    gPersonalDataEdit = (RegRecord *)gBrowserWork->personalEdit;
}

#pragma pop

/* String idx of table kind (2 to 8), or 0.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005B6B90 (the code of BsStrtblGet)
char *BsStrtblGet(int kind, int idx) {
    switch (kind) {
    case 2:
        return gErrorPageHtml[idx];
    case 3:
        return gBrowserMenuLabels[idx];
    case 4:
        return gStatusBarLabels[idx];
    case 5:
        return gLoginDialogTexts[idx];
    case 6:
        return gConnectionErrorTexts[idx];
    case 7:
        return gRegisterDialogTexts[idx];
    case 8:
        return gNetErrorDialogTexts[idx];
    }
    return 0;
}

/* Sets up the browser's heap in the first 0x1A000 bytes of its work: one list from the first cell to the last.
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_InitHeap(void) {
    memset(gBrowserWork->cells, 0, sizeof(gBrowserWork->cells));
    gBrowserWork->cells[0].used = 0x10;
    gBrowserWork->cells[0].id = (s32)((u8 *)gBrowserWork - 0x10);
    gBrowserWork->cells[0].next = &gBrowserWork->cells[511];
    gBrowserWork->cells[511].used = 1;
    gBrowserWork->cells[511].id = (s32)((u8 *)gBrowserWork + 0x1A000);
    gBrowserWork->cells[511].next = 0;
    memset(gBrowserWork, 0, 0x1A000);
}

/* The first unused cell of the browser's heap list.
   match: static in the same file, so BsMemAlloc keeps its values in temporary registers across the call
   File 1 JP/US + File 2 only.
   Both games. */
static NetMemCell *BrowserHeap_FindFreeCell(void) {
    s32 i;
    NetBrowserWork *w = gBrowserWork;

    for (i = 0; i < 512; i++) {
        if (w->cells[i].used == 0) {
            return &w->cells[i];
        }
    }
    return 0;
}

/* The heap list cell of the block at address id; 0 when there is none.
   File 1 JP/US + File 2 only.
   Both games. */
NetMemCell *_inet_mem_get_this_cell(s32 id) {
    NetMemCell *c = gBrowserWork->cells;
    NetMemCell *end = &gBrowserWork->cells[511];

    do {
        if (c->id == id) {
            return c;
        }
        c = c->next;
    } while (c != end);
    return 0;
}

/* Takes size bytes (rounded up to 16) from the first gap in the browser's heap; returns the address or 0.
   File 1 JP/US + File 2 only.
   Both games. */
s32 BsMemAlloc(u32 size) {
    NetMemCell *c;
    NetMemCell *end;
    NetMemCell *next;
    NetMemCell *n;

    if (size == 0) {
        return 0;
    }
    size += 0x10 - (size & 0xF);
    c = gBrowserWork->cells;
    end = &gBrowserWork->cells[511];
    for (;;) {
        next = c->next;
        if (size <= (u32)(next->id - (c->id + c->used))) {
            n = BrowserHeap_FindFreeCell();
            if (n == 0) {
                return 0;
            }
            n->used = size;
            n->id = c->id + c->used;
            n->next = c->next;
            c->next = n;
            return n->id;
        }
        if (next == end) {
            return 0;
        }
        c = next;
    }
}

/* Unlinks the heap list cell with the given id.
   File 1 JP/US + File 2 only.
   Both games. */
void BsMemFree(s32 id) {
    NetMemCell *prev = gBrowserWork->cells;
    NetMemCell *c = prev;
    NetMemCell *end = &gBrowserWork->cells[511];

    while (1) {
        if (c->next == end) {
            break;
        }
        c = prev->next;
        if (c->id == id) {
            c->used = 0;
            c->id = 0;
            prev->next = c->next;
            c->next = 0;
            break;
        }
        prev = c;
    }
}
