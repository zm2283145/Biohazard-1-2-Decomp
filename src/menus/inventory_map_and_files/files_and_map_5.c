/* BOTH GAMES | menus > inventory map and files > files_and_map_5.c */
/* The item and file icons as GS packets (palette and texture uploads, sprites), the selected player of the item
   screen and the cursor movement over single and double cells. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "effect.h"
#include "uiscreen.h"
#include "object.h"
#include "game.h"
#include "menu_player_items.h"

/* Labels the code reads by their absolute addresses (File 1, File 2). */
extern u8 D_003065D5[];
extern u8 D_003137F5[];

typedef struct {
    s32 active;       /* 0x00 */
    u8 pad04[0x1C];
    u32 tagA[2];      /* 0x20 */
    u32 *bufA[2];     /* 0x28 */
    s32 sideA;        /* 0x30 */
    u32 *curA;        /* 0x34 */
    u8 pad38[0x10];
    s32 pendingA;     /* 0x48 */
    s32 prevPendingA; /* 0x4C */
    u8 pad50[0x5C];
    u32 tagB[2];      /* 0xAC */
    u32 *bufB[2];     /* 0xB4 */
    s32 sideB;        /* 0xBC */
    u32 *curB;        /* 0xC0 */
    u8 padC4[0xC];
    s32 pendingB;     /* 0xD0 */
} MapDraw;

extern MapDraw gMapScreen;
extern u32 flPs2VIF1Control[];
s32 flPS2DmaAddQueue(u32 entry, void *q);
void flSetRenderState(s32 cmd, u32 arg);

/* An item icon: its texture size, GS addresses and the placement values of its sprite. */
typedef struct {
    u8 pad00[4];
    s32 texW;           /* 0x04 */
    u8 pad08[0x30];
    u32 tbp;            /* 0x38 */
    u32 cbp;            /* 0x3C */
    u8 pad40[0x10];
    s32 sprW;           /* 0x50 */
    u8 pad54[4];
    s32 sprX;           /* 0x58 */
    s32 sprY;           /* 0x5C */
    u32 depth;          /* 0x60 */
    s32 clutIndex;      /* 0x64 */
    u32 color;          /* 0x68 */
} ItemIcon;

extern s32 D_00281DBC[];
extern s32 D_00281DC0[];
extern s32 D_00281DB4[];
u32 *append_gs_image_upload_dma_packet();

/* Queues an item icon's texture upload, then draws it as one textured sprite; shift scales the sprite width. */
u32 *append_item_icon_sprite(ItemIcon *icon, u32 *p, u32 src, s32 shift);
extern u8 gGamePlayerNo[];

extern DrawObjFull gPlayers[];
extern u8 D_0048BF7E[];
extern u8 D_0048C016[];
extern u8 D_00720BE0[];

void close_status_menu(void);
void rebuild_menu_player_list(void);
void Menu_LoadPlayerItems(UiScreen *scr, s32 player, s32 reset);
void ItemMenu_Run(void);
s32 move_bounded_byte_cursor(UiScreen *s, u8 *cur, s32 limit);

/* One slot of a player's item list. A slot with bit 7 of `present` set is two columns wide. */
typedef struct {
    u8 present;
    u8 pad1[0x98 - 1 + INVCELL_EXTRA];
} CursorSlot;

/* One player's part of the menu state: the item list starts 0x20 into it (stride 0x720 per player). */
typedef struct {
    u8 unk0[0x20];
    CursorSlot slot[12];
} PlayerItems;

#define PLAYER_ITEMS(ui, player) ((PlayerItems *)((u8 *)(ui) + (player) * (0x720 + 12 * INVCELL_EXTRA)))

#define WIDE_SLOT 0x80

void request_bank_zero_sound_event_two(void);

/* Sends the buffered item icon map packet to the drawing hardware and swaps the packet buffers.
   Both games. */
void send_item_icon_packets(void) {
    MapDraw *d = &gMapScreen;
    u32 *p;

    if (*(u8 *)VER_LABEL(D_003065D5, D_003137F5) != 1) {
        gMapScreen.active = 0;
    } else if (d->active != 0 && d->pendingA != 0) {
        flSetRenderState(0x63, 0x10000);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x6C, 0);
        p = d->curA;
        p[0] = 0xF0000000;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        flPS2DmaAddQueue(d->tagA[d->sideA] & 0x0FFFFFFF, flPs2VIF1Control);
        flSetRenderState(0x6C, 1);
    }
    d->sideA ^= 1;
    d->curA = d->bufA[d->sideA];
    d->prevPendingA = d->pendingA;
    d->pendingA = 0;
}

