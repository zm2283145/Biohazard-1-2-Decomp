// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_fire_held_weapon_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 fires the weapon in the hand. */

#include "common.h"
#include "char_fire_held_weapon_f2.h"
#include "enums/weapon_kind.h"

f32 D_006E6D30[13][8] = {
    [2] = {-35.0f, -40.0f, -30.0f, -30.0f, -55.0f, -40.0f, -30.0f, -40.0f},
    [3] = {-30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f},
#ifdef VERSION_F2
    [7] = {-30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f},
#endif
    [8] = {-30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f},
#ifdef VERSION_F2
    [10] = {-36.0f, -36.0f, -36.0f, -36.0f, -36.0f, -38.0f, -38.0f, -38.0f},
#else
    [9] = {-30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f},
#endif
    [11] = {10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f},
};

/* Fires the held weapon: finds the muzzle, makes the shot, and the sound, flash and effect that go with it.
   File 2 only. */
void Char_FireHeldWeapon(DrawObjFull *o, u8 item) {
    Vec3 start;
    Vec3 p;
    Vec3 off = {0};
    Mat44 turned;
    Mat44 m;
    FireModel *thing;

    if (gWeapons[(u16)o->weaponKind].flags & 0x10000) {
        Player_StartVibration(o, 5);
        return;
    }
    if (!(gWeapons[(u16)o->weaponKind].flags & 0x10)) {
        return;
    }
    thing = D_003967EC[item].model;
    if (thing == NULL) {
        return;
    }
    Player_StartVibration(o, 5);
    flvecApplyMat33(&p, gWeapons[(u16)o->weaponKind].muzzle, thing->mtx);
    p.x += thing->pos[0];
    p.y += thing->pos[1];
    p.z += thing->pos[2];
    flmatInit(&m);
    flmatRotY33(&m, -1.5707964f);
    flmatRotX33(&m, 1.5707964f);
    flmatMul33_2(&m, thing->mtx);
    flmatInit(&turned);
    flmatCopy(&turned, &m);
    start.x = ((f32 *)&p)[0];
    start.y = ((f32 *)&p)[1];
    start.z = ((f32 *)&p)[2];
    if (o->act[0] == 5) {
        if ((u16)o->weaponKind == 0) {
            return;
        }
        if (!(gWeapons[(u16)o->weaponKind].flags & 0x800)) {
            return;
        }
        request_actor_sound_or_class1_remap(o, 0);
        if (!(gWeapons[(u16)o->weaponKind].flags & 0x20000)) {
            Light_SpawnFlash(o, thing->pos);
            if (!disabled_feature_query_zero(0xAF)) {
                Effect_SpawnAtMuzzle(o, &m, &p, D_00726F97[(u16)o->weaponKind].kind);
            }
            Effect_SpawnAtBoneByKind(o, thing->mtx, (u16)o->weaponKind - 1);
        }
        Weapon_SelectMotionSet(o, 0);
    } else {
        off.z = D_006E6D30[D_006E5945[(u16)o->weaponKind].kind][o->character];
        flvecApplyMat33_2(&off, &turned);
        ((f32 *)&start)[0] += ((f32 *)&off)[0];
        ((f32 *)&start)[1] += ((f32 *)&off)[1];
        ((f32 *)&start)[2] += ((f32 *)&off)[2];
        Shot_Fire(o, &turned, (f32 *)&start, item);
        request_actor_sound_or_class1_remap(o, 0);
        if (!(gWeapons[(u16)o->weaponKind].flags & 0x20000)) {
            if (!(gWeapons[(u16)o->weaponKind].flags & 0x800000)) {
                Light_SpawnFlash(o, thing->pos);
            }
            if ((u16)o->weaponKind < WEAPON_KIND_SHOTGUN || (u16)o->weaponKind > WEAPON_KIND_HUNTING_RIFLE) {
                Effect_SpawnAtBoneByKind(o, thing->mtx, (u16)o->weaponKind - 1);
            }
            if ((gWeapons[(u16)o->weaponKind].flags & 0x10) && o->act[3] == 0 && !disabled_feature_query_zero(0xAF)) {
                Effect_SpawnAtMuzzle(o, &m, &p, D_00726F97[(u16)o->weaponKind].kind);
            }
        }
        Weapon_SelectMotionSet(o, 0);
    }
}
