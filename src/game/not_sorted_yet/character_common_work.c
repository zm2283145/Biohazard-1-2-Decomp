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

extern Thing D_003FFCA0[50];
extern WeaponInfo D_006E5940[];

void append_work_pointer_and_halfword_tags_to_bounded32_queue_candidate(DrawObjFull *o, s32 a, s32 b);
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
   left in 0xCB2. */
void Char_StepCollSphere(DrawObjFull *o) {
    *(F32x4 *)o->unk1BC = *(F32x4 *)o->unk1AC;
    if (o->unkCB1[1] == 0) {
        return;
    }
    if (--o->unkCB1[1] != 0) {
        o->unk1AC[0] += FIELD(o, f32, VER(0xCC8, 0xCD8));
        o->unk1AC[1] += FIELD(o, f32, VER(0xCCC, 0xCDC));
        o->unk1B4[0] += FIELD(o, f32, VER(0xCD0, 0xCE0));
        return;
    }
    *(F32x4 *)o->unk1AC = *(F32x4 *)(u32)o->unkCB8;
}

/* Queues the character for this frame's later work, unless bit 2 of 0x54A or the game state's unk28 says not: request
   (1, 0) for an NPC or, online, another player, else (1, 3). */
void enqueue_actor_tag1_with_class_and_locality_selected_tag0_or3_candidate(DrawObjFull *o) {
    if (D_0048BF60.unk28 != 1 && !(o->unk54A & 4)) {
        if (is_idle() == 0 && o->type == 0 && o->kind != D_0048BF60.unk1D) {
            append_work_pointer_and_halfword_tags_to_bounded32_queue_candidate(o, 1, 0);
        } else if (o->type == 1) {
            append_work_pointer_and_halfword_tags_to_bounded32_queue_candidate(o, 1, 0);
        } else {
            append_work_pointer_and_halfword_tags_to_bounded32_queue_candidate(o, 1, 3);
        }
    }
}

#ifdef NON_MATCHING   /* 202 instructions against 209, 170 differ: registers, and where the loop is set up */
/* The nth enemy in o's view, nearest first, or NULL. It has to be up and about (0xC94 bit 0 clear), within range, at
   most 300 above and 100 below, in sight, and within half of fov of o's heading: by the direction kept in the
   relation tables, or with mode 1 by the line from o's bone 11 to the bone others look at. */
Thing *Char_FindThingInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range) {
    Vec3 eye;
    Vec3 to;
    s32 half;
    u8 n;
    u8 i;
    Relation *rel;
    Thing *t;
    u8 *list;

    i = 0;
    n = 0;
    if (o->type == 0) {
        list = D_003840E0[o->kind];
        rel = D_00385490[o->kind];
    } else {
        list = D_00383D50[o->kind];
        rel = D_003844F0[o->kind];
    }
    for (half = fov / 2; list[i] != 0xFF && i < 50; i++) {
        t = &D_003FFCA0[list[i]];
        if (t == NULL || t->active == 0 || t->model == NULL || (t->unkC94 & 1)) {
            continue;
        }
        if (!(rel[list[i]].dist <= range) || !(t->pos[1] - o->unk38[1] <= 300.0f) ||
            !(o->unk38[1] - t->pos[1] <= 100.0f) || (u8)rel[list[i]].hidden != 0) {
            continue;
        }
        if (mode != 1) {
            if (!(flAbs((s16)(rel[list[i]].angle - o->unk92)) <= flAbs(half))) {
                continue;
            }
        } else {
            eye = *(Vec3 *)OBJ_BONES(o)[0xB]->world[3];
            if (((FlBone **)t->model->unk820)[0] != NULL) {
                to = *(Vec3 *)((FlBone **)t->model->unk820)[t->unk552]->world[3];
            } else {
                to = *(Vec3 *)t->pos;
            }
            if (!(flAbs((s16)((s16)func_00346C50(&eye.x, &to.x) - o->unk92)) <= flAbs(half))) {
                continue;
            }
        }
        if (n == nth) {
            return t;
        }
        n++;
    }
    return NULL;
}
#endif

