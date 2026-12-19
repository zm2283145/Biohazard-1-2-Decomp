/* BOTH GAMES | game > player > commands > action_step_starts.c */
/* Marks the map and file screens' data as not loaded and loads the files screen again (a script command calls it). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "game.h"
void load_item_message_files(s32 a);

/* Clears the loaded flags of the screen data (item messages, map, files screen) and one more flag, then loads the files
   screen's data again. Both games.
   Both games. */
void reset_screen_load_flags_and_reload(void) {
    gGame.unkBD = 0;
    gGame.filesScreenLoaded = 0;
    gGame.itemMessagesLoaded = 0;
    gGame.mapLoaded = 0;
    load_item_message_files(0);
}
