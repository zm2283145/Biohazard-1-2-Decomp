// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > room items > room_items.c */
/* The room's items: placements (item%03d%02d.tbl, by difficulty and a random pick), the item
   types and spots (item%03d.dat) and what the NPCs carry. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#include "gamedecl.h"
#include "vu0.h"

#ifdef VERSION_F2   /* File 2 names the things' draw function by its code address */
extern u8 func_00341EB0[];
#define D_00341EB0 func_00341EB0
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk716100;

/* Item spots: {3, n, n * 0x24 byte spots}, matched to the placed items by place. */
typedef struct {
    u16 unk0;
    u16 place;          /* 0x02 */
    f32 pos[3];         /* 0x04 */
    u16 unk10;
    u16 unk12;
    u8 unk14;
    u8 unk15;
    u16 unk16;
    f32 unk18[3];       /* 0x18 */
} ItemSpot;

/* What the NPCs carry (D_006EF550 per NPC model: {item, count}). */
typedef struct {
    u16 item;
    u16 count;
} NpcItem;

typedef struct {
    f32 v[3];
} ItemVec3;

typedef struct {
    u16 v;
    u8 unk2[2];
} Unk6EF3A0;

/* Per item shape (D_006EF080, 0x28 bytes): its footprint's corners (x, z) and its top and
   bottom. */
typedef struct {
    s32 corner[4][2];
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
} ItemShape;

/* An item spot zone's who-may-take test (0x44: 0 anyone, 1 the player numbered 0x46, 2 the
   character 0x46; 0x48 says whether that must or mustn't be so). */
typedef struct {
    u8 unk0[0x44];
    u16 test;           /* 0x44 */
    u16 val;            /* 0x46 */
    u16 want;           /* 0x48 */
} ZoneWho;

extern s32 D_0023BE5C;          /* items placed */
extern s16 D_0023BF6C;          /* item types */
extern u8 gItemCombos[0x300];
extern u8 D_007175A0[0x200];
extern u8 D_00716770[0x204];
extern u8 D_0048BDE2[0x20];
extern Unk716100 gItemTypeProps[0x81];
extern char D_00709810[];   /* "%s/item%03d%02d.tbl" */
extern char D_00709830[];   /* "data/rom/scene/item_set" */
extern char D_00709850[];   /* "item%03d%02d.tbl" */
extern char D_00709870[];   /* "%s/item%03d.dat" */
extern char D_00709880[];   /* "item%03d.dat" */
extern NpcItem D_006EF550[];
extern u32 D_0023BE14;

extern DrawObjFull gPlayers[];
extern RoomObjModel D_0039A3D0;
#ifdef VERSION_F2
extern u8 D_0075D114[][0x18]; /* File 2 keeps the item kind of each type in this table (the first byte of an 0x18-byte row) */
#endif
extern Unk6EF3A0 D_006EF3A0[][7];
extern ItemShape D_006EF080[];

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
s8 Item_TypeOfId(s16 id);
s32 sprintf(char *dst, const char *fmt, ...);
s32 Item_LoadPlacesOnline(u16 room);
s32 Item_LoadTypes(s32 *p);
s32 Item_LoadSpots(s32 *p);
s32 copy_counted_resource_property_rows(s32 *p);
s32 Char_GetItemRoom(DrawObjFull *obj);
void Char_AddItem(DrawObjFull *obj, u8 slot);
s16 func_00342450(s16 id);
#ifdef VERSION_F2
s16 func_00345610(ItemObj *o, s16 id);
#endif
void func_005AEA90(ItemObj *o, s32 a);
#ifdef VERSION_F2
void func_005B1910(ItemObj *o, s32 a);
#endif
void *ItemSlot_MakeObj(ItemSlot *e);
ItemInfo *ItemSlot_GetInfo(u8 i);
void ItemSlot_MakeArea(ItemSlot *e);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
s32 Zone_Free();
s32 create_active_type80_proxy(s32 index, s32 (*corners)[2], s32 top, s32 bottom);

void ItemSlot_GetCorners(ItemSlot *e, s8 shape, s32 (*out)[2]);

void ItemSlot_RemoveObj(u8 i);
ItemSlot *ItemSlot_New(s8 a, u16 place, u16 id);
ItemSlot *ItemSlot_FindOwned(s16 id, u16 *who);
DrawObjFull *Npc_FindByModel(s32 i);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *o);
#ifdef VERSION_F2
void *allocate_resource_instance_with_delayed_update_callback_candidate(u16 id, s32 a, s32 b);
#else
void *allocate_resource_instance_with_delayed_update_callback_candidate(u16 id, s32 a);
#endif

f32 func_00340100(s16 a);

f32 func_003400C0(s16 a);
void ItemObj_UpdateGlint(ItemObj *o);
void release_marked_instance(ItemObj *o);
void flmatScaleVector33(f32 *m, f32 *s);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);

