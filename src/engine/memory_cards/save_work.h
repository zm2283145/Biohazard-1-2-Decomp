#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | engine > memory cards > save_work.h */
/* The save screens' work area (gSaveScreenWork): the screen, its step, the pad, the message shown and the
   buffers, with the shared end steps and the functions the save screens and the save image code call. Private to the
   memory card files and File 2's own save screens (own3_f2.c). */
#ifndef SAVE_WORK_H
#define SAVE_WORK_H

#include "common.h"
#include "boot_info.h"
#include "ctrl.h"

typedef struct SaveScreenWork {
    u8 unk0;
    s8 state;           /* 0x01: which screen runs (SaveScreen_Run) */
    s8 step;            /* 0x02: the screen's step (SAVE_STEP_* for the shared end steps) */
    s8 subStep;         /* 0x03: a step within a step (a question's: first start the card check, then wait) */
    u8 unk4[4];
    s16 held;           /* 0x08 */
    u16 pressed;        /* 0x0A */
    s16 trigger;        /* 0x0C */
    u8 unkE[2];
    s32 wait;           /* 0x10: frames before the cursor moves again, or before SAVE_STEP_DONE ends the screen */
    s32 lastPoll;       /* 0x14: ps2_v_counter when the card job was last polled; nothing in the part reads it */
    u8 unk18[4];
    s32 kind;           /* 0x1C */
    s32 mode;           /* 0x20 */
    s32 port;           /* 0x24: the memory card port the jobs use (set to 0, slot 1) */
    s32 saveClusters;   /* 0x28: 1 KB clusters the save needs, shown for "%a" in a message */
    s32 msg;            /* 0x2C: message shown (CARD_MSG_* in File 1) */
    s32 yesNo;          /* 0x30: a yes/no choice is shown */
    s32 error;          /* 0x34: CARD_ERR_*, or 1 for any failure */
    s32 cursor;         /* 0x38: 0 yes, 1 no */
    s32 question;       /* 0x3C: what the yes/no choice asks: SAVE_ASK_* */
    s32 loaded;         /* 0x40: the save pack is loaded */
    u8 unk44[0xD4 - 0x44];
    s32 x;              /* 0xD4 */
    s32 y;              /* 0xD8 */
    s32 wide;           /* 0xDC */
    s32 cardRemoved;    /* 0xE0: 1 when the card was taken out during a question */
    s32 buf0;           /* 0xE4: 256 bytes */
    s32 buf1;           /* 0xE8: 256 KB, the save image to write */
    s32 buf2;           /* 0xEC: 256 KB, the save image read from the card */
    s32 buf3;           /* 0xF0: the save pack */
#ifdef VERSION_F2
    u8 unkF4[4];
    s32 writeBack;      /* 0xF8: nonzero while a save is written back; 1 or 2: which job */
#endif
} SaveScreenWork;

extern SaveScreenWork *gSaveScreenWork;
#ifdef VERSION_F2
extern SaveScreenWork *gSaveScreenWorkF2;
#endif

/* Steps many save screens end in; others end in their own steps. */
#define SAVE_STEP_DONE      0x61    /* counts wait down, then the screen ends */
#define SAVE_STEP_FAILED    0x62    /* shows why a card job failed; any button ends the screen */
#define SAVE_STEP_ERROR     0x63    /* shows the card's state or error; any button ends the screen */


/* The low byte of an MC_ result: the error a screen keeps. */
#define CARD_ERR_NO_CARD        1   /* MC_NO_CARD */
#define CARD_ERR_UNFORMATTED    2   /* MC_UNFORMATTED */
#define CARD_ERR_NO_SAVE        3   /* MC_NO_SAVE */
#define CARD_ERR_NO_ROOM        4   /* MC_NO_ROOM */
#define CARD_ERR_NOTHING_LOADED 5   /* the save pack was never loaded */

/* What a save screen's yes/no choice asks. */
#define SAVE_ASK_CREATE     0       /* no save on the card: make one? */
#define SAVE_ASK_FORMAT     1       /* the card is not formatted: format it? */
#define SAVE_ASK_TAKE_OVER  2       /* write over the save that is there? */

