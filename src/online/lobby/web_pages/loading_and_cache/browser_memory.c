/* BOTH GAMES | online > lobby > web pages > loading and cache > browser_memory.c */
/* NETWK.BIN: the browser's work area, its heap and its tables of texts. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "web_pages.h"

extern u8 *D_0023C098;
extern u8 gAccountTexts[];
void *memset(void *, int, unsigned int);

/* the browser's string tables */
extern char *gErrorPageHtml[];
extern char *gBrowserMenuLabels[];
extern char *gLoginDialogTexts[];
extern char *gConnectionErrorTexts[];
extern char *gRegisterDialogTexts[];
extern char *gStatusBarLabels[2];

#ifdef VERSION_F2
extern char *gNetErrorDialogTexts[];     /* File 2: too big for small data */
#else
extern char *gNetErrorDialogTexts[2];
#endif

/* match: opt_propagation off makes the work pointer be read back from D_0023C08C for memset and the offsets, as the
   original does; with it on, the argument is passed straight through. */
#pragma push
#pragma opt_propagation off
/* Takes work as the browser's work area: clears it and points the browser's other pointers into it.
   Both games. */
void Browser_SetWorkArea(NetBrowserWork *work) {
    D_0023C08C = work;
    memset(D_0023C08C, 0, sizeof(NetBrowserWork));
    D_0023C098 = gAccountTexts;
    D_0023C090 = D_0023C08C->urlWork + 4;
    D_0023C094 = D_0023C08C->urlWork + 0x5CC;
    gPersonalDataEdit = D_0023C08C->personalEdit;
}

#pragma pop

/* String idx of table kind (2 to 8), or 0.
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
   Both games. */
void Browser_InitHeap(void) {
    memset(D_0023C08C->cells, 0, sizeof(D_0023C08C->cells));
    D_0023C08C->cells[0].used = 0x10;
    D_0023C08C->cells[0].id = (s32)((u8 *)D_0023C08C - 0x10);
    D_0023C08C->cells[0].next = &D_0023C08C->cells[511];
    D_0023C08C->cells[511].used = 1;
    D_0023C08C->cells[511].id = (s32)((u8 *)D_0023C08C + 0x1A000);
    D_0023C08C->cells[511].next = 0;
    memset(D_0023C08C, 0, 0x1A000);
}

/* The first unused cell of the browser's heap list.
   match: static in the same file, so BsMemAlloc keeps its values in temporary registers across the call
   Both games. */
static NetMemCell *find_free_browser_arena_desc(void) {
    s32 i;
    NetBrowserWork *w = D_0023C08C;

    for (i = 0; i < 512; i++) {
        if (w->cells[i].used == 0) {
            return &w->cells[i];
        }
    }
    return 0;
}

/* The heap list cell of the block at address id; 0 when there is none.
   Both games. */
NetMemCell *_inet_mem_get_this_cell(s32 id) {
    NetMemCell *c = D_0023C08C->cells;
    NetMemCell *end = &D_0023C08C->cells[511];

    do {
        if (c->id == id) {
            return c;
        }
        c = c->next;
    } while (c != end);
    return 0;
}

/* Takes size bytes (rounded up to 16) from the first gap in the browser's heap; returns the address or 0.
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
    c = D_0023C08C->cells;
    end = &D_0023C08C->cells[511];
    for (;;) {
        next = c->next;
        if (size <= (u32)(next->id - (c->id + c->used))) {
            n = find_free_browser_arena_desc();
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
   Both games. */
void BsMemFree(s32 id) {
    NetMemCell *prev = D_0023C08C->cells;
    NetMemCell *c = prev;
    NetMemCell *end = &D_0023C08C->cells[511];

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