#ifndef VERSION_F2
Unk6EF3A0 D_006EF3A0[8][7] = {
    {
        { 0, { 0, 0 } },
        { 0, { 0, 0 } },
        { 0, { 0, 0 } },
        { 2, { 0, 0 } },
        { 3, { 0, 0 } },
        { 4, { 0, 0 } },
        { 2, { 0, 0 } },
    },
    {
        { 0, { 0, 0 } },
        { 0, { 0, 0 } },
        { 0, { 0, 0 } },
        { 2, { 0, 0 } },
        { 3, { 0, 0 } },
        { 3, { 0, 0 } },
        { 1, { 0, 0 } },
    },
    {
        { 0, { 0, 0 } },
        { 0, { 0, 0 } },
        { 0, { 0, 0 } },
        { 2, { 0, 0 } },
        { 2, { 0, 0 } },
        { 2, { 0, 0 } },
        { 0, { 0, 0 } },
    },
    {
        { 0, { 0, 0 } },
        { 0, { 0, 0 } },
        { 0xC800, { 0, 0 } },
        { 2, { 0, 0 } },
        { 3, { 0, 0 } },
        { 6, { 0, 0 } },
        { 2, { 0, 0 } },
    },
    {
        { 0, { 0, 0 } },
        { 0xD000, { 0, 0 } },
        { 0xC800, { 0, 0 } },
        { 2, { 0, 0 } },
        { 5, { 0, 0 } },
        { 6, { 0, 0 } },
        { 2, { 0, 0 } },
    },
    {
        { 0, { 0, 0 } },
        { 0xD000, { 0, 0 } },
        { 0xC800, { 0, 0 } },
        { 2, { 0, 0 } },
        { 5, { 0, 0 } },
        { 5, { 0, 0 } },
        { 1, { 0, 0 } },
    },
    {
        { 0, { 0, 0 } },
        { 0, { 0, 0 } },
        { 0xC800, { 0, 0 } },
        { 2, { 0, 0 } },
        { 14, { 0, 0 } },
        { 6, { 0, 0 } },
        { 2, { 0, 0 } },
    },
    {
        { 0, { 0, 0 } },
        { 0, { 0, 0 } },
        { 0, { 0, 0 } },
        { 18, { 0, 0 } },
        { 3, { 0, 0 } },
        { 4, { 0, 0 } },
        { 2, { 0, 0 } },
    },
};

NpcItem D_006EF550[152] = {
    { 311, 1 },
    { 300, 1 },
    { 314, 1 },
    { 250, 30 },
    { 309, 1 },
    { 250, 20 },
    { 0xFFFF, 0 },
    { 309, 1 },
    { 0xFFFF, 0 },
    { 103, 40 },
    { 302, 1 },
    { 310, 1 },
    { 311, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 316, 1 },
    { 311, 1 },
    { 306, 1 },
    { 103, 40 },
    { 0xFFFF, 0 },
    { 301, 1 },
    { 103, 40 },
    { 0xFFFF, 0 },
    { 305, 1 },
    { 306, 1 },
    { 103, 40 },
    { 309, 1 },
    { 308, 1 },
    { 250, 10 },
    { 0xFFFF, 0 },
    { 304, 1 },
    { 103, 40 },
    { 0xFFFF, 0 },
    { 310, 1 },
    { 0xFFFF, 0 },
    { 303, 1 },
    { 0xFFFF, 0 },
    { 316, 1 },
    { 317, 1 },
    { 301, 1 },
    { 305, 1 },
    { 308, 1 },
    { 309, 1 },
    { 305, 1 },
    { 0xFFFF, 0 },
    { 311, 1 },
    { 310, 1 },
    { 103, 40 },
    { 304, 1 },
    { 300, 1 },
    { 0xFFFF, 0 },
    { 314, 1 },
    { 311, 1 },
    { 308, 1 },
    { 315, 1 },
    { 250, 15 },
    { 0xFFFF, 0 },
    { 310, 1 },
    { 303, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 103, 40 },
    { 309, 1 },
    { 306, 1 },
    { 305, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 315, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 103, 40 },
    { 311, 1 },
    { 103, 40 },
    { 304, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 301, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 317, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 250, 30 },
    { 300, 1 },
    { 250, 15 },
    { 302, 1 },
    { 103, 40 },
    { 250, 20 },
    { 306, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 309, 1 },
    { 250, 15 },
    { 0xFFFF, 0 },
    { 103, 40 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 315, 1 },
    { 305, 1 },
    { 103, 40 },
    { 310, 1 },
    { 250, 10 },
    { 103, 40 },
    { 306, 1 },
    { 305, 1 },
    { 303, 1 },
    { 309, 1 },
    { 302, 1 },
    { 309, 1 },
    { 0xFFFF, 0 },
    { 314, 1 },
    { 0xFFFF, 0 },
    { 311, 1 },
    { 0xFFFF, 0 },
    { 308, 1 },
    { 0xFFFF, 0 },
    { 310, 1 },
    { 0xFFFF, 0 },
    { 317, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 302, 1 },
    { 0, 0 },
};

char D_00709810[32] = "%s/item%03d%02d.tbl";

char D_00709830[32] = "data/rom/scene/item_set";

char D_00709850[32] = "item%03d%02d.tbl";

char D_00709870[16] = "%s/item%03d.dat";

char D_00709880[16] = "item%03d.dat";
#endif

#ifdef VERSION_F2
void func_00567520();

void func_006900C0();
#else
void ItemObj_Update(ItemObj *o);

void activate_delayed_resource_instance_only_at_exact_zero_counter_candidate();

void tick_owned_weapon_instance_six_parts_six_wmd_channels_and_matrices_candidate();
#endif

#ifdef VERSION_F2
void *D_006D5C30[4] = {
    (void *)func_00567520, (void *)func_006900C0, (void *)func_00567520, (void *)func_00567520,
};
#else
void *D_006D5C30[4] = {
    (void *)ItemObj_Update, (void *)tick_owned_weapon_instance_six_parts_six_wmd_channels_and_matrices_candidate,
    (void *)activate_delayed_resource_instance_only_at_exact_zero_counter_candidate, (void *)ItemObj_Update,
};
#endif

