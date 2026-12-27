// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > not_sorted_yet_8.c */
/* GAME.BIN: the room's trigger areas (0xC4 bytes, 0x80 of them in pool D_003B2290 with free
   stack D_00386410), set up from the room data; each has a type (0-13) and 0x80 bytes of
   parameters whose layout depends on it. */

#include "common.h"
#include "ver.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "gamedecl.h"
#include "vu0.h"
#include "lift_zone.h"

#ifdef VERSION_F2
typedef struct Aot {
    s32 corner[4][2];   /* 0x00: x, z */
    s32 unk20[2];       /* 0x20 */
    struct Aot *prev;   /* 0x28 */
    struct Aot *next;   /* 0x2C */
    u8 type;            /* 0x30 */
    u8 unk31;           /* 0x31 */
    u8 unk32;           /* 0x32: D_006D6D60[type] */
    u8 unk33[0x3C - 0x33];
    u8 on;              /* 0x3C */
    u8 unk3D;           /* 0x3D */
    u8 unk3E;
    u8 num;             /* 0x3F: its number in the room data + 1 */
    union {
        s32 w[0x20];
        u16 h[0x40];
        u8 b[0x80];
    } p;                /* 0x40: parameters (p.w[0]: its index in the scene's tables) */
}
Aot;
#else
typedef struct Aot {
    s32 corner[4][2];   /* 0x00: x, z */
    s32 unk20[2];       /* 0x20 */
    struct Aot *prev;   /* 0x28 */
    struct Aot *next;   /* 0x2C */
    u8 type;            /* 0x30 */
    u8 unk31;           /* 0x31 */
    u8 unk32;           /* 0x32: D_006D6D60[type] */
    u8 unk33[0x3C - 0x33];
    u8 on;              /* 0x3C */
    u8 unk3D;           /* 0x3D */
    u8 unk3E;
    u8 num;             /* 0x3F: its number in the room data + 1 */
    union {
        s32 w[0x20];
        u16 h[0x40];
        u8 b[0x80];
    } p;                /* 0x40: parameters (p.w[0]: its index in the scene's tables) */
    u8 unkC0[4];
} Aot;
#endif                  /* 0xC4 */

extern Aot *gZoneList;         /* its last */
typedef struct {
    u8 unk0[VER(0xB20, 0xB20)];
    f32 mats[0x80][16];         /* 0xB20: per model (Aot p.w[3]) its matrix */
    u8 unk2B20[0x2E80 - 0x2B20];
    u8 flags[0x4730 - 0x2E80];  /* 0x2E80 */
    u8 entries[0x10][0x60];     /* 0x4730 */
} AotWork;

extern AotWork D_00470090;

void func_003404F0(f32 *out, const f32 *a, const f32 *b);

#ifndef VERSION_F2
f32 D_006D76F0[4][3] = {
    { 72.7f, 0.0f, 93.0f },
    { -42.7f, 0.0f, 93.0f },
    { 42.7f, 0.0f, -93.0f },
    { -42.7f, 0.0f, -93.0f },
};
#endif

Vec3 D_006D77F0[2] = {
    { 0.0f, 0.0f, -43.46f },
    { 0.0f, 0.0f, -43.46f },
};

/* For a type 2 area a (on model p.w[1], unless p.w[4] is set): a new type 0x85 area (off), the
   box made 120 deep across the model's plane. */

/* Places character actor on the room's matching type-6 lift zone (sub-kind 4 for low bit, 5 for high bit of arg). */
/* @bug: called in not_sorted_yet_6.c with an unmasked s32 while taking u8 arg here (K&R promotion). */
void Zone_PlaceActorAtLift(arg, actor)
    u8 arg;
    void *actor;
{
    LiftActor *o = (LiftActor *)actor;
    f32 trans[3];
    f32 off[3];
    Mat44 rot;
    Aot *z;
    Aot *found;
    s32 id;
    s32 hi;
    s32 kind;

    if (gFreeZoneCount == 0x80) {
        return;
    }
    z = gZoneList;
    id = arg & 0x7F;
    hi = arg & 0x80;
    found = NULL;
    while (z != NULL) {
        if (z->type != 6) {
            z = z->prev;
        } else {
            kind = z->p.w[3];
            if (!(kind == 4 || kind == 5)) {
                z = z->prev;
            } else if (z->p.w[5] != id) {
                z = z->prev;
            } else if (kind == 4 && hi != 0) {
                z = z->prev;
            } else if (kind == 5 && hi == 0) {
                z = z->prev;
            } else {
                found = z;
                z = z->prev;
            }
        }
    }
    if (found != NULL) {
        func_00340310(0, found->p.w[2], 0, (f32 *)&rot);
        flvecApplyMat33(off, &D_006D77F0[(u8)o->motionGroup].x, &rot);
        flmatGetTrans(trans, D_00470090.mats[found->p.w[8]]);
        func_003404F0(o->pos, off, trans);
        o->pos[1] = (f32)found->unk20[0];
        *(LiftStandVec *)o->standPos = *(LiftStandVec *)o->pos;
        o->rot[1] = o->standHeading = found->p.w[2];
        o->unkACC = 200.0f;
        o->unkABB = found->p.w[8];
        o->doorPending = 1;
    }
}

/* Places actor on the matching type-6 zone (sub-kind 4 or 5 by side's high bit) and sets door action 0x10 or 0x0F. */
/* @bug: called in not_sorted_yet_3.c with a pointer argument while taking u8 side here.
   Both games. */
