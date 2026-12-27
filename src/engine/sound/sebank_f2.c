/* FILE 2 ONLY | engine > sound > sebank_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/engine/sound/sebank.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "cri.h"
#include "sce.h"

/* Look a file name up in a partition's name table (stored XORed with 0xFF). Leading ROM\, RDT\ or
   EDIT\ is dropped and \ / . - become _. */
s32 find_archive_name_in_table(char **table, s32 n, const char *name);
extern char *gRoomPartNames[];
s32 request_sound_default_params(s32 bank, s32 id, s32 unused);

#if defined(VERSION_F2_US)
#define ROOM_PART_FILES 1087
#elif defined(VERSION_F2_PAL)
#define ROOM_PART_FILES 1122
#else
#define ROOM_PART_FILES 1397
#endif

/* Looks a file name up in the table of 1397 names at gRoomPartNames (the movie player's lookup).
   File 2 only. */
s32 lookup_room_part_name(const char *name) {
    return find_archive_name_in_table(gRoomPartNames, ROOM_PART_FILES, name);
}

/* Plays sound 4 of bank 0 with default settings.
   File 2 only. */
void func_001B7FF0(void) {
    request_sound_default_params(0, 4, 0);
}
