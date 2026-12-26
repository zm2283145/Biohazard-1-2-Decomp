// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_followers_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's effects and shots that stay with a character: on its weapon, above it, on one of its bones, or beside it
   until it is hit. */

#include "common.h"
#include "options.h"
#include "vu0.h"
#include "effect_followers_f2.h"

/* Hides a shot and links an effect turned to its owner; frees both once it is hit or 0x4B frames have passed.
   File 2 only. */
void Shot_LinkEffectUntilHit(ActorF2 *o) {
    void *owner = o->owner;
    u8 action = o->act[0];

    switch (action) {
    case 0:
        o->act[0] = action + 1;
        o->visible = 0;
        o->timer0 = 0x4B;
        Effect_LinkTurnedToActor(o, owner);
    case 1:
        if ((u8)o->hitPending != 0 || --o->timer0 <= 0) {
            o->act[0]++;
            o->contactFlags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(o);
        }
        break;
    }
}

/* Puts an effect on the muzzle of the weapon its target holds, turned to point along it. Returns the weapon's model,
   or NULL when the target holds nothing.
   File 2 only. */
#if 0
void *Effect_PlaceAtWeaponMuzzle(ActorF2 *o) {
    HeldThing *weapon = D_003967EC[((Character *)o->target)->handItem].model;

    if (weapon != NULL) {
        Vec3 pos;
        f32 m[16];

        flvecApplyMat33(&pos, gWeapons[(u16)((Character *)o->target)->weaponKind].muzzle, weapon->mtx);
        pos.x += weapon->pos[0];
        pos.y += weapon->pos[1];
        pos.z += weapon->pos[2];
        flmatInit(m);
        flmatRotY33(m, -1.5707964f);
        flmatRotX33(m, 1.5707964f);
        flmatMul33_2(m, weapon->mtx);
        flmatCopy(o->mtx, m);
        *(Vec3 *)o->prevPos = pos;
    }
    return weapon;
}
#endif

/* Spawns effect 0x83 lying flat, 150 above the actor.
   File 2 only. */
void Effect_SpawnAboveActor(ActorF2 *o) {
    Vec3 above = {0};
    Obj250L *e;

    e = Effect_Spawn(o->mtx, &above, 0, 0x83, 0, 0x1A193, Effect_UpdateSimple);
    if (e != NULL) {
        flmatInit(&e->mtxCopy);
        Mtx_RotAngles(0xC000, 0, 0, (f32 *)&e->mtxCopy);
        flmatMul33_2(&e->mtxCopy, o->mtx);
        above.y = 150.0f;
        flvecApplyMat33_2(&above, o->mtx);
        ((f32 *)&e->mtxCopy)[12] = o->mtx[12] + above.x;
        ((f32 *)&e->mtxCopy)[13] = o->mtx[13] + above.y;
        ((f32 *)&e->mtxCopy)[14] = o->mtx[14] + above.z;
    }
}

/* Keeps one of two followers (unk4 0 or 1) on its bone of its target: the bone's place and matrix.
   File 2 only. */
void Effect_FollowTargetBone(ActorF2 *o) {
    void *model;

    if (o->visible != 0 && o->target != NULL && o->unk4 < 2) {
        /* match: the bone list for the place, the model for the matrix; the same form twice loads in another order. */
        FlBone **bones = ((HeadModel *)((ActorF2 *)o->target)->model)->bones;

        *(Vec3 *)o->pos = *(Vec3 *)bones[D_24A5E0[o->unk4]]->world[3];
        model = ((ActorF2 *)o->target)->model;
        *(Mat44 *)o->mtx = *(Mat44 *)((HeadModel *)model)->bones[D_24A5E0[o->unk4]]->world;
    }
}
