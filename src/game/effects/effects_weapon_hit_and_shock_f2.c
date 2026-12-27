// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effects_weapon_hit_and_shock_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* What File 2 shows where a weapon hits, and a body that is shocked. */

#include "common.h"
#include "effects_weapon_hit_and_shock_f2.h"
#include "enums/actor_type.h"

s16 D_00719A70[72] = {
    -1,  40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40,  43,  43, 43, 40, 40, 40, 70, 40, 80, 40, 70, 75,
    121, 70, 73, 40, 40, 75, 40, -1, -1, -1, 42, 42,  -1,  -1, 42, -1, 50, -1, 42, -1, -1, -1, -1, -1,
    -1,  -1, -1, 40, -1, 42, 42, -1, 42, -1, 75, 120, 121, 70, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

Vec3 D_00719B00 = {
    0.0f,
    0.0f,
    -1.0f,
};

s8 D_00719D70[80] = {
    0,  1,  -1, -2, -2, 2,  9,  -1, -2, -2, -2, -1, -1, -1, -1, -2, -1, -2, -1, -1, 3,  -2, 5, 6,  -2, -2, -1,
    -2, -2, -1, -1, -2, -1, -1, -1, -1, -1, -1, -2, -2, -2, 7,  -2, 4,  -1, 10, -2, -2, -2, 8, -2, -1, -2, -2,
    -1, -1, -2, -2, -2, -1, -2, -2, -2, -2, -1, -2, -2, -2, -2, -2, 0,  0,  0,  0,  0,  0,  0, 0,  0,  0,
};

ShockPlace D_00719DC0[12] = {
    {3, 8}, {10, 8}, {2, 5}, {20, 8}, {4, 12}, {3, 5}, {5, 5}, {4, 12}, {2, 5}, {30, 5}, {10, 8}, {0, 0},
};

ShockSizes D_00719E20 = {
    {1.0f, 1.0f, 0.5f, 1.0f, 1.3f, 1.0f, 1.0f, 1.3f, 0.5f, 0.5f, 1.0f},
};

/* The next number of a row of random ones, by the one before.
   File 2 only. */
static inline u32 NextRandom(u32 seed) {
    if (seed == 0) {
        return 0xB0;
    }
    return seed * 0xB0 % 0xFF53;
}

/* Makes the effect of a hit where it lands, by the weapon that made it. For the shotguns (0xB and 0xF) the spot is
   moved about a little.
   File 2 only. */
void Effect_SpawnWeaponHit(ActorF2 *o, Mat44 *m, f32 *pos, s32 weapon) {
    Vec3 p = D_00719B00;
    SizedEffect *e;
    s32 id;

    if (weapon >= 0x48) {
        return;
    }
    id = D_00719A70[weapon];
    switch (id) {
    case -1:
        break;
    case 0x46:
    case 0x4B:
        Effect_SpawnStandard(NULL, pos, 0, id, 0, 0x9A993);
        break;
    case 0x79:
        Effect_SpawnStandard(NULL, pos, 0, id, 0, 0x1A993);
        Effect_SpawnStandard(NULL, pos, 0, 0x2A, 0, 0x1A993);
        break;
    case 0x50:
        e = (SizedEffect *)Effect_Spawn(NULL, pos, 0, id, 0, 0x1A993, Effect_UpdateSimple);
        if (e != NULL) {
            e->scaleX = e->scaleY = e->scaleZ = 2.0f;
            e->flags = 4;
        }
        break;
    default:
        if (weapon == 0xB || weapon == 0xF) {
            if ((D_491366[0] & 1) && get_session_mode_byte() == 1) {
                return;
            }
            p.x = (f32)((random_number(1) & 0xF) - 8);
            p.y = (f32)((random_number(1) & 0xF) - 8);
        }
        flvecApplyMat33_2(&p, m);
        Vec3_Add(pos, pos, &p.x);
        e = (SizedEffect *)Effect_Spawn(m, pos, -1, id, 0, 0x1A193, Effect_UpdateSimple);
        if (e != NULL) {
            ((Obj250L *)e)->unk_94 = random_number(1);
            e->flags = 2;
        }
        Effect_SpawnStandard(m, pos, -1, id + 1, 0, 0x1A193);
        Effect_SpawnStandard(m, pos, 0, id + 2, 0, 0x1A193);
        break;
    case 0x2A:
        flvecApplyMat33_2(&p, m);
        Vec3_Add(pos, pos, &p.x);
        Effect_SpawnStandard(m, pos, 0, id, 0, 0x1A193);
        break;
    case 0x32:
        Effect_Spawn(m, pos, -1, id, 0, 0x1A193, Effect_UpdateWithRandomPartAngle);
        break;
    case 0x78:
        e = (SizedEffect *)Effect_Spawn(NULL, pos, 0, id, 0, 0x1A193, Effect_UpdateSimple);
        if (e != NULL) {
            Effect_SetTint((Obj250L *)e, 0.3f, 0.4f, 0.3f);
        }
        break;
    case 0x49:
        break;
    }
}

/* Lets sparks fly round a body, or round a spot when there is no body: one big flash and up to eight small ones about
   it.
   File 2 only. */
void Effect_SpawnShockSparks(ActorF2 *o, f32 *pos) {
    ShockSizes sizes = D_00719E20;
    Vec3 q;
    Vec3 p;
    s32 count;
    SparkEffect *e;
    SparkEffect *part;
    s32 bone = -2;
    s32 n;
    u32 seed;
    f32 size;
    f32 life;

    if (o != NULL) {
        if (o->type == ACTOR_TYPE_PLAYER) {
            bone = 10;
            size = 1.0f;
            count = 8;
        } else if (o->type == ACTOR_TYPE_ENEMY) {
            bone = D_00719D70[o->kind];
            if (bone > -1) {
                n = bone;
                bone = D_00719DC0[n].bone;
                size = sizes.size[n];
                count = D_00719DC0[n].count;
            }
        }
    }
    if (bone <= -2) {
        return;
    }
    if (bone == -1) {
        p = *(Vec3 *)pos;
        count = 3;
        size = 0.5f;
        life = 12.5f;
    } else {
        life = 50.0f * size;
        p = *(Vec3 *)((Mat44 **)((ShockedModel *)o->model)->world)[bone]->m[3];
        if (o->hitWeapon == 0x40) {
            size *= 0.65f;
        } else if (o->hitWeapon != 0x37) {
            size *= 0.4f;
        }
    }
    e = (SparkEffect *)Effect_Spawn(NULL, &p, 0, 0x8F, 0, 0x1A193, Effect_UpdateSimple);
    Light_SpawnFlashAtPos(&p);
    if (e == NULL) {
        return;
    }
    e->flags = 0x24;
    e->lasts = life;
    e->scaleX = e->scaleY = e->scaleZ = size;
    seed = random_number(1) & 0xFFFF;
    for (n = 0; n < count; n++) {
        q.x = p.x + ((f32)(seed % 140) - 70.0f) * size;
        seed = NextRandom(seed);
        q.y = p.y + ((f32)(seed % 140) - 70.0f) * size;
        seed = NextRandom(seed);
        q.z = p.z + ((f32)(seed % 140) - 70.0f) * size;
        part = (SparkEffect *)Effect_Spawn(NULL, &q, 0, 0x90, -1, 0x1A193, Effect_WaitThenStart);
        if (part == NULL) {
            return;
        }
        seed = NextRandom(seed);
        part->wait = seed & 0xF;
        part->flags = 0x26;
        part->turn = seed;
        part->lasts = life;
        part->scaleX = part->scaleY = part->scaleZ = size;
    }
}
