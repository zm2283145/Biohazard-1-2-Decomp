/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_49_f2.c */
/* File 2 code that has no folder of its own yet: the crow's forward probe against the room. */
#include "object.h"
#include "vu0.h"
void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void func_3404F0(f32 *out, f32 *a, f32 *b);

/* Casts a segment of the given length forward from the crow, turned by its pitch and by its heading plus an offset,
   against the room. On a hit it returns 1 with the hit point and the surface's normal.
   File 2 only. */
s32 Crow_ProbeForward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length) {
    s32 kind;
    f32 point[3];
    f32 forward[3];
    f32 end[3];
    Mat44 m;
    s16 pitch = o->unk90;
    s16 yaw = o->unk92 + yawOffset;

    forward[2] = length;
    forward[1] = 0;
    forward[0] = 0;
    flmatInit(m.m[0]);
    Mtx_RotAngles((s16)pitch, (s16)yaw, 0, &m);
    flvecApplyMat33(end, forward, m.m[0]);
    func_3404F0(end, end, o->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->pos, end, point,
            forward, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)forward;
        *(Vec3 *)hit = *(Vec3 *)point;
        return 1;
    }
    return 0;
}
