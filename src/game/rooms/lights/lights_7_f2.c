/* FILE 2 ONLY | game > rooms > lights > lights_7_f2.c */
/* GAME.BIN, File 2 only: functions that File 1 has once, and File 2 has again at other
   addresses (same code, other data addresses). */

#include "common.h"
#include "ver.h"
#include "options.h"

typedef struct {
    f32 color[4];
    f32 unk10[4];
    f32 pos[3];
    f32 range;
    f32 reach;
} LightDef;
void *create_callback_task(void *owner, void *fn);
s32 allocate_lighting_primary_record(LightDef *def, u8 group, u8 kind);
s32 allocate_lighting_auxiliary_record(LightDef *def, u8 group);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);
void func_005A8F20(void);
s32 disabled_feature_query_zero(s32 id);

LightDef D_0072D9C0 = {
    {1.0f, 1.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, 0.01f, 200.0f,
};

/* Creates the white transient light at pos from the preset at D_0072D9C0, unless feature 0xAE is switched off.
   File 2 only. */
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos) {
    LightDef l = D_0072D9C0;
    u8 *task;
    u8 sub;

    if (disabled_feature_query_zero(0xAE) != 0) {
        return;
    }
    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, func_005A8F20)) != NULL) {
        query_floor_height_and_return_class_with_local_scratch_candidate(pos, &sub, 0xFF);
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, sub, 0);
        *(s32 *)(task + 0x24) = allocate_lighting_auxiliary_record(&l, sub);
    }
}
