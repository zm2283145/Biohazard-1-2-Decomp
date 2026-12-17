// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | menus > title screen > title.c */
#include "common.h"
#include "options.h"
#include "task.h"
#include "sce.h"
#include "system.h"
#include "ps2mem.h"
#include "demopages.h"
#include "demoui.h"

/* DEMO.BIN: the title screen and its menus, attract mode. Its task runs in slot 4. */

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;

typedef struct {
    s8 state;           /* 0x00 */
    s8 sub;             /* 0x01 */
    s8 step;            /* 0x02 */
    s8 unk3;            /* 0x03 */
    s8 unk4;            /* 0x04 */
    u8 unk5;
    s8 unk6;            /* 0x06 */
    u8 unk7;
    s16 unk8;           /* 0x08: timer */
    s16 unkA;           /* 0x0A */
    u8 unkC;            /* 0x0C */
    u8 unkD[3];
    s32 tex[16];        /* 0x10: texture handles (six from demo_com.tex) */
    u16 held;           /* 0x50 */
    u16 pressed;        /* 0x52 */
    u16 repeat;         /* 0x54: pressed or repeating */
    u16 heldStick;      /* 0x56: with the left stick as the d-pad */
    u16 pressedStick;   /* 0x58 */
    u16 any;            /* 0x5A */
    s32 skip;           /* 0x5C: start was pressed */
    s32 unk60;          /* 0x60 */
    s32 unk64;          /* 0x64 */
    s32 unk68;          /* 0x68 */
    s32 unk6C;          /* 0x6C */
    s32 unk70;          /* 0x70 */
#ifdef VERSION_F2
    u8 visible[16];     /* 0x74: menu pictures shown */
    s32 itemTex[16];    /* 0x84: their textures */
#else
    u8 visible[13];     /* 0x74: menu pictures shown */
    u8 unk81[3];
    s32 itemTex[13];    /* 0x84: their textures */
    u8 unkB8[0xC];
#endif
    Sprite2D items[10]; /* 0xC4: 0 background, 1 frame, 2 flash, 3 logo, 4.. the menu entries */
    u8 unk18C[0x204 - 0x18C];
    s16 sel;            /* 0x204: entry being highlighted */
    s16 blink;          /* 0x206 */
    u8 unk208[4];
    s32 unk20C;         /* 0x20C */
    s32 demo;           /* 0x210: attract movie to play next */
    u8 unk214[0x224 - 0x214];
#ifdef VERSION_F2
    s8 f2_unk224[4];    /* File 2's is 0x228 bytes (0x225: func_00550AD0's step) */
#endif
} TitleWork;

extern TitleWork *D_0023BE34;
extern u8 *D_003065F4[];    /* (Options) work memory for the title */
extern u8 D_003065A1[];     /* (Options) */
extern u8 D_003065C3[];     /* (Options) */
extern u8 D_003065BB[];     /* (Options) */
extern u8 D_00306659[];     /* (Options) how the title was entered */
#ifdef VERSION_F2
extern u8 D_002F88B0[0x36];
#else
extern u8 D_002F88B0[0x30];
#endif
extern u8 D_002F88D1[];

void load_netdnas_overlay(void);
void func_001D6CD0(void);
#ifdef VERSION_F2
void load_overlay_4_or_6(s32 on);     /* File 2's load_netdnas_overlay takes a flag */
void func_001DAC60(void);       /* File 2's func_001D6CD0 */
#endif
void func_001B69B0(void);
void set_callback_slot_cleanup(s16 slot, void (*onKill)(void));
void load_demo_common_textures(void *p);
void load_font_and_start_text_list(u32 mode);
void release_common_ui_keys_1_to_6(void);
void clr_eft_work(void);
void func_00540220(Task *t);

/* Resets the title screen's counters and moves it to its first state. */
void func_005403B0(TitleWork *w) {
    w->unk70 = 0;
    w->unk68 = w->unkC;
    w->unk6C = 0;
    w->state = 1;
    w->sub = 0;
    w->unk8 = 0;
    w->unk6 = 1;
}

/* Moves the title screen to state 2, substate 5 and clears its menu data. */
void func_00540BB0(TitleWork *w) {
    w->state = 2;
    w->sub = 5;
    w->unk64 = 0;
#ifdef VERSION_F2
    w->unk68 = 0;
#else
    w->unk68 = D_002F88D1[0];
#endif
    memset(D_002F88B0, 0, sizeof(D_002F88B0));
    D_002F88D1[0] = w->unk68;
}

/* When the title's task ends. */
void func_00540C10(void) {
    release_common_ui_keys_1_to_6();
    clr_eft_work();
}

void func_005400D0(Task *t) {
#ifdef VERSION_F2
    load_overlay_4_or_6(1);
    func_001DAC60();
#else
    load_netdnas_overlay();
    func_001D6CD0();
#endif
    D_0023BE34 = (TitleWork *)D_003065F4[0];
    memset(D_0023BE34, 0, sizeof(TitleWork));
    if (D_003065A1[0] == 0) {
        D_0023BE34->unk20C = 5;
    } else {
        D_0023BE34->unk20C = 6;
    }
    D_0023BE34->unk4 = 0;
    D_0023BE34->state = 0;
    D_0023BE34->sub = 0;
    func_001B69B0();
    D_00306590.unk0 = 0;
    if (D_003065C3[0] != 0) {
        D_003065C3[0] = 0;
        D_0023BE34->state = 1;
        func_005403B0(D_0023BE34);
    }
    t->step++;
    set_callback_slot_cleanup(4, func_00540C10);
    load_demo_common_textures(D_0023BE34->tex);
#ifdef VERSION_F2
    D_0023BE34->unk68 = 0;
#endif
    switch (D_00306659[0]) {
    case 1:
        D_003065BB[0] = 0;
        load_font_and_start_text_list(6);
        func_005403B0(D_0023BE34);
        D_00306659[0] = 0;
        break;
    case 0:
    case 2:
        D_00306659[0] = 0;
        break;
    case 3:
        func_00540BB0(D_0023BE34);
        break;
    }
}

/* Runs the title task's current step. */
void func_00540080(Task *t) {
    switch (t->step) {
    case 0:
        func_005400D0(t);
        break;
    case 1:
        func_00540220(t);
        break;
    }
}

/* --- the title loop --- */

extern volatile s32 D_003064D0[];    /* pads: pressed */
extern volatile s32 D_003064D8[];    /* held */
extern volatile s32 D_003064E8[];    /* repeating */

void func_00540340(TitleWork *w);
void func_00540450(TitleWork *w);
void func_00540A50(TitleWork *w);
void func_00540E30(TitleWork *w);
void func_00540F30(TitleWork *w);
void func_005412A0(TitleWork *w);
void func_001BA7A0(s16 id);
void cancel_profile_fade_clear_fullscreen(void);

/* Reads the first pad's buttons into the title screen's work area and runs the handler for its current state. */
void func_00540220(Task *t) {
    D_0023BE34->held = D_003064D8[0];
    D_0023BE34->pressed = D_003064D0[0];
    D_0023BE34->repeat = (u16)D_003064E8[0] | D_0023BE34->pressed;
    D_0023BE34->heldStick = (u16)((u32)(D_003064D8[0] & 0xF0000) >> 16) | D_0023BE34->held;
    D_0023BE34->pressedStick = (u16)((u32)(D_003064D0[0] & 0xF0000) >> 16) | D_0023BE34->pressed;
    D_0023BE34->any = D_0023BE34->repeat | ((u16)((u32)(D_003064E8[0] & 0xF0000) >> 16) | D_0023BE34->pressedStick);
    switch (D_0023BE34->state) {
    case 0:
        func_00540340(D_0023BE34);
        break;
    case 1:
        func_00540450(D_0023BE34);
        break;
    case 2:
        func_00540A50(D_0023BE34);
        break;
    }
}

/* State 0: the logos and the attract mode. */
#ifdef VERSION_F2
void func_0054FE60(TitleWork *w);
#endif

/* Runs the handler for the title screen's current substate. */
void func_00540340(TitleWork *w) {
    switch (w->sub) {
#ifdef VERSION_F2   /* File 2 has a screen of its own first */
    case 0:
        func_0054FE60(w);
        break;
    case 1:
        func_00540F30(w);
        break;
    case 2:
        func_005412A0(w);
        break;
    case 3:
        func_00540E30(w);
        break;
#else
    case 0:
        func_00540E30(w);
        break;
    case 2:
        func_00540F30(w);
        break;
    case 1:
        func_005412A0(w);
        break;
#endif
    }
}

/* Sets the title screen to its first sub-mode and clears its step and counters. */
static void func_00540C40(TitleWork *w) {
    w->sub = 0;
    w->step = 0;
    w->unk3 = 0;
    w->unk8 = 0;
    w->unkA = 0;
    w->unk60 = 0;
}

/* Resets the title screen's step, counters and substate (File 2 returns to the first screen). */
void func_00540C60(TitleWork *w) {
#ifdef VERSION_F2   /* File 2: back to the first screen, keeping skip */
    w->sub = 0;
#else
    w->sub = 2;
#endif
    w->step = 0;
    w->unk3 = 0;
    w->unk8 = 0;
    w->unkA = 0;
    w->unk60 = 0;
#ifndef VERSION_F2
    w->skip = 0;
#endif
}

/* Start pressed? */
s32 func_00540CB0(TitleWork *w) {
    if (w->pressed & 0x8000) {
        w->skip = 1;
        return 1;
    }
    return 0;
}

void admit_texture_palette_residency(s32 n, s32 *handles);
void initialize_render_state_if_flag_clear(void);
void flSetRenderState(s32 cmd, u32 arg);
void publish_combined_render_mode(s32 a, s32 b);
s32 emit_textured_sprite_from_desc(Sprite2D *s);

/* A picture with texture handle tex. */
void func_005415E0(s32 tex, Sprite2D *s) {
    if (tex != 0) {
        initialize_render_state_if_flag_clear();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        admit_texture_palette_residency(1, &tex);
        flSetRenderState(4, tex);
        publish_combined_render_mode(4, 5);
        emit_textured_sprite_from_desc(s);
    }
}

extern u8 D_00558070[];
extern u8 D_00558071;
extern u8 D_00558072;
extern u8 D_00558073[];
#ifdef VERSION_F2
extern Sprite2D D_00558080[14];
#else
Sprite2D D_00558080[14] = {
    { 50, 96, 540, 256, 0xFFFFFFFF, 0, 0, 512, 256 },
    { 0, 48, 640, 352, 0xFFFFFFFF, 0, 0, 512, 352 },
    { 80, 96, 479, 160, 0xFFFFFFFF, 0, 352, 479, 512 },
    { 156, 400, 336, 16, 0xFFFFFFFF, 0, 384, 336, 400 },
    { 256, 256, 128, 20, 0xFFFFFFFF, 0, 432, 128, 452 },
    { 244, 280, 152, 20, 0xFFFFFFFF, 0, 452, 152, 472 },
    { 252, 304, 136, 20, 0xFFFFFFFF, 256, 456, 392, 476 },
    { 236, 328, 168, 20, 0xFFFFFFFF, 256, 384, 424, 404 },
    { 278, 352, 84, 20, 0xFFFFFFFF, 156, 452, 240, 472 },
    { 256, 376, 128, 20, 0xFFFFFFFF, 128, 432, 256, 452 },
    { 270, 280, 108, 20, 0xFFFFFFFF, 256, 476, 364, 496 },
    { 280, 304, 88, 20, 0xFFFFFFFF, 364, 476, 452, 496 },
    { 292, 304, 56, 20, 0xFFFFFFFF, 452, 476, 508, 496 },
    { 212, 320, 220, 20, 0xFFFFFFFF, 0, 492, 220, 511 },
};
#endif

/* Draws picture tex with sprite src (copied into s) in the given colour. (Copying from a table
   entry that isn't 16-byte aligned makes MW copy word by word, as the original does.) */
static inline void DrawPicAt(s32 tex, Sprite2D *s, Sprite2D *src, u32 color) {
    *s = *src;
    s->color = color;
    func_005415E0(tex, s);
}

/* The title pictures: the logo (0), or the three title parts (1). */
void func_00541680(TitleWork *w, s32 which) {
    Sprite2D s;

    switch (which) {
    case 0:
        DrawPicAt(w->tex[D_00558070[0]], &s, &D_00558080[0], 0xFFFFFFFF);
        break;
    case 1:
        DrawPicAt(w->tex[D_00558070[1]], &s, &D_00558080[1], 0xFF555555);
        DrawPicAt(w->tex[D_00558070[2]], &s, &D_00558080[2], 0xFFCCCCCC);
        DrawPicAt(w->tex[D_00558070[3]], &s, &D_00558080[3], 0xFFFFFFFF);
        break;
    }
}

/* Sub 0: the splash, 160 frames (start skips to the last 20). */
void func_00540E30(TitleWork *w) {
    switch (w->step) {
    case 0:
        w->unk8 = 0xA0;
        func_001BA7A0(8);
        w->step++;
        break;
    case 1:
        if (w->unk8 > 0x15 && func_00540CB0(w) != 0) {
            w->unk8 = 0x14;
        } else if (--w->unk8 <= 0) {
            w->step++;
        }
        if (w->unk8 == 0x14) {
            func_001BA7A0(7);
        }
        func_00541680(w, 0);
        break;
    case 2:
        cancel_profile_fade_clear_fullscreen();
        func_00540C60(w);
        break;
    }
}

/* --- sub 2: the opening movie, then the title screen; after a while the attract movie --- */

s32 disabled_feature_query_zero(s32 slot);
void stop_three_stream_channels(void);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 frames);
void unregister_render_callback(void (*fn)(void));
void request_bank_twelve_sound_by_event(s32 a);
s32 func_0034A290(void);    /* SUBMAIN: movie state, 2 finished */
void func_0034A7E0(void);   /* SUBMAIN: start the movie */
void func_00349E20(void);   /* SUBMAIN: stop it */
f32 func_00191B60(f32 x);   /* sin */

/* Sets the title screen to its second sub-mode and clears its step and counters. */
void func_00540C90(TitleWork *w) {
    w->sub = 1;
    w->step = 0;
    w->unk3 = 0;
    w->unk8 = 0;
    w->unkA = 0;
    w->unk60 = 0;
}

/* To the main menu. */
void func_00540CD0(TitleWork *w) {
    w->state = 1;
    w->sub = 0;
    w->step = 0;
    w->unk3 = 0;
    w->unk8 = 0;
    w->unkA = 0;
    w->unk60 = 0;
    w->skip = 0;
    w->unk6 = 1;
}

extern u8 D_0055807D[];
extern Sprite2D D_00558184;     /* "PRESS START" */
extern f32 D_00239CB0;          /* pi * 2 (gp) */

/* "PRESS START", pulsing. */
void func_00540D00(TitleWork *w) {
    Sprite2D s;
    u32 a;

    w->unk60 = (w->unk60 + 0x300) & 0x7FFF;
    a = 255.0f * func_00191B60(D_00239CB0 * (f32)(u32)(u16)w->unk60 / 65536.0f);
    a = (a << 24) | 0xFFFFFF;
    DrawPicAt(w->tex[D_0055807D[0]], &s, &D_00558080[13], a);   /* D_00558184 */
}

/* Stops the movie: wait 10 frames for it, 1 if none is running. */
void func_005411F0(TitleWork *w) {
    if (disabled_feature_query_zero(0xE) == 0) {
        func_00349E20();
        w->unk8 = 0xA;
    } else {
        w->unk8 = 1;
    }
}

/* Runs a step unless the feature is disabled. */
void func_00541240(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        func_0034A7E0();
    }
}

/* Empty function. */
void func_00541FA0(void) {
}

#ifdef VERSION_F2
void func_0054FAA0(void);       /* File 2's func_00541240 */
void func_0054F210(TitleWork *w);
void func_00550C10(void);
void stop_stream_channel(s32 stream);
void prepare_stream_channel_afs_start(s32 stream, s32 a, s32 name, s32 b);
void conditionally_release_stream_start_wait(s32 stream);
extern char D_0056C070[];
#define MOVIE_FADE 0
#else
#define MOVIE_FADE 1
#endif

#ifdef VERSION_F2
extern u32 D_00311D34[];
extern u16 D_0056CA80[5];       /* the last five buttons pressed (D_0056CA88 the newest) */
extern u16 D_0056CA88;
extern u16 D_00568C10[5];       /* the code */
void func_001B0300(void);
void *memset(void *dst, s32 c, u32 n);

