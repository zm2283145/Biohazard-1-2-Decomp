// cc: mwcps2-3.0b38-030307 -O3 -str readonly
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

typedef struct {
    s16 with;           /* the other item's id */
    s16 arg;
    s16 kind;           /* how they combine (Item_Combine) */
} ItemCombo;

extern s32 D_0023BE5C;          /* items placed */
extern s16 D_0023BF6C;          /* item types */
extern u8 D_007177A0[0x300];
extern u8 D_007175A0[0x200];
extern u8 D_00716770[0x204];
extern u8 D_0048BDE2[0x20];
extern Unk716100 D_00716100[0x81];
extern char D_00709810[];   /* "%s/item%03d%02d.tbl" */
extern char D_00709830[];   /* "data/rom/scene/item_set" */
extern char D_00709850[];   /* "item%03d%02d.tbl" */
extern char D_00709870[];   /* "%s/item%03d.dat" */
extern char D_00709880[];   /* "item%03d.dat" */
extern NpcItem D_006EF550[];
extern u32 D_0023BE14;

extern DrawObjFull D_00476DD0[];

extern ItemObj D_003C51B0[0x40];
extern ItemObj *D_00386950[0x40];   /* the free ones */
extern ItemObj *D_0023BDB4;         /* the list's first */
extern ItemObj *D_0023BDB8;         /* its last */
extern RoomObjModel D_0039A3D0;
extern void *D_006D5C30[];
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
void flmatInit(f32 *m);
void func_005AEA90(ItemObj *o, s32 a);
#ifdef VERSION_F2
void func_005B1910(ItemObj *o, s32 a);
#endif
void *ItemSlot_MakeObj(ItemSlot *e);
ItemInfo *ItemSlot_GetInfo(u8 i);
void ItemSlot_MakeArea(ItemSlot *e);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00590CC0(s32 h);
s32 create_active_type80_proxy(s32 index, s32 (*corners)[2], s32 top, s32 bottom);

void ItemSlot_GetCorners(ItemSlot *e, s8 shape, s32 (*out)[2]);

void ItemSlot_RemoveObj(u8 i);
ItemSlot *ItemSlot_New(s8 a, u16 place, u16 id);
ItemSlot *ItemSlot_FindOwned(s16 id, u16 *who);
DrawObjFull *func_00651300(s32 i);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 a);
s16 ItemSlot_GetFullCount(u8 i);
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
void build_matrix_basis_xzy_rotation_candidate(f32 rx, f32 ry, f32 rz, f32 *m);
void compose_basis_diagonal_scale_from_vector(f32 *m, f32 *s);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
static ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s8 merge_matching_owned_pair_unless_either_at_capacity_candidate(ItemSlot *a, ItemSlot *b);
s8 swap_pair_quantities(ItemSlot *a, ItemSlot *b);
s8 fill_first_quantity(ItemSlot *a, ItemSlot *b);
void ItemSlot_ChangeItem(u8 slot, s32 id);
s8 replace_first_content_and_redistribute_pair_quantities_candidate(ItemSlot *a, ItemSlot *b, s16 arg);
s8 replace_target_content(ItemSlot *a, ItemSlot *b, s16 arg);
s8 apply_owner_bank199_recipe_and_destroy_second_candidate(ItemSlot *a, ItemSlot *b, s16 arg);
s8 consume_type19a_quantity(ItemSlot *a, ItemSlot *b, s16 arg);
s8 replace_pair_content_with_reverse_type14_followup_candidate(ItemSlot *a, ItemSlot *b, s16 arg);
s16 classify_owner_inventory_199_special_resource_recipe_candidate(ItemSlot *a, ItemSlot *b, s16 *arg);
void record_local_actor_resource_recipe(s16 kind, s16 arg, s16 x, DrawObjFull *o);
s8 Item_Combine(u8 ia, u8 ib);
void queue_actor_weapon_sound_bank(DrawObjFull *o);
#ifdef VERSION_F2
void func_1DABC0(DrawObjFull *o);
#endif
void Char_SaveStart(DrawObjFull *o);
void Char_RunAction(DrawObjFull *o);
s32 actor_action_three_substate_two_flag(DrawObjFull *o);
void ItemSlot_Remove(u8 i);
void ItemSlot_SetItem(ItemSlot *e, s16 id);
void func_005AE980(ItemObj *o, s32 a, s32 b);
void ItemSlot_ClearReservations(u8 p);

/* Clears the item slots, the item types and their tables, and the picked-up bits. */
void ItemSlot_ClearAll(void) {
    s32 i;

    memset(D_003967D0, 0, sizeof(D_003967D0));
    D_0023BE5C = 0;
    D_0023BF6C = 0;
    memset(D_007177A0, 0, sizeof(D_007177A0));
    memset(D_007175A0, 0, sizeof(D_007175A0));
    memset(D_00716980, 0, 0xC18);
    memset(D_00716770, 0, sizeof(D_00716770));
    memset(D_00716510, 0xFF, sizeof(D_00716510));
    for (i = 0; i < 0x81; i++) {
        D_00716100[i].unk0 = 0x32;
        D_00716100[i].unk4 = 0;
        D_00716100[i].unk2 = 0;
        D_00716100[i].unk6 = 0;
    }
    memset(D_0048BDE2, 0, sizeof(D_0048BDE2));
}

/* A free item slot (not 0), set up for item id at place. */
ItemSlot *ItemSlot_New(s8 a, u16 place, u16 id) {
    s32 i;
    ItemSlot *found = NULL;
    ItemSlot *e;

    if (D_0023BE5C >= 0xFF) {
        return NULL;
    }
    for (i = 1; i < 0x100; i++) {
        e = &D_003967D0[i];
        if (e->active == 0) {
            memset(e, 0, sizeof(ItemSlot));
            e->active = 1;
            e->unk1 = a;
            e->place = place;
            e->index = i;
            e->unk6 = id;
            e->unk3 = 1;
            found = e;
            e->type = Item_TypeOfId(e->unk6);
            D_0023BE5C++;
            break;
        }
    }
    return found;
}

