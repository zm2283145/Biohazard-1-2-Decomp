// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* PAL FILE 1 ONLY | regional > menus > files_background_pal.c */
/* What is behind the file screen on SLES_515.89.

   The PAL disc of File 1 was built from later code than the Japanese one. Its file screen takes its pictures from
   the screen data that one loader reads (start_screen_data_load), as File 2 does, so the function below is File 2's
   (src/menus/inventory_map_and_files/init_files_background_f2.c) and not the Japanese File 1's
   (init_files_background of src/menus/inventory_map_and_files/files_and_map.c). */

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
} FilesSparkXY;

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
    FilesSparkXY vel[32];   /* 0x12C */
    FilesSparkXY step[32];  /* 0x22C */
    FilesSparkXY pos[32];   /* 0x32C */
    s32 unk42C[32];
    s32 unk4AC[32];
    struct {
        s8 x;
        s8 y;
    } ofs[32];          /* 0x52C */
    u8 unk56C[32];
} FilesBackgroundWork;

extern FilesBackgroundWork *gFilesBackground;
extern u8 *gScreenDataEntries[];            /* what the screen data loader read: [1] is the file screen's pictures */
extern u32 gFilesBackgroundColors[];        /* 3 palettes of 16 colours, then 10 of 2 */
extern u8 gFilesBackgroundAlphas[];         /* 3 palettes of 16 alphas */
extern FilesPicturePart gFilesBackgroundParts[];
extern f32 gFilesSparkTurn;                 /* a full turn, in radians */

void *memset(void *, s32, u32);
u8 *append_palette_uploads();
u32 *append_gs_image_upload_dma_packet();
void set_files_background_draw_list(void);
u16 random_number();
f32 flSin(f32);
f32 flCos(f32);

/* Sets up the moving background of the file screen in the memory at `img`: its colours, the lists that load its
   pictures, and 32 sparks that drift. Returns where the free memory starts.
   PAL File 1 only (File 2 has the same function). */
u8 *init_files_background(s32 unused, u8 *img, s32 count, s32 tbp) {
    s32 vtbp;
    u8 *vsrc;
    u8 *p;
    u8 *q;
    u32 *c;
    FilesBackgroundWork *bg = gFilesBackground;
    s32 vtbp4;      /* match: declared after bg, where File 2 has it first */
    FilesPicturePart *e;
    s32 i;
    u32 x;
    s32 bw;
    s32 ofs;
    s32 w;
    u32 *src;
    s32 h;
    s32 at;

    if (bg == NULL) {
        return img;
    }
    bg->nclut = 16;
    bg->count = count;
    bg->src = gScreenDataEntries[1];
    bg->clut = (u32 *)img;
    c = bg->clut;
    memset(c, 0, 4);
    src = gFilesBackgroundColors;
    for (vtbp = 0; vtbp <= 2; vtbp++) {
        for (i = 0; i < 16; i++) {
            *c++ = *src++;
        }
    }
    for (; vtbp <= 12; vtbp++) {
        *c++ = src[0];
        for (i = 1; i < 16; i++) {
            *c++ = src[1];
        }
        src += 2;
    }
    vsrc = gFilesBackgroundAlphas;
    for (; vtbp <= 13; vtbp++) {
        for (i = 0; i < 16; i++) {
            *c++ = (*vsrc++ << 24) | 0xFFFFFF;
        }
    }
    for (; vtbp <= 15; vtbp++) {
        for (i = 0; i < 16; i++) {
            *c++ = *vsrc++ << 24;
        }
    }
    bg->tbp = tbp;
    bg->tbp2 = tbp + 0x140;
    p = (u8 *)c;
    for (i = 0; i < 2; i++) {
        q = p;
        bg->pkt[i] = p;
        p += 0x8000;
        q = append_palette_uploads(bg, q);
        vtbp4 = bg->tbp;
        vsrc = bg->src;
        e = gFilesBackgroundParts;
        while (e->w != 0) {
            w = ((s32 *)e)[1];
            ofs = e->ofs;
            h = e->h;
            at = e->tbp;
            e++;
            if ((bw = w / 64) == 0) {
                bw = 1;
            }
            q = (u8 *)append_gs_image_upload_dma_packet((u32 *)q, vsrc + ofs, vtbp4 + at, bw, 0x14, 0, 0, w, h);
        }
        bg->pktEnd[i] = q;
    }
    set_files_background_draw_list();
    bg->uvSlot = 0;
    bg->cursor = bg->pktEnd[0];
    bg->used = (p - bg->src + 0x612) & ~0x3F;
    bg->scroll[0] = 0x7F0;
    bg->scroll[1] = 0x3F0;
    bg->scroll[2] = 0x9D0;
    bg->scroll[3] = 0x5A0;
    bg->scroll[4] = 0x1F0;
    bg->scroll[5] = -0x40;
    for (i = 0; i < 32; i++) {
        bg->ang[i] = (u16)((random_number(1) & 0xFFFF) % 16 << 12);
        bg->unk42C[i] = 0;
        bg->unk4AC[i] = 0;
        bg->step[i].x = 0;
        bg->step[i].y = 0;
        bg->unk56C[i] = (random_number(1) & 0xFFFF) % 2;
        bg->vel[i].x = 0.5f * flSin(gFilesSparkTurn * (f32)(random_number(1) & 0xFFFF) / 65536.0f);
        bg->vel[i].y = 0.5f * flCos(gFilesSparkTurn * (f32)(random_number(1) & 0xFFFF) / 65536.0f);
        x = (s32)(16.0f * flSin(gFilesSparkTurn * (f32)(random_number(1) & 0xFFFF) / 65536.0f)) + 4;
        bg->ofs[i].x = x;
        x = (s32)(16.0f * flCos(gFilesSparkTurn * (f32)(random_number(1) & 0xFFFF) / 65536.0f)) - 8;
        bg->ofs[i].y = x;
        x = 0x21E;
        bg->pos[i].x = (f32)x + bg->ofs[i].x;
        bg->pos[i].y = 368.0f + bg->ofs[i].y;
    }
    return (u8 *)(((u32)p + 0x3F) & ~0x3F);
}
