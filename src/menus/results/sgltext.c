// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | menus > results > sgltext.c */
/* SINGLE.BIN: the offline mode's text screen (a chapter list, the chapter's pages of text and what has been
   collected), drawn with 2D sprites. Its work (0x320 bytes) is D_0023C268. */
#include "common.h"
#include "game.h"
#include "sgltext.h"

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

/* D_00358F00's entry (as GAME.BIN's, gametask.c). */
typedef struct {
    u16 id;
    u8 unk2[10];
} Entry358F00;

#ifdef VERSION_F2
#define NOTES 17
#else
#define NOTES 15
#endif

extern SglText *D_0023C268;
extern SglPicture D_0083A2A0[];
extern SglSprite D_0083A880[];
extern SglSprite D_0083A898[];
extern Entry358F00 D_00358F00[];        /* ends with id 999 */

extern u8 *D_003065DC[];            /* (Options) work buffer */
extern SglText *D_003065F4[];       /* (Options) work memory */
extern u8 *D_003065FC[];            /* (Options) work memory */
extern s32 D_0083B010[];            /* where each picture is in result.tex */
extern u8 D_0048BF88[];
extern u8 D_0048C00C[];
extern u8 D_0048C00D[];
extern u8 D_0048C00E[];
extern u8 D_0048C02A[];
extern char D_0083B600[];           /* "data\rom\scene\pit_tex\result.tex" */
extern char D_0083B630[];           /* "data\rom\scene\item_msg\evelist.dat" */
extern char D_0083B660[];           /* "data\rom\scene\item_msg\spitem.dat" */
extern char D_0083B690[];           /* "data\rom\scene\item_msg\newfact.dat" */
extern SglSprite D_0083ABB8[];
extern SglSprite D_0083AF00[];
extern SglSprite D_0083AF0C[];
extern SglSprite D_0083A840[];          /* per chapter, its title */
extern SglSprite D_0083A8B0[];
extern SglSprite D_0083AC30[];
extern SglSprite D_0083AC48[];
extern SglSprite D_0083AC90[];
extern SglSprite D_0083AEA0[];          /* the arrow up */
extern SglSprite D_0083AEAC[];          /* and down */
extern SglPos D_0083AEC0[];             /* text places: the item share, five items, six facts */
extern u32 D_0023B9A0;
extern u32 D_0023B9A4;
extern u8 D_0048AEA9[];                 /* facts collected */
extern u16 D_0048AC10[];
extern char D_0083B760[];               /* the item share's format */

u32 strlen(const char *s);
void publish_combined_render_mode(s32 a, s32 b);
void flSetRenderState(s32 state, u32 value);
void admit_texture_palette_residency(s32 n, u32 *tex);
void emit_textured_sprite_from_desc(SpriteQuad *q);
void net_flps0004(SglBox *b);
void draw_single_sprites(SglSprite *s, s32 n, u32 color, s32 opaque);
void draw_single_sprites_one_picture(SglSprite *s, SglPicture *pic, s32 n, u32 color, s32 opaque);
void *memset(void *p, s32 c, u32 n);
void set_current_asset_registry_key(s32 base);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
void lz_decompress_halfwords(u8 *src, u8 *dst);
void rescache_alloc_load_variantA(s32 id, u32 addr);
s32 rescache_lookup_current(s32 id);
void func_006AB4E0(s32 which);
void func_001D6CF0(void);
void func_0034BBC0(s32 a);
void draw_ui_background_then_fixed_border_candidate(void);
void set_font_line_and_advance_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order_word78(s32 z);
void set_active_font_palette_index_word(s32 clut);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
char *get_results_note_text(s32 k);
void get_single_cursor_frame(void);
u8 func_0034D570(void);
char *func_006AB9D0(u16 id);
char *get_results_chapter_line(s32 chapter, s32 line);
s32 sprintf(char *s, const char *fmt, ...);

/* Loads the screen's six pictures (result.tex). */
void load_result_texture_six_views(void) {
    u8 *buf;
    u8 *unpacked;
    u32 *t;
    s32 i;

    set_current_asset_registry_key(0x2600);
    buf = D_003065DC[0];
    unpacked = (u8 *)((u32)buf + 0x100000);     /* match: integer arithmetic */
    if (gfx_decode_image_dispatch(D_0083B600, buf, 1, 0) != 0) {
        lz_decompress_halfwords(buf, unpacked);
        for (t = D_0023C268->tex, i = 0; i < 6; i++, t++) {
            rescache_alloc_load_variantA(i + 0x2600, (u32)(unpacked + D_0083B010[i]));
            *t = rescache_lookup_current(i + 0x2600);
        }
        D_0048C00E[0] = 0;
        D_0048C00C[0] = 0;
        D_0048C00D[0] = 0;
        D_0048BF88[0] = 0;
        D_0048C02A[0] = 0;
        func_006AB4E0(0);
    }
}