ItemShape D_006EF080[20] = {
    { { { -10, -10 }, { -10, 10 }, { 10, 10 }, { 10, -10 } }, 0, 20 },
    { { { -20, -20 }, { -20, 20 }, { 20, 20 }, { 20, -20 } }, 0, 40 },
    { { { -30, -30 }, { -30, 30 }, { 30, 30 }, { 30, -30 } }, 0, 60 },
    { { { -50, -30 }, { -50, 30 }, { 50, 30 }, { 50, -30 } }, 0, 20 },
    { { { -80, -30 }, { -80, 30 }, { 80, 30 }, { 80, -30 } }, 0, 20 },
    { { { -20, -30 }, { -20, 30 }, { 20, 30 }, { 20, -30 } }, 0, 80 },
    { { { -30, -30 }, { -30, 30 }, { 30, 30 }, { 30, -30 } }, 0, 120 },
    { { { -10, -10 }, { -10, 10 }, { 10, 10 }, { 10, -10 } }, -10, 10 },
    { { { -20, -20 }, { -20, 20 }, { 20, 20 }, { 20, -20 } }, -20, 20 },
    { { { -30, -30 }, { -30, 30 }, { 30, 30 }, { 30, -30 } }, -30, 30 },
    { { { -50, -30 }, { -50, 30 }, { 50, 30 }, { 50, -30 } }, -10, 10 },
    { { { -80, -30 }, { -80, 30 }, { 80, 30 }, { 80, -30 } }, -10, 10 },
    { { { -20, -30 }, { -20, 30 }, { 20, 30 }, { 20, -30 } }, -40, 40 },
    { { { -30, -30 }, { -30, 30 }, { 30, 30 }, { 30, -30 } }, -60, 60 },
    { { { -30, -50 }, { 30, -50 }, { 30, 50 }, { -30, 50 } }, 0, 20 },
    { { { -30, -80 }, { 30, -80 }, { 30, 80 }, { -30, 80 } }, 0, 20 },
    { { { -30, -50 }, { 30, -50 }, { 30, 50 }, { -30, 50 } }, -10, 10 },
    { { { -30, -80 }, { 30, -80 }, { 30, 80 }, { -30, 80 } }, -10, 10 },
    { { { -30, -30 }, { -30, 30 }, { 30, 30 }, { 30, -30 } }, 0, 30 },
    { { { -30, -30 }, { -30, 30 }, { 30, 30 }, { 30, -30 } }, -15, 15 },
};

#ifndef VERSION_F2
#define SHAPE(w, h, d) \
    { {{0, 0, w, d}, {0, 1 - w, d, 1}, {1 - w, 1 - d, 1, 1}, {1 - d, 0, 1, w}}, w, h, d }

typedef struct {
    s8 rect[4][4];      /* per turn: x0, y0, x1, y1 */
    s8 width;
    s8 height;          /* 0x11: in cells (50 units) */
    s8 depth;
    u8 pad13;
} PlaceShape;           /* 0x14 */
#endif

#ifndef VERSION_F2
PlaceShape D_006EF480[] = {
    SHAPE(1, 1, 1),
    SHAPE(2, 2, 2),
    SHAPE(3, 2, 2),
    SHAPE(4, 2, 2),
    SHAPE(10, 3, 4),
    SHAPE(4, 4, 4),
    SHAPE(1, 2, 1),
    SHAPE(1, 1, 3),
    SHAPE(1, 3, 1),
    SHAPE(2, 5, 1),
};
#endif

/* Clears the item slots, the item types and their tables, and the picked-up bits.
   File 1 only. */
void ItemSlot_ClearAll(void) {
    s32 i;

    memset(gRoomItems, 0, sizeof(gRoomItems));
    D_0023BE5C = 0;
    D_0023BF6C = 0;
    memset(gItemCombos, 0, sizeof(gItemCombos));
    memset(D_007175A0, 0, sizeof(D_007175A0));
    memset(gItemInfo, 0, 0xC18);
    memset(D_00716770, 0, sizeof(D_00716770));
    memset(gItemTypeById, 0xFF, sizeof(gItemTypeById));
    for (i = 0; i < 129; i++) {
        gItemTypeProps[i].unk0 = 0x32;
        gItemTypeProps[i].unk4 = 0;
        gItemTypeProps[i].unk2 = 0;
        gItemTypeProps[i].unk6 = 0;
    }
    memset(D_0048BDE2, 0, sizeof(D_0048BDE2));
}

/* A free item slot (not 0), set up for item id at place.
   Both games. */
ItemSlot *ItemSlot_New(s8 a, u16 place, u16 id) {
    s32 i;
    ItemSlot *found = NULL;
    ItemSlot *e;

    if (D_0023BE5C >= 0xFF) {
        return NULL;
    }
    for (i = 1; i < 256; i++) {
        e = &gRoomItems[i];
        if (e->active == 0) {
            memset(e, 0, sizeof(ItemSlot));
            e->active = 1;
            e->room = a;
            e->place = place;
            e->index = i;
            e->itemId = id;
            e->inRoom = 1;
            found = e;
            e->type = Item_TypeOfId(e->itemId);
            D_0023BE5C++;
            break;
        }
    }
    return found;
}

