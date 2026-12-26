#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > partner_ai_file2.h */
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

extern u8 gGameDifficulty[];
extern ItemSlot gRoomItems[];
extern DrawObjFull gPlayers[];
u16 random_number(s32 a);
void set_single_actor_action_and_clear_substates(DrawObjFull *o, u16 v);
s32 Partner_ServiceInventoryEvents(DrawObjFull *o);
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *o, u16 a);
/* match: the function returns u8; its callers here were built against this declaration. */
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
u8 get_single_inventory_priority_byte(DrawObjFull *o, u8 item);
s32 set_single_actor_navigation_destination(DrawObjFull *obj, f32 *pos, s32 room);
s32 advance_single_actor_navigation(DrawObjFull *obj);
void Partner_QueueAdLib(DrawObjFull *o, u32 id);
s32 test_single_actor_goal_interruption_mask(DrawObjFull *o, s32 mask);

/* Random frames from base up to base + range, half as many at 30 frames a second. */
#define WAIT_FRAMES(range, base)                                                            \
    (gOptions.halfRate ? (s32)((u16)random_number(1) % (range) + (base)) / 2                   \
                     : (u16)random_number(1) % (range) + (base))

extern s32 D_008534C0[];

typedef struct {
    u8 unk0[0x15];
    u8 unk15;
    u8 unk16;
} ItemKind;

extern u16 gOptionsScenario[];
ItemKind *ItemSlot_GetInfo(u8 kind);
void *memset(void *p, s32 c, u32 n);
extern u8 gRoomItemId[][0x3C];   /* ItemSlot's item id */
extern u32 gVirusMax[];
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

#else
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

extern u8 gGameDifficulty[];
extern ItemSlot gRoomItems[];
extern DrawObjFull gPlayers[];
u16 random_number(s32 a);
void set_single_actor_action_and_clear_substates(DrawObjFull *o, u16 v);
s32 service_inventory_event_mask(DrawObjFull *o);
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *o, u16 a);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
u8 get_single_inventory_priority_byte(DrawObjFull *o, u8 item);
s32 set_single_actor_navigation_destination(DrawObjFull *obj, f32 *pos, s32 room);
s32 advance_single_actor_navigation(DrawObjFull *obj);
void Partner_QueueAdLib(DrawObjFull *o, u32 id);
s32 test_single_actor_goal_interruption_mask(DrawObjFull *o, s32 mask);

/* Random frames from base up to base + range, half as many at 30 frames a second. */
#define WAIT_FRAMES(range, base)                                                            \
    (gOptions.halfRate ? (s32)((u16)random_number(1) % (range) + (base)) / 2                   \
                     : (u16)random_number(1) % (range) + (base))

extern s32 D_008534C0[];

typedef struct {
    u8 unk0[0x15];
    u8 unk15;
    u8 unk16;
} ItemKind;

extern u16 gOptionsScenario[];
ItemKind *ItemSlot_GetInfo(u8 kind);
void *memset(void *p, s32 c, u32 n);
extern u8 gRoomItemId[][0x3C];   /* ItemSlot's item id */
extern u32 gVirusMax[];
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

#endif
