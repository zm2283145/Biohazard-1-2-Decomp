// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | menus > inventory map and files > files_and_map_4.c */
/* The menu's state setup, its sprite drawing and item action dispatch, and the pool of position records (where the
   other players were last seen, for the map). */

#include "ver.h"
#include "common.h"
#include "menu_ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "message.h"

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
extern u8 gPlayers[0x8800];
#else
extern u8 gPlayers[0x8700];
#endif
extern u8 D_00720BE0[MENU_AT(0x3444) + INVCELL_EXTRA]; /* the regional state ends with one more cell's extra bytes */
extern u8 D_00720BF0[];
extern u8 D_00723D28[];
extern u8 D_00720890[];
extern u8 D_00720910[];
extern u8 D_00720790[];
extern u8 *gMapDefinition;
extern u8 gPositionRecords[0x200];
extern s32 D_00723EE0[];
extern u8 D_00723EE4[];
extern SpritePic D_006FE570[];
extern u8 D_00723F95[];
extern u8 (*D_006FFEB0[])(DrawObjFull *o, s32 a);
extern u8 D_0048C000[];
void *memcpy(void *d, const void *s, u32 n);
s32 Sprite2D_DrawTexRectScreen();
s32 Sprite2D_DrawRectScreen();
void register_unique_render_callback_up(void (*fn)(void));
void draw_menu_page(void);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void String_CopyInverted();

#ifndef VERSION_F2
s32 func_005C2370();

s32 handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate();

s32 sequence_selected_resource_pre_action_then_actor_substate_three_e_candidate();
void handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate();
#endif
s32 func_005C35C0();
s32 start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate();
void sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate();
#ifdef VERSION_F2
s32 func_005C6CD0();

s32 func_005C6DD0();
void func_005C7120();
void func_005C79B0();
#endif

#ifdef VERSION_F2
u8 (*D_006FFEB0[8])(Character *o, s32 a) = {
    (u8 (*)(Character *o, s32 a))func_005C6CD0,
    (u8 (*)(Character *o, s32 a))start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate,
    (u8 (*)(Character *o, s32 a))func_005C6DD0, (u8 (*)(Character *o, s32 a))func_005C7120,
    (u8 (*)(Character *o, s32 a))func_005C79B0, (u8 (*)(Character *o, s32 a))func_005C35C0,
    (u8 (*)(Character *o, s32 a))sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate,
    NULL,
};
#else
u8 (*D_006FFEB0[8])(Character *o, s32 a) = {
    (u8 (*)(Character *o, s32 a))func_005C2370,
    (u8 (*)(Character *o, s32 a))start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate,
    (u8 (*)(Character *o, s32 a))handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate,
    (u8 (*)(Character *o, s32 a))sequence_selected_resource_pre_action_then_actor_substate_three_e_candidate,
    (u8 (*)(Character *o, s32 a))handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate,
    (u8 (*)(Character *o, s32 a))func_005C35C0,
    (u8 (*)(Character *o, s32 a))sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate,
    NULL,
};
#endif

/* Clears a work area and resets the pointers and flags of the first player's state.
   Both games. */
void init_in_game_menu(void) {
    memset(D_00720BE0, 0, sizeof(D_00720BE0));
    D_00720890[0] = 0;
    gGame.unk63 = 1;
    gGame.unkBC = 1;
    D_0023BFBC = (UiScreen *)D_00720BF0;
    gMapDefinition = D_00723D28;
    D_00720910[0] = 0;
    D_00720790[0] = 0;
}

/* Clears the scene text counter and its first byte.
   Both games. */
void clear_item_message(void) {
    D_00723EE0[0] = 0;
    D_00723EE4[0] = 0;
}

/* Once: set_item_icon_drawing 1 and the per-frame hook draw_menu_page.
   Both games. */
void register_menu_draw(void) {
    if (D_00723F95[0] == 0) {
        set_item_icon_drawing(1);
        D_00723F95[0] = 1;
        register_unique_render_callback_up(draw_menu_page);
    }
}

#pragma push

#pragma optimize_for_size off

/* Draws n sprites in color.
   Both games. */
