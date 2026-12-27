/* BOTH GAMES | game > not sorted yet > not_sorted_yet_15.c */
/* GAME.BIN: setting up a game from what the select screens chose (gBootInfo). */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    s8 index;           /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02 */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    f32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C */
    s16 hpMax;          /* 0x1E */
    u8 unk20;
    u8 unk21;
    u8 room;            /* 0x22 */
    u8 unk23[3];
    u8 unk26;           /* 0x26 */
    s8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F[10];       /* 0x2F */
    s8 unk39;
    s8 unk3A;
    u8 unk3B;
    s16 unk3C;          /* 0x3C */
    u8 unk3E[2];
    s8 unk40;           /* 0x40 */
    u8 unk41;
    s8 unk42;           /* 0x42 */
    u8 unk43;
    u8 unk44;
    s8 unk45;
    u8 unk46;
    u8 unk47;
    u8 unk48[6];        /* 0x48 */
    u8 unk4E[6];        /* 0x4E */
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57[3];        /* 0x57 */
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E[2];
} EnemySlot;            /* 0x60 */

/* Which loaded enemy model set (2) holds a type, and its index per room. */
/* The scene data (D_0048AC10) as this file reads it: the two set types are at 0xDA0 (D_0048B9B0). */
extern struct {
    u8 pad[0xDA0];
    u16 types[2];
} D_0048AC10;

/* The room's items, then (offline, with the start option's bit 0) the ones left alone get
   unk24 = 1. */

/* A job as initialize_confirmation_selection_and_register_draw_callback_candidate sees it. */
typedef struct {
    u8 unk0[4];
    s8 result;          /* 0x04 */
    u8 unk5[0xC - 0x5];
    s16 side;           /* 0x0C */
    u8 unkE[2];
    s16 timer;          /* 0x10 */
} SideJob;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SpriteBox;
extern EnemySlot gEnemySets[0x100];
extern u16 D_0048B7B0[2][0x80];

/* Ten message strings (D_006D5F20's ids) copied out, at most 38 characters each. */
extern u16 D_006D5F20[];

extern char *D_0070E280[10];
/* SLES_515.89 and the US discs of File 1 keep 0x40 bytes for each prompt, where the others keep 0x28. */
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
#define PROMPT_SIZE 0x40
#else
#define PROMPT_SIZE 0x28
#endif
extern char D_0070E2B0[10][PROMPT_SIZE];
extern s32 gMenuPad[];        /* buttons pressed */
extern s32 gJobHooks[];        /* (the job hooks: hook 0's first word) */
char *get_interaction_prompt_string(s32 id);
u32 strlen(const char *s);
void display_at_most_two_indexed_resource(s32 msg, u16 color, s32 mode);
void display_two_cached_confirmation_strings(u16 color);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);
void draw_choice_cursor();
void Job_Hook(s32 a, SideJob *j, void (*fn)(SideJob *j));
void play_bank_sound_default(s32 id, s32 bank);
void route_six_byte_type_six_two_argument(u8 i, s8 v);
s32 Sprite2D_DrawRectScreen();

/* Returns the value for a room from the table of the first matching type, or 0xFFFF when none matches.
   Both games. */
u16 lookup_halfword_from_one_two_matching(s8 type, s16 room) {
    s8 i;

    for (i = 0; i < VER(2, 3); i++) {
        if (type == D_0048AC10.types[i]) {
            return D_0048B7B0[i][room];
        }
    }
    return 0xFFFF;
}

/* Copies ten of the interaction prompt strings into bounded slots, cutting each to 38 characters.
   Both games. */
void cache_ten_localized_resource_strings_in_bounded_slots_candidate(void) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    s32 j;    /* match: the PAL and US registers come out with j and n the other way round */
    s32 i;
    char *src;
    s32 n;
#else
    s32 n;
    s32 i;
    char *src;
    s32 j;
#endif
    char *dst;

    for (i = 0; i < VER(10, 0xB); i++) {
        src = get_interaction_prompt_string(D_006D5F20[i]);
        n = strlen(src);
        if (n >= PROMPT_SIZE - 1) {
            n = PROMPT_SIZE - 2;
        }
        dst = D_0070E2B0[i];
        D_0070E280[i] = dst;
        for (j = 0; j < n; j++) {
            *dst++ = *src++;
        }
        *dst = 0;
    }
}

