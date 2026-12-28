// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > scissortail > scissortail_init_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's scissortail starts. */

#include "common.h"
#include "scissortail_init_f2.h"
#include "enums/scenario.h"

u32 D_0071F900[4] = {
    0x00000000U,
    0x42B40000U,
    0x00000000U,
    0x42AA0000U,
};

u32 D_0071F910[4] = {
    0x00000000U,
    0x00000000U,
    0x00000000U,
    0x42700000U,
};

Row4 *D_0071F920[4] = {
    (Row4 *)D_0071F900,
    (Row4 *)D_0071F900,
    (Row4 *)D_0071F910,
    NULL,
};

/* Sets it up: its size by its kind, the wall it hangs on, its health, and its first action by its set.
   File 2 only. */
void Scissortail_InitF2(ActorF2 *o) {
    ScissortailSurface *l = (ScissortailSurface *)o;
    ScissortailStart *v = (ScissortailStart *)o;
    u8 floor;

    Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    v->unk54F = 1;
    v->unkF0 = 1.0f;
    v->unkC9C = 0;
    o->motion = -1;
    if (v->unkBD2 == 0) {
        v->unk1A8 = D_00249CE0[0];
        v->unk1D8 = D_00249CE8[0];
        v->unkC8C = *D_0071F920[0];
        v->unk1AC = v->unkC8C;
        v->unk1BC = v->unk1AC;
    } else {
        v->unk1A8 = D_00249CE4[0];
        v->unk1D8 = D_00249CEC[0];
        v->unkC8C = *D_0071F924[0];
        v->unk1AC = v->unkC8C;
        v->unk1BC = v->unk1AC;
    }
    if (gOptions.scenario == SCENARIO_ELIMINATION_2 && gOptions.room == 7) {
        v->unkC8C = *D_0071F928[0];
        v->unk1AC = v->unkC8C;
        v->unk1BC = v->unk1AC;
    }
    o->enemyFlags |= 4;
    o->enemyFlags |= 0x201;
    v->mask = 0x20FFFF;
    v->unk194 = 0;
    v->unk54D = 3;
    v->unk54E = 0x19;
    v->unkD00 = 0;
    v->unkD14 = 0;
    v->unkBD4 = 180.0f;
    v->unkBD8 = 700.0f;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    o->timer3 = 180 / D_0024B1D0;
    v->unkC56 = 0;
    if (gOptions.scenario == SCENARIO_FLASHBACK || gOptions.scenario == SCENARIO_ELIMINATION_3 ||
        gOptions.scenario == SCENARIO_ELIMINATION_2) {
        v->unkC56 |= 2;
    }
    if (!(v->unkC56 & 2)) {
        o->enemyFlags |= 0xC0;
    }
    if (o->unk4 != 0) {
        v->unkC56 |= 1;
    }
    v->unkBF6 = 0x16C;
    v->unkBF8 = 0x2D8;
    if (l->surface == 1) {
        if (Scissortail_ProbeNearestWall(o, &l->normal, &l->contact)) {
            Quat_AlignToAxis(l->quat, (f32 *)&l->normal, l->surface);
            Vec3_Add(o->pos, (f32 *)&l->contact, (f32 *)&l->normal);
        } else {
            l->surface = 0;
        }
    } else {
        l->normal.x = 0.0f;
        l->normal.y = 1.0f;
        l->normal.z = 0.0f;
    }
    l->ceiling = Coll_GetFloorHeight(o->pos, &floor, 0xFF);
    if (v->unkC48 != 0) {
        o->act[0] = 5;
        o->act[1] = v->unkC48 - 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
    } else if (gEnemySetsDead[o->set].v & 2) {
        D_00760650[o->set].v = 0;
        l->surface = 0;
        o->act[0] = 4;
        o->act[1] = 3;
        o->act[2] = 5;
        o->act[3] = 0;
        Scissortail_SetStepTimersF2(o);
        o->tellOthers = 7;
    } else if (gEnemySetsDead[o->set].v & 1) {
        D_00760650[o->set].v = 0;
        l->surface = 0;
        o->act[0] = 4;
        o->act[1] = 2;
        o->act[2] = 5;
        o->act[3] = 0;
    } else {
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        if (D_0071A069[o->set].v != 0) {
            o->visible = 0;
        }
        Scissortail_SetStepTimersF2(o);
        o->tellOthers = 7;
    }
    func_00630BD0(o);
}
