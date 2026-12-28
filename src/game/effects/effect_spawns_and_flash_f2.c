// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawns_and_flash_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's effects that a hit, a death or a weapon starts, and the light of one. */

#include "common.h"
#include "effect_spawns_and_flash_f2.h"

FragmentKind D_00719F10[8] = {
    {0xC1, 0}, {0xC1, 1}, {0xC1, 2}, {0xC1, 3}, {0xC1, 4}, {0xC3, 0}, {0xC4, 0}, {0xC5, 0},
};

FragmentSet D_00719F20[2] = {
    {{0, 1, 2, 3, 4, 7, 0, 1}},
    {{0, 1, 2, 3, 4, 7, 5, 6}},
};

/* Starts the effects of an enemy's death or arrival, by its type.
   Runs when Actor_CheckSpecialFloor, Crow_LandWhenOnFloor, Enemy32_Init and 5 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Effect_SpawnForEnemy(ActorF2 *o) {
    Vec3 at;
    u8 n;
    Obj250L *p;

    switch (o->kind) {
    case 0x20:
        if (o->unkD30_bytes[0] == 0) {
            p = Effect_Spawn(0, &at, D_0071F5D2[0], 0x92, 0, 0x1A193, Effect_UpdateStepSplashes);
            if (p != NULL) {
                (o->unkD30_bytes[0])++;
                p->target = o;
            }
        }
        break;
    case 0x2E:
        p = Effect_Spawn(0, o->pos, D_0071F5D2[0], 0x92, 0, 0x1A193, Effect_UpdateSimple);
        if (p != NULL) {
            p->velocity[0] = p->velocity[1] = p->velocity[2] = 2.0f;
            p->unk23E = 4;
        }
        for (n = 0; n < 2; n++) {
            p = Effect_Spawn(0, o->pos, 0, n + 0x72, 0, 0x1A193, Effect_UpdateSimple);
            if (p != NULL) {
                p->velocity[0] = p->velocity[1] = p->velocity[2] = 2.5f;
                p->unk23E = 4;
            }
        }
        break;
    case 0x31:
        at = *(Vec3 *)o->pos;
        at.y += 200.0f;
        at.y = Coll_GetFloorHeight(&at, &n, 0x81);
        if (n == 0x81) {
            Effect_SpawnSurfaceEffect(0, 1, &at);
            Effect_SpawnSurfaceEffect(0, 4, &at);
        }
        break;
    case 0x36:
        at.x = at.z = 0.0f;
        at.y = 25.0f;
        Effect_SpawnStandard(&o->mtx, &at, 1, 0xC, -1, 0x1A193);
        func_003404F0(&at, &at, o->pos);
        spawn_scaled_effect_by_table((f32 *)&at, 2, 1.0f);
        break;
    }
}

/* Starts a fragment, rolled from the eight of a set, that is thrown any way and falls. Returns it, or NULL.
   Runs when func_005B2C80 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
Obj250L *Effect_SpawnRolledFragment(Vec3 *at, s32 set) {
    Mat44 turn;
    Obj250L *e;
    u32 id;
    u32 colour;
    u32 n;

    n = D_00719F20[set].kind[random_number(1) & 7];
    id = D_00719F10[n].id;
    colour = D_00719F10[n].colour;
    if ((e = Effect_AllocForId(id)) != NULL) {
        e->active = 1;
        e->unk2 = 6;
        e->visible = 0;
        e->unk30 = colour;
        e->id = id;
        e->unk1F4 = D_00363950;
        e->kind = 0x1F;
        e->update = Effect_StepFallAndFade;
        e->unk4 = n;
        e->draw = func_00341EB0;
        flmatInit(&e->mtxCopy);
        e->mtx = &e->mtxCopy;
        e->flags = 0x8193;
        e->unk5 = 0;
        *(Vec3 *)e->ofs = *at;
        e->pos = *(Vec3 *)e->ofs;
        e->unk_C0 = 0;
        e->tumbleSpeed = 3.0f + (random_number(1) & 0xF);
        e->riseSpeed = 2.5f + (random_number(1) & 0x3F) / 10.0f;
        e->unk234 = random_number(1);
        ((ActorF2 *)e)->unk98 = random_number(1);
        ((ActorF2 *)e)->unk9A = random_number(1);
        ((ActorF2 *)e)->unk9C = random_number(1);
        flmatInit(&turn);
        func_00340310(0, e->unk234, 0, &turn);
        flvecApplyMat33_2(&e->unk_C0, &turn);
    }
    return e;
}

/* Flickers a light until its character's motion comes to one of three, then fades it out over a third of a second and
   ends.
   Light_SpawnActionFlash hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Task_FlickerLightThenFade(ActorF2 *t) {
    LightColour *l = t->owner;
    f32 *keep = &t->mtx[12];
    ActorF2 *who = t->target;
    f32 k;

    if (who != NULL && (who->act[0] != 2 || who->act[1] != 0x12)) {
        t->act[0] = 3;
    }
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->timer1 = 0;
        t->timer2 = t->timer3 = gOptionsHalfRate[0] != 0 ? 10 : 20;
    case 1:
        if (--t->timer1 < 0) {
            t->timer1 = gOptionsHalfRate[0] != 0 ? 3 : 6;
        }
        k = 0.3f * func_343080((t->timer1 & 3) * 2);
        l->g = l->r = 0.6f + k;
        l->b = 0.85f + k;
        if (who->unk1F2 == 0x114 || who->unk1F2 == 0x116 || who->unk1F2 == 0x118) {
            keep[0] = l->r;
            keep[1] = l->g;
            keep[2] = l->b;
            t->act[0]++;
        }
        break;
    case 2:
        if (--t->timer2 < 0) {
            t->act[0]++;
        } else {
            k = (f32)t->timer2 / (f32)t->timer3;
            l->r = keep[0] * k;
            l->g = keep[1] * k;
            l->b = keep[2] * k;
        }
        break;
    case 3:
        func_00680CA0(l);
        Task_Free(t);
        break;
    }
}