void Zone_PlaceActorAtSide(void *actor, u8 side) {
    Character *o = (Character *)actor;
    f32 trans[3];
    f32 off[3];
    Mat44 rot;
    Aot *z;
    Aot *found;
    s32 id;
    s32 hi;
    s32 kind;

    if (gFreeZoneCount == 0x80) {
        return;
    }
    z = gZoneList;
    id = side & 0x7F;
    hi = side & 0x80;
    found = NULL;
    while (z != NULL) {
        if (z->type != 6) {
            z = z->prev;
        } else {
            kind = z->p.w[3];
            if (!(kind == 4 || kind == 5)) {
                z = z->prev;
            } else if (z->p.w[5] != id) {
                z = z->prev;
            } else if (kind == 4 && hi != 0) {
                z = z->prev;
            } else if (kind == 5 && hi == 0) {
                z = z->prev;
            } else {
                found = z;
                z = z->prev;
            }
        }
    }
    if (found != NULL) {
        func_00340310(0, found->p.w[2], 0, (f32 *)&rot);
        flvecApplyMat33(off, &D_006D77F0[(u8)o->motionGroup].x, &rot);
        flmatGetTrans(trans, D_00470090.mats[found->p.w[8]]);
        func_003404F0(o->pos, off, trans);
        o->pos[1] = (f32)found->unk20[0];
        *(LiftStandVec *)o->standPos = *(LiftStandVec *)o->pos;
        o->rot[1] = o->standHeading = found->p.w[2];
        o->walkOn = 200.0f;
        o->doorModel = found->p.w[8];
        o->doorPending = 1;
        if (found->p.w[3] == 4) {
            o->doorAction = 0x10;
        } else {
            o->doorAction = 0x0F;
        }
    }
}

/* Checks whether actor has reached the matching type-6 lift floor zone (upper 0 or 1) and returns 0..3.
   Both games. */
s32 Zone_CheckLiftFloor(s32 upper, DrawObjFull *actor) {
    f32 trans[3];
    Aot *z;
    Aot *found;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    found = NULL;
    while (z != NULL) {
        if (z->type != 6) {
            z = z->prev;
        } else if (z->p.w[3] != 3) {
            z = z->prev;
        } else if (z->p.w[8] != (u8)actor->unkABB) {
            z = z->prev;
        } else {
            found = z;
            z = z->prev;
        }
    }
    if (found == NULL) {
        return 0;
    }
    flmatGetTrans(trans, D_00470090.mats[found->p.w[8]]);
    if ((u8)upper == 0) {
        if ((f32)found->unk20[1] - actor->unk38[1] < 25.0f) {
            if (found->p.w[4] & 1) {
                return 0;
            }
            if (6.0f == (f32)Zone_GetKind6Value(found->p.b[20])) {
                return 3;
            }
            return 2;
        }
    } else {
        if (actor->unk38[1] - trans[1] < 75.0f) {
            return (found->p.w[4] & 2) ? 0 : 2;
        }
    }
    return 1;
}

#ifdef VERSION_F1
extern f32 D_006D7600[][3];
extern f32 D_006D7660[][3];
extern f32 D_006D76F0[][3];

/* Finds the last type-0 or type-2 door zone matching id (and sub for type 2) and writes the stand position and
   heading for an NPC or supported enemy kind; returns 1 when found, else 0.
   File 1 only. */
s32 Zone_FindEnemyTargetPose(id, o, outPos, outAngle, sub)
    u8 id;
    DrawObjFull *o;
    f32 *outPos;
    s32 *outAngle;
    u8 sub;
{
    Vec3 ofs;
    Aot *found;
    Aot *z;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    found = NULL;
    while (z != NULL) {
        if (z->type == 0) {
            if (z->p.w[0] == id) {
                found = z;
            } else {
                z = z->prev;
                continue;
            }
        }
        if (z->type == 2) {
            if (z->p.w[0] == id && z->p.w[4] == sub) {
                found = z;
            } else {
                z = z->prev;
                continue;
            }
        }
        z = z->prev;
    }
    if (found == NULL) {
        return 0;
    }
    if (found->type == 0) {
        flmatGetTrans(outPos, D_00470090.mats[found->p.w[3]]);
    } else {
        flmatGetTrans(outPos, D_00470090.mats[found->p.w[1]]);
    }
    switch (o->type) {
    case 1:
        if (found->type == 0) {
            flvecApplyMat33(&ofs.x, D_006D7600[found->p.w[5]], D_00470090.mats[found->p.w[3]]);
            *outAngle = (u16)(found->p.w[6] - 0x8000);
        } else {
            flvecApplyMat33(&ofs.x, D_006D7600[found->p.w[2]], D_00470090.mats[found->p.w[1]]);
            *outAngle = found->p.h[6];
        }
        break;
    case 2:
        switch (o->kind) {
        case 1:
        case 0x16:
        case 0x29:
            if (found->type == 0) {
                flvecApplyMat33(&ofs.x, D_006D7660[found->p.w[5]], D_00470090.mats[found->p.w[3]]);
                *outAngle = (u16)(found->p.w[6] - 0x8000);
            } else {
                flvecApplyMat33(&ofs.x, D_006D7660[found->p.w[2]], D_00470090.mats[found->p.w[1]]);
                *outAngle = found->p.h[6];
            }
            break;
        case 0x2B:
            if (found->type == 0) {
                flvecApplyMat33(&ofs.x, D_006D76F0[found->p.w[5]], D_00470090.mats[found->p.w[3]]);
                *outAngle = (u16)(found->p.w[6] - 0x8000);
            } else {
                flvecApplyMat33(&ofs.x, D_006D76F0[found->p.w[2]], D_00470090.mats[found->p.w[1]]);
                *outAngle = found->p.h[6];
            }
            break;
        }
        break;
    default:
        return 0;
    }
    func_003404F0(outPos, outPos, &ofs.x);
    return 1;
}
#endif
