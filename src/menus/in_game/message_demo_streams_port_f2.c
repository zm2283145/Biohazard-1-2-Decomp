/* FILE 2 ONLY | menus > in game > message_demo_streams_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Spoken lines. Some on-screen messages have a recorded voice that plays with them, kept on the disc as a sound file
   ("demo stream": sound read from the disc while it plays). This file finds the sound file for a message.
   Each message is known by a short text key, "AA_BB_C": its two message numbers and who speaks. A table per scenario
   (D_006FE340) lists key and file name. Three fixed texts are used below: D_0070D868 is the key's pattern
   "%02d_%02d_%d", D_0070D888 is the folder "demo\", and D_0070D878 is the pattern "%s%s.adx" that joins folder, name
   and ".adx" (the sound files' type).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "message.h"
#include "gamedecl.h"
#include "map_state.h"
#include "demo_streams.h"
#include "collection_f2.h"
#include "room_change_decls.h"
#include "engine_starting_up_decls.h"
#include "sce.h"
#include "menus_in_game_decls.h"

/* Per scenario, its demo streams by message key. */
typedef struct {
    char *key;
    char *name;
} DemoName;

typedef struct {
    s32 room;           /* the scenario number; negative ends the list */
    DemoName *names;    /* NULL key ends it */
} DemoRoom;
extern DemoRoom D_006FE340[];
char *find_demo_stream_name(char *key);

/* prepare_message_demo_stream: gets the voice of the message on screen ready to play.

   The player hears the character speak the line that is shown. The game runs this when such a message starts.
   If the message has no voice in the table, nothing happens.
   In: nothing (it reads the message being shown, gMsgWork). Out: nothing. Sound channel 1 is the channel the
   game plays spoken lines on.
   The file is in both games, but File 2 keeps its own version of this one function, prepare_message_demo_stream_f2
   (files_and_map_f2.c), which builds the key from the scenario and scene instead.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
#if 0
void prepare_message_demo_stream(void) {
    char file[128];
    char key[128];
    char *name;

    /* Build the message's key, look up its sound file, and get sound channel 1 ready to play "demo\<name>.adx". */
    sprintf(key, D_0070D868, gMsgWork.a, gMsgWork.b, gMsgWork.who);
    if ((name = find_demo_stream_name(key)) != NULL) {
        sprintf(file, D_0070D878, D_0070D888, name);
        prepare_stream_channel_afs_start(1, 0, (s32)file, 0);
    }
}
#endif

/* Looks up the sound file for a message's key in the scenario being played. Runs when a message's voice is made
   ready (prepare_message_demo_stream, its File 2 twin, and select_demo_streams_for_messages).

   In: key, the message's key ("AA_BB_C").
   Out: the sound file's name, or NULL (nothing) when the message has no voice or no scenario is being played.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
#if 0
char *find_demo_stream_name(char *key) {
    DemoRoom *r;
    DemoName *n;
    u16 room;       /* the scenario's number (the table's member is called "room", but it holds scenarios) */

    /* Scenario 0 is "none". */
    room = gOptions.scenario;
    if (room == 0) {
        return NULL;
    }
    /* Find this scenario's list of keys; the table ends with a negative number. */
    for (r = D_006FE340, n = NULL; r->room >= 0; r++) {
        if (r->room == (room & 0xFFFF)) {
            n = r->names;
            break;
        }
    }
    if (n == NULL) {
        return NULL;
    }
    /* Go down the list until the key is the same (strcmp answers 0 for "the same text"). */
    for (; n->key != NULL; n++) {
        if (strcmp(n->key, key) == 0) {
            return n->name;
        }
    }
    return NULL;
}
#endif

/* select_demo_streams_for_messages: lines up the voices for a whole list of messages.

   The player hears the lines of a scene spoken one after the other without a pause for loading. The game runs this
   when a scene's list of messages (gGame.msgs) is set up.
   In: nothing. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. File 1 uses sound channel 1 and File 2 channel 0 (the VER(1, 0) below: first value File 1's,
   second File 2's). */
#if 0
void select_demo_streams_for_messages(void) {
    char buf2[128];     /* the sound file's name with its folder */
    char buf1[128];     /* the message's key */
    char *name;
    s32 i;

    /* For each message: build its key from its two numbers and its speaker, look up the sound file and, if there is
       one, add it to the channel's list. */
    for (i = 0; i < gGame.msgCount; i++) {
        sprintf(buf1, D_0070D868, gGame.msgs[i][0], gGame.msgs[i][1], gGame.msgs[i][2]);
        name = find_demo_stream_name(buf1);
        if (name != NULL) {
            sprintf(buf2, D_0070D878, D_0070D888, name);
            select_stream_backend_afs_entry_by_name(VER(1, 0), buf2);
        }
    }
    /* Start the channel again with its new list and hold it paused, so the first line can start at once. */
    restart_stream_backend(VER(1, 0));
    pause_ADXT_channel(VER(1, 0));
}
#endif
#ifdef VERSION_F2

/* Which demo stream of this scenario belongs to a message key (its first five letters count): its place in the list, or
   -1 when there is none. The first argument is not used.
   Runs when Msg_LoadAckFlags and Msg_MarkPlayerAcknowledged call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Msg_FindDemoStreamIndex(s32 unused, char *key) {
    char name[8];
    DemoRoom *r;
    DemoName *n;
    u16 room;
    s32 i;

    room = gOptions.scenario;
    if (room == 0) {
        return -1;
    }
    for (r = D_006FE340, n = NULL; r->room >= 0; r++) {
        if (r->room == (room & 0xFFFF)) {
            n = r->names;
            break;
        }
    }
    if (n == NULL) {
        return -1;
    }
    for (i = 0; n->key != NULL; n++, i++) {
        memset(name, 0, 8);
        strncpy(name, n->key, 5);
        if (strcmp(name, key) == 0) {
            return i;
        }
    }
    return -1;
}
#endif