/* Placements, online: per spot three picks {id, count, weight %}.
   File 1 only. */
s32 Item_LoadPlacesOnline(u16 room) {
    s32 table;
    s32 left;
    s32 i;
    s32 n;
    u8 *pick;
    u8 *spot;
    s32 *buf;
    s32 k;
    s32 r;
    ItemSlot *e;
    char name[0x40];
    s32 size;

    table = gGame.difficulty * 4 + (random_number(2) & 3);
    r = random_number(0) % 100;
    buf = (s32 *)gOptions.workMemory;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00709810, D_00709830, room, table);
        size = flFileLength(name);
        if (size == 0) {
            return 0;
        }
        if (flFileRead(name, buf, size) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_00709850, room, table);
        if (read_room_file(name, buf) == 0) {
            return 0;
        }
    }
    n = buf[1];
    if (buf[0] != 4 || n == 0) {
        return 0;
    }
    spot = (u8 *)(buf + 2);
    for (i = 0; i < n; i++, spot += 0xC) {
        pick = spot;
        left = r;
        for (k = 0; k < 3; k++, pick += 4) {
            left -= pick[3];
            if (left < 0) {
                if (*(u16 *)pick != 0xFFFF) {
                    e = ItemSlot_New(0, i + 1, 0);
                    if (e != NULL) {
                        e->itemId = *(u16 *)pick;
                        e->count = (s8)pick[2];
                        e->flags = 0x800;
                        if (e->itemId == 0x3717) {
                            e->count = gOptions.halfRate != 0 ? 600 : 1200;
                        }
                    }
                }
                break;
            }
        }
    }
    return 1;
}

/* Placements, offline: one {id, count} per spot (table 0x10 + difficulty).
   File 1 only. */
s32 Item_LoadPlacesOffline(u16 room) {
    char name[0x40];
    ItemSlot *e;
    s32 lang = gGame.difficulty + 0x10;
    s32 i;
    s32 n;
    u8 *spot;
    s32 *buf = (s32 *)gOptions.workMemory;
    s32 size;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00709810, D_00709830, room, lang);
        size = flFileLength(name);
        if (size == 0) {
            return 0;
        }
        if (flFileRead(name, buf, size) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_00709850, room, lang);
        if (read_room_file(name, buf) == 0) {
            return 0;
        }
    }
    n = buf[1];
    if (buf[0] != 4 || n == 0) {
        return 0;
    }
    spot = (u8 *)(buf + 2);
    for (i = 0; i < n; i++, spot += 4) {
        if (*(u16 *)spot != 0xFFFF) {
            e = ItemSlot_New(0, i + 1, 0);
            if (e == NULL) {
                break;
            }
            e->itemId = *(u16 *)spot;
            e->count = (s8)spot[2];
            e->flags = 0x800;
            if (e->itemId == 0x3717) {
                e->count = gOptions.halfRate != 0 ? 600 : 1200;
            }
        }
    }
    return 1;
}

/* NOT USED BY FILE 2: its own is in game/items/room_items/room_items_5_f2.c. */
/* The room's item file: {types, spots, gItemTypeProps}, each {offset, count}.
   File 1 only. */
void Item_LoadRoomFile(u16 room) {
    char name[0x40];
    u8 *buf = (u8 *)gOptions.workMemory;
    s32 *f;
    s32 size;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00709870, D_00709830, room);
        if ((size = flFileLength(name)) == 0) {
            return;
        }
        if (flFileRead(name, buf, size) == 0) {
            return;
        }
    } else {
        sprintf(name, D_00709880, room);
        if (read_room_file(name, buf) == 0) {
            return;
        }
    }
    f = (s32 *)gOptions.unk60;
    if (f[0] != 0 && f[1] != 0) {
        Item_LoadTypes((s32 *)((u8 *)f + f[0]));
    }
    if (f[2] != 0 && f[3] != 0) {
        Item_LoadSpots((s32 *)(gOptions.unk60 + f[2]));
    }
    if (f[4] != 0 && f[5] != 0) {
        copy_counted_resource_property_rows((s32 *)(gOptions.unk60 + f[4]));
    }
}

/* Item types: {3, n, m, k, offsets of n * 0x18 (gItemInfo), n * 4, k * 4, m * 2}.
   Both games. */
s32 Item_LoadTypes(s32 *p) {
    s32 t = p[0];
    s32 n = p[1];
    s32 m = p[2];
    s32 k = p[3];
    s16 id;
    s32 i;
    s32 off;
    s32 *buf = p;

    p += 4;
    if (t != 3 || n == 0) {
        return 0;
    }
    D_0023BF6C = n;
    if ((off = *p++) != 0 && n > 0) {
        memcpy(gItemInfo, (u8 *)buf + off, n * 0x18);
    }
    if ((off = *p++) != 0 && n > 0) {
        memcpy(D_00716770, (u8 *)buf + off, n * 4);
    }
    if ((off = *p++) != 0 && k > 0) {
        memcpy(D_007175A0, (u8 *)buf + off, k * 4);
    }
    if ((off = *p++) != 0 && m > 0) {
        memcpy(gItemCombos, (u8 *)buf + off, m * 2);
    }
    for (i = 0; i < n; i++) {
        if (gItemInfo[i].id >= 10000) {
            id = gItemInfo[i].id % 100 + 500;
        } else {
            id = gItemInfo[i].id;
        }
        if (id >= 0 && id < 600) {
            gItemTypeById[id] = i;
        }
    }
    return 1;
}

