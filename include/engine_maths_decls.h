#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > engine_maths_decls.h */
#ifndef ENGINE_MATHS_DECLS_H
#define ENGINE_MATHS_DECLS_H

#include "common.h"

s16 Angle_GetTurnStep(u16 from, u16 to, s16 n);
s32 Angle_TurnToward(s16 *cur, s16 to, s16 step);
s32 Camera_IsPointOnScreen(const f32 *pos);
void EffectMovie_Request(s32 id);
void EffectMovie_StartRequested(void);
s16 Effect_FindModelIndex(s16 id);
f32 Math_EaseBetween(f32 a, f32 b, f32 t, f32 k);
void Mtx_MakeFacing(const f32 *up, const f32 *from, const f32 *to, f32 *m);
u8 NormalClipCheckF3(const f32 *a, const f32 *b, const f32 *c, const f32 *p);
s32 Polygon_ContainsPoint(const f32 (*poly)[2], const f32 *p, s32 n);
s32 Polygon_ContainsPointInt(s32 (*pts)[2], const s32 *p, s32 n);
s32 Polygon_IsPointInsideOrNear(s32 (*pts)[2], const s32 *p, f32 r, s32 n);
void bezier_point_xyz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);
void draw_message_screen(void);
void find_nearest_point_on_line_3d(const f32 *a, const f32 *b, const f32 *p, f32 *out);
f32 flFraction(f32 x);
f32 flSin(f32 x);
void flmatScaleVector33(f32 *m, const f32 *scale);
void Geom_UseMovieTexture(void);
s16 RoomModel_FindRoot(s16 id);
u16 get_matrix_yaw(const f32 *m);
u16 get_pitch_between_points(const f32 *a, const f32 *b);
s32 get_triangle_normal(const f32 *a, const f32 *b, const f32 *c, f32 *out);
u8 * plBMPGetPixelAddressFromImage(u8 *bmp);
void pull_point_into_positive_xz(const f32 *a, f32 *b);
f32 truncate_float(f32 x);

#endif
#else
/* BOTH GAMES | include > engine_maths_decls.h */
#ifndef ENGINE_MATHS_DECLS_H
#define ENGINE_MATHS_DECLS_H

#include "common.h"

s16 Angle_GetTurnStep(u16 from, u16 to, s16 n);
s32 Angle_TurnToward(s16 *cur, s16 to, s16 step);
s32 Camera_IsPointOnScreen(const f32 *pos);
void EffectMovie_Request(s32 id);
void EffectMovie_StartRequested(void);
s16 Effect_FindModelIndex(s16 id);
f32 Math_EaseBetween(f32 a, f32 b, f32 t, f32 k);
void Mtx_MakeFacing(const f32 *up, const f32 *from, const f32 *to, f32 *m);
u8 NormalClipCheckF3(const f32 *a, const f32 *b, const f32 *c, const f32 *p);
s32 Polygon_ContainsPoint(const f32 (*poly)[2], const f32 *p, s32 n);
s32 Polygon_ContainsPointInt(s32 (*pts)[2], const s32 *p, s32 n);
s32 Polygon_IsPointInsideOrNear(s32 (*pts)[2], const s32 *p, f32 r, s32 n);
void bezier_point_xyz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);
void draw_message_screen(void);
void find_nearest_point_on_line_3d(const f32 *a, const f32 *b, const f32 *p, f32 *out);
f32 flFraction(f32 x);
f32 flSin(f32 x);
void flmatScaleVector33(f32 *m, const f32 *scale);
void func_003419E0(void);
s16 RoomModel_FindRoot(s16 id);
u16 get_matrix_yaw(const f32 *m);
u16 get_pitch_between_points(const f32 *a, const f32 *b);
s32 get_triangle_normal(const f32 *a, const f32 *b, const f32 *c, f32 *out);
u8 * plBMPGetPixelAddressFromImage(u8 *bmp);
void pull_point_into_positive_xz(const f32 *a, f32 *b);
f32 truncate_float(f32 x);

#endif
#endif
