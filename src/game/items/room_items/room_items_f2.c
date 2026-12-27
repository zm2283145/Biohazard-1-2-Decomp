/* FILE 2 ONLY | game > items > room items > room_items_f2.c */
/* Items lying in the room: setting them up, placing and drawing them. */

#include "scene.h"
#include "effect.h"
#include "common.h"
#include "item.h"
#include "options.h"
#include "enemy.h"
#include "actor_f2.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"

typedef struct RenderEffect {
    u8 pad0[0xE];
    s16 unkE;           /* 0x00E */
    u8 pad10[0x18 - 0x10];
    void (*draw)(struct RenderEffect *e); /* 0x018 */
    u8 pad1C[0x200 - 0x1C];
    f32 unk200[3];      /* 0x200 */
    u8 pad20C[0x23C - 0x20C];
    u32 flags;          /* 0x23C */
    u8 pad240;
    u8 group;           /* 0x241 */
} RenderEffect;

typedef struct {
    u8 pad0[0x18];
    RenderEffect *effect; /* 0x18 */
} RenderQueueEntry;

extern Light D_3060D8;
extern Vec3 D_006D5C00[];
void *memcpy(void *dst, const void *src, u32 n);
void flSetRenderState(s32 cmd, u32 arg);
void publish_base_lighting_block(void);
void select_top_two_eligible_lights(f32 *p, s32 group);

ItemObj *ItemObj_Alloc(s32 n);
s16 func_00345610(ItemObj *o, s16 id);
void func_00341EB0(void *o);
void func_005677F0(ItemObj *o);
void func_005B1910(ItemObj *o, void *x);

void *memset(void *dst, s32 c, u32 n);

/* One entry of the 0x81-entry table at gItemTypeProps (8 bytes). */
typedef struct {
    s16 value;          /* 0x00 */
    s16 unk2;
    s16 unk4;
    s16 unk6;
} ItemValue;

extern s32 D_0023BE5C;
extern s16 D_0023BF6C;
extern u8 gItemCombos[];
extern u8 D_007175A0[];
extern u8 D_00716770[];
extern u8 gItemTypeById[];
extern ItemValue gItemTypeProps[];
extern u8 D_0048BDE2[];
extern u16 D_00491190[];

/* Draws a queued effect with the lighting it needs: a white copy of the first light, or the lights nearest it.
   File 2 only. */
void render_queued_resource_instance_with_position_state_candidate(RenderQueueEntry *q) {
    Light l;
    RenderEffect *e;

    e = q->effect;
    memcpy(&l, &D_3060D8, sizeof(Light));
    l.w[3] = 1.0f;
    l.w[2] = 1.0f;
    l.w[1] = 1.0f;
    l.w[11] = 1.0f;
    l.w[10] = 1.0f;
    l.w[9] = 1.0f;
    if (e->flags & 0x20000) {
        publish_base_lighting_block();
        select_top_two_eligible_lights(e->unk200, e->group);
        e->draw(e);
        return;
    }
    if (e->flags & 0x1000) {
        memcpy(&l.w[13], &D_006D5C00[e->unkE], sizeof(Vec3));
        flSetRenderState(0x5A, (u32)&l);
    } else {
        publish_base_lighting_block();
    }
    select_top_two_eligible_lights(e->unk200, e->group);
    e->draw(e);
    if (e->flags & 0x1000) {
        publish_base_lighting_block();
    }
}

/* Makes the thing of an item in a room: model id, update func_005677F0, its animation at `frame` (half of it at 30
   frames a second), and x for func_005B1910. Returns NULL when there is no thing free.
   File 2 only. */
ItemObj *func_00565220(s32 id, s32 frame, void *x) {
    ItemObj *o;

    if ((o = ItemObj_Alloc(1)) == NULL) {
        return NULL;
    }
    o->active = 1;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = 0;
    o->draw = func_00341EB0;
    o->unk238 = 0xFF;
    o->update = func_005677F0;
    o->unk218 = 0.0f;
    func_00345610(o, id);
    o->modelLoaded = 0;
    o->frame = gOptions.halfRate != 0 ? (s16)frame / 2 : (s16)frame;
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
    func_005B1910(o, x);
    return o;
}

/* Clears the room's item tables for a new scene: the items, the item type and combination tables, the 0x81 default
   values (0x32 each), and the fact words; then marks the last-picked id (0x491190) as none.
   File 2 only. */
void func_005657C0(void) {
    s32 i;

    memset(gRoomItems, 0, 0x3C00);
    D_0023BE5C = 0;
    D_0023BF6C = 0;
    memset(gItemCombos, 0, 0x300);
    memset(D_007175A0, 0, 0x40);
    memset(gItemInfo, 0, 0xC18);
    memset(D_00716770, 0, 0x204);
    memset(gItemTypeById, 0xFF, 0x258);
    for (i = 0; i < 129; i++) {
        gItemTypeProps[i].value = 0x32;
        gItemTypeProps[i].unk4 = 0;
        gItemTypeProps[i].unk2 = 0;
        gItemTypeProps[i].unk6 = 0;
    }
    memset(D_0048BDE2, 0, 0x20);
    for (i = 3; i >= 0; i--) {
        *(u16 *)((u8 *)&D_0048AC10 + 0x1318 + i * 2) = 0;
    }
    D_00491190[0] = 0xFFFF;
}

/* Empty function.
   File 2 only. */
void func_00566D90(void) {
}

extern void *D_006D5C30[];

void activate_delayed_resource_instance_only_at_exact_zero_counter_candidate(void *o);
ItemInfo *ItemSlot_GetInfo(u8 item);

/* Makes the thing of an item that starts later: model id, update activate_delayed_resource_instance_only_at_exact_zero_counter_candidate, its animation at
   `frame` (half of it at 30 frames a second), and x for func_005B1910. Returns NULL when there is no thing free.
   File 2 only. */
ItemObj *allocate_resource_instance_with_delayed_update_callback_candidate(s32 id, s32 frame, void *x) {
    ItemObj *o;

    if ((o = ItemObj_Alloc(1)) == NULL) {
        return NULL;
    }
    o->active = 1;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = 0;
    o->draw = func_00341EB0;
    o->unk238 = 0xFF;
    o->update = activate_delayed_resource_instance_only_at_exact_zero_counter_candidate;
    o->unk218 = 0.0f;
    func_00345610(o, id);
    o->modelLoaded = 0;
    o->frame = gOptions.halfRate != 0 ? (s16)frame / 2 : (s16)frame;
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
    func_005B1910(o, x);
    return o;
}

/* Points an item's thing at an item id: its update function, and its model's block set (File 1 finds the model's
   root and copies its bone matrices instead).
   File 2 only. */
void rebind_resource_instance_content_and_indexed_blocks_candidate(ItemObj *o, u16 id) {
    if (o != NULL) {
        o->id = id;
        o->update = D_006D5C30[ItemSlot_GetInfo(o->index)->unk14];
        if (func_00345610(o, id) >= 0) {
            o->modelLoaded = 1;
        } else {
            o->modelLoaded = 0;
        }
    }
}
