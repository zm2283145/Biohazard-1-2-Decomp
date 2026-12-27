#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > hit_leave_mark_behind_f2.h */
#ifndef HIT_LEAVE_MARK_BEHIND_F2_H
#define HIT_LEAVE_MARK_BEHIND_F2_H

#include "common.h"
#include "object.h"
#include "effect.h"
#include "vu0.h"

extern s16 D_0023BDC0;
extern u8 D_00363950[];

Obj250L *Effect_AllocForId(s16 id);
s16 Effect_FindModelIndex();
f32 flConvertStoR(u32 a);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
u16 random_number(s32 n);
u8 trace_contact_surface(f32 *a, f32 *b, f32 *hit, Mat44 *m);
s32 Grid_FirstTriangleHit();
void Actor_DrawByKind(void *obj);
void tick_surface_mark(Obj250L *e);
void Coll_PutOnFloor(const f32 *p, f32 *out, s32 want);
u16 get_yaw_between_points(const f32 *from, const f32 *to);
f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);

void Hit_LeaveMarkBehind(f32 *pos, f32 *dir);

#endif
#endif