/* Item spots ({3, n, n spots}): each fills the slot placed at its place.
   Both games. */
s32 Item_LoadSpots(s32 *p) {
    s32 i;
    s32 n = p[1];
    ItemSpot *s = (ItemSpot *)(p + 2);
    ItemSlot *e;
    s32 k;

    if (p[0] != 3 || n == 0) {
        return 0;
    }
    for (i = 0; i < n; i++, s++) {
        for (k = 0, e = gRoomItems; k < 256; k++, e++) {
            if (e->active != 0 && e->place == s->place) {
                e->room = s->unk0;
                *(Vec3 *)e->pos = *(Vec3 *)s->pos;
                e->unk14 = s->unk10;
                e->unk16 = s->unk12;
                e->unk2C = s->unk14;
                e->unk2D = s->unk15;
                e->unk2E = s->unk16;
                *(Vec3 *)e->unk30 = *(Vec3 *)s->unk18;
                e->flags |= 1;
                e->type = Item_TypeOfId(e->itemId);
                break;
            }
        }
    }
    return 1;
}

/* Copies p's {count, count 8-byte entries} to gItemTypeProps.
   Both games. */
s32 copy_counted_resource_property_rows(s32 *p) {
    s32 n = p[0];

    if (n <= 0) {
        return 0;
    }
    memcpy(gItemTypeProps, p + 1, n * 8);
    return 1;
}

/* Gives each player running an NPC model (below 0x99) the item D_006EF550 lists for it.
   File 1 only. */
void Item_GiveNpcItems(void) {
    u16 item;
    ItemSlot *e;
    s32 i;
    u16 k;
    NpcItem *ni;
    u16 count;
    DrawObjFull *obj;

    for (i = 0, obj = gPlayers; i < (s32)D_0023BE14; i++, obj++) {
        if (obj->npcModel == 0 || obj->npcModel >= 0x99) {
            continue;
        }
        k = obj->npcModel - 1;
        if (Char_GetItemRoom(obj) == 0) {
            continue;
        }
        ni = &D_006EF550[k];
        item = ni->item;
        count = ni->count;
        if (item == 0xFFFF || count == 0) {
            continue;
        }
        e = ItemSlot_New(0, 0, item);
        if (e == NULL) {
            return;
        }
        e->flags = 1;
        e->inRoom = 0;
        e->count = count;
        e->owner = i + 1;
        Char_AddItem(obj, e->index);
    }
}
ItemObj *ItemObj_Alloc(s32 at);
s32 ItemObj_Free(ItemObj *o);

/* A new thing for item id.
   Both games. */
ItemObj *ItemObj_New(s32 id, s32 a) {
    u8 kind = 0;
    ItemObj *o;
    u8 type;
    s32 i;
    s16 sid;

    if ((o = ItemObj_Alloc(1)) == NULL) {
        return NULL;
    }
    sid = id;
    type = Item_TypeOfId(sid);
    if (type != 0xFF) {
#ifdef VERSION_F2
        kind = D_0075D114[type][0];
#else
        kind = gItemInfo[type].unk14;
#endif
    }
    o->active = 1;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = 0;
    o->draw = D_00341EB0;
    o->unk238 = 0xFF;
    o->update = D_006D5C30[kind];
#ifdef VERSION_F2
    o->unk218 = 0.0f;
    if (func_00345610(o, sid) >= 0) {
        o->modelLoaded = 1;
    } else {
        o->modelLoaded = 0;
    }
#else
    o->model = func_00342450(sid);
    if (o->model >= 0) {
        o->modelLoaded = 1;
        for (i = 0; i < D_0039A3D0.count[o->model]; i++) {
            o->partOn[i] = 1;
            o->parts[i] = D_0039A3D0.world[o->model][i];
        }
    } else {
        o->modelLoaded = 0;
    }
#endif
    o->pos[2] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[0] = 0.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    flmatInit(o->mat);
#ifdef VERSION_F2
    func_005B1910(o, a);
#else
    func_005AEA90(o, a);
#endif
    return o;
}

/* The room's item things again (from the slots), and the items lying in this scenario.
   Both games. */
void ItemObj_RemakeRoom(void) {
    s32 i;
    ItemSlot *e;
    u8 *o;

    func_00560880();
    for (i = 0, e = gRoomItems; i < 256; i++, e++) {
        if (e->active == 0) {
            continue;
        }
        e->obj = NULL;
        if (e->flags & 0x20000) {
            e->obj = ItemObj_New(e->itemId, 0);
            if ((o = e->obj) != NULL) {
                *(s32 *)(o + 0x23C) = e->flags;
                ((u8 *)e->obj)[0x240] = (u8)e->index;
            }
        }
        e->proxy = 0;
        if ((e->flags & 1) && (u16)e->owner == 0 && gOptions.room == (u8)e->room) {
            ItemSlot_MakeObj(e);
        }
    }
}

#ifdef VERSION_F2
typedef struct {
    u16 v;
    u8 unk2[2];
} PoseEntry;
extern PoseEntry D_00730390[][4];
#endif
/* Makes the thing of the item lying in slot e (again): placed, raised by its type or with its
   own pose (D_006EF3A0), and its collision.
   Both games. */
