// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > not sorted yet > not_sorted_yet_21.c */
/* GAME.BIN: the room script (r%03d.evb): its header is 0x20 offsets, made pointers when it is
   loaded; entries 0x10-0x17 are tables of offsets ending with 0. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "script.h"
#include "game.h"
#include "gamedecl.h"

/* Every room's ... set from the difficulty's table. */
typedef struct {
    u8 unk0[8];
    u16 unk8;
    u8 unkA[0x20 - 0xA];
} DiffEntry;

typedef struct {
    u8 unk0[CHR(0x2F00)];
    u16 unk2F00[0x80][0x18];
} RoomTbl;
extern DiffEntry D_006E36D0[];
extern RoomTbl D_00470090;
extern s32 D_004709B0[];        /* the script's variables */
extern s32 D_00472D00[];        /* bit flags */
extern s32 D_00472D10[];        /* a value per flag */

void initialize_128_room_shared_counter_rows(void);

/* Fills every room's 0x18 entries from the difficulty's table.
   File 1 only. */
void initialize_128_room_shared_counter_rows(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 128; i++) {
        for (j = 23; j >= 0; j--) {
            D_00470090.unk2F00[i][j] = D_006E36D0[gGameDifficulty[0]].unk8;
        }
    }
}

/* Sets the script variable that entry i of the script's variable map (its header word 0x8004)
   names.
   File 1 only. */
void set_remapped_model_slot_style_word(u8 i, s32 v) {
    D_004709B0[(*(u8 **)(gOptions.script + 0x8004))[i]] = v;
}

/* Clears flag n and its value.
   Both games. */
void unbind_model_slot_and_clear_external_pose_pointer(u8 n) {
    D_00472D00[n >> 5] &= ~(1 << (n & 0x1F));
    D_00472D10[n] = 0;
}
