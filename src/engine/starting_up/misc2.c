/* BOTH GAMES | engine > starting up > misc2.c */
/* Opening and closing the frame's drawing and other small engine steps. */
#include "system.h"
#include "options.h"

extern s32 D_0023BB80;      /* drawing open */
s32 flBeginRender(void);
s32 flEndRender(void);

void service_sound_bank_load_phases(void);
s32 func_00195970(u8 cmd, u32 arg);
extern u32 D_002167F0[];    /* blend flags of each source factor */
extern u32 D_00216820[];    /* and of each destination factor */
void func_349EC0(void);     /* SUBMAIN.BIN */
void func_001CF840(void);
void func_001AF820(void);
void repeat_menu_directions(void *pad);
void build_menu_input_snapshot(void);
extern u8 D_003064D0[], D_00306500[], D_00306530[], D_00306560[];

/* Starts a render pass unless one is already open. */
void initialize_render_state_if_flag_clear(void) {
    if (D_0023BB80 == 0) {
        flBeginRender();
        D_0023BB80++;
    }
}

/* Ends rendering when a render pass is open and counts it down. */
void render_end(void) {
    if (D_0023BB80 != 0) {
        flEndRender();
        D_0023BB80--;
    }
}

/* Marks the start of a render pass. */
// src: MH1 0x00177540
s32 flBeginRender(void) {
    flPs2State.bufState = 1;
    return 1;
}

/* Marks the end of a render pass. */
// src: MH1 0x00177550
s32 flEndRender(void) {
    flPs2State.bufState = 2;
    return 1;
}

/* Returns 0. */
s32 disabled_feature_query_zero(void) {
    return 0;
}

/* Runs the sound bank loading steps for this frame. */
void service_sound_bank_queue(void) {
    service_sound_bank_load_phases();
}

/* Sets render state cmd to the given value. */
void flSetRenderState(s32 cmd, u32 arg) {
    func_00195970(cmd, arg);
}

/* Sets how drawing blends with the picture: source factor a, destination factor b; the options keep both. */
void publish_combined_render_mode(s32 a, s32 b) {
    D_00306590.unk40[0] = a;
    D_00306590.unk40[1] = b;
    flSetRenderState(0x5E, D_002167F0[a] | D_00216820[b]);
}

/* Decodes the next movie picture through whichever movie player is active. */
void func_001CF550(void) {
    if (D_00306590.unk15 == 1) {
        func_349EC0();
    } else {
        func_001CF840();
    }
}

/* Updates the player and menu controllers for this frame, including the repeat of held menu directions. */
void update_all_controllers(void) {
    func_001AF820();
    repeat_menu_directions(D_003064D0);
    repeat_menu_directions(D_00306500);
    repeat_menu_directions(D_00306530);
    repeat_menu_directions(D_00306560);
    build_menu_input_snapshot();
}
