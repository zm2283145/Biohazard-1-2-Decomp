/* FILE 1 ONLY | game > not sorted yet > eff_spawn_turned5c_pairs_f1.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "vu0.h"
#include "actor_step.h"

extern u8 D_006DE4DC[];
void *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id,
                                                                            s32 variant, s32 flags);

typedef struct Obj250L Obj250L;


void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
Obj250L *Effect_Spawn(
    Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);

ThreeOffsetVecs D_006D7D70 = { { { 47.0f, 103.0f, 0.0f }, { -44.0f, 70.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } } };

/* Spawns effect 0x5C at pos turned by yaw, three rotated pairs of effects 0x3C and 0x3D, and optional sound sfx.
   File 1 only. */
void Eff_SpawnTurned5cPairs(void *pos, s32 yaw, s32 sfx) {
    Vec3 world;
    Mat44 m;
    ThreeOffsetVecs offsets = D_006D7D70;
    Obj250L *e;
    s32 i;

    flmatInit((f32 *)&m);
    func_00340310(0, (s16)yaw, 0, &m);
    e = Effect_Spawn(
        &m, pos, D_006DE4DC[0], 0x5C, 0, 0x1A193, Effect_UpdateSimple);
    if (e != NULL) {
        e->unk23E = 0x100;
        e->scale = 0.5f;
    }
    for (i = 0; i < 3; i++) {
        flvecApplyMat33(&world.x, &offsets.v[i].x, (f32 *)&m);
        func_003404F0(&world.x, pos, &world.x);
        Effect_SpawnStandard(&m, &world.x, -1, 0x3C, 1, 0x1A193);
        Effect_SpawnStandard(&m, &world.x, -1, 0x3D, 1, 0x1A193);
    }
    if (sfx != -1) {
        request_bank2_sound_remapped(pos, sfx);
    }
}