/* Sends the buffered file icon packet to the drawing hardware and swaps the packet buffers.
   Both games. */
void enqueue_file_icon_packet(void) {
    MapDraw *d = &gMapScreen;
    u32 *p;

    if (*(u8 *)VER_LABEL(D_003065D5, D_003137F5) != 1) {
        gMapScreen.active = 0;
    } else if (d->pendingB != 0) {
        flSetRenderState(0x63, 0x10000);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x6C, 0);
        p = d->curB;
        p[0] = 0xF0000000;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        flPS2DmaAddQueue(d->tagB[d->sideB] & 0x0FFFFFFF, flPs2VIF1Control);
        flSetRenderState(0x6C, 1);
    }
    d->pendingB = 0;
    d->sideB ^= 1;
    d->curB = d->bufB[d->sideB];
}
#ifdef NON_MATCHING   /* 194 vs 192 instructions: the height lives in t3 and the sprite x offset in a2 where the original has a2 and a3; the sprite and texture packet words are identical */

/* Appends the draw packet of an item icon: the upload of its texture, then one textured sprite scaled to the screen
   width and placed from the icon's own position. Returns the end of the packet.
   Both games. */
u32 *append_item_icon_sprite(ItemIcon *icon, u32 *p, u32 src, s32 shift) {
    s32 i;
    s32 offY;
    u32 height;
    s32 offX;
    s32 x;
    s32 y;
    u32 width;
    u32 texW;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    u32 cbp;
    f32 scale;

    p = append_gs_image_upload_dma_packet(p, src, icon->tbp, 1, 0x13, 0, 0, icon->texW, icon->texW);
    offY = icon->sprY << 4;
    x = ((0x1000 - D_00281DBC[0]) / 2) << 4;
    y = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    height = icon->sprW << 4;
    scale = (f32)D_00281DBC[0] / 640.0f;
    offX = (s32)((f32)(icon->sprX << 4) * scale);
    width = (u32)((f32)(height >> shift) * scale);
    if (D_00281DB4[0] == 0) {
        offY >>= 1;
        height >>= 1;
    }
    x0 = x + offX;
    y0 = y + offY;
    x1 = x0 + width;
    y1 = y0 + height;
    cbp = icon->cbp;
    texW = icon->texW << 4;
    for (i = 0; i < icon->clutIndex; i++, cbp += 4) {
    }
    p[0] = 0x10000008;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000008;
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = ((icon->tbp | ((((u64)0x9930 << 16) | 0x4000) | ((u64)5 << 32))) | ((u64)cbp << 37)) |
                    ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6;
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14;
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156;
    ((u64 *)p)[13] = icon->color;
    ((u64 *)p)[14] = 0;
    ((u64 *)p)[15] = ((u64)x0 | ((u64)y0 << 16)) | ((u64)icon->depth << 32);
    ((u64 *)p)[16] = (u64)(texW >> shift) - 8 | ((u64)(texW - 8) << 16);
    ((u64 *)p)[17] = ((u64)x1 | ((u64)y1 << 16)) | ((u64)icon->depth << 32);
    return p + 36;
}
#endif

/* Keeps the inventory screen's owner on the selected player, unless the current owner is still one of its four
   listed players.
   Both games. */
void reset_selected_player_if_unlisted(void) {
    u8 sel;
    s32 i;
    u8 *owner;
    UiScreen *p;

    p = D_0023BFBC;
    sel = gGamePlayerNo[0];
    if (p->sel != sel) {
        owner = &p->sel;
        for (i = 0; i < 4; i++) {
            if (p->players[i] == *owner) {
                return;
            }
        }
        *owner = sel;
    }
}

/* Tells whether the selected player's screen must close, and closes it when it must.
   @bug: the test (D_0048C016[0] & (1 << me)) == 1 is true only for player 0, so for every other player the mask
   never closes the screen.
   Both games. */