/* Placements, online: per spot three picks {id, count, weight %}. */
#ifdef NON_MATCHING /* 11 of 124 words differ: the callee-saved registers of the table index, the buffer pointer and the loop counters are assigned in another order */
s32 Item_LoadPlacesOnline(u16 room) {
    s32 *buf;
    s32 table;
    s32 i;
    s32 n;
    s32 r;
    u8 *spot;
    s32 size;
    s32 left;
    s32 k;
    u8 *pick;
    ItemSlot *e;
    char name[0x40];

    table = D_0048BF60.unkBA * 4 + (func_001ADEF0(2) & 3);
    r = func_001ADEF0(0) % 100;
    buf = (s32 *)D_00306590.unk4C;

    if (D_00306590.unk17 == 0) {
        sprintf(name, D_00709810, D_00709830, room, table);
        size = file_size_query(name);
        if (size == 0) {
            return 0;
        }
        if (read_disc_file_bytes_uppercase_path(name, buf, size) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_00709850, room, table);
        if (load_current_scenario_member_by_name(name, buf) == 0) {
            return 0;
        }
    }
    n = buf[1];
    if (buf[0] != 4 || n == 0) {
        return 0;
    }
    spot = (u8 *)(buf + 2);
    for (i = 0; i < n; i++, spot += 0xC) {
        left = r;
        pick = spot;
        for (k = 0; k < 3; k++, pick += 4) {
            left -= pick[3];
            if (left < 0) {
                if (*(u16 *)pick != 0xFFFF) {
                    e = ItemSlot_New(0, i + 1, 0);
                    if (e != NULL) {
                        e->unk6 = *(u16 *)pick;
                        e->unk24 = (s8)pick[2];
                        e->flags = 0x800;
                        if (e->unk6 == 0x3717) {
                            e->unk24 = D_00306590.unkC != 0 ? 600 : 1200;
                        }
                    }
                }
                break;
            }
        }
    }
    return 1;
}
#endif

/* Placements, offline: one {id, count} per spot (table 0x10 + difficulty). */
s32 Item_LoadPlacesOffline(u16 room) {
    char name[0x40];
    ItemSlot *e;
    s32 lang = D_0048BF60.unkBA + 0x10;
    s32 i;
    s32 n;
    u8 *spot;
    s32 *buf = (s32 *)D_00306590.unk4C;
    s32 size;

    if (D_00306590.unk17 == 0) {
        sprintf(name, D_00709810, D_00709830, room, lang);
        size = file_size_query(name);
        if (size == 0) {
            return 0;
        }
        if (read_disc_file_bytes_uppercase_path(name, buf, size) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_00709850, room, lang);
        if (load_current_scenario_member_by_name(name, buf) == 0) {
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
            e->unk6 = *(u16 *)spot;
            e->unk24 = (s8)spot[2];
            e->flags = 0x800;
            if (e->unk6 == 0x3717) {
                e->unk24 = D_00306590.unkC != 0 ? 600 : 1200;
            }
        }
    }
    return 1;
}

/* The room's item file: {types, spots, D_00716100}, each {offset, count}. */
void Item_LoadRoomFile(u16 room) {
    char name[0x40];
    u8 *buf = (u8 *)D_00306590.unk4C;
    s32 *f;
    s32 size;

    if (D_00306590.unk17 == 0) {
        sprintf(name, D_00709870, D_00709830, room);
        if ((size = file_size_query(name)) == 0) {
            return;
        }
        if (read_disc_file_bytes_uppercase_path(name, buf, size) == 0) {
            return;
        }
    } else {
        sprintf(name, D_00709880, room);
        if (load_current_scenario_member_by_name(name, buf) == 0) {
            return;
        }
    }
    f = (s32 *)D_00306590.unk60;
    if (f[0] != 0 && f[1] != 0) {
        Item_LoadTypes((s32 *)((u8 *)f + f[0]));
    }
    if (f[2] != 0 && f[3] != 0) {
        Item_LoadSpots((s32 *)(D_00306590.unk60 + f[2]));
    }
    if (f[4] != 0 && f[5] != 0) {
        copy_counted_resource_property_rows((s32 *)(D_00306590.unk60 + f[4]));
    }
}

/* Item types: {3, n, m, k, offsets of n * 0x18 (D_00716980), n * 4, k * 4, m * 2}. */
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
        memcpy(D_00716980, (u8 *)buf + off, n * 0x18);
    }
    if ((off = *p++) != 0 && n > 0) {
        memcpy(D_00716770, (u8 *)buf + off, n * 4);
    }
    if ((off = *p++) != 0 && k > 0) {
        memcpy(D_007175A0, (u8 *)buf + off, k * 4);
    }
    if ((off = *p++) != 0 && m > 0) {
        memcpy(D_007177A0, (u8 *)buf + off, m * 2);
    }
    for (i = 0; i < n; i++) {
        if (D_00716980[i].id >= 10000) {
            id = D_00716980[i].id % 100 + 500;
        } else {
            id = D_00716980[i].id;
        }
        if (id >= 0 && id < 600) {
            D_00716510[id] = i;
        }
    }
    return 1;
}

/* Item spots ({3, n, n spots}): each fills the slot placed at its place. */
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
        for (k = 0, e = D_003967D0; k < 0x100; k++, e++) {
            if (e->active != 0 && e->place == s->place) {
                e->unk1 = s->unk0;
                *(Vec3 *)e->pos = *(Vec3 *)s->pos;
                e->unk14 = s->unk10;
                e->unk16 = s->unk12;
                e->unk2C = s->unk14;
                e->unk2D = s->unk15;
                e->unk2E = s->unk16;
                *(Vec3 *)e->unk30 = *(Vec3 *)s->unk18;
                e->flags |= 1;
                e->type = Item_TypeOfId(e->unk6);
                break;
            }
        }
    }
    return 1;
}

