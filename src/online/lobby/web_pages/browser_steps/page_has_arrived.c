/* BOTH GAMES | online > lobby > web pages > browser steps > page_has_arrived.c */
/* NETWK.BIN: what the browser does once a page has been fetched. */
#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"


/* A page item as this pass sees it. */
typedef struct {
    u8 used;                        /* 0x00 */
    u8 unk1;
    u8 type;                        /* 0x02 */
    u8 unk3[0x34 - 3];
    f32 x;                          /* 0x34 */
    f32 y;                          /* 0x38 */
    u8 unk3C[0x60 - 0x3C];
    char *name;                     /* 0x60 */
} NetBsAnchor;

/* The page's item list, reached offset first as the original does. */
typedef struct {
    u8 unk0[0x5FFC0];
    NetBsAnchor *items[0x1F4];
} NetBsItemList;

#define ITEM (((NetBsItemList *)(i * 4 + (u8 *)D_0023C08C))->items[0])
#define STATE_S16(o) (*(s16 *)(D_0023C090 + (o)))
#define STATE_S32(o) (*(s32 *)(D_0023C090 + (o)))

s32 func_0056C450(void);
s32 func_0056CCC0(void);
void func_00565630(u8 *layer);
void MoveAndTransSet(void);
int strlen(const char *);
int strcmp(const char *, const char *);

#ifdef NON_MATCHING /* 244 of 245 instructions: how the item index is shared differs */
/* Takes the fetch result, then lays the new page out and scrolls to the anchor its address named. */
void func_00562880(void) {
    u16 i;
    u8 used;
    u8 *layer;

    if (STATE_S16(0x22) == 0) {
        STATE_S16(0x22) = 1;
    }
    if (STATE_S16(0x26) == 0) {
        STATE_S16(0x26) = 1;
    }
    STATE_S16(0x24) = 0x10;
    STATE_S16(0x28) = 0x10;
    if (D_0023C090[0x30] != 0) {
        switch ((s8)func_0056C450()) {
        case 0:
        case 1:
            return;
        case 2:
            break;
        case -1:
        case -2:
            *((u8 *)D_0023C08C + 0x60DC7) = 0;
            switch ((s8)func_0056CCC0()) {
            case 1:
                D_0023C090[0x30] = 0;
                D_0023C090[0x34] = 0;
                return;
            default:
                D_0023C090[0x30] = 0;
                D_0023C090[0x34] = 0;
                break;
            }
            break;
        case -9:
            D_0023C090[0x30] = 0;
            break;
        }
    }
    D_0023C08C->unk68E7E = 3;
    for (i = 0; i < 500; i++) {
        NetBsAnchor *item = ITEM;

        if (item == NULL || (used = item->used) == 0) {
            break;
        }
        if (item->type == 0xD && used == 1) {
            D_0023C08C->unk68E7E = 1;
        }
    }
    layer = &D_0023C08C->unk68E85;
    switch (*layer) {
    case 2:
    case 3:
        *layer = 1;
        break;
    }
    func_00565630(layer);
    if (strlen((char *)D_0023C090 + 0x43B) != 0) {
        for (i = 0; i < 500; i++) {
            if (ITEM == NULL || ITEM->used == 0) {
                break;
            }
            if (ITEM->type == 0xE && strcmp(ITEM->name, (char *)D_0023C090 + 0x43B) == 0) {
                STATE_S32(4) = ITEM->x;
                STATE_S32(8) = ITEM->y;
                if (STATE_S32(4) < 0) {
                    STATE_S32(4) = 0;
                }
                if (STATE_S32(0xC) - 0x248 < STATE_S32(4)) {
                    STATE_S32(4) = STATE_S32(0xC) - 0x248;
                } else {
                    STATE_S32(4) -= 0x14;
                }
                if (STATE_S32(8) < 0) {
                    STATE_S32(8) = 0;
                }
                if (STATE_S32(0x10) - 0x17C < STATE_S32(8)) {
                    STATE_S32(8) = STATE_S32(0x10) - 0x17C;
                } else {
                    STATE_S32(8) -= 0x28;
                }
                break;
            }
        }
    }
    MoveAndTransSet();
    D_0023C090[2]++;
    *((u8 *)D_0023C08C + 0x60DCB) = 0;
    if (*((u8 *)D_0023C08C + 0x60DC7) == 0) {
        D_0023C090[0x3A] = 0x10;
    }
}
#endif
