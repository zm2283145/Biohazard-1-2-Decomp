/* BOTH GAMES | engine > starting up > misc2.c */
/* Opening and closing the frame's drawing and other small engine steps. */
#include "system.h"
#include "options.h"

extern s32 gRenderPassOpen;      /* drawing open */
s32 flBeginRender(void);
s32 flEndRender(void);

void service_sound_bank_load_phases(void);
s32 Render_ApplyState(u8 cmd, u32 arg);
extern u32 D_002167F0[];    /* blend flags of each source factor */
extern u32 D_00216820[];    /* and of each destination factor */
void update_movie(void);     /* SUBMAIN.BIN */
void decode_effect_movie_picture(void);
void update_player_ctrls(void);
void repeat_menu_directions(void *pad);
void build_menu_input_snapshot(void);
extern u8 gCtrl[], D_00306500[], D_00306530[], D_00306560[];

u32 D_002167F0[12] = {
    0x00000000u, 0x00000001u, 0x00000004u, 0x00000005u, 0x00000002u, 0x00000003u,
    0x00000008u, 0x00000009u, 0x00000006u, 0x00000007u, 0x00000000u, 0x00000000u,
};

u32 D_00216820[12] = {
    0x00000000u, 0x00000010u, 0x00000040u, 0x00000050u, 0x00000020u, 0x00000030u,
    0x00000080u, 0x00000090u, 0x00000060u, 0x00000070u, 0x00000000u, 0x00000000u,
};

/* Starts a render pass unless one is already open.
   Both games. */
void begin_render_pass_once(void) {
    if (gRenderPassOpen == 0) {
        flBeginRender();
        gRenderPassOpen++;
    }
}

/* Ends rendering when a render pass is open and counts it down.
   Both games. */
void end_render_pass(void) {
    if (gRenderPassOpen != 0) {
        flEndRender();
        gRenderPassOpen--;
    }
}

/* flBeginRender: Capcom's low-level library, begin render.
   Marks the start of a render pass.
   Both games. */
// src: MH1 0x00177540
s32 flBeginRender(void) {
    flPs2State.bufState = 1;
    return 1;
}

/* flEndRender: Capcom's low-level library, end render.
   Marks the end of a render pass.
   Both games. */
// src: MH1 0x00177550
s32 flEndRender(void) {
    flPs2State.bufState = 2;
    return 1;
}

/* Returns 0.
   Both games. */
s32 disabled_feature_query_zero(void) {
    return 0;
}

/* Runs the sound bank loading steps for this frame.
   File 1 only. */
void service_sound_bank_queue(void) {
    service_sound_bank_load_phases();
}

/* flSetRenderState: Capcom's low-level library, set render state.
   Sets render state cmd to the given value.
   Both games. */
void flSetRenderState(s32 cmd, u32 arg) {
    Render_ApplyState(cmd, arg);
}

/* Sets how drawing blends with the picture: source factor a, destination factor b; the options keep both.
   Both games. */
void set_blend_mode(s32 a, s32 b) {
    gOptions.unk40[0] = a;
    gOptions.unk40[1] = b;
    flSetRenderState(0x5E, D_002167F0[a] | D_00216820[b]);
}

/* Decodes the next movie picture through whichever movie player is active.
   File 1 only. */
void func_001CF550(void) {
    if (gOptions.unk15 == 1) {
        update_movie();
    } else {
        decode_effect_movie_picture();
    }
}

/* Updates the player and menu controllers for this frame, including the repeat of held menu directions.
   Both games. */
void update_all_controllers(void) {
    update_player_ctrls();
    repeat_menu_directions(gCtrl);
    repeat_menu_directions(D_00306500);
    repeat_menu_directions(D_00306530);
    repeat_menu_directions(D_00306560);
    build_menu_input_snapshot();
}
