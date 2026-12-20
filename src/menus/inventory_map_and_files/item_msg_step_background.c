/* BOTH GAMES | menus > inventory map and files > item_msg_step_background.c */
/* The file, map, message and inventory screens. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "item_msg_bg.h"

/* The four layers cover the whole screen. set_files_background_draw_list
   fills in the second layer's UV slots when the background is loaded. */
FileBgSprite D_006FF860[4] = {
    { 0, 0, 640, 512, 0, 0, 512, 512, 0xFFFFFF00, 0x80FFFFFF, 0, 6, 0, 0, 1, 0, 1, 0, NULL },
    { 0, 0, 640, 512, 0, 0, 256, 256, 0xFFFFFF00, 0x20FFFFFF, 1, 0, 0, 0, 1, 1, 2, 1, NULL },
    { 0, 0, 640, 512, 0, 0, 512, 512, 0xFFFFFF00, 0x80FFFFFF, 0, 4, 0, 0, 1, 0, 1, 0, NULL },
    { 0, 0, 640, 512, 0, 0, 512, 512, 0xFFFFFF00, 0x10FFFFFF, 0, 5, 0, 0, 1, 0, 3, 0, NULL },
};

/* Drawn last when there is a packet to submit. */
FileBgSprite D_006FFB40 = {
    0, 0, 640, 512, 0, 0, 16, 16, 0xFFFFFF00, 0x80FFFFFF, 0, 12, 0, 0, 0, 0, 3, 0, NULL,
};

extern s32 gMapScreen[];

extern s32 D_00281DB4[];    /* 0 when the display draws half the lines */

/* The item message window's background (its picture scrolls by scroll, a 0x200 wide wrap). */
typedef struct {
    u8 unk0[0x78];
    s32 scroll;     /* 0x78 */
} ItemMsgBg;

/* match: declared without a prototype, as the original callers see it (the arguments are passed as plain ints). */

typedef struct {
    u8 pad0[0x1C];
    u32 *clut;          /* 0x1C: the palettes after the image */
    u8 pad20[0x84 - 0x20];
    s32 sparkFrame;     /* 0x84 */
    u8 pad88[0x58C - 0x88];
    s32 tintSteps;      /* 0x58C: how many steps the tint takes, from the virus level */
    s32 virusLevel;     /* 0x590 */
} FileBgTint;

extern FileBgTint *gFilesBackground;

extern u8 D_00723F9E[];

/* Scrolls and draws the item-message or file-screen background packet, submits it to VIF1, and flips its buffer.
   Both games. */
void queue_menu_background(s32 onlySpark) {
    ItemMsgBgDraw *bg = (ItemMsgBgDraw *)gFilesBackground;
    s32 i;
    FileBgSprite *spr;
    u64 *uv;
    s32 v0;
    s32 v1;
    u32 *p;

    if (bg != NULL) {
        if (D_003065D5[0] != 1) {
            gMapScreen[0] = 0;
        } else {
            if (gMapScreen[0] != 0) {
                if (onlySpark == 1) {
                    return;
                }
            }
            if (onlySpark == 1) {
                func_006AAE20();
            } else {
                bg->scroll -= 2;
                if (bg->scroll < 0) {
                    bg->scroll += 0x800;
                }
                for (i = 0, spr = D_006FF860; i < 4; i++, spr++) {
                    append_background_sprite(spr);
                }
                uv = bg->uv[bg->side];
                if (uv != NULL) {
                    v0 = bg->scroll;
                    v1 = v0 + 0x1800;
                    if (D_00281DB4[0] == 0) {
                        v0 >>= 1;
                        v1 >>= 1;
                    }
                    uv[0] = (s64)v0 << 16;
                    uv[2] = ((s64)v1 << 16) | 0x1800;
                }
                if (gOpenMenuPage[0] == 1) {
                    switch (D_00723F9E[0]) {
                    case 0:
                        func_006AA210(onlySpark);
                        func_006AAE20();
                        break;
                    case 1:
                    case 2:
                        break;
                    }
                    draw_screen_tab_strip();
                    advance_background_scroll((ItemMsgBg *)bg);
                }
            }
            if (bg->count != 0) {
                append_background_sprite(&D_006FFB40);
                p = bg->cur;
                p[0] = 0xF0000000;
                p[1] = 0;
                p[2] = 0;
                p[3] = 0;
                flPS2DmaAddQueue(bg->tag[bg->side] & 0x0FFFFFFF, (DmaQueue *)flPs2VIF1Control);
            }
        }
        bg->side ^= 1;
        bg->cur = bg->buf[bg->side];
        bg->count = 0;
    }
}
