// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_lean_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's alpha hunter: how it lies on uneven ground. */

#include "common.h"
#include "alpha_hunter_lean_f2.h"

/* Turns angle `f` of the hunter's work to `ang`, 0x200 a frame, or at once.
   File 2 only. */
#define EASE(f, ang)                                                           \
    if (snap != 0) {                                                           \
        (f) = ang;                                                   \
    } else if (ang < 0) {                                                      \
        (f) -= 0x200;                                                \
        if ((f) < ang) {                                             \
            (f) = ang;                                               \
        }                                                                      \
    } else if (ang > 0) {                                                      \
        (f) += 0x200;                                                \
        if ((f) > ang) {                                             \
            (f) = ang;                                               \
        }                                                                      \
    } else {                                                                   \
        (f) = 0;                                                     \
    }

/* Leans two parts of it with the floor under them, some way each frame, or at once with `snap`; `from` tells which way
   it lies.
   Runs when AlphaHunter_KnockBackStepF2, AlphaHunter_KnockedDownF2, AlphaHunter_LieDownPosture1F2 and 3 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void AlphaHunter_LeanWithFloor(Thing *o, s8 from, s32 snap) {
    Vec3 a;
    Vec3 b;
    s16 angA[3];
    s16 angB[3];
    FloorKept floor;

    floor = *(FloorKept *)&o->floorY;
    a = *(Vec3 *)((PartsModel *)o->model)->part[11]->m[3];
    a.y += 200.0f;
    Char_FindFloor((Actor *)o, (f32 *)&a, 1);
    if (o->floorKind != 1) {
        Char_FindFloor((Actor *)o, (f32 *)&a, 0xFF);
    }
    a.y = o->floorY;
    b = *(Vec3 *)((PartsModel *)o->model)->part[23]->m[3];
    b.y += 200.0f;
    Char_FindFloor((Actor *)o, (f32 *)&b, 1);
    if (o->floorKind != 1) {
        Char_FindFloor((Actor *)o, (f32 *)&b, 0xFF);
    }
    b.y = o->floorY;
    *(FloorKept *)&o->floorY = floor;
    if (from == 0) {
        Geom_PitchAndHeadingTo(angA, (f32 *)&a, o->pos);
        Geom_PitchAndHeadingTo(angB, o->pos, (f32 *)&b);
    } else {
        Geom_PitchAndHeadingTo(angA, o->pos, (f32 *)&a);
        Geom_PitchAndHeadingTo(angB, (f32 *)&b, o->pos);
    }
    EASE(D_0024B10C->a, angA[0])
    EASE(D_0024B10C->b, angB[0])
}