/* Copies p's {count, count 8-byte entries} to D_00716100. */
s32 copy_counted_resource_property_rows(s32 *p) {
    s32 n = p[0];

    if (n <= 0) {
        return 0;
    }
    memcpy(D_00716100, p + 1, n * 8);
    return 1;
}

/* Gives each player running an NPC model (below 0x99) the item D_006EF550 lists for it. */
void Item_GiveNpcItems(void) {
    u16 item;
    ItemSlot *e;
    s32 i;
    u16 k;
    NpcItem *ni;
    u16 count;
    DrawObjFull *obj;

    for (i = 0, obj = D_00476DD0; i < (s32)D_0023BE14; i++, obj++) {
        if (obj->unkBB4 == 0 || obj->unkBB4 >= 0x99) {
            continue;
        }
        k = obj->unkBB4 - 1;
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
        e->unk3 = 0;
        e->unk24 = count;
        e->owner = i + 1;
        Char_AddItem(obj, e->index);
    }
}

/* A new (cleared) item thing, put last in the list (first when at != 0); NULL when none is free. */
ItemObj *ItemObj_Alloc(s32 at) {
    ItemObj *o;

    if (D_0023BDB0 == 0) {
        return NULL;
    }
    D_0023BDB0--;
    o = D_00386950[D_0023BDB0];
    memset(o, 0, sizeof(ItemObj));
    o->slot = (u32)((u8 *)o - (u8 *)D_003C51B0) / sizeof(ItemObj);
    if (D_0023BDB8 == NULL) {
        D_0023BDB4 = o;
        D_0023BDB8 = o;
        o->next = NULL;
        o->prev = NULL;
    } else if (at == 0) {
        o->prev = D_0023BDB8;
        o->next = NULL;
        D_0023BDB8->next = o;
        D_0023BDB8 = o;
    } else {
        o->prev = NULL;
        o->next = D_0023BDB4;
        D_0023BDB4->prev = o;
        D_0023BDB4 = o;
    }
    return o;
}

/* Gives an item thing back (0 when the pool is full). */
s32 ItemObj_Free(ItemObj *o) {
    if (D_0023BDB0 == 0x40) {
        return 0;
    }
    D_00386950[D_0023BDB0] = o;
    D_0023BDB0++;
    if (D_0023BDB8 == o) {
        if (o->prev == NULL) {
            D_0023BDB4 = NULL;
            D_0023BDB8 = NULL;
        } else {
            o->prev->next = NULL;
            D_0023BDB8 = o->prev;
        }
        memset(o, 0, sizeof(ItemObj));
        return 1;
    }
    if (D_0023BDB4 == o) {
        if (o->next == NULL) {
            D_0023BDB4 = NULL;
            D_0023BDB8 = NULL;
        } else {
            o->next->prev = NULL;
            D_0023BDB4 = o->next;
        }
        memset(o, 0, sizeof(ItemObj));
        return 1;
    }
    o->next->prev = o->prev;
    o->prev->next = o->next;
    memset(o, 0, sizeof(ItemObj));
    return 1;
}

/* A new thing for item id. */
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
        kind = D_00716980[type].unk14;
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
        o->unk1 = 1;
    } else {
        o->unk1 = 0;
    }
#else
    o->model = func_00342450(sid);
    if (o->model >= 0) {
        o->unk1 = 1;
        for (i = 0; i < D_0039A3D0.count[o->model]; i++) {
            o->partOn[i] = 1;
            o->parts[i] = D_0039A3D0.world[o->model][i];
        }
    } else {
        o->unk1 = 0;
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

/* The room's item things again (from the slots), and the items lying in this scenario. */
void ItemObj_RemakeRoom(void) {
    s32 i;
    ItemSlot *e;
    u8 *o;

    func_00560880();
    for (i = 0, e = D_003967D0; i < 0x100; i++, e++) {
        if (e->active == 0) {
            continue;
        }
        e->obj = NULL;
        if (e->flags & 0x20000) {
            e->obj = ItemObj_New(e->unk6, 0);
            if ((o = e->obj) != NULL) {
                *(s32 *)(o + 0x23C) = e->flags;
                ((u8 *)e->obj)[0x240] = (u8)e->index;
            }
        }
        e->unk20 = 0;
        if ((e->flags & 1) && (u16)e->owner == 0 && D_00306590.unk1C == (u8)e->unk1) {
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
   own pose (D_006EF3A0), and its collision. */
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
    o = ItemObj_New(e->unk6, 0);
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
    if (e->unk6 == 0x2CF7 || e->unk6 == 0x2B01 || e->unk6 == 0xA1) {
#else
    if (e->unk6 == 0x3200) {
#endif
        query_floor_height_and_return_class_with_local_scratch_candidate(o->pos, o->unk241, 0xFF);
    } else if ((u16)e->owner == 0) {
        o->flags |= 0x80000;
        col = ItemSlot_GetInfo(e->index)->unkC;
        k = ItemSlot_GetInfo(e->index)->unkD;
        if (e->unk3 == 0) {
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
        if (e->unk3 == 0) {
            e->flags &= ~0x200000;
            o->flags &= ~0x200000;
        }
        if (!(e->flags & 0x200000)) {
            ItemSlot_MakeArea(e);
        }
        if (o->flags & 0x800) {
            o->unkE = (s16)(func_001ADEF0(1) & 0x1F) + 0x3C;
            o->unk12 = 0;
        }
        query_floor_height_and_return_class_with_local_scratch_candidate(o->pos, o->unk241, 0xFF);
    }
    return o;
}

/* Item e's footprint corners in the room (its shape turned by its heading, at its place). */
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

/* (Re)makes item e's pick-up area. */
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
    if (e->unk20 != 0) {
        func_00590CC0(e->unk20);
    }
    e->unk20 = create_active_type80_proxy(e->index, c, top, bottom);
}

/* The slot of the item at place (> 0). */
static ItemSlot *find_logical_resource(s16 place) {
    ItemSlot *e;
    s32 i;

    if (place <= 0) {
        return NULL;
    }
    for (i = 0, e = D_003967D0; i < 0x100; i++, e++) {
        if (e->place == place) {
            return e;
        }
    }
    return NULL;
}

/* The functions on the item at a place return the slot only when it's inactive (they fall off
   the end otherwise, as the original does; callers don't use it). */

/* The item at place is placed again (flag 1, not 0x200000): its thing made if it hasn't one. */
ItemSlot *ItemPlace_Restore(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
            e->flags |= 1;
            e->flags &= ~0x200000;
            if (e->obj == NULL || e->unk20 == 0) {
                if (D_00306590.unk1C == (u8)e->unk1 && (u16)e->owner == 0) {
                    ItemSlot_MakeObj(e);
                    return;
                }
            }
        }
    }
}

/* The item at place is taken: no longer placed, its thing and its (unk20) gone. */
ItemSlot *ItemPlace_Take(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
            e->flags &= ~0x200001;
            if (e->obj != NULL || e->unk20 != 0) {
                ItemSlot_RemoveObj(e->index);
            }
        }
    }
}