/* The save screens (save_screens.c, save_screens_saving.c). */
s32 save_screen_check_memory_card(SaveScreenWork *w);
s32 SaveScreen_Saving(SaveScreenWork *w);
s32 save_screen_loading(SaveScreenWork *w);
s32 SaveScreen_AutomaticSave(SaveScreenWork *w);
s32 SaveScreen_ConfirmedSave(SaveScreenWork *w);
s32 SaveScreen_LoadFromSelect(SaveScreenWork *w);
s32 SaveScreen_LoadAndRewrite(SaveScreenWork *w);
s32 SaveScreen_AskQuitUnsaved(SaveScreenWork *w);
s32 SaveScreen_AskQuitUnloaded(SaveScreenWork *w);
s32 decide_button_pressed(SaveScreenWork *w);
void draw_card_message(SaveScreenWork *w);
void draw_yes_no_choice(SaveScreenWork *w);
void read_card_icon_asset(SaveScreenWork *w, s32 buf, char *name);
s32 load_network_card_icon_asset(void *buf);

/* The save image (save_data.c). */
void build_save_image(SaveScreenWork *w);
s32 unscramble_and_read_save_image(SaveScreenWork *w);
void clear_suspended_game_from_menus(SaveScreenWork *w);

/* Called from the save screens, kept elsewhere. */
void request_card_confirm_sound(void);
void PlComebackCameraRequest(void);
char **get_card_message_group(s32 id);
extern s32 ps2_v_counter;

#ifdef VERSION_F2   /* what File 2's save screens call and use */
s32 get_card_job_save_block(SaveScreenWork *w, s32 which);    /* the callee reads only w */
s32 save_block_has_extra_text(s32 block);
s32 verify_and_restore_flag_block(void *w);
s32 verify_and_restore_save_block(SaveScreenWork *w);
s32 verify_and_restore_save_sections(void *work);
s32 verify_and_restore_update_patch_block(void *work);
s32 verify_save_block_84d0(void *w);
void fill_and_sign_save_image(SaveScreenWork *w);
void draw_save_summary_panel(void);
void load_save_sections_from_block(s32 block);
void register_unique_render_callback_up(void (*fn)(void));
void restore_flag_sets_from_save(SaveScreenWork *w);
void start_card_job_two(s32 a, s32 b);
void start_save_of_file_n(s32 n, s32 clear);
void unregister_render_callback(void (*fn)(void));
void write_and_sign_save_part(SaveScreenWork *w);
extern u8 gSaveJustLoaded[];
extern u8 gOptionsUnsaved[];
#endif

