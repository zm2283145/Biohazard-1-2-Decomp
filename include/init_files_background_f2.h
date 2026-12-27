#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > init_files_background_f2.h */
#ifndef INIT_FILES_BACKGROUND_F2_H
#define INIT_FILES_BACKGROUND_F2_H

#include "common.h"

/* A picture of the background. */
typedef struct {
    s32 ofs;            /* 0x00 */
    s32 w;              /* 0x04 */
    s32 h;              /* 0x08 */
    s32 tbp;            /* 0x0C */
} FilesPicturePart;

typedef struct {
    f32 x;
    f32 y;
} P2;

/* The background and its sparks. */
typedef struct {
    u8 unk0[0x14];
    s32 nclut;          /* 0x014: how many palettes */
    u8 *src;            /* 0x018: the pictures */
    u32 *clut;          /* 0x01C: the palettes */
    u8 *pkt[2];         /* 0x020: the two lists that load the pictures */
    u8 *pktEnd[2];      /* 0x028: and where they end */
    s32 uvSlot;         /* 0x030 */
    u8 *cursor;         /* 0x034: the next free place in the list */
    s32 tbp;            /* 0x038 */
    s32 tbp2;           /* 0x03C */
    s32 used;           /* 0x040: the memory it takes */
    s32 count;          /* 0x044 */
    u8 unk48[0x20];
    s32 scroll[6];      /* 0x068 */
    u8 unk80[0x2C];
    s32 ang[32];        /* 0x0AC: of each spark: which way it drifts */
    P2 vel[32];         /* 0x12C */
    P2 step[32];        /* 0x22C */
    P2 pos[32];         /* 0x32C */
    s32 unk42C[32];
    s32 unk4AC[32];
    struct {
        s8 x;
        s8 y;
    } ofs[32];          /* 0x52C */
    u8 unk56C[32];
} FilesBackgroundWork;

extern FilesBackgroundWork *gFilesBackground;
extern u8 *D_0076A6E4[];
extern u32 D_00740490[];
extern u8 D_007405A0[];
extern FilesPicturePart D_006FF7C0[];
extern f32 D_00239D30;

void *memset(void *, s32, u32);
u8 *append_palette_uploads();
u32 *append_gs_image_upload_dma_packet();
void set_files_background_draw_list(void);
u16 random_number();
f32 flSin(f32);
f32 flCos(f32);

u8 *init_files_background(s32 unused, u8 *img, s32 count, s32 tbp);

#endif
#endif
