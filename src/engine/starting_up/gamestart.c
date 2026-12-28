/* BOTH GAMES | engine > starting up > gamestart.c */
/* Game start-up, called once in the main loop's first frame (frame.c): sound driver, file
   system and archives, ADX streams, options, the movie player, clocks and timers. */
#include "task.h"
#include "cri.h"
#include "sce.h"
#include "options.h"

extern char *D_00216C20[];     /* the font files in ROMDATA.AFS */
void set_up_main_list_in_own_memory(s32 n, u8 *buf, s32 size, s32 vram);
#ifdef VERSION_F1_US
void release_big_font(void);
extern s32 gBigFontMemory;
#endif
void begin_immediate_text_list(void);
void set_active_font_render_flag(s32 n);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);

/* Sofdec (CRI movie player) start-up parameters: mwPlyInitSfdFx's MwsfdInitPrm */
typedef struct {
    f32 vhz;           /* display refresh rate */
    s32 dispCycle;
    s32 dispLatency;
    s8 decSvr;
    s8 pad[0x20 - 0x0D];
} MwsfdInitPrm;

void mwPlyInitSfdFx(MwsfdInitPrm *prm);

extern u8 gMovieWork[0x98];
extern void *gMovie;
extern f32 D_00239C88;    /* 59.94 Hz */

extern u8 gTextureCache[0x1000];
extern s32 gAssetKeyBase;
extern s32 gTextureLoadBuffer;
extern s32 gTextureListBuffer;
extern s32 D_0023BB2C;
extern s32 D_0023BB30;          /* per-frame callbacks registered (font.c) */
extern void (*D_0029B0D0[8])(void);

/* sceCdCLOCK: the console's real-time clock, BCD */
typedef struct {
    u8 stat;
    u8 second;
    u8 minute;
    u8 hour;
    u8 pad;
    u8 day;
    u8 month;
    u8 year;
} sceCdCLOCK;

s32 sceCdReadClock(sceCdCLOCK *clock);
extern s32 D_00239F98;          /* frames until the next clock read */
extern sceCdCLOCK D_0023BB88;
extern u8 D_0023BB28;
extern u16 D_0023BB9C;
extern u16 D_0023BBA0;
s32 init_audio_streams(void);
void apply_saved_effect_gain(void);
void reset_saved_settings(void);
void start_session_options(void);
extern s32 gRenderPassOpen;          /* drawing open (misc2.c) */
extern void *D_0023BB50;
extern u8 gSoundFalloffTables[];
u32 Vram_AllocBlock(u32 size);    /* GS memory block (vram.c) */
extern u8 gFullscreenFade[0x20];
extern u8 gAlphaFade[0x18];
void init_engine_audio_and_banks(void);
void set_up_files_and_sound(void);

#ifdef VERSION_F2
s32 D_00239F98 = 1;
#endif

f32 D_00239C88 = 59.94f;

/* Sets up the movie player (display timing and refresh rate) and clears its work area.
   Both games. */
void init_movie_player(void) {
    MwsfdInitPrm prm;

    gMovie = gMovieWork;
    memset(gMovie, 0, 0x98);
    memset(&prm, 0, sizeof(prm));
    prm.dispCycle = 1;
    prm.dispLatency = 1;
    prm.decSvr = 0;
    prm.vhz = D_00239C88;
    mwPlyInitSfdFx(&prm);
}

/* Empty function.
   Both games. */
void Loading_Request(void) {
}

/* Clears the resource table, resets the asset registry key and sets the load buffer pointers.
   Both games. */
void reset_resource_table(void) {
    memset(gTextureCache, 0, sizeof(gTextureCache));
    gAssetKeyBase = -1;
    gTextureListBuffer = gOptions.workMemory;
    gTextureLoadBuffer = gOptions.workMemory + 0x10000;
}

/* clear_frame_callbacks: clear effect work.
   Forgets the per-frame callbacks (up to eight) and clears D_0023BB2C.
   Both games. */
