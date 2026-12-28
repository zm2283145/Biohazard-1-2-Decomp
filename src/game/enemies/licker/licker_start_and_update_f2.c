// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > licker > licker_start_and_update_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* File 2's licker: how it starts, what it does every frame, how it takes a hit, and the surfaces it walks on. */

#include "common.h"
#include "licker_start_and_update_f2.h"
#include "enums/act_licker.h"
#include "enums/scenario.h"

u8 D_0071D938[12] __attribute__((aligned(8))) = {
    0x70, 0x17, 0xA6, 0x0E, 6, 0, 0x90, 0xE8, 0x5A, 0xF1, 6, 0,
};

void Licker_RunAttackAction();
void Licker_RunDownAction();
void Licker_RunHiddenAction();
void Licker_RunHurtAction();
void Licker_RunMovingAction();

/* Actions. */
void (*gLickerActions[6])(ActorF2 *o) = {
    (void (*)(ActorF2 *o))func_005F8440, (void (*)(ActorF2 *o))Licker_RunMovingAction,
    (void (*)(ActorF2 *o))Licker_RunAttackAction, (void (*)(ActorF2 *o))Licker_RunHurtAction,
    (void (*)(ActorF2 *o))Licker_RunDownAction, (void (*)(ActorF2 *o))Licker_RunHiddenAction,
};

typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F2;

CategoryMot8F2 D_0071D690[36] = {
    { 2, { 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0 }, 152, 152 },
    { 2, { 0, 0, 0 }, 153, 153 },
    { 2, { 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0 }, 204, 204 },
    { 2, { 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0 }, 203, 203 },
    { 2, { 0, 0, 0 }, 250, 250 },
    { 2, { 0, 0, 0 }, 251, 251 },
    { 2, { 0, 0, 0 }, 252, 252 },
    { 2, { 0, 0, 0 }, 253, 253 },
    { 2, { 0, 0, 0 }, 154, 154 },
    { 2, { 0, 0, 0 }, 155, 155 },
    { 2, { 0, 0, 0 }, 156, 156 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 1, { 0, 30, 0 }, 2566, 6422 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 16948 },
    { 15, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 200, 65 }, 4, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, -16512 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 16968 },
};

CategoryMot8F2 D_0071D7B0[22] = {
    { 2, { 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0 }, 250, 250 },
    { 2, { 0, 0, 0 }, 251, 251 },
    { 2, { 0, 0, 0 }, 350, 350 },
    { 2, { 0, 0, 0 }, 351, 351 },
    { 2, { 0, 0, 0 }, 352, 352 },
    { 2, { 0, 0, 0 }, 252, 252 },
    { 2, { 0, 0, 0 }, 253, 253 },
    { 2, { 0, 0, 0 }, 254, 254 },
    { 2, { 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0 }, 309, 309 },
    { 0, { 0, 0, 0 }, 0, 0 },
};

/* Sets it up: the surface it hangs on, its health, and its first action by its set.
   File 2 only. */
void Licker_InitF2(ActorF2 *o) {
    LickerBody *l = (LickerBody *)o;
    LickerStart *v = (LickerStart *)o;
    u8 floor;

    Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    v->unk54F = 1;
    v->unkF0 = 1.0f;
    v->unkC9C = 0;
    o->motion = -1;
    v->unk1A8 = D_00249CC4[0];
    v->unk1D8 = D_00249CC8[0];
    v->unkC8C = *D_00249CCC[0];
    v->unk1AC = v->unkC8C;
    v->unk1BC = v->unk1AC;
    o->enemyFlags |= 0xC4;
    o->enemyFlags |= 0x201;
    v->mask = 0x20FFFF;
    v->unk194 = 0;
    v->unk54D = 3;
    v->unk54E = 0x10;
    v->unkD00 = 0;
    v->unkD14 = 0;
    v->unkC56 = 0;
    if (gOptions.scenario == SCENARIO_DESPERATE_TIMES && gOptions.room == 9) {
        l->ceiling = 270.0f;
        D_0047092C[0] = 270.0f;
    }
    if (gOptions.scenario == SCENARIO_ELIMINATION_1 && gOptions.room == 0xD) {
        v->unkC56 |= 1;
        l->surface = 0;
    }
    if (l->surface != 0) {
        if (Licker_ProbeSurfaces(o, &l->normal, &l->contact)) {
            Quat_AlignToAxis(l->quat, (f32 *)&l->normal, l->surface);
            if (l->surface == 1) {
                Vec3_Add(o->pos, (f32 *)&l->contact, (f32 *)&l->normal);
            }
        } else {
            l->surface = 0;
        }
    } else {
        l->normal.x = 0.0f;
        l->normal.y = 1.0f;
        l->normal.z = 0.0f;
    }
    Licker_ClearLookHistory(o);
    v->unkBC4 = 3 - (v->unkBD2 & 1);
    v->partOn[v->unkBC4] = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    v->unkBF6 = 0xB6;
    v->unkBF8 = 0x16C;
    l->floor = Coll_GetFloorHeight(o->pos, &floor, 0xFF);
    if (v->unkC48 != 0) {
        o->act[0] = LICKER_ACT_RUN_HIDDEN_ACTION;
        o->act[1] = v->unkC48 - 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
        o->noFloor = 1;
    } else if (gEnemySetsDead[o->set].v & 2) {
        D_00760650[o->set].v = 0;
        l->surface = 0;
        o->act[0] = LICKER_ACT_RUN_DOWN_ACTION;
        o->act[1] = o->deathStep;
        o->act[2] = 5;
        o->act[3] = 0;
        if (o->act[1] != 3 && o->act[1] != 7) {
            o->act[1] = 7;
        }
        Licker_SetStepTimers(o);
        o->tellOthers = 7;
    } else if (gEnemySetsDead[o->set].v & 1) {
        D_00760650[o->set].v = 0;
        l->surface = 0;
        o->act[0] = LICKER_ACT_RUN_DOWN_ACTION;
        o->act[1] = o->deathStep;
        o->act[2] = 5;
        o->act[3] = 0;
        if (o->act[1] != 2 && o->act[1] != 6) {
            o->act[1] = 6;
        }
    } else {
        o->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        Licker_SetStepTimers(o);
        o->tellOthers = 7;
    }
    Licker_StartFirstMotion(o);
}

