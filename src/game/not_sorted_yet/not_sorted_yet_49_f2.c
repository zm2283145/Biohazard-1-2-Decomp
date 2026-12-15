/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_49_f2.c */
/* File 2 game overlay: an enemy's forward probe and displacement. File 1's matched code, at File 2's addresses, offsets and ids. */
#include "object.h"
#include "vu0.h"
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void func_3404F0(f32 *out, f32 *a, f32 *b);

/* Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus yawOffset, against the room; when it hits, returns 1 with the surface normal in `normal` and the hit point in `hit`. */
s32 func_005BA430(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length) {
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
    func_00340210((s16)pitch, (s16)yaw, 0, &m);
    flvecApplyMat33(end, forward, m.m[0]);
    func_3404F0(end, end, o->unk38);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->unk38, end, point, forward, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)forward;
        *(Vec3 *)hit = *(Vec3 *)point;
        return 1;
    }
    return 0;
}
