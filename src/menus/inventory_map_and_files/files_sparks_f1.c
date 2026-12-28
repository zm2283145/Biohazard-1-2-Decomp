// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | menus > inventory map and files > files_sparks_f1.c */
/* File 1's item-message and files-screen background sprite builders, tab strip, inventory backdrop sprites, and
   drifting background sparks. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "uiscreen.h"
#include "item_msg_bg.h"

typedef struct SparkVec {
    f32 x;
    f32 y;
} SparkVec;

typedef struct FileBgPart {
    s32 ofs;
    s32 w;
    s32 h;
    s32 tbp;
} FileBgPart;

typedef struct {
    u8 pad0[0x1E];
    u8 blend;
    u8 mode;
} FileBgPrev;

typedef struct {
    u8 unk0[0x14];
    u32 nclut;
    u8 *src;
    u32 *clut;
    u8 *pkt[2];
    u8 *pktEnd[2];
    s32 uvSlot;             /* 0x30 */
    u64 *cursor;            /* 0x34 */
    s32 tbp;                /* 0x38 */
    s32 cbp;                /* 0x3C */
    s32 used;               /* 0x40 */
    s32 unk44;              /* 0x44 */
    u8 unk48[0x58 - 0x48];
    s64 *slots[4];          /* 0x58 */
    s32 unk68[4];           /* 0x68 */
    s32 scrollU;            /* 0x78 */
    s32 scrollX;            /* 0x7C */
    u8 unk80[4];
    s32 frame;              /* 0x84 */
    FileBgPrev prev;        /* 0x88..0xA7 */
    u8 unkA8[0xAC - 0xA8];
    u32 ang[32];            /* 0xAC */
    SparkVec vel[32];       /* 0x12C */
    s32 unk22C[32][2];      /* 0x22C */
    SparkVec pos[32];       /* 0x32C */
    s32 unk42C[32];         /* 0x42C */
    s32 unk4AC[32];         /* 0x4AC */
    s8 ofs[32][2];          /* 0x52C */
    s8 unk56C[32];          /* 0x56C */
    s32 tintSteps;          /* 0x58C */
    s32 virusLevel;         /* 0x590 */
} FileBgWork;

typedef struct {
    u32 flags;
    u8 pad4[0x12 - 4];
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u8 pad18[sizeof(DrawObjFull) - 0x18];
} SparkGatePlayer;

extern FileBgWork *gFilesBackground;
extern FileBgPart D_006FF7C0[];
extern s32 D_00281DB4[];
extern s32 D_00281DBC[];
extern s32 D_00281DC0[];
extern s32 D_006FFAA4[9];
extern s32 D_006FFAC8[9];
extern s16 D_0023B208[3];
extern u8 D_00723F9E[];
extern u8 D_0048C00E[];
extern u8 gGamePlayerNo[];
extern SparkGatePlayer D_00477974[];
extern f32 D_00239D30;
extern u8 D_00720BCD[];
extern FileBgSprite D_006FFAEC;
extern s16 D_006FEBB0[][2];
extern s16 D_006FF150[][2];
extern s16 D_0023B210[4];
extern s16 D_0023B218;
extern s16 D_0023B21A;
extern u8 D_00720B80[];
extern u8 D_00720B81[];
extern u8 D_00720B82[];
extern u8 D_00720B8C[];
extern u8 D_00720B92[];
extern u8 D_00720B98[];
extern u8 D_00720BA0[];
extern u8 D_00720BA1[];
extern u8 D_00720BA2[];
extern u8 D_00720BA3[];
extern DrawObjFull gPlayers[];
extern u8 *D_006FE520[];
extern s16 D_006FED50[][2];

f32 flSin(f32 x);
f32 flCos(f32 x);
s32 random_number(s32 n);

s32 D_006FF840[4] = {
    0x19003000, 0x19003030, 0x19001030, 0x19000030,
};

s32 D_006FF850[4] = {
    0x19008000, 0x19008080, 0x19004080, 0x19000080,
};