/* Runs it for a frame: its target, a hit, its action, how it moves and changes to another surface, and what it tells
   the others.
   File 2 only. */
void Licker_UpdateF2(ActorF2 *o) {
    LickerBody *l = (LickerBody *)o;
    ActorF2 *who;
    u8 result;

    l->floor = o->floorY;
    if (o->unkBFC == 0 && o->act[0] != 0) {
        l->ceiling = D_0047092C[0];
        if (l->surface == 2) {
            o->pos[1] = l->ceiling;
        }
    }
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0x10;
    o->noFloor = 0;
    o->skipRootMotion = 0;
    o->noHitTimer = 0;
    o->tellOthers = 0;
    o->enemyFlags &= ~0x2100;
    who = o->target;
    if (who != NULL) {
        o->targetDist = Enemy_MeasureTargetDistance(o, who);
        o->targetAngle = Licker_GetHeadingToPoint(o, who->pos) - o->rot[1];
    }
    Enemy_DecayKnockDown(o);
    if ((u8)o->hitPending != 0) {
        result = Licker_TakeHitF2(o);
        if (result != 0) {
            if (result == 1) {
                Licker_SetStepTimers(o);
            }
            Enemy_SendChangedMessage(o, 2);
        }
    }
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~0x201;
    }
    o->unkC46 = l->surface;
    gLickerActions[o->act[0]](o);
    Licker_HideInFlaggedRooms(o);
    if (o->skipRootMotion == 0) {
        Licker_ApplyMotionMovement(o);
    } else {
        memset(o->velocity, 0, 12);
    }
    Licker_PitchToSlopeF2(o);
    if (l->surface == 1) {
        o->moveFlags |= 4;
    }
    Enemy_AddToHittableList(o);
    Enemy_RunKnockbacks(o, D_0071D938, &o->unkCF0);
    if (l->surface != 0) {
        o->noFloor = 1;
    }
    if (o->act[0] == LICKER_ACT_RUN_MOVING_ACTION && (o->act[1] == 1 || o->act[1] == 0xE || o->act[1] == 5 ||
        o->act[1] <= 6 || o->act[1] == 7 || o->act[1] == 9) &&
        o->act[2] != 0) {
        if (o->unkBFD == 0xC) {
            if (o->motion == 0xA && !(o->rootMove[0] < 0.0f)) {
                goto done;
            }
            if (o->motion == 0xB && o->rootMove[0] <= 0.0f) {
                goto done;
            }
        }
        switch (l->surface) {
        case 0:
            Licker_TurnOntoSurface(o);
            break;
        case 1:
            Licker_FollowSurfaceEdge(o);
            break;
        case 2:
            Licker_TurnOntoSurface(o);
            break;
        }
    }
done:
    if (l->surface == 2 && o->pos[1] > l->ceiling) {
        o->pos[1] = l->ceiling;
    }
    if (o->act[1] != 0xC) {
        if (l->surface == 1) {
            if (o->pos[1] < 50.0f + l->floor) {
                o->pos[1] = 50.0f + l->floor;
            } else if (o->pos[1] > l->ceiling - 50.0f) {
                o->pos[1] = l->ceiling - 50.0f;
            }
        }
        Licker_BuildMatrixAndMove(o);
    }
    Enemy_SendChangedMessage(o, (s8)o->tellOthers);
}
