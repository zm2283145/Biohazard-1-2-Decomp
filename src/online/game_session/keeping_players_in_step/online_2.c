// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | online > game session > keeping players in step > online_2.c */
/* Online: the one function of this file clears the 16 actors that messages use (the part of the session code that
   sets up the message system). */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

/* Clears the 16 extra actors a message uses (each one a full actor record, type 10) and points the message's actor
   list at them; it does nothing while the session flag that allows them is off.
   Both games. */
void initialize_sixteen_category_ten_model_work_records_when_session_gate_enabled(DrawObjFull *o) {
    u8 *p;
    s32 i;

    if (gGame.unk28 != 0) {
        gMsgWork.things = o;
        for (i = 0, p = (u8 *)o; i < 16; i++, p += 0x11A0) {
            memset(p, 0, 0x11A0);
            p[2] = 10;
        }
    }
}
