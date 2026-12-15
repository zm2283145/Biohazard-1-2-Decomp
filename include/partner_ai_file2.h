/* The computer-controlled partner, File 2's own part (src/game/partner_ai/): what its files share */
#ifndef PARTNER_AI_FILE2_H
#define PARTNER_AI_FILE2_H
#include "common.h"
#include "object.h"
#include "item.h"
#include "zone.h"
#include "options.h"
#include "relation.h"
#include "ctrl.h"
#include "vu0.h"

extern u8 D_0049135A[];
extern ItemSlot D_003967D0[];
extern DrawObjFull D_00476DD0[];
u16 random_number(s32 a);
void set_single_actor_action_and_clear_substates(DrawObjFull *o, u16 v);
s32 service_inventory_event_mask(DrawObjFull *o);
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *o, s32 a);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
u8 get_single_inventory_priority_byte(DrawObjFull *o, u8 item);
s32 set_single_actor_navigation_destination(DrawObjFull *obj, f32 *pos, s32 room);
s32 advance_single_actor_navigation(DrawObjFull *obj);
void queue_single_actor_reaction_from_policy(DrawObjFull *o, s32 id);
s32 test_single_actor_goal_interruption_mask(DrawObjFull *o, s32 mask);

/* Random frames from base up to base + range, half as many at 30 frames a second. */
#define WAIT_FRAMES(range, base)                                                            \
    (D_00306590.unkC ? (s32)((u16)random_number(1) % (range) + (base)) / 2                   \
                     : (u16)random_number(1) % (range) + (base))

extern s32 D_008534C0[];

typedef struct {
    u8 unk0[0x15];
    u8 unk15;
    u8 unk16;
} ItemKind;

extern u16 D_003137BA[];
ItemKind *ItemSlot_GetInfo(u8 kind);
void *memset(void *p, s32 c, u32 n);
extern u8 D_003967D6[][0x3C];   /* ItemSlot's item id */
extern u32 D_00728500[];
s32 flatten_single_actor_carried_item_ids(DrawObjFull *o, u8 *slots, s32 n);

/* The partner's remark fields as these set them (File 2's layout). */
typedef struct {
    u8 unk0[0x10BC];
    u8 unk10BC;             /* 0x10BC */
    u8 unk10BD;             /* 0x10BD */
    u8 unk10BE;             /* 0x10BE */
    u8 unk10BF;
    s16 unk10C0;            /* 0x10C0 */
    s16 unk10C2;            /* 0x10C2 */
} RemarkOrder;

/* game/partner_ai/helping_the_player.c */
u8 choose_partner_item_for_lead(DrawObjFull *o, u8 *slots, s32 n);

/* game/partner_ai/fighting_plans.c */
Zone *find_nearest_kind7_zone(f32 *pos);

#endif
