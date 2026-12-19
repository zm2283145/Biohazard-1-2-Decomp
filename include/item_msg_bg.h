#ifndef ITEM_MSG_BG_H
#define ITEM_MSG_BG_H

/* Scrolling and packet submission for the item-message and file-screen backgrounds. */

#include "common.h"

typedef struct DmaQueue DmaQueue;
typedef struct FileBgSprite FileBgSprite;

typedef struct {
    u8 pad0[0x20];
    u32 tag[2];
    u32 *buf[2];
    s32 side;
    u32 *cur;
    u8 pad38[0x50 - 0x38];
    u64 *uv[2];
    u8 pad58[0x68 - 0x58];
    s32 scroll;
    u8 pad6C[0x84 - 0x6C];
    s32 count;
} ItemMsgBgDraw;

extern u8 D_003065D5[];
extern u8 D_006FF860[4][36];
extern u8 D_006FFB40[36];
extern u8 gOpenMenuPage[];
extern u32 flPs2VIF1Control[];

s32 flPS2DmaAddQueue(u32 entry, DmaQueue *q);
void func_006AAE20(void);
void append_background_sprite(FileBgSprite *p);
void func_006AA210(s32 onlySpark);
void draw_screen_tab_strip(void);
void queue_menu_background(s32 onlySpark);

#endif