void *ItemSlot_MakeObj(ItemSlot *e) {
    s8 posed = 0;
    ItemObj *o;
    s8 col;
    s8 k;
    u16 v;

    if (e->obj != NULL) {
        ItemObj_Free(e->obj);
        e->obj = NULL;
    }
    o = ItemObj_New(e->itemId, 0);
    if (o == NULL) {
        return NULL;
    }
    *(ItemVec3 *)o->pos = *(ItemVec3 *)e->pos;
    o->rot[2] = e->unk14;
    o->rot[1] = e->unk16;
    o->flags = e->flags;
    o->index = e->index;
    e->obj = o;
#ifdef VERSION_F2
    if (e->itemId == 0x2CF7 || e->itemId == 0x2B01 || e->itemId == 0xA1) {
#else
    if (e->itemId == 0x3200) {
#endif
        query_floor_height_and_return_class_with_local_scratch_candidate(o->pos, o->unk241, 0xFF);
    } else if ((u16)e->owner == 0) {
        o->flags |= 0x80000;
        col = ItemSlot_GetInfo(e->index)->unkC;
        k = ItemSlot_GetInfo(e->index)->unkD;
        if (e->inRoom == 0) {
#ifdef VERSION_F2
            v = D_00730390[(s8)e->unk2D][col].v;
#else
            v = D_006EF3A0[(s8)e->unk2D][col].v;
#endif
            if (v != 0) {
                o->rot[2] = v;
                posed = 1;
                o->unk218 = ((f32 *)D_007175A0)[k];
            }
        }
        if (posed == 0) {
            o->pos[1] += ((f32 *)D_00716770)[e->type];
            o->unk218 = 0.0f;
        }
        if (e->inRoom == 0) {
            e->flags &= ~0x200000;
            o->flags &= ~0x200000;
        }
        if (!(e->flags & 0x200000)) {
            ItemSlot_MakeArea(e);
        }
        if (o->flags & 0x800) {
            o->unkE = (s16)(random_number(1) & 0x1F) + 0x3C;
            o->unk12 = 0;
        }
        query_floor_height_and_return_class_with_local_scratch_candidate(o->pos, o->unk241, 0xFF);
    }
    return o;
}

/* Item e's footprint corners in the room (its shape turned by its heading, at its place).
   Both games. */
void ItemSlot_GetCorners(ItemSlot *e, s8 shape, s32 (*out)[2]) {
    f32 m[16];
    f32 v[3];
    s32 i;

    for (i = 0; i < 4; i++) {
        func_00340310(0, e->unk16, 0, m);
        v[0] = D_006EF080[shape].corner[i][0];
        v[1] = 0.0f;
        v[2] = D_006EF080[shape].corner[i][1];
        flvecApplyMat33_2(v, m);
        out[i][0] = e->pos[0] + v[0];
        out[i][1] = e->pos[2] + v[2];
    }
}

/* (Re)makes item e's pick-up area.
   Both games. */
void ItemSlot_MakeArea(ItemSlot *e) {
    s32 c[4][2];
    s32 top;
    s32 bottom;
    s32 y;

    if (e == NULL) {
        return;
    }
    ItemSlot_GetCorners(e, e->unk2C, c);
    y = e->pos[1];
    top = y + D_006EF080[(s8)e->unk2C].top;
    bottom = y + D_006EF080[(s8)e->unk2C].bottom;
    if (e->proxy != 0) {
        Zone_Free(e->proxy);
    }
    e->proxy = create_active_type80_proxy(e->index, c, top, bottom);
}

/* The slot of the item at place (> 0).
   Both games. */
static ItemSlot *find_logical_resource(s16 place) {
    ItemSlot *e;
    s32 i;

    if (place <= 0) {
        return NULL;
    }
    for (i = 0, e = gRoomItems; i < 256; i++, e++) {
        if (e->place == place) {
            return e;
        }
    }
    return NULL;
}

/* The functions on the item at a place return the slot only when it's inactive (they fall off
   the end otherwise, as the original does; callers don't use it). */

/* The item at place is placed again (flag 1, not 0x200000): its thing made if it hasn't one.
   Both games. */
ItemSlot *ItemPlace_Restore(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            e->flags |= 1;
            e->flags &= ~0x200000;
            if (e->obj == NULL || e->proxy == 0) {
                if (gOptions.room == (u8)e->room && (u16)e->owner == 0) {
                    ItemSlot_MakeObj(e);
                    return;
                }
            }
        }
    }
}

/* The item at place is taken: no longer placed, its thing and its (unk20) gone.
   Both games. */
ItemSlot *ItemPlace_Take(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            e->flags &= ~0x200001;
            if (e->obj != NULL || e->proxy != 0) {
                ItemSlot_RemoveObj(e->index);
            }
        }
    }
}

/* A new item id (count of it) that character who holds.
   Both games. */
ItemSlot *ItemSlot_NewOwned(u16 who, u16 id, s16 count) {
    ItemSlot *e = ItemSlot_New(0, 0, id);

    if (e == NULL) {
        return NULL;
    }
    e->flags = 1;
    e->inRoom = 0;
    e->count = count;
    e->owner = who + 1;
    return e;
}

/* The item at place: shown (lying here: its thing made).
   Both games. */
ItemSlot *ItemPlace_Show(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            e->flags |= 0x200001;
            if (gOptions.room == (u8)e->room && (u16)e->owner == 0) {
                ItemSlot_MakeObj(e);
            }
        }
    }
}

/* The item at place is placed again (flag 1) and, lying in this room, gets its pick-up area.
   Both games. */
