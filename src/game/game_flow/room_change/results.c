/* BOTH GAMES | game > game flow > room change > results.c */
/* Decoding the results screen's event text. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "talkcond.h"
#include "item.h"
#include "effect.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "savedtarget.h"
#include "job.h"
#include "camera.h"
#include "result_work.h"

#include "result_work.h"
#include "src/game/game_flow/room_change/game_phases.h"
extern ResultWork *gResultWork;

/* Decodes one line of one page of the event text (0x1000 bytes a page, 0x40 a line, every byte inverted) into the
   line buffer and returns it.
   Both games. */
u8 *ResultScreen_DecodeLine(s32 page, s32 line) {
    s8 *src = (s8 *)gResultWork->eventText;
    u8 *dst = (u8 *)gResultWork->line;
    s32 i;
    s32 n;

    src += page * 0x1000;
    src += line * 0x40;
    n = strlen((char *)src);

    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return (u8 *)gResultWork->line;
}
