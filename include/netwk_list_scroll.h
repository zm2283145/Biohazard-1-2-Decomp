/* BOTH GAMES | include > netwk_list_scroll.h */
#ifndef NETWK_LIST_SCROLL_H
#define NETWK_LIST_SCROLL_H

#include "common.h"

/* File 2's list screens: the screen's step bytes (its work's unk8D0) when they run a scrolling list. The scrolling is
   File 1's PagedList_Scroll, one byte further on. */
typedef struct ListScroll {
    s8 step;                        /* 0x0 */
    s8 sub;                         /* 0x1 */
    u8 unk2[2];
    s8 page;                        /* 0x4: the list shown (FrontMenu_MoveCursor switches it) */
    u8 unk5[2];
    s8 top;                         /* 0x7: the first row shown */
    s8 lineHeight;                  /* 0x8: how far the pad scrolls it a frame */
    s8 rows;                        /* 0x9: its rows */
    u8 shown;                       /* 0xA: the rows on screen */
    u8 unkB[0x14 - 0xB];
    s16 offset;                     /* 0x14: how far it is scrolled within a row */
    s16 last;                       /* 0x16: the last first row */
} ListScroll;

void ListWidget_Setup(s32 unused, ListScroll *w);

#endif