s32 close_menu_if_not_usable(void) {
    DrawObjFull *p;
    s32 me = gGamePlayerNo[0];
    u8 sel = D_0023BFBC->sel;

    if (sel != me) {
        return 0;
    }
    p = &gPlayers[sel];
    if (p->status & VER(0x120, 0x140)) {
        close_status_menu();
        return 1;
    }
    if (p->motionKind != 9 && D_0048BF7E[0] == 0) {
        close_status_menu();
        return 1;
    }
    if ((D_0048C016[0] & (1 << me)) == 1) {
        close_status_menu();
        return 1;
    }
    return 0;
}

/* Draws the player status screen: rebuilds its list and draws the page the screen is on.
   Both games. */
void update_item_page(void) {
    u8 *page = D_00720BE0;
    s32 i;

    if (close_menu_if_not_usable() != 1) {
        rebuild_menu_player_list();
        for (i = 0; i < 4; i++) {
            if (D_0023BFBC->players[i] != 0xFF) {
                Menu_LoadPlayerItems(D_0023BFBC, D_0023BFBC->players[i], 0);
            }
        }
        switch (page[0]) {
        case 0:
            ItemMenu_Run();
            break;
        case 1:
            break;
        }
        D_0023BFBC->unk6 += 0x100;
    }
}

/* Moves a menu cursor by the pressed direction (steps of 2 vertically, 1 horizontally) within a limit; returns 1
   if it moved.
   Both games. */
s32 move_bounded_byte_cursor(UiScreen *s, u8 *cur, s32 limit) {
    u16 bits = s->repeat;
    s32 v;

    if ((bits & 1) && (v = *cur - 2) >= 0) {
        *cur = v;
    } else if ((bits & 2) && (v = *cur + 2) < limit) {
        *cur = v;
    } else if ((bits & 8) && (v = *cur) < limit - 1) {
        *cur = v + 1;
    } else if ((bits & 4) && (v = *cur) > 0) {
        *cur = v - 1;
    } else {
        return 0;
    }
    return 1;
}

/* Moves the cursor over the selected player's two-column item grid with the direction buttons, stepping over both
   halves of a wide slot, and plays the cursor sound when it moves.
   Both games. */
void move_item_cursor(UiScreen *input, s32 count, u8 *cursor) {
    s32 wide;
    s32 pos;
    s32 i;
    u8 *sel;
    UiScreen *ui;
    s32 column;
    u8 old;

    i = 0;
    column = 0;
    old = *cursor;
    ui = D_0023BFBC;
    pos = old;
    sel = &ui->sel;
    for (; i < pos; i++) {
        if (PLAYER_ITEMS(ui, *sel)->slot[i].present & WIDE_SLOT) {
            column += 2;
        } else {
            column += 1;
        }
    }
    switch (input->repeat & 0xF) {
    case 1:
        if (pos > 1) {
            wide = PLAYER_ITEMS(ui, *sel)->slot[pos].present & WIDE_SLOT;
            pos--;
            if (!wide) {
                if (!(PLAYER_ITEMS(ui, *sel)->slot[pos].present & WIDE_SLOT) && pos > 0) {
                    pos--;
                }
            }
        }
        break;
    case 2:
        if (column + 2 < count) {
            if (pos != count - 1) {
                wide = PLAYER_ITEMS(ui, *sel)->slot[pos].present & WIDE_SLOT;
                pos++;
                if (!wide) {
                    if (!(PLAYER_ITEMS(ui, *sel)->slot[pos].present & WIDE_SLOT) && pos < count - 1) {
                        pos++;
                    }
                }
            }
        }
        break;
    case 8:
        if (!(PLAYER_ITEMS(ui, *sel)->slot[pos].present & WIDE_SLOT) && column % 2 == 0) {
            pos++;
        }
        break;
    case 4:
        if (!(PLAYER_ITEMS(ui, *sel)->slot[pos].present & WIDE_SLOT) && column % 2 != 0) {
            pos--;
        }
        break;
    }
    if (pos != old) {
        *cursor = pos;
        request_bank_zero_sound_event_two();
    }
}

#ifdef VERSION_F1
/* Loads player's held or fallen items into scr->items[player], sets the player's alternate NPC display name and hand
   slot (-1 when none), marks two-column items in bit 7 of present, and refreshes the room's storage cells.
   File 1 only. */
