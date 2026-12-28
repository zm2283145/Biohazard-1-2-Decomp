// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawn_burst_around_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* A handful of pieces that fly about a spot in File 2. */

#include "common.h"
#include "effect_spawn_burst_around_f2.h"

AroundBurst D_00719CF0[4] = {
    {0xC1, 3, 3, {0, 1, 2, 3, 4, 0, 1, 2}},
    {0xC1, 3, 1, {0, 1, 2, 3, 4, 0, 1, 2}},
    {0xC1, 3, 1, {0, 1, 0, 1, 0, 2, 0, 1}},
    {0xC1, 8, 1, {0, 1, 2, 3, 4, 0, 1, 2}},
};

/* Throws a handful of pieces about a spot. How many, which and how far is by `how`.
   File 2 only. */
void Effect_SpawnBurstAround(Vec3 *at, s32 dir, s32 how) {
    f32 side;
    f32 up;
    AroundPiece *e;
    s32 id;
    s32 kind;
    s32 n;
    AroundBurst *row;

    row = &D_00719CF0[how];
    id = row->effect;
    n = random_number(1);
    n = D_00719CF0[how].count + (n & D_00719CF0[how].more);
    kind = (u16)id;
    do {
        if ((e = (void *)Effect_AllocForId(kind)) != NULL) {
            Effect_SelectVariant(e, id, 0);
            e->active = 1;
            e->visible = 0;
            e->kind = 0x19;
            e->update = func_0055F560;
            e->draw = Actor_DrawByKind;
            e->kind = 0x19;
            e->unk5 = 2;
            e->flags = 0x8193;
            e->unk1F4 = D_00363950;
            e->home = *at;
            e->unk1F0 = 0;
            e->noHit = 0xFF;
            e->dir = (s16)dir;
            e->vx = 0.0f;
            e->vz = -5.0f;
            switch (how) {
            case 0:
                up = (f32)(random_number(1) % 21) - 10.0f;
                side = (f32)(random_number(1) % 201) - 100.0f;
                break;
            case 1:
                up = (f32)(random_number(1) % 21) - 10.0f;
                side = (f32)(random_number(1) % 101) - 50.0f;
                break;
            case 2:
            case 3:
                up = (f32)(random_number(1) % 161) - 80.0f;
                side = (f32)(random_number(1) % 101) - 50.0f;
                break;
            }
            e->pos[0] = e->home.x + side;
            e->pos[1] = e->home.y + up;
            e->pos[2] = e->home.z;
            e->unk30 = e->look = row->looks[random_number(1) & 7];
        }
    } while (--n != 0);
}
