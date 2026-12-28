// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | online > lobby > menus > character_select_f1.c */
/* NETWK.BIN, File 1: the lobby's character screen, a smaller copy of the select screen's character step (title.c's
   run_character_step and draw_character_step), built with the select screen's compiler (3.0b38 at -O3).
   CharSelect_RunChoice is its step function: it sets the screen up, turns the carousel of eight characters, lets the
   player pick a costume, and on confirm keeps the choice in the boot information. CharSelect_Draw draws it.
   The helpers the step calls are static: the compiler then knows which registers they leave alone, and the
   original's calls rely on that. */
#include "netwk_ver.h"
#include "common.h"
#include "netwk_boot_info.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_ext_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_types.h"
#include "netwk_ext_decls.h"
#include "end_of_netwk_short_externs.h"
#include "syssave.h"

extern u8 D_005FE778[];

char D_005FE770[16] =
    "NORMAL\0\0"
    "TYPE-B";

char D_005FE780[] = "TYPE-C";

char *D_005ECD00[4] = {
    (char *)D_005FE770, (char *)D_005FE778, (char *)D_005FE780, NULL,
};

char *D_005ECD10[40] = {
    "\113\145\166\151\156",
    "\120\056\117\106\106\111\103\105\122",
    "\101\147\145\072\040\063\061",
    "\110\145\151\147\150\164\072\061\070\062\143\155\201\100\127\145\151\147\150\164\072\040\070\071\153\147",
    "\110\145\040\150\141\163\040\141\040\150\151\147\150\055\161\165\141\154\151\164\171\012"
    "\150\141\156\144\147\165\156\040\146\162\157\155\040\164\150\145\040\163\164\141\162\164"
    "\056",
    "\115\141\162\153",
    "\123\056\107\125\101\122\104",
    "\101\147\145\072\040\065\062",
    "\110\145\151\147\150\164\072\061\070\065\143\155\201\100\127\145\151\147\150\164\072\061\060\061\153\147",
    "\110\145\040\151\163\040\163\164\162\157\156\147\040\167\151\164\150\012\156\157\156\055"
    "\147\165\156\040\167\145\141\160\157\156\163\056",
    "\112\151\155",
    "\123\125\102\127\101\131\040\123\124\101\106\106",
    "\101\147\145\072\040\062\064",
    "\110\145\151\147\150\164\072\061\067\066\143\155\201\100\127\145\151\147\150\164\072\040\067\060\153\147",
    "\110\145\040\167\151\154\154\040\162\141\162\145\154\171\040\142\145\012\141\164\164\141"
    "\143\153\145\144\040\142\171\040\145\156\145\155\151\145\163\056",
    "\107\145\157\162\147\145",
    "\104\117\103\124\117\122",
    "\101\147\145\072\040\063\071",
    "\110\145\151\147\150\164\072\061\067\071\143\155\201\100\127\145\151\147\150\164\072\040\067\071\153\147",
    "\110\145\040\143\141\156\040\143\162\145\141\164\145\040\155\141\156\171\012\164\171\160"
    "\145\163\040\157\146\040\155\145\144\151\143\151\156\145\163\056",
    "\104\141\166\151\144",
    "\120\114\125\115\102\105\122",
    "\101\147\145\072\165\156\153\156\157\167\156",
    "\110\145\151\147\150\164\072\061\070\065\143\155\201\100\127\145\151\147\150\164\072\040\071\062\153\147",
    "\110\145\040\143\141\156\040\143\162\145\141\164\145\040\156\145\167\012\167\145\141\160"
    "\157\156\163\040\167\151\164\150\040\164\157\157\154\163\056",
    "\101\154\171\163\163\141",
    "\122\105\120\117\122\124\105\122",
    "\101\147\145\072\040\062\070",
    "\110\145\151\147\150\164\072\061\067\066\143\155\201\100\127\145\151\147\150\164\072\040\066\062\153\147",
    "\123\150\145\040\151\163\040\141\040\155\141\163\164\145\162\012\157\146\040\165\156\154"
    "\157\143\153\151\156\147\040\164\150\151\156\147\163\056",
    "\131\157\153\157",
    "\123\124\125\104\105\116\124",
    "\101\147\145\072\040\062\060",
    "\110\145\151\147\150\164\072\061\066\063\143\155\201\100\127\145\151\147\150\164\072\040\065\070\153\147",
    "\123\150\145\040\143\141\156\040\150\157\154\144\040\155\157\162\145\012\151\164\145\155"
    "\163\040\141\164\040\157\156\143\145\056",
    "\103\151\156\144\171",
    "\127\101\111\124\122\105\123\123",
    "\101\147\145\072\040\062\064",
    "\110\145\151\147\150\164\072\061\067\065\143\155\201\100\127\145\151\147\150\164\072\040\066\064\153\147",
    "\123\150\145\040\143\141\156\040\150\145\141\154\040\150\145\162\012\146\162\151\145\156\144\163\056",
};