/* match: -O4 schedules the per-player stride and loop induction registers in the original order. */
#pragma push
#pragma optimization_level 4
void Menu_LoadPlayerItems(UiScreen *scr, s32 player, s32 reset) {
    DrawObjFull *o;
    s32 nameIdx;
    InvCellMenu *cell;
    u8 *deadSlots;
    s16 *handOut;
    s32 i;
    s16 *handOut2;
    ItemInfoMenu *info;
    u8 wide;

    if (reset == 1) {
        memset(scr, 0, 0x3138);
        scr->sel = player;
        player = scr->sel;
    }
    o = &gPlayers[player];
    ((UiScreen *)((u8 *)(player * 10) + (s32)D_0023BFBC))->unk310E[0] = 0;
    nameIdx = find_npc_model_name_index(*(u16 *)(D_00477984 + player * sizeof(DrawObjFull)) - 1);
    if (nameIdx >= 0) {
        strcpy((char *)&((UiScreen *)((s32)D_0023BFBC + player * 10))->unk310E[0],
               get_alternate_character_name(nameIdx));
    }
    cell = (InvCellMenu *)&scr->items[player][0];
    ((UiHandSlots *)((u8 *)(player * 2) + (s32)scr))->handSlot[0] = -1;
    if (player != gGame.playerNo && (o->status & 0x4A0)) {
        D_00720BD5[player] = 1;
        D_0023BFBC->unk3109[player] = 8;
        i = 0;
        deadSlots = ((u8 (*)[8])&D_0048AC10)[player];
        for (; i < D_0023BFBC->unk3109[player]; i++, cell++) {
            u8 *slotPtr = &((DeadSlotRow *)&deadSlots[i])->slot;

            cell->present = (*slotPtr != 0);
            if (!cell->present) {
                memset(cell, 0, sizeof(*cell));
                continue;
            }
            cell->slot = *slotPtr;
            fill_item_cell_text(gRoomItems[cell->slot], cell);
            info = ItemSlot_GetInfo(cell->slot);
            if (info == NULL) {
                cell->present = 0;
            } else {
                cell->flags = info->flags;
                cell->col = info->col;
                cell->row = info->row;
                wide = (cell->desc != NULL) ? cell->desc[2] : 0;
                cell->present |= (u8)((wide & 1) << 7);
            }
        }
    } else {
        D_00720BD5[player] = 0;
        if (player != gGame.playerNo && o->character == 6) {
            handOut = &((UiHandSlots *)((s32)scr + player * 2))->handSlot[0];
            i = 0;
            D_0023BFBC->unk3109[player] = 8;
            for (; i < D_0023BFBC->unk3109[player]; i++, cell++) {
                if (i < 4) {
                    cell->present = (o->items[i] != 0);
                } else {
                    cell->present = (o->extraItems[i - 3] != 0);
                }
                if (!cell->present) {
                    memset(cell, 0, sizeof(*cell));
                    continue;
                }
                if (i < 4) {
                    cell->slot = o->items[i];
                } else {
                    cell->slot = o->extraItems[i - 3];
                }
                fill_item_cell_text(gRoomItems[cell->slot], cell);
                info = ItemSlot_GetInfo(cell->slot);
                if (info == NULL) {
                    cell->present = 0;
                } else {
                    cell->flags = info->flags;
                    cell->col = info->col;
                    cell->row = info->row;
                    wide = (cell->desc != NULL) ? cell->desc[2] : 0;
                    cell->present |= (u8)((wide & 1) << 7);
                    if (cell->slot == o->handItem) {
                        *handOut = o->handItem;
                    }
                }
            }
        } else {
            handOut2 = &((UiHandSlots *)((s32)scr + player * 2))->handSlot[0];
            i = 0;
            D_0023BFBC->unk3109[player] = 4;
            for (; i < D_0023BFBC->unk3109[player]; i++, cell++) {
                u8 *slotPtr = &o->items[i];

                cell->present = (*slotPtr != 0);
                if (!cell->present) {
                    memset(cell, 0, sizeof(*cell));
                    continue;
                }
                cell->slot = *slotPtr;
                fill_item_cell_text(gRoomItems[cell->slot], cell);
                info = ItemSlot_GetInfo(cell->slot);
                if (info == NULL) {
                    cell->present = 0;
                } else {
                    cell->flags = info->flags;
                    cell->col = info->col;
                    cell->row = info->row;
                    wide = (cell->desc != NULL) ? cell->desc[2] : 0;
                    cell->present |= (u8)((wide & 1) << 7);
                    if (cell->slot == o->handItem) {
                        *handOut2 = o->handItem;
                    }
                }
            }
        }
    }
    load_storage_cells(o);
}
#pragma pop
#endif
