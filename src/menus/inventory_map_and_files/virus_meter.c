/* BOTH GAMES | menus > inventory map and files > virus_meter.c */
/* Showing the virus meter. */

#include "common.h"
#include "files_background.h"
#include "thing.h"
#include "object.h"
#include "ver.h"
#include "uiscreen.h"
#include "sce.h"
#include "game.h"
#include "message.h"
#include "options.h"
#include "gamedecl.h"

extern DrawObjFull gPlayers[];
extern u8 gOpenMenuPage[];
void reset_files_background_tint(void);
void play_bank_sound_default(s32, s32);
void register_unique_render_callback_up(void *);
void Inventory_DrawVirusPercent(void);

/* Starts the stat notification for the local player or extends its time to 300 frames.
   Both games. */
void show_virus_meter(void) {
    GameState *g = &gGame;

    if (gOptions.unk10[2] == 0 && g->unkBD == 0 && gOpenMenuPage[0] == 0) {
        load_item_message_files(0);
        if (g->unkB0 != 0) {
            g->unkB2 = 0x12C;
        } else {
            g->unkB0 = 1;
            g->unkB1 = 1;
            g->unkB2 = 0x12C;
            if (!(gPlayers[g->playerNo].status & 8)) {
                play_bank_sound_default(9, 0);
            }
        }
        reset_files_background_tint();
        register_unique_render_callback_up(&Inventory_DrawVirusPercent);
    }
}