/* Sets the screen up: its work, pictures and the three message files. */
void init_single_text_screen(void) {
    s32 n;

    D_0023C268 = D_003065F4[0];
    memset(D_0023C268, 0, sizeof(SglText));
    load_result_texture_six_views();
    D_0023C268->text = (void *)D_003065FC[0];
    n = gfx_decode_image_dispatch(D_0083B630, D_0023C268->text, 1, 0);
    D_0023C268->unk90 = (u8 *)D_0023C268->text + n;
    n = gfx_decode_image_dispatch(D_0083B660, D_0023C268->unk90, 1, 0);
    D_0023C268->notes = (void *)(D_0023C268->unk90 + n);
    gfx_decode_image_dispatch(D_0083B690, D_0023C268->notes, 1, 0);
    func_001D6CF0();
    func_0034BBC0(1);
}

/* Draws the results screen: its pictures, the share of items found, the five items from the top one
   with the arrows, and the new facts. */
void draw_single_results_screen(void) {
    s32 i;
    s32 place;           /* in D_0083AEC0 */
    s32 x;
    s32 y;
    s32 end;
    s32 factPlace;
    char buf[0x100];
    s32 k;              /* an item, then a fact's index */
    char *line;
    s32 chapter;

    /* match: this declaration order. */
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_ui_background_then_fixed_border_candidate();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_0083A8B0, 0x16, 0xFFFFFFFF, 0);
    draw_single_sprites(&D_0083A840[D_0023C268->chapter], 1, 0xFFFFFFFF, 1);
    draw_single_sprites(D_0083AC30, 2, D_0023B9A0, 0);
    draw_single_sprites(D_0083AC48, 6, D_0023B9A4, 0);
    draw_single_sprites(D_0083AC90, 0x2C, 0xFFFFFFFF, 0);
    get_single_cursor_frame();
    set_active_font_draw_order_word78(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    sprintf(buf, D_0083B760, func_0034D570());
    set_active_font_cursor_xy(D_0083AEC0[0].x, D_0083AEC0[0].y);
    draw_text_at_cursor(buf);
    set_font_line_and_advance_size(0x12);
    i = D_0023C268->top;
    chapter = D_0023C268->chapter;
    for (place = 1, end = i + 5; i < end; place++, i++) {
        k = D_0023C268->items[i];
        if (k == -1) {
            break;
        }
        x = D_0083AEC0[place].x;
        y = D_0083AEC0[place].y;
        line = get_results_chapter_line(chapter, k);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(line);
    }
    if (D_0023C268->top != 0) {
        draw_single_sprites(D_0083AEA0, 1, 0xFFFFFFFF, 0);
    }
    if (D_0023C268->top + 5 < D_0023C268->nitems) {
        draw_single_sprites(D_0083AEAC, 1, 0xFFFFFFFF, 0);
    }
    set_font_line_and_advance_size(0x10);
    for (factPlace = 6, k = 0; k < D_0048AEA9[0]; factPlace++, k++) {
        set_active_font_cursor_xy(D_0083AEC0[factPlace].x, D_0083AEC0[factPlace].y);
        draw_text_at_cursor(func_006AB9D0(D_0048AC10[0x11F2 / 2 + k]));
    }
    flSetRenderState(0x6C, 1);
}

/* Line of chapter, decoded into the work's line buffer. */
char *get_results_chapter_line(s32 chapter, s32 line) {
    /* match: the offsets taken first and added to the pointer in turn give the original's registers. */
    s32 off = line * 0x40;
    s32 base = chapter * 0x1000;
    char *src = (char *)D_0023C268->text;
    char *dst = D_0023C268->line;
    s32 n;
    s32 i;
    src += base;
    src += off;
    n = strlen(src);

    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return D_0023C268->line;
}

/* The x that centres n characters (10 wide) on the 0x280 wide screen. */
static inline s32 Centred(s32 n) {
    return (0x280 - n * 10) / 2;
}

/* Draws the note shown, centred line by line. */
void draw_results_note(void) {
    char line[0x100];
    s32 y;
    char *s;
    s32 n;

    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_single_sprites(D_0083AF00, 1, 0xFFFFFFFF, 0);
    draw_ui_background_then_fixed_border_candidate();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_0083AF0C, 0x15, 0xFFFFFFFF, 0);
    set_active_font_draw_order_word78(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    y = 0x90;
    for (s = get_results_note_text(D_0023C268->note), n = 0; *s != 0; s++) {
        if (*s == '\n') {
            line[n] = 0;
            set_active_font_cursor_xy(Centred(strlen(line)), y);
            draw_text_at_cursor(line);
            y += 0x18;
            n = 0;
        } else {
            line[n] = *s;
            n++;
        }
    }
}

