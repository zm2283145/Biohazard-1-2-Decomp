// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawn_at_muzzle_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* What File 2 shows at a weapon's muzzle. */

#include "common.h"
#include "effect_spawn_at_muzzle_f2.h"

Vec3 D_00719A28 = {0.0f, 0.0f, -106.362f};

ThreeTints D_00719A40 = {
    {{{0.6f, 0.7f, 1.0f}}, {{1.0f, 0.7f, 0.7f}}, {{0.8f, 1.0f, 0.7f}}},
};

/* Makes the effect of a weapon at its muzzle, by `kind`: smoke, fire, a held spray or a tinted flash.
   File 2 only. */
void Effect_SpawnAtMuzzle(ActorF2 *o, Mat44 *m, Vec3 *at, u32 kind) {
    Vec3 mouth = D_00719A28;
    ThreeTints tint = D_00719A40;
    Mat44 turned;
    Obj250L *p;
    s32 which;

    switch (kind) {
    case 5:
        if (o->timer0 != 0) {
            which = 0x13;
            break;
        }
    case 0:
        which = 0xA;
        break;
    case 1:
        which = 0xC;
        break;
    case 2:
        which = 0xB;
        break;
    case 3:
        Effect_SpawnHeldSpray(o, m, at, 0, 0);
        return;
    case 7:
        Effect_SpawnHeldSpray(o, m, at, 4, 0);
        return;
    case 6:
        flmatInit(&turned);
        Mtx_SetAngles(0, 0x8000, 0, &turned);
        flmatMul33_2(&turned, m);
        flvecApplyMat33_2(&mouth, m);
        mouth.x += at->x;
        mouth.y += at->y;
        mouth.z += at->z;
        Effect_SpawnStandard(&turned, &mouth, 1, 0xE, -1, 0x1A193);
    case 4:
        which = 0xE;
        break;
    case 12:
        which = 0xF;
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        p = Effect_SpawnStandard(m, at, 0, 0x11, 0, 0x1A193);
        if (p != NULL && kind != 8) {
            s32 n = kind - 9;

            Effect_SetTint(p, tint.v[n].v[0], tint.v[n].v[1], tint.v[n].v[2]);
        }
    default:
        return;
    }
    Effect_SpawnStandard(m, at, 1, which, -1, 0x1A193);
}
