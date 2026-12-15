/* FILE 1 ONLY | game > not sorted yet > script_phase_steps_f1.c */
/* GAME.BIN (File 1 only): script phase dispatchers, destination steering and actor helpers from 0x68B720
   to 0x6A4D90. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

typedef struct {
    u8 pad[0x66];
    u8 a;
    u8 b;
    u8 c;
} Key3;
extern u8 D_0048BF60[];
extern u8 D_0048BF9B[];
extern u8 D_0070D868[];
extern u8 D_0070D878[];
extern u8 D_0070D888[];
s32 sprintf(char *dst, const char *fmt, ...);
char *lookup_scene_adx_basename_by_scenario(char *key);
void select_stream_backend_afs_entry_by_name(s32 slot, const char *name);
void restart_stream_backend(s32 n);
void pause_ADXT_channel(s32 n);

/* Selects the stream entry for each scene key in the list (D_0048BF60), then restarts the retained stream and pauses
   it. */
void select_scene_list_adx_entries_and_restart_stream_candidate(void) {
    char buf2[0x80];
    char buf1[0x80];
    char *name;
    s32 i;

    for (i = 0; i < D_0048BF9B[0]; i++) {
        sprintf(buf1, (char *)D_0070D868, ((Key3 *)(D_0048BF60 + i * 3))->a, ((Key3 *)(D_0048BF60 + i * 3))->b, ((Key3 *)(D_0048BF60 + i * 3))->c);
        name = lookup_scene_adx_basename_by_scenario(buf1);
        if (name != NULL) {
            sprintf(buf2, (char *)D_0070D878, D_0070D888, name);
            select_stream_backend_afs_entry_by_name(1, buf2);
        }
    }
    restart_stream_backend(1);
    pause_ADXT_channel(1);
}