/* Note k (below NOTES), decoded into the work's buffer. */
char *get_results_note_text(s32 k) {
    /* match: as in get_results_chapter_line. */
    s32 off;
    char *src;
    char *dst;
    s32 n;
    s32 i;

    if (k < 0 || k > NOTES - 1) {
        return NULL;
    }
    off = k * 0x100;
    src = (char *)D_0023C268->notes;
    dst = D_0023C268->buf;
    src += off;
    n = strlen(src);
    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return D_0023C268->buf;
}

/* Draws n sprites with their pictures (D_0083A2A0), tinted color (opaque: the other blend); as GAME.BIN's
   func_005D1B20. */
void draw_single_sprites(SglSprite *s, s32 n, u32 color, s32 opaque) {
    u32 tex;
    SglBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    SglPicture *d;
    s32 i;

    for (i = 0; i < n; i++, s++) {
        if (s->kind == 0) {
            d = &D_0083A2A0[s->id];
            tex = D_0023C268->tex[d->tex];
            qp = &q;
            if (tex != 0) {
                if (opaque == 0) {
                    publish_combined_render_mode(4, 5);
                } else {
                    publish_combined_render_mode(4, 1);
                }
                flSetRenderState(0x63, 0x10000);
                flSetRenderState(0x6C, 0);
                admit_texture_palette_residency(1, &tex);
                flSetRenderState(4, tex);
                qp->x = s->x;
                qp->y = s->y;
                qp->w = s->w;
                qp->h = s->h;
                qp->color = color;
                if (s->flip) {
                    qp->u0 = d->u + d->w - 1;
                    qp->u1 = d->u;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                } else {
                    qp->u0 = d->u;
                    qp->u1 = d->u + d->w - 1;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                }
                emit_textured_sprite_from_desc(qp);
            }
        } else {
            publish_combined_render_mode(4, 5);
            b.x0 = s->x;
            b.y0 = s->y;
            b.x1 = b.x0 + s->w;
            b.y1 = b.y0 + s->h;
            b.color = color;
            net_flps0004(&b);
        }
    }
}

/* The same with one picture for all of them. */
void draw_single_sprites_one_picture(SglSprite *s, SglPicture *d, s32 n, u32 color, s32 opaque) {
    u32 tex;
    SglBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    s32 i;

    for (i = 0; i < n; i++, s++) {
        if (s->kind == 0) {
            tex = D_0023C268->tex[d->tex];
            qp = &q;
            if (tex != 0) {
                if (opaque == 0) {
                    publish_combined_render_mode(4, 5);
                } else {
                    publish_combined_render_mode(4, 1);
                }
                flSetRenderState(0x63, 0x10000);
                flSetRenderState(0x6C, 0);
                admit_texture_palette_residency(1, &tex);
                flSetRenderState(4, tex);
                qp->x = s->x;
                qp->y = s->y;
                qp->w = s->w;
                qp->h = s->h;
                qp->color = color;
                if (s->flip) {
                    qp->u0 = d->u + d->w - 1;
                    qp->u1 = d->u;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                } else {
                    qp->u0 = d->u;
                    qp->u1 = d->u + d->w - 1;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                }
                emit_textured_sprite_from_desc(qp);
            }
        } else {
            publish_combined_render_mode(4, 5);
            b.x0 = s->x;
            b.y0 = s->y;
            b.x1 = b.x0 + s->w;
            b.y1 = b.y0 + s->h;
            b.color = color;
            net_flps0004(&b);
        }
    }
}

/* The index of id in D_00358F00; 999 when it is not there (as GAME.BIN's func_005D1FF0). */
u16 find_single_picture_index(u16 id) {
    u16 r = 999;
    u16 i;
    s32 cur;

    for (i = 0; (cur = D_00358F00[i].id) != 999; i++) {
        if (id == cur) {
            r = i;
            break;
        }
    }
    return r;
}

/* The animated cursor: the next 32-pixel frame of picture 5. */
void get_single_cursor_frame(void) {
    SglPicture pic;

    pic.tex = 5;
    pic.u = D_0023C268->anim;
    pic.v = 0;
    pic.w = 0x20;
    pic.h = 0x20;
    draw_single_sprites_one_picture(D_0083A898, &pic, 1, 0xFF804000, 0);
    draw_single_sprites(D_0083A880, 2, 0xFFFFFFFF, 0);
    D_0023C268->anim = (D_0023C268->anim + 1) & 0x1F;
}
