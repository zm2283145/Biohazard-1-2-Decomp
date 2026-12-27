// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > character_common_work.c */
/* Work every character does, not only the scissortail: the collision sphere, looking for enemies in view, moving by the
   velocity, the matrix, the item in hand and picking what to aim at. */

#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "item.h"
#include "gamedecl.h"

/* A character's skeleton: its bones by number (0x14 the neck, 0x15 the head); none when [0] is. */
#define OBJ_BONES(o) ((FlBone **)((u8 *)(o)->model + 0x820))

typedef struct {
    f32 v[4];
} F32x4;     /* four floats copied as one (four loads, then four stores) */

/* Per weapon (0x44 bytes): what it allows, and how it sits in the hand. */
typedef struct {
    u32 flags;          /* 0x00: 1 aiming, 4 its run */
    u8 unk4;
    u8 hold;            /* 0x05: how it is held (0xC: two-handed, its own way in motion 0x80) */
    u8 unk6[0xA];
    f32 ofs[2][3];      /* 0x10: in the hand (own, shared motions) */
    u16 rot[2][4];      /* 0x28: its turn in the hand (0x10000 a turn) */
    u8 unk38[0xC];
} WeaponInfo;

extern Thing gEnemyPool[50];
extern WeaponInfo gWeapons[];

void register_hit_entry(DrawObjFull *o, s32 a, s32 b);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 func_00346C50(const f32 *a, const f32 *b);
s32 Char_TiltToGround(DrawObjFull *o);
s32 apply_item_use_result(DrawObjFull *o, u8 item);
void func_0062CF10(DrawObjFull *o, u8 item);
s8 test_owned_resource_use_by_template_flag_priority_candidate(u8 item, DrawObjFull *o);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 a);
void func_00346DE0(DrawObjFull *o, DrawObjFull *p, s16 *ang);
s32 Char_FindAimTarget(DrawObjFull *o, f32 range);
s32 Char_PickAimTarget(DrawObjFull *o);

/* Keeps last frame's collision sphere (0x1AC), then moves it towards the one it is changing to (0xCB8) over the frames
   left in 0xCB2.
   Both games. */
void Char_StepCollSphere(DrawObjFull *o) {
    *(F32x4 *)o->unk1BC = *(F32x4 *)o->unk1AC;
    if (o->unkCB1[1] == 0) {
        return;
    }
    if (--o->unkCB1[1] != 0) {
        o->unk1AC[0] += o->sphereStep[0];
        o->unk1AC[1] += o->sphereStep[1];
        o->unk1B4[0] += o->sphereStep[2];
        return;
    }
    *(F32x4 *)o->unk1AC = *(F32x4 *)(u32)o->unkCB8;
}

/* Queues the character for this frame's later work, unless bit 2 of 0x54A or the game state's unk28 says not: request
   (1, 0) for an NPC or, online, another player, else (1, 3).
   Both games. */
void Actor_QueueTagged(DrawObjFull *o) {
    if (gGame.unk28 != 1 && !(o->moveFlags & 4)) {
        if (is_session_offline() == 0 && o->type == 0 && o->kind != gGame.playerNo) {
            register_hit_entry(o, 1, 0);
        } else if (o->type == 1) {
            register_hit_entry(o, 1, 0);
        } else {
            register_hit_entry(o, 1, 3);
        }
    }
}

typedef struct {
    u8 pad[0x820];
    FlBone *bones[1];
} ModelBones;

#pragma push
#pragma optimization_level 4 /* match: -O4 keeps &list[i] across the loop and places mode and list in $s6/$s7 */
Thing *Char_FindThingInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range) {
    Vec3 to;
    Vec3 eye;
    Thing *t;
    Relation *rel;
    u8 *list;
    u8 i;
    u8 n;

    i = n = 0;
    if (o->type == 0) {
        list = D_003840E0[o->kind];
        rel = gPlayerRelations[o->kind];
    } else {
        list = D_00383D50[o->kind];
        rel = gNpcRelations[o->kind];
    }
    for (; list[i] != 0xFF && i < 50; i++) {
        t = &gEnemyPool[list[i]];
        if (t == NULL || t->active == 0 || t->model == NULL || (t->enemyFlags & 1)) {
            continue;
        }
        if (!(rel[list[i]].dist <= range) || !(t->pos[1] - o->pos[1] <= 300.0f) ||
            !(o->pos[1] - t->pos[1] <= 100.0f) || (u8)rel[list[i]].hidden != 0) {
            continue;
        }
        switch (mode) {
        case 0:
        default:
            if (!(flAbs((s16)(rel[list[i]].angle - o->unk92)) <= flAbs(fov / 2))) {
                continue;
            }
            break;
        case 1:
            eye = *(Vec3 *)((ModelBones *)o->model)->bones[0xB]->world[3];
#ifdef VERSION_F2
            if (t->model == NULL) {
                to = *(Vec3 *)t->pos;
            } else
#endif
            if (((ModelBones *)t->model)->bones[0] != NULL) {
                to = *(Vec3 *)((ModelBones *)t->model)->bones[t->lookBone]->world[3];
            } else {
                to = *(Vec3 *)t->pos;
            }
            if (!(flAbs((s16)((s16)func_00346C50(&eye.x, &to.x) - o->unk92)) <= flAbs(fov / 2))) {
                continue;
            }
            break;
        }
        if (n == nth) {
            return t;
        }
        n++;
    }
    return NULL;
}
#pragma pop

/* Moves a character by its velocity (0x4E4, in its own frame): turned by its angles, by its x and z scale unless bit 3
   of 0x54A says not, and times its speed factor. */
