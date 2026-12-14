/* GAME.BIN: probing surfaces and comparing the slope ahead with an actor's heading. */

#include "common.h"
#include "thing.h"
#include "object.h"

void flmatInit(f32 *m);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void func_003404F0(f32 *out, f32 *a, f32 *b);
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out);
void Coll_PutOnFloor(const f32 *p, f32 *m, s32 want);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
u32 flConvertRtoS(f32 rad);
f32 atan2_float_tail_adapter(f32 y, f32 x);
f32 flAbs(f32 x);
extern f32 D_00239CE4;
extern u16 D_0023A8E8[2];

/* Compare the slope ahead with the actor's heading. Return 0xFF if there is no kind-1 floor. */
u8 classify_actor_yaw_relative_to_queried_surface_up_axis_projection_candidate(DrawObjFull *o) {
    f32 n[4];
    f32 p[4];
    f32 m[16];
    f32 v[3];
    u32 i;
    s32 d;
    u8 r = 0xFF;

    if (Char_IsFloorKind1Ahead(o, p) == 1) {
        Coll_PutOnFloor(p, m, 0xFF);
        v[1] = 1.0f;
        v[0] = 0.0f;
        v[2] = 0.0f;
        flvecApplyMat33(n, v, m);
        if (n[0] == 0.0f) {
            n[0] = D_00239CE4;
        }
        d = (s16)flAbs((s16)(o->unk92 - (s16)flConvertRtoS(atan2_float_tail_adapter(n[0], n[2])))) & 0xFFFF;
        for (i = 0; i < 2; i++) {
            if (d < D_0023A8E8[i]) {
                break;
            }
        }
        switch (i) {
        case 0:
            r = 2;
            break;
        case 1:
            r = 0;
            break;
        case 2:
            r = 1;
            break;
        }
    }
    return r;
}

void func_00340210(s32 x, s32 y, s32 z, f32 *m);
typedef struct {
    f32 v[3];
} V3F;

/* Return the contact point and normal when the ray hits a flagged surface. */
s32 trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate(Thing *t, Vec3 *point, Vec3 *normal, s16 pitch, f32 len) {
    f32 m[16];
    s32 kind;
    V3F hit;
    V3F dir;
    Vec3 end;
    s16 yaw = t->rot[0];
    s16 tilt = t->rot[1] + pitch;

    dir.v[2] = len;
    dir.v[1] = 0.0f;
    dir.v[0] = 0.0f;
    flmatInit(m);
    func_00340210(yaw, tilt, 0, m);
    flvecApplyMat33(&end.x, dir.v, m);
    func_003404F0(&end.x, &end.x, t->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(t->pos, &end.x, hit.v, dir.v, 0x20FFFF, 0, &kind) != 0) {
        if ((kind & 0xFF) != 2 && (kind & 0x100000)) {
            *(V3F *)point = dir;
            *(V3F *)normal = hit;
            return 1;
        }
    }
    return 0;
}
