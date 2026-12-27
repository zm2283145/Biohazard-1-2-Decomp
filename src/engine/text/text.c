/* BOTH GAMES | engine > text > text.c */
/* The game's text strings, each fetched by number through a small getter: menu labels, the default names of the
   characters, the prompts and help texts of the inventory, the story text of each scenario, and the item and save
   descriptions read from the event list file (stored with every byte inverted). File 2 keeps one table per language
   and picks the player's language from the options. */
#include "common.h"
#include "sce.h"
#include "options.h"

extern u8 *D_00306654[];
extern char D_00308E30[];

extern char *D_00217870[];          /* menu labels */
extern char *D_002177F0[];
extern char *D_00217830[];
extern char **D_00217900[];         /* description lines of each save file */
extern char **D_0023A078[2];
extern u8 *D_00306650[];            /* (Options) the event list (evelist.dat) */
extern char D_00308F30[];           /* converted text */

extern char *D_002180F0[90];        /* the extra characters' names */

#ifdef VERSION_F2
#define LANGUAGE gOptions.unk3D
extern char **D_0021ECC0[];         /* per language: the extra characters' names */
#endif

#ifdef VERSION_F1_PAL
extern char **gExtraNamesByLanguage[];  /* per language: the extra characters' names */
#endif

extern char *D_002176F0[];

/* The event list's text is stored inverted: dst = each byte of src xor 0xFF, up to its end.
   Both games. */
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

/* Returns the label for game mode or difficulty number n, in the current language.
   File 2 only. */
char *get_mode_and_difficulty_label(s32 n) {
    return D_0021EBE0[LANGUAGE][n];
}
#else
/* Returns the label for game mode or difficulty number n.
   File 1 only. */
char *get_mode_and_difficulty_label(s32 n) {
    return D_00217870[n];
}
#endif

#ifdef VERSION_F2
extern char **D_0021EB60[];         /* per language: the two strings */

/* Returns the yes/no label n, in the current language; n is not range-checked.
   File 2 only. */
char *get_plain_yes_no_label_unchecked(s32 n) {
    return D_0021EB60[LANGUAGE][n];
}
#else
extern char *D_00239FF8[2];

/* Returns the yes/no label n; n is not range-checked.
   File 1 only. */
char *get_plain_yes_no_label_unchecked(s32 n) {
    return D_00239FF8[n];
}
#endif

#ifdef VERSION_F2
extern char **D_0021EBA0[];         /* per language: the characters' default names */

/* Returns the default name of playable character n, in the current language; n is not range-checked.
   File 2 only. */
char *get_default_character_name_unchecked(s32 n) {
    return D_0021EBA0[LANGUAGE][n];
}
#else
/* Returns the default name of playable character n; n is not range-checked.
   File 1 only. */
char *get_default_character_name_unchecked(s32 n) {
    return D_00217830[n];
}
#endif

/* Returns the list of description lines of scenario file number file, which the title screen shows.
   File 1 only. */
char **get_scenario_description_lines(s32 file) {
    return D_00217900[file];
}

#ifdef VERSION_F2
extern char ***D_0021ED00[];        /* per language: the results screen's heading groups */

/* Returns heading group n of the results screen (a list of strings), in the current language.
   File 2 only. */
char **get_results_heading_group(s32 n) {
    return D_0021ED00[LANGUAGE][n];
}
#else
/* Returns heading group n of the results screen (a list of strings).
   File 1 only. */
char **get_results_heading_group(s32 n) {
    return D_0023A078[n];
}
#endif

/* Returns the name of entry item of file file in the event list, converted for the font; NULL when the list is not
   loaded.
   Both games. */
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

/* The size of one description in the list file. */
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
#define DESCRIPTION_SIZE 0x100
#else
#define DESCRIPTION_SIZE 0x108
#endif

/* Returns the name of description number n, read from the description list file and converted for the font; NULL
   when that file is not loaded. The collection's record page lists the descriptions that were found.
   File 1 only. */
