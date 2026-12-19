/* BOTH GAMES | online > lobby > chat > pl78.c */
/* NETWK.BIN: clearing the player's move work, and reading the labels the game stores as inverted text: the map file's
 * labels here, the item labels in item_label.c. Not chat code: the file waits for the one-tree move.
 *
 * clr_move_work is from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the
 * mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/main/pl/pl78.c. */
#include "common.h"

/* The start of the map file: where its labels start. */
typedef struct {
    u8 unk0[8];
    s32 labels;                     /* from the start of the file */
} MapFileHead;

/* One of the map file's labels (0x58 bytes). */
typedef struct {
    u8 unk0;
    u8 id;                          /* the number Map_FindLabel looks for */
    u8 unk2[6];
    s8 label[0x50];                 /* stored inverted */
} MapLabel;

#define MAP_LABEL_COUNT 127

extern u8 *D_00306648[];        /* the scenario's map file (game_phases_f1.c), or 0 before it is loaded */
extern s8 D_0068C850[];         /* the last map label decoded */

u32 strlen(const char *s);
#ifdef VERSION_F2
void free_image_buffer(void);
#endif
void clr_set_work(void);
void clear_frame_callbacks(void);
void clr_shell_work(void);
void go_to_front_end(void);

/* Clears the work of the sets, effects, shells and items (File 2 also frees its image buffer).
   Both games. */
// src: MH1 0x00154EE0
void clr_move_work(void) {
#ifdef VERSION_F2
    free_image_buffer();
#endif
    clr_set_work();
    clear_frame_callbacks();
    clr_shell_work();
    go_to_front_end();
}

/* Copies a label the game stores with every byte inverted into dst as readable text.
   Both games. */
void Text_DecodeInverted(s8 *src, s8 *dst) {
    s32 n = strlen((char *)src);
    s32 i;

    for (i = 0; i < n; i++) {
        if (*src == 0) {
            break;
        }
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
}

/* Finds the map file's record with the given number among its 127 records and returns its label as readable
   text. Returns 0 when the map file is not loaded or no record has that number.
   Both games. */
s8 *Map_FindLabel(u16 id) {
    s32 i;
    MapLabel *r;

    i = 0;
    if (D_00306648[0] == 0) {
        return 0;
    }
    r = (MapLabel *)(D_00306648[0] + ((MapFileHead *)D_00306648[0])->labels);
    id &= 0xFF;
    while (r->id != id) {
        i++;
        r++;
        if (i >= MAP_LABEL_COUNT) {
            return 0;
        }
    }
    Text_DecodeInverted(r->label, D_0068C850);
    return D_0068C850;
}