FileBgSprite D_006FF8F0[7] = {
    { 0, 270, 640, 64, 0, 0, 16, 16, -256, -2130706433, 0, 7, 0, 0, 0, 0, 0, 0, NULL },
    { 116, 270, 408, 64, 0, 0, 256, 64, -256, -2130706433, 5, 14, 0, 0, 0, 0, 1, 0, NULL },
    { 116, 270, 48, 64, 0, 0, 32, 32, -256, 0x20FFFFFF, 6, 15, 0, 0, 0, 0, 5, 1, NULL },
    { 116, 280, 480, 44, 0, 0, 16, 16, -256, -2130706433, 0, 7, 0, 0, 0, 0, 0, 0, NULL },
    { 116, 270, 64, 64, 0, 0, 64, 64, -256, -2130706433, 4, 1, 0, 0, 0, 0, 3, 0, NULL },
    { 180, 285, 280, 39, 0, 0, 64, 64, -256, -2130706433, 0, 11, 0, 0, 0, 0, 3, 0, NULL },
    { 460, 270, 64, 64, 0, 0, 64, 64, -256, -2130706433, 4, 1, 1, 0, 0, 0, 3, 0, NULL },
};

FileBgSprite D_006FF9F0[4] = {
    { 7, 7, 98, 98, 0, 0, 16, 16, -256, -2130706433, 0, 11, 0, 0, 0, 0, 3, 0, NULL },
    { 560, 208, 48, 48, 0, 0, 16, 16, -256, 422576128, 0, 11, 0, 0, 0, 0, 3, 0, NULL },
    { 116, 270, 48, 48, 0, 0, 32, 32, -256, -16760704, 6, 13, 0, 0, 0, 0, 3, 0, NULL },
    { 7, 7, 98, 16, 0, 0, 16, 16, -256, 427819008, 0, 11, 0, 0, 0, 0, 3, 0, NULL },
};

s32 D_006FFA80[36] = {
    0x70007, 0x100062, 0, 0x200020, -256, -16760704, 3334, 0x30000, 0, 0x70007, 0x100045, 0, 0x100010, -256,
    0x19300000, 2816, 0x30000, 0, 0x70007, 0x100045, 0, 0x200020, -256, -16760704, 3334, 0x30000, 0, 0x1440028,
    0x580058, 0, 0x100010, -256, -2130706433, 1792, 0, 0,
};

FileBgSprite D_006FFB10 = {
    42, 326, 84, 84, 0, 0, 64, 64, -256, 0x19300000, 2, 8, 0, 0, 0, 0, 3, 0, NULL,
};

FileBgSprite D_006FFB70[4] = {
    { 512, 324, 88, 88, 0, 0, 16, 16, -256, -2130706433, 0, 7, 0, 0, 0, 0, 0, 0, NULL },
    { 514, 326, 84, 84, 0, 0, 64, 64, -256, 0x19B0A199, 2, 8, 0, 0, 0, 0, 3, 0, NULL },
    { 524, 336, 10, 10, 0, 0, 32, 32, -256, -2130706433, 3, 2, 0, 0, 0, 0, 3, 1, NULL },
    { 512, 324, 88, 88, 0, 0, 16, 16, -256, -2130706433, 0, 7, 0, 0, 0, 0, 0, 0, NULL },
};

s32 D_006FFC10[8] = {
    0x19400000, 0x19426341, 0x19315D73, 0x19170470, 0x1630162, 0x1670164, 0x56F056A, 0x5690568,
};

/* Sets the alpha blend for the item message: mode selects the clamp/test setup, blend (0 to 5) the ALPHA register
   value.
   File 1 only. */
static u64 *append_sprite_blend_state(u64 *p, u32 blend, s32 mode) {
    switch (mode) {
    case 0:
        ((u32 *)p)[0] = 0x10000004;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000004;
        p[2] = 3 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3000F;
        p[5] = 0x47;
        p += 6;
        break;
    case 1:
        ((u32 *)p)[0] = 0x10000002;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000002;
        p[2] = 1 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p += 4;
        break;
    case 2:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        p[2] = 2 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3400F;
        p[5] = 0x47;
        p += 6;
        break;
    case 3:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        p[2] = 2 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3000F;
        p[5] = 0x47;
        p += 6;
        break;
    }
    switch (blend) {
    case 0:
        p[0] = 0xA1 | ((u64)0x80 << 32);
        p++;
        break;
    case 1:
        p[0] = 0x68 | ((u64)0x80 << 32);
        p++;
        break;
    case 2:
        p[0] = 0x58;
        p++;
        break;
    case 3:
        p[0] = 0x44;
        p++;
        break;
    case 4:
        p[0] = 0x54;
        p++;
        break;
    case 5:
        p[0] = 0x54;
        p++;
        break;
    }
    p[0] = 0x42;
    p++;
    if (mode == 0) {
        p[0] = 0;
        p[1] = 8;
        p += 2;
    }
    return p;
}

