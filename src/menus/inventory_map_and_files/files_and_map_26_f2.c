// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | menus > inventory map and files > files_and_map_26_f2.c */
/* GAME.BIN, File 2: the item pickup prompt. */
#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "model.h"
#include "uiscreen.h"
#include "game.h"

extern u8 D_00389740[];
extern u16 D_00723EA0[];
void func_005C3950(DrawObjFull *o, s32 a);
void DemoCameraRequest(s32 id, s32 bank);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);
void Item_TakeConfirmed(DrawObjFull *o,
    u8 item);

/* Runs the item pickup prompt: mode 0 waits for the confirm button and reports whether it was pressed, mode 1 takes
   the chosen extra item through the pickup route and clears the pending state. */
s32 func_006AFA90(DrawObjFull *o, s32 mode) {
    s32 item;
    u8 picked;
    s32 flags;

    switch (mode) {
    case 0:
        func_005C3950(o, 0);
        if (D_0048BF60.unkB4[0] < 2) {
            flags = o->ctrl.pressed;
            if (!(flags & 0x20)) {
                if (flags & 0x10) {
                    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
                    return 1;
                }
                return 0;
            }
        }
        if (D_00723EA0[0] & 0x10) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
            return 1;
        }
        break;
    case 1:
        if (D_0048BF60.unkB4[1] == 1) {
            DemoCameraRequest(5, 0);
        } else {
            DemoCameraRequest(8, 0);
        }
        picked = o->unkC84[D_00389740[0]];
        item = picked;
        Item_TakeConfirmed(o, picked);
        if (item != 0 && item == o->unkC84[D_00389740[0]]) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, item);
        }
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
        D_0048BF60.unkB4[0] = 0;
        return 1;
    }
    return 0;
}
