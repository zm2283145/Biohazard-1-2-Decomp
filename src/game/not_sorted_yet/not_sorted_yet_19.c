/* BOTH GAMES | game > not sorted yet > not_sorted_yet_19.c */
/* GAME.BIN: first-half functions that behave like the original but do not match yet. Each is guarded by NON_MATCHING with what
   differs; the original assembly still builds. */

#include "common.h"
#include "ver.h"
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

#include "talkcond.h"

/* Tells whether the actor may break off its action: when idle in a zone, or when a control in mask 0x440 is
   pressed and its policy allows it.
   File 1 only. */
s32 allow_narrow_action_interrupt_only_when_ce2_bit80_and_control_mask440(u8 *o) {
    if (o[2] == 0 && Char_CheckZonesAndIdle((DrawObjFull *)o) != 0) {
        return 1;
    }
    if ((o[CHR(0xCE2)] & 0x80) != 0) {
        if ((FIELD(o, u32, CHR(0xF80)) & 0x440) == 0) {
            return 0;
        }
        if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o) != 0) {
            return 1;
        }
    }
    return 0;
}
