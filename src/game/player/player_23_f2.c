/* FILE 2 ONLY | game > player > player_23_f2.c */
/* File 2 game overlay: drawing queued effect resources. File 1's functions, at File 2's offsets and ids. */
#include "scene.h"

typedef struct Obj250L Obj250L;
#include "effect.h"
s32 func_00620530(Obj250L *p);

/* Returns the first nonzero entry of an actor's motion variant list, or the entry read last. */

/* The scalar this update ramps, and the texture sheet it steps. */
typedef struct {
    u8 pad0[0x214];
    f32 ramp;           /* 0x214 */
} RampFx;

typedef struct {
    u8 pad0[0x10];
    s8 cols;            /* 0x10 */
    s8 rows;            /* 0x11 */
    s16 delay;          /* 0x12 */
    s16 interval;       /* 0x14 */
} SheetGrid;

extern u8 D_23A7FB[4];
void advance_uv_grid(void *owner, void *grid);
void initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(Obj250L *p, void *scratch);

/* Update of a delayed effect: a scalar ramps from 0 to 1 over 60 frames after a variant-set delay, while a 2 by 4 texture sheet steps. Stage 2 ends the effect. */
void apply_variant_delayed_render_scalar_ramp_and_two_by_four_uv_sequence(Obj250L *p, SheetGrid *g) {
    s16 age;
    s16 life;

    switch (p->unk8[0]) {
    case 0:
        initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(p, g);
        p->flags |= 0x240;
        p->unkE = p->unk4 * 200;
        g->cols = 2;
        g->rows = 4;
        g->interval = 2;
        g->delay = D_23A7FB[p->unk4];
    case 1:
        life = p->unkE;
        age = p->unkC;
        if (age <= life - 1) {
            ((RampFx *)p)->ramp = 0.0f;
        } else if (age <= life + 0x3C) {
            ((RampFx *)p)->ramp = 256.0f * (f32)(age - life) / 60.0f / 256.0f;
        } else {
            ((RampFx *)p)->ramp = 1.0f;
        }
        if (p->unkC < 0x4B1) {
            p->unkC++;
        }
        advance_uv_grid(p, g);
        break;
    case 2:
        p->unk8[0]++;
        p->unk1 = 0;
        break;
    case 3:
    default:
        func_00620530(p);
        break;
    }
}
