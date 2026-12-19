/* BOTH GAMES | online > lobby > network settings > saved_settings_block.c */
/* NETWK.BIN: checks the saved network settings block and unpacks it into the game's settings.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/image_decode.c. */
#include "capcom/common_9.h"
#include "capcom/html.h"
#include "capcom/texture.h"
#include "capcom/heap.h"

extern s32 gOptionsWorkMemory[];
void apply_saved_options(void);
extern u8 gSavedOptions[];
extern u8 gAutosaveOn[];
extern u8 gHasSuspendedGame[];
extern u8 gSystemSave[];
extern u8 gSuspendedGame[];
extern u8 gBootInfo[];
extern u8 gUpdatePatch[];
extern u8 gUpdatePatchInfo[];

/* Returns -1 when one of the 16 option bytes from 0xC7D of the saved network settings is not 0, 1 or 2, else 0.
   Both games. */
s32 check_option_flags(s8 *p) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (p[i + 0xC7D] < 0 || p[i + 0xC7D] > 2) {
            return -1;
        }
    }
    return 0;
}

/* Undoes the scrambling of a saved data block in place; returns -1 for a wrong mark and -2 for a wrong sum.
   File 1 only. */
s32 NetSettings_Unscramble(u16 *block) {
    u16 key;
    s32 i;
    u16 expected;
    u16 sum;

    if (block[0] != 0x6756) {
        return -1;
    }
    key = block[1];
    sum = 0;
    expected = block[2];
    block += 4;
    for (i = 0; i < 0x1FE5C; i++) {
        *block ^= key;
        sum += *block;
        block++;
        if (key == 0) {
            key = 1;
        }
        key = key * 0xB0 % 0xFF53;
    }
    if (expected != sum) {
        return -2;
    }
    return 0;
}

/* Unscrambles the save data loaded into the work memory and copies its parts into the game's settings and caches; -1
   when the block is bad.
   File 1 only. */
s32 NetSettings_Unpack(void) {
    u8 *block = (u8 *)(gOptionsWorkMemory[0] + 0x31F000);
    u8 *header = block + 8;
    u8 *data = block + 0x108;

    if (NetSettings_Unscramble((u16 *)block) < 0) {
        return -1;
    }
    memcpy(gSavedOptions, header + 8, 0x10);
    apply_saved_options();
    gAutosaveOn[0] = ((s8 *)header)[0x18];
    gHasSuspendedGame[0] = ((s8 *)header)[0x19];
    memcpy(gSystemSave, data, 0x4234);
    if (gHasSuspendedGame[0] != 0) {
        memcpy(gSuspendedGame, data + 0x10000, 0x7000);
        memcpy(gBootInfo, data + 0x17000, 0x30);
    } else {
        memset(gSuspendedGame, 0, 0x7000);
        memset(gBootInfo, 0, 0x30);
    }
    memcpy(gUpdatePatch, data + 0x2FBC0, 0x8000);
    memcpy(gUpdatePatchInfo, data + 0x37BC0, 0x40);
    return 0;
}