s16 D_005ECDB0[5][3] = {
    { 64, 276, 36 },
    { 224, 291, 20 },
    { 64, 313, 20 },
    { 64, 333, 20 },
    { 64, 353, 20 },
};

NetSlotPos D_005ED2C0[8] = {
    { 40, 106 },
    { 112, 106 },
    { 184, 106 },
    { 256, 106 },
    { 328, 106 },
    { 400, 106 },
    { 472, 106 },
    { 544, 106 },
};

s16 D_005ED2E0[2][5] = {
    { 160, 0, 328, 0, 416 },
    { 88, 264, 392, 0, 480 },
};

/* Pictures following the character portraits. Page 0xFF ends the list. */
UiDef D_005ECF38[39] __attribute__((aligned(4))) = {
    { 7, 0, 0, 0, 288, 112, 352, 320, 0, 0, 256, 256 },
    { 5, 0, 0, 0, 56, 32, 72, 32, 128, 192, 72, 32 },
    { 5, 0, 0, 0, 128, 32, 384, 32, 200, 192, 16, 32 },
    { 5, 0, 1, 0, 512, 32, 72, 32, 128, 192, 72, 32 },
    { 0, 0, 0, 0, 192, 34, 256, 32, 0, 224, 256, 32 },
    { 5, 1, 0, 0, 16, 154, 40, 40, 80, 464, 40, 40 },
    { 5, 1, 1, 0, 594, 154, 40, 40, 80, 464, 40, 40 },
    { 5, 0, 0, 0, 32, 404, 160, 24, 0, 344, 160, 24 },
    { 5, 0, 0, 0, 208, 404, 112, 24, 0, 440, 112, 24 },
    { 5, 0, 0, 0, 328, 404, 72, 24, 0, 488, 72, 24 },
    { 5, 0, 0, 0, 400, 404, 144, 24, 0, 368, 144, 24 },
    { 5, 0, 0, 0, 560, 404, 72, 24, 0, 464, 72, 24 },
    { 5, 0, 0, 0, 32, 264, 32, 32, 64, 192, 32, 32 },
    { 5, 0, 0, 0, 32, 376, 32, 32, 64, 256, 32, 32 },
    { 5, 0, 0, 0, 352, 264, 32, 32, 96, 192, 32, 32 },
    { 5, 0, 0, 0, 352, 376, 32, 32, 96, 256, 32, 32 },
    { 5, 0, 0, 0, 40, 296, 336, 80, 96, 224, 16, 32 },
    { 5, 0, 0, 0, 64, 264, 288, 32, 88, 192, 16, 32 },
    { 5, 0, 0, 0, 64, 376, 288, 32, 88, 256, 16, 32 },
    { 5, 0, 0, 0, 32, 264, 32, 32, 0, 192, 32, 32 },
    { 5, 0, 0, 0, 32, 376, 32, 32, 0, 256, 32, 32 },
    { 5, 0, 0, 0, 352, 264, 32, 32, 32, 192, 32, 32 },
    { 5, 0, 0, 0, 352, 376, 32, 32, 32, 256, 32, 32 },
    { 5, 0, 0, 0, 32, 296, 16, 16, 0, 224, 16, 16 },
    { 5, 0, 0, 0, 32, 312, 16, 16, 0, 224, 16, 16 },
    { 5, 0, 0, 0, 32, 328, 16, 16, 0, 224, 16, 16 },
    { 5, 0, 0, 0, 32, 344, 16, 16, 0, 224, 16, 16 },
    { 5, 0, 0, 0, 32, 360, 16, 17, 0, 224, 16, 16 },
    { 5, 0, 0, 0, 352, 296, 32, 16, 32, 224, 32, 16 },
    { 5, 0, 0, 0, 352, 312, 32, 16, 32, 224, 32, 16 },
    { 5, 0, 0, 0, 352, 328, 32, 16, 32, 224, 32, 16 },
    { 5, 0, 0, 0, 352, 344, 32, 16, 32, 224, 32, 16 },
    { 5, 0, 0, 0, 352, 360, 32, 17, 32, 224, 32, 16 },
    { 5, 0, 0, 0, 64, 264, 288, 32, 24, 192, 16, 32 },
    { 5, 0, 0, 0, 64, 376, 288, 32, 24, 256, 16, 32 },
    { 5, 0, 0, 0, 56, 312, 304, 2, 80, 504, 40, 2 },
    { 5, 0, 0, 0, 204, 230, 16, 16, 176, 480, 16, 16 },
    { 5, 0, 0, 0, 204, 254, 16, 16, 176, 496, 16, 16 },
    { 0xFF },
};

