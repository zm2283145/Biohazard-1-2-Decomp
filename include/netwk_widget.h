/* BOTH GAMES | include > netwk_widget.h */
#ifndef NETWK_WIDGET_H
#define NETWK_WIDGET_H
/* NETWK.BIN: the small screen objects allocate_first_free_overlay_callback hands out. Members are named by their
   offset. */
#include "common.h"

/* One text of a list draw_text_items draws (0xC bytes); the list ends at the item whose `end` is set. */
typedef struct {
    s8 end;
    s8 size;
    s8 color;
    s8 c;
    s16 x;
    s16 y;
    void *ptr;
} DrawItem;

typedef struct NetWidget {
    u8 inUse;                    /* 0x00: set when in use */
    u8 drawn;                    /* 0x01: set when drawn */
    u8 channel;                 /* 0x02: its channel (0x4C closes every channel's widgets) */
    s8 unk3;                    /* 0x03 */
    s8 step;                    /* 0x04 */
    u8 unk5[3];
    s8 unk8;                    /* 0x08 */
    s8 unk9;                    /* 0x09 */
    u8 unkA;
    s8 unkB;                    /* 0x0B */
    void *task;                 /* 0x0C: its task */
    void *unk10;                /* 0x10: depends on the widget; list widgets: the chosen line of the watched page */
    s16 unk14;                  /* 0x14 */
    s16 unk16;                  /* 0x16 */
    u8 unk18[0x22 - 0x18];
    s16 pic;                    /* 0x22: its picture's number (the room header widget uses the top bits as flags) */
    u16 flags;                  /* 0x24: flags */
    s16 x;                  /* 0x26 */
    s16 y;                  /* 0x28 */
    u8 unk2A[2];
    u32 colour;                  /* 0x2C: a colour */
    s32 unk30;                  /* 0x30 */
    s32 unk34;                  /* 0x34 */
    s8 unk38;                   /* 0x38 */
    u8 unk39;
    s16 fadeSpeed;                  /* 0x3A: how far unk40 moves back each frame */
    s16 unk3C;                  /* 0x3C: a size */
    s16 unk3E;                  /* 0x3E */
    s16 fade;                  /* 0x40: 0-0x3F */
    s16 unk42;                  /* 0x42 */
    s16 unk44;                  /* 0x44 */
    s16 unk46;                  /* 0x46 */
} NetWidget;

/* One widget of a screen's table (0xC bytes; a table ends at kind < 0): where it goes (pos, into a position
   table) and its task. */
typedef struct {
    s16 kind;
    s16 pos;
    u8 unk4;
    s8 chan;
    u8 pad6[2];
    void *fn;
} WidgetDef;

typedef struct {
    s16 x;
    s16 y;
} NetMenuPos;

/* One line of a list page's text (D_005DDBD0 and others by page) */
typedef struct {
    u8 unk0;
    s8 size;                        /* 0x1 */
    u8 unk2;
    s8 align;                       /* 0x3 */
    s16 x;                          /* 0x4 */
    s16 y;                          /* 0x6 */
    char *text;                     /* 0x8 */
} NetListLine;                      /* 0xC bytes */

#endif
