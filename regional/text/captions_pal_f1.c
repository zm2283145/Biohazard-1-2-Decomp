/* PAL FILE 1 | engine > text > captions_pal_f1.c */
/* The timed captions of PAL File 1: the lines shown under a movie, in the language picked at the start. File 2 has the
   same code (load_next_timed_text and the functions after it), with its own line positions. */
#include "common.h"
#include "options.h"

/* One caption: the frames it starts and ends on, and up to two strings (-1: none). */
typedef struct {
    s32 start;          /* 0x0; negative after the last caption */
    s32 end;            /* 0x4 */
    s32 line1;          /* 0x8 */
    s32 line2;          /* 0xC */
} Caption;

typedef struct {
    s32 state;          /* 0x0: 0 off, 1 waiting for the start frame, 2 showing */
    s32 frame;          /* 0x4 */
    s8 **strings;       /* 0x8 */
    Caption *next;      /* 0xC */
    s32 start;          /* 0x10 */
    s32 end;            /* 0x14 */
    char text1[0x100];  /* 0x18 */
    char text2[0x100];  /* 0x118 */
    s32 y1;             /* 0x218 */
    s32 y2;             /* 0x21C */
} Captions;             /* 0x220 */

extern Captions gCaptions;
extern s8 **gCaptionStrings[];      /* per language */
extern Caption gCaptionTimes[];

void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 c, s32 d, void *s);

/* The event list's text is stored inverted: dst = each byte of src xor 0xFF, up to its end. */
static void decode_ff_xor_message_string(s8 *src, char *dst) {
    s32 c;

    while ((c = *src) != 0) {
        *dst = c ^ 0xFF;
        src++;
        dst++;
    }
    *dst = 0;
}

/* Loads the next caption: its two frames, its strings, and the lines' heights, which depend on how many it has. */
static void load_next_caption(Captions *m) {
    s32 n;

    m->start = m->next->start;
    m->end = m->next->end;
    m->text1[0] = 0;
    m->text2[0] = 0;
    n = 0;
    if (m->next->line1 != -1) {
        decode_ff_xor_message_string(m->strings[m->next->line1], m->text1);
        n++;
    }
    if (m->next->line2 != -1) {
        decode_ff_xor_message_string(m->strings[m->next->line2], m->text2);
        n++;
    }
    m->next++;
    switch (n) {
    case 0:
        m->y2 = 0;
        m->y1 = 0;
        break;
    case 1:
        m->y1 = 0x15C;
        m->y2 = 0;
        break;
    case 2:
        m->y1 = 0x150;
        m->y2 = m->y1 + 0x18;
        break;
    }
}

/* Clears the captions and loads the first one. */
void prepare_captions(void) {
    memset(&gCaptions, 0, sizeof(gCaptions));
    gCaptions.strings = gCaptionStrings[gOptions.language];
    gCaptions.next = gCaptionTimes;
    load_next_caption(&gCaptions);
}

/* Starts the clock of the prepared captions. */
void start_captions(void) {
    gCaptions.state = 1;
}

/* One frame: waits for the caption's start frame, shows its lines until its end frame, then loads the next one. */
void run_captions(void) {
    Captions *m = &gCaptions;

    switch (m->state) {
    case 0:
        break;
    case 1:
    wait:
        if (m->frame < m->start) {
            break;
        }
        m->state++;
    case 2:
        if (m->frame >= m->end) {
            if (m->next->start < 0) {
                m->state = 0;
                break;
            }
            load_next_caption(m);
            m->state = 1;
            goto wait;
        }
        if (m->text1[0] != 0 && m->y1 != 0) {
            create_text_message_unless_suppressed(1, 0, m->y1, 1, 0x18, m->text1);
        }
        if (m->text2[0] != 0 && m->y2 != 0) {
            create_text_message_unless_suppressed(1, 0, m->y2, 1, 0x18, m->text2);
        }
        break;
    }
    if (m->state != 0) {
        m->frame++;
    }
}

extern u8 *gMessagePack;                /* the message file in memory */
extern char *gExtraCharacterNames[];    /* per language */
extern char gNoText[];
extern char *gControllerNotice[];       /* the lines asking for a DualShock 2, in every language */

typedef struct {
    s32 offset;
    s32 count;
} PackEntry;

/* Draws the lines of entry id of the message pack; returns its table of lines, or NULL when it has none. */
s32 *create_resource_message_lines(s32 id) {
    s32 *line;
    u8 *pack = gMessagePack;
    PackEntry *e = (PackEntry *)((s32)(pack + id * 8) + 4);
    s32 *lines = NULL;
    s32 n;
    s32 i;
    s32 y;

    if (e != NULL && e->offset != 0 && (n = e->count) != 0) {
        lines = (s32 *)(pack + e->offset);
        y = 0x17C;
        line = lines;
        for (i = 0; i < n; i++) {
            if (*line != 0) {
                create_text_message_unless_suppressed(0, 0x50, y, 1, 0x18, pack + *line);
            }
            y += 28;
            line++;
        }
    }
    return lines;
}

