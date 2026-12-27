// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* PAL File 1's save screens: the card check at boot, loading, saving and automatic saving. They are the Japanese
   File 1's screens (save_screens.c, save_screens_saving.c) over the PAL card jobs (card_jobs_pal.c). The save is one
   file of two scrambled parts: the options and game records, and the suspended game. Writing one part leaves the other
   as it was on the card. Start with run_save_screen, which open_save_screen readies. */
#include "common.h"

/* The Japanese card job starts with one argument; the PAL one has two. */
#define McActInit McActInitJapan
#include "mcjob.h"
#undef McActInit

void McActInit(s32 layout, s32 number);
void McActSecondFile(s32 clear);

/* The save screens' work area. */
typedef struct SaveScreenWork {
    u8 unk0;
    s8 state;           /* 0x01: which screen runs (run_save_screen) */
    s8 step;            /* 0x02: the screen's step (SAVE_STEP_* for the shared end steps) */
    s8 subStep;         /* 0x03: a question's step: first start the card check, then wait */
    u8 unk4[4];
    s16 held;           /* 0x08 */
    u16 pressed;        /* 0x0A */
    s16 trigger;        /* 0x0C */
    u8 unkE[2];
    s32 wait;           /* 0x10: frames before the cursor moves again, or before SAVE_STEP_DONE ends the screen */
    s32 lastPoll;       /* 0x14: ps2_v_counter when the card job was last polled */
    u8 unk18[4];
    s32 kind;           /* 0x1C */
    s32 mode;           /* 0x20 */
    s32 port;           /* 0x24: the memory card port (0, slot 1) */
    s32 saveClusters;   /* 0x28: 1 KB clusters the save needs, shown for "%a" in a message */
    s32 msg;            /* 0x2C: the message shown, CARD_MSG_* */
    s32 yesNo;          /* 0x30: a yes/no choice is shown */
    s32 error;          /* 0x34: CARD_ERR_*, or 1 for any failure */
    s32 cursor;         /* 0x38: 0 yes, 1 no */
    s32 question;       /* 0x3C: what the yes/no choice asks: SAVE_ASK_* */
    s32 loaded;         /* 0x40: the save's icon pack is loaded */
    u8 unk44[0xD4 - 0x44];
    s32 x;              /* 0xD4 */
    s32 y;              /* 0xD8 */
    s32 wide;           /* 0xDC: a failed screen goes on to ask whether to leave */
    s32 cardRemoved;    /* 0xE0: 1 when the card was taken out during a question */
    s32 buf0;           /* 0xE4: 256 bytes */
    s32 buf1;           /* 0xE8: the save image to write */
    s32 buf2;           /* 0xEC: the save image read from the card */
    s32 buf3;           /* 0xF0: the icon pack */
    s32 part;           /* 0xF4: the part of the save at work: 0 the records, else the suspended game */
    u8 unkF8[4];
} SaveScreenWork;

/* Steps many save screens end in. */
#define SAVE_STEP_DONE      0x61    /* counts wait down, then the screen ends */
#define SAVE_STEP_FAILED    0x62    /* any button ends the screen (the automatic save counts wait down here) */
#define SAVE_STEP_ERROR     0x63    /* shows the card's state or error; any button ends the screen */

/* The low byte of an MC_ result: the error a screen keeps. */
#define CARD_ERR_NO_CARD        1
#define CARD_ERR_UNFORMATTED    2
#define CARD_ERR_NO_SAVE        3
#define CARD_ERR_NO_ROOM        4
#define CARD_ERR_NOTHING_LOADED 5

/* What a yes/no choice asks. */
#define SAVE_ASK_CREATE     0
#define SAVE_ASK_FORMAT     1
#define SAVE_ASK_TAKE_OVER  2

/* Messages the Japanese games do not have. */
#define CARD_MSG_ASK_OVERWRITE_SCENARIO 0x3A    /* scenario data is on the card: write over it? */
#define CARD_MSG_SAVING_SCENARIO        0x3B    /* saving the scenario data */
#define CARD_MSG_DATA_SAVED             0x3F
#define CARD_MSG_DO_NOT_REMOVE          0x40    /* do not remove the card or switch off: follows a text's "%t" */

#define PAD_DECIDE  0x10
#define PAD_LEFT    8
#define PAD_RIGHT   4
#define PAD_ANY     0xFFF0

/* Text colours (red, green, blue, alpha; 0x80 is full). */
#define TEXT_WHITE 0x80808080
#define TEXT_RED 0x80000080

/* The save image: each part begins with the scrambler's eight bytes. */
#define SAVE_HEADER     8
#define SAVE_RECORDS    0x4A
#define RECORDS_SIZE    0x241C
#define RECORDS_PART    0x2482
#define SUSPENDED_PART  (SAVE_HEADER + RECORDS_PART)
#define SUSPENDED_SIZE  0x7000
#define SCRAMBLE_MAGIC  0x2164