/* File 2: from 0xC3501 on D_00311D34, watches the buttons for the code D_00568C10; 1 when entered. */
s32 func_00550AD0(TitleWork *w) {
    s32 i;

    if (D_00311D34[0] < 0xC3501) {
        return 0;
    }
    switch (w->f2_unk224[1]) {
    case 0:
        w->f2_unk224[1]++;
        memset(D_0056CA80, 0, 5);   /* @bug: 5 bytes of the 10 */
    case 1:
        if (w->pressed != 0) {
            for (i = 0; i < 4; i++) {
                D_0056CA80[i] = D_0056CA80[i + 1];
            }
            D_0056CA80[4] = w->pressed;
            for (i = 0; i < 5; i++) {
                if (D_0056CA80[i] != D_00568C10[i]) {
                    return 0;
                }
            }
            w->f2_unk224[1]++;
            request_bank_twelve_sound_by_event(0x1A);
            func_001B0300();
            w->f2_unk224[1] = 0;
            return 1;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
#endif

void func_00540F30(TitleWork *w) {
    switch (w->step) {
    case 0:
#ifdef VERSION_F2   /* File 2 plays a sound of its own over the movie */
        func_0054FAA0();
        prepare_stream_channel_afs_start(0, 0, (s32)D_0056C070, 0);
        w->unk8 = 0x96;
#else
        func_00541240();
        w->unk8 = 0x14;
#endif
        w->step++;
        break;
    case 1:
        w->unk8--;
        if (disabled_feature_query_zero(0xE) != 0) {
            if (w->unk8 <= 0) {
                w->unk8 = 0x14;
                w->step++;
            }
        } else if (func_0034A290() == 2 || w->unk8 <= 0) {
#ifdef VERSION_F2
            conditionally_release_stream_start_wait(0);
#endif
            w->unk8 = 0x14;
            w->step++;
        }
        func_001BA7A0(8);
        break;
    case 2:
        if (--w->unk8 == 0) {
            w->unk8 = 0x3C0;
            w->step++;
        }
        break;
    case 3:
#ifdef VERSION_F2
        if (func_00550AD0(w) != 0) {
            w->unk8 = 0xA0;
        }
#endif
        if (w->skip != 0) {
            if (w->unk8 > 0x14) {
                w->unk8 = 0x14;
                configure_stream_channel_level_ramp(MOVIE_FADE, 0, 0x14);
                func_001BA7A0(7);
            } else if (w->unk8 < 2) {
                w->unk8 = 1;
            }
            request_bank_twelve_sound_by_event(0);
            w->step = 5;
            break;
        }
        if (w->unk8 <= 1 || func_00540CB0(w) == 0) {
            if (--w->unk8 <= 0) {
                func_005411F0(w);
#ifdef VERSION_F2
                stop_stream_channel(0);
#endif
                w->step++;
            } else if (w->unk8 == 0x14) {
                configure_stream_channel_level_ramp(MOVIE_FADE, 0, 0x14);
                func_001BA7A0(7);
            }
        }
        func_00540D00(w);
        break;
    case 4:
        if (--w->unk8 <= 0) {
            cancel_profile_fade_clear_fullscreen();
#ifdef VERSION_F2
            func_0054F210(w);
            unregister_render_callback(func_00550C10);
#else
            func_00540C90(w);
            unregister_render_callback(func_00541FA0);
#endif
        }
        break;
    case 5:
        if (--w->unk8 <= 0) {
            stop_three_stream_channels();
            func_005411F0(w);
            w->unk8 = 0xA;
            w->step++;
        }
        break;
    case 6:
        if (--w->unk8 <= 0) {
            cancel_profile_fade_clear_fullscreen();
            func_00540CD0(w);
        }
        break;
    }
}

void prepare_stream_channel_afs_start(s32 stream, s32 a, s32 name, s32 b);   /* play an ADX file */
void conditionally_release_stream_start_wait(s32 stream);                                     /* stop an ADX stream */
void func_0034AFB0(s32 which);  /* SUBMAIN: an attract movie */
extern char D_0055FC70[];       /* "demo/battle.adx" */
extern char D_0055FC80[];       /* "demo/hint.adx" */
#ifdef VERSION_F2
void register_unique_render_callback_up(void (*fn)(void));
void func_0054F1C0(TitleWork *w);
void func_0054F1E0(TitleWork *w);
void func_0054F3D0(void);
extern char D_0056C0B0[];
extern char D_0056C0D0[];
#define ATTRACT_ADX0 D_0056C0B0
#define ATTRACT_ADX1 D_0056C0D0
#else
#define ATTRACT_ADX0 D_0055FC70
#define ATTRACT_ADX1 D_0055FC80
#endif

/* Sub 1: attract mode, the two demo movies in turn (each with its own sound). */
/* NOT USED BY FILE 2: its own is not finished yet. */
/* File 2: 5 instructions differ (the registers after unregister_render_callback in step 3), so File 2 still links
   its assembly. */
void func_005412A0(TitleWork *w) {
    switch (w->step) {
    case 0:
        w->step++;
        if (disabled_feature_query_zero(0xE) != 0) {
            w->unk8 = 1;
        } else {
            w->unk8 = 0x96;
            func_0034AFB0(w->demo);
            if (w->demo == 0) {
                prepare_stream_channel_afs_start(MOVIE_FADE, 0, (s32)ATTRACT_ADX0, 0);
            } else {
                prepare_stream_channel_afs_start(MOVIE_FADE, 0, (s32)ATTRACT_ADX1, 0);
            }
        }
        w->demo ^= 1;
        func_001BA7A0(8);
        break;
    case 1:
        w->unk8--;
        if (disabled_feature_query_zero(0xE) != 0) {
            if (w->unk8 <= 0) {
                w->unk8 = 0x3C0;
                w->step++;
            }
#ifdef VERSION_F2
        } else if (func_0034A290() == 2 || w->unk8 <= 0) {
            if (w->demo == 1) {
                w->unk8 = 0x349;
            } else {
                w->unk8 = 0x2B0;
            }
            conditionally_release_stream_start_wait(0);
            register_unique_render_callback_up(func_0054F3D0);
#else
        } else if (func_0034A290() == 2 || w->unk8 <= 0) {
            if (w->demo == 1) {
                w->unk8 = 0x20A;
            } else {
                w->unk8 = 0x45F;
            }
            conditionally_release_stream_start_wait(1);
#endif
            w->step++;
        }
        func_001BA7A0(8);
        break;
    case 2:
        if (w->skip != 0) {
            if (w->unk8 > 0x14) {
                w->unk8 = 0x14;
                configure_stream_channel_level_ramp(MOVIE_FADE, 0, 0x14);
                func_001BA7A0(7);
            } else if (w->unk8 < 2) {
                w->unk8 = 1;
            }
            w->step = 4;
            break;
        }
        if (w->unk8 <= 1 || func_00540CB0(w) == 0) {
            if (--w->unk8 <= 0) {
                func_005411F0(w);
                w->step++;
            } else if (w->unk8 == 0x14) {
                configure_stream_channel_level_ramp(MOVIE_FADE, 0, 0x14);
                func_001BA7A0(7);
            }
        }
        break;
    case 3:
        if (--w->unk8 <= 0) {
            cancel_profile_fade_clear_fullscreen();
#ifdef VERSION_F2
            unregister_render_callback(func_0054F3D0);
            if (w->skip == 1) {
                func_0054F1E0(w);
            } else if (w->demo == 0) {
                func_0054F1C0(w);
            } else {
                func_0054F1E0(w);
            }
#else
            if (w->skip == 1) {
                func_00540C60(w);
            } else if (w->demo == 0) {
                func_00540C40(w);
            } else {
                func_00540C60(w);
            }
#endif
        }
        break;
    case 4:
        if (--w->unk8 <= 0) {
            stop_three_stream_channels();
            func_005411F0(w);
#ifdef VERSION_F2
            unregister_render_callback(func_0054F3D0);
#endif
            w->unk8 = 2;
            w->step++;
        }
        break;
    case 5:
        if (--w->unk8 <= 0) {
            cancel_profile_fade_clear_fullscreen();
#ifdef VERSION_F2
            func_0054F1E0(w);
#else
            func_00540C60(w);
#endif
        }
        break;
    }
}

#ifdef VERSION_F2
void func_0034E310(void);   /* SUBMAIN: File 2's first movie */
s32 func_0034A2F0(void);
extern char D_0056C110[];

/* File 2's sub 0: its first movie and sound; start skips it. */
void func_0054FE60(TitleWork *w) {
    switch (w->step) {
    case 0:
        w->step++;
        if (disabled_feature_query_zero(0xE) != 0) {
            w->unk8 = 1;
        } else {
            w->unk8 = 0x96;
            func_0034E310();
            prepare_stream_channel_afs_start(0, 0, (s32)D_0056C110, 0);
        }
        func_001BA7A0(8);
        break;
    case 1:
        w->unk8--;
        if (disabled_feature_query_zero(0xE) != 0) {
            if (w->unk8 <= 0) {
                w->unk8 = 0x3C0;
                w->step++;
            }
        } else if (func_0034A290() == 2 || w->unk8 <= 0) {
            conditionally_release_stream_start_wait(0);
            w->unk8 = 0x1842;
            w->step++;
        }
        func_001BA7A0(8);
        break;
    case 2:
        if (w->skip != 0) {
            if (w->unk8 > 0x14) {
                w->unk8 = 0x14;
                configure_stream_channel_level_ramp(0, 0, 0x14);
                func_001BA7A0(7);
            } else if (w->unk8 < 2) {
                w->unk8 = 1;
            }
            w->step = 4;
            break;
        }
        if (w->unk8 <= 1 || func_00540CB0(w) == 0) {
            w->unk8--;
            if (w->unk8 == 0) {
                func_005411F0(w);
                w->step++;
            }
        }
        break;
    case 3:
        if (func_0034A2F0() == 0) {
            stop_three_stream_channels();
            cancel_profile_fade_clear_fullscreen();
            func_0054F1E0(w);
        }
        break;
    case 4:
        if (--w->unk8 <= 0) {
            stop_three_stream_channels();
            func_005411F0(w);
            w->unk8 = 2;
            w->step++;
        }
        break;
    case 5:
        if (--w->unk8 <= 0) {
            cancel_profile_fade_clear_fullscreen();
            func_0054F1E0(w);
        }
        break;
    }
}
#endif

/* --- state 1: the main menu --- */

void func_00541270(TitleWork *w);
void func_00541800(TitleWork *w);
void func_005403E0(TitleWork *w);
void func_00540940(TitleWork *w, s32 a, s32 n);
void request_port0_vibration_gated(s32 a);
void func_001B9140(s32 frames);

/* File 2's menu has a second entry that returns to the attract loop, and only moves once the highlight has caught up
   with the chosen entry. */
#ifdef VERSION_F2
void func_0054FAD0(TitleWork *w);   /* File 2's func_00541270 */
void query_disabled_feature_52(TitleWork *w);
#define IS_ATTRACT_ENTRY(e) ((e) == 0 || (e) == 2)
#define SEL_SETTLED(w) ((w)->sel == (w)->unkC)
#define HIGHLIGHT_ENTRY(w) query_disabled_feature_52(w)
#else
#define IS_ATTRACT_ENTRY(e) ((e) == 0)
#define SEL_SETTLED(w) 1
#define HIGHLIGHT_ENTRY(w) func_005403E0(w)
#endif

void func_00540450(TitleWork *w) {
    u16 nav = w->any;

    switch (w->sub) {
    case 0:
#ifdef VERSION_F2
        func_0054FAD0(w);
#else
        func_00541270(w);
#endif
        w->unk8 = 0x14;
        w->unkC = w->unk64;
        w->step = 0;
        w->sub = 1;
        func_001BA7A0(8);
        break;
    case 1:
        if (--w->unk8 == 0) {
            w->sub++;
            w->unk8 = 0x14;
        }
        func_001BA7A0(8);
        break;
    case 2:
        if (--w->unk8 == 0) {
            w->sub++;
        }
        break;
    case 3:
        if (disabled_feature_query_zero(0x52) != 0) {
            w->sub++;
            break;
        }
        func_00541800(w);
        if (w->step == 4) {
            w->sub++;
        }
        break;
    case 4:
        if (disabled_feature_query_zero(0x52) == 0) {
            func_00541800(w);
        }
        if (++w->unk8 >= 10) {
            w->sub++;
            w->unk8 = 0;
        }
        break;
    case 5:
        if (++w->unk8 >= 0x708 || (w->pressed & 0x10)) {
            /* back to the title (cancel, or 30 seconds untouched) */
            request_bank_twelve_sound_by_event(1);
            w->sub = 8;
            w->unk8 = 0x14;
            func_001BA7A0(7);
        } else if (w->pressed & 0x20) {
            w->unk64 = w->unkC;
            if (IS_ATTRACT_ENTRY(w->unkC)) {
                w->unk68 = 0;
                w->state = 2;
                w->sub = 0;
                w->step = 0;
                w->unk8 = 0;
                w->unk6 = 0;
            } else {
                w->unk8 = 0x14;
                w->sub++;
                func_001BA7A0(7);
            }
            switch (w->unk64) {
            case 0:
                request_bank_twelve_sound_by_event(0x10);
                request_port0_vibration_gated(3);
                break;
            case 1:
#ifdef VERSION_F2
                request_bank_twelve_sound_by_event(0x10);
#else
                request_bank_twelve_sound_by_event(0x11);
#endif
                request_port0_vibration_gated(3);
                break;
            default:
                request_bank_twelve_sound_by_event(4);
                break;
            }
            if (IS_ATTRACT_ENTRY(w->unkC)) {
                return;
            }
        } else {
            if (w->held != 0) {
                w->unk8 = 0;
            }
            if (w->unkC < w->unk20C - 1 && SEL_SETTLED(w) && (nav & 2)) {
                request_bank_twelve_sound_by_event(2);
                HIGHLIGHT_ENTRY(w);
                w->unkC++;
            } else if (w->unkC > 0 && SEL_SETTLED(w) && (nav & 1)) {
                HIGHLIGHT_ENTRY(w);
                w->unkC--;
                request_bank_twelve_sound_by_event(2);
            }
        }
        if (disabled_feature_query_zero(0x52) == 0) {
            func_00541800(w);
        }
        break;
    case 6:
        if (--w->unk8 == 0) {
            func_00349E20();
            w->sub++;
            w->unk8 = 10;
        }
        if (disabled_feature_query_zero(0x52) == 0) {
            func_00541800(w);
        }
        break;
    case 7:
        if (--w->unk8 == 0) {
            func_001B9140(3);
            cancel_profile_fade_clear_fullscreen();
            w->unk68 = 0;
            w->state = 2;
            w->sub = 0;
            w->step = 0;
            w->unk8 = 0;
            w->unk6 = 0;
        }
        break;
    case 8:
        if (--w->unk8 == 0) {
            func_00349E20();
            w->sub++;
            w->unk8 = 10;
        }
        if (disabled_feature_query_zero(0x52) == 0) {
            func_00541800(w);
        }
        break;
    case 9:
        if (--w->unk8 == 0) {
            func_001B9140(3);
            cancel_profile_fade_clear_fullscreen();
            w->state = 0;
#ifdef VERSION_F2
            w->sub = 1;
#else
            w->sub = 2;
#endif
            w->step = 0;
            w->unk8 = 0;
            w->unk6 = 0;
        }
        return;
    }
    if (disabled_feature_query_zero(0x52) != 0) {
        func_00541680(w, 1);
        func_00540940(w, 0, w->unk20C);
    }
}

void func_0034A970(void);   /* SUBMAIN: the menu's background movie */

/* Runs a second step unless the feature is disabled. It takes the title work and does not use it: the caller keeps
   it in a0 across its switch. */
void func_00541270(TitleWork *w) {
    if (disabled_feature_query_zero(0xE) == 0) {
        func_0034A970();
    }
}

/* Highlight the chosen entry (blinks it). */
void func_005403E0(TitleWork *w) {
    if (disabled_feature_query_zero(0x52) == 0 && w->step != 5) {
        w->sel = w->unkC;
        w->blink = 0;
        w->step = 5;
        w->items[w->sel + 4].color = -1;
    }
}


/* The menu pictures: the frame opens, flashes, the entries appear; then the highlight. */
void func_00541800(TitleWork *w) {
    s32 i;
    s32 j;

    switch (w->step) {
    case 0:
        for (i = 0; i < 10; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        for (j = 3, i = 3; i < 10; i++, j++) {
            w->itemTex[i] = w->tex[D_00558070[j]];
            w->items[i] = D_00558080[j];
            if (i == 3) {
                w->items[i].color = -1;
                w->visible[i] = 1;
            } else {
                w->items[i].color = 0xFF555555;
            }
        }
        w->sel = w->unkC;
        w->blink = 0;
        for (i = 4; i < 10; i++) {
            w->items[i].color = 0xFF555555;
            w->visible[i] = 1;
        }
        w->step = 3;
        break;
    case 1:
        w->items[1].y -= 10;
        w->items[1].h += 20;
        if (w->items[1].h >= 0xA0) {
            w->items[1].h = 0xA0;
        }
        if (w->items[1].y < 0x61) {
            w->items[1].y = 0x60;
            w->items[1].h = 0xA0;
            w->visible[2] = 1;
            w->step++;
        }
        break;
    case 2: {
        s32 a = (w->items[2].color >> 24) & 0xFF;

        a -= 0x10;

        if (a <= 0) {
            w->visible[2] = 0;
            a = 0;
            w->step++;
        }
        w->items[2].color = (a << 24) | 0xFFFFFF;
        w->items[2].x -= 16;
        w->items[2].w += 32;
        if (w->items[2].h != 0) {
            w->items[2].y += 10;
            w->items[2].h -= 20;
            if (w->items[2].h <= 0) {
                w->items[2].h = 0;
            }
        }
        break;
    }
    case 3: {
        s32 c = (u8)w->items[0].color - 0x22;

        if (c < 0x56) {
            c = 0x55;
        }
        w->items[0].color = 0xFF000000 | (c << 16) | (c << 8) | c;
        c = (u8)w->items[1].color - 10;
        if (c < 0xCE) {
            c = 0xCD;
        }
        w->items[1].color = 0xFF000000 | (c << 16) | (c << 8) | c;
        if (w->items[0].color == 0xFF555555 || w->items[1].color == 0xFFCDCDCD) {
            w->items[0].color = 0xFF555555;
            w->items[1].color = 0xFFCCCCCC;
            w->step++;
            w->sel = w->unkC;
            w->blink = 0;
            for (i = 4; i < 10; i++) {
                w->items[i].color = 0xFF555555;
                w->visible[i] = 1;
            }
        }
        break;
    }
    case 4:
        w->blink++;
        if (w->blink & 1) {
            w->items[w->sel + 4].color = -1;
        } else {
            w->items[w->sel + 4].color = 0xFF555555;
        }
        if (w->blink == 5) {
            w->items[w->sel + 4].color = -1;
            w->step++;
        }
        break;
    case 5:
        if (w->sel != w->unkC) {
            for (i = 4; i < 10; i++) {
                w->items[i].color = 0xFF555555;
            }
            w->sel = w->unkC;
            w->blink = 0;
            w->step--;
        }
        break;
    }
    for (i = 0; i < 10; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            if (i - 4 >= w->unk20C) {
                return;
            }
            func_005415E0(w->itemTex[i], &w->items[i]);
        }
    }
}

void set_font_line_and_advance_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order_word78(s32 z);
void set_active_font_palette_index_word(s32 clut);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(u8 *s);
char *get_mode_and_difficulty_label(s32 n);     /* menu text n */
char *strcpy(char *dst, const char *src);
s32 strlen(const char *s);

/* The menu's labels, centred, the chosen one in another colour. */
void func_00540940(TitleWork *w, s32 first, s32 n) {
    u8 buf[0x80];
    s32 i;
    s32 x;
    s32 y;
    s32 len;

    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x1C);
    set_active_font_palette_index_word(0);
    for (y = 0x11E, i = first; i < first + n; y += 0x18, i++) {
        strcpy((char *)buf, get_mode_and_difficulty_label(i));
        len = strlen((char *)buf);
        x = (0x280 - len * 14) / 2;
        if (i == w->unkC + first) {
            set_active_font_packed_rgba(0x80008080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(buf);
    }
}


/* --- state 2: the chosen menu entry --- */

void func_00542020(TitleWork *w);
void func_005423B0(TitleWork *w);
void func_00542490(TitleWork *w);
void func_00542550(TitleWork *w);
void func_00542540(TitleWork *w);
void func_0054CBB0(TitleWork *w);
void func_00540B10(TitleWork *w);

/* Runs the handler for the selection screen's current state, then its extra step. */
void func_00540A50(TitleWork *w) {
    switch (w->unk64) {
    case 0:
        func_00542020(w);
        break;
    case 1:
        func_005423B0(w);
        break;
    case 2:
        func_00542490(w);
        break;
    case 3:
        func_00542550(w);
        break;
    case 4:
        func_00542540(w);
        break;
    case 5:
        func_0054CBB0(w);
        break;
    }
    if (w->unk70 != 0) {
        func_00540B10(w);
    }
}

/* --- menu entry 0: the first sub-menu (two choices; the second needs D_00301D7F bit 0) --- */

extern u8 D_00301D7F[];
void func_00541FB0(TitleWork *w);
void func_00541CB0(TitleWork *w);

#ifdef VERSION_F2   /* File 2 draws this screen from a render callback */
void func_00550C20(TitleWork *w);
void func_00550C90(TitleWork *w);
void func_00550D00(void);
#endif

void func_00542020(TitleWork *w) {
    switch (w->sub) {
    case 0:
        memset(D_002F88B0, 0, sizeof(D_002F88B0));
        w->unk6 = 1;
        w->unkC = w->unk68;
        w->unk8 = 0;
#ifdef VERSION_F2
        register_unique_render_callback_up(func_00550D00);
#endif
        w->sub++;
    case 1:
        if (++w->unk8 >= 10) {
            w->sub++;
            w->unk8 = 0;
        }
        break;
    case 2:
        if (++w->unk8 >= 0x708 || (w->pressed & 0x10)) {
            request_bank_twelve_sound_by_event(1);
            w->sub = 6;
            w->unk8 = 0x14;
            func_001BA7A0(7);
            break;
        }
        if (w->held != 0) {
            w->unk8 = 0;
        }
        if (w->pressed & 0x20) {
            D_002F88B0[1] = 0;
#ifdef VERSION_F2
            w->unk68 = w->unkC;
            w->sub++;
            w->unk8 = 0x14;
            w->step = 0;
            w->unk3 = 0;
            request_bank_twelve_sound_by_event(4);
            func_001BA7A0(7);
#else
            if (w->unkC == 1) {
                if (!(D_00301D7F[0] & 1)) {
                    break;
                }
                w->unk68 = w->unkC;
                D_002F88B0[1] |= 1;
                w->sub++;
                w->unk8 = 0x14;
                w->step = 0;
                w->unk3 = 0;
                request_bank_twelve_sound_by_event(4);
                func_001BA7A0(7);
            } else {
                w->unk68 = w->unkC;
                w->sub++;
                w->unk8 = 0x14;
                w->step = 0;
                w->unk3 = 0;
                request_bank_twelve_sound_by_event(4);
                func_001BA7A0(7);
            }
#endif
        } else if (w->unkC <= 0 && (w->any & 2)) {
            w->unkC++;
            request_bank_twelve_sound_by_event(2);
        } else if (w->unkC > 0 && (w->any & 1)) {
            w->unkC--;
            request_bank_twelve_sound_by_event(2);
        }
        break;
    case 3:
        if (--w->unk8 != 0) {
            break;
        }
        func_005411F0(w);
        w->unk8 = 5;
        w->sub++;
    case 4:
        if (--w->unk8 != 0) {
            break;
        }
        w->sub++;
    case 5:
        switch (w->unk68) {
#ifdef VERSION_F2
        case 0:
            func_00550C20(w);
            break;
        case 1:
            func_00550C90(w);
            break;
#else
        case 0:
            func_00541FB0(w);
            break;
        case 1:
            func_00541FB0(w);
            break;
#endif
        case 2:
            break;
        }
        break;
    case 6:
        if (--w->unk8 == 0) {
            func_00349E20();
            w->sub++;
            w->unk8 = 10;
        }
        break;
    case 7:
        if (--w->unk8 != 0) {
            return;
        }
        func_001B9140(3);
        cancel_profile_fade_clear_fullscreen();
        func_005403B0(w);
#ifdef VERSION_F2
        unregister_render_callback(func_00550D00);
#endif
        return;
    }
#ifndef VERSION_F2
    if (w->sub != 0 && w->sub < 3) {
        func_00541CB0(w);
        return;
    }
#endif
}

void func_00542560(TitleWork *w);
void func_00543050(TitleWork *w);

/* On its first step loads the selection screen, afterwards runs it. */
void func_00541FB0(TitleWork *w) {
    switch (w->step) {
    case 0:
        clr_eft_work();
        func_00542560(w);
        w->step++;
        break;
    case 1:
        func_00543050(w);
        break;
    }
}

/* The sub-menu's pictures: its frame and two entries (the second one depends on D_00301D7F). */
void func_00541CB0(TitleWork *w) {
    s32 i;
    s32 k;

    switch (w->step) {
    case 0:
        for (i = 0; i < 13; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        w->itemTex[3] = w->tex[D_00558073[0]];
        w->items[3] = D_00558080[3];
        w->items[3].color = -1;
        w->visible[3] = 1;
        w->itemTex[4] = w->tex[(&D_00558070[0])[10]];
        w->items[4] = D_00558080[10];
        w->items[4].color = 0xFF555555;
        w->visible[4] = 1;
        k = (D_00301D7F[0] & 1) ? 11 : 12;
        w->itemTex[5] = w->tex[(&D_00558070[0])[k]];
        w->items[5] = D_00558080[k];
        w->items[5].color = 0xFF555555;
        w->visible[5] = 1;
        w->sel = w->unkC;
        w->blink = 0;
        w->step = 1;
        break;
    case 1:
        w->blink++;
        if (w->blink & 1) {
            w->items[w->sel + 4].color = -1;
        } else {
            w->items[w->sel + 4].color = 0xFF555555;
        }
        if (w->blink == 5) {
            w->items[w->sel + 4].color = -1;
            w->step++;
        }
        break;
    case 2:
        if (w->sel != w->unkC) {
            for (i = 4; i < 6; i++) {
                w->items[i].color = 0xFF555555;
            }
            w->sel = w->unkC;
            w->blink = 0;
            w->step--;
        }
        break;
    }
    for (i = 0; i < 6; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            func_005415E0(w->itemTex[i], &w->items[i]);
        }
    }
}

#ifdef VERSION_F2
extern u8 D_0056896E[];
extern u8 D_0056896F[];
extern Sprite2D D_00568A88;
extern Sprite2D D_00568A9C;

/* File 2's menu like func_00541CB0's with 16 pictures, its two entries from their own sprites. */
void func_00551070(TitleWork *w) {
    s32 i;
    switch (w->step) {
    case 0:
        for (i = 0; i < 16; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        w->itemTex[3] = w->tex[D_00558073[0]];
        w->items[3] = D_00558080[3];
        w->items[3].color = -1;
        w->visible[3] = 1;
        w->itemTex[4] = w->tex[D_0056896E[0]];
        w->items[4] = D_00568A88;
        w->items[4].color = 0xFF555555;
        w->visible[4] = 1;
        w->itemTex[5] = w->tex[D_0056896F[0]];
        w->items[5] = D_00568A9C;
        w->items[5].color = 0xFF555555;
        w->visible[5] = 1;
        w->sel = w->unkC;
        w->blink = 0;
        w->step = 1;
        break;
    case 1:
        w->blink++;
        if (w->blink & 1) {
            w->items[w->sel + 4].color = -1;
        } else {
            w->items[w->sel + 4].color = 0xFF555555;
        }
        if (w->blink == 5) {
            w->items[w->sel + 4].color = -1;
            w->step++;
        }
        break;
    case 2:
        if (w->sel != w->unkC) {
            for (i = 4; i < 6; i++) {
                w->items[i].color = 0xFF555555;
            }
            w->sel = w->unkC;
            w->blink = 0;
            w->step--;
        }
        break;
    }
    for (i = 0; i < 6; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            func_005415E0(w->itemTex[i], &w->items[i]);
        }
    }
}
#endif


#ifdef VERSION_F2
extern u8 D_0056896A[];
extern u8 D_0056896B[];
extern Sprite2D D_00568A38;
extern Sprite2D D_00568A4C;

/* File 2's two-entry menu, the entries centred. */
void func_005507B0(TitleWork *w) {
    s32 i;

    switch (w->step) {
    case 0:
        for (i = 0; i < 13; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        w->itemTex[3] = w->tex[D_00558073[0]];
        w->items[3] = D_00558080[3];
        w->items[3].color = -1;
        w->items[3].x = (0x280 - w->items[3].w) / 2;
        w->visible[3] = 1;
        w->itemTex[4] = w->tex[D_0056896A[0]];
        w->items[4] = D_00568A38;
        w->items[4].color = 0xFF555555;
        w->items[4].x = (0x280 - w->items[4].w) / 2;
        w->visible[4] = 1;
        w->itemTex[5] = w->tex[D_0056896B[0]];
        w->items[5] = D_00568A4C;
        w->items[5].color = 0xFF555555;
        w->items[5].x = (0x280 - w->items[5].w) / 2;
        w->visible[5] = 1;
        w->sel = w->unkC;
        w->blink = 0;
        w->step = 1;
        break;
    case 1:
        w->blink++;
        if (w->blink & 1) {
            w->items[w->sel + 4].color = -1;
        } else {
            w->items[w->sel + 4].color = 0xFF555555;
        }
        if (w->blink == 5) {
            w->items[w->sel + 4].color = -1;
            w->step++;
        }
        break;
    case 2:
        if (w->sel != w->unkC) {
            for (i = 4; i < 6; i++) {
                w->items[i].color = 0xFF555555;
            }
            w->sel = w->unkC;
            w->blink = 0;
            w->step--;
        }
        break;
    }
    for (i = 0; i < 6; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            func_005415E0(w->itemTex[i], &w->items[i]);
        }
    }
}
#endif

#ifdef VERSION_F2
void func_0054F480(TitleWork *w);
void func_005507B0(TitleWork *w);
void func_00551070(TitleWork *w);

/* File 2: draws its two-entry menus while the state's sub is 1 or 2. */
void func_00551330(void) {
    if (D_0023BE34->sub != 0 && D_0023BE34->sub < 3) {
        func_00551070(D_0023BE34);
    }
}

/* Draws the title screen's parts while it is in sub-modes 1 and 2. */
void func_00550D00(void) {
    TitleWork *w = D_0023BE34;

    if (w->sub != 0 && w->sub < 3) {
        func_005507B0(w);
        func_0054F480(w);
    }
}
#endif



/* --- the player select screen (select.tex) --- */


#define UI_SET(e, def)              \
    do {                            \
        (e)->used = 1;              \
        (e)->page = (def)->page;    \
        (e)->b = (def)->b;          \
        (e)->c = (def)->c;          \
        (e)->d = (def)->d;          \
        (e)->x = (def)->x;          \
        (e)->y = (def)->y;          \
        (e)->w = (def)->w;          \
        (e)->h = (def)->h;          \
        (e)->u0 = (def)->u0;        \
        (e)->v0 = (def)->v0;        \
        (e)->u1 = (def)->u1;        \
        (e)->v1 = (def)->v1;        \
        (e)->bx = (e)->x;           \
        (e)->by = (e)->y;           \
        (e)->bw = (e)->w;           \
        (e)->bh = (e)->h;           \
    } while (0)

typedef struct {
    u8 unk0[4];
    s8 state;           /* 0x04 */
    s8 sel;             /* 0x05: yes/no */
    s8 sub;             /* 0x06 */
    s8 unk7;            /* 0x07 */
    u16 held;           /* 0x08 */
    u16 pressed;        /* 0x0A */
    u16 nav;            /* 0x0C: pressed or repeating */
    u8 unkE[2];
    s32 timer;          /* 0x10 */
    u8 unk14[0xC];
    s32 timer2;         /* 0x20 */
    s32 unk24;
    s32 shown[35];      /* 0x28 */
    s32 unkB4;
    s32 file[35];       /* 0xB8: the save files listed (-1: none) */
    s32 score[35];      /* 0x144: capped at 9999 */
    s32 unk1D0[35];     /* 0x1D0 */
    s32 files;          /* 0x25C */
    s32 cur;            /* 0x260 */
#ifdef VERSION_F2
    u8 f2_unk264[4];    /* File 2: from fx on its fields sit 4 higher */
#endif
    f32 fx[35];         /* 0x264: the wheel's turn */
    f32 tx[35];         /* 0x2F0 */
    s32 angle[35];      /* 0x37C */
    s32 speed[35];      /* 0x408 */
    f32 dx[35];         /* 0x494 */
    f32 dh[35];         /* 0x520 */
    f32 dw[35];         /* 0x5AC */
    f32 dy[35];         /* 0x638 */
    u8 unk6C4[0x750 - 0x6C4];
    s32 order[35];      /* 0x750: the files' places on the wheel */
    s32 order2[35];     /* 0x7DC: during a turn */
    u8 unk868[0x8F4 - 0x868];
    s32 tex[0x1B];      /* 0x8F4: select.tex pictures */
    u8 unk960[0x974 - 0x960];
#ifdef VERSION_F2
    u8 f2_unk974[0x20]; /* File 2: from elems on its fields sit 0x24 higher */
#endif
    UiElem elems[283];  /* 0x974 */
    u8 unk590C[0x7574 - 0x590C];
    s32 extraCount;     /* 0x7574: extra characters unlocked */
    s32 extras[0x80];   /* 0x7578 */
    u8 unk7778[0x77A0 - 0x7778];
    s32 wheel[9];       /* 0x77A0: the characters' places */
    f32 cfx[9];         /* 0x77C4: the wheel's turn */
    f32 ctx[9];         /* 0x77E8 */
    s32 cangle[9];      /* 0x780C */
    s32 cspeed[9];      /* 0x7830 */
    f32 cdx[9];         /* 0x7854 */
    s32 frames;         /* 0x7878 */
    s32 costume[8][3];  /* 0x787C: costumes available, per character */
    s32 costumes[8];    /* 0x78DC */
    s32 anim[8];        /* 0x78FC: the difficulty/scenario screens' pictures: 1 coming in, 2 going out */
    f32 open[8];        /* 0x791C: how far each is in, 0..1 */
    s32 blink2;         /* 0x793C */
    s32 back;           /* 0x7940: came back from the next step */
    s8 items[35][64];   /* 0x7944 */
    u8 unk8204[0x8290 - 0x8204];
    s32 itemCount[35];  /* 0x8290 */
    s16 unk831C[35];    /* 0x831C */
    s16 unk8362[35];    /* 0x8362 */
    s32 scroll;         /* 0x83A8: item list scroll */
    s32 unk83AC[5];     /* 0x83AC */
    u8 unk83C0[0x8438 - 0x83C0];
    u8 unk8438[5][8];   /* 0x8438 */
    u8 unk8460[0x8550 - 0x8460];
    s32 unk8550;        /* 0x8550: from D_002F88D1 */
    s32 unk8554;        /* 0x8554: from D_002F88B1 */
    s32 movieTimer;     /* 0x8558 */
    s32 movieStep;      /* 0x855C */
    s32 idle;           /* 0x8560 */
    s32 moviePlaying;   /* 0x8564: background movie (2: stopped for the restart) */
    s16 blink;          /* 0x8568 */
    u8 unk856A[2];
    s32 saveTex;        /* 0x856C: save.tm2 */
} SelectWork;           /* 0x8570 */

extern SelectWork *D_003065FC[];    /* (Options) */
extern u32 D_003065DC[];            /* (Options) work buffer */
#ifdef VERSION_F2
#ifdef VERSION_F2
extern s32 D_00559540[27];
#else
s32 D_00559540[27] = {
    0, 0x00010500, 0x00020A00, 0x00030F00, 0x00041400, 0x00051900, 0x00071E00, 0x00092300, 0x000A2800,
    0x000B2D00, 0x000C3200, 0x000D3700, 0x000E3C00, 0x000F4100, 0x00104600, 0x00114B00, 0x00125000, 0x00125900,
    0x0012DA80, 0x00135C00, 0x0013DD80, 0x00145F00, 0x0014E080, 0x00156200, 0x0015E380, 0x00166500, 0x00166880,
};
#endif
#else
s32 D_00559540[27] = {
    0x0, 0x10500, 0x20A00, 0x30F00, 0x41400, 0x51900, 0x71E00,
    0x92300, 0xA2800, 0xB2D00, 0xC3200, 0xD3700, 0xE3C00, 0xF4100,
    0x104600, 0x114B00, 0x125000, 0x125900, 0x12DA80, 0x135C00, 0x13DD80,
    0x145F00, 0x14E080, 0x156200, 0x15E380, 0x166500, 0x166880,
};
#endif
extern char D_00560580[];           /* "data\rom\scene\pit_tex\save.tm2" */
void set_palette_entry_opaque(s32 i);
void load_selection_textures_key_4200(s32 *offsets, s32 *tex, s32 n);
void set_current_asset_registry_key(s32 base);
s32 rescache_lookup_current(s32 id);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
void *rescache_alloc_load_variantA(s32 id, u32 addr);

#ifdef VERSION_F2
extern char *D_005581A0[68];
#else
char *D_005581A0[68] = {
    "prize01.tm2", "prize02.tm2", "gallery01.tm2", "gallery02.tm2",
    "gallery03.tm2", "gallery04.tm2", "gallery05.tm2", "gallery06.tm2",
    "gallery07.tm2", "gallery08.tm2", "gallery09.tm2", "gallery10.tm2",
    "gallery11.tm2", "gallery12.tm2", "gallery13.tm2", "gallery14.tm2",
    "gallery15.tm2", "gallery16.tm2", "gallery17.tm2", "gallery18.tm2",
    "gallery19.tm2", "gallery20.tm2", "gallery21.tm2", "gallery22.tm2",
    "gallery23.tm2", "gallery24.tm2", "scr54_55.tm2", "scr56_57.tm2",
    "scr58_59.tm2", "scr60_61.tm2", "scr62_63.tm2", "scr64_65.tm2",
    "scr66_67.tm2", "scr68_69.tm2", "scr70_71.tm2", "scr72_73.tm2",
    "prize03.tm2", "costume01.tm2", "costume02.tm2", "costume03.tm2",
    "costume04.tm2", "costume05.tm2", "costume06.tm2", "costume07.tm2",
    "costume08.tm2", "costume09.tm2", "costume10.tm2", "costume11.tm2",
    "costume12.tm2", "costume13.tm2", "costume14.tm2", "costume15.tm2",
    "costume16.tm2", "costume17.tm2", "costume18.tm2", "costume19.tm2",
    "costume20.tm2", "costume21.tm2", "costume22.tm2", "costume23.tm2",
    "costume24.tm2", "costume25.tm2", "costume26.tm2", "costume27.tm2",
    "costume28.tm2", "costume29.tm2", "costume30.tm2", "costume31.tm2",
};
#endif
extern char D_00560130[];           /* "%s%s" */
extern char D_00560140[];           /* "data\rom\tex\etc\prize\" */
s32 sprintf(char *s, const char *fmt, ...);
void release_assets_by_key_range(s32 base, s32 n);
void flCompact(void);
void draw_status_sprite_three_passes(void);
void func_001D6D00(void);
void clear_collection_menu_context(void);
void run_collection_menu_task(TitleWork *w);

void func_005423B0(TitleWork *w);

/* Loads the 0x44 prize pictures (resource ids 0x2600 on). */
void func_005423C0(void) {
    char name[0x100];
    u32 buf;
    s32 i;
    char *p;

    i = 0;
    buf = D_003065DC[0];
    p = name;
    do {
        sprintf(name, D_00560130, D_00560140, D_005581A0[i]);
        if (gfx_decode_image_dispatch(p, (void *)buf, 0x10001, 0) != 0) {
            rescache_alloc_load_variantA(i + 0x2600, buf);
        }
        i++;
    } while (i < 0x44);
}

/* Frees them. */
void func_00542460(void);

#ifdef VERSION_F2   /* File 2 has a two-way screen at this address, drawn from a render callback */
void func_00551330(void);
void f2_func_00544370(TitleWork *w);
void func_00543F50(TitleWork *w);

void func_00542490(TitleWork *w) {
    switch (w->sub) {
    case 0:
        memset(D_002F88B0, 0, sizeof(D_002F88B0));
        w->unk6 = 1;
        w->unkC = w->unk68;
        w->unk8 = 0;
        register_unique_render_callback_up(func_00551330);
        w->sub++;
    case 1:
        if (++w->unk8 >= 10) {
            w->sub++;
            w->unk8 = 0;
        }
        break;
    case 2:
        if (++w->unk8 >= 0x708 || (w->pressed & 0x10)) {
            request_bank_twelve_sound_by_event(1);
            w->sub = 6;
            w->unk8 = 0x14;
            func_001BA7A0(7);
            break;
        }
        if (w->held != 0) {
            w->unk8 = 0;
        }
        if (w->pressed & 0x20) {
            w->sub++;
            w->unk8 = 0x14;
            w->step = 0;
            w->unk3 = 0;
            w->unk68 = w->unkC;
            request_bank_twelve_sound_by_event(4);
            func_001BA7A0(7);
        } else if ((w->any & 2) && w->unkC == 0) {
            w->unkC = 1;
            request_bank_twelve_sound_by_event(2);
        } else if ((w->any & 1) && w->unkC == 1) {
            w->unkC = 0;
            request_bank_twelve_sound_by_event(2);
        }
        break;
    case 3:
        if (--w->unk8 != 0) {
            break;
        }
        func_005411F0(w);
        unregister_render_callback(func_00551330);
        w->unk8 = 5;
        w->sub++;
    case 4:
        if (--w->unk8 != 0) {
            break;
        }
        w->sub++;
    case 5:
        switch (w->unkC) {
        case 0:
            f2_func_00544370(w);
            break;
        case 1:
            func_00543F50(w);
            break;
        }
        break;
    case 6:
        if (--w->unk8 == 0) {
            func_00349E20();
            w->sub++;
            w->unk8 = 10;
        }
        break;
    case 7:
        if (--w->unk8 != 0) {
            return;
        }
        func_001B9140(3);
        cancel_profile_fade_clear_fullscreen();
        func_005403B0(w);
        unregister_render_callback(func_00551330);
        return;
    }
}
#else
/* The prize screen: loads, runs its menu (run_collection_menu_task) and returns to the title. */
void func_00542490(TitleWork *w) {
    switch (w->sub) {
    case 0:
        draw_status_sprite_three_passes();
        w->sub++;
    case 1:
        func_005423C0();
        func_001D6D00();
        clear_collection_menu_context();
        w->sub++;
        break;
    case 2:
        run_collection_menu_task(w);
        break;
    case 3:
        func_00542460();
        func_005403B0(w);
        break;
    }
}
#endif

/* Clears the selection screen's work area and loads its textures, including the save picture. */
void func_00542560(TitleWork *w) {
    SelectWork *s;
    u32 buf;

    set_palette_entry_opaque(0);
    s = D_003065FC[0];
    memset(s, 0, sizeof(SelectWork));
    load_selection_textures_key_4200(D_00559540, s->tex, 0x1B);
    s->unk8550 = D_002F88D1[0];
    s->unk8554 = D_002F88B0[1];
    set_current_asset_registry_key(0x4200);
    if (rescache_lookup_current(0x421B) == 0) {
        buf = D_003065DC[0];
        if (gfx_decode_image_dispatch(D_00560580, (void *)buf, 1, 0) != 0) {
            rescache_alloc_load_variantA(0x421B, buf);
            s->saveTex = rescache_lookup_current(0x421B);
        }
    }
}

extern s32 D_003063E8;          /* menu controls: held */
extern s32 D_003063E0;          /* pressed */
extern u16 D_003063F8;          /* repeating */
extern u8 gHasSuspendedGame[];         /* (Options) */
extern char *D_005595D0[4];     /* the question's lines */
extern char D_005606A0[], D_005606A8[], D_005606B0[], D_005606B8[];   /* yes / no, highlighted or not */
void configure_stream_channel_level_ramp(s32 n, s32 limit, s32 frames);
void DemoCameraRequest(s32 id, s32 bank);
void request_stream_or_prior_transition(s32 a, s32 b, s32 c);
s32 McActResult(void);
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);
s32 load_item_message_event_list(u32 addr);
void func_0034A3D0(void);       /* SUBMAIN: the select screen's movie */
void func_00542640(TitleWork *w);
void func_00542F70(TitleWork *w);
void func_00542FA0(SelectWork *s);
void func_00544620(TitleWork *w, SelectWork *s);
void func_00545AB0(TitleWork *w, SelectWork *s);
void func_00547340(TitleWork *w, SelectWork *s);
void func_005482F0(TitleWork *w, SelectWork *s);

/* The background movie restarts every 0x1A5E0 frames. */
#define SELECT_MOVIE(s)                                 \
    do {                                                \
        (s)->movieTimer++;                              \
        if ((s)->movieTimer >= 0x1A5E0) {               \
            func_00349E20();                            \
            (s)->moviePlaying = 2;                      \
        }                                               \
        if ((s)->movieTimer >= 0x1A5EA) {               \
            func_0034A3D0();                            \
            (s)->moviePlaying = 1;                      \
            (s)->movieTimer = 0;                        \
        }                                               \
    } while (0)

#ifdef NON_MATCHING   /* not matching */
/* The select screen: first the save data question, then the screens of the select itself. */
void func_00543050(TitleWork *w) {
    SelectWork *s = D_003065FC[0];

    s->held = D_003063E8;
    s->pressed = D_003063E0;
    s->nav = D_003063F8 | s->pressed;
    if (s->state >= 8 && s->state < 12) {
        s->idle++;
        if (s->held != 0) {
            s->idle = 0;
        }
        if (s->idle >= 9000) {
            request_bank_twelve_sound_by_event(1);
            configure_stream_channel_level_ramp(0, 0, 0x14);
            s->state = 12;
            s->sel = 0;
            s->sub = 0;
        }
    }
    switch (s->state) {
    case 0:
        func_001B9140(3);
        cancel_profile_fade_clear_fullscreen();
        if (D_00306659[0] == 3) {
            D_00306659[0] = 0;
            if (!(D_002F88B0[1] & 1)) {
                gHasSuspendedGame[0] = 0;
                D_002F88B0[0x20] = 0;
            }
            s->state = 6;
        } else if (D_002F88B0[1] & 1) {
            s->state = 6;
        } else {
            gHasSuspendedGame[0] = 0;
            func_001BA7A0(10);
            s->timer = 10;
            s->state++;
        }
        break;
    case 1:
        if (--s->timer == 0) {
            func_001C0940(3, 2);
            s->state++;
        }
        break;
    case 2:
        if (func_001C0C20() == 0) {
            if (D_002F88B0[0x22] != 0) {
                s->state++;
                s->sel = 0;
            } else {
                s->state = 5;
                s->sel = 0;
                func_001BA7A0(9);
                s->timer = 10;
            }
        }
        break;
    case 3:
        if ((s->nav & 8) && s->sel == 0) {
            DemoCameraRequest(2, 0);
            s->sel = 1;
        } else if ((s->nav & 4) && s->sel == 1) {
            DemoCameraRequest(2, 0);
            s->sel = 0;
        } else if (s->pressed & 0x20) {
            DemoCameraRequest(0, 0);
            func_001C0940(3, 4);
            s->state = 4;
            break;
        }
        set_active_font_draw_order_word78(-2);
        set_font_line_and_advance_size(0x14);
        set_active_font_palette_index_word(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x64, 0x90);
        draw_text_at_cursor((u8 *)D_005595D0[0]);
        set_active_font_cursor_xy(0x64, 0xA4);
        draw_text_at_cursor((u8 *)D_005595D0[1]);
        set_active_font_cursor_xy(0x64, 0xB8);
        draw_text_at_cursor((u8 *)D_005595D0[2]);
        set_active_font_cursor_xy(0x64, 0xCC);
        draw_text_at_cursor((u8 *)D_005595D0[3]);
        set_active_font_cursor_xy(0x118, 0xE0);
        if (s->sel == 0) {
            set_active_font_packed_rgba(0x80000080);
            draw_text_at_cursor((u8 *)D_005606A0);
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)D_005606A8);
        } else {
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)D_005606B0);
            set_active_font_packed_rgba(0x80000080);
            draw_text_at_cursor((u8 *)D_005606B8);
        }
        break;
    case 4:
        if (func_001C0C20() == 0) {
            if (McActResult() != 0) {
                D_002F88B0[0x20] = 0;
                D_002F88B0[0x22] = 0;
            } else if (D_002F88B0[0x22] == 1) {
                if (s->sel == 1) {
                    D_002F88B0[0x20] = 0;
                    D_002F88B0[0x22] = 0;
                } else {
                    D_002F88B0[0x20] = 1;
                }
            } else {
                D_002F88B0[0x20] = 0;
                D_002F88B0[0x22] = 0;
            }
            s->state = 5;
            s->sel = 0;
            func_001BA7A0(9);
            s->timer = 10;
        }
        break;
    case 5:
        if (--s->timer == 0) {
            if (D_002F88B0[0x20] != 0) {
                func_001B9140(3);
                cancel_profile_fade_clear_fullscreen();
                func_00542F70(w);
                D_002F88B0[0x22] = 0;
                D_002F88B0[0x20] = 1;
                w->unk70 = 1;
                return;
            }
            s->state = 6;
        }
        break;
    case 6:
        func_00542640(w);
        D_002F88D1[0] = s->unk8550;
        D_002F88B0[1] = s->unk8554;
        load_item_message_event_list(D_003065DC[0] + 0x33F000);
        s->state++;
        s->sel = 0;
        if (disabled_feature_query_zero(0xE) != 0) {
            s->timer = 1;
        } else {
            s->timer = 0x96;
            func_0034A3D0();
            s->moviePlaying = 1;
        }
        break;
    case 7:
        s->timer--;
        if (func_0034A290() == 2 || s->timer <= 0) {
            s->timer = 0;
            s->state++;
            request_stream_or_prior_transition(0, 0x45, 0);
        }
        func_001BA7A0(8);
        break;
    case 8:
        func_00544620(w, s);
        if (s->state == 8 && s->moviePlaying != 0) {
            SELECT_MOVIE(s);
        }
        break;
    case 9:
        func_00545AB0(w, s);
        if (s->state == 9 && s->moviePlaying != 0) {
            SELECT_MOVIE(s);
        }
        break;
    case 10:
        func_00547340(w, s);
        if (s->state == 10 && s->moviePlaying != 0) {
            SELECT_MOVIE(s);
        }
        break;
    case 11:
        func_005482F0(w, s);
        break;
    case 12:
        s->state++;
        s->timer2 = 0x14;
        func_001BA7A0(7);
        break;
    case 13:
        func_00349E20();
        s->timer2 = 10;
        s->state++;
        break;
    case 14:
        if (--s->timer2 == 0) {
            func_00542F70(w);
            cancel_profile_fade_clear_fullscreen();
            func_005403B0(w);
            return;
        }
        return;
    }
    if (s->state >= 8 && s->state < 12 && s->moviePlaying != 0) {
        s->movieTimer++;
        switch (s->movieStep) {
        case 0:
            if (s->movieTimer >= 0x1A5E0) {
                func_00349E20();
                s->moviePlaying = 2;
                s->movieStep = 1;
            }
            break;
        case 1:
            if (s->movieTimer >= 0x1A5EA) {
                func_0034A3D0();
                s->moviePlaying = 1;
                s->movieTimer = 0;
                s->movieStep = 0;
            }
            break;
        }
    }
    if (s->state > 0 && s->state < 6) {
        func_00542FA0(s);
    }
}
#endif