/* Returns an empty string. */
char *get_empty_text(void) {
    gNoText[0] = 0;
    return gNoText;
}

void set_font_square_size(s32 size);
void set_active_font_packed_rgba(s32 rgba);
void set_active_font_no_shadow(s32 on);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *text);

/* Draws the notice shown while no DualShock 2 is in the first port. */
void draw_controller_notice(void) {
    char **line;
    s32 y;

    set_font_square_size(0x12);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_no_shadow(1);
    y = 0x28;
    for (line = gControllerNotice; *line != NULL; line++, y += 0x12) {
        set_active_font_cursor_xy(0x3C, y);
        draw_text_at_cursor(*line);
    }
    set_active_font_no_shadow(0);
}

/* Per-language string and table getters for PAL File 1. */
extern char **gPalInteractionPrompts[];
extern char **gPalItemRejectionTexts[];
extern char **gPalInventoryActionHelp[];
extern char **gPalInventoryMenuLabels[];
extern char **gPalYesNoLabels[];
extern char **gPalDefaultCharacterNames[];
extern char **gPalSecondCharacterNames[];
extern char **gPalCardMessageGroups[];
extern char **gPalModeAndDifficultyLabels[];
extern char **gPalScenarioDescriptions[];
extern char **gPalResultsHeadingGroups[];
extern char **gPalRefreshRateTexts[];
extern char **gPalLanguageScreenTexts[];
extern char **gPalLanguageScreenHints[];
extern char **gPalOptionsMenuTexts[];
extern char **gPalButtonActionNames[];
extern char **gPalButtonLayoutLists[];
extern char **gPalBrightnessTexts[];
extern char **gPalScreenAdjustTexts[];
extern char **gPalSoundSettingsTexts[];
extern char **gPalSaveLoadSettingsTexts[];
extern char **gPalCostumeTypeNames[];
extern char **gPalCharacterProfileTexts[];
extern char **gPalSuspendedSavePrompts[];
extern char **gPalDifficultyNames[];
extern char **gPalPartnerModeNames[];
extern char **gPalQuitGamePrompts[];
extern char **gPalInGameButtonHints[];
extern char **gPalInGameOptionsTexts[];
extern char **gPalSaveGamePrompts[];
extern char **gPalNoKeyGoalsTexts[];
extern char **gPalPlayRecordTexts[];
extern char **gPalScenarioRecordTexts[];
extern char **gPalBattleRecordTexts[];
extern char **gPalSpecialRecordTexts[];
extern char **gPalSpecialItemRecordTexts[];
extern char **gPalCollectionHeadingTexts[];
extern char **gPalPlayRecordTabNames[];
extern char **gPalScenarioHeadings[];
extern char **gPalScenarioShortNames[];
extern char **gPalViolenceWarningTexts[];
extern char **gPalTitleCopyrightTexts[];

/* Returns interaction prompt id in the current language. */
char *get_interaction_prompt_string(s32 n) {
    return gPalInteractionPrompts[gOptions.language][n];
}

/* Returns item-use rejection message id in the current language. */
char *get_item_use_rejection_text_unchecked(s32 n) {
    return gPalItemRejectionTexts[gOptions.language][n];
}

/* Returns inventory action help text n in the current language. */
char *get_inventory_action_help_text_unchecked(s32 n) {
    return gPalInventoryActionHelp[gOptions.language][n];
}

/* Returns inventory menu label n in the current language. */
char *get_inventory_menu_label(s32 n) {
    return gPalInventoryMenuLabels[gOptions.language][n];
}

/* Returns yes/no label n in the current language. */
char *get_plain_yes_no_label_unchecked(s32 n) {
    return gPalYesNoLabels[gOptions.language][n];
}

/* Returns default character name n in the current language. */
char *get_default_character_name_unchecked(s32 n) {
    return gPalDefaultCharacterNames[gOptions.language][n];
}

/* Returns entry n of the second character-name table in the current language. */
char *get_scenario_name(s32 n) {
    return gPalSecondCharacterNames[gOptions.language][n];
}

/* Returns memory-card message group id in the current language. */
char *get_card_message_group(s32 n) {
    return gPalCardMessageGroups[gOptions.language][n];
}

/* Returns mode or difficulty label n in the current language. */
char *get_mode_and_difficulty_label(s32 n) {
    return gPalModeAndDifficultyLabels[gOptions.language][n];
}

/* Returns scenario description line group n in the current language. */
char *get_scenario_description_lines(s32 n) {
    return gPalScenarioDescriptions[gOptions.language][n];
}

/* Returns results-screen heading group n in the current language. */
char *get_results_heading_group(s32 n) {
    return gPalResultsHeadingGroups[gOptions.language][n];
}