/* Sets picture n's shown flag and where it starts: the eight marks hidden at one place, the eight carousel pictures
   at their slots; pictures 23 and 24 only get their size.
   File 1 JP/US only.
   File 1 only. */
static void init_sprite_layout(UiElem *e, s32 n) {
    switch (n) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        e->visible = 0;
        e->bx = D_005ED2C8[0];
        e->by = D_005ED2CA[0];
        break;
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        n -= 9;
        e->visible = 1;
        e->bx = ((s16 *)D_005ED2C0)[n * 2];
        e->by = D_005ED2C2[n * 2];
        break;
    case 18:
        e->visible = 1;
        break;
    case 23: case 24:
        e->bw = 0x1E;
        e->bh = 0x1E;
        break;
    case 19: case 20: case 21: case 22:
    case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36:
    case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48:
    case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59:
        e->visible = 1;
        break;
    default:
        e->visible = 0;
        break;
    }
}

/* Takes each of the eight pictures' texture place (u, v) from the characters in rotated order (starting two before the
   first slot), up to the first empty one, and gives picture i the slot i.
   File 1 JP/US only.
   File 1 only. */
static void CharSelect_SetPortraits(NetSelectWork *w) {
    UiElem *p;
    UiDef *c;
    s32 i;
    s32 k;
    s32 n;

    p = &w->elem[9];
    k = (w->cursor - 2) & 7;
    for (i = 9; i < 17; i++) {
        c = &D_005ECDD0[k + 9];
        if (c->page == 0xFF) {
            break;
        }
        k = (k + 1) & 7;
        p->u0 = c->u0;
        p->v0 = c->v0;
        n = i - 9;
        /* match: the slot number is computed twice, once as the index and once as the value */
        w->order[n] = i - 9;
        p++;
    }
    w->elem[18].page = D_005ECF38[0].page;
}

/* The room carousel's slide (the screen work): the eight rooms' places and speeds. */
typedef struct {
    u8 unk0[0x16];
    s8 back;                        /* 0x16: sliding backwards */
    u8 wrap;                        /* 0x17: a slot goes round the end */
    u8 unk18[0x736 - 0x18];
    s16 unk736;                     /* 0x736 */
    u8 unk738[0x77E - 0x738];
    s16 unk77E;                     /* 0x77E */
    u8 unk780[0x22A4 - 0x780];
    s32 order[9];                   /* 0x22A4: each room's slot */
    f32 from[9];                    /* 0x22C8 */
    f32 to[9];                      /* 0x22EC */
    s32 unk2310[9];                 /* 0x2310 */
    s32 unk2334[9];                 /* 0x2334 */
    f32 speed[9];                   /* 0x2358 */
} NetSlideWork;
/* One carousel picture, as far as its width. */
typedef struct { u8 unk0[0x24]; s16 width; } NetSlidePic;
/* match: built at optimization level 4; without the pragma this function compiles differently. */
#pragma push
#pragma optimization_level 4
/* Starts the carousel's slide by one slot: each room's old and new x (D_005ED2C0) and its speed for 8 frames; the
   one going round the end also crosses its own width and the screen's 640.
   File 1 JP/US only.
   File 1 only. */
