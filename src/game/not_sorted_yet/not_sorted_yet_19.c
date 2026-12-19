/* BOTH GAMES | game > not sorted yet > not_sorted_yet_19.c */
/* GAME.BIN: first-half functions that behave like the original but do not match yet. Each is guarded by NON_MATCHING with what
   differs; the original assembly still builds. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "thing.h"
#include "options.h"
#include "game.h"
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(void *o);

/* Copies the response serial of a packet into the actor (and its linked partner) and clears four related bytes.
   Both games. */
void restore_packet_response_serial(u8 *p) {
    u8 *a = *(u8 **)(p + 8);
    u8 *b = NULL;
    u8 *linked = *(u8 **)(a + 0x28);

    if (linked != NULL) {
        b = a;
        a = linked;
    }
    a[0x116] = p[0x1B];
    a[0x11A] = a[0x119] = a[0x118] = a[0x117] = 0xFF;
    if (b != NULL) {
        b[0x116] = a[0x116];
        b[0x11A] = b[0x119] = b[0x118] = b[0x117] = 0xFF;
    }
}
#ifdef NON_MATCHING   /* the saved registers of the proxy and its owner are swapped (s0/s1) */
s32 test_room_grid_object_counter_below_capacity_and_not_transitioning_candidate(u8 n);

/* A grid object's owner (0xBA0: flags; 0xCB0: the mode it last published). */
typedef struct {
    u8 unk0[0xBA0];
    u32 flags;
    u8 unkBA4[0xC74 - 0xBA4];
    u8 unkC74;
    u8 unkC75;
    u8 unkC76;
    u8 unkC77[0xCB0 - 0xC77];
    u8 mode;
} GridOwner;

typedef struct {
    u8 unk0[0x34];
    GridOwner *owner;
    u8 unk38[0x44 - 0x38];
    u8 mode;            /* 0x44 */
    u8 flag;            /* 0x45 */
} GridProxy;

/* Passes a grid proxy's mode and flag on to its owner, unless the room's counter is full or the owner already has
   that mode.
   File 1 only. */
void collision_proxy_publish_grid_object(GridProxy *p) {
    GridOwner *owner = p->owner;

    if ((s8)test_room_grid_object_counter_below_capacity_and_not_transitioning_candidate(p->mode)) {
        if (owner->flags & 0x4000) {
            if (owner->mode == p->mode) {
                return;
            }
        }
        owner->unkC74 = 1;
        owner->unkC75 = 1;
        owner->unkC76 = p->flag;
        owner->mode = p->mode;
    }
}
#endif

#include "talkcond.h"

/* Tells whether the actor may break off its action: when idle in a zone, or when a control in mask 0x440 is
   pressed and its policy allows it.
   File 1 only. */
s32 allow_narrow_action_interrupt_only_when_ce2_bit80_and_control_mask440(u8 *o) {
    if (o[2] == 0 && Char_CheckZonesAndIdle((DrawObjFull *)o) != 0) {
        return 1;
    }
    if ((o[0xCE2] & 0x80) != 0) {
        if ((FIELD(o, u32, 0xF80) & 0x440) == 0) {
            return 0;
        }
        if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o) != 0) {
            return 1;
        }
    }
    return 0;
}
