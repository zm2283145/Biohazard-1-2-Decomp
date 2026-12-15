// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | menus > inventory map and files > files_and_map_4.c */
/* GAME.BIN: the game's object pools. Most are an array of objects, a table of pointers to them and
   three counters (in use, free, and a third) that start empty. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

/* A 2D sprite (12 bytes): its picture (D_006FE570), or (kind not 0) a plain box. */
typedef struct {
    s16 id;             /* 0x0: in D_006FE570 */
    s8 kind;            /* 0x2: 0 a picture, else a box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Sprite2;

/* A picture: its texture (D_00720BE0's table at 0x32D4) and where in it. */
typedef struct {
    s32 tex;
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} SpritePic;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SpriteBox;

#ifdef VERSION_F2
extern u8 D_00476DD0[0x8800];
#else
extern u8 D_00476DD0[0x8700];
#endif
extern u8 D_00720BE0[0x3444];
extern u8 D_00720BF0[];
extern u8 D_00723D28[];
extern u8 D_00720890[];
extern u8 D_00720910[];
extern u8 D_00720790[];
extern u8 *D_0023BFB8;
extern u8 D_00724030[0x200];
extern s32 D_00723EE0[];
extern u8 D_00723EE4[];
extern SpritePic D_006FE570[];
extern u8 D_00723F95[];
extern u8 (*D_006FFEB0[])(DrawObjFull *o, s32 a);
extern u8 D_0048C000[];
void *memcpy(void *d, const void *s, u32 n);
void emit_textured_sprite_from_desc(SpriteQuad *q);
void net_flps0004(SpriteBox *b);
void register_unique_render_callback_up(void (*fn)(void));
void registered_ui_render_callback_acquire(void);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void func_006AB960(char *text, void *a);

/* Clears a work area and resets the pointers and flags of the first player's state. */
void func_006AC300(void) {
    memset(D_00720BE0, 0, sizeof(D_00720BE0));
    D_00720890[0] = 0;
    D_0048BF60.unk63 = 1;
    D_0048BF60.unkBC = 1;
    D_0023BFBC = D_00720BF0;
    D_0023BFB8 = D_00723D28;
    D_00720910[0] = 0;
    D_00720790[0] = 0;
}

/* Clears the scene text counter and its first byte. */
void clear_scene_text_counter_and_first_byte_candidate(void) {
    D_00723EE0[0] = 0;
    D_00723EE4[0] = 0;
}

/* Once: set_item_message_cache_control_word_when_allocated_candidate 1 and the per-frame hook registered_ui_render_callback_acquire. */
void enable_shared_ui_render_callback_once(void) {
    if (D_00723F95[0] == 0) {
        set_item_message_cache_control_word_when_allocated_candidate(1);
        D_00723F95[0] = 1;
        register_unique_render_callback_up(registered_ui_render_callback_acquire);
    }
}

#pragma push

#pragma optimize_for_size off

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Draws n sprites in color. */
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(Sprite2 *s, s32 n, u32 color) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    u32 tex;
    SpriteBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    SpritePic *d;
    s32 i;

    /* the original's loop jumps to its test first (a goto loop, not a rotated while) */
    i = 0;
    goto test;
loop: {
    if (s->kind == 0) {
        d = &D_006FE570[s->id];
        tex = ((u32 *)D_00720BE0)[d->tex + 0x32D4 / 4];
        qp = &q;
        if (tex != 0) {
            publish_combined_render_mode(4, 5);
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
        b.x0 = s->x;
        b.y0 = s->y;
        b.x1 = b.x0 + s->w;
        b.y1 = b.y0 + s->h;
        b.color = color;
        net_flps0004(&b);
    }
    i++;
    s++;
}
test:
    if (i < n) {
        goto loop;
    }
}

#pragma pop

/* Runs handler i for o; an item event it left (unkD92) is passed on (serialize_actor_state_message_candidate 7) and
   cleared. Returns the handler's result. */
u8 dispatch_actor_context_callback(s32 i, DrawObjFull *o, s32 a) {
    u8 r = D_006FFEB0[i](o, a);

    if (o->unkD92 != 0) {
        serialize_actor_state_message_candidate(o, 7);
        o->unkD92 = 0;
    }
    return r;
}

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/files_and_map_f2.c. */
/* For our own player: item event 0x80 and D_0048C000 set. */
void mark_selected_actor_context_notification(DrawObjFull *o) {
    if ((u8 *)o == &D_00476DD0[D_0048BF60.unk1D * 0x10E0]) {
        o->unkD92 |= 0x80;
        D_0048C000[0] = 1;
    }
}

/* Clears the pool of 64 position records. */
void clear_sixty_four_position_record_pool_candidate(void) {
    memset(D_00724030, 0, sizeof(D_00724030));
}

/* Keeps v (scaled down by D_00306590.unkC) and 0x80 bytes of text from src, ending it with 0. */
void copy_fixed_scene_text_and_set_clock_scaled_counter_candidate(void *src, s32 v) {
    D_00723EE0[0] = v >> D_00306590.unkC;
    memcpy(D_00723EE4, src, 0x80);
    D_00723EE4[0x7F] = 0;
}

/* The record of D_0023BFC4's four whose first byte is id; NULL when none (or no records). */
u8 *find_four_entry_scene_record_by_first_byte_candidate(u8 id) {
    u8 *p = D_0023BFC4;
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; p += 0x1084, i++) {
        if (*p == id) {
            return p;
        }
    }
    return NULL;
}

#ifdef VERSION_F2
void decode_ff_xor_message_string(char *text, void *a);
#endif
/* func_006AB960 with a and the text src[from..to) as a string. */
void func_006B6330(void *a, u8 *src, s32 from, s32 to) {
    char buf[0x100];
    s32 n = to - from;

    memcpy(buf, src + from, n);
    buf[n] = 0;
#ifdef VERSION_F2
    decode_ff_xor_message_string(buf, a);
#else
    func_006AB960(buf, a);
#endif
}

/* Clears bit 0x80 of the first of D_00724030's 0x40 entries that has it with id in its byte
   1. */
void deactivate_first_position_record(s32 id) {
    u8 *e = D_00724030;
    s32 i;

    for (i = 0; i < 64; i++, e += 8) {
        if ((e[0] & 0x80) && e[1] == id) {
            e[0] &= 0x7F;
            return;
        }
    }
}
