// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > weapons > hit_leave_mark_behind_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* The mark a hit leaves behind in File 2. */

#include "common.h"
#include "hit_leave_mark_behind_f2.h"

/* Leaves a mark on the wall behind the one who was hit, or on the floor when there is no wall within 300 units.
   File 2 only. */
void Hit_LeaveMarkBehind(f32 *pos, f32 *dir) {
    u8 k;
    s32 floor;
    Vec3 hit;
    Vec3 v;
    Vec3 w;
    Vec3 a;
    Vec3 d;
    Vec3 off;
    Mat44 m;
    Obj250L *e;
    s32 id;
    s32 kind;
    f32 s;
    f32 c;

    if (D_0023BDC0 < 16) {
        return;
    }
    a = *(Vec3 *)pos;
    d = *(Vec3 *)dir;
    v.x = 300.0f * d.x;
    v.y = 300.0f * d.y;
    v.z = 300.0f * d.z;
    d.x = v.x + a.x;
    d.y = v.y + a.y;
    d.z = v.z + a.z;
    kind = trace_contact_surface(&a.x, &d.x, &hit.x, &m);
    if (kind == 0) {
        ((f32 *)&v)[0] = 0.0f;
        ((f32 *)&v)[1] = -1.0f;
        ((f32 *)&v)[2] = 0.0f;
        w.x = 300.0f * v.x;
        w.y = 300.0f * v.y;
        w.z = 300.0f * v.z;
        a.x = w.x + d.x;
        a.y = w.y + d.y;
        a.z = w.z + d.z;
        if (Grid_FirstTriangleHit(&d, &a, &hit, &w, 0, 0, &floor)) {
            flmatInit(&m);
            Coll_PutOnFloor(&v.x, (f32 *)&m, 0xFF);
            flmatSetTrans(&m, 0.0f, 0.0f, 0.0f);
            kind = 2;
        } else {
            return;
        }
    }
    if (kind == 1) {
        id = 3;
    } else {
        d = hit;
        id = 4;
        ((f32 *)&d)[1] += 100.0f;
        Coll_GetFloorHeight(&d.x, &k, 0x81);
        if (k == 0x81) {
            return;
        }
    }
    if ((e = Effect_AllocForId(id)) == NULL) {
        return;
    }
    e->active = 1;
    e->kind = 8;
    e->unk4 = kind;
    e->update = tick_surface_mark;
    e->draw = Actor_DrawByKind;
    e->id = id;
    e->unk23A = Effect_FindModelIndex(id);
    e->unk30 = 0;
    e->unk1F4 = D_00363950;
    s = Angle_Sin16(random_number(1));
    c = Angle_Cos16(random_number(1));
    if (kind == 2) {
        flmatInit(&m);
        flmatRotY33(&m, flConvertStoR(get_yaw_between_points(&hit.x, pos)));
        hit.x += 50.0f * c;
        hit.z += 50.0f * s;
    } else {
        e->unk_94 = random_number(1);
        off.x = 10.0f * c;
        off.y = 0.0f;
        off.z = 1.0f;
        flvecApplyMat33_2(&off, &m);
        hit.x -= off.x;
        hit.y += 10.0f * s;
        hit.z += off.z;
    }
    flmatCopy(&e->mtxCopy, &m);
    flmatSetTrans(&e->mtxCopy, hit.x, hit.y, hit.z);
    e->mtx = &e->mtxCopy;
    e->flags = 0x18193;
}
