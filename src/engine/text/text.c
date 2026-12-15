/* BOTH GAMES | engine > text > text.c */
/* Text tables: the title menus, the save files' descriptions, item names from the event list. */
#include "common.h"
#include "sce.h"
#include "options.h"

extern u8 *D_00306654[];
extern char D_00308E30[];

extern char *D_00217870[];          /* menu labels */
extern char *D_002177F0[];
extern char *D_00217830[];
extern char **D_00217900[];         /* description lines of each save file */
extern char *D_0023A078[2];
extern u8 *D_00306650[];            /* (Options) the event list (evelist.dat) */
extern char D_00308F30[];           /* converted text */

extern char *D_002180F0[90];        /* the extra characters' names */

#ifdef VERSION_F2
#define LANGUAGE D_00306590.unk3D
extern char **D_0021ECC0[];         /* per language: the extra characters' names */
#endif

extern char *D_002176F0[];

/* The event list's text is stored inverted: dst = each byte of src xor 0xFF, up to its end. */
void decode_ff_xor_message_string(u8 *src, char *dst) {
    s32 n = strlen((char *)src);
    s32 i;
    s32 c;

    for (i = 0; i < n; i++) {
        if ((c = *(s8 *)src) == 0) {
            break;
        }
        *dst = c ^ 0xFF;
        src++;
        dst++;
    }
    *dst = 0;
}

#ifdef VERSION_F2
extern char **D_0021EBE0[];         /* per language: menu labels */

/* Returns the label for game mode or difficulty number n, in the current language. */
char *get_mode_and_difficulty_label(s32 n) {
    return D_0021EBE0[LANGUAGE][n];
}
#else
/* Returns the label for game mode or difficulty number n. */
char *get_mode_and_difficulty_label(s32 n) {
    return D_00217870[n];
}
#endif

#ifdef VERSION_F2
extern char **D_0021EB60[];         /* per language: the two strings */

/* Returns the yes/no label n, in the current language; n is not range-checked. */
char *get_plain_yes_no_label_unchecked(s32 n) {
    return D_0021EB60[LANGUAGE][n];
}
#else
extern char *D_00239FF8[2];

/* Returns the yes/no label n; n is not range-checked. */
char *get_plain_yes_no_label_unchecked(s32 n) {
    return D_00239FF8[n];
}
#endif

/* Returns the default name of playable character n; n is not range-checked. */
char *get_default_character_name_unchecked(s32 n) {
    return D_00217830[n];
}

/* Returns the list of story text lines for scenario file number file. */
char **get_scenario_story_lines(s32 file) {
    return D_00217900[file];
}

/* Returns heading text number n of the results screen. */
char *get_results_heading_group(s32 n) {
    return D_0023A078[n];
}

/* An item's name: entry `item` of file `file` in the event list, converted for the font. */
char *decode_event_list_text(s32 file, s32 item) {
    u8 *p = D_00306650[0];

    if (p == NULL) {
        return NULL;
    }
    p += file * 0x1000;
    p += item * 0x40;
    decode_ff_xor_message_string(p, D_00308F30);
    return D_00308F30;
}