/* Removes item slot i's thing and pick-up area. */
void ItemSlot_RemoveObj(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        if (e->obj != NULL) {
            ItemObj_Free(e->obj);
            e->obj = NULL;
        }
        if (e->unk20 != 0) {
            func_00590CC0(e->unk20);
            e->unk20 = 0;
        }
    }
}

/* Takes item slot i out of play: ItemSlot_RemoveObj, and flag 0x20000 cleared. */
void ItemSlot_PutAway(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        ItemSlot_RemoveObj(i);
        e->flags &= ~0x20000;
    }
}

/* A new item id (count of it) that character who holds. */
ItemSlot *ItemSlot_NewOwned(u16 who, u16 id, s16 count) {
    ItemSlot *e = ItemSlot_New(0, 0, id);

    if (e == NULL) {
        return NULL;
    }
    e->flags = 1;
    e->unk3 = 0;
    e->unk24 = count;
    e->owner = who + 1;
    return e;
}

/* The item at place: shown (lying here: its thing made). */
ItemSlot *ItemPlace_Show(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
            e->flags |= 0x200001;
            if (D_00306590.unk1C == (u8)e->unk1 && (u16)e->owner == 0) {
                ItemSlot_MakeObj(e);
            }
        }
    }
}

/* The item at place is placed again (flag 1) and, lying in this room, gets its pick-up area. */
ItemSlot *enable_resource_alternate_create(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
            e->flags |= 1;
            e->flags &= ~0x200000;
            if (D_00306590.unk1C == (u8)e->unk1 && (u16)e->owner == 0) {
                ItemSlot_MakeArea(e);
            }
        }
    }
}

/* Whether the item at place has been taken. */
s32 ItemPlace_IsTaken(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e == NULL) {
        return 0;
    }
    if (e->active != 0 && e->unk3 == 0) {
        return 1;
    }
    if (e->active == 0 && (e->flags & 0x20000000)) {
        return 1;
    }
    return 0;
}

/* Frees slot i (flag 0x20000000: gone). */
void ItemSlot_Free(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        e->active = 0;
        e->flags &= ~1;
        e->flags |= 0x20000000;
        D_0023BE5C--;
    }
}

/* Item id is taken from whoever holds it (players 0-3, then NPCs). */
void Item_TakeFromHolder(s16 id) {
    u16 who;
    ItemSlot *e = ItemSlot_FindOwned(id, &who);
    DrawObjFull *o;

    if (e != NULL) {
        if (e->obj != NULL) {
            ItemSlot_RemoveObj(e->index);
        }
        if (who < 4) {
            o = &D_00476DD0[who];
        } else {
            o = func_00651300(who - 4);
        }
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, e->index);
        Char_TidyItems(o);
        ItemSlot_Free(e->index);
    }
}

/* Flag 0x800 (0x400) of the item at place, and of its thing. */
ItemSlot *ItemPlace_SetGlint(s16 place, s32 on) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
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

/* Sets or clears flag 0x400 (which stops the glint) of the item at place and its thing. */
ItemSlot *ItemPlace_SetNoGlint(s16 place, s32 on) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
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

