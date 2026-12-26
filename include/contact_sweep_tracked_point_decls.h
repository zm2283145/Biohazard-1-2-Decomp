/* BOTH GAMES | include > contact_sweep_tracked_point_decls.h */
#ifndef CONTACT_SWEEP_TRACKED_POINT_DECLS_H
#define CONTACT_SWEEP_TRACKED_POINT_DECLS_H

#include "common.h"
#include "contact_sweep_types.h"
#include "thing.h"
#include "contact_basis.h"




/* A segment of a character's hit shape with a margin: as SegDef, with the margin before the length. */
typedef struct {
    f32 from[3];        /* 0x00 */
    f32 dir[3];         /* 0x0C */
    u16 margin;         /* 0x18: how far from the characters the segment counts as touching */
    u16 len;            /* 0x1A */
    u16 bone;           /* 0x1C */
} SegMarginDef;

typedef struct {
    s32 kind;           /* 0x00 */
    SegMarginDef *seg;  /* 0x04 */
} SegMarginHolder;

extern Vec3 D_006D5508;

extern u8 D_4747C1[];

void pull_point_into_positive_xz(const f32 *a, f32 *b);

#endif