/* Writes the TEX0 and TEX1 registers for a picture of width w and height h at texture base tbp, with its
   palette at cbp, optionally preceded by a texture flush; the log2 sizes are worked out from w and h.
   File 1 only. */
static u64 *append_sprite_texture_setup(u64 *p, s32 tbp, s32 cbp, s32 w, s32 h, s32 flush, s32 filter) {
    s32 tw;
    s32 th;
    s32 tbw;

    th = 0;
    tw = 0;
    if (w > 0x200) {
        tw = 10;
    } else {
        s32 t = w;
        for (;;) {
            t = t >> 1;
            if (t <= 1) {
                break;
            }
            tw++;
        }
        tw++;
    }
    for (;;) {
        h = h >> 1;
        if (h <= 1) {
            break;
        }
        th++;
    }
    if (flush == 1) {
        p[0] = 3 | ((u64)0x10000000 << 32);
        p[1] = 0xE;
        p[2] = 0;
        p[3] = 0x3F;
        p += 4;
    } else {
        p[0] = 2 | ((u64)0x10000000 << 32);
        p[1] = 0xE;
        p += 2;
    }
    tbw = w / 64;
    p[0] = ((u64)cbp << 37) | (((u64)(th + 1) << 30) | (((u64)tw << 26) | (((u64)tbp | ((u64)tbw << 14)) | 0x1400000)) | ((u64)4 << 32)) | ((u64)0x20000000 << 32);
    p[1] = 6;
    p[2] = ((u64)filter << 5) | ((u64)filter << 6);
    p[3] = 0x14;
    return p + 4;
}

/* Writes the drawing packet of an item message sprite from its geometry and returns the end of the packet.
   File 1 only. */
static u64 *append_sprite_geometry(u64 *p, s32 *s, void **uv) {
    p[0] = 0x8001 | ((u64)0x64000000 << 32);
    p[1] = 0x535310;
    p[2] = 0x156;
    p[3] = (u32)s[9];
    if (uv != NULL) {
        *uv = p + 4;
    }
    p[4] = (s64)(s[4] + 8) | ((s64)(s[5] + 8) << 16);
    p[5] = ((u64)(u32)s[8] << 32) | (s[0] | ((s64)s[1] << 16));
    p[6] = (s64)(s[6] + 8) | ((s64)(s[7] + 8) << 16);
    p[7] = ((u64)(u32)s[8] << 32) | (s[2] | ((s64)s[3] << 16));
    return p + 8;
}

/* write_dma_tag: write DMA copy tag.
   Fills in a DMA header for n quadwords: a cnt tag and a DIRECT command.
   File 1 only. */
static void write_dma_tag(u32 *p, u32 n) {
    p[0] = n | 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = n | 0x51000000;
}

/* Appends one sprite of the files background to its draw packet: the alpha mode, the texture setup and the textured
   quad, scaled to the screen width.
   File 1 only. */
