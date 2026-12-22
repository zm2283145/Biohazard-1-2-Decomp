/* FILE 1 ONLY | online > lobby > rooms and floors > list_scroll_f1.c */
/* NETWK.BIN: a paged list's scrolling. */
#include "common.h"
#include "menu_ver.h"

/* The state of one paged list. */
typedef struct {
    u8 unk0;                    /* 0x00 */
    s8 step;                    /* 0x01 */
    u8 unk2;                    /* 0x02 */
    u8 unk3;
    s8 page;                    /* 0x04 */
    u8 unk5;
    s8 top;                     /* 0x06: the first row shown */
    s8 lineHeight;              /* 0x07 */
    s8 rows;                    /* 0x08 */
    s8 shown;                   /* 0x09 */
    u8 unkA[0x14 - 0xA];
    s16 offset;                 /* 0x14: pixels scrolled within a row */
    s16 last;                   /* 0x16: the last top row */
} PagedList;

extern s8 D_0023B814[4];             /* rows shown per page kind */

s32 input_pressed(s32);
s32 test_requested_held_menu_input_mask(u32);
void request_bank12_sound_by_event(s32);

/* One frame of scrolling a list: up and down move it a row at a time, left and right two rows at a time, and the
   cancel button closes it.
   File 1 only. */
s32 PagedList_Scroll(u8 *source, PagedList *list) {
    switch (list->step) {
    case 0:
        list->offset = 0;
        list->step++;
        list->top = 0;
        list->lineHeight = 6;
        list->rows = source[0x5BF4];    /* the caller's row count, past the fields its work type names */
        list->shown = D_0023B814[list->page];
        list->last = list->rows - list->shown - 1;
        break;
    case 1:
        if (input_pressed(PAD_BACK) != 0) {
            list->unk0 = 0;
            list->step = 0;
            list->unk2 = 0;
            request_bank12_sound_by_event(2);
            break;
        }
        if (test_requested_held_menu_input_mask(0x10001) != 0) {
            list->offset += list->lineHeight;
            if (list->top == 0 && list->offset > 0) {
                list->offset = 0;
            }
        } else if (test_requested_held_menu_input_mask(0x20002) != 0) {
            list->offset -= list->lineHeight;
            if (list->top > list->rows - list->shown - 1 && list->offset < 0) {
                list->offset = 0;
            }
        } else if (test_requested_held_menu_input_mask(0x40004) != 0) {
            list->offset += (s16)(list->lineHeight * 2);
            if (list->top == 0 && list->offset > 0) {
                list->offset = 0;
            }
        } else if (test_requested_held_menu_input_mask(0x80008) != 0) {
            list->offset -= (s16)(list->lineHeight * 2);
            if (list->top > list->rows - list->shown - 1 && list->offset < 0) {
                list->offset = 0;
            }
        }
        if (list->offset < -100) {
            list->top++;
            if (list->rows - list->shown < list->top) {
                list->top = list->top - 1;
            }
            list->offset = 0;
        } else if (list->offset > 100) {
            list->top--;
            if (list->top < 0) {
                list->top = 0;
            }
            list->offset = 0;
        }
        break;
    }
    return 1;
}