/* The game data a save holds, and what the save screens use from the rest of the game. */
extern u8 gAutosaveOn[];            /* the autosave switch (an option) */
extern u8 gUnsavedChanges[];        /* set when something changed since the last save */
extern u8 gHasSuspendedGame[];      /* 1 when gSuspendedGame holds a game left part-way */
extern u8 gSuspendedGame[];         /* the game left part-way (SavedGame in scores_stats_and_restore.c) */
extern u8 gUpdatePatch[], gUpdatePatchInfo[];   /* the downloaded update patch and its header */
extern u8 gSavedOptions[];             /* the options as saved */
extern u8 gSystemSave[];             /* the game records (GameState) */
extern u8 gLoadedSuspendedGame[];   /* 1 when the save just loaded held a suspended game */
extern s32 gOptionsWorkMemory[];            /* (Options) work memory */
extern s32 D_003063E8[];            /* the pad: buttons held */
extern s32 D_003063F8[];            /* the pad: more buttons, added to the pressed ones as the trigger */
extern u32 D_48C020[];
extern char gSaveIconPackName[];    /* the save pack's name */
extern char gCardTagSlot[];         /* "%s" */
extern char gCardColorRed[];        /* "<C2>" */
extern char gCardFullWidthOne[];    /* full-width "1" */
extern char gCardColorWhite[];      /* "<C7>" */
extern char gCardTagClusters[];     /* "%a" */
extern char gCardDecimalFmt[];      /* "%d" */
extern char gCardTagPressButton[];  /* "%r" */
void apply_saved_options(void);
u16 random_number(s32 which);       /* a random number */
void set_active_font_packed_rgba(u32 color);
void set_font_square_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *s);
s32 draw_color_tagged_text(s32 x, s32 y, char *s, s32 max);
s32 draw_tagged_text_front(s32 x, s32 y, char *s, s32 max);
void copy_three_digit_glyphs(char *buf, s32 n);
#ifdef VERSION_F2
extern s32 gCurrentUpdatePatch[];
extern s32 gCurrentUpdatePatchWork[];
extern s32 gCurrentUpdatePatchInfo[];
extern char gTagTimeF2[];
char **get_save_screen_text(s32 n);
char **get_difficulty_names(void);
char **get_extra_rule_names(void);
/* File 2's screens (func_001C2E20 runs them) and its two drawing steps. */
s32 SaveScreen_SavingF2(SaveScreenWork *w);
s32 func_001C50A0(void *w);
s32 save_screen_checked_save(SaveScreenWork *w);
s32 save_screen_load_take_over(SaveScreenWork *w);
s32 save_screen_overwrite(SaveScreenWork *w);
s32 save_screen_rewrite(SaveScreenWork *w);
s32 save_screen_load_flags(SaveScreenWork *w);
s32 card_confirm_msg37(SaveScreenWork *w);
s32 card_confirm_msg38(SaveScreenWork *w);
s32 card_confirm_msg37_twin(SaveScreenWork *w);
s32 card_confirm_msg38_twin(SaveScreenWork *w);
s32 card_confirm_msg47_with_list(SaveScreenWork *w);
void draw_card_screen_message(void);
void draw_save_yes_no_choice(void);
void unregister_render_callback(void (*fn)(void));
#endif

/* The card screens' messages (tagged_text.c reads them): groups of lines of text, each NULL-terminated, by number. */
extern char **gCardMessages[];
extern u32 *gHddStatusMessages[];           /* File 1's status messages */
#ifdef VERSION_F2
extern u32 **gCardMessagesByLanguage[];     /* File 2's status messages, per language */
#endif

#ifdef LIBCDVD_H   /* with the SDK's clock type */
extern sceCdCLOCK gCardOpenClock;   /* the console's clock when the cards were opened */
void sceScfGetLocalTimefromRTC(sceCdCLOCK *clock);  /* the SDK (libscf): the clock in local time */
#endif
#endif

#else
/* The save screens' work area (gSaveScreenWork): the screen, its step, the pad, the message shown and the
   buffers, with the shared end steps and the functions the save screens and the save image code call. Private to the
   memory card files and File 2's own save screens (own3_f2.c). */
#ifndef SAVE_WORK_H
#define SAVE_WORK_H

#include "common.h"