char *decode_description_name(s32 n) {
    if (D_00306654[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(D_00306654[0] + n * DESCRIPTION_SIZE + 4, D_00308E30);
    return D_00308E30;
}

/* Returns the alternate name of character n, or NULL when n is out of range (90 names, 93 in File 2).
   Both games. */
char *get_alternate_character_name(s32 n) {
#ifdef VERSION_F2
    if (n < 0 || n >= 93) {
        return NULL;
    }
    return D_0021ECC0[LANGUAGE][n];
#elif defined(VERSION_F1_PAL)
    if (n < 0 || n >= 90) {
        return NULL;
    }
    return gExtraNamesByLanguage[gOptions.language][n];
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

/* Returns the on-screen prompt for interaction id, in the current language.
   File 2 only. */
char *get_interaction_prompt_string(s32 id) {
    return D_0021EAE0[LANGUAGE][id];
}

/* Returns the help text of inventory action n; n is not range-checked.
   File 2 only. */
char *get_inventory_action_help_text_unchecked(s32 n) {
    return D_0021EB20[LANGUAGE][n];
}

/* Returns the name of scenario n (the scenario names the lobby and the results screen show).
   File 2 only. */
char *get_scenario_name(s32 n) {
    return D_0021EBC0[LANGUAGE][n];
}
#else
extern char *D_00217780[];
extern char *D_00217850[];

/* Returns the on-screen prompt for interaction id.
   File 1 only. */
char *get_interaction_prompt_string(s32 id) {
    return D_002176F0[id];
}

/* Returns the help text of inventory action n; n is not range-checked.
   File 1 only. */
char *get_inventory_action_help_text_unchecked(s32 n) {
    return D_00217780[n];
}

/* Returns entry n of the second table of default character names.
   File 1 only. */
char *get_scenario_name(s32 n) {
    return D_00217850[n];
}
#endif

#ifdef VERSION_F2
extern char **D_0021EB40[];         /* per language: the inventory menu's labels */

/* Returns the label of inventory menu entry n, in the current language.
   File 2 only. */
char *get_inventory_menu_label(s32 n) {
    return D_0021EB40[LANGUAGE][n];
}
#else
/* Returns the label of inventory menu entry n.
   File 1 only. */
char *get_inventory_menu_label(s32 n) {
    return D_002177F0[n];
}
#endif

#ifdef VERSION_F2
/* File 2's per-language string tables, one getter each: entry n of the current language's table. */
extern char **D_0021EB00[];
extern char **D_0021EB80[];
extern char **D_0021EC00[];
extern char **D_0021ED20[];
extern char **D_0021F020[];
extern char **D_0021F040[];
extern char **f2_D_0021F080[];
extern char **D_0021ECE0[];

/* Returns string n of the current language's text table at 0x21EB00. File 2 only.
   File 2 only. */
char *get_language_text(s32 n) {
    return D_0021EB00[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21EB80. File 2 only.
   File 2 only. */
char *func_001C17A0(s32 n) {
    return D_0021EB80[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21EC00. File 2 only.
   File 2 only. */
char *func_001C1A40(s32 n) {
    return D_0021EC00[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21ED20. File 2 only.
   File 2 only. */
char *func_001C1AA0(s32 n) {
    return D_0021ED20[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21F020. File 2 only.
   File 2 only. */
char *func_001C1EC0(s32 n) {
    return D_0021F020[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21F040. File 2 only.
   File 2 only. */
char *func_001C1EF0(s32 n) {
    return D_0021F040[LANGUAGE][n];
}

/* Returns string n of the current language's text table at 0x21F080. File 2 only.
   File 2 only. */
char *func_001C1F40(s32 n) {
    return f2_D_0021F080[LANGUAGE][n];
}

/* The same, for the 93 numbered entries; NULL for a number outside them. File 2 only.
   File 2 only. */
char *func_001C1850(s32 n) {
    if (n < 0 || n >= 93) {
        return NULL;
    }
    return D_0021ECE0[LANGUAGE][n];
}

typedef struct {
    u16 id;
    u16 unk2[5];
} NumberedTextId;
extern NumberedTextId D_35A080[];
extern char *D_00249550;

char *func_001C18D0(s32 kind, u16 number) {
    u16 i;
    u16 found = 999;
    s32 want;
    s32 id;

    if (number == 0) {
        return get_default_character_name_unchecked((s8)kind);
    }
    want = number - 1;
    for (i = 0; (id = D_35A080[i].id) != 999; i++) {
        if (want == id) {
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