static void append_background_sprite(FileBgSprite *spr) {
    FileBgWork *bg;
    FileBgPart *part;
    FileBgPrev *prev;
    u64 *body;
    u64 *tag;
    u64 *end;
    s32 tbp;
    s32 cbp;
    s32 w;
    s32 h;
    u64 *p;
    s32 mode;
    s32 box[10];
    f32 scale;
    s32 offX;
    s32 offY;
    void **uv;

    bg = gFilesBackground;
    p = bg->cursor;
    part = &D_006FF7C0[spr->part];
    prev = &bg->prev;
    tbp = bg->tbp + (s32)part->tbp; /* match: explicit cast loads part->tbp before bg->tbp */
    w = part->w;
    h = part->h;
    cbp = bg->cbp + spr->clut;
    if (bg->frame == 0) {
        prev->blend = spr->blend;
        prev->mode = 0;
        body = (tag = append_sprite_blend_state(p, spr->blend, 0)) + 2;
        end = append_sprite_texture_setup(body, tbp, cbp, w, h, spr->flush, 0);
    } else {
        if (prev->mode == spr->mode) {
            mode = 1;
        } else if (spr->mode == 0) {
            mode = 3;
        } else {
            mode = 2;
        }
        prev->blend = spr->blend;
        prev->mode = spr->mode;
        body = (tag = append_sprite_blend_state(p, spr->blend, mode)) + 2;
        end = append_sprite_texture_setup(body, tbp, cbp, w, h, spr->flush, 1);
    }
    scale = (f32)D_00281DBC[0] / 640.0f;
    offX = (0x1000 - D_00281DBC[0]) / 2;
    offY = (0x1000 - D_00281DC0[0]) / 2;
    box[0] = offX * 16 + (s32)(16.0f * ((f32)spr->x * scale));
    box[1] = (offY + spr->y) * 16;
    box[2] = box[0] + (s32)(16.0f * ((f32)spr->w * scale));
    box[3] = box[1] + spr->h * 16;
    box[4] = spr->u * 16;
    box[5] = spr->v * 16;
    box[6] = box[4] + (spr->tw - 1) * 16;
    box[7] = box[5] + spr->th * 16;
    box[8] = spr->color;
    box[9] = spr->depth;
    if (spr->flipU != 0) {
        s32 t = box[4];
        box[4] = box[6];
        box[6] = t;
    }
    uv = spr->uvSlots;
    if (uv != NULL) {
        uv += bg->uvSlot;
    }
    end = append_sprite_geometry(end, box, uv);
    write_dma_tag((u32 *)tag, (u32)((u8 *)end - (u8 *)body) >> 4);
    bg->cursor = end;
    bg->frame++;
}

/* Writes the scrolling texture coordinates of the item message background.
   File 1 only. */
static void write_background_scroll_uv(FileBgWork *t, s64 *out) {
    s32 u;
    s32 u2;
    s32 a;
    s32 b;

    u = t->scrollU;
    a = 0;
    b = 0x200;
    u2 = u + 0x200;
    if (D_00281DB4[0] == 0) {
        a >>= 1;
        b >>= 1;
    }
    out[0] = (s64)u | ((s64)a << 16);
    out[2] = (s64)u2 | ((s64)b << 16);
}

/* Draws the item message window's three column backgrounds, then the chosen column's highlight, and updates the
   background's scrolling picture.
   File 1 only. */
void draw_screen_tab_strip(void) {
    FileBgSprite spr;
    s32 i;
    FileBgWork *bg = gFilesBackground;

    spr = *(FileBgSprite *)D_006FFAA4;
    for (i = 0; i < 3; i++) {
        spr.x = D_0023B208[i] + 7;
        spr.y = 0x1C;
        append_background_sprite(&spr);
    }
    spr = *(FileBgSprite *)D_006FFAC8;
    spr.uvSlots = (void **)&bg->slots[0];
    spr.x = D_0023B208[D_00723F9E[0]] + 7;
    spr.y = 0x1C;
    append_background_sprite(&spr);
    write_background_scroll_uv(bg, bg->slots[bg->uvSlot]);
}

/* Queues the inventory screen's background sprites: the ECG scrolling strip tinted for the local player's health
   level, the four player pocket backdrops, the selected slot cursor, any open action menu strip, and the frame.
   File 1 only. */