typedef struct SaveScreenWork {
    u8 unk0;
    s8 state;           /* 0x01: which screen runs (func_001C0C20) */
    s8 step;            /* 0x02: the screen's step (SAVE_STEP_* for the shared end steps) */
    s8 subStep;         /* 0x03: a step within a step (a question's: first start the card check, then wait) */
    u8 unk4[4];
    s16 held;           /* 0x08 */
    u16 pressed;        /* 0x0A */
    s16 trigger;        /* 0x0C */
    u8 unkE[2];
    s32 wait;           /* 0x10: frames before the cursor moves again, or before SAVE_STEP_DONE ends the screen */
    s32 lastPoll;       /* 0x14: ps2_v_counter when the card job was last polled; nothing in the part reads it */
    u8 unk18[4];
    s32 kind;           /* 0x1C */
    s32 mode;           /* 0x20 */
    s32 port;           /* 0x24: the memory card port the jobs use (set to 0, slot 1) */
    s32 saveClusters;   /* 0x28: 1 KB clusters the save needs, shown for "%a" in a message */
    s32 msg;            /* 0x2C: message shown (CARD_MSG_* in File 1) */
    s32 yesNo;          /* 0x30: a yes/no choice is shown */
    s32 error;          /* 0x34: CARD_ERR_*, or 1 for any failure */
    s32 cursor;         /* 0x38: 0 yes, 1 no */
    s32 question;       /* 0x3C: what the yes/no choice asks: SAVE_ASK_* */
    s32 loaded;         /* 0x40: the save pack is loaded */
    u8 unk44[0xD4 - 0x44];
    s32 x;              /* 0xD4 */
    s32 y;              /* 0xD8 */
    s32 wide;           /* 0xDC */
    s32 cardRemoved;    /* 0xE0: 1 when the card was taken out during a question */
    s32 buf0;           /* 0xE4: 256 bytes */
    s32 buf1;           /* 0xE8: 256 KB, the save image to write */
    s32 buf2;           /* 0xEC: 256 KB, the save image read from the card */
    s32 buf3;           /* 0xF0: the save pack */
#ifdef VERSION_F2
    u8 unkF4[4];
    s32 writeBack;      /* 0xF8: nonzero while a save is written back; 1 or 2: which job */
#endif
} SaveScreenWork;

extern SaveScreenWork *gSaveScreenWork;
#ifdef VERSION_F2
extern SaveScreenWork *gSaveScreenWorkF2;
#endif

/* Steps many save screens end in; others end in their own steps. */
#define SAVE_STEP_DONE      0x61    /* counts wait down, then the screen ends */
#define SAVE_STEP_FAILED    0x62    /* shows why a card job failed; any button ends the screen */
#define SAVE_STEP_ERROR     0x63    /* shows the card's state or error; any button ends the screen */


/* The low byte of an MC_ result: the error a screen keeps. */
#define CARD_ERR_NO_CARD        1   /* MC_NO_CARD */
#define CARD_ERR_UNFORMATTED    2   /* MC_UNFORMATTED */
#define CARD_ERR_NO_SAVE        3   /* MC_NO_SAVE */
#define CARD_ERR_NO_ROOM        4   /* MC_NO_ROOM */
#define CARD_ERR_NOTHING_LOADED 5   /* the save pack was never loaded */

/* What a save screen's yes/no choice asks. */
#define SAVE_ASK_CREATE     0       /* no save on the card: make one? */
#define SAVE_ASK_FORMAT     1       /* the card is not formatted: format it? */
#define SAVE_ASK_TAKE_OVER  2       /* write over the save that is there? */

/* The save screens (save_screens.c, save_screens_saving.c). */
s32 save_screen_check_memory_card(SaveScreenWork *w);
s32 save_screen_saving(SaveScreenWork *w);
s32 save_screen_loading(SaveScreenWork *w);
s32 save_screen_automatic_save(SaveScreenWork *w);
s32 save_screen_confirmed_save(SaveScreenWork *w);
s32 save_screen_load_from_select(SaveScreenWork *w);
s32 save_screen_load_and_rewrite(SaveScreenWork *w);
s32 save_screen_ask_quit_unsaved(SaveScreenWork *w);
s32 save_screen_ask_quit_unloaded(SaveScreenWork *w);
s32 decide_button_pressed(SaveScreenWork *w);
void draw_card_message(SaveScreenWork *w);
void draw_yes_no_choice(SaveScreenWork *w);
void read_card_icon_asset(SaveScreenWork *w, s32 buf, char *name);
void load_network_card_icon_asset(void *buf);

/* The save image (save_data.c). */
void build_save_image(SaveScreenWork *w);
s32 unscramble_and_read_save_image(SaveScreenWork *w);
void clear_suspended_game_from_menus(SaveScreenWork *w);

/* Called from the save screens, kept elsewhere. */
void request_card_confirm_sound(void);
void PlComebackCameraRequest(void);
char **get_card_message_group(s32 id);
extern s32 ps2_v_counter;