/* The options, as far as the save screens read them. */
typedef struct SaveOptions {
    u8 inGame;
    u8 unk1[0x3C];
    u8 language;        /* 0x3D: 0 is Japanese */
} SaveOptions;

extern SaveScreenWork *gSaveScreenWork;
extern SaveOptions gOptions;
extern s32 gOptionsWorkMemory[];
extern u8 gAutosaveOn[];
extern u8 gLoadedSuspendedGame[];
extern u8 gUnsavedChanges[];
extern u8 gSuspendedGame[];
extern u8 gSavedOptions[];
extern u8 gSystemSave[];
extern s32 gMenuPad[];
extern s32 gPadHeld[];
extern s32 gPadMore[];
extern u32 gMenuButtons[];
extern s32 ps2_v_counter;
extern char gCardTagSlot[];         /* "%s" */
extern char gCardColorRed[];        /* "<C2>" */
extern char gCardFullWidthOne[];
extern char gCardColorWhite[];      /* "<C7>" */
extern char gCardTagClusters[];     /* "%a" */
extern char gCardDecimalFmt[];      /* "%d" */
extern char gCardTagPressButton[];  /* "%r" */
extern char gCardTagMore[];         /* "%t" */
extern char gCardTwoSpaces[];

void *memcpy(void *to, const void *from, u32 size);
void *memset(void *to, s32 value, u32 size);
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);
char *strstr(const char *text, const char *part);
s32 sprintf(char *out, const char *format, ...);
void apply_saved_options(void);
u16 random_number(s32 which);
void request_card_confirm_sound(void);
void PlComebackCameraRequest(void);
void play_bank_sound_default(s32 bank, s32 sound);
char **get_card_message_group(s32 id);
void set_font_square_size(s32 size);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
s32 draw_color_tagged_text(s32 x, s32 y, char *s, s32 max);
s32 draw_tagged_text_front(s32 x, s32 y, char *s, s32 max);
void copy_three_digit_glyphs(char *buf, s32 n);
void read_card_icon_asset(SaveScreenWork *w, s32 buf, char *name);
void register_unique_render_callback_up(void (*fn)(void));
void unregister_render_callback(void (*fn)(void));

s32 save_screen_check_memory_card(SaveScreenWork *w);
s32 save_screen_loading(SaveScreenWork *w);
s32 save_screen_suspend(SaveScreenWork *w);
s32 save_screen_load_from_select(SaveScreenWork *w);
s32 decide_button_pressed(SaveScreenWork *w);
s32 save_screen_saving(SaveScreenWork *w);
s32 save_screen_confirmed_save(SaveScreenWork *w);
s32 save_screen_automatic_save(SaveScreenWork *w);
s32 save_screen_ask_quit_unsaved(SaveScreenWork *w);
s32 save_screen_ask_quit_unloaded(SaveScreenWork *w);
void draw_card_message(void);
void draw_yes_no_choice(void);
void build_save_part(SaveScreenWork *w);
s32 read_save_part(SaveScreenWork *w);
s32 unscramble_suspended_part(SaveScreenWork *w);
s32 suspended_part_present(s32 part);
void build_new_save(SaveScreenWork *w);
void scramble_save_part(u16 *s, s32 size);
s32 unscramble_save_part(u16 *s, s32 size);