/* Moves a character by its velocity (0x4E4, in its own frame): turned by its angles, by its x and z scale unless bit 3
   of 0x54A says not, and times its speed factor. */
/* likely: Char_ApplyVelocity (high; it only does what the line above says) */
void build_rotated_actor_displacement_candidate_0062CA30(DrawObjFull *o) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    func_00340310(o->unk90, o->unk92, o->unk94, (Mat44 *)m);
    if (!(o->unk54A & 8)) {
        flmatMakeScale(s, o->unkB4[0], 1.0f, o->unkB4[2]);
        flmatMul2(m, s);
    }
    o->unk54A &= ~8;
    flvecApplyMat33(v, (f32 *)o->unk4E4, m);
    v[0] *= o->unkF0;
    v[1] *= o->unkF0;
    v[2] *= o->unkF0;
    o->unk38[0] += v[0];
    o->unk38[1] += v[1];
    o->unk38[2] += v[2];
}

/* The character's world matrix (at 0x50) from its angles and position, its facing (0xA8), and
   the frame's pushes (0xD8 in its own frame, 0xE4 in the world's) applied. */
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
    func_00340210(o->unk90, o->unk92, o->unk94, m);
    flvecApplyMat33(d, o->unkD8, m);
    o->unk38[0] += d[0] + o->unkE4[0];
    o->unk38[1] += d[1] + o->unkE4[1];
    o->unk38[2] += d[2] + o->unkE4[2];
    o->unkD8[2] = 0.0f;
    o->unkD8[1] = 0.0f;
    o->unkD8[0] = 0.0f;
    o->unkE4[2] = 0.0f;
    o->unkE4[1] = 0.0f;
    o->unkE4[0] = 0.0f;
    Char_TiltToGround(o);
    m[12] = o->unk38[0];
    m[13] = o->unk38[1];
    m[14] = o->unk38[2];
}

/* Uses the item in hand, as bit 31 of unkBA0 asked. */
void Char_UpdateHeldItem(DrawObjFull *o) {
    u8 item = o->unkC7C;

    o->unkBA0 &= 0x7FFFFFFF;
    if (item == 0) {
        return;
    }
    if (o->type == 0 && o->kind == D_0048BF60.unk1D) {
        if (apply_item_use_result(o, item) != 0) {
            func_0062CF10(o, item);
        }
    } else {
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

/* Whether p's heading (how 0) or the direction to p (how 1) is within 90 degrees of o's heading. */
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

/* Our own player puts the item in hand away: it is remembered in unkC7F, and item event 0x20 (unkD92) is raised. */
void Player_PutAwayHandItem(DrawObjFull *o) {
    if (o->type == 0 && o->kind == D_0048BF60.unk1D) {
        o->unkC7F = o->unkC7C;
        o->unkD92 |= 0x20;
        o->unkDA2 = o->kind;
    }
}

#ifdef VERSION_F2
u8 *func_0063A6B0(DrawObjFull *o, s32 kind, f32 range);
s32 func_00632420(DrawObjFull *o, f32 range);

/* Picks what to aim at: the nearest enemy within the weapon's range (its byte 0xA, times 100). For items 0xF to 0x12
   and 0x135 File 2 looks its own way, and keeps the target's kind with bit 7 set (0xFF: none). */
s32 Char_PickAimTarget(DrawObjFull *o) {
    u8 *t;

    if ((u16)o->unkCA8 != 0) {
        switch (D_003967D0[o->unkC7C].unk6) {
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x135:
            t = func_0063A6B0(o, 5, 100.0f * D_006E5940[(u16)o->unkCA8].unk6[4]);
            if (t != NULL) {
                o->unkCDC = t[3] | 0x80;
            } else {
                o->unkCDC = 0xFF;
            }
            return (s32)t;
        }
    }
    return func_00632420(o, 100.0f * D_006E5940[(u16)o->unkCA8].unk6[4]);
}
#else
/* Picks what to aim at: the nearest enemy within the weapon's range (its byte 0xA, times 100). */
s32 Char_PickAimTarget(DrawObjFull *o) {
    return Char_FindAimTarget(o, 100.0f * D_006E5940[(u16)o->unkCA8].unk6[4]);
}
#endif
