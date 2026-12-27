/* PAL FILE 1 ONLY | regional > menus > screen_data_pal.c */
/* How the map and file screens get their data on SLES_515.89.

   The PAL disc of File 1 was built from later code than the Japanese one. It reads the item messages, the files, the
   doors and the map out of packs with one loader, as File 2 does, where the Japanese File 1 reads a file for each.
   These are the functions of that loader which the Japanese File 1 does not have; File 2 has every one of them
   (src/menus/inventory_map_and_files/map_screen_loading_f2.c and files_and_map_f2.c), under the names used here.
   The functions both discs have, in PAL's form, are in src/ under VERSION_F1_PAL. The loader itself is in
   screen_data_packs_pal.c. */

#include "common.h"
#include "options.h"
#include "gamedecl.h"
#include "game.h"

/* The room's doors (the pack's door entry). */
typedef struct {
    u8 *buf;            /* 0x00 */
    u8 *unk4;           /* 0x04 */
    u8 *unk8;           /* 0x08: the file's body (after a 0x10 header) */
    s32 unkC;           /* 0x0C */
    s32 unk10;
    s32 size;           /* 0x14 */
    u8 *end;            /* 0x18: 0x80 bytes cleared after the file */
} DoorData;

extern DoorData gMapData;
/* What the loader read: 10 entries, the common pack's first, and the size of each. Entry 7 is the doors. */
extern u8 *gScreenDataEntries[];
extern s32 gScreenDataSizes[];
extern s32 gFilesBackgroundMemory[];    /* where the file screen's background goes */
extern void *gFilesBackground;
extern u8 *gMapDefinition;

void *memset(void *dst, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
s32 strcmp(const s8 *a, const s8 *b);
s8 *strcpy(s8 *dst, const s8 *src);
void init_files_background(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 open_map_view(u8 *map);
s32 setup_image_packet_buffers(s32 a, s32 buf, s32 count, s32 tbp);
s32 setup_file_image_packet_buffers(s32 a, s32 buf, s32 count, s32 tbp);
void func_003478F0(void);
extern u8 gMapScreen[];
extern s32 gItemPictureMemory[];    /* where the item and file pictures go */

/* Clears the 0x594-byte block that gFilesBackgroundMemory names, remembers it in gFilesBackground and starts
   init_files_background on the 64-aligned end of the block.
   PAL File 1 only (File 2 has the same function). */
void start_files_background(void) {
    s32 base = gFilesBackgroundMemory[0];

    gFilesBackground = (void *)base;
    memset(gFilesBackground, 0, 0x594);
    init_files_background(0, (base + 0x5D3) / 64 * 64, 0x20, gOptions.unk_56 + 0x400, 0);
}

/* Makes room for the item and file pictures in memory; returns the first address after them. Does nothing unless
   option unk45 is 1. It calls func_003478F0 first, which File 2 does not.
   PAL File 1 only (File 2 has the same function). */
s32 Item_ReservePictureBuffers(void) {
    s32 buf = gItemPictureMemory[0];

    func_003478F0();
    if (gOptions.unk45 != 1) {
        return buf;
    }
    memset(gMapScreen, 0, 0xD4);
    buf = setup_image_packet_buffers(0, buf, 40, gOptions.unk_56);
    buf = setup_file_image_packet_buffers(0, buf, 1, gOptions.unk_56 + 0x600);
    gGame.itemMessagesLoaded = 1;
    return buf;
}

/* Tells whether the scenario is none of 1, 2, 0x1C, 0x23 and 0x29.
   PAL File 1 only (File 2 has the same function, with its own scenarios). */
s32 scenario_silences_map_close(void) {
    u16 s = gOptions.scenario;

    if (s == 1) {
        return 0;
    }
    if (s == 2) {
        return 0;
    }
    if (s == 0x1C) {
        return 0;
    }
    if (s == 0x23) {
        return 0;
    }
    return s != 0x29;
}

/* Returns the first of the loaded entries.
   PAL File 1 only (File 2 has the same function). */
u8 *get_first_screen_pack(void) {
    return gScreenDataEntries[0];
}

/* Starts loading the common item messages (mode 0) or the room's map (mode 1), marking the other as gone, unless it is
   loaded already; returns 1 if it started.
   PAL File 1 only (File 2 has the same function). */
s32 start_screen_data_load(s32 mode) {
    gGame.filesScreenLoaded = 1;
    if (mode == 0) {
        gGame.mapLoaded = 0;
        if (gGame.itemMessagesLoaded == 1) {
            return 0;
        }
        Item_ReservePictureBuffers();
        return 1;
    }
    if (mode == 1) {
        gGame.itemMessagesLoaded = 0;
        if (gGame.mapLoaded == 1) {
            return 0;
        }
        open_map_view(gMapDefinition);
        return 1;
    }
    return 0;
}

/* Copies the pack's door entry into the door buffer and indexes its records, as the Japanese File 1's door reader
   does for the door%03d.dat file.
   PAL File 1 only (File 2 has the same function). */
void load_door_records_f2(void) {
    DoorData *d;
    u8 *buf;

    if (gScreenDataEntries[7] == NULL) {
        return;
    }
    if (gOptions.door == NULL) {
        return;
    }
    memset(gOptions.door, 0, 0x4000);
    memset(&gMapData, 0, sizeof(gMapData));
    gMapData.buf = gOptions.door;
    /* match: the volatile reads keep the entry's address and size loading before the buffer is stored */
    memcpy(gMapData.buf, *(u8 *volatile *)&gScreenDataEntries[7], *(volatile s32 *)&gScreenDataSizes[7]);
    d = &gMapData;
    d->size = gScreenDataSizes[7];
    buf = d->buf;
    d->unk4 = ((u8 **)buf)[0];
    d->unkC = ((s32 *)buf)[1];
    d->unk8 = buf + 0x10;
    d->unk4 = (u8 *)((u32)d->unk4 + (u32)d->unk8);
    d->end = d->buf + d->size;
    memset(d->end, 0, 0x80);
}

/* Finds the first <xy> tag of the text that equals tag, copies the text after it to out and cuts the text there; out
   is empty when no tag matches.
   PAL File 1 only (File 2 has the same function). */
void split_text_at_tag(s8 *text, s8 *out, s8 *tag) {
    while (*text != 0) {
        if (*text == 0x3C) {
            out[0] = *text;
            out[1] = text[1];
            out[2] = text[2];
            out[3] = 0;
            if (strcmp(out, tag) == 0) {
                strcpy(out, text + 3);
                *text = 0;
                return;
            }
        }
        text++;
    }
    out[0] = 0;
}
