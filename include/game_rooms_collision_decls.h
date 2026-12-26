#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_rooms_collision_decls.h */
#ifndef GAME_ROOMS_COLLISION_DECLS_H
#define GAME_ROOMS_COLLISION_DECLS_H

#include "common.h"

s32 Coll_AddObjectTriangle(f32 *a, f32 *b, f32 *c, f32 *n);
f32 Coll_FindFloor(const f32 *p, f32 *normal, f32 *m, u8 *kind, s32 want, u8 *sub, u16 *id, u8 doMtx);
s32 Coll_InfoAsWantBits(u32 info);
s32 get_collision_header_two_bits(u32 header);
s32 Polygon_ContainsPoint();
void Vec3_ZeroTinyParts(Vec3 *out, Vec3 *v);
s32 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

#endif
#else
/* BOTH GAMES | include > game_rooms_collision_decls.h */
#ifndef GAME_ROOMS_COLLISION_DECLS_H
#define GAME_ROOMS_COLLISION_DECLS_H

#include "common.h"

s32 Coll_AddObjectTriangle(f32 *a, f32 *b, f32 *c, f32 *n);
f32 Coll_FindFloor(const f32 *p, f32 *normal, f32 *m, u8 *kind, s32 want, u8 *sub, u16 *id, u8 doMtx);
s32 convert_collision_header_to_type_bit(u32 info);
s32 func_005F3370(u32 header);
s32 Polygon_ContainsPoint();
void Vec3_ZeroTinyParts(Vec3 *out, Vec3 *v);
s32 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

#endif
#endif
