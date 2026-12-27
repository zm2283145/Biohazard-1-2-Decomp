/* FILE 2 ONLY | engine > not sorted yet > own3_f2.c */
/* More of File 2's own functions of the engine section (no File 1 twin). The symbol list marks the names that are
   guesses; a function whose role is unknown keeps its address name. */
#include "common.h"
#include "menu_ver.h"
#include "mcjob.h"
#include "model.h"
#include "options.h"
#include "sprite2d.h"
#include "src/engine/memory_cards/save_work.h"

extern u8 D_491341[];     /* the voice member playing now */


/* An entry of a sound table: how to play it, and the sound or stream. */
typedef struct {
    s16 kind;
    s16 id;
} SoundTableEntry;

/* A full-screen fade with a float level, as fade.c's LevelFade. */
typedef struct {
    u8 mode;            /* 0x00 */
    s32 wait;           /* 0x04 */
    u32 color;          /* 0x08 */
    f32 level;          /* 0x0C */
    f32 step;           /* 0x10 */
    Rect2D rect;        /* 0x14: the screen; its colour is the fade's with the level as alpha */
} LevelFade;

/* fade.c's FadeArea and AlphaFade: the members used here. */
typedef struct {
    u8 unk0[4];
    s16 x;              /* 0x04 */
    s16 y;
    s16 w;
    s16 h;
} FadeArea;

typedef struct {
    u8 unk0[4];
    s16 active;         /* 0x04 */
    u8 unk6[0xC - 0x6];
    u32 color;          /* 0x0C */
    u8 unk10[4];
    FadeArea *target;   /* 0x14 */
} AlphaFade;

typedef struct F2MenuEntry {
    s32 unk0;
    s32 unk4;
#ifdef VERSION_F2_PAL
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} F2MenuEntry;
#else
    s32 unk8;
    s32 unkC;
} F2MenuEntry;
#endif

typedef struct F2MenuText {
    s32 unk0;
    s32 unk4;
    s32 *unk8;
    F2MenuEntry *unkC;
    s32 unk10;
    s32 unk14;
    char unk18[0x100];
#ifdef VERSION_F2_PAL
    char unk118[0x100];
    char thirdLine[0x100];     /* a third line */
    s32 unk218;
    s32 unk21C;
    s32 unk220;
#else
    char unk118[0x100];
    s32 unk218;
    s32 unk21C;
#endif
} F2MenuText;

extern SoundTableEntry *D_564900[];
extern char gCardPathFmt[];
extern LevelFade gLevelFade;
extern AlphaFade gAlphaFade;
extern s32 D_0024AD78;
extern char D_00243830[];
extern char D_00243838[];

void flSndAllStop(void);
void stop_three_stream_channels(void);
void request_bank_twelve_sound_by_event(s32 event);
void f2_func_001AD420(s32 a, s32 b, s32 c);
void request_voice_member(s32 id, s32 n);
s32 disabled_feature_query_zero(s32 id);
void flSetRenderState(s32 cmd, u32 arg);
void set_blend_mode(s32 a, s32 b);
s32 Sprite2D_DrawRectScreen(Rect2D *r);
void Loading_Request();
void set_alpha_render_state_two();
s32 Render_ApplyState(u8 cmd, u32 arg);
void draw_fullscreen_fade_rect(void);
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
void decode_ff_xor_message_string(s32 src, char *dst);
void func_001C2A50(s32 a, s32 b);
s32 get_session_mode_byte(void);

/* Draws the lines of card message group 0x48, one under the other, below the save screen's own text.
   File 2 only. */
void draw_list_entries_in_column(void) {
    SaveScreenWork *w = gSaveScreenWorkF2;
    s32 x;
    s32 y;
    char **line;

    set_font_square_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    y = w->y + 0x50;
    x = w->x;
    line = get_save_screen_text(0x48);
    while (*line != NULL) {
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(*line);
        y += 0x14;
        line++;
    }
}

/* Keeps the pose of every bone of layer id from n on: its scale and its local matrix's first two rows and translation
   are copied to 0x12C to 0x158 of the bone. Always 1.
   File 2 only. */
s32 save_layer_pose(FlBone *n, u16 id) {
    if (n->layer == id) {
        ((f32 *)n->unk128)[1] = n->cur[0][0];
        ((f32 *)n->unk128)[2] = n->cur[0][1];
        ((f32 *)n->unk128)[3] = n->cur[0][2];
        ((f32 *)n->unk128)[7] = n->local[3][0];
        ((f32 *)n->unk128)[8] = n->local[3][1];
        ((f32 *)n->unk128)[9] = n->local[3][2];
        ((f32 *)n->unk128)[4] = n->local[0][0];
        ((f32 *)n->unk128)[5] = n->local[0][1];
        ((f32 *)n->unk128)[6] = n->local[0][2];
        ((f32 *)n->unk128)[10] = n->local[1][0];
        ((f32 *)n->unk128)[11] = n->local[1][1];
        ((f32 *)n->unk128)[12] = n->local[1][2];
        if (n->child != NULL) {
            save_layer_pose(n->child, id);
        }
    }
    if (n->next != NULL) {
        save_layer_pose(n->next, id);
    }
    return 1;
}

