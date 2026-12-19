#ifndef NETWK_CNFWORK_H
#define NETWK_CNFWORK_H

#include "common.h"

/* File 2's work pointed to by gp 0x24B4E4: net_common_w (func_005C97B0 sets it), 0x194 bytes cleared by
   start_net_screens. Likely the network settings screen's: it copies the settings file in and out. */
typedef struct {
    u8 mode;                    /* 0x000 */
    u8 step;                    /* 0x001 */
    u8 unk2;                    /* 0x002: a countdown (func_005CA860), or func_005CA2A0's sub-step */
    u8 unk3;
    s16 unk4;                   /* 0x004: a countdown, or InetSys's status byte while connecting */
    s16 unk6;                   /* 0x006: a countdown */
    s16 unk8;                   /* 0x008 */
    s16 unkA;                   /* 0x00A */
    u8 unkC;                    /* 0x00C */
    u8 unkD;                    /* 0x00D */
    u8 unkE;                    /* 0x00E: bit 1 stops func_005C99A0's call */
    u8 unkF;
    u8 unk10;                   /* 0x010: passed to set_yn_font */
    u8 unk11;                   /* 0x011 */
    u8 unk12;                   /* 0x012 */
    u8 unk13[2];
    u8 unk15;                   /* 0x015 */
    u8 unk16[0x28 - 0x16];
    u8 unk28;                   /* 0x028 */
    u8 unk29[0x79 - 0x29];
    u8 unk79;                   /* 0x079 */
    u8 unk7A[0x88 - 0x7A];
    char unk88[0x80];           /* 0x088: a name, D_005FCFC0 when empty (func_005C9FE0) */
    s32 unk108;                 /* 0x108: func_005C97B0's step */
    u8 unk10C[4];
    s32 tex;                    /* 0x110: the background's texture */
    u8 unk114[0x150 - 0x114];
    s32 tex2[2];                /* 0x150: the textures of the last two pictures */
    s32 unk158;                 /* 0x158 */
    u8 unk15C[4];
    u8 unk160;                  /* 0x160: 0x160 to 0x167 cleared by func_005CAC90 */
    u8 unk161;
    u8 unk162;
    u8 unk163;
    s32 unk164;
    s32 unk168;                 /* 0x168: func_005CAC90's argument */
    u8 unk16C[4];
    u8 *unk170;                 /* 0x170: the settings file being written */
    u8 *unk174;                 /* 0x174: the settings file being read */
    u8 *unk178;                 /* 0x178 */
    s32 unk17C;                 /* 0x17C: load_network_card_icon_asset's result */
    s32 unk180;                 /* 0x180 */
    u8 unk184[0x18C - 0x184];
    f32 scroll0;                /* 0x18C: the background's two offsets, below 512 */
    f32 scroll1;                /* 0x190 */
} NetCnfWork;

extern NetCnfWork *gNetCnfWork;
extern NetCnfWork net_common_w;

#endif
