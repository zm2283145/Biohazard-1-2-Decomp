#ifndef MENU_PLAYER_ITEMS_H
#define MENU_PLAYER_ITEMS_H

#include "common.h"
#include "object.h"

typedef struct {
    u32 flags;
    u8 pad4[8];
    s8 col;
    u8 padD[3];
    s8 row;
} ItemInfoMenu;

typedef struct {
    u8 present;
    u8 pad1[0x47];
    u32 flags;
    u8 slot;
    u8 pad4D;
    s8 row;
    s8 col;
    u8 pad50[0x94 + INVCELL_EXTRA - 0x50];
    u8 *desc;
} InvCellMenu;

typedef struct {
    u8 pad0[MENU_AT(0x304C)];
    s16 handSlot[4];
} UiHandSlots;

typedef struct {
    u8 pad[0x11D2];
    u8 slot;
} DeadSlotRow;

extern u8 D_00477984[];
extern u8 D_00720BD5[];
extern u8 gRoomItems[][0x3C];

s32 find_npc_model_name_index(s32 id);
char *get_alternate_character_name(s32 idx);
char *strcpy(char *dst, const char *src);
void *memset(void *s, int c, u32 n);
void fill_item_cell_text(void *rec, void *cell);
ItemInfoMenu *ItemSlot_GetInfo(u8 slot);
void load_storage_cells(DrawObjFull *o);

#endif
