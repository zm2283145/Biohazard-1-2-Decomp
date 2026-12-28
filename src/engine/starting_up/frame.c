// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > starting up > frame.c */
/* The per-frame system step: set-up on the first frame, then each frame's work, flip and debug text. */
#include "capcom/ee_stdarg.h"
#include "system.h"
#include "options.h"
#include "ps2mem.h"
#include "libgraph.h"
#include "task.h"

#include "object.h"
#include "sprite2d.h"

void draw_unit_axes(u32 m, f32 scale);

typedef struct {
    f32 v0[3], v1[3];
} AxisLine;             /* 0x18 */

typedef struct {
    f32 x, y, z;
} Xyz;

extern AxisLine D_00216930[3];      /* the unit axes */
void flSetRenderState(s32 cmd, u32 arg);
void Mat_CopySlot(Mat44 *dst, s32 n);
s32 project_and_emit_gouraud_line(WorldLine *l);

extern f32 D_0023BB60;
#ifdef VERSION_F2_PAL
#define SCREEN_WIDTH 512
#else
#define SCREEN_WIDTH 640
#endif
extern s32 gFrameStepPhase;
extern u16 gFrameCounter;
extern u16 D_0023BBA8;
extern u16 gGamePaused;
s32 flInitialize(s32 w, s32 h);
double get_frame_seconds(void);
void return_to_front_end(void);
s32 constant_zero_leaf_1AF5C0(void);
void run_frame_tasks(void);
void Tsk_Execute(void (*fn)(Task *), s16 slot);
void Frame_RunSystemFrames(s32 frames);
void allocate_game_system_memory(void);
void start_boot_systems(void);
void run_boot_task(Task *t);

extern s32 gDiscLockOn;          /* a movie is playing (CRI Sofdec runs the frame) */
void ADXM_ExecVint(s32 unused);  /* CRI ADX v-blank server */
void mwPlySwitchToIdle(void);        /* CRI Sofdec: wait for the next frame */
s32 flSndControll(s32 nowait);
s32 flFlip(s32 unused);
s32 read_vblank_counter(void);
extern s32 D_003065C4[];   /* (Options) */
void begin_render_pass_once(void);
void func_001B97C0(void);
void DrawList_SendFrame(void);
void func_001B28C0(void);
void Fade_DrawFullAndArea(void);
void end_render_pass(void);
void service_stream_volume_ramps(void);
void func_001B28A0(void);
void poll_port0_pad(void);
void update_all_controllers(void);
void service_sound_bank_queue(void);
void func_001CF550(void);
s32 flPS2DmaWait(void);
void start_dma_send(void);
void flPS2SystemTmpBuffFlush(void);
void flPS2DrawPreparation(void);
extern s32 D_0023BA98;       /* frames sent */
#define T0_COUNT 0x10000000
#define T0_MODE 0x10000010
extern s32 ps2_v_counter;
extern s32 flHeight; /* screen height */
extern s32 flWidth; /* screen width */
extern u32 flPs2FBA;
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n);
void set_clay_texture(u32 n, s32 i, s32 tex);
extern u16 D_003065E4[];
extern s32 D_0029CC80[];
s32 vsprintf(char *buf, const char *fmt, va_list ap);
void draw_debug_text(char *s);
extern char D_0029B480[];
extern char D_0029BC80[];
extern u8 D_00239F68[]; /* the debug text's font sizes (width, height) */
extern u8 D_00239F69[2];
extern char D_0029C480[];