/* The item at place is put (back) here: its thing made if it lies in this room. */
ItemSlot *ItemPlace_PutBack(s16 place, s32 a) {
    ItemSlot *e = find_logical_resource(place);
    u8 *o;

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
            e->flags |= 1;
            if (e->obj == NULL) {
                if (D_00306590.unk1C == (u8)e->unk1 && (u16)e->owner == 0) {
                    e->flags &= ~0x200000;
                    #ifdef VERSION_F2
                    o = allocate_resource_instance_with_delayed_update_callback_candidate(e->unk6, a, 0);
#else
                    o = allocate_resource_instance_with_delayed_update_callback_candidate(e->unk6, a);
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

/* Clears every room item's unk2A. */
void ItemSlot_ClearAllReservations(void) {
    s32 i;
    ItemSlot *e;

    for (i = 0, e = D_003967D0; i < 0x100; i++, e++) {
        if (e->active != 0) {
            e->unk2A = 0;
        }
    }
}

/* The item type flags of mask that item thing o's type has. */
u32 ItemObj_GetTypeFlags(ItemObj *o, u32 mask) {
    u8 t;

    if (o == NULL) {
        return 0;
    }
    t = D_00716510[Item_TypeOfId(o->id)];
    if (t == 0xFF) {
        return 0;
    }
    return mask & D_00716980[t].flags;
}

/* An item thing's glint (not for ids 0x12C-0x12E and 0x27A6): when its wait runs out it shines for
   4 frames at its point (or off it by unk218 along rot), then waits again. */
void ItemObj_UpdateGlint(ItemObj *o) {
    s16 z;
    f32 p[3];

    switch (o->id) {
    case 0x12C:
    case 0x12E:
    case 0x12D:
    case 0x27A6:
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
   follows its angles and scale. */
void ItemObj_Update(ItemObj *o) {
    s16 c;
    DrawObjFull *h;

    if (o == NULL || o->active == 0) {
        return;
    }
    o->unk1 = 1;
    if (o->flags & 0x80000000) {
        o->unk1 = 0;
    }
    if (o->flags & 0x20000) {
        c = (u16)D_003967D0[o->index].owner - 1;
        if (c < 0) {
            o->unk1 = 0;
            return;
        }
        if (c < 4) {
            h = &D_00476DD0[c];
        } else {
            h = func_00651300(c - 4);
        }
        if (h == NULL || h->active == 0 || (h->unkBA0 & 0x5E0)) {
            ItemSlot_PutAway(o->index);
            return;
        }
        if (D_00306590.unk1C != h->unk1E2) {
            o->unk1 = 0;
            return;
        }
        if (h->visible == 0) {
            o->unk1 = 0;
            return;
        }
        if (c < 4 && ((D_0048AEA0[0] != 0 && D_0048BF60.unk1D == c) || (D_0048AEA0[1] != 0 && D_0048BF60.unk1D != c))) {
            o->unk1 = 0;
            return;
        }
        o->unk241[0] = h->unk175;
        return;
    }
    if ((o->flags & 0x800) && !(o->flags & 0x400)) {
        ItemObj_UpdateGlint(o);
    }
    if (o->flags & 0x100000) {
        release_marked_instance(o);
    }
    if (o->flags & 0x80000) {
        build_matrix_basis_xzy_rotation_candidate(turn65536_units_to_radians_single_wrap((u16)o->rot[0]), turn65536_units_to_radians_single_wrap((u16)o->rot[1]), turn65536_units_to_radians_single_wrap((u16)o->rot[2]),
                      o->mat);
        compose_basis_diagonal_scale_from_vector(o->mat, o->scale);
    }
}

/* (Does nothing.) */
s32 actor_action_three_default_zero_stub(void) {
    return 0;
}

/* Whether character o passes zone test z (0 anyone, 1 player number, 2 character; z->want says
   whether it must match). */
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
        if (o->unkB98 == z->val) {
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

/* Whether character who (players 0-3, NPCs 4 on) may take item slot item: not a one-of-a-kind
   (0x8000000) it has, nor (scenario 0x23) one of the 0x34BC-0x34BE set it can't hold together. */
s32 Item_CanTake(u16 who, u8 item) {
    ItemSlot *it = &D_003967D0[item];
    DrawObjFull *o;

    if (*(s8 *)it == 0) {
        return 0;
    }
    if (who < 4) {
        o = &D_00476DD0[who];
    } else {
        o = func_00651300(who - 4);
    }
    if (o == NULL) {
        return 0;
    }
    if (ItemSlot_TestFlags(item, 0x8000000) && (u8)Char_FindItemSlot(o, it->unk6)) {
        return 0;
    }
    if (D_003065AA[0] == 0x23) {
        switch (it->unk6) {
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

/* Combine kind: b's count tops up a's stack; 1, or 3 when b is used up (0: a is full already). */
s8 Combine_TopUp(ItemSlot *a, ItemSlot *b) {
    s8 r = 0;
    s16 max;
    s16 n;

    if (b->unk24 <= 0) {
        return 0;
    }
    max = ItemSlot_TypeInfo(a)->max;
    if (a->unk24 < max) {
        n = a->unk24 + b->unk24;
        if (max < n) {
            a->unk24 = max;
            n -= max;
        } else {
            a->unk24 = n;
            n = 0;
        }
        b->unk24 = n;
        r = 1;
        if (b->unk24 <= 0) {
            ItemSlot_UseUp(b->index);
            r = 3;
        }
    }
    return r;
}

#ifdef VERSION_F2
/* Combine kind (File 2 only): b adds 8 to a's stack, up to a full one, and is used up (3); 0 when a is full already. */
s32 func_00587F40(ItemSlot *a, ItemSlot *b) {
    s32 r = 0;
    s16 max = ItemSlot_TypeInfo(a)->max;

    if (a->unk24 < max) {
        a->unk24 += 8;
        if (max < a->unk24) {
            a->unk24 = max;
        }
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}
extern u16 D_003967D6[];

/* Takes the item in slot i out of the room when it is one of the three single-use ids (0x2CF7, 0x2B01, 0xA1). */
void func_0058A890(u16 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0 && (D_003967D6[i * 0x1E] == 0x2CF7 || D_003967D6[i * 0x1E] == 0x2B01 || D_003967D6[i * 0x1E] == 0xA1)) {
        ItemSlot_RemoveObj((u8)i);
        ItemSlot_Free((u8)i);
    }
}

#endif

/* Combine kind: a becomes item arg, b is used up (3). */
s8 Combine_ChangeUseUp(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;

    if ((s16)arg >= 0) {
        ItemSlot_ChangeItem(a->index, arg);
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}

/* Combine kind: a becomes item arg, b stays (1). */
s8 Combine_ChangeKeep(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;

    if ((s16)arg >= 0) {
        ItemSlot_ChangeItem(a->index, arg);
        r = 1;
    }
    return r;
}

/* How items a and b combine (and its arg): character 4 carrying both has her own ways for some
   (classify_owner_inventory_199_special_resource_recipe_candidate); else a's entries in D_007177A0. 0: they don't. */
s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, s16 *arg) {
    s16 kind = 0;
    s16 *info;
    s32 first;
    ItemCombo *c;
    s32 i;
    s32 n;

    if (a == NULL || b == NULL) {
        return 0;
    }
    if (a == b) {
        return 0;
    }
    if ((u16)a->owner < 5 && (u16)b->owner < 5 && D_00476DD0[(u16)a->owner - 1].unkB98 == 4 &&
        D_00476DD0[(u16)b->owner - 1].unkB98 == 4) {
        switch (a->unk6) {
        case 0x1C:
        case 0x66:
        case 0x67:
        case 0x6A:
        case 0x6F:
        case 0x76:
        case 0x1C2:
        case 0x1C7:
            kind = classify_owner_inventory_199_special_resource_recipe_candidate(a, b, arg);
            if (kind != 0) {
                return kind;
            }
            break;
        }
    }
    first = ItemSlot_TypeInfo(a)->combo;
    n = ItemSlot_TypeInfo(a)->combos;
    if (first < 0 || n <= 0) {
        return 0;
    }
    for (i = 0, c = (ItemCombo *)((s16 *)D_007177A0 + first); i < n; i++, c++) {
        if (b->unk6 == c->with) {
            *arg = c->arg;
            kind = c->kind;
            break;
        }
    }
    return kind;
}

/* How item slots ia and ib combine (Item_FindCombine); 0 when either is empty. */
s16 Item_GetCombineKind(u8 ia, u8 ib) {
    ItemSlot *a = &D_003967D0[ia];
    ItemSlot *b = &D_003967D0[ib];
    s16 arg;

    if (a->active == 0 || b->active == 0) {
        return 0;
    }
    return Item_FindCombine(a, b, &arg);
}

#ifdef VERSION_F2
/* File 2 uses its own handlers for these recipes. The jump table in Item_Combine gives their order. */
s32 func_005877E0(ItemSlot *a, ItemSlot *b, s32 id);
s32 func_00587840(ItemSlot *a, ItemSlot *b, s32 item);
s32 func_00587A50(void *a, void *b);
s32 func_00587B30(ItemSlot *a, ItemSlot *b, s16 item);
s32 func_00587C20(ItemSlot *a, ItemSlot *b, s32 item);
s32 func_00587DC0(ItemSlot *a, ItemSlot *b, s32 item);
void func_0058B360(s16 kind, s16 arg, s16 x, DrawObjFull *o);

#define Combine_ChangeKeep func_005877E0
#define replace_first_content_and_redistribute_pair_quantities_candidate func_00587840
#define swap_pair_quantities func_00587A50
#define replace_target_content func_00587B30
#define apply_owner_bank199_recipe_and_destroy_second_candidate func_00587C20
#define consume_type19a_quantity func_00587DC0
#define record_local_actor_resource_recipe func_0058B360
#endif

/* Combine two carried items. A result of 2 means ia was used up, 3 means ib was used up.
   Reversed recipes report the consumed slot in the caller's original order. */
s8 Item_Combine(u8 ia, u8 ib) {
    s8 r = 0;
    s16 kind;
    s16 previousId = 0;
    s16 arg;
    ItemSlot *a = &D_003967D0[ia];
    ItemSlot *b = &D_003967D0[ib];

    if (a->active == 0 || b->active == 0) {
        return 0;
    }
    if (a->owner != 0 && b->owner != 0) {
        kind = Item_FindCombine(a, b, &arg);
        switch ((u8)kind) {
        case 1:
            r = Combine_TopUp(a, b);
            break;
        case 2:
            r = Combine_TopUp(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        case 3:
            r = merge_matching_owned_pair_unless_either_at_capacity_candidate(a, b);
            break;
        case 4:
            r = Combine_ChangeUseUp(a, b, arg);
            break;
        case 5:
            r = Combine_ChangeUseUp(a, b, arg);
            break;
        case 6:
            r = Combine_ChangeUseUp(b, a, arg);
            if (r == 3) {
                r = 2;
            }
            break;
        case 7:
            r = replace_first_content_and_redistribute_pair_quantities_candidate(a, b, arg);
            break;
        case 8:
            r = replace_first_content_and_redistribute_pair_quantities_candidate(b, a, arg);
            if (r == 3) {
                r = 2;
            }
            break;
        case 9:
            r = Combine_ChangeKeep(a, b, arg);
            break;
        case 10:
            r = Combine_ChangeKeep(b, a, arg);
            break;
        case 11:
            r = swap_pair_quantities(a, b);
            break;
        case 12:
            r = swap_pair_quantities(b, a);
            break;
        case 13:
            r = fill_first_quantity(a, b);
            break;
        case 14:
            r = fill_first_quantity(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        case 15:
            previousId = b->unk6;
            r = replace_target_content(a, b, arg);
            break;
        case 16:
            previousId = a->unk6;
            r = replace_target_content(b, a, arg);
            break;
        case 17:
            r = apply_owner_bank199_recipe_and_destroy_second_candidate(a, b, arg);
            break;
        case 18:
            r = consume_type19a_quantity(a, b, arg);
            break;
        case 19:
            r = consume_type19a_quantity(b, a, arg);
            if (r == 2) {
                r = 3;
            }
            break;
        case 20:
            r = replace_pair_content_with_reverse_type14_followup_candidate(a, b, arg);
            break;
        case 22:
            r = Combine_TopUp(a, b);
            break;
        case 23:
            r = Combine_TopUp(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
#ifdef VERSION_F2
        case 24:
            r = func_00587F40(a, b);
            break;
        case 25:
            r = func_00587F40(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
#endif
        }
        if (r != 0) {
            DrawObjFull *o;

            if (a->active != 0) {
                o = &D_00476DD0[a->owner - 1];
            } else {
                o = &D_00476DD0[b->owner - 1];
            }
            record_local_actor_resource_recipe(kind, arg, previousId, o);
        }
    }
    return r;
}

#ifdef VERSION_F2
/* Combination kinds 15 and 16. Item 0x195 changes the other slot and sets the count for certain results. */
s32 func_00587B30(ItemSlot *a, ItemSlot *b, s16 item) {
    s32 result = 0;

    if (a->unk6 != 0x195) {
        return result;
    }
    if (item == 0x13B) {
        item = 0x136;
        b->unk24 = 3;
    } else if (item == 0x13D) {
        item = 0x13C;
        b->unk24 = 3;
    } else if (b->unk6 == 0x133) {
        b->unk24 = 2;
    } else if (b->unk6 == 0x12F) {
        item = 0x13A;
        b->unk24 = 2;
    } else if (b->unk6 == 0x130) {
        item = 0x13A;
        b->unk24 = 3;
    } else if (b->unk6 == 0x131) {
        item = 0x13A;
        b->unk24 = 3;
    }
    if (item >= 0) {
        ItemSlot_SetItem(b, item);
        result = 1;
    }
    return result;
}
#endif

/* Uses up the carried item in slot i (ItemSlot_RemoveObj, and its thing). */
void ItemSlot_UseUp(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0 && (u16)e->owner != 0) {
        ItemSlot_RemoveObj(i);
        ItemSlot_Free(e->index);
    }
}

/* Shows the carried item in slot i in its holder's hand (its thing, flag 0x20000); the thing. */
ItemObj *ItemSlot_ShowInHand(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return NULL;
    }
    if (!((u16)e->owner > 0)) {
        return NULL;
    }
    ItemSlot_RemoveObj(i);
    e->flags |= 0x20000;
    e->obj = ItemObj_New(e->unk6, 0);
    if (e->obj != NULL) {
        ((ItemObj *)e->obj)->flags = e->flags;
        ((ItemObj *)e->obj)->index = i;
    }
    if (ItemSlot_TypeInfo(e)->flags & 1) {
        if ((u16)e->owner <= D_0023BE14) {
#ifdef VERSION_F2
            func_1DABC0(&D_00476DD0[(u16)e->owner - 1]);
#else
            queue_actor_weapon_sound_bank(&D_00476DD0[(u16)e->owner - 1]);
#endif
        }
    }
    return e->obj;
}

/* Player who reserves slot i (being picked up). */
void ItemSlot_Reserve(u8 i, u8 who) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        e->unk2A = who + 1;
    }
}

/* Player who (0xFF: anyone) lets go of slot i's reservation. */
void ItemSlot_Release(u8 i, u8 who) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        if (e->unk2A == who + 1) {
            e->unk2A = 0;
        }
        if (who == 0xFF) {
            e->unk2A = 0;
        }
    }
}

/* Whether slot i is reserved by someone other than who. */
s32 ItemSlot_IsReservedByOther(u8 i, u8 who) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->unk2A == 0) {
        return 0;
    }
    return e->unk2A != who + 1;
}

/* Player who picks up the item in slot i: 2 if Item_CanTake says no; else it's carried (its
   thing and collision go), 1. */
s8 ItemSlot_PickUp(u8 i, u16 who) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    e->flags |= 1;
    if (Item_CanTake(who, i) == 0) {
        return 2;
    }
    e->owner = who + 1;
    e->unk3 = 0;
    e->flags |= 0x800;
    e->flags &= ~0x400;
    e->unk2C = ItemSlot_TypeInfo(e)->unkC + 2;
    if (e->obj != NULL) {
        ItemObj_Free(e->obj);
        e->obj = NULL;
    }
    if (e->unk20 != 0) {
        func_00590CC0(e->unk20);
        e->unk20 = 0;
    }
    return 1;
}

/* For a character in sub-step 2 whose unkCE2 has 0x80 and 0x40: sets 0x20, a count of 60 (120
   at 60 fps) in unk31[1], and starts action 1; returns whether it did. */
s32 actor_action_three_substate_two_flag(DrawObjFull *o) {
    /* match: a switch, as its branches to the shared return show. */
    switch (o->act[2]) {
    case 2:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = D_00306590.unkC != 0 ? 0x3CU : 0x78U;
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Removes item slot i: an owned one through ItemSlot_UseUp; else frees its room object and
   unk20 and clears the slot. */
void ItemSlot_Remove(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        if ((u16)e->owner != 0) {
            ItemSlot_UseUp(i);
        } else {
            if (e->obj != NULL) {
                ItemObj_Free(e->obj);
                e->obj = NULL;
            }
            if (e->unk20 != 0) {
                func_00590CC0(e->unk20);
                e->unk20 = 0;
            }
            ItemSlot_Free(e->index);
        }
    }
}

/* Combine kind: two stacks of one item become one (a filled first, the rest left in b); 1, or
   2 when b is emptied and removed. 0 for different items. */
s8 Combine_MergeStacks(ItemSlot *a, ItemSlot *b) {
    s8 r = 0;
    s16 n;
    s16 max;

    if (a->unk6 == b->unk6) {
        n = a->unk24 + b->unk24;
        max = ItemSlot_TypeInfo(a)->max;
        if (max < n) {
            a->unk24 = max;
            b->unk24 = n - max;
        } else {
            a->unk24 = n;
            b->unk24 = 0;
        }
        r = 1;
        if (b->unk24 <= 0) {
            ItemSlot_Remove(b->index);
            r = 2;
        }
    }
    return r;
}

/* Combine kind: a becomes item arg and b is removed (2). */
s8 Combine_ChangeRemove(ItemSlot *a, ItemSlot *b, s16 arg) {
    s8 r = 0;

    if (arg >= 0) {
        ItemSlot_SetItem(a, arg);
        ItemSlot_Remove(b->index);
        r = 2;
    }
    return r;
}

/* func_005AE980 for the room objects with ids 0x6E (0, 0xBF), 0x6A and 0x6F (1, 0xC0) and
   0x74 (2, 0x5A and 3, 0x5B). */
void func_005AE8E0(ItemObj *o) {
    switch (o->id) {
    case 0x6E:
        func_005AE980(o, 0, 0xBF);
        break;
    case 0x6F:
    case 0x6A:
        func_005AE980(o, 1, 0xC0);
        break;
    case 0x74:
        func_005AE980(o, 2, 0x5A);
        func_005AE980(o, 3, 0x5B);
        break;
    }
}

/* Clears player p's reservation (unk2A: player + 1) on every item slot in use. */
void ItemSlot_ClearReservations(u8 p) {
    s32 i;
    ItemSlot *e;

    for (e = D_003967D0, i = 0; i < 0x100; i++, e++) {
        if (e->active != 0 && e->unk2A == p + 1) {
            e->unk2A = 0;
        }
    }
}

s32 is_locally_controlled_actor(DrawObjFull *o);
void func_0034B330(u16 id);
void route_resource_operation_state_message_candidate(u16 a, u8 b, u8 c);
void ItemSlot_UseOne(DrawObjFull *o, s32 slot);
s32 remove_compact_and_destroy_actor_resource_candidate(DrawObjFull *o, s32 slot);

/* Slot e's item type (the empty one, D_00716980[0x80], for none). It is static and defined here, after every
   function of the file that sits below it in the original, so the compiler knows which registers it leaves alone
   in the functions below (the original keeps arguments in a2/a3 across calls to it). */
static ItemInfo *ItemSlot_TypeInfo(ItemSlot *e) {
    if (e == NULL || e->active == 0) {
        return &D_00716980[0x80];
    }
    if (e->type == 0xFF) {
        return &D_00716980[0x80];
    }
    return &D_00716980[e->type];
}

/* Uses one of the item the actor holds in its four hand slots when the item can be used up, and tells the others. */
void consume_matching_primary_inventory(DrawObjFull *o, u16 item) {
    s32 i;
    ItemSlot *it;
    u8 id;

    if (o == NULL) {
        return;
    }
    for (i = 0; i < 4; i++) {
        id = ((u8 *)o)[VER(0xC84, 0xC94) + i];
        if (id != 0) {
            it = &D_003967D0[id];
            if (it->unk6 == item && (ItemSlot_TypeInfo(it)->flags & 0x200) != 0) {
                if (is_locally_controlled_actor(o) == 1) {
                    func_0034B330(it->unk6);
                }
                if ((ItemSlot_TypeInfo(it)->flags & 0x40000) == 0) {
                    return;
                }
                route_resource_operation_state_message_candidate(it->index, ((u8 *)o)[3], 0);
                ItemSlot_UseOne(o, it->index);
                break;
            }
        }
    }
}

/* Takes the first copy of an item out of an actor's inventory, tells the others and frees its slot. */
void destroy_first_matching_inventory_content(DrawObjFull *o, u16 item) {
    s32 i;
    ItemSlot *it;
    u8 id;

    if (o == NULL) {
        return;
    }
    for (i = 0; i < 4; i++) {
        id = ((u8 *)o)[0xC84 + i];
        if (id != 0) {
            it = &D_003967D0[id];
            if (it->unk6 == item) {
                route_resource_operation_state_message_candidate(it->index, ((u8 *)o)[3], 2);
                remove_compact_and_destroy_actor_resource_candidate(o, it->index);
                return;
            }
        }
    }
    if (((u8 *)o)[0xB98] == 6) {
        for (i = 1; i < 0x20; i++) {
            id = ((u8 *)o)[0xC88 + i];
            if (id != 0) {
                it = &D_003967D0[id];
                if (it->unk6 == item) {
                    route_resource_operation_state_message_candidate(it->index, ((u8 *)o)[3], 2);
                    remove_compact_and_destroy_actor_resource_candidate(o, it->index);
                    return;
                }
            }
        }
    }
}

/* Turns an item slot into the item named in its type when its type allows it; returns 1 if it did. */
s32 transform_resource_to_template_half(DrawObjFull *o, s32 slot) {
    ItemSlot *it;
    s32 r = 0;

    if (o == NULL) {
        return 0;
    }
    it = &D_003967D0[(u16)slot];
    if (it->active == 0) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        func_0034B330(it->unk6);
    }
    if ((ItemSlot_TypeInfo(it)->flags & 0x80000) != 0) {
        ItemSlot_SetItem(it, FIELD(ItemSlot_TypeInfo(it), s16, 0xA));
        r = 1;
    }
    return r;
}

/* Turns a used-up item into its replacement item with a full count, plays a sound and returns 1. */
s32 replace_depleted_owned_resource(u8 slot, DrawObjFull *o) {
    s16 alt;
    u32 fl;
    s32 r = 0;
    ItemSlot *it = &D_003967D0[slot];

    if (it->active == 0) {
        return 0;
    }
    if ((u16)it->owner != 0) {
        fl = ItemSlot_TypeInfo(it)->flags;
        if ((fl & 1) != 0 && (fl & 0x80000) != 0) {
            alt = FIELD(ItemSlot_TypeInfo(it), s16, 0xA);
            if (it->unk24 <= 0 && alt >= 0) {
                if (it->obj != NULL) {
                    if ((s8)((ItemObj *)it->obj)->unk1 == 1) {
                        func_005AE8E0(it->obj);
                        request_actor_sound_or_class1_remap(o, 5);
                    }
                }
                ItemSlot_SetItem(it, alt);
                it->unk24 = ItemSlot_GetFullCount(slot);
                queue_actor_weapon_sound_bank(o);
                r = 1;
            }
        }
    }
    return r;
}
