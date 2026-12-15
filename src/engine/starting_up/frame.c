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
void flSetRenderState(u32 state, u32 value);
void copy_scratchpad_matrix_slot(Mat44 *dst, s32 n);
s32 project_and_emit_gouraud_line(WorldLine *l);

extern f32 D_0023BB60;
extern s32 D_0023BB64;
extern u16 D_0023BBA4;
extern u16 D_0023BBA8;
extern u16 D_0023BBAC;
s32 flInitialize(s32 w, s32 h);
double get_frame_seconds(void);
void enter_light_render_mode(void);
s32 constant_zero_leaf_1AF5C0(void);
void run_frame_tasks(void);
void Tsk_Execute(void (*fn)(Task *), s16 slot);
void func_001B9140(s32 frames);
void allocate_game_system_memory(void);
void start_boot_systems(void);
void run_frontend_transition_task(Task *t);

extern s32 gDiscLockOn;          /* a movie is playing (CRI Sofdec runs the frame) */
void ADXM_ExecVint(s32 unused);  /* CRI ADX v-blank server */
void mwPlySwitchToIdle(void);        /* CRI Sofdec: wait for the next frame */
s32 flSndControll(s32 nowait);
s32 flFlip(s32 unused);
s32 read_vblank_counter(void);
extern s32 D_003065C4[];   /* (Options) */
void initialize_render_state_if_flag_clear(void);
void func_001B97C0(void);
void send_frame_draw_lists(void);
void func_001B28C0(void);
void draw_screen_effects(void);
void render_end(void);
void service_stream_volume_ramps(void);
void func_001B28A0(void);
void copy_port0_pad_state(void);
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
void flPS2_Mem_move16_16A(void *src, void *dst, s32 n);
void set_clay_texture(u32 n, s32 i, s32 tex);
extern u16 D_003065E4[];
extern s32 D_0029CC80[];
s32 vsprintf(char *buf, const char *fmt, va_list ap);
void append_debug_glyph_packets(char *s);
extern char D_0029B480[];
extern char D_0029BC80[];
extern u8 D_00239F68[2]; /* the debug text's font sizes (width, height) */
extern u8 D_00239F69[2];
extern char D_0029C480[];

/* The per-frame system step: on the first call it sets the system up, after that it runs once a frame. */
s32 run_system_frame_step(void) {
    switch (D_0023BB64) {
    case 0:
        while (flInitialize(640, 448) == 0) {
        }
        allocate_game_system_memory();
        start_boot_systems();
        Tsk_Execute(run_frontend_transition_task, 0);
        D_0023BB64++;
        break;
    case 1:
        func_001B9140(1);
        D_0023BBA8 = D_0023BBAC;
        D_0023BBA4++;
        D_0023BB60 = get_frame_seconds();
        if (constant_zero_leaf_1AF5C0() != 0) {
            enter_light_render_mode();
        }
        run_frame_tasks();
        break;
    }
    return 0;
}

void mwPlyFinishSfdFx(void);
void ADXM_ShutdownThrd(void);

/* Ends movie playback: finishes Sofdec and stops the file system's threads if they are up. */
void end_movie_playback(void) {
    mwPlyFinishSfdFx();
    if (gDiscLockOn != 0) {
        ADXM_ShutdownThrd();
        gDiscLockOn = 0;
    }
}

/* Runs the ADX sound manager's vertical blank work when it is active. */
void service_adx_vblank(void) {
    if (gDiscLockOn != 0) {
        ADXM_ExecVint(0);
    }
}

/* End of frame: ask the v-blank handler to flip, and wait until it has (when the frame took no longer than
   its v-blank budget). */
#ifdef VERSION_F2
void func_001AC140(s32 a);     /* File 2's sound control (not_sorted_yet/stubs_f2.c) */
void tick_sync_counter(void);      /* File 2: asks for the swap unless D_0024AC1C counts down
   (not_sorted_yet/own1_f2.c) */