/* Stops the sound on the channels, then plays what entry b of table a says: a bank sound (1), a stream (3), or one of
   eight others (4 to 11) that need the matching bank loaded first. A negative table only stops. Always 0.
   File 2 only. */
s32 play_sound_table_entry(s32 a, s32 b) {
    SoundTableEntry *entry;
    s16 kind;
    u8 cur;

    if (a < 0) {
        flSndAllStop();
        stop_three_stream_channels();
        return 0;
    }
    entry = &D_564900[a][b];
    flSndAllStop();
    stop_three_stream_channels();
    kind = entry->kind;
    switch (kind) {
    case 1:
        request_bank_twelve_sound_by_event(entry->id);
        break;
    case 3:
        f2_func_001AD420(0, entry->id, 0);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        cur = D_491341[0];
        if (cur == 0 || cur != kind - 3) {
            request_voice_member(0, kind - 4);
        }
        f2_func_001AD420(1, entry->id, 5);
        break;
    }
    return 0;
}

/* Sets the card job to extra file n of its save layout (entry n + 4): its path and size, and a bit in f2_unkE4 for each
   of the other extra files. With clear set, the job's buffer is wiped.
   File 2 only. */
void start_save_of_file_n(s32 n, s32 clear) {
    SaveDesc *d;
    s32 idx = n + 4;
    McJob *m = &MemcardWork;
    s32 i;

    d = mc_file_tbl[MemcardWork.layout];
    sprintf(MemcardWork.path, gCardPathFmt, MemcardWork.f2_unk50, d->files[idx].name);
    MemcardWork.size = d->files[idx].size;
    MemcardWork.f2_unkE4 = 0;
    for (i = 4; i < SAVE_FILES; i++) {
        if (idx != i) {
            m->f2_unkE4 |= 1 << i;
        }
    }
    if (clear != 0) {
        /* match: the cast makes the size load before the buffer */
        memset((void *)m->buf, 0, (u32)m->size);
    }
}

/* Draws the full-screen fade in its colour with its level as the alpha, when it is shown and not
   zero (File 1's LevelFade_Draw).
   File 2 only. */
void draw_fade_overlay(void) {
    LevelFade *f = &gLevelFade;
    u32 a;

    if (disabled_feature_query_zero(0x58) == 0 && gLevelFade.wait != 0) {
        a = (u32)(255.0f * f->level);
        if (a != 0) {
            flSetRenderState(0x6C, 0);
            flSetRenderState(0xD, 0);
            flSetRenderState(0x5F, 5);
            flSetRenderState(0x60, 0);
            f->rect.color = (f->color & 0xFFFFFF) | ((a & 0xFF) << 24);
            set_blend_mode(4, 5);
            Sprite2D_DrawRectScreen(&gLevelFade.rect);
        }
    }
}

/* The brightness option: above 0x80 the screen is brightened (added white, alpha level - 0x80), below it darkened
   (black, alpha (0x80 - level) * 2); 0x80 draws nothing.
   File 2 only. */
void draw_brightness_overlay(void) {
    Rect2D r;
    u32 v = gOptions.brightness;
    s32 c;

    if (v != 0x80) {
        if (v > 0x80) {
            set_blend_mode(4, 1);
            v -= 0x80;
            c = 0xFF;
        } else {
            set_blend_mode(4, 5);
            c = 0;
            v = 0x80 - v;
            v *= 2;
        }
        r.x1 = 640;
        r.y0 = 0;
        r.y1 = 448;
        r.x0 = 0;
        r.color = c | ((c << 8) | ((v << 24) | (c << 16)));
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x6C, 0);
        set_blend_mode(4, 5);
        Sprite2D_DrawRectScreen(&r);
    }
}

/* The frame's screen effects (File 1's Fade_DrawFullAndArea): clears the screen to black, draws the fade to black when
   the first option is 0, then the coloured fade over its area, or a rectangle with no alpha when there is none.
   File 2 only. */
