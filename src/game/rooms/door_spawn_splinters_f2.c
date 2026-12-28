// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > door_spawn_splinters_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* The splinters of a door in File 2. */

#include "common.h"
#include "door_spawn_splinters_f2.h"

SplinterSpots D_00719E50 = {
    {
        {52.5f, 50.0f, 0.0f},
        {-52.5f, 50.0f, 0.0f},
        {0.0f, 50.0f, 0.0f},
        {45.0f, 90.0f, 0.0f},
        {-45.0f, 120.0f, 0.0f},
        {0.0f, 180.0f, 0.0f},
        {6100.0f, -950.0f, 3380.0f},
        {6100.0f, -850.0f, 3395.0f},
        {6020.0f, -850.0f, 3470.0f},
        {0.0f, 70.0f, 0.0f},
    },
};

DoorFaceSizes D_00719ED0 = {
    {{210, 60, 65}, {180, 200, 90}, {0, 0, 0}, {100, 200, 100}, {100, 100, 100}},
};

/* Lets ten splinters fly from a door that is hit, spread over its face, and a puff of dust with them.
   File 2 only. */
void Door_SpawnSplinters(f32 *pos, f32 scale, s32 turn, s32 kind, s32 on) {
    SplinterSpots spots = D_00719E50;
    DoorFaceSizes sizes = D_00719ED0;
    Mat44 m;
    f32 p[3];
    s32 i;

    flmatInit(&m);
    flmatRotY33(&m, flConvertStoR((u16)turn));
    switch (kind) {
    case 0:
        if (on == 0) {
            for (i = 0; i < 2; i++) {
                flvecApplyMat33(p, spots.v[i], &m);
                p[0] += pos[0];
                p[1] += pos[1];
                p[2] += pos[2];
                Effect_StartTurnedDelayed(p, (u16)random_number(1) & 7, 1.0f);
            }
        } else {
            Effect_SpawnStandard(&m, pos, D_0071F602[0], 0xC2, 0, 0x1A193);
            for (i = 0; i < 7; i++) {
                p[0] = ((s32)(u16)random_number(1) % (sizes.v[0][0])) - sizes.v[0][0] / 2;
                p[1] = 15.0f + (f32)((s32)(u16)random_number(1) % (sizes.v[0][1]));
                p[2] = ((s32)(u16)random_number(1) % (sizes.v[0][2])) - sizes.v[0][2] / 2;
                flvecApplyMat33_2(p, &m);
                Vec3_Add(p, pos, p);
                Effect_SpawnRolledFragment(p, 0);
            }
        }
        break;
    case 1:
        if (on == 0) {
            for (i = 0; i < 3; i++) {
                flvecApplyMat33(p, spots.v[i + 3], &m);
                p[0] += pos[0];
                p[1] += pos[1];
                p[2] += pos[2];
                Effect_StartTurnedDelayed(p, (u16)random_number(1) & 7, 1.2f);
            }
        } else {
            Effect_SpawnStandard(&m, pos, D_0071F602[0], 0xC2, 0, 0x1A193);
            for (i = 0; i < 10; i++) {
                p[0] = ((s32)(u16)random_number(1) % (sizes.v[1][0])) - sizes.v[1][0] / 2;
                p[1] = 50.0f + (f32)((s32)(u16)random_number(1) % (sizes.v[1][1]));
                p[2] = ((s32)(u16)random_number(1) % (sizes.v[1][2])) - sizes.v[1][2] / 2;
                flvecApplyMat33_2(p, &m);
                Vec3_Add(p, pos, p);
                Effect_SpawnRolledFragment(p, 1);
            }
        }
        break;
    case 2:
        if (on == 1) {
            Effect_SpawnStandard(NULL, pos, D_0071F602[0], 0xC2, 0, 0x1A193);
        } else {
            Effect_StartTurnedDelayed(pos, 0, 1.0f);
        }
        break;
    case 3:
        if (on == 0) {
            for (i = 0; i < 3; i++) {
                Effect_StartTurnedDelayed(spots.v[i + 6], (u16)random_number(1) & 7, 1.0f);
            }
        } else {
            Effect_SpawnStandard(&m, pos, D_0071F602[0], 0xC2, 0, 0x1A193);
            for (i = 0; i < 10; i++) {
                p[0] = pos[0] + (f32)(((s32)(u16)random_number(1) % (sizes.v[3][0])) - sizes.v[3][0] / 2);
                p[1] = pos[1] + (f32)((s32)(u16)random_number(1) % (sizes.v[3][1]));
                p[2] = pos[2] + (f32)(((s32)(u16)random_number(1) % (sizes.v[3][2])) - sizes.v[3][2] / 2);
                Effect_SpawnRolledFragment(p, 1);
            }
        }
        break;
    case 4:
    case 6:
        if (on == 0) {
            Vec3_Add(p, pos, spots.v[9]);
            Effect_StartTurnedDelayed(p, 0, 1.0f);
        } else {
            Effect_SpawnStandard(&m, pos, D_0071F602[0], 0xC2, 0, 0x1A193);
            for (i = 0; i < 7; i++) {
                p[0] = pos[0] + (f32)(((s32)(u16)random_number(1) % (sizes.v[3][0])) - sizes.v[3][0] / 2);
                p[1] = pos[1] + (f32)((s32)(u16)random_number(1) % (sizes.v[3][1]));
                p[2] = pos[2] + (f32)(((s32)(u16)random_number(1) % (sizes.v[3][2])) - sizes.v[3][2] / 2);
                Effect_SpawnRolledFragment(p, 1);
            }
        }
        break;
    case 5:
        func_005B0DC0(pos, 0, on + 2);
        break;
    }
}