void func_006AA210(s32 onlySpark) {
    FileBgSprite spr;
    FileBgSprite *t = D_006FF8F0;
    s32 slot;
    s32 i;
    FileBgWork *bg;
    s32 level;
    s32 k;
    s16 *py;
    s16 *ph;
    s32 player;
    s16 cx;
    s16 cy;
    s16 *colx;
    u8 *list;
    void ***puv;
    s32 rx;
    s32 ry;

    bg = gFilesBackground;
    level = D_00720BCD[gGamePlayerNo[0]];
    if (level > 3) {
        return;
    }
    bg->scrollX += 24;
    if (bg->scrollX >= 640) {
        bg->scrollX = -48;
    }
    for (i = 0; i < 7; i++, t++) {
        spr = *t;
        if (i == 1) {
            spr.v = (s16)level << 6;
        }
        if (i == 2) {
            u32 *clut = bg->clut;
            clut += 0xF1;
            for (k = 1; k < 16; k++, clut++) {
                *clut = (*clut & 0xFF000000) | (D_006FF850[level] & 0x00FFFFFF);
            }
            spr.x = bg->scrollX;
        }
        if (i >= 4) {
            spr.depth = D_006FF840[level];
        }
        append_background_sprite(&spr);
    }

    slot = 0;
    spr = D_006FF9F0[0];
    py = &spr.y;
    spr.x += D_006FEBB0[0][0];
    *py += D_006FEBB0[0][1];
    if (D_00720B81[0] == 1) {
        spr.depth = 0x19003000;
    } else {
        spr.depth = 0x19300000;
    }
    append_background_sprite(&spr);
    slot++;
    ph = &spr.h;

    while (slot < 4) {
        player = D_0023BFBC->players[slot];
        if (player != 0xFF) {
            spr = D_006FF9F0[0];
            spr.x += D_006FEBB0[slot][0];
            *py += D_006FEBB0[slot][1];
            if (D_0023BFBC->unk3109[player] == 8) {
                if (D_00720B80[player + 0x55] == 1) {
                    *ph <<= 1;
                }
            }
            spr.depth = 0x19300000;
            append_background_sprite(&spr);
            if (player != gGamePlayerNo[0] && D_00720B80[player + 0x55] == 0 && gPlayers[player].character == 6) {
                *py += 0x62;
                spr.depth = 0x19003000;
                append_background_sprite(&spr);
            }
        }
        slot++;
    }

    if (D_00720B81[0] == 0) {
        append_background_sprite(&D_006FF9F0[1]);
    }

    for (slot = 0; slot < 4; slot++) {
        if (D_0023BFBC->players[slot] == D_0023BFBC->sel) {
            break;
        }
    }
    colx = &D_006FF150[slot][0];
    if (D_00720B98[0] == 1 && D_00720BA3[0] == 0) {
        goto special_slot;
    }
    if (D_00720BA3[0] != 0) {
        goto check_b92;
    }
    if (D_00720BA2[0] != 0) {
        if (D_0023BFBC->sel == gGamePlayerNo[0] && D_00720B8C[0] == 4) {
            goto special_slot;
        }
        if ((s32)D_00720B8C[0] % 2 != 0) {
            colx++;
        }
        cy = D_0023B210[D_00720B8C[0] / 2];
        cx = *colx;
        goto draw_cur;
    }
    if (D_00720BA3[0] == 0) {
        goto skip_cursor;
    }
check_b92:
    if (D_00720B92[0] != 4) {
        if ((s32)D_00720B92[0] % 2 != 0) {
            colx++;
        }
        cy = D_0023B210[D_00720B92[0] / 2];
        cx = *colx;
    } else {
special_slot:
        cx = D_0023B218;
        cy = D_0023B21A;
    }
draw_cur:
    spr = D_006FF9F0[2];
    spr.uvSlots = (void **)&bg->slots[0];
    spr.x = cx;
    *py = cy;
    append_background_sprite(&spr);
    write_background_scroll_uv(bg, bg->slots[bg->uvSlot]);

skip_cursor:
    if (D_00720BA0[0] != 0) {
        list = D_006FE520[D_00720BA1[0]];
        if (list != NULL) {
            spr = D_006FF9F0[3];
            for (k = 0, puv = &spr.uvSlots; *list != 0xFF; list++, k++) {
                ry = D_006FED50[k][1] + 3;
                rx = D_006FED50[k][0] + 7;
                spr.x = rx;
                *py = ry;
                append_background_sprite(&spr);
                if (D_00720B82[0] == k) {
                    spr = *(FileBgSprite *)D_006FFA80;
                    *puv = (void **)&bg->slots[0];
                    spr.x = rx;
                    *py = ry;
                    append_background_sprite(&spr);
                    write_background_scroll_uv(bg, bg->slots[bg->uvSlot]);
                    spr = D_006FF9F0[3];
                }
            }
        }
    }

    append_background_sprite(&D_006FFAEC);
    append_background_sprite(&D_006FFB10);
}

