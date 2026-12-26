/* BOTH GAMES | online > lobby > web pages > drawing > work_objects.c */
/* NETWK.BIN: the work objects of the browser's layers: taking one, giving it back, stepping and drawing them.

   The work area holds 512 slots. Free slots form a chain; a slot taken for a layer joins that layer's list at the
   front or the back, and each frame the layer's objects step (update) and draw (draw). The browser's other files see
   an object as a BrowserObj, which names the first 0x70 bytes of a slot; a slot is 0x80 bytes (NetBsWork).

   Mostly from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c. */
#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/lobby_globals.h"
#include "capcom/nethttp.h"
#include "netwk_browser.h"
#include "collection_f2.h"


/* Strings the browser's work objects into the free list.
   File 1 JP/US + File 2 only.
   Both games. */
void BrowserWork_InitFreeList(void) {
    NetBsWork *w;
    s32 i;

    gBrowserWork->freeWorks = gBrowserWork->works;
    w = gBrowserWork->works;
    for (i = 0; i < 511; i++, w++) {
        w->next = w + 1;
    }
}

/* Takes the first work object off the browser's free list and returns it.
   File 1 JP/US + File 2 only. */
/* Takes the first work object off the browser's free list; NULL when none is left.
   match: static, so that PageObj_Alloc keeps its arguments in a1 and a2 across the call.
   File 1 JP/US + File 2 only.
   Both games. */
static NetBsWork *BrowserWork_TakeFree(void) {
    NetBsWork **head = &gBrowserWork->freeWorks;
    NetBsWork *w = *head;

    if (w != 0) {
        *head = w->next;
    }
    return w;
}

/* Clears work object w and puts it back on the browser's free list.
   File 1 JP/US + File 2 only.
   Both games. */
void PageObj_ReturnToPool(NetBsWork *w) {
    memset(w, 0, sizeof(NetBsWork));
    w->next = gBrowserWork->freeWorks;
    gBrowserWork->freeWorks = w;
}

/* Takes a free work object and puts it on layer's list, at the front or (atTail != 0) at the end.
   File 1 JP/US + File 2 only.
   Both games. */
BrowserObj *PageObj_Alloc(s32 layer, s32 atTail) {
    NetBsWork *w = BrowserWork_TakeFree();
    NetBsWork *old;

    if (w == 0) {
        return 0;
    }
    w->layer = layer;
    if (atTail == 0) {
        old = gBrowserWork->layers[layer];
        w->next = old;
        gBrowserWork->layers[layer] = w;
        w->prev = 0;
        if (old == 0) {
            gBrowserWork->tails[layer] = w;
        } else {
            old->prev = w;
        }
    } else {
        old = gBrowserWork->tails[layer];
        w->prev = old;
        gBrowserWork->tails[layer] = w;
        w->next = 0;
        if (old == 0) {
            gBrowserWork->layers[layer] = w;
        } else {
            old->next = w;
        }
    }
    return (BrowserObj *)w;
}

/* Takes work object w off its layer's list and gives it back to the free list.
   File 1 JP/US + File 2 only.
   Both games. */
void PageObj_Free(BrowserObj *obj) {
    NetBsWork *w = (NetBsWork *)obj;
    NetBsWork *prev = w->prev;

    if (prev == 0) {
        NetBsWork *next = w->next;

        gBrowserWork->layers[w->layer] = next;
        if (next == 0) {
            gBrowserWork->tails[w->layer] = 0;
        } else {
            next->prev = 0;
        }
    } else if (w->next == 0) {
        gBrowserWork->tails[w->layer] = prev;
        prev->next = 0;
    } else {
        prev->next = w->next;
        w->next->prev = w->prev;
    }
    PageObj_ReturnToPool(w);
}

/* Runs the step of every active work object of a layer.
   File 1 JP/US + File 2 only.
   Both games. */
void BsWorkMove(s32 layer) {
    NetBsWork *w = gBrowserWork->layers[layer];

    while (w != 0) {
        NetBsWork *next = w->next;

        if (w->active != 0) {
            w->task(w);
        }
        w = next;
    }
}

/* Draws every visible work object of a layer.
   File 1 JP/US + File 2 only.
   Both games. */
void PageObj_DrawLayer(s32 layer) {
    NetBsWork *w = gBrowserWork->layers[layer];

    while (w != 0) {
        NetBsWork *next = w->next;

        if (w->drawn != 0) {
            w->trans(w);
        }
        w = next;
    }
}