/* Clears the work area, lays out its buffers and places the screen's text; mode and kind choose the screen. */
void open_save_screen(s32 mode, s32 kind) {
    if (gOptions.inGame) {
        gSaveScreenWork = (SaveScreenWork *)(gOptionsWorkMemory[0] + 0x200000);
    } else {
        gSaveScreenWork = (SaveScreenWork *)(gOptionsWorkMemory[0] + 0x3BF000);
    }
    memset(gSaveScreenWork, 0, sizeof(SaveScreenWork));
    gSaveScreenWork->buf0 = (s32)gSaveScreenWork;
    gSaveScreenWork->buf1 = gSaveScreenWork->buf0 + 0x100;
    gSaveScreenWork->buf2 = gSaveScreenWork->buf1 + 0x40000;
    gSaveScreenWork->buf3 = gSaveScreenWork->buf2 + 0x40000;
    gSaveScreenWork->mode = mode;
    gSaveScreenWork->kind = kind;
    gSaveScreenWork->part = 0;
    McActInit(0, 0);
    switch (gSaveScreenWork->mode) {
    case 0:
        switch (gSaveScreenWork->kind) {
        case 0:
            gSaveScreenWork->x = 0x1E;
            gSaveScreenWork->y = 0x108;
            break;
        case 1:
        case 2:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = 0x50;
            gSaveScreenWork->y = 0x8C;
            break;
        case 3:
        case 4:
            break;
        }
        break;
    case 1:
        switch (gSaveScreenWork->kind) {
        case 0:
        case 4:
            break;
        case 3:
        case 1:
        case 2:
        case 5:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = 0x50;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    case 2:
        switch (gSaveScreenWork->kind) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
        case 2:
        case 5:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = 0x50;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    case 3:
        gSaveScreenWork->part = 1;
        switch (gSaveScreenWork->kind) {
        case 0:
        case 3:
            break;
        case 1:
            gSaveScreenWork->x = 0x50;
            gSaveScreenWork->y = 0x74;
            break;
        case 2:
        case 4:
            gSaveScreenWork->x = 0x50;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    case 4:
        switch (gSaveScreenWork->kind) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
        case 2:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = 0x50;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    }
}

/* Takes the message and the choice off the screen. */
static inline void hide_save_screen(void) {
    unregister_render_callback(draw_card_message);
    unregister_render_callback(draw_yes_no_choice);
}

/* Runs the save screen, once a frame: first picks the screen for the work's mode and kind, then runs it; returns 0
   when the screen ends. When the work asks for it, a save or load that failed or lost its card goes on to the screens
   that ask whether to leave. */
s32 run_save_screen(void) {
    SaveScreenWork *w = gSaveScreenWork;

    w->held = gPadHeld[0];
    w->pressed = gMenuPad[0];
    w->trigger = gPadMore[0] | w->pressed;
    switch (w->state) {
    case 0:
        switch (w->mode) {
        case 0:
            switch (w->kind) {
            case 0:
                w->state = 1;
                break;
            default:
                return 0;
            }
            break;
        case 1:
            switch (w->kind) {
            case 1:
                if (gAutosaveOn[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 3;
                break;
            case 3:
                w->state = 5;
                break;
            case 5:
                w->state = 2;
                break;
            default:
                return 0;
            }
            break;
        case 2:
            switch (w->kind) {
            case 1:
                if (gAutosaveOn[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 3;
                break;
            case 5:
                w->state = 2;
                break;
            default:
                return 0;
            }
            break;
        case 3:
            switch (w->kind) {
            case 1:
                w->state = 7;
                break;
            case 2:
                w->state = 6;
                break;
            default:
                return 0;
            }
            break;
        case 4:
            switch (w->kind) {
            case 1:
                if (gAutosaveOn[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 3;
                break;
            default:
                return 0;
            }
            break;
        }
        {
            char *name = "MCICONE.BIN";
            w->wait = 0;
            w->lastPoll = 0;
            w->port = 0;
            read_card_icon_asset(w, w->buf3, name);
        }
        register_unique_render_callback_up(draw_card_message);
        register_unique_render_callback_up(draw_yes_no_choice);
        break;
    case 1:
        if (save_screen_check_memory_card(w) == 0) {
            hide_save_screen();
            return 0;
        }
        break;
    case 2:
        if (save_screen_saving(w) == 0) {
        /* match: one copy, reached by goto as in the original */
        save_end:
            if (w->wide == 0) {
                hide_save_screen();
                return 0;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                hide_save_screen();
                return 0;
            }
            w->state = 8;
            w->step = 0;
        }
        break;
    case 3:
        if (save_screen_loading(w) == 0) {
            if (w->wide == 0) {
                hide_save_screen();
                return 0;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                hide_save_screen();
                return 0;
            }
            w->state = 9;
            w->step = 0;
        }
        break;
    case 4:
        if (save_screen_automatic_save(w) == 0) {
            goto save_end;
        }
        break;
    case 5:
        if (save_screen_confirmed_save(w) == 0) {
            hide_save_screen();
            return 0;
        }
        break;
    case 6:
        if (save_screen_load_from_select(w) == 0) {
            hide_save_screen();
            return 0;
        }
        break;
    case 7:
        if (save_screen_suspend(w) == 0) {
            hide_save_screen();
            return 0;
        }
        break;
    case 8:
        if (save_screen_ask_quit_unsaved(w) == 0) {
            hide_save_screen();
            return 0;
        }
        break;
    case 9:
        if (save_screen_ask_quit_unloaded(w) == 0) {
            hide_save_screen();
            return 0;
        }
        break;
    }
    McActMain();
    return 1;
}

/* Screen 1 (boot): checks the card in slot 1 and loads its save. */
s32 save_screen_check_memory_card(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step = 1;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf2, 1);
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0;
            w->step = 4;
            w->wait = 1;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED_START_ANYWAY;
            w->step = 3;
            w->wait = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case 0:
            if (read_save_part(w) == 0) {
                w->msg = CARD_MSG_AUTOLOADED;
                McActNewClr();
                w->step = 4;
                w->error = 0;
                w->wait = 60;
            } else {
                w->msg = CARD_MSG_LOAD_FAILED_START_ANYWAY;
                w->step = 3;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
            }
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED_START_ANYWAY;
            w->step = 3;
            w->wait = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = 3;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = 0;
                w->step = 4;
                w->wait = 1;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = 0;
                w->step = 4;
                w->wait = 1;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case 0:
            if (read_save_part(w) == 0) {
                w->msg = CARD_MSG_AUTOLOADED;
                McActNewClr();
                w->step = 4;
                w->error = 0;
                w->wait = 60;
            } else {
                w->msg = CARD_MSG_LOAD_FAILED_START_ANYWAY;
                w->step = 3;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
            }
            break;
        case MC_BROKEN:
            w->step = 3;
            w->msg = CARD_MSG_LOAD_FAILED_START_ANYWAY;
            w->wait = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = 3;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = 0;
                w->step = 4;
                w->wait = 1;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_LOAD_FAILED_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 3:
        if (w->pressed & PAD_DECIDE) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                w->step = 0;
            } else {
                w->msg = 0;
                w->step = 4;
                w->wait = 1;
            }
        } else if (w->wait != 0) {
            w->wait--;
        } else if (((w->pressed & PAD_LEFT) && w->cursor == 0) || ((w->pressed & PAD_RIGHT) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->wait = 5;
        }
        break;
    case 4:
        if (--w->wait == 0) {
            return 0;
        }
        break;
    case 5:
        if (w->pressed & PAD_ANY) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}

/* Screen 3: loading: checks the card, asks, then loads the records. */
s32 save_screen_loading(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step = 1;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf1, 0);
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->msg = CARD_MSG_NO_SAVE;
            w->step = 4;
            w->error = 1;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = 4;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_NO_SAVE;
            w->step = 4;
            w->error = 1;
            break;
        case 0:
            w->msg = CARD_MSG_ASK_LOAD;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            w->step++;
            w->subStep = 0;
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = 4;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = 4;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SAVE;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (w->subStep) {
        case 0:
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                w->cardRemoved = 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = 4;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (w->pressed & PAD_DECIDE) {
                request_card_confirm_sound();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    McActLoadSet(w->port, w->buf2);
                    w->step++;
                    w->msg = CARD_MSG_LOADING;
                    break;
                }
                return 0;
            }
            if (w->wait != 0) {
                w->wait--;
            } else if (((w->pressed & PAD_LEFT) && w->cursor == 0) || ((w->pressed & PAD_RIGHT) && w->cursor == 1)) {
                PlComebackCameraRequest();
                w->cursor ^= 1;
                w->wait = 5;
            }
            break;
        }
        break;
    case 3:
        switch (r = McActResult()) {
        case 0:
            if (read_save_part(w) == 0) {
                w->msg = CARD_MSG_LOADED;
                McActNewClr();
                w->error = 0;
                w->step = 5;
            } else {
                w->msg = CARD_MSG_LOAD_FAILED;
                w->error = 5;   /* match: a dead store the original has; without it File 2 is two instructions short */
                w->error = 1;
                w->cardRemoved = 1;
                w->step = 4;
            }
            break;
        case MC_BROKEN:
            w->step = 4;
            w->error = 1;
            w->msg = CARD_MSG_LOAD_FAILED;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = 4;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_LOAD_FAILED;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 4:
        if (w->pressed & PAD_ANY) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    case 5:
        if (w->pressed & PAD_ANY) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}

/* Screen 7: writes the suspended game to the card: checks the card, asks before it replaces a suspended game or makes a
   save, formats as needed, and writes. */
s32 save_screen_suspend(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        w->msg = CARD_MSG_CHECKING;
        w->part = 1;
        McActSave0Set(w->port, w->buf2, 1);
        McActSecondFile(0);
        gLoadedSuspendedGame[0] = 0;
        break;
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->msg = CARD_MSG_ASK_CREATE;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_CREATE;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            w->part = 0;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_FAILED;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            w->part = 0;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BAD_SAVE:
            goto write_part;
        case 0:
            McActNewClr();
            if (unscramble_suspended_part(w) == 0 && suspended_part_present(w->buf2) != 0 && gAutosaveOn[0] == 0) {
                w->msg = CARD_MSG_ASK_OVERWRITE_SCENARIO;
                w->step = 2;
                w->subStep = 1;
                w->question = SAVE_ASK_TAKE_OVER;
                w->yesNo = 1;
                w->cursor = 1;
                w->wait = 5;
                McActCheckSet();
                w->cardRemoved = 0;
            } else {
            /* match: one copy, reached by goto as in the original */
            write_part:
                w->part = 1;
                w->step = 6;
                w->msg = CARD_MSG_SAVING_SCENARIO;
                build_save_part(w);
                McActSaveSet(w->port, w->buf1);
                McActSecondFile(0);
            }
            break;
        case MC_BUSY:
            break;
        default:
        /* match: one copy, reached by goto as in the original */
        fail:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SAVE;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (w->subStep) {
        case 0:
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                w->cardRemoved = 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = SAVE_STEP_FAILED;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (decide_button_pressed(w)) {
                request_card_confirm_sound();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    switch (w->question) {
                    case SAVE_ASK_CREATE:
                        w->step = 5;
                        w->msg = CARD_MSG_SAVING;
                        build_new_save(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    case SAVE_ASK_FORMAT:
                        w->step = 4;
                        w->msg = CARD_MSG_FORMATTING;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_TAKE_OVER:
                        goto write_part;
                    }
                    w->wait = w->lastPoll = ps2_v_counter;
                    break;
                }
                return 0;
            }
            if (w->wait != 0) {
                w->wait--;
            } else if (((w->pressed & PAD_LEFT) && w->cursor == 0) || ((w->pressed & PAD_RIGHT) && w->cursor == 1)) {
                PlComebackCameraRequest();
                w->cursor ^= 1;
                w->wait = 5;
            }
            break;
        }
        break;
    case 3:
        break;
    case 4:
        switch (r = McActResult()) {
        case 0:
            w->step = 5;
            w->msg = CARD_MSG_SAVING;
            build_new_save(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_FORMAT_FAILED;
            w->step = SAVE_STEP_FAILED;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 5:
        switch (r = McActResult()) {
        case 0:
            w->error = 0;
            gUnsavedChanges[0] = 0;
            goto write_part;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = SAVE_STEP_FAILED;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 6:
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_DATA_SAVED;
            w->step = SAVE_STEP_DONE;
            w->error = 0;
            McActNewClr();
            gUnsavedChanges[0] = 0;
            w->wait = 30;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = SAVE_STEP_FAILED;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_DONE:
        if (--w->wait == 0) {
            return 0;
        }
        break;
    case SAVE_STEP_FAILED:
        if (w->pressed & PAD_ANY) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & PAD_ANY) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}

/* Screen 6: loads the suspended game from the card. */
s32 save_screen_load_from_select(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step++;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf2, 1);
        McActSecondFile(1);
        w->wait = 60;
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0;
            return 0;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case 0:
            McActNewClr();
            if (read_save_part(w) == 0) {
                w->msg = 0;
                return 0;
            }
            MemcardWork.result = MC_BROKEN;
            w->msg = CARD_MSG_LOAD_FAILED_3;
            w->error = 5;   /* match: a dead store the original has */
            w->error = 1;
            w->step = SAVE_STEP_ERROR;
            break;
        case MC_BUSY:
            break;
        default:
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                return 0;
            }
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case 0:
            if (read_save_part(w) == 0) {
                w->msg = 0;
                return 0;
            }
            MemcardWork.result = MC_BROKEN;
            w->msg = CARD_MSG_LOAD_FAILED_3;
            w->error = 5;   /* match: a dead store the original has */
            w->error = 1;
            w->step = SAVE_STEP_ERROR;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_LOAD_FAILED_3;
            w->error = 1;
            w->step = SAVE_STEP_ERROR;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_LOAD_FAILED_3;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & PAD_ANY) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}

/* 1 when the decide button is pressed: the menu buttons in mode 3, otherwise the work's own. */
s32 decide_button_pressed(SaveScreenWork *w) {
    switch (w->mode) {
    case 3:
        if (gMenuButtons[0] & 0x20) {
            return 1;
        }
        break;
    default:
        if (w->pressed & PAD_DECIDE) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Screen 2: saving: checks for a save to replace, asks, formats as needed, and writes. */
s32 save_screen_saving(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf1, 0);
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->msg = CARD_MSG_ASK_CREATE;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_CREATE;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BAD_SAVE:
        case 0:
            w->msg = CARD_MSG_ASK_OVERWRITE;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_TAKE_OVER;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        break;
    case 2:
        switch (w->subStep) {
        case 0:
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                w->cardRemoved = 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = 6;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (decide_button_pressed(w)) {
                request_card_confirm_sound();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    switch (w->question) {
                    case SAVE_ASK_CREATE:
                        w->step = 5;
                        w->msg = CARD_MSG_SAVING;
                        build_new_save(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    case SAVE_ASK_FORMAT:
                        w->step = 4;
                        w->msg = CARD_MSG_FORMATTING;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_TAKE_OVER:
                        w->step = 5;
                        w->msg = CARD_MSG_SAVING;
                        build_save_part(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    }
                    w->wait = w->lastPoll = ps2_v_counter;
                    break;
                }
                return 0;
            }
            if (w->wait != 0) {
                w->wait--;
            } else if (((w->pressed & PAD_LEFT) && w->cursor == 0) || ((w->pressed & PAD_RIGHT) && w->cursor == 1)) {
                PlComebackCameraRequest();
                w->cursor ^= 1;
                w->wait = 5;
            }
            break;
        }
        break;
    case 3:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->step = 5;
            w->msg = CARD_MSG_SAVING;
            build_save_part(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case 0:
            w->msg = CARD_MSG_ASK_OVERWRITE;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_TAKE_OVER;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BUSY:
            break;
        default:
        /* match: one copy, reached by goto as in the original; written out twice it grows (tried) */
        fail:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SAVE;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 4:
        switch (r = McActResult()) {
        case 0:
            w->step = 5;
            w->msg = CARD_MSG_SAVING;
            build_new_save(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_FORMAT_FAILED;
            w->step = 6;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 5:
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_SAVED;
            w->step++;
            w->error = 0;
            McActNewClr();
            gUnsavedChanges[0] = 0;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step++;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 6:
        if (w->pressed & PAD_ANY) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & PAD_ANY) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}

/* Screen 5: the save that turns the automatic save on. A failure or a No turns the switch back. */
s32 save_screen_confirmed_save(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->question = SAVE_ASK_CREATE;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf1, 0);
        w->step = 2;
        break;
    case 1:
        switch (w->subStep) {
        case 0:
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                w->cardRemoved = 1;
                gAutosaveOn[0] ^= 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = 5;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (w->pressed & PAD_DECIDE) {
                request_card_confirm_sound();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    switch (w->question) {
                    case SAVE_ASK_CREATE:
                        w->step = 4;
                        w->msg = CARD_MSG_SAVING;
                        build_new_save(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    case SAVE_ASK_FORMAT:
                        w->step = 3;
                        w->msg = CARD_MSG_FORMATTING;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_TAKE_OVER:
                        w->step = 4;
                        w->msg = CARD_MSG_SAVING;
                        build_save_part(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    }
                    w->wait = w->lastPoll = ps2_v_counter;
                    break;
                }
                gAutosaveOn[0] ^= 1;
                return 0;
            }
            if (w->wait != 0) {
                w->wait--;
            } else if (((w->pressed & PAD_LEFT) && w->cursor == 0) || ((w->pressed & PAD_RIGHT) && w->cursor == 1)) {
                PlComebackCameraRequest();
                w->cursor ^= 1;
                w->wait = 5;
            }
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->msg = CARD_MSG_ASK_CREATE;
            w->step = 1;
            w->subStep = 1;
            w->question = SAVE_ASK_CREATE;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BROKEN:
            gAutosaveOn[0] ^= 1;
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = 5;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 1;
            w->subStep = 1;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BAD_SAVE:
        case 0:
            w->msg = CARD_MSG_ASK_OVERWRITE;
            w->step = 1;
            w->subStep = 1;
            w->question = SAVE_ASK_TAKE_OVER;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BUSY:
            break;
        default:
        /* match: one copy, reached by goto as in the original; written out twice it grows (tried) */
        fail:
            gAutosaveOn[0] ^= 1;
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SAVE;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        break;
    case 3:
        switch (r = McActResult()) {
        case 0:
            w->step = 4;
            w->msg = CARD_MSG_SAVING;
            build_new_save(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            gAutosaveOn[0] ^= 1;
            w->msg = CARD_MSG_FORMAT_FAILED;
            w->step = 5;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 4:
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_SAVED;
            w->step++;
            w->error = 0;
            McActNewClr();
            gUnsavedChanges[0] = 0;
            break;
        case MC_BROKEN:
            gAutosaveOn[0] ^= 1;
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step++;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 1;
            w->subStep = 0;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 5:
        if (w->pressed & PAD_ANY) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & PAD_ANY) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}

/* Screen 4: the automatic save. */
s32 save_screen_automatic_save(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (gAutosaveOn[0] == 0) {
            return 0;
        }
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->question = SAVE_ASK_CREATE;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf1, 0);
        w->step++;
        break;
    case 1:
        switch (r = McActResult()) {
        case MC_BAD_SAVE:
        case 0:
            if (McActNewChk(0)) {
                w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
                w->error = 0;
                w->cardRemoved = 1;
                w->step = SAVE_STEP_ERROR;
                w->wait = 60;
            } else {
                w->msg = CARD_MSG_AUTOSAVING;
                w->error = 0;
                build_save_part(w);
                McActSaveSet(w->port, w->buf1);
                w->step++;
            }
            break;
        case MC_NO_SAVE:
            w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
            w->error = 0;
            goto fail;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED_AUTOSAVE_OFF;
            w->error = 0;
            goto fail;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
            w->error = 0;
            /* falls through */
        default:
        /* match: one copy, reached by goto as in the original; written out twice it grows (tried) */
        fail:
            w->step = SAVE_STEP_ERROR;
            w->wait = 60;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD_AUTOSAVE_OFF;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
                break;
            }
            break;
        case MC_BUSY:
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_AUTOSAVED;
            w->error = 0;
            w->step = SAVE_STEP_FAILED;
            w->wait = 60;
            gUnsavedChanges[0] = 0;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_AUTOSAVE_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->wait = 60;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_UNFORMATTED_AUTOSAVE_OFF;
            w->step = SAVE_STEP_ERROR;
            w->wait = 60;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_FAILED:
        if (--w->wait == 0) {
            return 0;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & PAD_ANY) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}

/* Screen 8: asks whether to leave without saving. No opens the save screen again. */
s32 save_screen_ask_quit_unsaved(SaveScreenWork *w) {
    switch (w->step) {
    case 0:
        if (gOptions.inGame == 0) {
            w->msg = CARD_MSG_ASK_QUIT_UNSAVED;
        } else {
            w->msg = CARD_MSG_ASK_QUIT_GAME_UNSAVED;
        }
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
    case 1:
        if (w->pressed & PAD_DECIDE) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                if (gAutosaveOn[0] == 0) {
                    open_save_screen(w->mode, 1);
                } else {
                    open_save_screen(w->mode, 5);
                }
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((w->pressed & PAD_LEFT) && w->cursor == 0) || ((w->pressed & PAD_RIGHT) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->wait = 5;
        }
        break;
    }
    return 1;
}

/* Screen 9: asks whether to leave without loading. No opens the load screen again. */
s32 save_screen_ask_quit_unloaded(SaveScreenWork *w) {
    switch (w->step) {
    case 0:
        w->msg = CARD_MSG_ASK_QUIT_UNLOADED;
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
    case 1:
        if (w->pressed & PAD_DECIDE) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                open_save_screen(w->mode, 2);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((w->pressed & PAD_LEFT) && w->cursor == 0) || ((w->pressed & PAD_RIGHT) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->wait = 5;
        }
        break;
    }
    return 1;
}

/* Draws the current message. "%s" becomes slot 1 and "%a" the save's size in clusters; "%r" and "%t" end the line, and
   their own text follows the message. */
void draw_card_message(void) {
    char num[16];
    char *text;
    char *glyphEnd;
    s32 y;
    char out[80];
    s32 x;
    char *end;
    char *q;
    s32 more;
    char **line;
    char *p;
    SaveScreenWork *w = gSaveScreenWork;
    char src[80];
    SaveOptions *opt = &gOptions;

    if (w->msg == 0) {
        return;
    }
    line = get_card_message_group(w->msg);
    set_font_square_size(0x12);
    set_active_font_packed_rgba(TEXT_WHITE);
    y = w->y;
    more = 0;
    x = w->x;
    glyphEnd = num + 2;
    while ((text = *line++) != NULL) {
        p = src;
        out[0] = 0;
        strcpy(p, text);
        for (;;) {
            if ((q = strstr(p, gCardTagSlot)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->language == 0) {
                    strcpy(num, gCardFullWidthOne);
                    *glyphEnd = 0;
                } else {
                    num[0] = '1';
                    end = num + 1;
                    *end = 0;
                }
                strcat(out, num);
                strcat(out, gCardColorWhite);
            } else if ((q = strstr(p, gCardTagClusters)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->language == 0) {
                    copy_three_digit_glyphs(num, w->saveClusters);
                    end = num + 6;
                    *end = 0;
                } else {
                    sprintf(num, gCardDecimalFmt, w->saveClusters);
                }
                strcat(out, num);
                strcat(out, gCardColorWhite);
            } else if ((q = strstr(p, gCardTagPressButton)) != NULL) {
                *q = 0;
                more = 1;
            } else if ((q = strstr(p, gCardTagMore)) != NULL) {
                *q = 0;
                more = 2;
            } else {
                break;
            }
        }
        strcat(out, p);
        if (w->mode == 4) {
            draw_tagged_text_front(x, y, out, 0);
        } else {
            draw_color_tagged_text(x, y, out, 0);
        }
        y += 0x16;
    }
    if (more != 0) {
        if (more == 1) {
            line = get_card_message_group(CARD_MSG_PRESS_ANY_BUTTON);
        } else {
            line = get_card_message_group(CARD_MSG_DO_NOT_REMOVE);
        }
        while ((text = *line++) != NULL) {
            if (w->mode == 4) {
                draw_tagged_text_front(x, y, text, 0);
            } else {
                draw_color_tagged_text(x, y, text, 0);
            }
            y += 0x16;
        }
    }
}

/* Draws the yes/no choice, the chosen one in red. */
void draw_yes_no_choice(void) {
    SaveScreenWork *w = gSaveScreenWork;
    char **m;

    if (w->yesNo == 0) {
        return;
    }
    m = get_card_message_group(CARD_MSG_MENU_LABELS);
    set_font_square_size(0x12);
    draw_text_at_cursor(gCardTwoSpaces);
    if (w->cursor == 0) {
        set_active_font_packed_rgba(TEXT_RED);
    } else {
        set_active_font_packed_rgba(TEXT_WHITE);
    }
    draw_text_at_cursor(m[4]);
    set_active_font_packed_rgba(TEXT_WHITE);
    draw_text_at_cursor(m[6]);
    if (w->cursor == 1) {
        set_active_font_packed_rgba(TEXT_RED);
    } else {
        set_active_font_packed_rgba(TEXT_WHITE);
    }
    draw_text_at_cursor(m[5]);
}

/* Copies the options and the autosave switch into the records part's header. */
void fill_save_header(u8 *p) {
    memcpy(p + 8, gSavedOptions, 0x10);
    p[0x18] = gAutosaveOn[0];
}

/* Copies the game records into the save image. */
void write_game_records_to_save(u8 *b) {
    memset(b, 0, 4);
    memcpy(b, gSystemSave, RECORDS_SIZE);
}

/* Copies the suspended game into the save image. */
void write_suspended_game_to_save(u8 *b) {
    memset(b + SAVE_HEADER, 0, SUSPENDED_SIZE);
    memcpy(b + SAVE_HEADER, gSuspendedGame, SUSPENDED_SIZE);
}

void clear_suspended_game(void) {
    memset(gSuspendedGame, 0, SUSPENDED_SIZE);
}

/* Builds and scrambles the part of the save image at work. */
void build_save_part(SaveScreenWork *w) {
    if (w->part == 0) {
        u8 *image = (u8 *)w->buf1;

        fill_save_header(image + SAVE_HEADER);
        write_game_records_to_save(image + SAVE_RECORDS);
        scramble_save_part((u16 *)image, RECORDS_PART);
    } else {
        u8 *image = (u8 *)w->buf1 + SUSPENDED_PART;

        write_suspended_game_to_save(image);
        scramble_save_part((u16 *)image, SUSPENDED_SIZE);
    }
}

/* Puts the saved options and the autosave switch back and applies them. */
void read_options_from_save(u8 *p) {
    memcpy(gSavedOptions, p + 8, 0x10);
    apply_saved_options();
    gAutosaveOn[0] = ((s8 *)p)[0x18];
}

/* Puts the saved game records back. */
void read_game_records_from_save(u8 *b) {
    memcpy(gSystemSave, b, RECORDS_SIZE);
}

/* Puts the saved suspended game back. */
void read_suspended_game_from_save(u8 *b) {
    memcpy(gSuspendedGame, b + SAVE_HEADER, SUSPENDED_SIZE);
}

/* Unscrambles the part of the save read from the card and puts it back; -1 when it is not good. */
s32 read_save_part(SaveScreenWork *w) {
    if (w->part == 0) {
        u8 *image = (u8 *)w->buf2;
        u8 *head = image + SAVE_HEADER;
        u8 *records = image + SAVE_RECORDS;

        if (unscramble_save_part((u16 *)image, RECORDS_PART) < 0) {
            return -1;
        }
        read_options_from_save(head);
        read_game_records_from_save(records);
    } else {
        u8 *image = (u8 *)w->buf2;

        if (unscramble_save_part((u16 *)image, SUSPENDED_SIZE) < 0) {
            return -1;
        }
        read_suspended_game_from_save(image);
    }
    return 0;
}

/* Unscrambles the suspended game read from the card, without putting it back; -1 when it is not good. */
s32 unscramble_suspended_part(SaveScreenWork *w) {
    if (unscramble_save_part((u16 *)w->buf2, SUSPENDED_SIZE) < 0) {
        return -1;
    }
    return 0;
}

/* Whether the suspended part holds a game: the fifth byte of its scrambler header. */
s32 suspended_part_present(s32 part) {
    return ((u8 *)part)[4] != 0;
}

/* Builds both parts of a new save. Outside mode 3 the suspended game is cleared first. */
void build_new_save(SaveScreenWork *w) {
    s32 part = w->part;

    w->part = 0;
    build_save_part(w);
    if (w->mode != 3) {
        clear_suspended_game();
    } else {
        gLoadedSuspendedGame[0] = 0;
    }
    w->part = 1;
    build_save_part(w);
    w->part = part;
}

/* Scrambles a part of the save: a header (magic, key, sum of the plain halfwords), then each halfword xored with a key
   that steps through key * 0xB0 mod 0xFF53. */
void scramble_save_part(u16 *s, s32 size) {
    s32 i;
    u16 key = random_number(1);
    u16 *sum = s + 2;

    s[0] = SCRAMBLE_MAGIC;
    s[1] = key;
    s[2] = 0;
    s[3] = 0;
    s += 4;
    for (i = 0; i < (size - SAVE_HEADER) / 2; i++) {
        *sum += *s;
        *s ^= key;
        s++;
        if (key == 0) {
            key = 1;
        }
        key = key * 0xB0 % 0xFF53;
    }
}

/* Unscrambles a part of the save: 0 good, -1 not a save, -2 the sum is wrong. */
s32 unscramble_save_part(u16 *s, s32 size) {
    s32 i;
    u16 key;
    u16 sum;
    u16 total;

    if (s[0] != SCRAMBLE_MAGIC) {
        return -1;
    }
    key = s[1];
    sum = s[2];
    total = 0;
    s += 4;
    for (i = 0; i < (size - SAVE_HEADER) / 2; i++) {
        *s ^= key;
        total += *s;
        s++;
        if (key == 0) {
            key = 1;
        }
        key = key * 0xB0 % 0xFF53;
    }
    if (sum != total) {
        return -2;
    }
    return 0;
}

/* The sound of a choice made. */
void request_card_confirm_sound(void) {
    play_bank_sound_default(0, 0);
}

/* The sound of the cursor moving. */
void PlComebackCameraRequest(void) {
    play_bank_sound_default(2, 0);
}
