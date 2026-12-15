/* BOTH GAMES | game > items > inventory > inventory_5.c */
/* GAME.BIN: actor turns and waits, effects and shots an actor makes, room points and the release of the NPC models. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
ItemObj *ItemObj_New(s32 id, s32 a);
void ItemSlot_SetItem(ItemSlot *e, s16 id);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(f32 *pos, u8 *kind, s32 want);
void insert_or_replace_bounded_position_record_by_byte_id_candidate(void *rec);

#pragma push
#pragma optimize_for_size off
/* Publishes the position of every room item in `room` that nobody holds and that has flag 1 set, as a class 5 map
   position, and returns how many it published. */
/* match: optimize_for_size off keeps the record's member addresses in saved registers. */
s8 collect_unowned_flagged_item_positions(s32 room) {
    ItemPosition rec;
    s8 count = 0;
    s32 i;
    ItemSlot *item = D_003967D0;

    for (i = 0; i < 256; i++, item++) {
        if (item->active != 0 && item->owner == 0 && (item->flags & 1) && (u8)item->unk1 == (u16)room) {
            rec.kind = 5;
            rec.slot = item->index;
            rec.room = (u8)item->unk1;
            rec.x = item->pos[0];
            rec.z = item->pos[2];
            insert_or_replace_bounded_position_record_by_byte_id_candidate(&rec);
            count++;
        }
    }
    return count;
}
#pragma pop

/* Turns a room item of id 0x3201 into an unowned item of id 0x3200 in the actor's room at a point (2 units above it)
   and, if that room is the one on screen, creates its object there. */
void convert_item_3201_to_3200(DrawObjFull *o, s32 index, f32 *at) {
    ItemSlot *item = &D_003967D0[(u16)index];
    ItemObj *obj;

    if (item->unk6 == 0x3201) {
        ItemSlot_SetItem(item, 0x3200);
        item->owner = 0;
        item->flags |= 0x200000;
        item->flags &= ~0x800;
        item->unk1 = o->unk1E2;
        *(Vec3 *)item->pos = *(Vec3 *)at;
        item->pos[1] += 2.0f;
        item->unk16 = 0;
        item->unk14 = 0;
        item->place = 0;
        if (D_00306590.unk1C == (u8)item->unk1) {
            if ((obj = ItemObj_New(item->unk6, 1)) != NULL) {
                *(Vec3 *)obj->pos = *(Vec3 *)item->pos;
                obj->flags = item->flags;
                obj->index = item->index;
                item->obj = obj;
                query_floor_height_and_return_class_with_local_scratch_candidate(obj->pos, obj->unk241, 0xFF);
            }
        }
    }
}
