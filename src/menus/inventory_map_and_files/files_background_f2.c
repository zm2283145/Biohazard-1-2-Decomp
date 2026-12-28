// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > files_background_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* File 2's menu background: how a sprite of it is put in the drawing packet, the strip of tabs, the panels of the item
   page, and the virus picture with its drifting sparks. */

#include "files_background_f2.h"

/* match: the small functions here are static, for then the compiler knows which registers they leave alone. */

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x12]; PlayerHold v[1]; } f_D_00477986;
    struct { u8 _pad[0x14]; PlayerHold v[1]; } f_D_0047C8FC;
    struct { u8 _pad[0x16]; PlayerHold v[1]; } f_D_0047C8FE;
} D_47C8E8;
#undef D_00477986
#define D_00477986 (D_47C8E8.f_D_00477986.v)
#undef D_0047C8FC
#define D_0047C8FC (D_47C8E8.f_D_0047C8FC.v)
#undef D_0047C8FE
#define D_0047C8FE (D_47C8E8.f_D_0047C8FE.v)
static void write_dma_tag(u32 *p, u32 n);

FileBgSprite D_00740980[4] = {
    { 512, 324, 88, 88, 0, 0, 16, 16, -256, -2130706433, 0, 7, 0, 0, 0, 0, 0, 0, NULL },
    { 514, 326, 84, 84, 0, 0, 64, 64, -256, 0x19B0A199, 2, 8, 0, 0, 0, 0, 3, 0, NULL },
    { 524, 336, 10, 10, 0, 0, 32, 32, -256, -2130706433, 3, 2, 0, 0, 0, 0, 3, 1, NULL },
    { 512, 324, 88, 88, 0, 0, 16, 16, -256, -2130706433, 0, 7, 0, 0, 0, 0, 0, 0, NULL },
};

s32 D_00740A20[8] = {
    0x19400000, 0x19426341, 0x19315D73, 0x19170470, 0x1630162, 0x1670164, 0x56F056A, 0x5690568,
};

FileBgPart D_006FF7C0[8] = {
    { 0, 64, 64, 0 },
    { 2048, 128, 128, 32 },
    { 10240, 64, 64, 64 },
    { 12288, 32, 32, 96 },
    { 12800, 64, 64, 128 },
    { 14848, 256, 256, 160 },
    { 47616, 32, 32, 288 },
    { 0, 0, 0, 0 },
};

/* Writes the graphics chip's see-through settings for the menu's background picture: blend (0 to 5) picks how the
   picture mixes with what is behind it, and mode picks the chip's test settings (which dots are drawn at all). Runs
   when the menu's background picture is drawn (append_background_sprite).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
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

/* Writes the graphics chip's picture settings for a picture of width w and height h: where the picture is in the
   chip's memory (tbp) and where its colour list is (cbp), with an order to forget the old picture first when flush
   is set. The chip wants each size as a power of two, so it works those out from w and h. Runs when the menu's
   background picture is drawn (append_background_sprite).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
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
    p[0] = ((u64)cbp << 37) |
           (((u64)(th + 1) << 30) | (((u64)tw << 26) | (((u64)tbp | ((u64)tbw << 14)) | 0x1400000)) | ((u64)4 << 32)) |
           ((u64)0x20000000 << 32);
    p[1] = 6;
    p[2] = ((u64)filter << 5) | ((u64)filter << 6);
    p[3] = 0x14;
    return p + 4;
}

/* Writes the two corners of a sprite, and in uv where its texture coordinates are.
   File 2 only. */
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
   File 2 only. */
#ifdef VERSION_F2_PAL
/* write_dma_tag: write DMA copy tag.
   The PAL build reads the list into locals through a stepping copy of its pointer. */
static void write_dma_tag(u32 *p, u32 n) {
    u32 *q = p;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u32 a2 = *q++;
    u32 a3 = *q++;

    a0 = n | 0x10000000;
    a1 = 0;
    a2 = 0;
    a3 = n | 0x51000000;
}
#else
static void write_dma_tag(u32 *p, u32 n) {
    p[0] = n | 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = n | 0x51000000;
}
#endif