/* Keeps spark i of the files background inside its box, x 522 to 580 and y 334 to 392: a spark that reaches an edge is
   put back on it and turns round on that axis.
   File 1 only. */
static void bounce_spark_in_box(s32 i) {
    FileBgWork *bg = gFilesBackground;

    if (bg->pos[i].x <= 522.0f) {
        bg->pos[i].x = 522.0f;
        bg->vel[i].x *= -1.0f;
    }
    if (bg->pos[i].y <= 334.0f) {
        bg->pos[i].y = 334.0f;
        bg->vel[i].y *= -1.0f;
    }
    if (!(bg->pos[i].x < 580.0f)) {
        bg->pos[i].x = 580.0f;
        bg->vel[i].x *= -1.0f;
    }
    if (!(bg->pos[i].y < 392.0f)) {
        bg->pos[i].y = 392.0f;
        bg->vel[i].y *= -1.0f;
    }
}

/* Steps the 32 sparks of the files background unless the local player is busy in D_00477974: turns and rescales each
   spark's step every 16 frames, picks a new drift direction every 64 frames, and bounces each spark inside its box.
   File 1 only. */
static void update_files_background_sparks(void) {
    s32 i;
    FileBgWork *bg = gFilesBackground;
    f32 s;

    if (bg == NULL) {
        return;
    }
    if (D_00477974[gGamePlayerNo[0]].unk12 != 0 || D_00477974[gGamePlayerNo[0]].unk14 != 0 ||
        D_00477974[gGamePlayerNo[0]].unk16 != 0) {
        return;
    }
    for (i = 0; i < 32; i++) {
        bg->unk42C[i] = (bg->unk42C[i] + 1) & 0x3F;
        bg->unk4AC[i] = (bg->unk4AC[i] + 1) & 0xF;
        if (bg->unk4AC[i] == 0) {
            if ((u8)bg->unk56C[i] != 0) {
                bg->ang[i] = (bg->ang[i] + 0x1000) & 0xFFFF;
            } else {
                bg->ang[i] = (bg->ang[i] - 0x1000) & 0xFFFF;
            }
            s = flSin(D_00239D30 * (f32)(bg->ang[i] & 0xFFFF) / 65536.0f);
            *(f32 *)&bg->unk22C[i][0] = s * bg->vel[i].x;
            *(f32 *)&bg->unk22C[i][1] = s * bg->vel[i].y;
        }
        if (bg->unk42C[i] == 0) {
            bg->unk56C[i] = (random_number(1) & 0xFFFF) % 2;
            bg->vel[i].x = 0.5f * flSin(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
            bg->vel[i].y = 0.5f * flCos(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
        }
        bg->pos[i].x += *(f32 *)&bg->unk22C[i][0];
        bg->pos[i].y += *(f32 *)&bg->unk22C[i][1];
        bounce_spark_in_box(i);
    }
}

/* Queues the files screen's four background sprites (D_006FFB70) after update_files_background_sparks, unless
   D_0048C00E is clear or this player's flag 0x1000 is set: the second with the picture for the virus level
   (D_006FFC10), the third once at each of the first tintSteps sparks, the others as they are.
   File 1 only. */
void func_006AAE20(void) {
    FileBgSprite spr;
    FileBgSprite *t;
    s32 i;
    s32 j;
    FileBgWork *bg = gFilesBackground;

    if (D_0048C00E[0] == 0) {
        return;
    }
    if (D_00477974[gGamePlayerNo[0]].flags & 0x1000) {
        return;
    }
    update_files_background_sparks();
    for (i = 0, t = D_006FFB70; i < 4; i++, t++) {
        switch (i) {
        case 1:
            spr = *t;
            spr.depth = D_006FFC10[bg->virusLevel];
            append_background_sprite(&spr);
            break;
        case 2:
            spr = *t;
            for (j = 0; j < bg->tintSteps; j++) {
                spr.x = bg->pos[j].x;
                spr.y = bg->pos[j].y;
                append_background_sprite(&spr);
            }
            break;
        default:
            append_background_sprite(t);
            break;
        }
    }
}
