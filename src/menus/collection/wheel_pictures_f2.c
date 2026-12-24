// cc: mwcps2-3.0-011126 -O3 -str readonly
/* FILE 2 ONLY | menus > collection > wheel_pictures_f2.c */
/* DEMO.BIN, File 2 only: the wheel's pictures, filled from the list's entries. In a file of its own for its
   compiler: the game's code is MWCC 3.0's (its neighbours in lists_f2.c are 3.0b38's, which keeps `end` and the
   loop indexes in other registers, 24 words off at best). */
#include "common.h"
#include "demoui.h"
#include "src/menus/collection/f2_lists_decls.h"

/* Fills the wheel's pictures, elements 9 on, from two entries before the picked one around to it, and
   the one in the middle (element 19); hides elements 0-8.
   File 2 only. */
void fill_wheel_pictures(WheelState *s, WheelListWork *w) {
    s32 n = w->n;
    UiDef *d;
    s32 end;
    s32 first = s->first - 2;
    s32 i;
    UiElem *e;
    s32 k;
    s32 j;

    end = n + 9;
    if (first < 0) {
        first += n;
    }
    e = &w->elems[9];
    /* match: the game hides element 9 at the end of the function and jumps back into the fill: this goto loop
       (an older style of loop) gives that jump; the same store as a statement before the fill is 8 words off */
    goto hide_first;
fill:
    for (i = 9; i < end; i++) {
        if (w->unk759C != 0 && w->n - 1 == first && w->state == 10 && D_00308076[0] != 0) {
            d = D_00569E00;
        } else {
            d = &D_005692A0[first + 9];
        }
        if (d->page == 0xFF) {
            break;
        }
        e->page = d->page;
        first++;
        e->w = d->w;
        e->h = d->h;
        e->u0 = d->u0;
        e->v0 = d->v0;
        e->u1 = d->u1;
        e->v1 = d->v1;
        e++;
        if (first >= n) {
            first = 0;
        }
        k = i - 9;
        w->place[k] = k;
    }
    w->elems[19].page = D_0056941C[0];
    /* match: a do loop with a counter of its own (j); a for loop over i is 15 words off, the same loop over k 8 */
    j = 0;
    do {
        w->elems[j].anim = 0;
        w->elems[j].visible = 0;
        j++;
    } while (j < 9);
    return;
hide_first:
    e->visible = 0;
    goto fill;
}