AxisLine D_00216930[3] = {
    {{1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
    {{0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
    {{0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f}},
};

u8 D_00239F68[8] = {
    8, 8, 8, 0x10, 0x10, 0x10, 0x40, 6,
};

/* The per-frame system step: on the first call it sets the system up, after that it runs once a frame.
   Both games. */
s32 run_system_frame_step(void) {
    switch (gFrameStepPhase) {
    case 0:
        while (flInitialize(SCREEN_WIDTH, 448) == 0) {
        }
        allocate_game_system_memory();
        start_boot_systems();
        Tsk_Execute(run_boot_task, 0);
        gFrameStepPhase++;
        break;
    case 1:
        Frame_RunSystemFrames(1);
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
        if (gOptions.unkCE == 1) {
            gOptions.unkCF++;
            gOptions.unkCF = gOptions.unkCF % 5;
        }
#endif
        D_0023BBA8 = gGamePaused;
        gFrameCounter++;
        D_0023BB60 = get_frame_seconds();
        if (constant_zero_leaf_1AF5C0() != 0) {
            return_to_front_end();
        }
        run_frame_tasks();
        break;
    }
    return 0;
}

void mwPlyFinishSfdFx(void);
void ADXM_ShutdownThrd(void);

/* Ends movie playback: finishes Sofdec and stops the file system's threads if they are up.
   Both games. */
void end_movie_playback(void) {
    mwPlyFinishSfdFx();
    if (gDiscLockOn != 0) {
        ADXM_ShutdownThrd();
        gDiscLockOn = 0;
    }
}

/* Runs the ADX sound manager's vertical blank work when it is active.
   Both games. */
void service_adx_vblank(void) {
    if (gDiscLockOn != 0) {
        ADXM_ExecVint(0);
    }
}

/* End of frame: ask the v-blank handler to flip, and wait until it has (when the frame took no longer than
   its v-blank budget). */
#if defined(VERSION_F2) || defined(VERSION_F1_US)   /* the US games of File 1 have File 2's delay */
extern s32 D_0024AC1C;      /* frames to wait before the next swap; cleared while the options' first byte is set
                               (dmaq.c sets 2) */
#ifdef VERSION_F1_US
#define SOUND_CONTROL flSndControll
#else
void func_001AC140(s32 a);     /* File 2's sound control (not_sorted_yet/stubs_f2.c) */
#define SOUND_CONTROL func_001AC140
#endif
void tick_sync_counter(void);      /* File 2: asks for the swap unless D_0024AC1C counts down
   (not_sorted_yet/own1_f2.c) */

/* Waits for the screen's vertical blank and swaps the displayed frame.
   File 2 only. */
void flmwFlip(void) {
    SOUND_CONTROL(1);
    if (flPs2State.vcount <= flPs2State.swapWait) {
        u64 csr = HW_REG64(GS_CSR);
        flPs2State.vsync = (csr >> 13) & 1;
        tick_sync_counter();
        do {
            if (gDiscLockOn != 0) {
                mwPlySwitchToIdle();
            } else {
                sceGsSyncV(0);
            }
        } while (flPs2State.swapRequest != 0);
    } else {
        tick_sync_counter();
        if (gDiscLockOn != 0) {
            mwPlySwitchToIdle();
        } else {
            sceGsSyncV(0);
        }
    }
}
#else
/* Waits for the screen's vertical blank and swaps the displayed frame.
   File 1 only. */
void flmwFlip(void) {
    flSndControll(1);
    if (flPs2State.vcount <= flPs2State.swapWait) {
        u64 csr = HW_REG64(GS_CSR);
        flPs2State.swapRequest = 1;
        flPs2State.vsync = (csr >> 13) & 1;
        do {
            if (gDiscLockOn != 0) {
                mwPlySwitchToIdle();
            } else {
                sceGsSyncV(0);
            }
        } while (flPs2State.swapRequest != 0);
    } else {
        flPs2State.swapRequest = 1;
        if (gDiscLockOn != 0) {
            mwPlySwitchToIdle();
        } else {
            sceGsSyncV(0);
        }
    }
}
#endif

#ifdef VERSION_F1_US
/* Asks for the display swap, or, while the delay runs, counts that down instead (File 2: not_sorted_yet/own1_f2.c). */
void tick_sync_counter(void) {
    if (D_0024AC1C == 0) {
        flPs2State.swapRequest = 1;
        return;
    }
    D_0024AC1C -= 1;
}
#endif

/* Returns 0.
   Both games. */
s32 constant_zero_leaf_1AF5C0(void) {
    return 0;
}

/* Seconds the last frame took (always 0 in this build)
   Both games. */
double get_frame_seconds(void) {
    return 0.0;
}

/* A printf-style stub: returns 1 and prints nothing.
   Both games. */
s32 disabled_positioned_debug_text_sink(s32 a, s32 b, s32 c, ...) {
    return 1;
}

/* Run `frames` frames of system work.
   Both games. */
void Frame_RunSystemFrames(s32 frames) {
    s32 i;

    for (i = 0; i < frames; i++) {
#if defined(VERSION_F2) || defined(VERSION_F1_US)
        if (gOptions.inGame) {
            D_0024AC1C = 0;
        }
#endif
        flFlip(0);
    }
    D_003065C4[0] = read_vblank_counter();
}

/* Before the frame is sent */
#ifdef VERSION_F2
void func_001AC0E0(void);
#endif

#ifdef VERSION_F2   /* File 2's names for what draw_frame and service_after_frame call */
#define func_001B97C0 func_001BA950
#define DrawList_SendFrame func_001B5920
#define func_001B28C0 func_001B3450
#define Fade_DrawFullAndArea draw_screen_effects_f2
#define service_sound_bank_queue func_001AC9C0
#define func_001CF550 run_movie_step_if_mode_one
void func_001BA950(void);
void func_001B5920(void);
void func_001B3450(void);
void draw_screen_effects_f2(void);
void func_001AC9C0(void);
void run_movie_step_if_mode_one(void);
#endif

/* Draws one frame: sets the render state, sends the draw lists, draws the screen effects and ends the frame.
   Both games. */
void draw_frame(void) {
    if (gFrameStepPhase != 0) {
        begin_render_pass_once();
        func_001B97C0();
        DrawList_SendFrame();
        func_001B28C0();
        Fade_DrawFullAndArea();
        end_render_pass();
#ifdef VERSION_F2
        func_001AC0E0();
#endif
    }
}

/* After the frame is sent
   Both games. */
void service_after_frame(void) {
    if (gFrameStepPhase != 0) {
        service_stream_volume_ramps();
        func_001B28A0();
        poll_port0_pad();
        update_all_controllers();
        service_sound_bank_queue();
        func_001CF550();
    }
}

#ifdef VERSION_F2   /* the definitions below keep their File 1 names */
#undef func_001B97C0
#undef func_001B28C0
#endif

/* flFlip: Capcom's low-level library, flip.
   One frame: finish the game's work on it, wait for the last one to be drawn and flipped, then send it.
   Both games. */
s32 flFlip(s32 unused) {
    draw_frame();
    flPS2DmaWait();
    flmwFlip();
    HW_REG32(T0_MODE) = 0x83; /* timer 0: bus clock / 256, counting */
    HW_REG32(T0_COUNT) = 0;
    flPs2State.vcount = 0;
    D_0023BA98++;
    start_dma_send();
    flPS2SystemTmpBuffFlush();
    flPS2DrawPreparation();
    flPs2State.unk3F0 = 0;
    flPs2State.unk3EC = -1;
    service_after_frame();
    return 1;
}

/* Returns the number of vertical blanks counted so far.
   Both games. */
s32 read_vblank_counter(void) {
    return ps2_v_counter;
}

/* Empty function.
   Both games. */
void func_001B97C0(void) {
}

/* Empty function.
   Both games. */
void func_001B28C0(void) {
}

#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define SCE_GS_SET_XYZ(x, y, z) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((u64)(scax0) | ((u64)(scax1) << 16) | ((u64)(scay0) << 32) | ((u64)(scay1) << 48))

#pragma push
#pragma optimization_level 4
/* flPS2DrawPreparation: Capcom's PS2 hardware code, draw preparation.
   Start the next frame: clear it (a full-screen sprite in the clear colour) and set the GS state.
   match: -O4, with the register values packed by Sony's macros in the packet's own order (the same library in
   Street Fighter III 3rd Strike, SF3, writes them so); at the file's plain flags the loads come in another order.
   Both games. */
// src: MH1-SYM 0x0018D5F0
void flPS2DrawPreparation(void) {
    u32 *dst;

    flPs2DrawStart.reg[1].data = SCE_GS_SET_SCISSOR(0, flWidth - 1, 0, flHeight - 1);
    flPs2DrawStart.reg[4].data =
        SCE_GS_SET_RGBAQ((flPs2State.clearColor >> 16) & 0xFF, (flPs2State.clearColor >> 8) & 0xFF,
                         flPs2State.clearColor & 0xFF, (flPs2State.clearColor >> 24) & 0xFF, 1);
    flPs2DrawStart.reg[5].data = SCE_GS_SET_XYZ(flPs2State.offsetX << 4, flPs2State.offsetY << 4, 0);
    flPs2DrawStart.reg[6].data =
        SCE_GS_SET_XYZ((flPs2State.offsetX + flWidth) << 4, (flPs2State.offsetY + flHeight) << 4, 0);
    flPs2DrawStart.reg[7].data = flPs2State.scissor1;
    flPs2DrawStart.reg[8].data = flPs2State.scissor2;
    flPs2DrawStart.reg[9].data = flPs2State.test[0];
    flPs2DrawStart.reg[10].data = flPs2State.test[1];
    flPs2DrawStart.reg[11].data = flPs2State.zbuf[0];
    flPs2DrawStart.reg[12].data = flPs2State.zbuf[1];
    flPs2DrawStart.reg[13].data = flPs2FBA;
    flPs2DrawStart.reg[14].data = flPs2FBA;
    dst = (u32 *)flPS2GetSystemTmpBuff(sizeof(GsClearPacket), 16);
    flPS2_Mem_move16_16A((u128 *)&flPs2DrawStart, (u128 *)dst, sizeof(GsClearPacket) / 16);
    DmaQueue_AddChain(0, (u32)dst & 0x0FFFFFFF, dst, &flPs2VIF1Control);
}
#pragma pop

/* Binds texture tex to entry i of render resource list n.
   Both games. */
void bind_render_resource_in_arrays(u32 n, s32 i, s32 tex) {
    set_clay_texture(n, i, tex);
}

/* Sets the cell width and height of the debug text, once its font exists.
   Both games. */
void set_debug_font_cell_width_and_height(s32 a, s32 b) {
    if (D_003065E4[0] != 0) {
        D_0029CC80[0] = a;
        D_0029CC80[1] = b;
    }
}

/* The clear colour from an RGBA word (halved channels, red and blue swapped), when D_003065E4 is set.
   Both games. */
void set_debug_text_color(u32 c) {
    if (D_003065E4[0] != 0) {
        D_0029CC80[5] = ((c >> 16 & 0xFF) >> 1) |
                        (((c >> 8 & 0xFF) >> 1) << 8 | ((((c >> 24) & 0x80) << 24) | (((c & 0xFF) >> 1) << 16)));
    }
}

/* Sets the position of the debug text cursor, once its font exists.
   Both games. */
void set_debug_text_cursor(s32 a, s32 b) {
    if (D_003065E4[0] != 0) {
        D_0029CC80[2] = a;
        D_0029CC80[3] = b;
    }
}

/* printf to the screen's debug text (draw_debug_text).
   Both games. */
void format_debug_text(const char *fmt, ...) {
    char buf[0x80];
    char *p;
    va_list ap;

    va_start(ap, fmt);
    p = buf;
    p += vsprintf(p, fmt, ap);
    *p = 0;
    draw_debug_text(buf);
}

/* Draws the three axes of model matrix m, scale long, in red, green and blue.
   Both games. */
void draw_unit_axes(u32 m, f32 scale) {
    WorldLine l;
    Mat44 world;
    u32 i;

    flSetRenderState(0x6C, 1);
    Mat_CopySlot(&world, 0);
    flSetRenderState(0x1A, m);
    for (i = 0; i < 3; i++) {
        *(Xyz *)l.v0 = *(Xyz *)D_00216930[i].v0;
        l.v0[0] *= scale;
        l.v0[1] *= scale;
        l.v0[2] *= scale;
        *(Xyz *)l.v1 = *(Xyz *)D_00216930[i].v1;
        switch (i) {
        case 0:
            l.color[0] = l.color[1] = 0x80FF0000;
            break;
        case 1:
            l.color[0] = l.color[1] = 0x8000FF00;
            break;
        case 2:
            l.color[0] = l.color[1] = 0x800000FF;
            break;
        }
        l.color[1] |= 0x7F7F7F;
        project_and_emit_gouraud_line(&l);
    }
    flSetRenderState(0x1A, (u32)&world);
}

/* Runs draw_unit_axes with 20.0f on each of the model's entries.
   Both games. */
void draw_actor_node_axes(DrawObjFull *o) {
    u32 i;
    u32 n = *(u16 *)((u8 *)o->model + 0x816);

    for (i = 0; i < n; i++) {
        draw_unit_axes(*(u32 *)((u8 *)o->model + i * 4 + 0x820), 20.0f);
    }
}

/* printf at (x, y) in color, in the debug text's 8x12 font (then back to 8x8 and white).
   Both games. */
void draw_debug_text_colored(s32 x, s32 y, s32 color, const char *fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    vsprintf(D_0029B480, fmt, ap);
    set_debug_text_color(color);
    set_debug_font_cell_width_and_height(8, 12);
    set_debug_text_cursor(x, y);
    format_debug_text(D_0029B480);
    set_debug_font_cell_width_and_height(8, 8);
    set_debug_text_color(-1);
}

/* printf at (x, y) in color in font size `size` (then back to 8x8 and white).
   Both games. */
void printf_at_in_color(s32 x, s32 y, s32 size, s32 color, const char *fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    vsprintf(D_0029BC80, fmt, ap);
    set_debug_text_color(color);
    set_debug_font_cell_width_and_height(D_00239F68[size * 2], D_00239F69[size * 2]);
    set_debug_text_cursor(x, y);
    format_debug_text(D_0029BC80);
    set_debug_font_cell_width_and_height(8, 8);
    set_debug_text_color(-1);
}

/* printf at (x, y) in the 8x12 font, white.
   Both games. */
void draw_debug_text_at_cursor(s32 x, s32 y, const char *fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    vsprintf(D_0029C480, fmt, ap);
    set_debug_text_color(-1);
    set_debug_font_cell_width_and_height(8, 12);
    set_debug_text_cursor(x, y);
    format_debug_text(D_0029C480);
    set_debug_font_cell_width_and_height(8, 8);
}
