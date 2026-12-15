/* BOTH GAMES | game > game flow > flags and messages > flags_and_messages_3.c */
/* GAME.BIN: the timers enemies start their actions with, item claims, effect parts and spoken line tasks. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[4];
    u8 priority;        /* 0x05 */
    u8 unk6[2];
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 unkC;           /* 0x0C */
    s16 unkE;           /* 0x0E */
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12 */
    void (*onKill)(void); /* 0x14 */
    u8 unk18[0x70 - 0x18];
    f32 unk70;          /* 0x70 */
    f32 unk74;          /* 0x74 */
} SpkTextTask;

typedef struct {
    u8 unk0[5];
    u8 unk5;
    u8 slot;            /* 0x06 */
    u8 unk7[0x28 - 7];
    s32 unk28;
    u8 unk2C[4];
    u8 pose[4];         /* 0x30 */
} PoseTask;
extern u8 D_00476DC4[];
extern SpkTextTask *D_00476DC0[];
extern u8 D_00472F10[];
void tick_spk_text_task(void);
void remove_text_bank_messages(s32 a, s32 b);
Zone *Zone_FindDoor(u8 id);
void func_00682800(void);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);

/* Starts the task that shows spoken line a for c frames after a delay of d; a line already up is taken down, unless
   its priority number is lower (it then stays). */
void request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(s16 a, u8 b, s16 c, s16 d, u8 prio) {
    SpkTextTask *t;

    if ((u8)D_0048BF60.unk3A != 0) {
        if (D_00476DC4[0] < prio) {
            return;
        }
        t = D_00476DC0[0];
        if (t->active != 0 && t->onKill == tick_spk_text_task) {
            remove_text_bank_messages(t->unkE, t->unk12);
            t->step = 2;
            D_0048BF60.unk3A = 0;
        }
    }
    t = create_callback_task(NULL, tick_spk_text_task);
    if (t == NULL) {
        return;
    }
    D_00476DC0[0] = t;
    D_0048BF60.unk3A = 1;
    t->priority = prio;
    D_00476DC4[0] = prio;
    t->unkC = d;
    t->unkE = b;
    t->unk10 = c;
    t->unk12 = a;
    t->unk70 = 64.0f;
    t->unk74 = 380.0f;
}

/* Locks (on) or unlocks door bit of room; in our room it also makes the task that moves the door's model. */
/* match: `slot` is an s32 that the original leaves unset for door kinds other than 0 and 2; the clear mask is
   `(u16)~(1 << bit)`. */
void set_room_flag_channel_two_and_create_current_object_pose_task(u8 room, u8 bit, s32 on) {
    Zone *z;
    PoseTask *t;
    s32 slot;

    if (on) {
        D_0048AFB0[room][2] |= 1 << bit;
    } else {
        D_0048AFB0[room][2] &= (u16)~(1 << bit);
    }
    if (room == D_00306590.unk1C) {
        z = Zone_FindDoor(bit);
        if (z != NULL) {
            switch (z->kind) {
            case 0:
                slot = (u8)z->unk4C;
                break;
            case 2:
                slot = (u8)z->unk44;
                break;
            }
            if ((t = create_callback_task(NULL, func_00682800)) != NULL) {
                bind_model_slot_to_external_pose_and_copy_current_pose(slot, t->pose);
                t->slot = slot;
                t->unk28 = 0;
                t->unk5 = D_00472F10[(u8)slot];
            }
        }
    }
}
