// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_41_slope_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 41: how its body lies on a slope. */

#include "common.h"
#include "enemy_type_41_slope_f2.h"

/* Works out how its front and its rear are to lean from the floor `ahead` of it and `behind` it; `back` when it goes

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x78]; Vec3 v; } f_D_0076AEB8;
    struct { u8 _pad[0x88]; Vec3 v; } f_D_0076AEC8;
    struct { u8 _pad[0x98]; Vec3 v; } f_D_0076AED8;
    struct { u8 _pad[0xA8]; Vec3 v; } f_D_0076AEE8;
} D_0076AE40;
#undef D_0076AEB8
#define D_0076AEB8 (D_0076AE40.f_D_0076AEB8.v)
#undef D_0076AEC8
#define D_0076AEC8 (D_0076AE40.f_D_0076AEC8.v)
#undef D_0076AED8
#define D_0076AED8 (D_0076AE40.f_D_0076AED8.v)
#undef D_0076AEE8
#define D_0076AEE8 (D_0076AE40.f_D_0076AEE8.v)
   backwards.
   @bug: both leans go a step towards where they are to be and are then set to it at once, so `step` changes nothing.
   Runs when Enemy41_StepDie calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_TiltToFloor(ActorF2 *o, s8 back, s16 step, f32 ahead, f32 behind) {
    Enemy41Slope *w = (Enemy41Slope *)o;
    Vec3 a;
    Vec3 b;
    s16 angA[3];
    s16 angB[3];
    Vec3 v;
    s16 old;
    u8 here;
    u8 front;
    u8 rear;
    f32 swap;

    old = o->floorY;
    if (back) {
        swap = ahead;
        ahead = behind;
        behind = swap;
    }
    Char_FindFloor((Actor *)o, o->pos, 1);
    here = o->floorKind;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = ahead;
    Thing_RotateVector(o, &v, &D_0076AEB8);
    D_0076AEE8.x = o->pos[0] + D_0076AEB8.x;
    D_0076AEE8.y = o->pos[1];
    D_0076AEE8.z = o->pos[2] + D_0076AEB8.z;
    Char_FindFloor((Actor *)o, &D_0076AEE8.x, 1);
    front = o->floorKind;
    if (front != 1) {
        Char_FindFloor((Actor *)o, &D_0076AEE8.x, 0xFF);
    }
    D_0076AEE8.y = o->floorY;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = behind;
    Thing_RotateVector(o, &v, &D_0076AEB8);
    D_0076AED8.x = o->pos[0] + D_0076AEB8.x;
    D_0076AED8.y = o->pos[1];
    D_0076AED8.z = o->pos[2] + D_0076AEB8.z;
    Char_FindFloor((Actor *)o, &D_0076AED8.x, 1);
    rear = o->floorKind;
    if (rear != 1) {
        Char_FindFloor((Actor *)o, &D_0076AED8.x, 0xFF);
    }
    D_0076AED8.y = o->floorY;
    if (front != 1 && rear != 1) {
        w->slope = 0;
    } else {
        if (D_0076AEE8.y < D_0076AED8.y) {
            w->slope = -1;
        } else {
            w->slope = 1;
        }
        if (back) {
            if (w->slope == -1) {
                w->slope = 1;
            } else {
                w->slope = -1;
            }
        }
    }
    if (w->slope == -1) {
        D_0076AEC8 = *(Vec3 *)o->pos;
        a = D_0076AEE8;
        if (front == 1 || here == 1) {
            a.y += 30.0f;
            Geom_PitchAndHeadingTo(angA, &a.x, &D_0076AEC8.x);
        } else {
            angA[0] = 0;
        }
        b = D_0076AED8;
        if (rear == 1 || here == 1) {
            b.y += 50.0f;
        }
        Geom_PitchAndHeadingTo(angB, &b.x, &D_0076AEC8.x);
        if (back) {
            angA[0] += 0x3000;
            angB[0] += 0x5000;
        }
    } else {
        D_0076AEC8 = *(Vec3 *)o->pos;
        a = D_0076AEE8;
        if (front != 1 && here != 1) {
            angA[0] = 0;
        } else {
            if (back == 0) {
                a.y += 80.0f;
            } else {
                a.y += 120.0f;
            }
            Geom_PitchAndHeadingTo(angA, &a.x, &D_0076AEC8.x);
        }
        b = D_0076AED8;
        if (rear != 1 || here != 1) {
            angB[0] = 0;
        } else {
            if (back == 0) {
                b.y -= 70.0f;
            } else {
                b.y -= 100.0f;
            }
            Geom_PitchAndHeadingTo(angB, &b.x, &D_0076AEC8.x);
            if (back) {
                angA[0] -= 0x1000;
                angB[0] += 0x1000;
            } else {
                angB[0] += -0x8000;
            }
        }
    }
    if (angA[0] < 0) {
        w->front -= step;
        if (angA[0] > w->front) {
            w->front = angA[0];
        }
    } else if (angA[0] > 0) {
        w->front += step;
        if (w->front > angA[0]) {
            w->front = angA[0];
        }
    } else {
        w->front = 0;
    }
    if (angB[0] < 0) {
        w->rear -= step;
        if (angB[0] > w->rear) {
            w->rear = angB[0];
        }
    } else if (angB[0] > 0) {
        w->rear += step;
        if (w->rear > angB[0]) {
            w->rear = angB[0];
        }
    } else {
        w->rear = 0;
    }
    w->front = angA[0];
    w->rear = angB[0];
    o->floorY = old;
}