ItemSlot *enable_resource_alternate_create(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            e->flags |= 1;
            e->flags &= ~0x200000;
            if (gOptions.room == (u8)e->room && (u16)e->owner == 0) {
                ItemSlot_MakeArea(e);
            }
        }
    }
}

/* Whether the item at place has been taken.
   Both games. */
s32 ItemPlace_IsTaken(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e == NULL) {
        return 0;
    }
    if (e->active != 0 && e->inRoom == 0) {
        return 1;
    }
    if (e->active == 0 && (e->flags & 0x20000000)) {
        return 1;
    }
    return 0;
}

/* Frees slot i (flag 0x20000000: gone).
   Both games. */
void ItemSlot_Free(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0) {
        e->active = 0;
        e->flags &= ~1;
        e->flags |= 0x20000000;
        D_0023BE5C--;
    }
}

/* Item id is taken from whoever holds it (players 0-3, then NPCs).
   Both games. */
void Item_TakeFromHolder(s16 id) {
    u16 who;
    ItemSlot *e = ItemSlot_FindOwned(id, &who);
    DrawObjFull *o;

    if (e != NULL) {
        if (e->obj != NULL) {
            ItemSlot_RemoveObj(e->index);
        }
        if (who < 4) {
            o = &gPlayers[who];
        } else {
            o = Npc_FindByModel(who - 4);
        }
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, e->index);
        Char_TidyItems(o);
        ItemSlot_Free(e->index);
    }
}

/* Flag 0x800 (0x400) of the item at place, and of its thing.
   Both games. */
ItemSlot *ItemPlace_SetGlint(s16 place, s32 on) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            if (on != 0) {
                e->flags |= 0x800;
                if (e->obj != NULL) {
                    *(s32 *)((u8 *)e->obj + 0x23C) |= 0x800;
                }
            } else {
                e->flags &= ~0x800;
                if (e->obj != NULL) {
                    *(s32 *)((u8 *)e->obj + 0x23C) &= ~0x800;
                }
            }
        }
    }
    return e;
}

/* Sets or clears flag 0x400 (which stops the glint) of the item at place and its thing.
   Both games. */
ItemSlot *ItemPlace_SetNoGlint(s16 place, s32 on) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            if (on != 0) {
                e->flags |= 0x400;
                if (e->obj != NULL) {
                    *(s32 *)((u8 *)e->obj + 0x23C) |= 0x400;
                }
            } else {
                e->flags &= ~0x400;
                if (e->obj != NULL) {
                    *(s32 *)((u8 *)e->obj + 0x23C) &= ~0x400;
                }
            }
        }
    }
    return e;
}

/* The item at place is put (back) here: its thing made if it lies in this room.
   Both games. */
ItemSlot *ItemPlace_PutBack(s16 place, s32 a) {
    ItemSlot *e = find_logical_resource(place);
    u8 *o;

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            e->flags |= 1;
            if (e->obj == NULL) {
                if (gOptions.room == (u8)e->room && (u16)e->owner == 0) {
                    e->flags &= ~0x200000;
                    #ifdef VERSION_F2
                    o = allocate_resource_instance_with_delayed_update_callback_candidate(e->itemId, a, 0);
#else
                    o = allocate_resource_instance_with_delayed_update_callback_candidate(e->itemId, a);
#endif
                    if (o != NULL) {
                        o[0x240] = e->index;
                        e->obj = o;
                        return;
                    }
                }
            }
        }
    }
}

/* The item type flags of mask that item thing o's type has.
   Both games. */
u32 ItemObj_GetTypeFlags(ItemObj *o, u32 mask) {
    u8 t;

    if (o == NULL) {
        return 0;
    }
    t = gItemTypeById[Item_TypeOfId(o->id)];
    if (t == 0xFF) {
        return 0;
    }
    return mask & gItemInfo[t].flags;
}

/* An item thing's glint (not for ids 0x12C-0x12E and 0x27A6): when its wait runs out it shines for
   4 frames at its point (or off it by unk218 along rot), then waits again.
   File 1 only. */
void ItemObj_UpdateGlint(ItemObj *o) {
    s16 z;
    f32 p[3];

    switch (o->id) {
    case 0x12C:
    case 0x12E:
    case 0x12D:
#ifdef VERSION_F2
    case 0x299A:
    case 0x299B:
    case 0x299C:
    case 0x2B2A:
    case 0x2B2B:
    case 0x2B2C:
    case 0x2CF5:
    case 0x76:
#else
    case 0x27A6:
#endif
        break;
    default:
        switch (o->glint) {
        case 0:
            if (--o->unkE < 0) {
                o->flags |= 0x1000;
                o->glint = 1;
                o->unkE = 0;
                if (o->unk218 != 0.0f && (z = o->rot[2]) != 0) {
                    p[0] = o->pos[0] + o->unk218 * (func_00340100(o->rot[1]) * func_00340100(z));
                    p[1] = o->pos[1] + -o->unk218 * func_003400C0(o->rot[2]);
                    p[2] = o->pos[2] + o->unk218 * (func_003400C0(o->rot[1]) * func_00340100(o->rot[2]));
                    spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(p, &o->unk12);
                } else {
                    spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(o->pos, &o->unk12);
                }
            }
            break;
        case 1:
            o->unkE++;
            if (o->unkE >= 4) {
                o->flags &= ~0x1000;
                o->unkE = o->unk12 & 0xFFF;
                o->glint = 0;
            }
            break;
        }
        break;
    }
}

