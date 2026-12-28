// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effects_of_hits_and_sprays_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's effects of a hit, of what an enemy drops, of splashes and of a held spray. */

#include "common.h"
#include "enums/actor_type.h"
#include "effects_of_hits_and_sprays_f2.h"

SplashingBone D_0074EDA0[5] = {
    {3, 0.0f, 190.0f, {3.0f, 3.0f, 3.0f}}, {8, 0.0f, 70.0f, {1.0f, 1.0f, 1.0f}},  {12, 0.0f, 70.0f, {1.0f, 1.0f, 1.0f}},
    {24, 0.0f, 70.0f, {1.0f, 1.0f, 1.0f}}, {27, 0.0f, 70.0f, {1.0f, 1.0f, 1.0f}},
};

/* Shows a hit: its effect at one of four bones picked by the hit's motion, turned to who did it.
   Runs when tick_related_actor_facing_motion, Char_DieFromAttackA, Char_DieFromAttackB and 15 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(ActorF2 *o) {
    Mat44 **bones;
    Vec3 pos;
    Vec3 way;
    Vec3 off;
    Vec3 local;
    Mat44 m;
    ActorF2 *by;
    s32 n;
    s32 kind;

    if (o->hitKind == 10) {
        func_005B22E0(o, 0);
        return;
    }
    n = random_number(1) & 3;
    bones = ((BonesOfModel *)o->model)->bones;
    m = *bones[D_00728F80[o->hitMotion][n].bone];
    pos.x = m.m[3][0];
    pos.y = m.m[3][1];
    pos.z = m.m[3][2];
    local.x = 0.0f;
    local.y = 0.0f;
    local.z = D_00728F80[o->hitMotion][n].z;
    if (o->hitterOwnerIndex != 0xFF) {
        by = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
    } else {
        by = Char_Get(o->hitterType, o->hitterIndex);
    }
    if (by != NULL) {
        way.x = by->pos[0] - o->pos[0];
        way.y = by->pos[1] - o->pos[1];
        way.z = by->pos[2] - o->pos[2];
        flvecNormalize(&way);
        flmatInit(&m);
        flmatSetXYZ33(&m, ((f32 *)&way)[0], ((f32 *)&way)[1], ((f32 *)&way)[2]);
        flvecApplyMat33(&off, &local, &m);
        pos.x += off.x;
        pos.y += off.y;
        pos.z += off.z;
        switch (by->type) {
        case ACTOR_TYPE_PLAYER:
            kind = o->hitKind;
            switch (kind) {
            case 9:
            case 3:
                Effect_SpawnContactByKind(NULL, &m, &pos, 3);
                return;
            case 1:
            case 6:
            case 12:
            case 13:
                Effect_SpawnContactByKind(o, &m, &pos, (u8)kind);
                return;
            default:
                break;
            }
            break;
        default:
            if (o->hitKind != 0) {
                Effect_SpawnContactByKind(o, &m, &pos, o->hitKind);
                if (o->hitKind == 1) {
                    Effect_SpawnTintedAtSurface(o, &pos);
                }
            }
            return;
        }
    }
}
#endif

/* Splashes at five bones of an enemy whenever one goes into the water, or moves fast in it, but not more often than
   every half second.
   Effect_SpawnForEnemy hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Effect_UpdateStepSplashes(Obj250L *e) {
    Vec3 at;
    ActorF2 *o = e->target;
    SplashingBone *row;
    SplashMarks *marks = (SplashMarks *)e->partIds;
    f32 low;
    Obj250L *n;
    s32 i;
    s32 hit;
    f32 far;
    f32 dx;
    f32 dz;

    if (o == NULL || o->active == 0 || gOptionsRoom[0] != D_0071A052[o->set].v) {
        ((u8 *)o)[0xD30]--;
        Effect_Free(e);
        return;
    }
    if (o->visible == 0) {
        return;
    }
    if (e->act[0] == 0) {
        for (i = 0; i < 5; i++) {
            marks->wait[i] = 1;
        }
        e->act[0] = 1;
    }
    for (i = 0, row = D_0074EDA0; i < 5; i++, row++) {
        at = *(Vec3 *)((BonesOfModel *)o->model)->bones[row->bone]->m[3];
        hit = 0;
        low = row->y;
        if (marks->wait[i] >= 0) {
            marks->wait[i]--;
        } else if (at.y < low) {
            if (!(marks->at[i].y < low)) {
                hit = 1;
            }
            far = at.y - marks->at[i].y;
            dx = at.x - marks->at[i].x;
            dz = at.z - marks->at[i].z;
            far = Math_SafeSqrt(dx * dx + dz * dz + far * far);
            if (!(far <= 10.0f)) {
                far = 10.0f;
            }
            if (!(far < 8.0f) && at.y <= marks->at[i].y) {
                hit = 1;
            }
        }
        marks->at[i] = at;
        if (hit != 0) {
            at.y = 3.0f;
            n = Effect_Spawn(NULL, &at, D_0071F5D2[0], 0x92, 0, 0x1A193, Effect_UpdateSimple);
            if (n != NULL) {
                *(Vec3 *)n->velocity = row->size;
                n->scale = far / 20.0f;
                n->unk23E = 0x104;
                marks->wait[i] = 30;
            }
        }
    }
}

/* Keeps a spray at the muzzle of what a character holds, in four turns, and ends when the character stops.
   func_00544E90 hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Effect_UpdateHeldSpray(Obj250L *e) {
    DrawObjFull *who = (DrawObjFull *)e->target;
    PartIds *ids;
    s32 i;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 1;
        e->unk1F8 = ((SprayItem *)e->unk1F4)->unk18;
        e->timer3 = 5;
        e->unk174[0x6C] = 0;
    case 1:
        if (e->unk174[0x6C] == 0) {
            if (who->act[0] != 2 || (who->act[1] != 50 && who->act[1] != 2) ||
                (who->act[1] == 50 && who->act[2] < 20)) {
                e->unk174[0x6C] = 1;
            }
        }
        switch (e->act[1]) {
        case 0:
            e->visible = 1;
            e->act[1]++;
            *(Vec3 *)&e->pos = *(Vec3 *)e->ofs;
        case 1:
            if (e->unk5 == 0) {
                if (e->visible != 0 && --e->timer1 < 0) {
                    e->visible = 0;
                }
                if (e->unk174[0x6C] != 0) {
                    Effect_ReleaseParts(e);
                    Effect_Free(e);
                    return;
                }
                if (--e->timer3 <= 0) {
                    e->timer3 = 5;
                    e->timer0++;
                    if (e->timer0 >= 4) {
                        e->timer0 = 0;
                    }
                    if (Effect_PlaceAtWeaponMuzzle((ActorF2 *)e) == 0) {
                        Effect_ReleaseParts(e);
                        Effect_Free(e);
                        return;
                    }
                    func_00544E90(who, e->mtx, e->ofs, e->unk4, e->timer0 | 0x80000000);
                }
            } else if (--e->timer1 < 0) {
                e->act[0]++;
                e->act[1] = 0;
                e->visible = 0;
                return;
            }
            ids = (PartIds *)e->partIds;
            for (i = 0; i < e->nparts; i++) {
                e->unkF4[i] = Effect_SamplePartPose((Obj250L *)e, ids->part[i], ids->id[i]);
            }
            e->timer2 += 2;
            break;
        }
        break;
    case 2:
        Effect_ReleaseParts(e);
        Effect_Free(e);
        break;
    }
}
