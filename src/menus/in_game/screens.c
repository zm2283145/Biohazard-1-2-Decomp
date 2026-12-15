/* BOTH GAMES | menus > in game > screens.c */
/* The map: the rooms seen (per room, its parts {count, count parts of 8 bytes}). */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "message.h"
#include "gamedecl.h"
#include "map_state.h"

/* The map screen's controls this frame: the menu pad's, with the two buttons the button setting
   (D_00306590.unk2C) swaps swapped. */

/* The message's demo stream: its name from the text and speaker, then demo\<name>.adx. */

/* Per room, its demo streams by key. */
typedef struct {
    char *key;
    char *name;
} DemoName;

typedef struct {
    s32 room;           /* negative ends it */
    DemoName *names;    /* NULL key ends it */
} DemoRoom;
extern char D_0070D868[]; /* "%02d_%02d_%d" */
extern char D_0070D878[]; /* "%s%s.adx" */
extern char D_0070D888[]; /* "demo\\" */
extern DemoRoom D_006FE340[];
s32 sprintf(char *dst, const char *fmt, ...);
s32 strcmp(const char *a, const char *b);
char *lookup_scene_adx_basename_by_scenario(char *key);

/* Looks up the current scene's music file name and starts preparing its stream. */
void prepare_current_scene_adx_stream_from_scenario_name_table_candidate(void) {
    char file[0x80];
    char key[0x80];
    char *name;

    sprintf(key, D_0070D868, D_0035FFD0.a, D_0035FFD0.b, D_0035FFD0.who);
    if ((name = lookup_scene_adx_basename_by_scenario(key)) != NULL) {
        sprintf(file, D_0070D878, D_0070D888, name);
        prepare_stream_channel_afs_start(1, 0, (s32)file, 0);
    }
}

/* The demo stream for key in this room (NULL: none). */
char *lookup_scene_adx_basename_by_scenario(char *key) {
    DemoRoom *r;
    DemoName *n;
    u16 room;

    room = D_00306590.scenario;
    if (room == 0) {
        return NULL;
    }
    for (r = D_006FE340, n = NULL; r->room >= 0; r++) {
        if (r->room == (room & 0xFFFF)) {
            n = r->names;
            break;
        }
    }
    if (n == NULL) {
        return NULL;
    }
    for (; n->key != NULL; n++) {
        if (strcmp(n->key, key) == 0) {
            return n->name;
        }
    }
    return NULL;
}