/* likely: Char_ApplyVelocity (high; it only does what the line above says)
   Both games. */
void Char_RotatedDisplacement(DrawObjFull *o) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    func_00340310(o->unk90, o->unk92, o->unk94, (Mat44 *)m);
    if (!(o->moveFlags & 8)) {
        flmatMakeScale(s, o->scale[0], 1.0f, o->scale[2]);
        flmatMul2(m, s);
    }
    o->moveFlags &= ~8;
    flvecApplyMat33(v, (f32 *)o->unk4E4, m);
    v[0] *= o->moveScale;
    v[1] *= o->moveScale;
    v[2] *= o->moveScale;
    o->pos[0] += v[0];
    o->pos[1] += v[1];
    o->pos[2] += v[2];
}

/* The character's world matrix (at 0x50) from its angles and position, its facing (0xA8), and
   the frame's pushes (0xD8 in its own frame, 0xE4 in the world's) applied.
   Both games. */
void Char_UpdateMatrix(DrawObjFull *o) {
    f32 d[4];
    f32 z[4];
    f32 r[16];
    f32 *m = (f32 *)((u8 *)o + 0x50);

    flmatInit(m);
    flmatInit(r);
    func_00340310(0, o->unk92, 0, (Mat44 *)r);
    z[2] = 1.0f;
    z[0] = 0.0f;
    z[1] = 0.0f;
    flvecApplyMat33((f32 *)&o->unkA8, z, r);
    Mtx_RotAngles(o->unk90, o->unk92, o->unk94, m);
    flvecApplyMat33(d, o->pushLocal, m);
    o->pos[0] += d[0] + o->pushWorld[0];
    o->pos[1] += d[1] + o->pushWorld[1];
    o->pos[2] += d[2] + o->pushWorld[2];
    o->pushLocal[2] = 0.0f;
    o->pushLocal[1] = 0.0f;
    o->pushLocal[0] = 0.0f;
    o->pushWorld[2] = 0.0f;
    o->pushWorld[1] = 0.0f;
    o->pushWorld[0] = 0.0f;
    Char_TiltToGround(o);
    m[12] = o->pos[0];
    m[13] = o->pos[1];
    m[14] = o->pos[2];
}

/* Uses the item in hand, as bit 31 of unkBA0 asked.
   File 1 only. */
void Char_UpdateHeldItem(DrawObjFull *o) {
    u8 item = o->handItem;

    o->status &= 0x7FFFFFFF;
    if (item == 0) {
        return;
    }
    if (o->type == 0 && o->kind == gGame.playerNo) {
        if (apply_item_use_result(o, item) != 0) {
            func_0062CF10(o, item);
        }
    } else {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
        /* SLES_515.89, as File 2: another player's item that could not be used (its flag 0x40, func_00581A00). */
        if (o->type == 0 && (gRoomItems[item].flags & 0x40) != 0) {
            request_actor_sound_or_class1_remap(o, 1);
            return;
        }
#endif
        if (o->type == 1) {
            switch (test_owned_resource_use_by_template_flag_priority_candidate(item, o)) {
            case 0:
                request_actor_sound_or_class1_remap(o, 1);
                return;
            case 1:
                if (apply_item_use_result(o, item) == 0) {
                    return;
                }
                break;
            }
        }
        func_0062CF10(o, item);
    }
}

/* Whether p's heading (how 0) or the direction to p (how 1) is within 90 degrees of o's heading.
   Both games. */
s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how) {
    s16 ang[4];

    switch (how) {
    case 0:
        return (u16)(s16)(p->unk92 - o->unk92 + 0x4000) < 0x8001;
    case 1:
        func_00346DE0(o, p, ang);
        return (u16)(ang[1] - o->unk92 + 0x4000) < 0x8001;
    }
}

/* Our own player puts the item in hand away: it is remembered in unkC7F, and item event 0x20 (unkD92) is raised.
   File 1 only. */
void Player_PutAwayHandItem(DrawObjFull *o) {
    if (o->type == 0 && o->kind == gGame.playerNo) {
        o->useItem = o->handItem;
        o->itemEvents |= 0x20;
        o->itemA = o->kind;
    }
}

#ifdef VERSION_F2
u8 *func_0063A6B0(DrawObjFull *o, s32 kind, f32 range);
s32 func_00632420(DrawObjFull *o, f32 range);

/* Picks what to aim at: the nearest enemy within the weapon's range (its byte 0xA, times 100). For items 0xF to 0x12
   and 0x135 File 2 looks its own way, and keeps the target's kind with bit 7 set (0xFF: none).
   File 2 only. */
s32 Char_PickAimTarget(DrawObjFull *o) {
    u8 *t;

    if ((u16)o->weaponKind != 0) {
        switch (gRoomItems[o->handItem].itemId) {
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x135:
            t = func_0063A6B0(o, 5, 100.0f * gWeapons[(u16)o->weaponKind].unk6[4]);
            if (t != NULL) {
                o->unkCDC = t[3] | 0x80;
            } else {
                o->unkCDC = 0xFF;
            }
            return (s32)t;
        }
    }
    return func_00632420(o, 100.0f * gWeapons[(u16)o->weaponKind].unk6[4]);
}
#else
/* Picks what to aim at: the nearest enemy within the weapon's range (its byte 0xA, times 100).
   File 1 only. */
s32 Char_PickAimTarget(DrawObjFull *o) {
    return Char_FindAimTarget(o, 100.0f * gWeapons[(u16)o->weaponKind].unk6[4]);
}
#endif