void draw_screen_effects_f2(void) {
    Rect2D r;
    AlphaFade *f = &gAlphaFade;

    D_0024AD78 = 0;
    set_alpha_render_state_two();
    Loading_Request();
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    set_blend_mode(4, 5);
    if (D_0024AD78 == 0) {
        Render_ApplyState(0x6C, 1);
        Sprite2D_FillScreenRect(0, 0);
        Render_ApplyState(0x6C, 0);
        D_0024AD78 = 1;
    }
    if (gOptions.inGame == 0) {
        draw_fullscreen_fade_rect();
    }
    if (disabled_feature_query_zero(0x58) == 0) {
        if (f->active == 0) {
            r.x0 = 0;
            r.x1 = 640;
            r.y0 = 0;
            r.y1 = 448;
            r.color = 0;
        } else {
            r.x0 = f->target->x;
            r.y0 = f->target->y;
            r.x1 = r.x0 + f->target->w;
            r.y1 = r.y0 + f->target->h;
            r.color = f->color;
        }
        Sprite2D_DrawRectScreen(&r);
    }
}

#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
void draw_text_no_shadow(char *text);

/* The save screen's yes/no choice drawn without the text's shadow, for mode 4.
   US and PAL File 2 only. */
void draw_save_yes_no_choice_no_shadow(char **text, SaveScreenWork *w) {
    if (gOptions.unk3 == 2) {
        draw_text_no_shadow(D_00243830);
    } else {
        draw_text_no_shadow(D_00243838);
    }
    if (w->cursor == 0) {
        set_active_font_packed_rgba(0x80000080);
    } else {
        set_active_font_packed_rgba(0x80808080);
    }
    draw_text_no_shadow(text[4]);
    set_active_font_packed_rgba(0x80808080);
    draw_text_no_shadow(text[6]);
    if (w->cursor == 1) {
        set_active_font_packed_rgba(0x80000080);
    } else {
        set_active_font_packed_rgba(0x80808080);
    }
    draw_text_no_shadow(text[5]);
}
#endif

/* Draws the save screen's yes/no choice, the chosen one in red (File 1's draw_yes_no_choice), after the string
   D_00243830 or D_00243838.
   File 2 only. */