void clear_frame_callbacks(void) {
    s32 i;

    D_0023BB30 = 0;
    D_0023BB2C = 0;
#ifdef VERSION_F2_PAL
    for (i = 0; i < 8; i++) {
#else
    for (i = 7; i >= 0; i--) {
#endif
        D_0029B0D0[i] = NULL;
    }
}

/* Read the clock every 20 calls.
   Both games. */
void poll_cd_clock(void) {
    if (--D_00239F98 == 0) {
        D_00239F98 = 20;
        sceCdReadClock(&D_0023BB88);
    }
}

/* Seeds the game's and the sound's random number generators from the clock's seconds.
   Both games. */
void seed_random_numbers(void) {
    D_0023BB28 = 0;
    D_0023BBA0 = D_0023BB88.second;
    D_0023BB9C = D_0023BB88.second;
}

/* Clears the task control blocks.
   Both games. */
// src: MH1-SYM 0x00125060
void SchedulerInit(void) {
    memset(tcb_w, 0, sizeof(tcb_w));
}

/* Resets the game's per-start state: audio, options, per-frame callbacks, resources, timers and tasks.
   Both games. */
void reset_game_start_state(void) {
    init_audio_streams();
    apply_saved_effect_gain();
    reset_saved_settings();
    start_session_options();
    Loading_Request();
    reset_resource_table();
    clear_frame_callbacks();
    D_00239F98 = 1;
    poll_cd_clock();
    seed_random_numbers();
    SchedulerInit();
    gRenderPassOpen = 0;
}

/* Sets the default value of the display setting at D_0023BB50.
   Both games. */
void func_001B6E70(s32 unused) {
    D_0023BB50 = gSoundFalloffTables;
}

/* Reserves 0x2000 bytes of GS memory for the font's glyphs.
   Both games. */
void alloc_font_texture_resource(void) {
    gOptions.fontTbp = Vram_AllocBlock(0x2000);
}

/* Empty function.
   Both games. */
void func_001B28B0(s32 unused) {
}

/* Empty function.
   Both games. */
void func_001B28A0(void) {
}

/* Clears the pause menu's work area.
   Both games. */
void clear_fullscreen_fade(void) {
    memset(gFullscreenFade, 0, sizeof(gFullscreenFade));
}

/* Clears the work area of the snapshot module and the pause menu.
   Both games. */
// src: PAL-SERVER 0x001B3720 GUESS (confidence: low)
void clear_fade_work(void) {
    memset(gAlphaFade, 0, sizeof(gAlphaFade));
    clear_fullscreen_fade();
}

/* Starts the game's systems at boot: audio, disc error handling, resources, fonts and the pause work.
   Both games. */
void start_boot_systems(void) {
    init_engine_audio_and_banks();
    set_up_files_and_sound();
    func_001B6E70(0);
    reset_game_start_state();
    alloc_font_texture_resource();
    func_001B28B0(0);
    func_001B28A0();
    clear_fade_work();
}

/* match: File 1's US build keeps n's new value in one register only with opt_propagation off. */
#pragma push
#ifdef VERSION_F1_US
#pragma opt_propagation off
#endif
/* Reads font file n (the top bit is dropped) into the work area, makes it the font and resets the text settings.
   Both games. */
void load_font_file(u32 n) {
#ifdef VERSION_F1_US
    u8 *buf;

    if (gBigFontMemory != 0) {
        release_big_font();
    }
    buf = (u8 *)(gOptions.workMemory + 0xA0000);
    n &= 0x7FFFFFFF;
#else
#ifndef VERSION_F2_PAL
    u32 id = n & 0x7FFFFFFF;
#endif
    u8 *buf = (u8 *)(gOptions.workMemory + 0xA0000);
#endif

#ifdef VERSION_F1_US
    if (gfx_decode_image_dispatch(D_00216C20[n], buf, 1, 0) > 0) {
        set_up_main_list_in_own_memory(n, buf, 0x400, gOptions.fontTbp);
#elif defined(VERSION_F2_PAL)
    if (gfx_decode_image_dispatch(D_00216C20[0], buf, 1, 0) > 0) {
        set_up_main_list_in_own_memory(0, buf, 0x400, gOptions.fontTbp);
#else
    if (gfx_decode_image_dispatch(D_00216C20[id], buf, 1, 0) > 0) {
        set_up_main_list_in_own_memory(id, buf, 0x400, gOptions.fontTbp);
#endif
        begin_immediate_text_list();
        set_active_font_render_flag(0);
    }
}
#pragma pop

#ifndef VERSION_F2
#undef D_00239F90
u32 D_00239F90[4] = {
    0x03020001U, 0x07060504U, 0x00000001U, 0x00000000U,
};
#endif