/* Each frame of an item thing: a held one shows only while its holder is drawn in our room (and is
   put away when the holder is gone); a lying one glints (flag 0x800 without 0x400) and its matrix
   follows its angles and scale.
   File 1 only. */
void ItemObj_Update(ItemObj *o) {
    s16 c;
    DrawObjFull *h;

    if (o == NULL || o->active == 0) {
        return;
    }
    o->modelLoaded = 1;
    if (o->flags & 0x80000000) {
        o->modelLoaded = 0;
    }
    if (o->flags & 0x20000) {
        c = (u16)gRoomItems[o->index].owner - 1;
        if (c < 0) {
            o->modelLoaded = 0;
            return;
        }
        if (c < 4) {
            h = &gPlayers[c];
        } else {
            h = Npc_FindByModel(c - 4);
        }
        if (h == NULL || h->active == 0 || (h->status & 0x5E0)) {
            ItemSlot_PutAway(o->index);
            return;
        }
        if (gOptions.room != h->room) {
            o->modelLoaded = 0;
            return;
        }
        if (h->visible == 0) {
            o->modelLoaded = 0;
            return;
        }
        if (c < 4 && ((D_0048AEA0[0] != 0 && gGame.playerNo == c) || (D_0048AEA0[1] != 0
                && gGame.playerNo != c))) {
            o->modelLoaded = 0;
            return;
        }
        o->unk241[0] = h->floorSubKind;
        return;
    }
    if ((o->flags & 0x800) && !(o->flags & 0x400)) {
        ItemObj_UpdateGlint(o);
    }
    if (o->flags & 0x100000) {
        release_marked_instance(o);
    }
    if (o->flags & 0x80000) {
        flmatSetXZY33(o->mat, flConvertStoR((u16)o->rot[0]), flConvertStoR((u16)o->rot[1]), flConvertStoR((u16)o->rot[2]));
        flmatScaleVector33(o->mat, o->scale);
    }
}

/* Whether character o passes zone test z (0 anyone, 1 player number, 2 character; z->want says
   whether it must match).
   Both games. */
s32 test_resource_contact_actor_selector_and_expected_boolean_candidate(ZoneWho *z, DrawObjFull *o) {
    s32 r = 0;
    s32 m;
    u16 t;

    if (z == NULL || o == NULL) {
        return 0;
    }
    t = z->test;
    if (t == 0) {
        return 1;
    }
    m = (s32)o;
    if (t == 1) {
        if (o->kind == z->val) {
            m = 1;
        } else {
            m = 0;
        }
    } else if (t == 2) {
        if (o->character == z->val) {
            m = 1;
        } else {
            m = 0;
        }
    }
    if (m == z->want) {
        r = 1;
    }
    return r;
}

/* NOT USED BY FILE 2: its own is in game/items/room_items/room_items_4_f2.c. */
/* Whether character who (players 0-3, NPCs 4 on) may take item slot item: not a one-of-a-kind
   (0x8000000) it has, nor (scenario 0x23) one of the 0x34BC-0x34BE set it can't hold together.
   File 1 only. */
s32 Item_CanTake(u16 who, u8 item) {
    ItemSlot *it = &gRoomItems[item];
    DrawObjFull *o;

    if (*(s8 *)it == 0) {
        return 0;
    }
    if (who < 4) {
        o = &gPlayers[who];
    } else {
        o = Npc_FindByModel(who - 4);
    }
    if (o == NULL) {
        return 0;
    }
    if (ItemSlot_TestFlags(item, 0x8000000) && (u8)Char_FindItemSlot(o, it->itemId)) {
        return 0;
    }
    if (gOptionsScenario[0] == 0x23) {
        switch (it->itemId) {
        case 0x34BE:
            if ((u8)Char_FindItemSlot(o, 0x34BC) || (u8)Char_FindItemSlot(o, 0x34BD)) {
                return 0;
            }
            break;
        case 0x34BC:
            if ((u8)Char_FindItemSlot(o, 0x34BE)) {
                return 0;
            }
            break;
        case 0x34BD:
            if ((u8)Char_FindItemSlot(o, 0x34BE)) {
                return 0;
            }
            break;
        }
    }
    return 1;
}

#ifdef VERSION_F2
PoseEntry D_00730390[8][4] = {
    { { 0, { 0, 0 } }, { 0, { 0, 0 } }, { 0, { 0, 0 } }, { 770, { 4, 0 } } },
    { { 0, { 0, 0 } }, { 0, { 0, 0 } }, { 0, { 0, 0 } }, { 770, { 3, 0 } } },
    { { 0, { 0, 0 } }, { 0, { 0, 0 } }, { 0, { 0, 0 } }, { 514, { 2, 0 } } },
    { { 0, { 0, 0 } }, { 0, { 0, 0 } }, { 0xC800, { 0, 0 } }, { 770, { 6, 0 } } },
    { { 0, { 0, 0 } }, { 0xCA00, { 0, 0 } }, { 0xC800, { 0, 0 } }, { 1282, { 6, 0 } } },
    { { 0, { 0, 0 } }, { 0xCA00, { 0, 0 } }, { 0xC800, { 0, 0 } }, { 1282, { 5, 0 } } },
    { { 0, { 0, 0 } }, { 0, { 0, 0 } }, { 0xC800, { 0, 0 } }, { 3586, { 6, 0 } } },
    { { 0, { 0, 0 } }, { 0, { 0, 0 } }, { 0, { 0, 0 } }, { 786, { 4, 0 } } },
};
#endif
