/* FILE 2 ONLY | include > grid_areas_and_push_f2.h */
#ifndef GRID_AREAS_AND_PUSH_F2_H
#define GRID_AREAS_AND_PUSH_F2_H

#include "common.h"
#include "trigger_zones_decls.h"

/* Its item, as far as its height. */
typedef struct {
    u8 unk0[0x204];
    f32 y;
} PlacedHeight;

/* A placed thing, as far as its areas. */
typedef struct {
    u8 unk0[0x18];
    u8 sides;           /* 0x18 */
    u8 unk19[5];
    s8 floor;           /* 0x1E */
    u8 unk1F[5];
    s8 hasSide;         /* 0x24 */
    s8 hasOwn;          /* 0x25 */
    u8 unk26[6];
    PlacedHeight *obj;      /* 0x2C */
    Aot *z0;             /* 0x30 */
    Aot *z1;             /* 0x34 */
    Aot *z2;             /* 0x38 */
    Aot *z3;             /* 0x3C */
} PlacedAreas;

/* A placed thing, as far as who pushes it. */
typedef struct {
    s8 used;            /* 0x00 */
    u8 unk1[0x17];
    u8 sides;           /* 0x18 */
    u8 busy;            /* 0x19 */
    u8 unk1A[2];
    u8 side;            /* 0x1C */
    u8 unk1D[3];
    s32 flags;          /* 0x20 */
    u8 unk24[2];
    s8 need;            /* 0x26 */
    u8 unk27;
    u8 who;             /* 0x28 */
    u8 unk29[0x17];
} PushedPiece;

extern PushedPiece gRoomObjects[];
extern s32 D_0023BE14;

void RoomObj_GetAreaCorners();
void build_room_grid_object_pair_of_offset_quads_candidate();
void build_grid_object_quad();
s32 Zone_Free();
Aot *create_active_type81_proxy();
Aot *create_active_type82_proxy();
Aot *create_active_type83_proxy();
s32 is_session_submode_1_or_2(void);

void Grid_RefreshAreas(PlacedAreas *s);
s8 Grid_MayPushFromSide(u8 n, u16 yaw, u8 who);

#endif
