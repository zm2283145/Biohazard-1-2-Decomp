// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > init_files_background_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* What is behind File 2's file screen. */

#include "common.h"
#include "init_files_background_f2.h"

/* Sets up the moving background of the file screen in the memory at `img`: its colours, the lists that load its
   pictures, and 32 sparks that drift. Returns where the free memory starts.
   File 2 only. */
u8 *init_files_background(s32 unused, u8 *img, s32 count, s32 tbp) {
    s32 vtbp;
    s32 vtbp4;
    u8 *vsrc;
    u8 *p;
    u8 *q;
    u32 *c;
    FilesBackgroundWork *bg = gFilesBackground;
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
    bg->src = D_0076A6E4[0];
    bg->clut = (u32 *)img;
    c = bg->clut;
    memset(c, 0, 4);
    src = D_00740490;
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
    vsrc = D_007405A0;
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
        e = D_006FF7C0;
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
        bg->vel[i].x = 0.5f * flSin(D_00239D30 * (f32)(random_number(1) & 0xFFFF) / 65536.0f);
        bg->vel[i].y = 0.5f * flCos(D_00239D30 * (f32)(random_number(1) & 0xFFFF) / 65536.0f);
        x = (s32)(16.0f * flSin(D_00239D30 * (f32)(random_number(1) & 0xFFFF) / 65536.0f)) + 4;
        bg->ofs[i].x = x;
        x = (s32)(16.0f * flCos(D_00239D30 * (f32)(random_number(1) & 0xFFFF) / 65536.0f)) - 8;
        bg->ofs[i].y = x;
        x = 0x21E;
        bg->pos[i].x = (f32)x + bg->ofs[i].x;
        bg->pos[i].y = 368.0f + bg->ofs[i].y;
    }
    return (u8 *)(((u32)p + 0x3F) & ~0x3F);
}
