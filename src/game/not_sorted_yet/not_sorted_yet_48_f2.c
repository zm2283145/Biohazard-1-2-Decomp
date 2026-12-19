// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_48_f2.c */
/* File 2 version of the work area reset (online/lobby/menus/obj_pools.c has File 1's): File 2's area is 0x810 bytes bigger from 0x4730 on. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"

/* A 0x40-byte record copied as a block. */
typedef struct {
    s32 w[16];
} Blk40;

/* The room work area (D_00470090): model slot bindings, style overrides, the 0x80 model records and the 16 interaction
   records. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[0x1C - 3];
    u8 unk1C;
    u8 unk1D[0x880 - 0x1D];
    s32 unk880;
    s32 unk884;
    s32 unk888;
    u8 unk88C[0x894 - 0x88C];
    s32 unk894;
    u8 unk898[0x920 - 0x898];
    s32 unk920[0x80];
    Blk40 unkB20[0x80];
    u8 unk2B20[0x2C70 - 0x2B20];
    s32 unk2C70[4];
    s32 unk2C80[0x80];
    u8 unk2E80[0x4F40 - 0x2E80];
    u8 unk4F40[0x10][0x60];
    Blk40 unk5540[0x80];
    u8 unk7540[5];
    u8 unk7545[8];
    u8 unk754D[3];
} RoomWork;

extern RoomWork D_00470090;
extern s32 D_0048BE14[4];
extern s16 D_0048AEAA[];
void *memset(void *p, s32 c, u32 n);
void reset_camera_notification_duration(void);

/* Clears the room work area: the model slot bindings, the style overrides, the model records and the 16 interaction
   records.
   File 2 only. */
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void) {
    RoomWork *work;
    s32 i;

    D_00470090.unk1C = 0;
    D_00470090.unk0 = 1;
    D_00470090.unk1 = 1;
    work = &D_00470090;
    D_00470090.unk2 = 4;
    for (i = 0; i < 8; i++) {
        work->unk7545[i] = 0;
    }
    work->unk894 = -1;
    work->unk888 = 0;
    work->unk884 = 0;
    work->unk880 = 0;
    for (i = 0; i < 4; i++) {
        work->unk2C70[i] = 0;
    }
    for (i = 0; i < 128; i++) {
        work->unk2C80[i] = 0;
        work->unkB20[i] = work->unk5540[i];
        work->unk920[i] = -1;
    }
    for (i = 0; i < 16; i++) {
        memset(D_00470090.unk4F40[i], 0, 0x60);
    }
    D_0048BE14[0] = 0;
    D_0048BE14[1] = 0;
    D_0048BE14[2] = 0;
    D_0048BE14[3] = 0;
    D_0048AEAA[0] = 0;
    gGame.unk3A = 0;
    reset_camera_notification_duration();
}
