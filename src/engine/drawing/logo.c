/* BOTH GAMES | engine > drawing > logo.c */
/* The boot logos: full-screen pictures from demo_com.tex (texture ids 1-3). */
#include "common.h"
#include "sprite2d.h"

extern Sprite2D D_00217340[2];  /* 512 wide (logo 1) and 640 wide (logos 2, 3) */

s32 rescache_lookup_current(s32 id);
void initialize_render_state_if_flag_clear(void);
void flSetRenderState(s32 cmd, u32 arg);
void publish_combined_render_mode(s32 a, s32 b);
s32 admit_texture_palette_residency(s32 n, s32 *handles);
s32 emit_textured_sprite_from_desc(Sprite2D *s);

#ifdef VERSION_F2
#define D_00216880 f2_D_0021BFA0
s32 flPS2DmaWait(void);
#endif
extern Sprite2D D_00216880;
extern Sprite2D D_002168A0;     /* the same picture and place again */
void func_001B9140(s32 a);

/* Draws boot logo 1, 2 or 3 over the screen. */
void draw_transition_panel(s32 logo) {
    s32 tex;
    s32 wide = logo >= 2;

    tex = rescache_lookup_current(logo);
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
        emit_textured_sprite_from_desc(&D_00217340[wide]);
    }
}

/* The "now loading" picture (texture 0, a 256x128 sprite at 368,320) drawn for 3 frames. */
void draw_status_sprite_three_passes(void) {
    s32 tex;
    s32 i;

    tex = rescache_lookup_current(0);
    if (tex != 0) {
#ifdef VERSION_F2
        flPS2DmaWait();
#endif
        for (i = 0; i < 3; i++) {
            func_001B9140(1);
            publish_combined_render_mode(4, 5);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            admit_texture_palette_residency(1, &tex);
            flSetRenderState(4, tex);
            emit_textured_sprite_from_desc(&D_00216880);
        }
    }
}

/* Draws the "now loading" picture (texture 0) into the frame being built. */
void draw_status_sprite(void) {
    s32 tex = rescache_lookup_current(0);

    if (tex != 0) {
        publish_combined_render_mode(4, 5);
        flSetRenderState(0x63, 0x10000);
        flSetRenderState(0x6C, 0);
        admit_texture_palette_residency(1, &tex);
        flSetRenderState(4, tex);
        emit_textured_sprite_from_desc(&D_002168A0);
    }
}
