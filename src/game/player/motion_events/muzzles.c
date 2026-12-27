/* BOTH GAMES | game > player > motion events > muzzles.c */
/* Where a weapon's muzzle flash sits on the bone that holds it: two angles, a height and an offset. */
#include "common.h"

typedef struct {
    f32 ry;
    f32 rx;
    f32 dy;
    f32 ofs[3];
} MuzzleDef;

MuzzleDef D_006D5C40[5] = {
    { 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f, 0.0f } },
    { 0.0f, -1.3962634f, 8.0f, { 0.0f, 0.0f, 0.0f } },
    { 0.0f, -1.1868238f, 10.0f, { 0.0f, 0.0f, 0.0f } },
    { 3.1415927f, -1.3962634f, 10.0f, { 0.0f, 0.0f, 0.0f } },
    { 0.0f, -1.3962634f, 8.0f, { 0.0f, -20.0f, 0.0f } },
};
