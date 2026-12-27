/* What File 1's US and PAL discs add to the reading of files. */
#include "common.h"
#include "options.h"

extern void *gRoomPartition;
s32 read_whole_file(void *dir, char *name, void *buf, s32 flags);

/* Reads a file of the room archive into buf. */
s32 read_room_archive_file(char *name, void *buf) {
    return read_whole_file(gRoomPartition, name, buf, 1);
}

#ifdef VERSION_F1_PAL
/* PAL File 1 has no online loads, so it has no loading picture to update. */
void update_loading_screen(void) {
}
#endif

#ifdef VERSION_F1_US
void load_overlay(s32 id);
extern u8 gLastNetOverlay[];

/* Loads overlay 4, or 5 when second is set, and records it as the one to come back to. */
void load_online_overlay(s32 second) {
    if (second == 0) {
        load_overlay(4);
        gLastNetOverlay[0] = 4;
    } else {
        load_overlay(5);
        gLastNetOverlay[0] = 5;
    }
}
#endif