/* Save description n's name (D_00306654 + n * 0x108 + 4), converted into D_00308E30. */
char *decode_special_item_text(s32 n) {
    if (D_00306654[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(D_00306654[0] + n * 0x108 + 4, D_00308E30);
    return D_00308E30;
}

/* Returns the alternate name of character n, or NULL when n is out of range (90 names, 93 in File 2). */
char *get_alternate_character_name(s32 n) {
#ifdef VERSION_F2
    if (n < 0 || n >= 93) {
        return NULL;
    }
    return D_0021ECC0[LANGUAGE][n];
#else
    if (n < 0 || n >= 90) {
        return NULL;
    }
    return D_002180F0[n];
#endif
}

#ifdef VERSION_F2
extern char **D_0021EAE0[];         /* per language */
extern char **D_0021EB20[];
extern char **D_0021EBC0[];

/* Returns the on-screen prompt for interaction id, in the current language. */
char *get_interaction_prompt_string(s32 id) {
    return D_0021EAE0[LANGUAGE][id];
}

/* Returns the help text of inventory action n; n is not range-checked. */
char *get_inventory_action_help_text_unchecked(s32 n) {
    return D_0021EB20[LANGUAGE][n];
}

/* Returns entry n of the second table of default character names. */
char *get_default_char_name_table_2(s32 n) {
    return D_0021EBC0[LANGUAGE][n];
}
#else
extern char *D_00217780[];
extern char *D_00217850[];

/* Returns the on-screen prompt for interaction id. */
char *get_interaction_prompt_string(s32 id) {
    return D_002176F0[id];
}

/* Returns the help text of inventory action n; n is not range-checked. */
char *get_inventory_action_help_text_unchecked(s32 n) {
    return D_00217780[n];
}

/* Returns entry n of the second table of default character names. */
char *get_default_char_name_table_2(s32 n) {
    return D_00217850[n];
}
#endif

/* Returns the label of inventory menu entry n. */
char *get_inventory_menu_label(s32 n) {
    return D_002177F0[n];
}

#ifdef VERSION_F2
/* File 2's per-language string tables, one getter each: entry n of the current language's table. */
extern char **D_0021EB00[];
extern char **D_0021EB40[];
extern char **D_0021EB80[];
extern char **D_0021EBA0[];
extern char **D_0021EC00[];
extern char **D_0021ED00[];
extern char **D_0021ED20[];
extern char **D_0021F020[];
extern char **D_0021F040[];
extern char **f2_D_0021F080[];
extern char **D_0021ECE0[];

/* Returns string n of the current language's text table at 0x21EB00. */
char *get_language_text(s32 n) {
    return D_0021EB00[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21EB40. */
char *func_001C1740(s32 n) {
    return D_0021EB40[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21EB80. */
char *func_001C17A0(s32 n) {
    return D_0021EB80[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21EBA0. */
char *func_001C17D0(s32 n) {
    return D_0021EBA0[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21EC00. */
char *func_001C1A40(s32 n) {
    return D_0021EC00[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21ED00. */
char *func_001C1A70(s32 n) {
    return D_0021ED00[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21ED20. */
char *func_001C1AA0(s32 n) {
    return D_0021ED20[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21F020. */
char *func_001C1EC0(s32 n) {
    return D_0021F020[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21F040. */
char *func_001C1EF0(s32 n) {
    return D_0021F040[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21F080. */
char *func_001C1F40(s32 n) {
    return f2_D_0021F080[LANGUAGE][n];
}

/* The same, for the 93 numbered entries; NULL for a number outside them. */
char *func_001C1850(s32 n) {
    if (n < 0 || n >= 93) {
        return NULL;
    }
    return D_0021ECE0[LANGUAGE][n];
}

#ifdef NON_MATCHING   /* 6 words differ: the table and the index take each other's registers (a0, a1) */
/* A numbered entry's place in the text table, by id; the list ends at id 999. */
typedef struct {
    u16 id;
    u16 unk2[5];
} NumberedTextId;

extern NumberedTextId D_35A080[];
extern char *D_00249550;

/* The string for number: kind's own line when number is 0, else the numbered entry listed under number - 1. */
char *func_001C18D0(s32 kind, u16 number) {
    u16 i;
    u16 found = 999;
    s32 want;
    NumberedTextId *list;

    if (number == 0) {
        return func_001C17D0((s8)kind);
    }
    want = number - 1;
    for (i = 0, list = D_35A080; list[i].id != 999; i++) {
        if (want == list[i].id) {
            found = i;
            break;
        }
    }
    if (found != 999) {
        return func_001C1850(found);
    }
    return D_00249550;
}
#endif
#endif