void init_char_carousel(NetSlideWork *w) {
    s32 i;
    s32 k;
    s32 next;
    f32 d;
    NetSlidePic *o;

    for (i = 0; i < 8; i++) {
        if (w->back == 0) {
            k = w->order[i];
            next = (k + 1) & 7;
        } else {
            k = w->order[i];
            next = (k - 1) & 7;
        }
        w->from[i] = D_005ED2C0[k].x;
        w->to[i] = D_005ED2C0[next].x;
        w->unk2310[i] = 0;
        o = (NetSlidePic *)((u8 *)w + (i + 9) * 0x48 + 0xBC);
        if (w->back == 0) {
            if (w->order[i] == 7) {
                d = ((640.0f + o->width) - w->from[i]) + (w->to[i] + o->width);
                w->wrap = 1;
            } else {
                d = w->to[i] - w->from[i];
            }
            w->speed[i] = 2.0f * (d / 8.0f);
        } else {
            if (w->order[i] == 0) {
                d = w->from[i] + ((640.0f - w->to[i]) + o->width);
                w->wrap = 1;
            } else {
                d = w->from[i] - w->to[i];
            }
            w->speed[i] = -1.0f * (2.0f * (d / 8.0f));
        }
        w->unk2334[i] = 0x1000;
    }
    w->unk736 = 0;
    w->unk77E = 0;
}
#pragma pop

/* One picture of the carousel (0x48 bytes). */
typedef struct { u8 unk0[0x24]; s16 width; u8 unk26[0x3C - 0x26]; s16 x; u8 unk3E[0x48 - 0x3E]; } NetSwingPic;
/* The room carousel's slide (the screen work): the eight rooms' places, speeds and swing. */
typedef struct {
    u8 unk0[0x16];
    s8 back;                        /* 0x16: sliding backwards */
    s8 wrap;                        /* 0x17: a slot goes round the end */
    u8 unk18[0xBC - 0x18];
    NetSwingPic pic[17];            /* 0xBC: the rooms' own are from 9 on */
    u8 unk584[0x22A4 - 0xBC - 17 * 0x48];
    s32 order[9];                   /* 0x22A4: each room's slot */
    f32 from[9];                    /* 0x22C8: where each is */
    f32 to[9];                      /* 0x22EC */
    s32 angle[9];                   /* 0x2310 */
    s32 turn[9];                    /* 0x2334 */
    f32 speed[9];                   /* 0x2358 */
} NetSwingWork;

/* One frame of the carousel's slide: moves each room by its speed times the sine of its swing, wrapping the end one
   round the screen, and stops each at its new place.
   File 1 JP/US only.
   File 1 only. */
void advance_char_carousel(NetSwingWork *w) {
    s32 i;
    NetSwingPic *o;
    f32 *from;
    f32 *speed;
    s32 *turn;

    for (i = 0; i < 8; i++) {
        turn = &w->turn[i];
        o = &w->pic[i + 9];
        w->angle[i] = (w->angle[i] + *turn) & 0x7FFF;
        speed = &w->speed[i];
        from = &w->from[i];
        *from += *speed * flSin(kTwoPi * (u32)*(u16 *)&w->angle[i] / 65536.0f);
        if (w->back == 0) {
            if (w->order[i] == 7 && 640.0f <= *from) {
                *from = -1.0f * o->width;
                w->wrap = 0;
            }
            if (w->wrap == 0 && !(*from < w->to[i])) {
                *from = w->to[i];
                *speed = 0.0f;
                *turn = 0;
            }
        } else {
            if (w->order[i] == 0 && !(-1.0f * o->width < *from)) {
                *from = 640.0f;
                w->wrap = 0;
            }
            if (w->wrap == 0 && *from <= w->to[i]) {
                *from = w->to[i];
                *speed = 0.0f;
                *turn = 0;
            }
        }
        o->x = *from;
    }
}