/* display_at_most_two_indexed_resource in mode 0.
   Both games. */
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color) {
    display_at_most_two_indexed_resource(msg, color, 0);
}

/* display_at_most_two_indexed_resource in mode 0, then display_two_cached_confirmation_strings.
   Both games. */
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color) {
    display_at_most_two_indexed_resource(msg, color, 0);
    display_two_cached_confirmation_strings(color);
}

/* Draws the first one or two of n text lines at x, y (the second 0x16 lower) in color.
   Both games. */
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(u8 **lines, u16 color, u8 n, s32 x, s32 y) {
    if (n--) {
        create_text_message_unless_suppressed(0, x, y, color, 0x18, lines[0]);
        if (n) {
            create_text_message_unless_suppressed(0, x, y + 0x16, color, 0x18, lines[1]);
        }
    }
}

/* Shows side's message lines (D_0070E280: both marked 0x37) for 15 frames, run by draw_choice_cursor.
   Both games. */
void initialize_confirmation_selection_and_register_draw_callback_candidate(SideJob *j, s8 side) {
    j->side = side;
    j->timer = 0xF;
    D_0070E280[side][2] = 0x37;
    D_0070E280[side ^ 1][2] = 0x37;
    Job_Hook(0, j, draw_choice_cursor);
}

/* The yes/no choice of job j: after its timer, up and down (or the 0x10 button) pick a side,
   with a sound; the 0x20 button takes it (yes for side 0, else no). Returns the result.
   Both games. */
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(SideJob *j, s8 yes, s8 no) {
    u8 old;

    if (j->timer != 0) {
        j->timer--;
        return j->result;
    }
    old = j->side;
    if (*(s32 *)gGame.unkC0 & 0x20) {
        if (j->side == 0) {
            j->result = yes;
        } else {
            j->result = no;
        }
        play_bank_sound_default(0xC, 0);
    } else {
        if (*(s32 *)gGame.unkC0 & 0x10) {
            j->side = 1;
        } else if (gMenuPad[0] & 8) {
            j->side = 1;
        } else if (gMenuPad[0] & 4) {
            j->side = 0;
        }
        if (j->side != old) {
            play_bank_sound_default(0xB, 0);
        }
    }
    gJobHooks[0] = 1;
    Job_Hook(0, j, draw_choice_cursor);
    return j->result;
}

/* The enemy of group (its number sub in it): unk2E = v, told on.
   File 1 only. */
void set_first_matching_record2e_and_emit(u8 group, u8 sub, s8 v) {
    s16 i;
    EnemySlot *s = gEnemySets;

    for (i = 0; i < gGame.enemySetCount; i++, s++) {
        if (s->unk4 == group && s->unk2D == sub) {
            s->unk2E = v;
            route_six_byte_type_six_two_argument(i, v);
            return;
        }
    }
}

/* Draws the two lines D_0070E280[0] and [1] at (0x188, 0x198) and (0x1D0, 0x198) in color.
   Both games. */
void display_two_cached_confirmation_strings(u16 color) {
    create_text_message_unless_suppressed(0, 0x188, 0x198, color, 0x18, (u8 *)D_0070E280[0]);
    create_text_message_unless_suppressed(0, 0x1D0, 0x198, color, 0x18, (u8 *)D_0070E280[1]);
}

/* How wide a cell of the box below is. SLES_515.89 draws them half as wide. */
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
#define GRID_CELL_WIDTH 12
#else
#define GRID_CELL_WIDTH 24
#endif

/* Draws a box in color round w by h cells of 24 at x, y.
   Both games. */
void emit_grid_sized_rectangle_from_signed_coordinates_candidate(s16 x, s16 y, s16 w, s16 h, u32 color) {
    SpriteBox b;

    b.x0 = x - 3;
    b.y0 = y - 1;
    b.x1 = x + w * GRID_CELL_WIDTH + 5;
    b.y1 = y + h * 24 + 3;
    b.color = color;
    Sprite2D_DrawRectScreen(&b);
}

#ifdef VERSION_F2
u16 D_006D5F20[12] = {
    3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 34, 0,
};
#else
u16 D_006D5F20[10] = {
    3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
};
#endif