#ifdef VERSION_F2   /* what File 2's save screens call and use */
s32 get_card_job_save_block(SaveScreenWork *w, s32 which);    /* the callee reads only w */
s32 save_block_has_extra_text(s32 block);
s32 verify_and_restore_flag_block(SaveScreenWork *w);
s32 verify_and_restore_save_block(SaveScreenWork *w);
s32 verify_and_restore_save_sections(void *work);
s32 verify_and_restore_update_patch_block(void *work);
s32 verify_save_block_84d0(SaveScreenWork *w);
void fill_and_sign_save_image(SaveScreenWork *w);
void draw_save_summary_panel(void);
void load_save_sections_from_block(s32 block);
void register_unique_render_callback_up(void (*fn)(void));
void restore_flag_sets_from_save(SaveScreenWork *w);
void start_card_job_two(s32 a, s32 b);
void start_save_of_file_n(s32 n, s32 clear);
void unregister_render_callback(void (*fn)(void));
void write_and_sign_save_part(SaveScreenWork *w);
extern u8 gSaveJustLoaded[];
extern u8 gOptionsUnsaved[];
#endif

/* The game data a save holds, and what the save screens use from the rest of the game. */
extern u8 gAutosaveOn[];            /* the autosave switch (an option) */
extern u8 gUnsavedChanges[];        /* set when something changed since the last save */
extern u8 gHasSuspendedGame[];      /* 1 when gSuspendedGame holds a game left part-way */
extern u8 gSuspendedGame[];         /* the game left part-way (SavedGame in scores_stats_and_restore.c) */
extern u8 gUpdatePatch[], gUpdatePatchInfo[];   /* the downloaded update patch and its header */
extern u8 gSavedOptions[];             /* the options as saved */
extern u8 gSystemSave[];             /* the game records (GameState) */
extern u8 gBootInfo[];             /* the game setup choices */
extern u8 gLoadedSuspendedGame[];   /* 1 when the save just loaded held a suspended game */
extern s32 gOptionsWorkMemory[];            /* (Options) work memory */
extern s32 gMenuPad[];            /* the pad: buttons just pressed */
extern s32 D_003063E8[];            /* the pad: buttons held */
extern s32 D_003063F8[];            /* the pad: more buttons, added to the pressed ones as the trigger */
extern u32 D_48C020[];
extern char gSaveIconPackName[];    /* the save pack's name */
extern char gCardTagSlot[];         /* "%s" */
extern char gCardColorRed[];        /* "<C2>" */
extern char gCardFullWidthOne[];    /* full-width "1" */
extern char gCardColorWhite[];      /* "<C7>" */
extern char gCardTagClusters[];     /* "%a" */
extern char gCardDecimalFmt[];      /* "%d" */
extern char gCardTagPressButton[];  /* "%r" */
void apply_saved_options(void);
u16 random_number(s32 which);       /* a random number */
void set_active_font_packed_rgba(u32 color);
void set_font_square_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *s);
s32 draw_color_tagged_text(s32 x, s32 y, char *s, s32 max);
s32 draw_tagged_text_front(s32 x, s32 y, char *s, s32 max);
void copy_three_digit_glyphs(char *buf, s32 n);
#ifdef VERSION_F2
extern s32 gCurrentUpdatePatch[];
extern s32 gCurrentUpdatePatchWork[];
extern s32 gCurrentUpdatePatchInfo[];
extern char gTagTimeF2[];
char **get_save_screen_text(s32 n);
char **get_difficulty_names(void);
char **get_extra_rule_names(void);
#endif

/* The card screens' messages (tagged_text.c reads them): groups of lines of text, each NULL-terminated, by number. */
extern char **gCardMessages[];
extern u32 *gHddStatusMessages[];           /* File 1's status messages */
#ifdef VERSION_F2
extern u32 **gCardMessagesByLanguage[];     /* File 2's status messages, per language */
#endif

#ifdef LIBCDVD_H   /* with the SDK's clock type */
extern sceCdCLOCK gCardOpenClock;   /* the console's clock when the cards were opened */
void sceScfGetLocalTimefromRTC(sceCdCLOCK *clock);  /* the SDK (libscf): the clock in local time */
#endif
#endif

#endif
