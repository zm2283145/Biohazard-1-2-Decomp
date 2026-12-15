// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | online > game session > keeping players in step > online_2.c */
/* GAME.BIN: the game's main task (slot 4) and its top-level states. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

/* The message's 16 extra things (0x11A0 bytes each, type 10), cleared, when it has its characters. */
void initialize_sixteen_category_ten_model_work_records_when_session_gate_enabled(DrawObjFull *o) {
    u8 *p;
    s32 i;

    if (D_0048BF60.unk28 != 0) {
        D_0035FFD0.things = o;
        for (i = 0, p = (u8 *)o; i < 16; i++, p += 0x11A0) {
            memset(p, 0, 0x11A0);
            p[2] = 10;
        }
    }
}