/* Restores the carousel of eight characters: puts them in order from the saved first one and sets each one's x
   position from a table.
   File 1 JP/US only.
   File 1 only. */
static void restore_char_carousel(NetSelectWork *w) {
    s32 i;
    s32 k;
    s32 first;
    s32 slot;

    w->cursor = D_002F88B8[0];
    first = w->cursor;
    for (i = 0; i < 8; i++) {
        w->order[i] = (i - first) & 7;
    }
    k = w->cursor;
    for (i = 0; i < 8; i++) {
        slot = k + 9;
        w->elem[slot].bx = D_005ED2C0[i].x;
        k = (k + 1) & 7;
    }
}

/* Pictures 0x17 and 0x18 glow in a sine: up to full, held for 16 frames, down to nothing, and again.
   File 1 JP/US only.
   File 1 only. */
void TitlePictures_Glow(UiElem *p, s32 n) {
    if (n == 0x17 || n == 0x18) {
        switch (p->anim) {
        case 0:
            p->visible = 1;
            p->alpha = 0;
            p->phase = 0;
            p->anim++;
            break;
        case 1:
            p->alpha = 255.0f * flSin(kTwoPi * (u32)*(u16 *)&p->phase / 65536.0f);
            if (p->alpha >= 0xFF) {
                p->alpha = 0xFF;
                p->timer = 0x10;
                p->phase = 0x4000;
                p->anim++;
            } else {
                p->phase = (p->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--p->timer == 0) {
                p->anim++;
            }
            break;
        case 3:
            p->alpha = 255.0f * flSin(kTwoPi * (u32)*(u16 *)&p->phase / 65536.0f);
            if (p->alpha <= 0) {
                p->alpha = 0;
                p->phase = 0;
                p->anim = 1;
            } else {
                p->phase = (p->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        p->color = (p->alpha << 24) | 0xFFFFFF;
    }
}

/* Stops the glow of the two arrows and the eight marks and hides them (the lobby's Title_HideArrowsAndHighlights).
   File 1 JP/US only.
   File 1 only. */
void CharSelect_HideGlow(NetSelectWork *s) {
    s32 i;

    s->elem[23].anim = 0;
    s->elem[24].anim = 0;
    s->elem[23].visible = 0;
    s->elem[24].visible = 0;
    for (i = 0; i < 8; i++) {
        s->elem[i].anim = 0;
        s->elem[i].visible = 0;
    }
}

/* The character screen's choosing step: left and right turn the carousel, up and down pick a costume, cancel goes
   back and confirm (or 9000 frames without a choice) takes the character; then it fades out, stops the movie, keeps
   the character and costume in the boot information and ends the screen.
   File 1 JP/US only.
   File 1 only. */
void CharSelect_RunChoice(NetSelectWork *s) {
    s32 n;
    s32 j;
    s32 k;
    s32 v;
    s32 c;
    UiElem *e;
    s32 bits;
    s32 i;
    s32 *wp;

    s->blink--;
    if (s->blink < 0) {
        s->blink += 0x20;
    }
    s->frames++;
    s->idle++;
    if (s->idle >= 9000) {
        s->pressed |= NET_PAD_OK;
    }
    switch (s->sel) {
    case 0:
        for (n = 0; n < 8; n++) {
            s->costumes[n] = 0;
            s->costume[n][0] = 1;
            bits = gSystemSave.unk4[n];
            for (j = 0; j < 2; j++) {
                if (bits & (1 << j)) {
                    s->costume[n][j + 1] = 1;
                } else {
                    s->costume[n][j + 1] = 0;
                }
            }
            for (j = 0; j < 3; j++) {
                if (s->costume[n][j] != 0) {
                    s->costumes[n]++;
                }
            }
        }
        for (e = s->elem, k = 0; k < 60; k++, e++) {
            init_sprite_layout(e, k);
        }
        s->cursor = 0;
        s->subSel = 0;
        CharSelect_SetPortraits(s);
        s->result = 0;
        /* @bug: called without its argument. It works because CharSelect_SetPortraits leaves the work's address
           in the argument register. match: the cast drops the prototype, as the original's call had none. */
        restore_char_carousel(s);
        s->subSel = gBootInfo.playerCostume[0];
        s->timer2 = 20;
        AreaFade_Start(8);
        s->sel++;
        s->frames = 0;
        Vram_DeleteAllTextures();
        break;
    case 1:
        if (s->timer2 != 0) {
            s->timer2--;
        } else {
            c = s->cursor;
            if (s->nav & 4) {
                c = (c + 1) & 7;
                s->sub = 0;
            } else if (s->nav & 8) {
                c = (c - 1) & 7;
                s->sub = 1;
            }
            if (c != s->cursor) {
                CharSelect_HideGlow(s);
                request_bank_twelve_sound_by_event(5);
                s->unk17 = 0;
                init_char_carousel((NetSlideWork *)s);
                s->timer = 8;
                s->sel++;
                s->frames = 0;
            } else {
                v = s->costumes[s->cursor];
                if (v != 1) {
                    if (s->nav & 1) {
                        if (s->subSel != 0) {
                            s->subSel--;
                        } else {
                            s->subSel = v - 1;
                        }
                        request_bank_twelve_sound_by_event(2);
                    }
                    if (s->nav & 2) {
                        if (s->subSel != v - 1) {
                            s->subSel++;
                        } else {
                            s->subSel = 0;
                        }
                        request_bank_twelve_sound_by_event(2);
                    }
                }
                if (s->pressed & NET_PAD_BACK) {
                    CharSelect_HideGlow(s);
                    request_bank_twelve_sound_by_event(1);
                    s->result = 1;
                    s->sel = 4;
                    s->timer2 = 20;
                    AreaFade_Start(7);
                    configure_stream_channel_level_ramp(0, 0, 0x1C);
                } else if (s->pressed & NET_PAD_OK) {
                    CharSelect_HideGlow(s);
                    request_bank_twelve_sound_by_event(s->cursor + 8);
                    s->sel = 3;
                    AreaFade_Start(4);
                    s->timer2 = 8;
                    configure_stream_channel_level_ramp(0, 0, 0x1C);
                } else if (s->sel == 1) {
                    TitlePictures_Glow(&s->elem[23], 0x17);
                    TitlePictures_Glow(&s->elem[24], 0x18);
                    s->elem[23].visible = 1;
                    s->elem[24].visible = 1;
                    for (n = 0; n < 8; n++) {
                        TitlePictures_Glow(&s->elem[n], n);
                        s->elem[n].visible = 1;
                    }
                }
            }
        }
        break;
    case 2:
        if (--s->timer == 0) {
            if (s->sub == 0) {
                s->cursor = (s->cursor - 1) & 7;
                for (i = 0; i < 8; i++) {
                    wp = &s->order[i];
                    *wp = (*wp + 1) & 7;
                }
#ifdef VERSION_F1_US    /* US File 1 goes back to the first costume on every turn */
                s->subSel = 0;
#endif
            } else {
                s->cursor = (s->cursor + 1) & 7;
                for (i = 0; i < 8; i++) {
                    wp = &s->order[i];
                    *wp = (*wp - 1) & 7;
                }
#ifdef VERSION_F1_US
                s->subSel = 0;
#endif
            }
#ifndef VERSION_F1_US
            if (s->cursor < 5 && s->subSel > 1) {
                s->subSel = 1;
            }
#endif
            s->sel--;
        } else {
            advance_char_carousel((NetSwingWork *)s);
        }
        break;
    case 3:
        if (--s->timer2 == 0) {
            s->timer2 = 20;
            AreaFade_Start(7);
            s->sel++;
        }
        break;
    case 4:
        if (--s->timer2 == 0) {
            if (disabled_feature_query_zero(0xE) != 0) {
                s->timer2 = 1;
            } else {
                Movie_Destroy();
                s->timer2 = 10;
            }
            s->sel++;
            return;
        }
        break;
    case 5:
        if (--s->timer2 == 0) {
            Fade_ResetAll();
            if (s->result != 1) {
                gBootInfo.playerCharacter[0] = s->cursor;
                k = 0;
                for (i = 0; i < 3; i++) {
                    if (s->costume[s->cursor][i] != 0) {
                        if (k == s->subSel) {
                            break;
                        }
                        k++;
                    }
                }
                gBootInfo.playerCostume[0] = i;
                clear_saved_session_record(gBootInfo.playerCharacter[0]);
            }
            Frame_RunSystemFrames(3);
            release_char_selection_assets();
            s->state++;
            return;
        }
        return;
    }
    CharSelect_Draw(s);
}

/* Draws the character screen: the pictures (the chosen character's lit, the others grey), the chosen character's
   five lines of text with a shadow, the frame pictures, and the costume's name when the character has two or more.
   File 1 JP/US only.
   File 1 only. */
void CharSelect_Draw(NetSelectWork *s) {
    UiElem *e;
    s16 *pos;
    s32 j;
    s32 k;
    s32 i;
    s32 x;
    s32 y;
    s16 *p;
    s32 size;

    e = &s->elem[25];
    pos = s->costumes[s->cursor] < 2 ? D_005ED2E0[0] : D_005ED2E0[1];
    for (i = 0; i < 5; i++, e++, pos++) {
        if (*pos == 0) {
            e->visible = 0;
        } else {
            e->bx = *pos;
        }
    }
    e = s->elem;
    s->elem[18].page = D_005ECF38[0].page;
    s->elem[18].page += s->cursor;
    for (i = 0; i < 8; i++, e++) {
        e->visible = 0;
    }
    e = &s->elem[9];
    for (i = 0; i < 8; i++, e++) {
        if (s->sel == 2) {
            e->color = 0xFF808080;
        } else if (((i - 2) & 7) == s->cursor) {
            e->color = -1;
            s->elem[s->cursor].visible = 1;
        } else {
            e->color = 0xFF808080;
        }
    }
    NetSelect_DrawPictures(s, s->elem, 54);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    for (i = 0, p = D_005ECDB0[0]; i < 5; i++) {
        x = p[0];
        y = p[1];
        size = p[2];
        p += 3;
        set_font_square_size(size);
        set_active_font_packed_rgba(0x80000000);
        set_active_font_cursor_xy(x + 2, y + 2);
        draw_text_at_cursor(D_005ECD10[i + s->cursor * 5]);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(D_005ECD10[i + s->cursor * 5]);
    }
    s->elem[56].visible = 1;
    s->elem[57].visible = 1;
    s->elem[59].visible = 1;
    NetSelect_DrawPictures(s, &s->elem[56], 1);
    e = &s->elem[59];
    e->v0 = s->blink;
    NetSelect_DrawPictures(s, e, 1);
    NetSelect_DrawPictures(s, &s->elem[57], 1);
    flSetRenderState(0x6C, 0);
    if (s->sel != 2) {
        if (s->cursor == 8) {
        } else if (s->costumes[s->cursor] > 1) { /* match: written > 1; >= 2 keeps the test's result in v1 */
            NetSelect_DrawPictures(s, &s->elem[54], 2);
            set_active_font_cursor_xy(D_0023B8E8[0], D_0023B8E8[1]);
            set_font_square_size(18);
            k = 0;
            for (j = 0; j < 3; j++) {
                if (s->costume[s->cursor][j] != 0) {
                    if (k == s->subSel) {
                        break;
                    }
                    k++;
                }
            }
            draw_text_at_cursor(D_005ECD00[j]);
        }
    }
}
