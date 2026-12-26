/* FILE 2 ONLY | include > use_at_spot_and_swing_f2.h */
#ifndef USE_AT_SPOT_AND_SWING_F2_H
#define USE_AT_SPOT_AND_SWING_F2_H

#include "common.h"
#include "object.h"
#include "item.h"
#include "vu0.h"
#include "enemy_f2_steps.h"

/* A key: which value at which frame. */
typedef struct {
    f32 value;
    s32 frame;
} ItemCurveKey;

/* An item of the room, as far as where it is. */
typedef struct {
    u8 unk0[0x1C0];
    Mat44 mat;          /* 0x1C0 */
    f32 pos[3];         /* 0x200 */
    u8 unk20C[0x30];
    s32 flags;          /* 0x23C */
} SwingItem;

/* The work of a task that swings an item. */
typedef struct {
    u8 unk0[8];
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    u8 unk10[0x18];
    ActorF2 *owner;     /* 0x28 */
    SwingItem *item;    /* 0x2C */
    u8 unk30[0x40];
    f32 at[3];          /* 0x70 */
} CurveSwingTask;

/* A character, as far as the item it uses. */
typedef struct {
    u8 unk0[8];
    u8 act[4];          /* 0x08 */
    u8 unkC[6];
    s16 timer3;         /* 0x12 */
    u8 unk14[0x537];
    u8 motionKind;      /* 0x54B */
    u8 unk54C[0x600];
    u8 answer;          /* 0xB4C */
    u8 answerTo;        /* 0xB4D */
    u8 unkB4E[0x13E];
    u8 hand;            /* 0xC8C */
    u8 unkC8D[2];
    u8 use;             /* 0xC8F */
    u8 unkC90[0x28];
    s16 weaponKind;     /* 0xCB8 */
    u8 unkCBA[0xDC];
    u16 events;         /* 0xD96 */
    u8 unkD98[0x13];
    u8 request;         /* 0xDAB */
    u8 unkDAC[0x1DC];
    s32 pressed;        /* 0xF88 */
} SpotItemUser;

extern f32 D_00239CB0;
extern u8 gOptionsHalfRate[];
extern Vec3 D_007198D0;
extern ItemCurveKey *D_2497F8[2];
extern u8 D_00389745[];    /* the step of the use */

void ItemSlot_PutAway(u8 slot);
void func_003404F0();
s32 is_session_submode_1_or_2();
void Char_SaveStart();
void serialize_actor_state_message_candidate();
s32 is_session_offline();
s32 Task_Free();
ItemObj *ItemObj_New(s32 id, s32 a);
s32 ItemObj_Free();
void Effect_LinkRandomPairToActor();
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate();
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate();
void ItemSlot_Release();
s32 turn_actor_yaw_to_stick_heading(DrawObjFull *o);
s32 remove_item_object_for_actor();

s32 Item_UseAtSpotWithServer(SpotItemUser *o, u8 *item);
void Task_MoveItemAlongKeyCurves(CurveSwingTask *task);

#endif