/* Appends one sprite of the background to its packet: how it blends, its texture and its corners, scaled to the
   screen's width.
   Runs when Menu_DrawVirusPicture, draw_screen_tab_strip, queue_menu_background and 1 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void append_background_sprite(FileBgSprite *spr) {
    FileBgPart *part;
    FileBgPrev *prev;
    u64 *body;
    u64 *tag;
    u64 *end;
    s32 tbp;
    s32 cbp;
    FilesBackground *bg;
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
    p = (u64 *)bg->unk34;
    part = &D_006FF7C0[spr->part];
    prev = &bg->prev;
    tbp = bg->tbp + part->tbp;
    w = part->w;
    h = part->h;
    cbp = bg->tbp2 + spr->clut;
    if (bg->spriteCount == 0) {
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
    box[8] = spr->depth;
    box[9] = spr->color;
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
    bg->unk34 = (u8 *)end;
    bg->spriteCount++;
}

/* Writes the scrolling texture coordinates of the open tab.
   File 2 only. */
static void write_background_scroll_uv(FilesBackground *t, s64 *out) {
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

/* Draws the strip of three tabs across the top of the screen, then the open one over it with its scrolling picture.
   Runs when queue_menu_background calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_screen_tab_strip(void) {
    FileBgSprite spr;
    s32 i;
    FilesBackground *bg = gFilesBackground;

    spr = D_006FFAA4[0];
    for (i = 0; i < 3; i++) {
        spr.x = D_0023B208[i] + 7;
        spr.y = 28;
        append_background_sprite(&spr);
    }
    spr = D_006FFAC8[0];
    spr.uvSlots = (void **)bg->tabUv;
    spr.x = D_0023B208[D_00723F9E[0]] + 7;
    spr.y = 28;
    append_background_sprite(&spr);
    write_background_scroll_uv(bg, bg->tabUv[bg->uvSlot]);
}

/* Draws the panels of the item page: the moving stripes in the colour of the health, a panel for each player, the frame
   round the chosen cell, and the list of what can be done with it. The number it gets is not used.
   File 2 only. */
void Menu_DrawItemPagePanels(s32 onlySpark) {
    s32 j;
    FileBgSprite *t;
    s16 *place;
    s32 k;
    u8 *list;
    s16 x;
    s32 row;
    s16 y;
    s32 who;
    s32 i;
    u32 *clut;
    FilesBackground *bg = gFilesBackground;
    s32 level;
    s32 bottom;
    s32 n;
    s32 left;
    FileBgSprite spr;

    t = D_00740700;
    bottom = ((u8 *)gMenuPlayerHealth)[gGamePlayerNo[0]];
    if (bottom > 3) {
        return;
    }
    bg->unk7C += 0x18;
    if (bg->unk7C >= 0x280) {
        bg->unk7C = -0x30;
    }
    for (i = 0; i < 7; i++, t++) {
        spr = *t;
        if (i == 1) {
            spr.v = (s16)bottom * 64;
        }
        if (i == 2) {
            clut = bg->clut;
            clut += 241;
            for (j = 1; j < 16; j++) {
                *clut = (*clut & 0xFF000000) | (D_00740660[bottom] & 0xFFFFFF);
                clut++;
            }
            spr.x = bg->unk7C;
        }
        if (i >= 4) {
            spr.color = D_00740650[bottom];
        }
        append_background_sprite(&spr);
    }
    k = 0;
    spr = D_00740800[0];
    spr.x += D_0073F9C0[k].x;
    spr.y += D_0073F9C0[k].y;
    if (gItemSelecting[0] == 1) {
        spr.color = 0x19003000;
    } else {
        spr.color = 0x19300000;
    }
    append_background_sprite(&spr);
    for (k++; k < 4; k++) {
        i = gUiScreen->players[k];
        if (i != 0xFF) {
            spr = D_00740800[0];
            spr.x += D_0073F9C0[k].x;
            spr.y += D_0073F9C0[k].y;
            if (8 == gUiScreen->itemCursor[i] && D_00720B80.boxOpen[i] == 1) {
                spr.h *= 2;
            }
            spr.color = 0x19300000;
            append_background_sprite(&spr);
            if (i != gGamePlayerNo[0] && D_00720B80.boxOpen[i] == 0 && gPlayers[i].character == 6) {
                spr.y += 0x62;
                spr.color = 0x19003000;
                append_background_sprite(&spr);
            }
        }
    }
    if (gItemSelecting[0] == 0) {
        append_background_sprite(&D_00740800[1]);
    }
    for (i = 0; i < 4; i++) {
        if (gUiScreen->players[i] == gUiScreen->sel) {
            break;
        }
    }
    place = D_0073FF60[i];
    if (gItemPagePart[0] == 1 && gItemMessageShown[0] == 0) {
        goto standard;
    }
    if (gItemMessageShown[0] != 0) {
        goto other;
    }
    if (gBoxPickEnded[0] != 0) {
        if (gUiScreen->sel == gGamePlayerNo[0] && gItemRequestRow[0] == 4) {
            goto standard;
        }
        row = gItemRequestRow[0];
        if (row % 2 != 0) {
            place++;
        }
        y = D_0024A218[(u8)row / 2];
        x = *place;
        goto draw;
    }
    if (gItemMessageShown[0] == 0) {
        goto popup;
    }
other:
    row = gBoxTargetRow[0];
    if (row == 4) {
        goto standard;
    }
    if (row % 2 != 0) {
        place++;
    }
    y = D_0024A218[(u8)row / 2];
    x = *place;
    goto draw;
standard:
    x = D_0024A220.x;
    y = D_0024A220.y;
draw:
    spr = D_00740800[2];
    spr.uvSlots = (void **)bg->tabUv;
    spr.x = x;
    spr.y = y;
    append_background_sprite(&spr);
    write_background_scroll_uv(bg, bg->tabUv[bg->uvSlot]);
popup:
    if (gItemPopupOpen[0] != 0) {
        list = gItemActionLists[gItemPopupKind[0]];
        if (list != NULL) {
            spr = D_00740800[3];
            for (j = 0; *list != 0xFF; list++, j++) {
                bottom = D_0073FB60[j].y + 3;
                left = D_0073FB60[j].x + 7;
                spr.x = D_0073FB60[j].x + 7;
                spr.y = bottom;
                append_background_sprite(&spr);
                if (gItemChoice[0] == j) {
                    spr = D_00740890[0];
                    spr.uvSlots = (void **)bg->tabUv;
                    spr.x = left;
                    spr.y = bottom;
                    append_background_sprite(&spr);
                    write_background_scroll_uv(bg, bg->tabUv[bg->uvSlot]);
                    spr = D_00740800[3];
                }
            }
        }
    }
    append_background_sprite(D_007408FC);
    append_background_sprite(D_00740920);
}

/* Keeps spark i of the files screen's background inside its box (x 522 to 580, y 334 to 392 on screen): a spark
   that reaches an edge is put back on it and turns round on that axis. Runs every frame for each spark while the files
   screen is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void bounce_spark_in_box(s32 i) {
    FilesBackground *bg = gFilesBackground;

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

/* Lets the 32 sparks of the virus picture drift for a frame: each sways across its way, takes another way every 64
   frames, and stays in the box. While something holds the player's virus they stand still.
   Runs when Menu_DrawVirusPicture calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Menu_MoveVirusSparks(void) {
    s32 n;
    s32 i;
    FilesBackground *bg = gFilesBackground;

    if (bg == NULL) {
        return;
    }
    n = gGamePlayerNo[0];
    if (D_00477986[n].time != 0 || D_0047C8FC[n].time != 0 || D_0047C8FE[n].time != 0) {
        return;
    }
    for (i = 0; i < 32; i++) {
        bg->unk42C[i] = (bg->unk42C[i] + 1) & 0x3F;
        bg->unk4AC[i] = (bg->unk4AC[i] + 1) & 0xF;
        if (bg->unk4AC[i] == 0) {
            f32 wave;

            if ((u8)bg->unk56C[i] != 0) {
                bg->ang[i] = (bg->ang[i] + 0x1000) & 0xFFFF;
            } else {
                bg->ang[i] = (bg->ang[i] - 0x1000) & 0xFFFF;
            }
            wave = flSin(D_00239CB0 * (f32)(bg->ang[i] & 0xFFFF) / 65536.0f);
            bg->step[i].x = wave * bg->vel[i].x;
            bg->step[i].y = wave * bg->vel[i].y;
        }
        if (bg->unk42C[i] == 0) {
            bg->unk56C[i] = random_number(1) % 2;
            bg->vel[i].x = 0.5f * flSin(D_00239CB0 * (f32)(s32)random_number(1) / 65536.0f);
            bg->vel[i].y = 0.5f * flCos(D_00239CB0 * (f32)(s32)random_number(1) / 65536.0f);
        }
        bg->pos[i].x += bg->step[i].x;
        bg->pos[i].y += bg->step[i].y;
        bounce_spark_in_box(i);
    }
}

/* Draws the virus picture: its background, the colour of the virus level, as many sparks as the level has, and its
   frame.
   Runs when queue_menu_background calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Menu_DrawVirusPicture(void) {
    FileBgSprite *t;
    FileBgSprite spr;
    s32 i;
    s32 j;
    FilesBackground *bg = gFilesBackground;

    if (gGame.filesScreenLoaded == 0) {
        return;
    }
    if (gPlayers[gGamePlayerNo[0]].flags & 0x1000) {
        return;
    }
    Menu_MoveVirusSparks();
    for (i = 0, t = D_00740980; i < 4; i++, t++) {
        switch (i) {
        case 1:
            spr = *t;
            spr.color = D_00740A20[bg->virusLevel];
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

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

s32 D_00740650[4] = {
    0x19003000, 0x19003030, 0x19001030, 0x19000030,
};

u32 D_00740660[4] = {
    0x19008000U, 0x19008080U, 0x19004080U, 0x19000080U,
};

FileBgSprite D_00740700[7] = {
    { 0, 270, 640, 64, 0, 0, 16, 16, -256, -2130706433, 0, 7, 0, 0, 0, 0, 0, 0, NULL },
    { 116, 270, 408, 64, 0, 0, 256, 64, -256, -2130706433, 5, 14, 0, 0, 0, 0, 1, 0, NULL },
    { 116, 270, 48, 64, 0, 0, 32, 32, -256, 0x20FFFFFF, 6, 15, 0, 0, 0, 0, 5, 1, NULL },
    { 116, 280, 480, 44, 0, 0, 16, 16, -256, -2130706433, 0, 7, 0, 0, 0, 0, 0, 0, NULL },
    { 116, 270, 64, 64, 0, 0, 64, 64, -256, -2130706433, 4, 1, 0, 0, 0, 0, 3, 0, NULL },
    { 180, 285, 280, 39, 0, 0, 64, 64, -256, -2130706433, 0, 11, 0, 0, 0, 0, 3, 0, NULL },
    { 460, 270, 64, 64, 0, 0, 64, 64, -256, -2130706433, 4, 1, 1, 0, 0, 0, 3, 0, NULL },
};

FileBgSprite D_00740800[4] = {
    { 7, 7, 98, 98, 0, 0, 16, 16, -256, -2130706433, 0, 11, 0, 0, 0, 0, 3, 0, NULL },
    { 560, 208, 48, 48, 0, 0, 16, 16, -256, 422576128, 0, 11, 0, 0, 0, 0, 3, 0, NULL },
    { 116, 270, 48, 48, 0, 0, 32, 32, -256, -16760704, 6, 13, 0, 0, 0, 0, 3, 0, NULL },
    { 7, 7, 98, 16, 0, 0, 16, 16, -256, 427819008, 0, 11, 0, 0, 0, 0, 3, 0, NULL },
};

FileBgSprite D_00740890[4] = {
    { 7, 7, 98, 16, 0, 0, 32, 32, -256, -16760704, 6, 13, 0, 0, 0, 0, 3, 0, NULL },
    { 7, 7, 69, 16, 0, 0, 16, 16, -256, 0x19300000, 0, 11, 0, 0, 0, 0, 3, 0, NULL },
    { 7, 7, 69, 16, 0, 0, 32, 32, -256, -16760704, 6, 13, 0, 0, 0, 0, 3, 0, NULL },
    { 40, 324, 88, 88, 0, 0, 16, 16, -256, -2130706433, 0, 7, 0, 0, 0, 0, 0, 0, NULL },
};

FileBgSprite D_00740920[1] = {
    { 42, 326, 84, 84, 0, 0, 64, 64, -256, 0x19300000, 2, 8, 0, 0, 0, 0, 3, 0, NULL },
};