/* Waits for the screen's vertical blank and swaps the displayed frame. */
void flmwFlip(void) {
    func_001AC140(1);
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
/* Waits for the screen's vertical blank and swaps the displayed frame. */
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

/* Returns 0. */
s32 constant_zero_leaf_1AF5C0(void) {
    return 0;
}

/* Seconds the last frame took (always 0 in this build) */
double get_frame_seconds(void) {
    return 0.0;
}

/* A printf-style stub: returns 1 and prints nothing. */
s32 disabled_positioned_debug_text_sink(s32 a, s32 b, s32 c, ...) {
    return 1;
}

#ifdef VERSION_F2
extern s32 D_0024AC1C;      /* cleared while the options' first byte is set (dmaq.c sets 2) */
#endif

/* Run `frames` frames of system work. */
void func_001B9140(s32 frames) {
    s32 i;

    for (i = 0; i < frames; i++) {
#ifdef VERSION_F2
        if (D_00306590.unk0) {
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
#define send_frame_draw_lists func_001B5920
#define func_001B28C0 func_001B3450
#define draw_screen_effects draw_picture_black_backdrop
#define service_sound_bank_queue func_001AC9C0
#define func_001CF550 run_movie_step_if_mode_one
void func_001BA950(void);
void func_001B5920(void);
void func_001B3450(void);
void draw_picture_black_backdrop(void);
void func_001AC9C0(void);
void run_movie_step_if_mode_one(void);
#endif

/* Draws one frame: sets the render state, sends the draw lists, draws the screen effects and ends the frame. */
void draw_frame(void) {
    if (D_0023BB64 != 0) {
        initialize_render_state_if_flag_clear();
        func_001B97C0();
        send_frame_draw_lists();
        func_001B28C0();
        draw_screen_effects();
        render_end();
#ifdef VERSION_F2
        func_001AC0E0();
#endif
    }
}

/* After the frame is sent */
void service_after_frame(void) {
    if (D_0023BB64 != 0) {
        service_stream_volume_ramps();
        func_001B28A0();
        copy_port0_pad_state();
        update_all_controllers();
        service_sound_bank_queue();
        func_001CF550();
    }
}

#ifdef VERSION_F2   /* the definitions below keep their File 1 names */
#undef func_001B97C0
#undef func_001B28C0
#endif

/* One frame: finish the game's work on it, wait for the last one to be drawn and flipped, then send it. */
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

/* Returns the number of vertical blanks counted so far. */
s32 read_vblank_counter(void) {
    return ps2_v_counter;
}

/* Empty function. */
void func_001B97C0(void) {
}

/* Empty function. */
void func_001B28C0(void) {
}

#ifdef NON_MATCHING /* instruction scheduling of the loads: 26 words off when built with mwcps2 3.0.3, far more with this
   file's compiler, so the function probably belongs to a 3.0.3 file */
/* Start the next frame: clear it (a full-screen sprite in the clear colour) and set the GS state. */
// src: MH1-SYM 0x0018D5F0
void flPS2DrawPreparation(void) {
    u32 p;

    flPs2DrawStart.reg[1].data = ((s64)(flWidth - 1) << 16) | ((s64)(flHeight - 1) << 48);
    flPs2DrawStart.reg[4].data =
        ((u64)((flPs2State.clearColor >> 24) & 0xFF) << 24) |
        ((u64)((flPs2State.clearColor >> 16) & 0xFF) | ((u64)((flPs2State.clearColor >> 8) & 0xFF) << 8) |
         ((u64)(flPs2State.clearColor & 0xFF) << 16)) |
        ((u64)1 << 32);
    flPs2DrawStart.reg[6].data =
        (u64)((flPs2State.offsetX + flWidth) << 4) | ((s64)((flPs2State.offsetY + flHeight) << 4) << 16);
    flPs2DrawStart.reg[7].data = flPs2State.scissor1;
    flPs2DrawStart.reg[8].data = flPs2State.scissor2;
    flPs2DrawStart.reg[5].data = (flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 16);
    flPs2DrawStart.reg[9].data = flPs2State.test[0];
    flPs2DrawStart.reg[10].data = flPs2State.test[1];
    flPs2DrawStart.reg[11].data = flPs2State.zbuf[0];
    flPs2DrawStart.reg[12].data = flPs2State.zbuf[1];
    flPs2DrawStart.reg[13].data = flPs2FBA;
    flPs2DrawStart.reg[14].data = flPs2FBA;
    p = flPS2GetSystemTmpBuff(sizeof(GsClearPacket), 16);
    flPS2_Mem_move16_16A(&flPs2DrawStart, (void *)p, sizeof(GsClearPacket) / 16);
    DmaQueue_AddChain(0, p & 0x0FFFFFFF, (u32 *)p, &flPs2VIF1Control);
}
#endif

/* Binds texture tex to entry i of render resource list n. */
void bind_render_resource_in_arrays(u32 n, s32 i, s32 tex) {
    set_clay_texture(n, i, tex);
}

/* Sets the cell width and height of the debug text, once its font exists. */
void set_debug_font_cell_width_and_height(s32 a, s32 b) {
    if (D_003065E4[0] != 0) {
        D_0029CC80[0] = a;
        D_0029CC80[1] = b;
    }
}

/* The clear colour from an RGBA word (halved channels, red and blue swapped), when D_003065E4 is set. */
void set_debug_text_color(u32 c) {
    if (D_003065E4[0] != 0) {
        D_0029CC80[5] = ((c >> 16 & 0xFF) >> 1) |
                        (((c >> 8 & 0xFF) >> 1) << 8 | ((((c >> 24) & 0x80) << 24) | (((c & 0xFF) >> 1) << 16)));
    }
}

/* Sets the position of the debug text cursor, once its font exists. */
void set_debug_text_cursor(s32 a, s32 b) {
    if (D_003065E4[0] != 0) {
        D_0029CC80[2] = a;
        D_0029CC80[3] = b;
    }
}

/* printf to the screen's debug text (append_debug_glyph_packets). */
void format_debug_text(const char *fmt, ...) {
    char buf[0x80];
    char *p;
    va_list ap;

    va_start(ap, fmt);
    p = buf;
    p += vsprintf(p, fmt, ap);
    *p = 0;
    append_debug_glyph_packets(buf);
}

/* Draws the three axes of model matrix m, scale long, in red, green and blue. */
void draw_unit_axes(u32 m, f32 scale) {
    WorldLine l;
    Mat44 world;
    u32 i;

    flSetRenderState(0x6C, 1);
    copy_scratchpad_matrix_slot(&world, 0);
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

/* Runs draw_unit_axes with 20.0f on each of the model's entries. */
void draw_actor_node_axes(DrawObjFull *o) {
    u32 i;
    u32 n = *(u16 *)((u8 *)o->model + 0x816);

    for (i = 0; i < n; i++) {
        draw_unit_axes(*(u32 *)((u8 *)o->model + i * 4 + 0x820), 20.0f);
    }
}

/* printf at (x, y) in color, in the debug text's 8x12 font (then back to 8x8 and white). */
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

/* printf at (x, y) in color in font size `size` (then back to 8x8 and white). */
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

/* printf at (x, y) in the 8x12 font, white. */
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