/* Returns the refresh-rate selector strings in the current language. */
char **get_refresh_rate_text(void) {
    return gPalRefreshRateTexts[gOptions.language];
}

/* Returns the language-selection labels in the current language. */
char **get_language_screen_text(void) {
    return gPalLanguageScreenTexts[gOptions.language];
}

/* Returns the language-selection prompt lines in the current language. */
char **get_language_screen_hint(void) {
    return gPalLanguageScreenHints[gOptions.language];
}

/* Returns the options menu labels in the current language. */
char **get_options_menu_text(void) {
    return gPalOptionsMenuTexts[gOptions.language];
}

/* Returns the controller button action names in the current language. */
char **get_button_action_names(void) {
    return gPalButtonActionNames[gOptions.language];
}

/* Returns the controller button layout tables in the current language. */
char **get_button_layout_lists(void) {
    return gPalButtonLayoutLists[gOptions.language];
}

/* Returns the brightness screen strings in the current language. */
char **get_brightness_screen_text(void) {
    return gPalBrightnessTexts[gOptions.language];
}

/* Returns the screen-position adjustment strings in the current language. */
char **get_screen_adjust_text(void) {
    return gPalScreenAdjustTexts[gOptions.language];
}

/* Returns the sound settings strings in the current language. */
char **get_sound_settings_text(void) {
    return gPalSoundSettingsTexts[gOptions.language];
}

/* Returns the save/load settings strings in the current language. */
char **get_save_load_settings_text(void) {
    return gPalSaveLoadSettingsTexts[gOptions.language];
}

/* Returns the character costume type labels in the current language. */
char **get_costume_type_names(void) {
    return gPalCostumeTypeNames[gOptions.language];
}

/* Returns the character select profile strings in the current language. */
char **get_character_profile_text(void) {
    return gPalCharacterProfileTexts[gOptions.language];
}

/* Returns the suspended-scenario load prompt strings in the current language. */
char **get_suspended_save_prompt_text(void) {
    return gPalSuspendedSavePrompts[gOptions.language];
}

/* Returns the difficulty level names in the current language. */
char **get_difficulty_names(void) {
    return gPalDifficultyNames[gOptions.language];
}

/* Returns the partner mode names in the current language. */
char **get_partner_mode_names(void) {
    return gPalPartnerModeNames[gOptions.language];
}

/* Returns the in-game quit confirmation strings in the current language. */
char **func_1C1D40(void) {
    return gPalQuitGamePrompts[gOptions.language];
}

/* Returns the in-game controller button hints in the current language. */
char **get_button_hint_text(void) {
    return gPalInGameButtonHints[gOptions.language];
}

/* Returns the in-game options screen labels in the current language. */
char **get_in_game_options_text(void) {
    return gPalInGameOptionsTexts[gOptions.language];
}

/* Returns the in-game save confirmation strings in the current language. */
char **func_1C1DA0(void) {
    return gPalSaveGamePrompts[gOptions.language];
}

/* Returns the empty key-goals notice in the current language. */
char **get_no_key_goals_text(void) {
    return gPalNoKeyGoalsTexts[gOptions.language];
}

/* Returns the general play-record strings in the current language. */
char **get_play_record_text(void) {
    return gPalPlayRecordTexts[gOptions.language];
}

/* Returns the scenario play-record strings in the current language. */
char **get_scenario_record_text(void) {
    return gPalScenarioRecordTexts[gOptions.language];
}

/* Returns the battle and coop play-record strings in the current language. */
char **get_battle_record_text(void) {
    return gPalBattleRecordTexts[gOptions.language];
}

/* Returns the special-achievement record strings in the current language. */
char **get_special_record_text(void) {
    return gPalSpecialRecordTexts[gOptions.language];
}

/* Returns the special-item record strings in the current language. */
char **get_special_item_text(void) {
    return gPalSpecialItemRecordTexts[gOptions.language];
}

/* Returns the collection screen heading strings in the current language. */
char **get_collection_heading_text(void) {
    return gPalCollectionHeadingTexts[gOptions.language];
}

/* Returns the play-record category tab names in the current language. */
char **get_play_record_tab_names(void) {
    return gPalPlayRecordTabNames[gOptions.language];
}

/* Returns scenario heading n in the current language. */
char *get_scenario_heading(s32 n) {
    return gPalScenarioHeadings[gOptions.language][n];
}

/* Returns padded scenario short name n in the current language. */
char *get_scenario_short_name(s32 n) {
    return gPalScenarioShortNames[gOptions.language][n];
}

/* Returns the boot violence-warning lines in the current language. */
char **get_violence_warning_text(void) {
    return gPalViolenceWarningTexts[gOptions.language];
}

/* Returns the title-screen copyright strings in the current language. */
char **func_1B5D60(void) {
    return gPalTitleCopyrightTexts[gOptions.language];
}