void draw_ui_sprites(Sprite2 *s, s32 n, u32 color) {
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
        tex = ((u32 *)D_00720BE0)[d->tex + MENU_AT(0x32D4) / 4];
        qp = &q;
        if (tex != 0) {
            set_blend_mode(4, 5);
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
            flSetRenderState(0x63, 0);
#else
            flSetRenderState(0x63, 0x10000);
#endif
            flSetRenderState(0x6C, 0);
            flReloadTexture(1, &tex);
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
            Sprite2D_DrawTexRectScreen(qp);
        }
    } else {
        b.x0 = s->x;
        b.y0 = s->y;
        b.x1 = b.x0 + s->w;
        b.y1 = b.y0 + s->h;
        b.color = color;
        Sprite2D_DrawRectScreen(&b);
    }
    i++;
    s++;
}
test:
    if (i < n) {
        goto loop;
    }
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    /* File 2 and SLES_515.89 turn state 0x63 back on once, after the sprites. */
    flSetRenderState(0x63, 0x10000);
#endif
}

#pragma pop

/* Runs handler i for o; an item event it left (unkD92) is passed on (serialize_actor_state_message_candidate 7) and
   cleared. Returns the handler's result.
   Both games. */
u8 run_item_action_handler(s32 i, DrawObjFull *o, s32 a) {
    u8 r = D_006FFEB0[i](o, a);

    if (o->itemEvents != 0) {
        serialize_actor_state_message_candidate(o, 7);
        o->itemEvents = 0;
    }
    return r;
}

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/files_and_map_f2.c. */
/* For our own player: item event 0x80 and D_0048C000 set.
   File 1 only. */
void mark_own_items_changed(DrawObjFull *o) {
    if ((u8 *)o == &gPlayers[gGame.playerNo * CHARACTER_SIZE]) {
        o->itemEvents |= 0x80;
        D_0048C000[0] = 1;
    }
}

/* Clears the pool of 64 position records.
   File 1 only. */
void clear_position_records(void) {
    memset(gPositionRecords, 0, sizeof(gPositionRecords));
}

/* Keeps v (scaled down by gOptions.unkC) and 0x80 bytes of text from src, ending it with 0.
   Both games. */
void set_item_message(void *src, s32 v) {
    D_00723EE0[0] = v >> gOptions.halfRate;
    memcpy(D_00723EE4, src, 0x80);
    D_00723EE4[0x7F] = 0;
}

/* The record of D_0023BFC4's four whose first byte is id; NULL when none (or no records).
   Both games. */
u8 *find_room_message_block(u8 id) {
    u8 *p = D_0023BFC4;
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; p += MSGBLOCK_SIZE, i++) {
        if (*p == id) {
            return p;
        }
    }
    return NULL;
}

#ifdef VERSION_F2
void decode_ff_xor_message_string(char *text, void *a);
#endif
/* String_CopyInverted with a and the text src[from..to) as a string.
   Both games. */
void decode_message_text_range(void *a, u8 *src, s32 from, s32 to) {
    char buf[0x100];
    s32 n = to - from;

    memcpy(buf, src + from, n);
    buf[n] = 0;
#ifdef VERSION_F2
    decode_ff_xor_message_string(buf, a);
#else
    String_CopyInverted(buf, a);
#endif
}

extern s32 D_00360010[];
extern char D_0070DBB8[];   /* the "same time" marker in Japanese */
extern char D_0070DBC8[];   /* a bar before the text */
char *strchr(const char *s, s32 c);

/* Like set_window_text_en for the Japanese text: the text after the marker line gets a bar in front of it.
   Both games. */
void set_window_text_jp(TextWindow *window, char *id) {
    char text[0x80];
    char line[0x80];
    char *eol;
    char *rest;

#ifdef VERSION_F2
    decode_ff_xor_message_string(id, text);
#else
    String_CopyInverted(id, text);
#endif
    if (gEventFlagOwners[D_00360010[0]] == gGamePlayerNo[0] + 1) {
        strcpy(line, text);
        eol = strchr(line, 0xA);
        if (eol != NULL) {
            *eol = 0;
            if (strcmp(line, D_0070DBB8) == 0) {
                rest = strchr(text, 0xA) + 1;
                sprintf(window->text, D_0070DBC8, rest);
                return;
            }
        }
    }
    strcpy(window->text, text);
}

/* Clears bit 0x80 of the first of gPositionRecords's 0x40 entries that has it with id in its byte
   1.
   Both games. */
void deactivate_first_position_record(s32 id) {
    u8 *e = gPositionRecords;
    s32 i;

    for (i = 0; i < 64; i++, e += 8) {
        if ((e[0] & 0x80) && e[1] == id) {
            e[0] &= 0x7F;
            return;
        }
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
char D_0070DBB8[] = "\201b\201@\223\257\216\236\215\217";

char D_0070DBC8[] = "\201b%s";
#endif