void stop_three_stream_channels(void);
void free_channel_slots_4200_and_flush(s32 n);

/* Leaving the select screen: stop the music, free select.tex. */
void func_00542F70(TitleWork *w) {
    stop_three_stream_channels();
#ifdef VERSION_F2
    free_channel_slots_4200_and_flush(0x24);
#else
    free_channel_slots_4200_and_flush(0x1C);
#endif
}

extern Sprite2D D_005595B0;     /* the save data picture */

/* Draws the save picture sprite of the selection screen, when it is loaded. */
void func_00542FA0(SelectWork *s) {
    if (s->saveTex != 0) {
        initialize_render_state_if_flag_clear();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        admit_texture_palette_residency(1, &s->saveTex);
        flSetRenderState(4, s->saveTex);
        publish_combined_render_mode(4, 5);
        emit_textured_sprite_from_desc(&D_005595B0);
    }
}

extern UiDef D_005584A8[];      /* the select screen's pictures */
#ifdef VERSION_F2
#ifdef VERSION_F2
extern UiDef D_005589C0[];
#else
UiDef D_005589C0[18] = {
    { 6, 0, 0, 0, 0, 0, 56, 128, 0, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 56, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 112, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 168, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 224, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 280, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 336, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 392, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 448, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 0, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 56, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 112, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 168, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 224, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 280, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 336, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 392, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 448, 0, 56, 128 },
};
#endif
#ifdef VERSION_F2
extern UiDef D_00559120[];
#else
UiDef D_00559120[5] = {
    { 26, 2, 0, 0, 184, 72, 56, 32, 0, 0, 56, 32 },
    { 4, 4, 0, 0, 160, 76, 106, 18, 0, 190, 96, 18 },
    { 4, 0, 0, 0, 176, 144, 72, 16, 96, 190, 72, 16 },
    { 25, 3, 0, 0, 184, 72, 56, 32, 0, 0, 32, 32 },
    { 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
#endif
#ifdef VERSION_F2
extern UiDef D_00559190[];
#else
UiDef D_00559190[27] = {
    { 7, 0, 0, 0, 288, 112, 352, 320, 0, 0, 256, 256 },
    { 5, 0, 0, 0, 56, 32, 72, 32, 128, 192, 72, 32 },
    { 5, 0, 0, 0, 128, 32, 384, 32, 200, 192, 16, 32 },
    { 5, 0, 1, 0, 512, 32, 72, 32, 128, 192, 72, 32 },
    { 0, 0, 0, 0, 192, 34, 256, 32, 0, 224, 256, 32 },
    { 2, 0, 0, 0, 56, 112, 256, 32, 0, 192, 256, 32 },
    { 15, 0, 0, 0, 88, 112, 192, 32, 0, 0, 192, 32 },
    { 15, 0, 0, 0, 88, 112, 192, 32, 0, 32, 192, 32 },
    { 16, 0, 0, 0, 63, 180, 242, 24, 0, 0, 32, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 224, 256, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 224, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 228, 256, 32, 0, 0, 256, 32 },
    { 2, 0, 0, 0, 56, 112, 256, 32, 0, 192, 256, 32 },
    { 15, 0, 0, 0, 104, 112, 160, 32, 0, 64, 160, 32 },
    { 15, 0, 0, 0, 104, 108, 160, 32, 0, 92, 160, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 224, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 228, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 272, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 280, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 320, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 328, 256, 32, 0, 0, 256, 32 },
};
#endif
#ifdef VERSION_F2
extern UiDef D_00558430[5];     /* a save file's frame, per kind */
#else
UiDef D_00558430[5] = {
    { 2, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 4, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 0, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 3, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 1, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
};
#endif
#else

UiDef D_005589C0[18] = {
    { 6, 0, 0, 0, 0, 0, 56, 128, 0, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 56, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 112, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 168, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 224, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 280, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 336, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 392, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 448, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 0, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 56, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 112, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 168, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 224, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 280, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 336, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 392, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 448, 0, 56, 128 },
};

UiDef D_00559120[5] = {
    { 26, 2, 0, 0, 184, 72, 56, 32, 0, 0, 56, 32 },
    { 4, 4, 0, 0, 160, 76, 106, 18, 0, 190, 96, 18 },
    { 4, 0, 0, 0, 176, 144, 72, 16, 96, 190, 72, 16 },
    { 25, 3, 0, 0, 184, 72, 56, 32, 0, 0, 32, 32 },
    { 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

UiDef D_00559190[27] = {
    { 7, 0, 0, 0, 288, 112, 352, 320, 0, 0, 256, 256 },
    { 5, 0, 0, 0, 56, 32, 72, 32, 128, 192, 72, 32 },
    { 5, 0, 0, 0, 128, 32, 384, 32, 200, 192, 16, 32 },
    { 5, 0, 1, 0, 512, 32, 72, 32, 128, 192, 72, 32 },
    { 0, 0, 0, 0, 192, 34, 256, 32, 0, 224, 256, 32 },
    { 2, 0, 0, 0, 56, 112, 256, 32, 0, 192, 256, 32 },
    { 15, 0, 0, 0, 88, 112, 192, 32, 0, 0, 192, 32 },
    { 15, 0, 0, 0, 88, 112, 192, 32, 0, 32, 192, 32 },
    { 16, 0, 0, 0, 63, 180, 242, 24, 0, 0, 32, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 224, 256, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 224, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 228, 256, 32, 0, 0, 256, 32 },
    { 2, 0, 0, 0, 56, 112, 256, 32, 0, 192, 256, 32 },
    { 15, 0, 0, 0, 104, 112, 160, 32, 0, 64, 160, 32 },
    { 15, 0, 0, 0, 104, 108, 160, 32, 0, 92, 160, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 224, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 228, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 272, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 280, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 320, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 328, 256, 32, 0, 0, 256, 32 },
};

UiDef D_00558430[5] = {
    { 2, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 4, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 0, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 3, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 1, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
};
#endif
extern UiDef D_00558494;        /* an empty file */
extern u8 D_00301D60[];         /* the system save */
extern u8 D_0030665B[];         /* (Options) */
s32 func_0034B080(u8 c);
s32 func_0034B0C0(s32 i);
s32 func_0034D610(s32 i);

/* The parts of the save data the select screen reads: the files that exist, each file's items, score and costume slots. */
typedef struct {
    u8 pad0[0x16];
    u16 score;              /* 0x16 */
    u8 pad18[0x58 - 0x18];
    u16 slot[8][4];         /* 0x58 */
} SaveFileRec;
typedef struct {
    u8 pad0[0x51C];
    s32 itemBits[5][2];     /* 0x51C: per file, a bit per item */
    u8 pad544[0x23A4 - 0x544];
    SaveFileRec file[5];    /* 0x23A4 */
    u8 pad269C[0x4078 - 0x269C];
    s32 fileBits[1];        /* 0x4078: a bit per file that exists */
} SelectSave;
#define SELECT_SAVE ((SelectSave *)D_00301D60)

/* The per-file lists of the select screen sit at fixed distances from each other; one pointer into the first reaches the entry of file place n in all of them. */
typedef struct {
    u8 pad0[0x28];
    s32 shown;              /* 0x28: the file's place on the screen is filled */
    u8 pad2C[0xB8 - 0x2C];
    s32 file;               /* 0xB8: save file number */
    u8 padBC[0x144 - 0xBC];
    s32 score;              /* 0x144 */
    u8 pad148[0x1D0 - 0x148];
    s32 unk1D0;             /* 0x1D0 */
} SelectColumn;
/* The item count sits too far into the struct for a 16-bit offset: the original adds the whole offset to the column pointer. */
#define SELECT_ITEM_COUNT(col) (*(s32 *)((u8 *)(col) + 0x8290)) /* match: member access splits the offset into hi and lo */

/* Sets the select screen up: its pictures, and the save files with their items. */
void func_00542640(TitleWork *w) {
    SelectWork *s;
    u8 *opt;
    UiElem *e;
    UiDef *d;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    SelectColumn *row;
    s32 m;
    s32 c;
    s32 v;
    f32 f;
    s32 cnt;
    SelectColumn *col;

    D_002F88B0[3] = 0;
    opt = D_002F88B0;
    s = D_003065FC[0];
    for (i = 0; i < 4; i++) {
        opt[8 + i] = 0;
        ((s16 *)opt)[8 + i] = 0;
        opt[0xC + i] = 0;
    }
    opt[4] = 1;
    opt[5] = 0;
    e = &s->elems[35];
    d = D_005584A8;
    for (i = 6; i < 128; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UI_SET(e, d);
        e->color = -1;
    }
    e = &s->elems[128];
    d = D_005589C0;
    for (i = 0; i < 93; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UI_SET(e, d);
        e->color = -1;
    }
    d = D_00559120;
    for (i = 0; i < 4; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UI_SET(e, d);
        e->color = -1;
    }
    e = &s->elems[256];
    d = D_00559190;
    for (i = 0; i < 27; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UI_SET(e, d);
        e->color = -1;
    }
    for (i = 0; i < 35; i++) {
        s->file[i] = -1;
        s->score[i] = 0;
        s->unk1D0[i] = -1;
    }
    n = 0;
    for (i = 0; i <= 4; i++) {
        s32 word = SELECT_SAVE->fileBits[i >> 5];
        if (word & (1 << (i % 32))) {
            col = (SelectColumn *)((u8 *)&s->file[n] - 0xB8);
            col->file = i;
            col->unk1D0 = func_0034B0C0(i);
            v = SELECT_SAVE->file[i].score;
            if (v > 9999) {
                v = 9999;
            }
            col->score = v;
            SELECT_ITEM_COUNT(col) = 0;
            k = 0;
            for (j = 0; j < 64; j++) {
                if (SELECT_SAVE->itemBits[i][j >> 5] & (1 << (j & 0x1F))) {
                    s->items[n][k] = j;
                    k++;
                    SELECT_ITEM_COUNT(col)++;
                }
            }
            cnt = SELECT_ITEM_COUNT(col);
            if (cnt < 13) {
                f = 0.0f;
            } else {
                f = 12.0f / (f32)cnt;
            }
            if (cnt - 12 <= 0) {
                s->unk8362[n] = 0;
                s->unk831C[n] = 0;
            } else {
                s->unk831C[n] = 200.0f * f;
                s->unk8362[n] = (200 - s->unk831C[n]) / (s16)(SELECT_ITEM_COUNT(col) - 12);
                s->unk831C[n] += (s16)(200 - (s->unk831C[n] + s->unk8362[n] * (SELECT_ITEM_COUNT(col) - 12)));
            }
            n++;
        }
        s->unk83AC[i] = func_0034D610(i & 0xFF) & 0xFF;
        for (j = 0; j < 8; j++) {
            if (SELECT_SAVE->file[i].slot[j][0] != 0 || SELECT_SAVE->file[i].slot[j][1] != 0 || SELECT_SAVE->file[i].slot[j][2] != 0 || SELECT_SAVE->file[i].slot[j][3] != 0) {
                s->unk8438[i][j] = 1;
            } else {
                s->unk8438[i][j] = 0;
            }
        }
    }
    s->files = n;
    if (!(D_002F88B0[1] & 1)) {
        if (s->file[n - 1] == 4) {
            if (s->score[n - 1] == 0) {
                s->cur = n - 1;
            } else {
                c = D_0030665B[0];
                for (k = 0; k < n; k++) {
                    if (s->unk1D0[k] == c) {
                        break;
                    }
                }
                if (k >= n) {
                    s->cur = 0;
                } else {
                    s->cur = func_0034B080(c);
                }
            }
        } else {
            s->cur = n - 1;
        }
    } else {
        s->cur = 0;
    }
    m = 0;
    for (i = 0; i < 35; i++) {
        row = (SelectColumn *)((s32 *)s + i);
        c = row->file;
        if (c != -1) {
            if (c < 5) {
                d = &D_00558430[c];
            } else {
                d = &D_00558494;
            }
            e = &s->elems[m];
            UI_SET(e, d);
            if (i == 0) {
                e->color = -1;
            } else {
                e->color = 0xFF808080;
            }
            row->shown = 1;
            m++;
        }
    }
    d = &D_00558494;
    for (e = &s->elems[m]; m < 35; m++, e++) {
        UI_SET(e, d);
        e->color = 0xFF808080;
        s->shown[m] = -1;
    }
}

void func_00348DA0(void);
void func_00543DA0(SelectWork *s, s32 dir);
void func_005440C0(UiElem *e, s32 n);
void func_00544310(SelectWork *s);
void func_00544370(SelectWork *s);
void func_00544390(SelectWork *s);
void func_00544430(SelectWork *s);
void func_00544B80(SelectWork *s);

#ifdef VERSION_F2
#ifdef VERSION_F2
extern s16 D_005593B0[35], D_00559400[35], D_00559450[35], D_005594A0[35];   /* wheel places */
#else
s16 D_005593B0[35] = {
    112, 392, 554, 716, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, -220, -66,
};
s16 D_00559400[35] = {
    80, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
};
s16 D_00559450[35] = {
    256, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
};
s16 D_005594A0[35] = {
    192, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
};
#endif
#else
s16 D_005593B0[35] = {
    112, 392, 554, 716, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, -220, -66,
};
s16 D_00559400[35] = {
    80, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
};
s16 D_00559450[35] = {
    256, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
};
s16 D_005594A0[35] = {
    192, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
};
#endif

/* Puts the files on the wheel, the current one in front. */
static void func_00543A40(SelectWork *s) {
    UiElem *e;
    s32 k;
    s32 t = s->cur;
    s16 *px = D_005593B0;
    s16 *py = D_00559400;
    s16 *pw = D_00559450;
    s16 *ph = D_005594A0;

    for (k = 0; k < 35; k++) {
        e = &s->elems[t];
        e->visible = 1;
        e->bx = *px++;
        e->by = *py++;
        e->bw = *pw++;
        e->bh = *ph++;
        if (e->bx < 0) {
            if (e->bx + e->bw <= 0) {
                e->visible = 0;
            }
        } else if (e->bx >= 0x280) {
            e->visible = 0;
        }
        if (t == s->cur) {
            e->color = -1;
        } else {
            e->color = 0xFF808080;
        }
        if (++t == 35) {
            t = 0;
        }
    }
}

#pragma push
#pragma optimization_level 4
/* Starts a turn of the wheel (dir 1: backwards). */
static void func_00543B40(SelectWork *s, s32 dir) {
    s32 i;
    s32 v;

    if (dir == 1) {
        for (i = 0; i < 35; i++) {
            v = s->order[i] + 1;
            if (v == 35) {
                v = 0;
            }
            s->order2[i] = v;
        }
    } else {
        for (i = 0; i < 35; i++) {
            v = s->order[i] - 1;
            if (v < 0) {
                v += 35;
            }
            s->order2[i] = v;
        }
    }
    for (i = 0; i < 35; i++) {
        s->fx[i] = (s16)D_005593B0[s->order[i]];
        s->tx[i] = (s16)D_005593B0[s->order2[i]];
        s->angle[i] = 0;
        if (dir == 1) {
            s->dx[i] = (s->tx[i] - s->fx[i]) / 8.0f;
        } else {
            s->dx[i] = -1.0f * ((s->fx[i] - s->tx[i]) / 8.0f);
        }
        s->speed[i] = 0x1000;
        s->dy[i] = (f32)((s16)D_00559400[s->order2[i]] - (s16)D_00559400[s->order[i]]) / 8.0f;
        s->dh[i] = (f32)((s16)D_005594A0[s->order2[i]] - (s16)D_005594A0[s->order[i]]) / 4.0f;
        s->dw[i] = (f32)((s16)D_00559450[s->order2[i]] - (s16)D_00559450[s->order[i]]) / 4.0f;
        s->elems[i].color = (s->elems[i].color & 0xFF000000) | 0x808080;
    }
}
#pragma pop

/* Select step 8: choose a save file (a wheel of files; the items list on request). */
void func_00544620(TitleWork *w, SelectWork *s) {
    s32 i;
    s32 k;
    s32 v;
    UiElem *e;
    s32 *p;

    switch (s->sel) {
    case 0:
        for (i = 0; i < 35; i++) {
            s->order[i] = i;
            s->order2[i] = i;
        }
        for (i = 0; i < s->cur; i++) {
            for (k = 0; k < 35; k++) {
                p = &s->order[k];
                v = *p - 1;
                if (v < 0) {
                    v += 35;
                }
                *p = v;
                s->order2[k] = v;
            }
        }
        func_00543A40(s);
        for (e = &s->elems[35], i = 35; i < 62; i++, e++) {
            e->visible = 1;
        }
        for (e = &s->elems[62], i = 62; i < 83; i++, e++) {
            e->visible = 0;
        }
        s->elems[36].visible = 0;
        s->elems[37].visible = 0;
        s->unk24 = 0;
        s->sel++;
        s->timer2 = 0x14;
        func_001BA7A0(8);
        func_00348DA0();
        break;
    case 1:
        if (s->timer2 != 0) {
            s->timer2--;
        } else if (s->pressed & 0x200) {
            s->sel = 3;
            func_00544430(s);
            request_bank_twelve_sound_by_event(2);
            break;
        } else if (s->pressed & 0x10) {
            func_00544370(s);
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            s->sel = 4;
            s->timer2 = 0x14;
            func_001BA7A0(7);
            configure_stream_channel_level_ramp(0, 0, 0x14);
            break;
        } else if (s->pressed & 0x20) {
            func_00544370(s);
            request_bank_twelve_sound_by_event(7);
            s->sel = 4;
            s->timer2 = 0x14;
            func_001BA7A0(7);
            break;
        } else if ((s->nav & 8) && s->cur != s->files - 1) {
            s->sub = 0;
            goto turn;
        } else if ((s->nav & 4) && s->cur != 0) {
            s->sub = 1;
            goto turn;
        }
        func_005440C0(&s->elems[36], 0x24);
        func_005440C0(&s->elems[37], 0x25);
        s->elems[36].visible = 1;
        s->elems[37].visible = 1;
        if (s->cur == 0) {
            s->elems[36].visible = 0;
        }
        if (s->cur == s->files - 1) {
            s->elems[37].visible = 0;
        }
        break;
    case 2:
        func_00543DA0(s, s->sub);
        if (--s->timer2 == 0) {
            if (s->sub == 0) {
                s->cur++;
            } else {
                s->cur--;
            }
            for (i = 0; i < 35; i++) {
                s->order[i] = s->order2[i];
            }
            func_00543A40(s);
            s->sel--;
        }
        break;
    case 3:
        if (s->pressed & 0x200) {
            s->sel = 1;
            func_00544390(s);
            request_bank_twelve_sound_by_event(2);
        } else if (s->nav & 1) {
            if (s->scroll > 0) {
                s->scroll--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (s->nav & 2) {
            if (s->scroll + 12 < s->itemCount[s->file[s->cur]]) {
                s->scroll++;
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 4:
        if (--s->timer2 == 0) {
            v = 1;
            if (s->unk24 == v) {
                if (disabled_feature_query_zero(0xE) != 0) {
                    s->timer2 = 1;
                } else {
                    func_00349E20();
                    s->timer2 = 10;
                }
            } else {
                s->timer2 = v;
            }
            s->sel++;
            return;
        }
        break;
    case 5:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                func_00542F70(w);
                cancel_profile_fade_clear_fullscreen();
                func_005403B0(w);
            } else {
                D_002F88B0[6] = s->file[s->cur];
                D_002F88B0[3] = func_0034B0C0(D_002F88B0[6]);
                func_00544310(s);
            }
        }
        return;
    }
    func_00544B80(s);
    return;
turn:
    func_00544370(s);
    request_bank_twelve_sound_by_event(6);
    s->timer2 = 8;
    func_00543B40(s, s->sub);
    func_00544B80(s);
    s->sel = 2;
}


/* Puts the title menu in state 9 with no selection. */
void func_00544310(SelectWork *s) {
    s->state = 9;
    s->sel = 0;
    s->sub = 0;
}

/* Hides the wheel's arrows. */
void func_00544370(SelectWork *s) {
    s->elems[36].anim = 0;
    s->elems[37].anim = 0;
    s->elems[36].visible = 0;
    s->elems[37].visible = 0;
}


/* Back from the item list to the wheel. */
void func_00544390(SelectWork *s) {
    s32 i;
    UiElem *e;

    func_00543A40(s);
    for (e = &s->elems[36], i = 0; i < 59; i++, e++) {
        e->visible = 1;
    }
    for (e = &s->elems[62], i = 62; i < 99; i++, e++) {
        e->visible = 0;
    }
    for (e = &s->elems[35], i = 35; i < 62; i++, e++) {
        e->visible = 1;
    }
    s->elems[36].visible = 0;
    s->elems[37].visible = 0;
}

/* The current file's item list. */
void func_00544430(SelectWork *s) {
    s32 i;
    UiElem *e;

    for (e = &s->elems[35], i = 35; i < 62; i++, e++) {
        e->visible = 0;
    }
    for (e = &s->elems[0], i = 0; i < 6; i++, e++) {
        e->visible = 0;
    }
    for (e = &s->elems[36], i = 36; i < 59; i++, e++) {
        e->visible = 0;
    }
    for (e = &s->elems[62], i = 62; i < 99; i++, e++) {
        e->visible = 1;
    }
    for (e = &s->elems[83], i = 83; i < 88; i++, e++) {
        if (i - 0x53 == s->file[s->cur]) {
            e->visible = 1;
        } else {
            e->visible = 0;
        }
    }
    s->elems[67].bh = s->unk831C[s->file[s->cur]];
    s->scroll = 0;
}

/* Built at optimization level 4 (the wheel's turn). */
#pragma push
#pragma optimization_level 4

/* One frame of the wheel's turn. */
void func_00543DA0(SelectWork *s, s32 dir) {
    s32 i;
    UiElem *e = s->elems;
    s16 t;

#ifdef VERSION_F2
    for (i = 0; i < 35; i++) {
        if (e->used == 0) {
            continue;   /* @bug: e stays on this element, so no later one moves either */
        }
#else
    for (i = 0; i < 35; i++, e++) {
#endif
        e->visible = 1;
        if (s->fx[i] < 800.0f && !(s->fx[i] <= -300.0f)) {
            if (!(s->tx[i] < 800.0f)) {
                e->visible = 0;
            }
            s->angle[i] = (s->angle[i] + s->speed[i]) & 0x7FFF;
            s->fx[i] += s->dx[i];
            if (!(s->dx[i] < 0.0f)) {
                if (!(s->fx[i] < s->tx[i])) {
                    s->fx[i] = s->tx[i];
                    s->dx[i] = 0.0f;
                    s->speed[i] = 0;
                    if (s->fx[i] == (f32)(s16)D_005593B0[0]) {
                        s->elems[i].color = -1;
                    }
                }
            } else if (s->fx[i] <= s->tx[i]) {
                s->fx[i] = s->tx[i];
                s->dx[i] = 0.0f;
                s->speed[i] = 0;
                if (s->fx[i] == (f32)(s16)D_005593B0[0]) {
                    s->elems[i].color = -1;
                }
            }
            e->bx = s->fx[i];
            e->bw = (f32)e->bw + s->dw[i];
            if (!(s->dw[i] < 0.0f)) {
                if (e->bw >= (s16)D_00559450[s->order2[i]]) {
                    s->dw[i] = 0.0f;
                    e->bw = D_00559450[s->order2[i]];
                }
            } else if (e->bw <= (s16)D_00559450[s->order2[i]]) {
                s->dw[i] = 0.0f;
                e->bw = D_00559450[s->order2[i]];
            }
            e->bh = (f32)e->bh + s->dh[i];
            if (!(s->dh[i] < 0.0f)) {
                if (e->bh >= (s16)D_005594A0[s->order2[i]]) {
                    s->dh[i] = 0.0f;
                    e->bh = D_005594A0[s->order2[i]];
                }
            } else if (e->bh <= (s16)D_005594A0[s->order2[i]]) {
                s->dh[i] = 0.0f;
                e->bh = D_005594A0[s->order2[i]];
            }
            e->by = 0x110 - e->bh;
        }
        t = e->bx;
        if (t < 0) {
            if (t + e->bw <= 0) {
                e->visible = 0;
            }
        } else if (t >= 0x280) {
            e->visible = 0;
        }
#ifdef VERSION_F2
        e++;
#endif
    }
}
#pragma pop

extern f32 D_00239CB8;          /* 2 pi */

/* The wheel's arrows (pictures 0x24, 0x25): fade in, hold, fade out. */
void func_005440C0(UiElem *e, s32 n) {
    if (n == 0x24 || n == 0x25) {
        switch (e->anim) {
        case 0:
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            e->alpha = 255.0f * func_00191B60(D_00239CB8 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
                e->timer = 0x10;
                e->phase = 0x4000;
                e->anim++;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            e->alpha = 255.0f * func_00191B60(D_00239CB8 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha <= 0) {
                e->alpha = 0;
                e->phase = 0;
                e->anim = 1;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        e->color = (e->alpha << 24) | 0xFFFFFF;
    }
}

void func_00548A00(SelectWork *s, UiElem *e, s32 n);   /* draws n pictures */
char **get_scenario_story_lines(s32 file);                        /* a file's description lines */
char *decode_event_list_text(s32 file, s32 item);               /* an item's name */
s32 sprintf(char *dst, const char *fmt, ...);
extern char D_00560720[];       /* no items */
extern char D_00560740[];       /* "%3d%%" (found) */
extern char *D_00558410[];      /* debug: file names */

/* Draws the file wheel, or the item list. */
void func_00544B80(SelectWork *s) {
    UiElem tmp;
    char buf[0x10];
    UiElem *e;
    char **lines;
    s32 file;
    s32 t;
    s32 i;
    s32 y;

    if (s->sel == 3) {
        s->elems[67].visible = 1;
        s->elems[67].bh = s->unk831C[s->file[s->cur]];
        e = &s->elems[67];
        if (s->elems[67].bh != 0) {
            e->by = s->unk8362[s->file[s->cur]] * s->scroll + 0x9A;
            func_00548A00(s, e, 1);
        }
        s->elems[67].visible = 0;
        for (e = &s->elems[90], i = 0; i < 8; i++, e++) {
            if (s->unk8438[s->file[s->cur]][i] != 0) {
                e->color = -1;
            } else {
                e->color = 0xFF404040;
            }
        }
    }
    t = s->cur - 2;
    if (t < 0) {
        t += 35;
    }
    for (i = 0; i < 6; i++) {
        e = &s->elems[t];
        if (s->sel == 3) {
            e->visible = 0;
        } else {
            if (e->page == 5) {
                e->frame = (e->frame + 1) & 7;
                tmp = *e;
                tmp.page = e->frame + 0x11;
                func_00548A00(s, &tmp, 1);
            } else {
                func_00548A00(s, e, 1);
            }
            if (++t == 35) {
                t = 0;
            }
        }
    }
    func_00548A00(s, &s->elems[35], 0x40);
    if (s->cur < 5) {
        set_active_font_draw_order_word78(-2);
        set_active_font_palette_index_word(0);
        set_active_font_packed_rgba(0x80808080);
        if (s->sel == 3) {
            file = s->file[s->cur];
            if (s->itemCount[file] == 0) {
                set_font_line_and_advance_size(0x14);
                set_active_font_cursor_xy(0x90, 0xEA);
                draw_text_at_cursor((u8 *)D_00560720);
            } else {
                set_font_line_and_advance_size(0x14);
                for (i = s->scroll, y = 0x90; i < s->itemCount[s->file[s->cur]]; y += 0x14, i++) {
                    if (i - s->scroll > 11) {
                        break;
                    }
                    set_active_font_cursor_xy(0x90, y);
                    file = s->file[s->cur];
                    draw_text_at_cursor((u8 *)decode_event_list_text(file, (u8)s->items[file][i]));
                }
                set_active_font_cursor_xy(0x1F4, 0x6E);
                sprintf(buf, D_00560740, s->unk83AC[s->file[s->cur]]);
                draw_text_at_cursor((u8 *)buf);
            }
            return;
        }
        set_font_line_and_advance_size(0x14);
        set_active_font_cursor_xy(0x54, 0x12A);
        for (lines = get_scenario_story_lines(s->file[s->cur]); *lines != NULL;) {
            draw_text_at_cursor((u8 *)*lines++);
        }
        if (disabled_feature_query_zero(0) != 0) {
            draw_text_at_cursor((u8 *)D_00558410[s->file[s->cur]]);
        }
    }
}


typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;
    s16 u0, v0, u1, v1, u2, v2;
} Tri2D;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} Rect2D;

void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n);
s32 flPS2psAddQueue(u32 *pkt);
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly);
#ifdef VERSION_F2
extern u32 D_00559640[];
#else
u32 D_00559640[20] = {
    0x70000004, 0x00000000, 0x00000000, 0x00000000, 0x00008001,
    0x64000000, 0x00535310, 0x00000000, 0x00000156, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
#endif

/* A textured rectangle at depth z (0 is the far plane, negative wraps to the near end), as main's
   emit_textured_sprite_from_desc with its depth passed in. */
void func_00548EB0(Sprite2D *s, s32 z) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;

    if (flPs2State.unk3F4 == 0) {
        /* match: the statements in this order give the original registers */
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
        x = 16.0f * (s->x * sx);
        y = s->y * 16;
        w = 16.0f * (s->w * sx);
        h = s->h * 16;
        if (flPs2State.field == 0) {
            y >>= 1;
            h >>= 1;
        }
        x += ox;
        y += oy;
        flPS2_Mem_move16_16A((u128 *)D_00559640, (u128 *)PS2_SPR(0x70000000), 3);
        *(u64 *)PS2_SPR(0x70000018) = 0x535310;
        c = convert_color_to_half_intensity(s->color, 0);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)z << 32) | ((s64)x | ((s64)y << 16));
        *(u64 *)PS2_SPR(0x70000040) = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000048) = ((u64)(u32)z << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}
s32 net_flps0004(Rect2D *r);
s32 emit_textured_triangle_three_uv(Tri2D *t);

s32 emit_colored_two_vertex_packet(Rect2D *r);
#ifdef VERSION_F2
extern u32 D_0055B210[];
#else
u32 D_0055B210[56] = {
    0xFF5A5A5A, 0xFF5A5A00, 0xFF005A5A, 0xFF005A00, 0xFF5A005A, 0xFF5A0000, 0xFF00005A,
    0xFF3C3C3C, 0xFF3C3C00, 0xFF003C3C, 0xFF003C00, 0xFF3C003C, 0xFF3C0000, 0xFF00003C,
    0xFF1E1E1E, 0xFF1E1E00, 0xFF001E1E, 0xFF001E00, 0xFF1E001E, 0xFF1E0000, 0xFF00001E,
    0xFF0F0F0F, 0xFF141408, 0xFF081414, 0xFF081408, 0xFF140814, 0xFF140808, 0xFF080814,
    0xFF0A0A0A, 0xFF0F0F05, 0xFF050F0F, 0xFF050F05, 0xFF0F050F, 0xFF0F0505, 0xFF05050F,
    0xFF070707, 0xFF070700, 0xFF000707, 0xFF000700, 0xFF070007, 0xFF070000, 0xFF000007,
    0xFF040404, 0xFF040400, 0xFF000404, 0xFF000400, 0xFF040004, 0xFF040000, 0xFF000004,
    0xFF010101, 0xFF010100, 0xFF000101, 0xFF000100, 0xFF010001, 0xFF010000, 0xFF000001,
};
#endif

/* Draws a 7 by 8 grid of the colours D_0055B210 and a red line across it at y 0xC0-0xC1. */
void func_0054C240(void) {
    s16 x;
    s16 y;
    Rect2D r;
    Rect2D line;
    u32 *c;
    s32 row;
    s32 col;

    y = 0x60;
    c = D_0055B210;
    for (row = 0; row < 8; row++) {
        x = 0;
        for (col = 0; col < 7; col++) {
            r.x0 = x;
            r.y0 = y;
            r.x1 = r.x0 + 0x5C;
            r.y1 = r.y0 + 0x10;
            r.color = *c++;
            net_flps0004(&r);
            x += 0x5C;
        }
        y += 0x10;
    }
    line.x0 = 0;
    line.color = 0xFFFF0000;
    line.y0 = 0xC0;
    line.x1 = 0x280;
    line.y1 = 0xC0;
    emit_colored_two_vertex_packet(&line);
    line.y0 = 0xC1;
    line.y1 = 0xC1;
    emit_colored_two_vertex_packet(&line);
}

/* Draws n of the select screen's pictures: blend mode by kind, mirrored (c) or flipped (d). */
void func_00548A00(SelectWork *s, UiElem *e, s32 n) {
    Sprite2D sp;
    Tri2D tri;
    Rect2D r;
    s32 tex;
    s32 i;

    initialize_render_state_if_flag_clear();
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    for (i = 0; i < n; i++, e++) {
        if (e->visible == 0) {
            continue;
        }
        tex = s->tex[e->page];
        switch (e->b) {
        case 0:
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            publish_combined_render_mode(4, 5);
            break;
        case 1:
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            publish_combined_render_mode(4, 1);
            break;
        case 2:
            flSetRenderState(0x6C, 1);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x5E, 0x12);
            break;
        case 3:
        case 4:
            flSetRenderState(0x6C, 1);
            flSetRenderState(0x63, 0x10000);
            publish_combined_render_mode(4, 5);
            break;
        }
        if (tex != 0) {
            admit_texture_palette_residency(1, &tex);
            flSetRenderState(4, tex);
            sp.color = e->color;
            sp.x = e->bx;
            sp.y = e->by;
            sp.w = e->bw;
            sp.h = e->bh;
            if (sp.x < 0x280 && sp.x + sp.w > 0 && sp.y < 0x1E0 && sp.y + sp.h > 0) {
                if (e->c == 1) {
                    sp.u1 = e->u0;
                    sp.u0 = sp.u1 + e->u1 - 1;
                    sp.v0 = e->v0;
                    sp.v1 = sp.v0 + e->v1 - 1;
                } else {
                    sp.u0 = e->u0;
                    sp.v0 = e->v0;
                    sp.u1 = sp.u0 + e->u1 - 1;
                    sp.v1 = sp.v0 + e->v1 - 1;
                }
                if (e->d == 0) {
                    switch (e->b) {
                    case 2:
                        func_00548EB0(&sp, -0x18);
                        break;
                    case 3:
                        func_00548EB0(&sp, -0x20);
                        break;
                    case 4:
                        func_00548EB0(&sp, -0x10);
                        break;
                    default:
                        emit_textured_sprite_from_desc(&sp);
                        break;
                    }
                } else {
                    tri.color = sp.color;
                    tri.x0 = sp.x;
                    tri.y0 = sp.y;
                    tri.u0 = sp.u0;
                    tri.v0 = sp.v1;
                    tri.x1 = sp.x + sp.w;
                    tri.y1 = sp.y;
                    tri.u1 = sp.u1;
                    tri.v1 = sp.v1;
                    tri.x2 = sp.x;
                    tri.y2 = sp.y + sp.h;
                    tri.u2 = sp.u0;
                    tri.v2 = sp.v0;
                    emit_textured_triangle_three_uv(&tri);
                    tri.x0 = sp.x + sp.w;
                    tri.y0 = sp.y + sp.h;
                    tri.u0 = sp.u1;
                    tri.v0 = sp.v0;
                    emit_textured_triangle_three_uv(&tri);
                }
            }
        } else {
            r.x0 = e->bx;
            r.y0 = e->by;
            r.x1 = r.x0 + e->bw;
            r.y1 = r.y0 + e->bh;
            r.color = e->color;
            net_flps0004(&r);
        }
    }
}

/* --- select step 9: the character (and costume) --- */

extern u8 *D_00558300[];        /* per save file: the character/costume pairs */
extern u8 D_00358F00[];         /* SUBMAIN: the extra characters, 12 bytes each */
static void func_005442F0(SelectWork *s);
static void func_00544330(SelectWork *s);
void func_00544540(SelectWork *s);
void func_00544570(SelectWork *s);
static void func_00544FA0(UiElem *e, s32 n);
static void func_00545290(TitleWork *w, SelectWork *s);
void func_00545350(TitleWork *w, SelectWork *s);
void func_00545530(TitleWork *w, SelectWork *s);
void func_00545780(TitleWork *w, SelectWork *s);
void func_00545840(UiElem *e, s32 n);
void func_00546500(TitleWork *w, SelectWork *s);

/* Hides the arrows and the characters' highlights. */
void func_00545A70(SelectWork *s) {
    s32 i;

#ifdef VERSION_F2   /* File 2 has one more element before these */
    s->elems[152].anim = 0;
    s->elems[153].anim = 0;
    s->elems[152].visible = 0;
    s->elems[153].visible = 0;
#else
    s->elems[151].anim = 0;
    s->elems[152].anim = 0;
    s->elems[151].visible = 0;
    s->elems[152].visible = 0;
#endif
    for (i = 0; i < 8; i++) {
        s->elems[128 + i].anim = 0;
        s->elems[128 + i].visible = 0;
    }
}


/* Puts the title menu in state 8 with no selection. */
static void func_005442F0(SelectWork *s) {
    s->state = 8;
    s->sel = 0;
    s->sub = 0;
}

/* Puts the title menu in state 10 with no selection. */
static void func_00544330(SelectWork *s) {
    s->state = 10;
    s->sel = 0;
    s->sub = 0;
}

/* The character's item list off, and on. */
void func_00544540(SelectWork *s) {
    s32 i;
    UiElem *e = &s->elems[56 + 128];

    for (i = 56; i < 93; i++) {
        e->visible = 0;
        e++;
    }
}

/* Shows the selection screen's elements and highlights the entry of the current file. */
void func_00544570(SelectWork *s) {
    s32 i;
    UiElem *e = &s->elems[56 + 128];

    for (i = 56; i < 93; i++) {
        e->visible = 1;
        e++;
    }
    e = &s->elems[77 + 128];
    for (i = 77; i < 82; i++) {
        if (i - 0x4D == s->file[s->cur]) {
            e->visible = 1;
        } else {
            e->visible = 0;
        }
        e++;
    }
    s->elems[189].bh = s->unk831C[s->file[s->cur]];
    s->scroll = 0;
}

extern s16 D_005594F0[][2];     /* the character wheel's places */

extern s16 D_005594F2[][2];   /* D_005594F0[][1] through its own symbol */
/* The character screen's pictures: which are shown at first, and where. */
static void func_00544FA0(UiElem *e, s32 n) {
    switch (n) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        e->visible = 0;
        e->bx = D_005594F0[2][0];
        e->by = D_005594F0[2][1];
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        n -= 9;
        e->visible = 1;
        e->bx = D_005594F0[n][0];
        e->by = D_005594F2[n][0];
        break;
    case 0x12:
        e->visible = 1;
        break;
    case 0x17:
    case 0x18:
        e->bw = 0x1E;
        e->bh = 0x1E;
        break;
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x5D:
    case 0x5E:
    case 0x5F:
    case 0x36:
    case 0x37:
    case 0x60:
        e->visible = 1;
        break;
    default:
        e->visible = 0;
        break;
    }
}

extern s32 D_00558B28;

/* Puts the characters' portraits on the wheel, the chosen one in the middle. */
static void func_00545290(TitleWork *w, SelectWork *s) {
    UiElem *e;
    UiDef *d;
    s32 i;
    s32 t;
    s32 end = 0x11;
    s32 n;
    s32 k;

    if (s->extraCount != 0) {
        end = 0x12;
        n = 9;
    } else {
        n = 8;
    }
    t = w->unkC - 2;
    if (t < 0) {
        t += n;
    }
    e = &s->elems[137];
    for (i = 9; i < end; i++) {
        d = &D_005589C0[t + 9];
        if (d->page == 0xFF) {
            break;
        }
        t++;
        e->u0 = d->u0;
        e->v0 = d->v0;
        e++;
        if (t >= n) {
            t = 0;
        }
        k = i - 9;
        s->wheel[k] = k;
    }
    s->elems[146].page = D_005589C0[18].page;
}


/* The character wheel's arrows (pictures 0x17, 0x18): fade in, hold, fade out. */
void func_00545840(UiElem *e, s32 n) {
    if (n == 0x17 || n == 0x18) {
        switch (e->anim) {
        case 0:
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            e->alpha = 255.0f * func_00191B60(D_00239CB8 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
                e->timer = 0x10;
                e->phase = 0x4000;
                e->anim++;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            e->alpha = 255.0f * func_00191B60(D_00239CB8 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha <= 0) {
                e->alpha = 0;
                e->phase = 0;
                e->anim = 1;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        e->color = (e->alpha << 24) | 0xFFFFFF;
    }
}


/* Built at optimization level 4. */
#pragma push
#pragma optimization_level 4
/* One frame of the character wheel's turn. */
void func_00545530(TitleWork *w, SelectWork *s) {
    s32 i;
    UiElem *e;
    s32 last;
    s32 n;

    if (s->extraCount != 0) {
        last = 8;
        n = 9;
    } else {
        last = 7;
        n = 8;
    }
    for (i = 0; i < n; i++) {
        e = &(&s->elems[128])[i + 9];
        s->cangle[i] = (s->cangle[i] + s->cspeed[i]) & 0x7FFF;
        s->cfx[i] += s->cdx[i] * func_00191B60(D_00239CB8 * (f32)(u16)s->cangle[i] / 65536.0f);
        if (s->sub == 0) {
            if (s->wheel[i] == last && (f32)0x28A <= s->cfx[i]) {
                s->cfx[i] = -1.0f * (f32)e->w;
                s->unk7 = 0;
            }
            if (s->unk7 == 0 && !(s->cfx[i] < s->ctx[i])) {
                s->cfx[i] = s->ctx[i];
                s->cdx[i] = 0.0f;
                s->cspeed[i] = 0;
            }
        } else {
            if (s->wheel[i] == 0 && !(-1.0f * (f32)e->w < s->cfx[i])) {
                s->cfx[i] = 0x28A;
                s->unk7 = 0;
            }
            if (s->unk7 == 0 && s->cfx[i] <= s->ctx[i]) {
                s->cfx[i] = s->ctx[i];
                s->cdx[i] = 0.0f;
                s->cspeed[i] = 0;
            }
        }
        e->bx = s->cfx[i];
    }
}
#pragma pop

/* The character select screen's tick: its cases are the steps (choose, turn the wheel, confirm, leave, item list). */
typedef struct {
    u8 unk0[4];
    u8 costumeBits[8];  /* 0x04: per character, a bit per extra costume */
    s32 extra[4];       /* 0x0C: a bit per extra character unlocked */
} SaveView;

void func_00545AB0(TitleWork *w, SelectWork *s) {
    s32 n;
    s32 j;
    s32 k;
    s32 v;
    s32 c;
    u8 *pair;
    UiElem *e;
    s32 bits;
    s32 *wp;
    s32 *wq;
    s32 i;

    s->blink--;
    if (s->blink < 0) {
        s->blink += 0x20;
    }
    s->frames++;
    switch (s->sel) {
    case 0:
        D_002F88B0[4] = 1;
        s->unk24 = 0;
        if (s->back != 0) {
            func_00545A70(s);
            for (e = &s->elems[128 + 9], v = 9; v < 56; v++, e++) {
                e->visible = 1;
            }
            *(s16 *)(D_002F88B0 + 0x10) = 0;
            D_002F88B0[5] = 0;
            s->back = 0;
            s->timer2 = 1;
            s->sel++;
            s->frames = 0;
        } else {
            s->extraCount = 0;
            for (v = 0; v < 128; v++) {
                if (((SaveView *)D_00301D60)->extra[v >> 5] & (1 << (v % 32))) {
                    s->extras[s->extraCount] = v;
                    s->extraCount++;
                }
            }
            for (n = 0; n < 8; n++) {
                s->costumes[n] = 0;
                s->costume[n][0] = 1;
                bits = ((SaveView *)D_00301D60)->costumeBits[n];
                for (j = 0; j < 2; j++) {
                    if (bits & (1 << j)) {
                        s->costume[n][j + 1] = 1;
                    } else {
                        s->costume[n][j + 1] = 0;
                    }
                }
                for (j = 0; j < 3; j++) {
                    if (s->costume[n][j] != 0) {
                        s->costumes[n]++;
                    }
                }
            }
            for (e = &s->elems[128], k = 0; k < 56; k++, e++) {
                func_00544FA0(e, k);
            }
            w->unkC = 0;
            w->unkD[0] = 0;
            func_00545290(w, s);
            func_00545780(w, s);
            s->timer2 = 0x14;
            func_001BA7A0(8);
            s->sel++;
            s->frames = 0;
            func_00348DA0();
        }
        break;
    case 1:
        if (s->timer2 != 0) {
            s->timer2--;
        } else if (s->pressed & 0x200) {
            s->sel = 6;
            func_00544570(s);
            request_bank_twelve_sound_by_event(2);
        } else {
            n = (s->extraCount != 0) ? 9 : 8;
            c = w->unkC;
            if (s->nav & 4) {
                c++;
                if (n - 1 < c) {
                    c = 0;
                }
                s->sub = 0;
            } else if (s->nav & 8) {
                c--;
                if (c < 0) {
                    c = n - 1;
                }
                s->sub = 1;
            }
            if (c != w->unkC) {
                func_00545A70(s);
                request_bank_twelve_sound_by_event(5);
                s->unk7 = 0;
                func_00545350(w, s);
                s->timer = 8;
                s->sel++;
                s->frames = 0;
            } else {
                if (w->unkC == 8) {
                    v = s->extraCount;
                } else {
                    v = s->costumes[w->unkC];
                }
                if (w->unkC == 8 || v != 1) {
                    if (s->nav & 1) {
                        if (w->unkD[0] != 0) {
                            w->unkD[0]--;
                        } else {
                            w->unkD[0] = v - 1;
                        }
                        request_bank_twelve_sound_by_event(2);
                    }
                    if (s->nav & 2) {
                        if (w->unkD[0] != v - 1) {
                            w->unkD[0]++;
                        } else {
                            w->unkD[0] = 0;
                        }
                        request_bank_twelve_sound_by_event(2);
                    }
                }
                if (s->pressed & 0x10) {
                    func_00545A70(s);
                    request_bank_twelve_sound_by_event(1);
                    s->unk24 = 1;
                    s->sel = 4;
                    s->timer2 = 0x14;
                    func_001BA7A0(7);
                } else if (s->pressed & 0x20) {
                    func_00545A70(s);
                    request_bank_twelve_sound_by_event(w->unkC + 8);
                    s->sel = 3;
                    func_001BA7A0(4);
                    s->timer2 = 8;
                } else if (s->sel == 1) {
                    func_00545840(&s->elems[151], 0x17);
                    func_00545840(&s->elems[152], 0x18);
                    s->elems[151].visible = 1;
                    s->elems[152].visible = 1;
                    for (n = 0; n < 8; n++) {
                        func_00545840(&(&s->elems[128])[n], n);
                        (&s->elems[128])[n].visible = 1;
                    }
                }
            }
        }
        break;
    case 2:
        if (s->extraCount != 0) {
            n = 9;
        } else {
            n = 8;
        }
        if (--s->timer == 0) {
            if (s->sub == 0) {
                v = w->unkC - 1;
                if (v < 0) {
                    v += n;
                }
                w->unkC = v;
                for (i = 0; i < n; i++) {
                    wp = &s->wheel[i];
                    s->wheel[i]++;
                    if (n - 1 < s->wheel[i]) {
                        *wp = 0;
                    }
                }
            } else {
                v = w->unkC + 1;
                if (v >= n) {
                    v = 0;
                }
                w->unkC = v;
                /* match: wp is the row pointer here and wq the store pointer; the two names and this order make the compiler colour them as the original did */
                for (i = 0; i < n; i++) {
                    wp = (s32 *)s + i;
                    wq = &s->wheel[i];
                    ((SelectWork *)wp)->wheel[0]--;
                    if (((SelectWork *)wp)->wheel[0] < 0) {
                        *wq += n;
                    }
                }
            }
            w->unkD[0] = 0;
            s->sel--;
        } else {
            func_00545530(w, s);
        }
        break;
    case 3:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                s->timer2 = 0x14;
                func_001BA7A0(7);
                s->sel++;
            } else {
                s->timer2 = 1;
                s->sel = 5;
            }
        } else if (s->unk24 != 1) {
            for (e = &s->elems[128], i = 0; i < 128; i++, e++) {
                switch (i) {
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                    e->visible = 1;
                    break;
                default:
                    e->visible = 0;
                    break;
                }
            }
        }
        break;
    case 4:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                s->timer2 = 1;
            } else if (disabled_feature_query_zero(0xE) != 0) {
                s->timer2 = 1;
            } else {
                func_00349E20();
                s->timer2 = 10;
            }
            s->sel++;
            return;
        }
        break;
    case 5:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                func_005442F0(s);
            } else {
                if (w->unkC == 8) {
                    D_002F88B0[8] = D_00358F00[s->extras[w->unkD[0]] * 12 + 2];
                    D_002F88B0[0xC] = 0;
                    *(s16 *)(D_002F88B0 + 0x10) = *(u16 *)(D_00358F00 + s->extras[w->unkD[0]] * 12) + 1;
                } else {
                    k = 0;
                    D_002F88B0[8] = w->unkC;
                    for (j = 0; j < 3; j++) {
                        if (s->costume[w->unkC][j] != 0) {
                            if (k == w->unkD[0]) {
                                break;
                            }
                            k++;
                        }
                    }
                    D_002F88B0[0xC] = j;
                }
                D_002F88B0[5] = 0;
                for (i = 0; i < 4; i++) {
                    D_002F88B0[0x18 + i] = 0;
                    D_002F88B0[0x1A + i] = 0;
                    ((s16 *)D_002F88B0)[0xE + i] = 0;
                }
                D_002F88B0[5] = 2;
                pair = D_00558300[D_002F88B0[6]];
                pair += D_002F88B0[8] * 2;
                D_002F88B0[0x18] = pair[0];
                D_002F88B0[0x19] = pair[1];
                func_00546500(w, s);
                func_00544330(s);
                return;
            }
        }
        return;
    case 6:
        if (s->pressed & 0x200) {
            s->sel = 1;
            func_00544540(s);
            request_bank_twelve_sound_by_event(2);
        } else if (s->nav & 1) {
            if (s->scroll > 0) {
                s->scroll--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (s->nav & 2) {
            if (s->scroll + 12 < s->itemCount[s->cur]) {
                s->scroll++;
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    }
    func_00546500(w, s);
}

/* The character wheel at rest, the first character in front. Built at optimization level 4. */
/* match: the store pointer is a declared local and `front` is an s32, in this declaration order: that fixes the order the compiler colours them in */
#pragma push
#pragma optimization_level 4
void func_00545780(TitleWork *w, SelectWork *s) {
    s32 i;
    s32 front;
    s32 *wp;
    s32 last = 7;
    s32 n;
    s32 t;
    s32 place;

    if (s->extraCount != 0) {
        last = 8;
        n = 9;
    } else {
        n = 8;
    }
    w->unkC = 0;
    w->unkD[0] = 0;
    front = w->unkC;
    for (i = 0; i < n; i++) {
        wp = &s->wheel[i];
        s->wheel[i] = i - front;
        if (s->wheel[i] < 0) {
            *wp += n;
        }
    }
    t = w->unkC;
    for (i = 0; i < n; i++) {
        place = t + 9;
        s->elems[128 + place].bx = D_005594F0[i][0];
        t++;
        if (last < t) {
            t = 0;
        }
    }
}
#pragma pop

#ifdef NON_MATCHING   /* not matching */
/* Starts a turn of the character wheel (sub 0: to the right). */
void func_00545350(TitleWork *w, SelectWork *s) {
    s32 last = 7;
    s32 n;
    s32 i;
    s32 from;
    s32 to;
    f32 d;
    f32 right = 0x28A;

    if (s->extraCount != 0) {
        last = 8;
        n = 9;
    } else {
        n = 8;
    }
    for (i = 0; i < n; i++) {
        from = s->wheel[i];
        if (s->sub == 0) {
            to = from + 1;
            if (last < to) {
                to = 0;
            }
        } else {
            to = from - 1;
            if (to < 0) {
                to = last;
            }
        }
        s->cfx[i] = D_005594F0[from][0];
        s->ctx[i] = D_005594F0[to][0];
        s->cangle[i] = 0;
        if (s->sub == 0) {
            if (s->wheel[i] == last) {
                s->unk7 = 1;
                d = (right + s->elems[137 + i].w - s->cfx[i]) + (s->ctx[i] + s->elems[137 + i].w);
            } else {
                d = s->ctx[i] - s->cfx[i];
            }
            s->cdx[i] = 2.0f * (d / 8.0f);
        } else {
            if (s->wheel[i] == 0) {
                s->unk7 = 1;
                d = s->cfx[i] + ((right - s->ctx[i]) + s->elems[137 + i].w);
            } else {
                d = s->cfx[i] - s->ctx[i];
            }
            s->cdx[i] = -1.0f * (2.0f * (d / 8.0f));
        }
        s->cspeed[i] = 0x1000;
    }
    s->elems[151].visible = 0;
    s->elems[152].visible = 0;
}
#endif


extern s16 D_00559520[5];       /* the costume arrows' places */
extern s16 D_0055952A[5];
extern s16 D_005583F0[5][3];    /* the profile lines: x, y, font size */
extern char *D_00558330[];      /* profile text, five lines per character */
extern char *D_00558318[];      /* costume names */
extern s16 D_0023A438[2];       /* where the costume name goes */
char *get_alternate_character_name(s32 n);     /* an extra character's name */
s32 strlen(const char *s);

#ifdef NON_MATCHING   /* not matching */
/* Draws the character screen (or the item list, sel 6). */
void func_00546500(TitleWork *w, SelectWork *s) {
    char buf[0x40];
    UiElem *e;
    s16 *pos;
    s32 many;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 x;
    s32 y;
    s32 size;

    if (s->sel == 6) {
        s->elems[189].visible = 1;
        s->elems[189].bh = s->unk831C[s->file[s->cur]];
        e = &s->elems[189];
        if (s->elems[189].bh != 0) {
            e->by = s->unk8362[s->file[s->cur]] * s->scroll + 0x9A;
            func_00548A00(s, e, 1);
        }
        s->elems[189].visible = 0;
        e = &s->elems[184];
        for (i = 56; i < 93; i++, e++) {
            if (i < 0x54 || i >= 0x5C) {
                func_00548A00(s, e, 1);
            }
        }
        e = &s->elems[212];
        for (i = 0; i < 8; i++, e++) {
            e->color = s->unk8438[s->cur][i] != 0 ? -1 : 0xFF404040;
            func_00548A00(s, e, 1);
        }
        set_active_font_draw_order_word78(-2);
        set_active_font_palette_index_word(0);
        set_active_font_packed_rgba(0x80808080);
        if (s->itemCount[s->cur] == 0) {
            set_font_line_and_advance_size(0x14);
            set_active_font_cursor_xy(0x90, 0xEA);
            draw_text_at_cursor((u8 *)D_00560720);
        } else {
            set_font_line_and_advance_size(0x14);
            for (i = s->scroll, y = 0x90; i < s->itemCount[s->cur] && i - s->scroll < 12; i++, y += 0x14) {
                set_active_font_cursor_xy(0x90, y);
                draw_text_at_cursor((u8 *)decode_event_list_text(s->cur, s->items[s->cur][i]));
            }
            set_active_font_cursor_xy(0x1F4, 0x6E);
            sprintf(buf, D_00560740, s->unk83AC[s->cur]);
            draw_text_at_cursor((u8 *)buf);
        }
        return;
    }
    many = 0;
    for (i = 0; i < 9; i++) {
        if (s->costumes[i] >= 2) {
            many = 1;
            break;
        }
    }
    pos = many == 0 ? D_00559520 : D_0055952A;
    e = &s->elems[153];
    for (i = 0; i < 5; i++, e++, pos++) {
        if (*pos == 0) {
            e->visible = 0;
        } else {
            e->bx = *pos;
        }
    }
    if (s->unk24 != 1 && s->sel >= 3) {
        e = &s->elems[146];
        if (w->unkC != 8) {
            e->page = D_00558B28;
            e->page += w->unkC;
            e->visible = 1;
        } else {
            e->visible = 0;
        }
        func_00548A00(s, e, 1);
        func_00548A00(s, &s->elems[147], 1);
        func_00548A00(s, &s->elems[148], 1);
        func_00548A00(s, &s->elems[149], 1);
        func_00548A00(s, &s->elems[150], 1);
        return;
    }
    n = 8;
    if (s->extraCount != 0) {
        n = 9;
    }
    e = &s->elems[146];
    if (w->unkC != 8) {
        e->page = D_00558B28;
        e->page += w->unkC;
        e->visible = 1;
    } else {
        e->visible = 0;
    }
    for (i = 0; i < n; i++) {
        s->elems[128 + i].visible = 0;
    }
    e = &s->elems[137];
    for (i = 0; i < n; i++, e++) {
        k = i - 2;
        if (s->sel != 2) {
            if (k < 0) {
                k += n;
            }
            if (k == w->unkC) {
                e->color = -1;
                s->elems[128 + w->unkC].visible = 1;
                continue;
            }
        }
        e->color = 0xFF808080;
    }
    func_00548A00(s, &s->elems[128], 0x36);
    set_active_font_draw_order_word78(-2);
    set_active_font_palette_index_word(0);
    for (i = 0; i < 5; i++) {
        x = D_005583F0[i][0];
        y = D_005583F0[i][1];
        size = D_005583F0[i][2];
        set_font_line_and_advance_size(size);
        if (w->unkC == 8) {
            if (i != 0) {
                set_active_font_packed_rgba(0x80000000);
                set_active_font_cursor_xy(x + 2, y + 2);
                draw_text_at_cursor((u8 *)D_00558330[i + w->unkC * 5]);
                set_active_font_packed_rgba(0x80808080);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor((u8 *)D_00558330[i + w->unkC * 5]);
            } else {
                set_active_font_packed_rgba(0x80000000);
                set_active_font_cursor_xy(x + 2, y + 2);
                draw_text_at_cursor((u8 *)get_alternate_character_name(s->extras[w->unkD[0]]));
                set_active_font_packed_rgba(0x80808080);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor((u8 *)get_alternate_character_name(s->extras[w->unkD[0]]));
            }
        } else {
            set_active_font_packed_rgba(0x80000000);
            set_active_font_cursor_xy(x + 2, y + 2);
            draw_text_at_cursor((u8 *)D_00558330[i + w->unkC * 5]);
            set_active_font_packed_rgba(0x80808080);
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor((u8 *)D_00558330[i + w->unkC * 5]);
        }
    }
    s->elems[221].visible = 1;
    s->elems[224].visible = 1;
    func_00548A00(s, &s->elems[221], 1);
    s->elems[224].v0 = s->blink;
    func_00548A00(s, &s->elems[224], 1);
    s->elems[222].visible = 1;
    func_00548A00(s, &s->elems[222], 1);
    flSetRenderState(0x6C, 0);
    if (s->sel != 2) {
        if (w->unkC == 8) {
            if (s->extraCount != 0) {
                if (s->extraCount >= 2) {
                    func_00548A00(s, &s->elems[182], 2);
                }
                y = D_0023A438[1];
                strcpy(buf, get_alternate_character_name(s->extras[w->unkD[0]]));
                x = (0x48 - (s32)strlen(buf) * 9) / 2;
                set_active_font_cursor_xy(x + 0xB0, y);
                set_font_line_and_advance_size(0x12);
                draw_text_at_cursor((u8 *)buf);
            }
        } else if (s->costumes[w->unkC] >= 2) {
            func_00548A00(s, &s->elems[182], 2);
            set_active_font_cursor_xy(D_0023A438[0], D_0023A438[1]);
            set_font_line_and_advance_size(0x12);
            k = 0;
            for (j = 0; j < 3; j++) {
                if (s->costume[w->unkC][j] != 0) {
                    if (k == w->unkD[0]) {
                        break;
                    }
                    k++;
                }
            }
            draw_text_at_cursor((u8 *)D_00558318[j]);
        }
    }
}
#endif

/* --- select step 10: the difficulty --- */

extern char *D_005595F0[];      /* debug menu texts */
extern char D_00560810[], D_00560828[], D_00560830[], D_00560848[], D_00560850[], D_00560860[],
    D_00560868[], D_00560870[], D_00560880[], D_00560890[], D_00560898[], D_005608A0[], D_005608D0[],
    D_005608E0[];
void func_00544350(SelectWork *s);
void func_00546D40(TitleWork *w, SelectWork *s);
void func_00547290(TitleWork *w);

#ifdef NON_MATCHING   /* not matching */
void func_00547340(TitleWork *w, SelectWork *s) {
    char buf[0x40];
    s32 y;
    s32 x;
    s32 i;
    s32 n;
    s16 v;
    u8 *opt = D_002F88B0;

    if (disabled_feature_query_zero(0x52) != 0) {
        /* debug: set the players up by hand */
        y = 0x20;
        set_active_font_draw_order_word78(-2);
        set_active_font_palette_index_word(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_line_and_advance_size(0x14);
        set_active_font_cursor_xy(0x20, 0x20);
        draw_text_at_cursor((u8 *)D_00560810);
        switch (s->sel) {
        case 0:
            opt[5] = 0;
            w->unkC = 0;
            w->unkD[0] = 0;
            s->sel++;
            break;
        case 1:
            set_active_font_cursor_xy(0x40, 0x60);
            set_active_font_packed_rgba(0x80008000);
            draw_text_at_cursor((u8 *)D_00560828);
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)D_00560830);
            set_active_font_cursor_xy(0x40, 0x74);
            set_active_font_packed_rgba(0x80808000);
            draw_text_at_cursor((u8 *)D_00560848);
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)D_00560850);
            if (s->pressed & 0x200) {
                opt[5] = 2;
                s->sel++;
                break;
            }
            if (s->pressed & 0x10) {
                s->sel = 3;
                break;
            }
            break;
        case 2:
            if (s->pressed & 0x10) {
                func_00544310(s);
                break;
            }
            if (w->pressed & 0xC) {
                w->unkD[0] ^= 1;
            }
            if (w->pressed & 0x400) {
                w->unkC = (w->unkC + 1) & 3;
            }
            if (w->pressed & 0x800) {
                w->unkC = (w->unkC - 1) & 3;
            }
            switch (w->unkC) {
            case 0:
                if (s->nav & 1) {
                    opt[0x18 + w->unkD[0]] = (opt[0x18 + w->unkD[0]] + 1) & 7;
                }
                if (s->nav & 2) {
                    opt[0x18 + w->unkD[0]] = (opt[0x18 + w->unkD[0]] - 1) & 7;
                }
                break;
            case 1:
                n = (opt[0x18 + w->unkD[0]] >= 5) ? 3 : 2;
                if (s->nav & 2) {
                    if (opt[0x1A + w->unkD[0]] != 0) {
                        opt[0x1A + w->unkD[0]]--;
                    } else {
                        opt[0x1A + w->unkD[0]] = n - 1;
                    }
                }
                if (s->nav & 1) {
                    opt[0x1A + w->unkD[0]]++;
                    if (opt[0x1A + w->unkD[0]] == n) {
                        opt[0x1A + w->unkD[0]] = 0;
                    }
                }
                break;
            case 2:
                func_00547290(w);
                break;
            case 3:
                if (s->pressed & 0x20) {
                    s->sel++;
                    break;
                }
                break;
            }
            for (i = 0; i < 2; i++) {
                x = i * 0x78 + 0x40;
                set_active_font_packed_rgba(0x80008080);
                set_active_font_cursor_xy(x, 0x40);
                draw_text_at_cursor((u8 *)D_005595F0[i]);
                set_active_font_cursor_xy(x, 0x54);
                set_active_font_packed_rgba((w->unkC == 0 && w->unkD[0] == i) ? 0x80000080 : 0x80808080);
                draw_text_at_cursor((u8 *)D_005595F0[opt[0x18 + i] + 2]);
                set_active_font_cursor_xy(x, 0x68);
                set_active_font_packed_rgba((w->unkC == 1 && w->unkD[0] == i) ? 0x80000080 : 0x80808080);
                sprintf(buf, D_00560860, opt[0x1A + i]);
                draw_text_at_cursor((u8 *)buf);
                y = 0x7C;
                set_active_font_cursor_xy(x, 0x7C);
                set_active_font_packed_rgba((w->unkC == 2 && w->unkD[0] == i) ? 0x80000080 : 0x80808080);
                v = ((s16 *)(opt + 0x1C))[i];
                if (v == 0) {
                    strcpy(buf, D_00560868);
                } else {
                    sprintf(buf, D_00560860, v - 1);
                }
                draw_text_at_cursor((u8 *)buf);
                if (i == 0) {
                    y = 0x90;
                    set_active_font_cursor_xy(x, 0x90);
                    set_active_font_packed_rgba(w->unkC == 3 ? 0x80000080 : 0x80808080);
                    draw_text_at_cursor((u8 *)D_00560870);
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor((u8 *)D_00560880);
                    set_active_font_packed_rgba(0x80000080);
                    draw_text_at_cursor((u8 *)D_00560890);
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor((u8 *)D_00560898);
                }
            }
            set_font_line_and_advance_size(0x10);
            set_active_font_cursor_xy(0x40, y + 0x50);
            set_active_font_packed_rgba(0x80808000);
            draw_text_at_cursor((u8 *)D_005608A0);
            draw_text_at_cursor((u8 *)D_005608D0);
            set_font_line_and_advance_size(0x14);
            set_active_font_cursor_xy(0x28, w->unkC * 0x14 + 0x54);
            set_active_font_packed_rgba(0x80008000);
            draw_text_at_cursor((u8 *)D_005608E0);
            break;
        case 3:
            func_00544350(s);
            break;
        }
        return;
    }
    switch (s->sel) {
    case 0:
        s->unk24 = 0;
        for (i = 0; i < 8; i++) {
            s->elems[256 + i].visible = 1;
        }
        for (i = 0; i < 5; i++) {
            s->anim[i] = 0;
            s->open[i] = 0;
        }
        if (s->back != 0) {
            if (!(D_00301D7F[0] & 4)) {
                s->back = 1;
                func_00544310(s);
                func_00546D40(w, s);
                break;
            }
            s->back = 0;
            if (opt[5] != 0) {
                w->unkD[1] = 0;
            } else {
                w->unkD[1] = 1;
            }
        } else {
            w->unkD[1] = 0;
        }
        if (!(D_00301D7F[0] & 4)) {
            opt[5] = 2;
            func_00544350(s);
        } else {
            s->anim[0] = 1;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 1:
        if (--s->timer2 == 0) {
            s->anim[3] = 1;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 2:
        if (--s->timer2 == 0) {
            s->anim[1] = 1;
            s->anim[2] = 1;
            s->anim[4] = 1;
            s->sel++;
        }
        break;
    case 3:
        if ((s->nav & 1) && w->unkD[1] != 0) {
            w->unkD[1]--;
            request_bank_twelve_sound_by_event(2);
        } else if ((s->nav & 2) && w->unkD[1] == 0) {
            w->unkD[1]++;
            request_bank_twelve_sound_by_event(2);
        } else if (s->pressed & 0x20) {
            request_bank_twelve_sound_by_event(4);
            s->anim[4] = 2;
            s->anim[1] = 2;
            s->anim[2] = 2;
            s->timer2 = 3;
            s->sel++;
        } else if (s->pressed & 0x10) {
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            s->anim[4] = 2;
            s->anim[1] = 2;
            s->anim[2] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 4:
        if (--s->timer2 == 0) {
            s->anim[3] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 5:
        if (--s->timer2 == 0) {
            s->anim[0] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 6:
        if (--s->timer2 == 0) {
            if (s->unk24 != 0) {
                s->back = 1;
                func_00544310(s);
            } else {
                if (w->unkD[1] == 0) {
                    opt[5] = 2;
                } else {
                    opt[5] = 0;
                }
                func_00544350(s);
            }
        }
        break;
    }
    func_00546D40(w, s);
}
#endif


/* Puts the title menu in state 11 with no selection. */
void func_00544350(SelectWork *s) {
    s->state = 11;
    s->sel = 0;
    s->sub = 0;
}

/* --- select step 11: the scenario --- */

extern char *D_00559630[];      /* debug: scenario names */
extern char D_00560930[], D_00560940[], D_00560950[], D_00560970[];
void func_00547CF0(TitleWork *w, SelectWork *s);

/* Leaves the select screen with the choices made. */
#define SELECT_ANIM_OUT(s, w, a, next)  \
    do {                                \
        (s)->anim[a] = 2;               \
        (s)->anim[2] = 2;               \
        (s)->anim[1] = 2;               \
        (s)->timer2 = 3;                \
        (s)->sel = (next);              \
    } while (0)

/* One tick of the title menu's option step: a four-way choice screen when the feature is on, otherwise the items' step-by-step set-up. */
/* match: optimization level 4; func_00544330 and func_005442F0 are static so the compiler knows which registers they clobber */
#pragma optimization_level 4
void func_005482F0(TitleWork *w, SelectWork *s) {
    u8 *opt = D_002F88B0;
    UiElem *e;
    s32 i;

    if (disabled_feature_query_zero(0x52) != 0) {
        set_active_font_draw_order_word78(-2);
        set_active_font_palette_index_word(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_line_and_advance_size(0x14);
        set_active_font_cursor_xy(0x20, 0x20);
        draw_text_at_cursor((u8 *)D_00560930);
        switch (s->sel) {
        case 0:
            w->unkC = opt[2];
            s->sel++;
            break;
        case 1:
            if (!(w->pressed & 2)) {
                if (w->pressed & 8) {
                    w->unkC = (w->unkC + 1) & 3;
                }
                if (w->pressed & 4) {
                    w->unkC = (w->unkC - 1) & 3;
                }
            }
            if (w->pressed & 0x10) {
                func_00544330(s);
                return;
            }
            if (w->pressed & 0x20) {
                s->sel = 3;
            }
            break;
        case 2:
            break;
        case 3:
            opt[2] = w->unkC;
            func_001B9140(3);
            func_00542F70(w);
            w->unk70 = 1;
            return;
        }
        set_active_font_cursor_xy(0x48, 0x5C);
        if (s->sel == 1) {
            set_active_font_packed_rgba(0x80000080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        draw_text_at_cursor((u8 *)D_00560940);
        set_active_font_packed_rgba(0x80008080);
        draw_text_at_cursor((u8 *)D_00559630[w->unkC]);
        set_font_line_and_advance_size(0x10);
        set_active_font_cursor_xy(0x40, 0xAC);
        set_active_font_packed_rgba(0x80808000);
        draw_text_at_cursor((u8 *)D_00560950);
        draw_text_at_cursor((u8 *)D_00560970);
        return;
    }
    switch (s->sel) {
    case 0:
        s->unk24 = 0;
        w->unkD[1] = 1;
        w->unkD[2] = 2;
        if ((*(u8 *)0x301D83) & 4) {
            w->unkD[2]++;
        }
        if ((*(u8 *)0x301D83) & 8) {
            w->unkD[2]++;
        }
        for (e = &s->elems[256], i = 0; i < 8; i++, e++) {
            e->visible = 1;
        }
        for (i = 0; i < 8; i++) {
            s->anim[i] = 0;
            s->open[i] = 0;
        }
        s->anim[0] = 1;
        s->timer2 = 3;
        s->sel++;
        break;
    case 1:
        if (--s->timer2 == 0) {
            s->anim[3] = 1;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 2:
        if (--s->timer2 == 0) {
            s->anim[4] = 1;
            s->anim[1] = 1;
            s->anim[2] = 1;
            s->timer2 = 3;
            s->sel++;
            if (w->unkD[2] < 3) {
                s->sel = 5;
            }
        }
        break;
    case 3:
        if (--s->timer2 == 0) {
            s->anim[5] = 1;
            s->timer2 = 3;
            s->sel++;
            if (w->unkD[2] < 4) {
                s->sel = 5;
            }
        }
        break;
    case 4:
        if (--s->timer2 == 0) {
            s->anim[6] = 1;
            s->sel++;
        }
        break;
    case 5:
        if ((s->nav & 1) && w->unkD[1] != 0) {
            w->unkD[1]--;
            request_bank_twelve_sound_by_event(2);
        } else if ((s->nav & 2) && w->unkD[1] != w->unkD[2] - 1) {
            w->unkD[1]++;
            request_bank_twelve_sound_by_event(2);
        } else if (s->pressed & 0x20) {
            request_bank_twelve_sound_by_event(4);
            configure_stream_channel_level_ramp(0, 0, 0x1C);
            switch (w->unkD[2]) {
            case 2:
                SELECT_ANIM_OUT(s, w, 4, 8);
                break;
            case 3:
                SELECT_ANIM_OUT(s, w, 5, 7);
                break;
            default:
                SELECT_ANIM_OUT(s, w, 6, s->sel + 1);
                break;
            }
        } else if (s->pressed & 0x10) {
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            switch (w->unkD[2]) {
            case 2:
                SELECT_ANIM_OUT(s, w, 4, 8);
                break;
            case 3:
                SELECT_ANIM_OUT(s, w, 5, 7);
                break;
            default:
                SELECT_ANIM_OUT(s, w, 6, s->sel + 1);
                break;
            }
        }
        break;
    case 6:
        if (--s->timer2 == 0) {
            s->anim[5] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 7:
        if (--s->timer2 == 0) {
            s->anim[4] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 8:
        if (--s->timer2 == 0) {
            s->anim[3] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 9:
        if (--s->timer2 == 0) {
            s->anim[0] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 10:
        if (--s->timer2 == 0) {
            if (s->unk24 != 0) {
                s->back = 1;
                func_00544330(s);
            } else {
                D_002F88B0[2] = w->unkD[1];
                s->timer2 = 0x14;
                func_001BA7A0(7);
                s->sel++;
            }
        }
        break;
    case 11:
        if (--s->timer2 == 0) {
            func_00349E20();
            s->timer2 = 5;
            s->sel++;
        }
        break;
    case 12:
        if (--s->timer2 == 0) {
            func_001B9140(3);
            cancel_profile_fade_clear_fullscreen();
            func_00542F70(w);
            w->unk70 = 1;
            return;
        }
        break;
    }
    func_00547CF0(w, s);
}
#pragma optimization_level reset

extern f32 D_00239CBC;          /* 0.2: how fast the pictures come in */
extern char *D_0023A440[2];     /* the difficulty names */
extern char *D_00559620[];      /* the scenario names */

/* Moves n of the pictures in or out. */
static inline void SelectOpen(SelectWork *s, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        if (s->anim[i] == 1 && s->open[i] < 1.0f) {
            s->open[i] += D_00239CBC;
            if (!(s->open[i] < 1.0f)) {
                s->open[i] = 1.0f;
            }
        }
        if (s->anim[i] == 2) {
            f32 *o = &s->open[i];
            f32 v = *o;
            if (!(v <= 0.0f)) {
                *o = v - D_00239CBC;
                if (*o <= 0.0f) {
                    *o = 0.0f;
                }
            }
        }
    }
}

#ifdef NON_MATCHING   /* same 340 words as the original; only register pairs differ (i against the pointer to tmp, f2 against f3); built with optimization level 4, size */
/* Draws the difficulty screen. */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on
void func_00546D40(TitleWork *w, SelectWork *s) {
    UiElem tmp;
    UiElem *e;
    s32 i;
    s32 x;
    s32 len;

    SelectOpen(s, 5);
    s->blink2--;
    if (s->blink2 < 0) {
        s->blink2 += 0x20;
    }
    e = &s->elems[256];
    for (i = 0; i < 5; i++, e++) {
        if ((*(s16 *)(D_002F88B0 + 0x10) == 0 || i != 0) && e->visible != 0) {
            if (i == 0) {
                tmp = *e;
                tmp.page += D_002F88B0[8];
                func_00548A00(s, &tmp, 1);
            } else {
                func_00548A00(s, e, 1);
            }
        }
    }
    for (; i < 8; i++, e++) {
        if (e->visible != 0) {
            tmp = *e;
            if (i - 5 == 1 || i - 5 == 2) {
                tmp.color = ((u32)(255.0f * s->open[i - 5]) << 24) | 0xFFFFFF;
            } else {
                tmp.bw = (f32)tmp.bw * s->open[i - 5];
            }
            func_00548A00(s, &tmp, 1);
        }
    }
    if (s->sel == 3) {
        tmp = s->elems[264];
        tmp.visible = 1;
        if (w->unkD[1] == 0) {
            tmp.by = s->elems[266].by + 4;
        } else {
            tmp.by = s->elems[268].by + 4;
        }
        tmp.color = 0xFF804000;
        tmp.b = 1;
        tmp.u0 = s->blink2;
        func_00548A00(s, &tmp, 1);
    }
    tmp = s->elems[266];
    tmp.visible = 1;
    tmp.bw = (f32)tmp.bw * s->open[3];
    func_00548A00(s, &tmp, 1);
    tmp = s->elems[268];
    tmp.visible = 1;
    tmp.bw = (f32)tmp.bw * s->open[4];
    func_00548A00(s, &tmp, 1);
    if (s->sel == 3) {
        tmp = s->elems[265];
        tmp.visible = 1;
        if (w->unkD[1] == 0) {
            tmp.by = s->elems[266].by;
        } else {
            tmp.by = s->elems[268].by;
        }
        func_00548A00(s, &tmp, 1);
    }
    if (s->sel == 3) {
        set_active_font_draw_order_word78(-2);
        set_active_font_palette_index_word(0);
        set_font_line_and_advance_size(0x18);
        set_active_font_packed_rgba(0x80808080);
        len = strlen(D_0023A440[0]);
        x = (0x100 - len * 12) / 2;
        set_active_font_cursor_xy(x + 0x38, 0xB6);
        draw_text_at_cursor((u8 *)D_0023A440[0]);
        len = strlen(D_0023A440[1]);
        x = (0x100 - len * 12) / 2;
        set_active_font_cursor_xy(x + 0x38, 0xE6);
        draw_text_at_cursor((u8 *)D_0023A440[1]);
    }
}
#endif

#ifdef NON_MATCHING   /* not matching */
/* Draws the scenario screen. */
void func_00547CF0(TitleWork *w, SelectWork *s) {
    UiElem tmp;
    UiElem *e;
    s32 i;
    s32 x;
    s32 y;

    SelectOpen(s, 8);
    if (--s->blink2 < 0) {
        s->blink2 += 0x20;
    }
    e = &s->elems[256];
    for (i = 0; i < 5; i++, e++) {
        if ((*(s16 *)(D_002F88B0 + 0x10) == 0 || i != 0) && e->visible != 0) {
            if (i == 0) {
                tmp = *e;
                tmp.page += D_002F88B0[8];
                func_00548A00(s, &tmp, 1);
            } else {
                func_00548A00(s, e, 1);
            }
        }
    }
    e = &s->elems[270];
    for (i = 0; i < 3; i++, e++) {
        tmp = *e;
        tmp.visible = 1;
        if (i == 1 || i == 2) {
            tmp.color = ((u32)(255.0f * s->open[i]) << 24) | 0xFFFFFF;
        } else {
            tmp.bw = (f32)tmp.bw * s->open[i];
        }
        func_00548A00(s, &tmp, 1);
    }
    if (s->sel == 5) {
        tmp = s->elems[264];
        tmp.visible = 1;
        tmp.by = s->elems[275 + w->unkD[1] * 2].by + 4;
        tmp.color = 0xFF804000;
        tmp.b = 1;
        tmp.u0 = s->blink2;
        func_00548A00(s, &tmp, 1);
    }
    for (i = 0; i < 4; i++) {
        tmp = s->elems[275 + i * 2];
        tmp.visible = 1;
        tmp.bw = (f32)tmp.bw * s->open[3 + i];
        func_00548A00(s, &tmp, 1);
    }
    if (s->sel == 5) {
        tmp = s->elems[265];
        tmp.visible = 1;
        tmp.by = s->elems[275 + w->unkD[1] * 2].by;
        func_00548A00(s, &tmp, 1);
    }
    if (s->sel == 5) {
        set_active_font_draw_order_word78(-2);
        set_active_font_palette_index_word(0);
        set_font_line_and_advance_size(0x18);
        set_active_font_packed_rgba(0x80808080);
        for (i = 0, y = 0xB0; i < w->unkD[2]; i++, y += 0x30) {
            x = (0x100 - (s32)strlen(D_00559620[i]) * 12) / 2;
            set_active_font_cursor_xy(x + 0x38, y + 6);
            draw_text_at_cursor((u8 *)D_00559620[i]);
        }
    }
}
#endif


extern s16 D_0023BB98;
extern u8 D_003065C2[];         /* (Options) */
void replace_slot4_5FE360_select_secondary(void);       /* start the game (single player) */
void replace_slot4_5BA010_request_modes(void);       /* start the game (network) */

/* The title is done: free its textures and start what was chosen. */
void func_00540B10(TitleWork *w) {
    switch (w->unk64) {
    case 0:
        D_002F88D1[0] = w->unk68;
        release_common_ui_keys_1_to_6();
        clr_eft_work();
        D_0023BB98 = 0;
        D_003065C2[0] = 0;
        replace_slot4_5FE360_select_secondary();
        break;
    case 1:
        release_common_ui_keys_1_to_6();
        clr_eft_work();
        D_003065C2[0] = 1;
        D_0023BB98 = 0;
        replace_slot4_5BA010_request_modes();
        break;
    default:
        func_005403B0(w);
        break;
    }
}

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[2];
    s16 unk6;
    s16 unk8;
    s16 unkA;
#ifdef VERSION_F2
    u8 f2_unkC[8];      /* File 2: the saved options are at 0x14 */
#endif
    u8 sound;           /* 0x0C: the options the demo saved (func_00549A50 puts them back) */
    u8 bgmVol;          /* 0x0D */
    u8 seVol;           /* 0x0E */
    u8 unk2C;           /* 0x0F: Options.unk2C */
    u8 vibration;       /* 0x10 */
    u8 brightness;      /* 0x11 */
    s8 adjustX;         /* 0x12 */
    s8 adjustY;         /* 0x13 */
    u8 unk14[4];
    s32 tex2;           /* 0x18: copies of the title's textures 2 and 3 */
    s32 tex3;           /* 0x1C */
    s32 unk20;          /* 0x20: the sliding puzzle's picture */
#ifdef VERSION_F2
    s32 f2_pics[3];     /* File 2: unk20 and these hold the task's textures 5 to 8 */
    u8 unk24[0x58 - 0x30];
#else
    u8 unk24[0x58 - 0x24];
#endif
    s32 state;          /* 0x58: the puzzle's step (func_0054D4A0) */
    s32 wait;           /* 0x5C */
    s32 frame;          /* 0x60: the corner's frame shows */
    s32 picture;        /* 0x64: which of the nine */
    s32 five;           /* 0x68: a 5 by 5 grid of 32 pixel tiles (else 4 by 4 of 40) */
    s32 n;              /* 0x6C: tiles a side */
    s32 home[5][5];     /* 0x70: the solved grid */
    s32 grid[5][5];     /* 0xD4: per cell, its tile (-1: the hole) */
    s16 u;              /* 0x138: the picture's corner in the texture */
    s16 v;              /* 0x13A */
    u8 unk13C[0x188 - 0x13C];
#ifdef VERSION_F2
    u8 f2_unk188[0x198 - 0x190];    /* File 2's offsets from here */
    s32 hits0;                      /* 0x198: get_hits_per_100_shots(0), here func_350660 */
    s32 hits1;                      /* 0x19C: the same for 1 */
    s32 perShot0;                   /* 0x1A0: get_count_per_shot(0), here func_350B80 */
    s32 perShot1;                   /* 0x1A4: the same for 1 */
    u8 f2_unk1A8[0x624 - 0x1A8];
#endif
} DemoWork;             /* 0x188; File 2: 0x624 */
extern DemoWork *D_0023BE40;

void *memcpy(void *dst, const void *src, u32 n);
void apply_saved_options(void);
extern u8 D_00306390[];

/* Copies the demo work's 16 bytes at 0xC (File 2: 0x14) to D_00306390, then apply_saved_options. */
void func_0054A0C0(void) {
#ifdef VERSION_F2
    memcpy(D_00306390, (u8 *)D_0023BE40 + 0x14, 0x10);
#else
    memcpy(D_00306390, (u8 *)D_0023BE40 + 0xC, 0x10);
#endif
    apply_saved_options();
}

void func_0054D800(TitleWork *w);
void release_assets_by_key_range(s32 id, s32 n);
void flCompact(void);
void stop_stream_channel(s32 n);
void stop_stream_channel_after_backend_noop(s32 n);
void func_00349D00(void);
void func_0034A480(s32 a);
s32 lookup_sound_archive_name(const char *name);
void ADXT_EntryAfs(void *adxt, s32 patid, s32 fid);
void restart_stream_backend(s32 n);
void pause_ADXT_channel(s32 n);
extern s32 D_0023BE38;          /* the demo's music: 0 none, 1 started here, 2 ... */
extern void *D_0029B0B8[3];     /* ADXT handles */
extern char D_00560A58[];       /* "E3-Bio_Mix.adx" */
extern char D_00560A70[];       /* "demo/s414000a.adx" */

/* Sets a title screen flag. */
void func_005423B0(TitleWork *w) {
    w->unk70 = 1;
}

/* Runs the title screen's next step for its work area. */
void func_00542550(TitleWork *w) {
    func_0054D800(w);
}

/* Releases the assets under keys 0x2600 and up (0x44 of them) and compacts memory. */
void func_00542460(void) {
    release_assets_by_key_range(0x2600, 0x44);
    flCompact();
}

/* Stops the demo's music (by how it was started) and the movie. */
void func_00549640(void) {
    if (D_0023BE38 == 2) {
        stop_stream_channel(1);
    } else if (D_0023BE38 != 0) {
        D_0023BE38 = 0;
        stop_stream_channel_after_backend_noop(1);
    }
    func_00349E20();
}

/* Moves a list's cursor by `step` for the pad bits 1 (back) and 2 (on), staying within 0..n-1; plays sound 2
   when it moved. The new cursor. */
s32 func_0054A610(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if ((pad & 1) && cur - step >= 0) {
        cur -= step;
    }
    if ((pad & 2) && cur + step < n) {
        cur += step;
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}

/* The same for the pad bits 4 and 8, wrapping around at the ends. */
s32 func_0054A680(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if (pad & 4) {
        cur -= step;
        if (cur < 0) {
            cur += n;
        }
    }
    if (pad & 8) {
        cur += step;
        if (cur >= n) {
            cur -= n;
        }
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}

/* Starts the music file "E3-Bio_Mix.adx" on the second ADX player; -1 when the file isn't there. */
s32 func_00549130(void) {
    s32 id;

    D_00306590.unk3C = 1;
    func_00349D00();
    id = lookup_sound_archive_name(D_00560A58);
    if (id == -1) {
        return -1;
    }
    ADXT_EntryAfs(D_0029B0B8[1], 3, id);
    restart_stream_backend(1);
    pause_ADXT_channel(1);
    D_0023BE38 = 1;
    return 0;
}

/* The same for "demo/s414000a.adx", after func_0034A480(1). */
s32 func_005491A0(void) {
    s32 id;

    D_00306590.unk3C = 1;
    func_0034A480(1);
    id = lookup_sound_archive_name(D_00560A70);
    if (id == -1) {
        return -1;
    }
    ADXT_EntryAfs(D_0029B0B8[1], 3, id);
    restart_stream_backend(1);
    pause_ADXT_channel(1);
    D_0023BE38 = 1;
    return 0;
}

/* The demo's cut scenes: a room, the movie's two numbers, and the voices and music queued after it
   (three bytes each, -1 ends the list). */
typedef struct {
    u8 unk0[4];
    s32 room;               /* 0x04 */
    s16 movie;              /* 0x08 */
    s16 scene;              /* 0x0A */
    s8 *voices;             /* 0x0C: id, two numbers; id 0x63 is func_00349AF0 */
    s8 *tracks;             /* 0x10 */
} DemoCut;                  /* 0x14 */

extern DemoCut D_0055AAC0[];
extern s32 D_0023BE3C;          /* which part of the demo's music is playing */
extern u8 D_003065CC[];
extern char D_00560A88[];       /* a voice's file name format */
extern char D_00560AA0[];       /* a music file's */
extern char D_00560AB8[];       /* its extension */
typedef struct MwPly MwPly;
extern struct {
    MwPly *ply;
} *D_0023BC70;                  /* the movie player (src/engine/movies/movie.c's Movie) */
void format_movie_archive_desc(void);
void format_scenario_env_archive_desc(u16 room);
s32 func_0034AE10(s32 a, s32 b);
extern u16 D_003065AA[];        /* the scenario */
void mwPlyEntryAfs(MwPly *ply, s32 ptid, s32 fid);
void mwPlyStartSeamless(MwPly *ply);
void mwPlyReleaseSeamless(MwPly *ply);
void func_00349AF0(void);
s32 func_003418C0(const char *name);

/* Starts the demo's cut scene n (0 and 0x46: the title's music files): its room, movie, and the voices and
   music queued after it. -1 when there is none or a file is missing. */
s32 func_00549210(s32 n) {
    char buf[0x80];
    DemoCut *c;
    s32 count;
    s32 room;
    s8 *s;
    s32 id;
    s32 a;
    s32 b;
    char *p;
    s32 movie;
    s32 scene;

    D_0023BE3C = 0;
    if (n == 0) {
        return func_00549130();
    }
    if (n == 0x46) {
        return func_005491A0();
    }
    if (n < 0 || n > 0x46) {
        return -1;
    }
    c = D_0055AAC0;
    c += n;
    movie = c->movie;
    scene = c->scene;
    if (movie == 0 || scene == 0) {
        return -1;
    }
    room = c->room;
    D_003065AA[0] = room;
    format_movie_archive_desc();
    format_scenario_env_archive_desc(D_003065AA[0]);
    D_003065CC[0] = 1;
    if (func_0034AE10(movie, scene) == -1) {
        return -1;
    }
    count = 0;
    for (s = c->voices; (id = s[0]) != -1;) {
        a = s[1];
        b = s[2];
        s += 3;
        if (id == 0x63) {
            func_00349AF0();
            count++;
        } else {
            sprintf(buf, D_00560A88, id, a, b);
            id = func_003418C0(buf);
            if (id != -1) {
                mwPlyEntryAfs(D_0023BC70->ply, 2, id);
                count++;
            }
        }
    }
    if (count == 0) {
        func_00349E20();
        return -1;
    }
    D_0023BE38 = 0;
    count = 0;
    for (s = c->tracks; (id = s[0]) != -1;) {
        a = s[1];
        b = s[2];
        s += 3;
        sprintf(buf, D_00560AA0, room, id, a);
        p = &buf[strlen(buf)];
        p[0] = b + 'a';
        p[1] = 0;
        strcat(buf, D_00560AB8);
        id = lookup_sound_archive_name(buf);
        if (id >= 0) {
            ADXT_EntryAfs(D_0029B0B8[1], 3, id);
            count++;
        }
    }
    if (count != 0) {
        restart_stream_backend(1);
        pause_ADXT_channel(1);
        D_0023BE38 = 1;
    }
    mwPlyStartSeamless(D_0023BC70->ply);
    mwPlyReleaseSeamless(D_0023BC70->ply);
    return 0;
}


s32 func_0034A2F0(void);
s32 query_stream_channel_start_ready(s32 a);
void conditionally_release_stream_start_wait(s32 stream);
void restore_channel_level_and_unpause(s32 a);

/* Moves the demo's music on while func_0034A2F0 is 0: 1 once it is done with. */
s32 func_00549470(void) {
    switch (D_0023BE38) {
    case 0:
    case 1:
        if (func_0034A2F0() == 0) {
            if (D_0023BE38 != 0) {
                D_0023BE38 = 0;
                stop_stream_channel_after_backend_noop(1);
            }
            return 1;
        }
        break;
    case 2:
        switch (D_0023BE3C) {
        case 0:
        case 1:
            break;
        case 2:
            if (func_0034A2F0() == 0) {
                if (D_0023BE38 != 0) {
                    D_0023BE38 = 0;
                    stop_stream_channel(1);
                }
                return 1;
            }
            break;
        }
        break;
    }
    return 0;
}

/* The same as func_00549470 once the movie has finished (func_0034A290 is 2); for the second kind, the movie
   first starts when query_stream_channel_start_ready allows it. */
s32 func_00549550(void) {
    switch (D_0023BE38) {
    case 0:
    case 1:
        if (func_0034A290() == 2) {
            if (D_0023BE38 != 0) {
                restore_channel_level_and_unpause(1);
            }
            return 1;
        }
        break;
    case 2:
        switch (D_0023BE3C) {
        case 0:
            if (query_stream_channel_start_ready(1) == 0) {
                break;
            }
            func_0034A480(1);
            D_0023BE3C++;
        case 1:
            if (func_0034A290() == 2) {
                conditionally_release_stream_start_wait(1);
                D_0023BE3C++;
            }
            return 1;
        }
        break;
    }
    return 0;
}

extern s16 D_002F88CC[];
void func_00549690(TitleWork *w);

/* Runs func_00549690. */
void func_00542540(TitleWork *w) {
    func_00549690(w);
}

/* Changes the debug number picked by w->unkD with the repeating buttons: by 1, 10 (0x100) or 100 (0x200),
   wrapping at 1000. */
void func_00547290(TitleWork *w) {
    s32 i = w->unkD[0];
    s32 v = D_002F88CC[i];

    if (w->repeat & 1) {
        if (w->held & 0x100) {
            v += 10;
        } else if (w->held & 0x200) {
            v += 100;
        } else {
            v += 1;
        }
        if (v >= 1000) {
            v -= 1000;
        }
    }
    if (w->repeat & 2) {
        if (w->held & 0x100) {
            v -= 10;
        } else if (w->held & 0x200) {
            v -= 100;
        } else {
            v -= 1;
        }
        if (v < 0) {
            v += 1000;
        }
    }
    D_002F88CC[i] = v;
}

#ifndef VERSION_F2   /* File 2 has its own (lists_f2.c's func_0055C590) */
void func_00549A50(void);

/* Saves the options for the demo's screen, keeping them in range, then puts them back
   (func_00549A50). */
void func_005498E0(void) {
    D_0023BE40->unk2C = D_00306590.unk2C;
    D_0023BE40->vibration = D_00306590.vibration;
    D_0023BE40->sound = D_00306590.sound;
    D_0023BE40->seVol = D_00306590.seVol;
    D_0023BE40->bgmVol = D_00306590.bgmVol;
    D_0023BE40->adjustX = D_00306590.adjustX;
    D_0023BE40->adjustY = D_00306590.adjustY;
    D_0023BE40->brightness = D_00306590.brightness;
    if (D_0023BE40->unk2C > 5) {
        D_0023BE40->unk2C = 0;
    }
    D_0023BE40->vibration &= 1;
    D_0023BE40->sound &= 1;
    if (D_0023BE40->bgmVol > 7) {
        D_0023BE40->bgmVol = 7;
    }
    if (D_0023BE40->seVol > 7) {
        D_0023BE40->seVol = 7;
    }
    if (D_0023BE40->adjustX < -10 || D_0023BE40->adjustX > 10) {
        D_0023BE40->adjustX = 0;
    }
    if (D_0023BE40->adjustY < -10 || D_0023BE40->adjustY > 10) {
        D_0023BE40->adjustY = 0;
    }
    if (D_0023BE40->brightness < 0x38 || D_0023BE40->brightness > 0xA4) {
        D_0023BE40->brightness = 0x80;
    }
    func_00549A50();
}
#endif

/* Puts the options the demo saved back. */
void func_00549A50(void) {
    DemoWork *d = D_0023BE40;

    D_00306590.unk2C = d->unk2C;
    D_00306590.vibration = d->vibration;
    D_00306590.sound = d->sound;
    D_00306590.seVol = d->seVol;
    D_00306590.bgmVol = d->bgmVol;
    D_00306590.adjustX = d->adjustX;
    D_00306590.adjustY = d->adjustY;
    D_00306590.brightness = d->brightness;
}

s32 load_special_item_message_table(u32 addr);
void set_active_font_shadow_suppression_word(s32 a);
void func_00551F80(TitleWork *w, u16 pressed, u16 any);

#ifdef VERSION_F2
extern f32 D_0024B098, D_0024B09C;      /* the background's scroll */
extern f32 D_00249198, D_002491EC;      /* its speeds */
s32 load_event_list_to_addr(u32 addr);
s32 load_event_list(u32 addr);
void func_001B5030(s32 on);
s8 func_350660(s32 n);          /* get_hits_per_100_shots */
u8 func_350B80(s32 n);          /* get_count_per_shot */
void func_005627B0(void *w, u16 pressed, u16 any);
#endif

/* The demo screen's task step: sets its work up after the title's, then runs func_00551F80 (File 2: func_005627B0,
   with its background scrolling meanwhile). */
void func_0054D800(TitleWork *w) {
    u16 pressed = w->pressedStick;
    u16 any = w->any;
    u32 buf;

#ifdef VERSION_F2
    D_0024B098 += D_00249198;
    if (D_0024B098 >= 512.0f) {
        D_0024B098 -= 512.0f;
    }
    D_0024B09C += D_002491EC;
    if (D_0024B09C >= 512.0f) {
        D_0024B09C -= 512.0f;
    }
#endif
    switch (w->sub) {
    case 0:
        D_0023BE40 = (DemoWork *)((u8 *)w + sizeof(TitleWork));
        memset(D_0023BE40, 0, sizeof(DemoWork));
        buf = ((u32)w + sizeof(TitleWork) + sizeof(DemoWork) + 0x3F) & ~0x3F;
#ifdef VERSION_F2
        buf += load_event_list_to_addr(buf);
        load_event_list((buf + 0x3F) & ~0x3F);
#else
        buf += load_item_message_event_list(buf);
        load_special_item_message_table((buf + 0x3F) & ~0x3F);
#endif
        D_0023BE40->tex2 = w->tex[2];
        D_0023BE40->tex3 = w->tex[3];
#ifdef VERSION_F2
        D_0023BE40->unk20 = w->tex[5];
        D_0023BE40->f2_pics[0] = w->tex[6];
        D_0023BE40->f2_pics[1] = w->tex[7];
        D_0023BE40->f2_pics[2] = w->tex[8];
        w->sub++;
        load_font_and_start_text_list(7);
        func_001B5030(1);
        D_0023BE40->hits1 = func_350660(1);
        D_0023BE40->perShot1 = func_350B80(1);
        D_0023BE40->hits0 = func_350660(0);
        D_0023BE40->perShot0 = func_350B80(0);
#else
        w->sub++;
        set_active_font_shadow_suppression_word(1);
#endif
        break;
    case 1:
#ifdef VERSION_F2
        func_005627B0(w, pressed, any);
#else
        func_00551F80(w, pressed, any);
#endif
        break;
    }
}

/* Prints text at (x, y) a word at a time: spaces advance half a line height per character, a new line
   starts lineH lower, and <c0> to <c3> change the colour. */
void func_005525D0(const char *text, s32 x, s32 y, s32 lineH) {
    char buf[0x100];
    char *d = buf;
    const char *str = text;
    s32 left;
    s32 len;
    s32 half;
    s32 i;
    s32 n;

    buf[0] = 0;
    left = x;
    len = strlen(text);
    i = 0;
    half = lineH / 2;
    for (; i < len; i++) {
        if (*str == '\n') {
            *d = 0;
            if (strlen(buf) != 0) {
                draw_text_at_cursor((u8 *)buf);
            }
            y += lineH;
            x = left;
            set_active_font_cursor_xy(left, y);
            buf[0] = 0;
            d = buf;
            str++;
        } else if (*str == ' ') {
            *d = 0;
            n = strlen(buf);
            if (n != 0) {
                draw_text_at_cursor((u8 *)buf);
            }
            buf[0] = 0;
            d = buf;
            str++;
            x += (n + 1) * half;
            set_active_font_cursor_xy(x, y);
        } else if (*str == '<') {
            if (str[1] == 'c' && str[3] == '>') {
                *d = 0;
                if (strlen(buf) != 0) {
                    draw_text_at_cursor((u8 *)buf);
                }
                buf[0] = 0;
                d = buf;
                switch (str[2]) {
                case '0':
                    set_active_font_packed_rgba(0x80808080);
                    break;
                case '1':
                    set_active_font_packed_rgba(0x80008080);
                    break;
                case '2':
                    set_active_font_packed_rgba(0x80808000);
                    break;
                case '3':
                    set_active_font_packed_rgba(0x80604080);
                    break;
                }
                str += 4;
            } else {
                *d = *str;
                str++;
                d++;
            }
        } else {
            *d = *str;
            str++;
            d++;
        }
    }
    *d = 0;
    if (strlen(buf) != 0) {
        draw_text_at_cursor((u8 *)buf);
    }
}

#ifdef VERSION_F2
#define NOTE_Y 0x90
#else
#define NOTE_Y 0x7C
#endif
extern s32 ps2_v_counter;       /* counts vertical blanks */
extern char D_00560F68[];
extern char D_00560F70[];
extern char D_00560F80[];
s32 get_install_check_result(void);
void init_hdd_install_job(u8 *job);
s32 run_hdd_install_step(f32 *percent);
void abort_hdd_install(void);
void func_0054D4A0(TitleWork *w);
void switch_file_source_hdd_or_disc(s32 install);
void adxm_lock_counted(void);
void adxm_unlock_counted(void);
void set_session_byte_3243CD(void);
void request_bank_twelve_sound_by_event(s32 id);
char **get_hdd_install_msg_group(s32 a);
char **get_hdd_status_msg_group(s32 id);
void draw_message_line_list(char **line, s32 x, s32 y);

/* The choice's two answers, the picked one lit, with a mark between them. */
static inline void DrawChoice(DemoPages *p) {
    char **msg = get_hdd_install_msg_group(3);
    s32 i;

    for (i = 0; i < 2; i++) {
        set_active_font_packed_rgba(p->choice == i ? 0x80000080 : 0x80808080);
        draw_text_at_cursor((u8 *)msg[i]);
        if (i == 0) {
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)D_00560F68);
        }
    }
}

/* Runs the page shown for a frame: the questions, the hard disk job (main's hdd_install.c) with its
   percentage and the time left, then its result. */
/* match: page 1's answers are written out; pages 2 and 5 share DrawChoice. */
void func_0054C370(DemoPages *p, void *task) {
    char buf[0x100];
    s32 y;
    s32 r;
    s32 left;
    s32 i;
    char **msg;

    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    y = 0x70;
    switch (p->page) {
    case 0:
        r = get_install_check_result();
        switch (r) {
        case -1:
        case -2:
            p->page = 99;
            p->result = -r;
            return;
        }
        p->page++;
        p->choice = 1;
    case 1:
        if (p->pressed & 0x10) {
            request_bank_twelve_sound_by_event(3);
            if (p->choice == 1) {
                p->page = 100;
                break;
            }
            p->choice = 1;
        } else if (p->pressed & 0x20) {
            request_bank_twelve_sound_by_event(3);
            if (p->choice == 0) {
                switch (get_install_check_result()) {
                case 0:
                    p->unk1 = 0;
                    p->page++;
                    p->choice = 1;
                    break;
                case -6:
                    p->unk1 = 1;
                    p->page++;
                    p->choice = 1;
                    break;
                case -4:
                    p->page += 2;
                    break;
                }
                break;
            } else {
                p->page = 100;
                break;
            }
        } else if (p->pressed & 0xC) {
            p->choice ^= 1;
            request_bank_twelve_sound_by_event(2);
        }
        draw_message_line_list(get_hdd_install_msg_group(0), 0x48, 0x70);
        msg = get_hdd_install_msg_group(3);
        for (i = 0; i < 2; i++) {
            set_active_font_packed_rgba(p->choice == i ? 0x80000080 : 0x80808080);
            draw_text_at_cursor((u8 *)msg[i]);
            if (i == 0) {
                set_active_font_packed_rgba(0x80808080);
                draw_text_at_cursor((u8 *)D_00560F68);
            }
        }
        break;
    case 2:
        if (p->pressed & 0x10) {
            request_bank_twelve_sound_by_event(3);
            if (p->choice == 1) {
                p->page = 100;
                break;
            }
            p->choice = 1;
        } else if (p->pressed & 0x20) {
            request_bank_twelve_sound_by_event(3);
            if (p->choice == 0) {
                p->page++;
                set_session_byte_3243CD();
                break;
            } else {
                p->page = 100;
                break;
            }
        } else if (p->pressed & 0xC) {
            p->choice ^= 1;
            request_bank_twelve_sound_by_event(2);
        }
        draw_message_line_list(p->unk1 == 0 ? get_hdd_install_msg_group(1) : get_hdd_install_msg_group(8), 0x48, 0x70);
        DrawChoice(p);
        break;
    case 3:
        p->page++;
        switch_file_source_hdd_or_disc(0);
        init_hdd_install_job((u8 *)D_003065DC[0] + 0x100);
        p->percent = 0.0f;
        p->wait = 4;
        p->start = p->last = ps2_v_counter;
        p->elapsed = 0;
    draw:
        if (p->percent > 0.0f && (u32)p->elapsed > 60) {
            left = (s32)((f32)(p->elapsed * 100) / p->percent - (f32)p->elapsed);
            set_active_font_cursor_xy(0x1B0, 0xF8);
            sprintf(buf, D_00560F70, left / 3600, (left / 60) % 60);
            draw_text_at_cursor((u8 *)buf);
            set_active_font_cursor_xy(0x1B0, 0xE0);
            sprintf(buf, D_00560F80, (s32)p->percent);
            draw_text_at_cursor((u8 *)buf);
        }
        draw_message_line_list(get_hdd_install_msg_group(4), 0x48, 0x68);
        break;
    case 4:
        if (p->wait > 0) {
            p->wait--;
            goto draw;
        }
        adxm_lock_counted();
        r = run_hdd_install_step(&p->percent);
        adxm_unlock_counted();
        if (p->percent > 0.0f) {
            /* match: the counter read as volatile loads it before p->last. */
            p->elapsed += *(volatile s32 *)&ps2_v_counter - p->last;
        }
        p->last = ps2_v_counter;
        if (p->pressed & 0x10) {
            p->page++;
            p->choice = 1;
            break;
        }
        switch (r) {
        case 1:
            func_0054D4A0((TitleWork *)task);
            goto draw;
        case 0:
            request_bank_twelve_sound_by_event(5);
            p->page = 10;
            p->result = 0;
            switch_file_source_hdd_or_disc(1);
            break;
        case -99:
            p->page = 10;
            p->result = 1;
            break;
        case -3:
        case -5:
            p->page = 99;
            p->result = -r;
            break;
        }
        break;
    case 5:
        p->last = ps2_v_counter;
        if (p->pressed & 0x10) {
            request_bank_twelve_sound_by_event(3);
            if (p->choice == 1) {
                p->page--;
                break;
            }
            p->choice = 1;
        } else if (p->pressed & 0x20) {
            request_bank_twelve_sound_by_event(3);
            if (p->choice == 0) {
                p->page = 10;
                p->result = 3;
                abort_hdd_install();
                break;
            } else {
                p->page--;
                break;
            }
        } else if (p->pressed & 0xC) {
            p->choice ^= 1;
            request_bank_twelve_sound_by_event(2);
        }
        set_active_font_cursor_xy(0x48, 0x68);
        draw_text_at_cursor((u8 *)get_hdd_install_msg_group(5)[2]);
        DrawChoice(p);
        break;
    case 10:
        if (p->pressed & 0xFFF0) {
            request_bank_twelve_sound_by_event(3);
            p->page = 100;
            break;
        }
        set_active_font_cursor_xy(0x48, 0x68);
        msg = get_hdd_install_msg_group(5);
        draw_text_at_cursor((u8 *)msg[p->result]);
        set_active_font_cursor_xy(0x48, NOTE_Y);
        draw_text_at_cursor((u8 *)msg[4]);
        break;
    case 99:
        if (p->pressed & 0xFFF0) {
            request_bank_twelve_sound_by_event(3);
            p->page = 100;
            break;
        }
        draw_message_line_list(get_hdd_status_msg_group(p->result), 0x48, y);
        y += 0x50;
        if (p->result == 3) {
            y += 0x3C;
        }
        draw_message_line_list(get_hdd_install_msg_group(2), 0x48, y);
        break;
    case 100:
        break;
    }
}

extern u8 D_0055A400[];        /* the puzzle window's frame (func_0054BFF0's items) */
extern s16 D_0023A458[4];       /* the corner frame: x, y, w, h */
void func_0054BFF0(void *items, s32 n, u32 color);

/* The sliding puzzle drawn: n by n tiles from the picture (-1: the hole), 32 or 40 pixels, and while
   frame is set the corner frame. */
void func_0054D050(void) {
    Sprite2D *q;
    s32 id;
    s32 x;
    s32 i;
    s16 u;
    s32 j;
    s32 tex;
    s32 y;
    s32 size;
    s16 v;
    Sprite2D s;

    func_0054BFF0(D_0055A400, 0xD, -1);
    tex = D_0023BE40->unk20;
    if (tex != 0) {
        publish_combined_render_mode(4, 5);
        flSetRenderState(0x63, 0x10000);
        flSetRenderState(0x6C, 0);
        admit_texture_palette_residency(1, &tex);
        flSetRenderState(4, tex);
        size = 0x20;
        if (D_0023BE40->five == 0) {
            size = 0x28;
        }
        s.color = -1;
        q = &s;
        y = 0xF0;
        i = 0;      /* match: set before the tile size is stored */
        s.w = size;
        s.h = size;
        u = D_0023BE40->u;
        v = D_0023BE40->v;
        for (; i < D_0023BE40->n; i++, y = (s16)(y + size)) {
            for (x = 0xF0, j = 0; j < D_0023BE40->n; j++, x = (s16)(x + size)) {
                id = D_0023BE40->grid[i][j];
                if (id != -1) {
                    q->x = x;
                    q->y = y;
                    q->u0 = u + (s16)size * (id % D_0023BE40->n);
                    q->v0 = v + (s16)size * (id / D_0023BE40->n);
                    q->u1 = q->u0 + (s16)size;
                    q->v1 = q->v0 + (s16)size;
                    emit_textured_sprite_from_desc(q);
                }
            }
        }
        if (D_0023BE40->frame != 0) {
            q->x = D_0023A458[0];
            q->y = D_0023A458[1];
            q->w = D_0023A458[2];
            q->h = D_0023A458[3];
            q->u0 = u;
            q->v0 = v;
            q->u1 = q->u0 + 0xA0;
            q->v1 = q->v0 + 0xA0;
            emit_textured_sprite_from_desc(q);
        }
    }
}

void request_bank_twelve_sound_by_event(s32 id);

/* Slides the tile next to the hole into it, from the side dir names (0 below, 1 above, 2 right, 3 left),
   with the sound when asked. */
void func_0054D2A0(s32 dir, s32 sound) {
    s32 row;
    s32 col;

    for (row = 0; row < D_0023BE40->n; row++) {
        for (col = 0; col < D_0023BE40->n; col++) {
            if (D_0023BE40->grid[row][col] == -1) {
                goto found;
            }
        }
    }
found:
    switch (dir) {
    case 0:
        if (row + 1 < D_0023BE40->n) {
            D_0023BE40->grid[row][col] = D_0023BE40->grid[row + 1][col];
            D_0023BE40->grid[row + 1][col] = -1;
            if (sound) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 1:
        if (row - 1 >= 0) {
            D_0023BE40->grid[row][col] = D_0023BE40->grid[row - 1][col];
            D_0023BE40->grid[row - 1][col] = -1;
            if (sound) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 2:
        if (col + 1 < D_0023BE40->n) {
            D_0023BE40->grid[row][col] = D_0023BE40->grid[row][col + 1];
            D_0023BE40->grid[row][col + 1] = -1;
            if (sound) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 3:
        if (col - 1 >= 0) {
            D_0023BE40->grid[row][col] = D_0023BE40->grid[row][col - 1];
            D_0023BE40->grid[row][col - 1] = -1;
            if (sound) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    }
}

u32 random_number(s32 n);

/* The sliding puzzle's step: (0) starts at picture 0 on a 4 by 4 grid, (1) sets up the picture's
   corner and size and shuffles it, (2) slides by the pad until every tile is home, then shows the
   whole picture for 10 frames, (3) moves on to the next of the nine. */
void func_0054D4A0(TitleWork *w) {
    s32 i;
    s32 j;
    s32 tiles;
    s32 *side;
    DemoWork *d;

    switch (D_0023BE40->state) {
    case 0:
        D_0023BE40->picture = 0;
        D_0023BE40->five = 0;
        D_0023BE40->state++;
        break;
    case 1:
        D_0023BE40->u = D_0023BE40->picture % 3 * 160;
        D_0023BE40->v = D_0023BE40->picture / 3 * 160;
        if (D_0023BE40->five == 0) {
            D_0023BE40->n = 4;
        } else {
            D_0023BE40->n = 5;
        }
        for (tiles = 0, i = 0; i < D_0023BE40->n; i++) {
            for (j = 0; j < D_0023BE40->n; j++) {
                D_0023BE40->home[i][j] = tiles;
                D_0023BE40->grid[i][j] = tiles;
                tiles++;
            }
        }
        D_0023BE40->grid[D_0023BE40->n - 1][D_0023BE40->n - 1] = -1;
        for (i = 0; i < 100; i++) {
            func_0054D2A0((s32)(random_number(3) & 0xFFFF) % 4, 0);
        }
        D_0023BE40->frame = 1;
        D_0023BE40->state++;
        break;
    case 2:
        if (w->pressedStick & 1) {
            func_0054D2A0(0, 1);
        } else if (w->pressedStick & 2) {
            func_0054D2A0(1, 2);
        } else if (w->pressedStick & 4) {
            func_0054D2A0(2, 3);
        } else if (w->pressedStick & 8) {
            func_0054D2A0(3, 4);
        }
        /* match: the count reads the demo work and its size through these pointers. */
        d = D_0023BE40;
        side = &d->n;
        tiles = 0;
        for (i = 0; i < d->n; i++) {
            for (j = 0; j < *side; j++) {
                if (d->grid[i][j] == j + i * *side) {
                    tiles++;
                }
            }
        }
        if (tiles == *side * *side - 1) {
            request_bank_twelve_sound_by_event(4);
            D_0023BE40->state++;
            D_0023BE40->grid[D_0023BE40->n - 1][D_0023BE40->n - 1] = D_0023BE40->n * D_0023BE40->n - 1;
            D_0023BE40->wait = 10;
            D_0023BE40->frame = 0;
        }
        break;
    case 3:
        if (--D_0023BE40->wait <= 0) {
            D_0023BE40->picture++;
            if (D_0023BE40->picture >= 9) {
                D_0023BE40->picture = 0;
            }
            D_0023BE40->state = 1;
        }
        break;
    }
}
