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

void *memset(void *dst, s32 c, u32 n);

/* Strings the browser's work objects into the free list.
   Both games. */
void link_browser_free_node_pool(void) {
    NetBsWork *w;
    s32 i;

    D_0023C08C->freeWorks = D_0023C08C->works;
    w = D_0023C08C->works;
    for (i = 0; i < 511; i++, w++) {
        w->next = w + 1;
    }
}

/* Takes the first work object off the browser's free list and returns it.
   Both games. */
/* match: static, so that PageObj_Alloc keeps its arguments in a1 and a2 across the call.
   Both games. */
static NetBsWork *pop_browser_fixed_node_pool_head(void) {
    NetBsWork **head = &D_0023C08C->freeWorks;
    NetBsWork *w = *head;

    if (w != 0) {
        *head = w->next;
    }
    return w;
}

/* Clears work object w and puts it back on the browser's free list.
   Both games. */
void PageObj_ReturnToPool(NetBsWork *w) {
    memset(w, 0, sizeof(NetBsWork));
    w->next = D_0023C08C->freeWorks;
    D_0023C08C->freeWorks = w;
}

/* Takes a free work object and puts it on layer's list, at the front or (atTail != 0) at the end.
   Both games. */
BrowserObj *PageObj_Alloc(s32 layer, s32 atTail) {
    NetBsWork *w = pop_browser_fixed_node_pool_head();
    NetBsWork *old;

    if (w == 0) {
        return 0;
    }
    w->layer = layer;
    if (atTail == 0) {
        old = D_0023C08C->layers[layer];
        w->next = old;
        D_0023C08C->layers[layer] = w;
        w->prev = 0;
        if (old == 0) {
            D_0023C08C->tails[layer] = w;
        } else {
            old->prev = w;
        }
    } else {
        old = D_0023C08C->tails[layer];
        w->prev = old;
        D_0023C08C->tails[layer] = w;
        w->next = 0;
        if (old == 0) {
            D_0023C08C->layers[layer] = w;
        } else {
            old->next = w;
        }
    }
    return (BrowserObj *)w;
}

/* Takes work object w off its layer's list and gives it back to the free list.
   Both games. */
void PageObj_Free(BrowserObj *obj) {
    NetBsWork *w = (NetBsWork *)obj;
    NetBsWork *prev = w->prev;

    if (prev == 0) {
        NetBsWork *next = w->next;

        D_0023C08C->layers[w->layer] = next;
        if (next == 0) {
            D_0023C08C->tails[w->layer] = 0;
        } else {
            next->prev = 0;
        }
    } else if (w->next == 0) {
        D_0023C08C->tails[w->layer] = prev;
        prev->next = 0;
    } else {
        prev->next = w->next;
        w->next->prev = w->prev;
    }
    PageObj_ReturnToPool(w);
}

/* Runs the step of every active work object of a layer.
   Both games. */
void BsWorkMove(s32 layer) {
    NetBsWork *w = D_0023C08C->layers[layer];

    while (w != 0) {
        NetBsWork *next = w->next;

        if (w->active != 0) {
            w->task(w);
        }
        w = next;
    }
}

/* Draws every visible work object of a layer.
   Both games. */
void PageObj_DrawLayer(s32 layer) {
    NetBsWork *w = D_0023C08C->layers[layer];

    while (w != 0) {
        NetBsWork *next = w->next;

        if (w->drawn != 0) {
            w->trans(w);
        }
        w = next;
    }
}