void draw_save_yes_no_choice(void) {
    SaveScreenWork *w = gSaveScreenWorkF2;
    char **text;

    if (w->yesNo != 0) {
        text = get_save_screen_text(1);
        set_font_square_size(0x14);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        if (w->mode == 4) {
            draw_save_yes_no_choice_no_shadow(text, w);
            return;
        }
#endif
        if (gOptions.unk3 == 2) {
            draw_text_at_cursor(D_00243830);
        } else {
            draw_text_at_cursor(D_00243838);
        }
        if (w->cursor == 0) {
            set_active_font_packed_rgba(0x80000080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        draw_text_at_cursor(text[4]);
        set_active_font_packed_rgba(0x80808080);
        draw_text_at_cursor(text[6]);
        if (w->cursor == 1) {
            set_active_font_packed_rgba(0x80000080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        draw_text_at_cursor(text[5]);
    }
}

/* Loads the next entry of a menu's list: its two numbers, and up to two of its message strings. The lines' offsets
   depend on how many strings it has.
   File 2 only. */
void load_next_timed_text(F2MenuText *m) {
    s32 n;

    m->unk10 = m->unkC->unk0;
    m->unk14 = m->unkC->unk4;
    m->unk18[0] = 0;
    m->unk118[0] = 0;
#ifdef VERSION_F2_PAL
    m->thirdLine[0] = 0;
#endif
    n = 0;
    if (m->unkC->unk8 != -1) {
        decode_ff_xor_message_string(m->unk8[m->unkC->unk8], m->unk18);
        n++;
    }
#ifdef VERSION_F2_PAL
    if (m->unkC->unkA != -1) {
        decode_ff_xor_message_string(m->unk8[m->unkC->unkA], m->unk118);
        n++;
    }
    if (m->unkC->unkC != -1) {
        decode_ff_xor_message_string(m->unk8[m->unkC->unkC], m->thirdLine);
        n++;
    }
#else
    if (m->unkC->unkC != -1) {
        decode_ff_xor_message_string(m->unk8[m->unkC->unkC], m->unk118);
        n++;
    }
#endif
    m->unkC++;
    switch (n) {
    case 0:
#ifdef VERSION_F2_PAL
        m->unk220 = 0;
#endif
        m->unk21C = 0;
        m->unk218 = 0;
        break;
    case 1:
        m->unk218 = 0x176;
        m->unk21C = 0;
#ifdef VERSION_F2_PAL
        m->unk220 = 0;
#endif
        break;
    case 2:
        m->unk218 = 0x176;
        m->unk21C = m->unk218 + 0x18;
#ifdef VERSION_F2_PAL
        m->unk220 = 0;
        break;
    case 3:
        m->unk218 = 0x16A;
        m->unk21C = m->unk218 + 0x18;
        m->unk220 = m->unk21C + 0x18;
#endif
        break;
    }
}

extern F2MenuText D_003160B0;
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 c, s32 d, void *s);

/* Runs the timed message list one frame: waits for the entry's start frame, shows its lines until its end frame,
   then loads the next one.
   File 2 only. */
void func_001C2930(void) {
    F2MenuText *m = &D_003160B0;

    switch (m->unk0) {
    case 0:
        break;
    case 1:
    wait:
        if (m->unk4 < m->unk10) {
            break;
        }
        m->unk0++;
    case 2:
        if (m->unk4 >= m->unk14) {
            if (m->unkC->unk0 < 0) {
                m->unk0 = 0;
                break;
            }
            load_next_timed_text(m);
            m->unk0 = 1;
            goto wait;
        }
        if (m->unk18[0] != 0 && m->unk218 != 0) {
            create_text_message_unless_suppressed(1, 0, m->unk218, 1, 0x18, m->unk18);
        }
        if (m->unk118[0] != 0 && m->unk21C != 0) {
            create_text_message_unless_suppressed(1, 0, m->unk21C, 1, 0x18, m->unk118);
        }
#ifdef VERSION_F2_PAL
        if (m->thirdLine[0] != 0 && m->unk220 != 0) {
            create_text_message_unless_suppressed(1, 0, m->unk220, 1, 0x18, m->thirdLine);
        }
#endif
        break;
    }
    if (m->unk0 != 0) {
        m->unk4++;
    }
}

/* Save screen: asks whether to try again (message 0x37 or 0x35 by the first option; File 1's
   save_screen_ask_quit_unsaved), then starts job kind 1 on yes. Returns 0 on no.
   File 2 only. */
s32 card_confirm_msg37(SaveScreenWork *w) {
    u16 pressed;

    switch (w->step) {
    case 0:
        if (gOptions.inGame == 0) {
            w->msg = 0x37;
        } else {
            w->msg = 0x35;
        }
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
        /* fallthrough */
    case 1:
        pressed = w->pressed;
        if (pressed & PAD_OK) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                func_001C2A50(w->mode, 1);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((pressed & 8) && w->cursor == 0) || ((pressed & 4) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->wait = 5;
        }
    }
    return 1;
}

/* Save screen: the same code as card_confirm_msg37, for another of the work's states.
   File 2 only. */
s32 card_confirm_msg37_twin(SaveScreenWork *w) {
    u16 pressed;

    switch (w->step) {
    case 0:
        if (gOptions.inGame == 0) {
            w->msg = 0x37;
        } else {
            w->msg = 0x35;
        }
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
        /* fallthrough */
    case 1:
        pressed = w->pressed;
        if (pressed & 0x20) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                func_001C2A50(w->mode, 1);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((pressed & 8) && w->cursor == 0) || ((pressed & 4) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->wait = 5;
        }
    }
    return 1;
}

/* Save screen: as card_confirm_msg37 with message 0x38 and job kind 2 (File 1's save_screen_ask_quit_unloaded).
   File 2 only. */
s32 card_confirm_msg38(SaveScreenWork *w) {
    u16 pressed;

    switch (w->step) {
    case 0:
        w->msg = 0x38;
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
        /* fallthrough */
    case 1:
        pressed = w->pressed;
        if (pressed & PAD_OK) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                func_001C2A50(w->mode, 2);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((pressed & 8) && w->cursor == 0) || ((pressed & 4) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->wait = 5;
        }
    }
    return 1;
}

/* Save screen: the same code as card_confirm_msg38, for another of the work's states.
   File 2 only. */
s32 card_confirm_msg38_twin(SaveScreenWork *w) {
    u16 pressed;

    switch (w->step) {
    case 0:
        w->msg = 0x38;
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
        /* fallthrough */
    case 1:
        pressed = w->pressed;
        if (pressed & 0x20) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                func_001C2A50(w->mode, 2);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((pressed & 8) && w->cursor == 0) || ((pressed & 4) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->wait = 5;
        }
    }
    return 1;
}

/* Save screen: asks message 0x47, with the lines of group 0x48 drawn below it when offline; starts job kind 1 on no and
   returns 0 on yes.
   File 2 only. */
s32 card_confirm_msg47_with_list(SaveScreenWork *w) {
    u16 pressed;

    switch (w->step) {
    case 0:
        w->msg = 0x47;
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        if (get_session_mode_byte() == 0) {
            register_unique_render_callback_up(draw_list_entries_in_column);
        }
        w->step++;
        /* fallthrough */
    case 1:
        pressed = w->pressed;
        if (pressed & PAD_OK) {
            w->msg = 0;
            request_card_confirm_sound();
            if (get_session_mode_byte() == 0) {
                unregister_render_callback(draw_list_entries_in_column);
            }
            w->yesNo = 0;
            if (w->cursor == 0) {
                func_001C2A50(w->mode, 1);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((pressed & 8) && w->cursor == 0) || ((pressed & 4) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->wait = 5;
        }
    }
    return 1;
}
