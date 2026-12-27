// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > not_sorted_yet_17.c */
/* Making effects. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "shot.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"

#ifdef VERSION_F2   /* File 2 names the things' draw function by its code address */
void func_00341EB0(DrawObjFull *obj);
#define D_00341EB0 func_00341EB0
#endif

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4 */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 unk7;
} EffectPartDef;        /* 0x8 */

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12 */
} EffectDef;

/* (weapon flags, gWeapons: 0x1E0 its class) */
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} EffWeapon;

/* Fields of the enemy set slots (0x60 bytes) and of the things (0xD90) read through their own symbols. */
typedef struct {
    u8 v;
    u8 pad[0x60 - 1];
} SetSlotByte;

typedef struct {
    u8 v;
    u8 pad[ENEMY_SIZE - 1];    /* one byte of each enemy in gEnemyPool */
} ThingByte;

typedef struct {
    u16 id;             /* the effect */
    u8 unk2[2];
    u32 flags;
} EffectKindF;
extern f32 D_00239CE8;
extern f32 D_00239D00;
extern f32 D_00239D04;
extern f32 D_00239D08;
extern f32 D_00239D0C;
extern f32 D_00239D10;

/* An effect shows while the room matrix it follows (unk30) is drawn. */

extern EffWeapon gWeapons[];
extern SetSlotByte D_0071A031[];        /* an enemy set slot's thing */
extern ThingByte D_004001F1[];          /* a thing's bone others aim at (0x551) */
extern Thing gEnemyPool[50];
void Effect_SpawnUnderOwnerPeriodically(Obj250L *p);
void update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate(Obj250L *p);
void func_005B99B0(Obj250L *p);
s16 get_resource_action_class_as_signed_byte_adapter_candidate(s32 slot);
ItemInfo *ItemSlot_GetInfo(s32 i);
u8 select_actor_inventory_slot_compatible_with_resource_candidate(DrawObjFull *o, s32 slot, s32 kind);
s32 single_actor_special_reason_or_slot_flag(DrawObjFull *o);
void get_angles_between_bones();
s32 Angle_TurnToward(s16 *cur, s16 to, s16 step);
void func_00554810(Obj250L *p);
void clear_pose_work_active_and_render_flags_then_return_pool_record(Obj250L *e);
void create_orange_light_task(void *owner, Vec3 *pos);
Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where);
Obj250L *Effect_AllocForId(s16 id);
void Effect_InitParts(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
void Effect_FindDefinition(s32 unused, void **out, s32 n);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);

#ifndef VERSION_F2
volatile u8 D_006D55F0[10][3] = {
    { 0x72, 0x69, 0x12 },
    { 0x9C, 0x65, 0x12 },
    { 0x9F, 0x64, 0x12 },
    { 0x9D, 0, 0x12 },
    { 0x9E, 0, 0x12 },
    { 0x9B, 0, 0x12 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};
#endif

EffectKindF D_006D5660[4] = {
    { 112, { 0, 0 }, 0x1A993 },
    { 110, { 0, 0 }, 0x1A193 },
    { 111, { 0, 0 }, 0x1A993 },
    { 112, { 0, 0 }, 0x1A993 },
};

/* (A poisoned player) its effect.
   Both games. */
void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *player) {
    Obj250L *p;

    if ((p = Effect_AllocForId(7)) != NULL) {
        Effect_SelectVariant(p, 7, -1);
        p->active = 1;
        p->visible = 0;
        p->update = Effect_SpawnUnderOwnerPeriodically;
        p->draw = D_00341EB0;
        p->kind = 0x15;
        p->unk4 = 0;
        p->target = player;
        p->timer0 = (s16)random_number(1) & 0xF;
    }
}

/* The effects some items carry (a glow and the like), started on their thing o.
   File 1 only. */
void func_005AEA90(ItemObj *o, s8 quiet) {
    Mat44 m;
    f32 ofs[3];
    s8 kind;
    s16 n;
    Obj250L *e;
    Obj250L *e2;

    e = NULL;
    {   /* (an inlined byte-wise clear, as in many of the game's functions) */
        u8 *q = (u8 *)ofs;
        s32 k = sizeof(ofs);

        if (q != NULL) {
            do {
                *q++ = 0;
            } while (--k != 0);
        }
    }
    n = 0;
    if (o == NULL) {
        return;
    }
    flmatInit(&m);
    flmatCopy33(&m, (Mat44 *)o->mat);
    switch (o->id) {
    case 0x72:
        ofs[1] = D_00239CE8;
        e = Effect_Spawn(&m, ofs, 0, 0x27, 0, 0x1A193,
                update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 0;
        n = 1;
        break;
    case 0x3200:
        ofs[1] = -1.0f;
        e = Effect_Spawn(&m, ofs, 0xFFFF, 0x7F, 0, 0x1A193,
                update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 6;
        n = 1;
        if (quiet == 0) {
            e->timer2 = e->timer1;
            e->timer1 = 2;
        }
        break;
    case 0x1C:
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = Effect_Spawn(&m, ofs, 0, 0x44, 0, 0x1A193,
                update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 3;
        n = 0xE;
        break;
    case 0x1D:
        ofs[1] = D_00239D08;
        ofs[2] = 3.5f;
        e2 = Effect_Spawn(&m, ofs, 0, 0x40, 0, 0x1A193,
                update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        if (e2 != NULL) {
            e2->target = o;
            e2->unk1FF = 4;
            e2->unk234 = o->id;
            e2->unk23C = 0x15;
        }
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = Effect_Spawn(&m, ofs, 0x20, 0x3F, 0, 0x1A193,
                update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 3;
        n = 0x4E;
        break;
    case 0x135:
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = Effect_Spawn(&m, ofs, 0, 0x43, 0, 0x1A193,
                update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 3;
        n = 0xE;
        break;
    case 0x75:
        ofs[0] = D_00239D0C;
        ofs[1] = D_00239D10;
        e = Effect_Spawn(&m, ofs, 0, 0x91, 0, 0x1A193,
                update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 5;
        if (e != NULL) {
            e->unkEC = 10.0f;
        }
        n = 0xA5;
        break;
    }
    if (e != NULL) {
        e->kind = 0x1C;
        e->target = o;
        e->unk1FF = kind;
        e->unk234 = o->id;
        e->unk23C = n;
    }
}

/* Starts t's effect n (a kind 0x32 effect following t), except for type 1's flagged variants.
   Both games. */
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n) {
    Obj250L *p;

    if (t->kind == 1 && gThingKinds[1].defs[t->def].unk5 == 1) {
        return;
    }
    p = Effect_Alloc(NULL, 0, 1);
    if (p != NULL) {
        p->active = 1;
        p->visible = 0;
        p->update = func_005B99B0;
        p->draw = D_00341EB0;
        p->kind = 0x32;
        p->unk4 = n;
        p->target = t;
    }
}

/* Whether o can load the weapon in slot now (not full, and ammunition of its kinds at hand,
   select_actor_inventory_slot_compatible_with_resource_candidate).
   Both games. */
s32 test_resource_below_capacity_and_available_compatible_inventory_quantity(DrawObjFull *o, s32 slot) {
    u16 w = get_resource_action_class_as_signed_byte_adapter_candidate(slot);
    s16 n;

    if (o->status & 8) {
        return 0;
    }
    if (slot == 0) {
        return 0;
    }
    n = gRoomItems[slot & 0xFF].count;
    if (!(n < ItemSlot_GetInfo(slot)->max)) {
        return 0;
    }
    switch (gWeapons[w].flags & 0x1E0) {
    case 0x20:
    case 0x40:
        if (select_actor_inventory_slot_compatible_with_resource_candidate(o, slot, 0xC) != 0xFF) {
            break;
        }
        /* fall through */
    case 0x80:
    case 0x100:
        if (select_actor_inventory_slot_compatible_with_resource_candidate(o, slot, 1) != 0xFF) {
            break;
        }
        return 0;
    default:
        return 0;
    }
    return 1;
}

#ifdef VERSION_F2
Thing *func_0063E0D0(u8 slot);

void Geom_PitchAndHeadingTo(s16 *angle, f32 *from, f32 *to);

void Angle_Ease(s16 *out, s16 *v, s16 *to, f32 a, f32 b);
#endif

/* Our player's gun elevation (0xBC8) from the stick's up and down (ctrl bits 1, 2): eased toward +-0x1FFF when
   smooth, else set to +-0x2000; a computer partner (offline) aims at its target's thing (0xCDC, an enemy set slot)
   instead, within +-0x2000. File 2 aims that way at the target for our player too while button 0x800 is held,
   easing toward it (from the model's bone 0x84C to the thing's bone 0x551, 80 lower for weapons with flag
   0x1000000).
   Both games. */
#ifdef VERSION_F2
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 smooth) {
    f32 from[3];
    f32 to[3];
    s16 angle[4];
    Thing *t = NULL;
    u8 **bones;
    f32 *b;

    if (o->type == 1) {
        return;
    }
    if (o->kind != gGame.playerNo) {
        return;
    }
    if (is_session_offline() == 1 && VER_LABEL(o->prevCondition, o->isNpc) && single_actor_special_reason_or_slot_flag(o)) {
        o->aimPitch = 0;
        return;
    }
    if (o->unkCDC != 0xFF) {
        t = func_0063E0D0(o->unkCDC);
    }
    if ((is_session_offline() == 1 && VER_LABEL(o->prevCondition, o->isNpc)) || (o->ctrl.cur & 0x800)) {
        if (t != NULL && t->active != 0) {
            *(Vec3 *)from = *(Vec3 *)(*(u8 **)((u8 *)o->model + 0x84C) + 0x30);
            if (t->model == NULL) {
                *(Vec3 *)to = *(Vec3 *)t->pos;
            } else {
                bones = (u8 **)((u8 *)t->model + 0x820);
                if (bones[0] != NULL) {
                    b = (f32 *)(bones[t->unk551] + 0x30);
                } else {
                    b = t->pos;
                }
                *(Vec3 *)to = *(Vec3 *)b;
            }
            if (ItemSlot_GetInfo(o->handItem)->flags & 0x1000000) {
                to[1] -= 80.0f;
            }
            Geom_PitchAndHeadingTo(angle, from, to);
            Angle_Ease(&o->aimPitch, &o->aimPitch, angle, 1.0f, 4.0f);
            if (o->aimPitch > 0x2000) {
                o->aimPitch = 0x2000;
            }
            if (o->aimPitch < -0x2000) {
                o->aimPitch = -0x2000;
            }
        }
        return;
    }
    if (smooth) {
        switch (o->ctrl.cur & 3) {
        case 1:
            Angle_TurnToward(&o->aimPitch, 0x1FFF, 0x492);
            break;
        case 2:
            Angle_TurnToward(&o->aimPitch, -0x1FFF, 0x492);
            break;
        default:
            Angle_TurnToward(&o->aimPitch, 0, 0xAAA);
            break;
        }
    } else {
        switch (o->ctrl.cur & 3) {
        case 1:
            o->aimPitch = 0x2000;
            break;
        case 2:
            o->aimPitch = -0x2000;
            break;
        default:
            o->aimPitch = 0;
            break;
        }
    }
}
#else
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 smooth) {
    s16 angle[4];

    Thing *t;

    u8 k;

    if (o->type == 1) {
        return;
    }

    if (o->kind != gGame.playerNo) {
        return;
    }

    if (is_session_offline() == 1 && o->isNpc) {
        if (single_actor_special_reason_or_slot_flag(o)) {
            o->aimPitch = 0;

            return;
        }

        if (o->unkCDC != 0xFF && (k = D_0071A031[o->unkCDC].v, t = &gEnemyPool[k], t->active != 0)) {
            get_angles_between_bones(o, 0xB, t, D_004001F1[k].v, angle);

            o->aimPitch = angle[0];

            if (o->aimPitch > 0x2000) {
                o->aimPitch = 0x2000;
            }

            if (o->aimPitch < -0x2000) {
                o->aimPitch = -0x2000;
            }
        } else {
            o->aimPitch = 0;
        }

        return;
    }

    if (smooth) {
        switch (o->ctrl.cur & 3) {
        case 1:
            Angle_TurnToward(&o->aimPitch, 0x1FFF, 0x492);

            break;

        case 2:
            Angle_TurnToward(&o->aimPitch, -0x1FFF, 0x492);

            break;

        default:
            Angle_TurnToward(&o->aimPitch, 0, 0xAAA);

            break;
        }
    } else {
        switch (o->ctrl.cur & 3) {
        case 1:
            o->aimPitch = 0x2000;

            break;

        case 2:
            o->aimPitch = -0x2000;

            break;

        default:
            o->aimPitch = 0;

            break;
        }
    }
}
#endif

/* Moves t by its unkC0 vector turned by its rotation. */

/* Sets effect p up as kind 0xF, entry k of D_006D5660 (with b), for owner.
   Both games. */
void func_00554740(Obj250L *p, s32 k, s32 b, DrawObjFull *owner) {
    void *def[2];

    p->kind = 0xF;
    p->unk4 = k;
    p->unk5 = b;
    p->update = func_00554810;
    p->draw = NULL;
    p->unk32[0] = 0;
    p->unk32[1] = owner->character;
    p->flags = D_006D5660[k].flags;
    p->target = owner;
    Effect_SelectVariant(p, D_006D5660[k].id, 0);
    Effect_FindDefinition((s32)p, def, (u16)p->unk206);
    Effect_InitParts(p, def[0], def[1], (p->flags & 0x800) ? 0 : -1);
    FIELD(p, void *, 0x98) = owner;
}

/* An effect's update: step 0 takes its owner's position as its offset and waits 10 frames in
   step 1, then clear_pose_work_active_and_render_flags_then_return_pool_record.
   Both games. */
void func_00553300(Obj250L *e) {
    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->timer0 = 10;
        *(Vec3 *)e->ofs = *(Vec3 *)FIELD(e, DrawObjFull *, 0x28)->pos;
        break;
    case 1:
        if (--e->timer0 <= 0) {
            clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        }
        break;
    }
}

/* An effect's update: step 0 lowers its z by 400; step 1 counts unkC down while unk116 is
   clear.
   Both games. */
void func_00553990(Obj250L *e) {
    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->pos.z -= 400.0f;
        break;
    case 1:
        if (FIELD(e, u8, 0x116) == 0) {
            e->timer0--;
        }
        break;
    }
}

/* An effect's update: step 0 hides it, makes effect 0x55 at its position and tells its owner
   (create_orange_light_task); after 0x4B frames it sets bit 0 of unk115 and clear_pose_work_active_and_render_flags_then_return_pool_record.
   Both games. */
void spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(Obj250L *e) {
    if (e->act[0] == 0) {
        e->act[0] = 1;
        e->visible = 0;
        Effect_SpawnStandard(NULL, &e->pos.x, gEffectMasks[0x55],
                0x55, 0, 0x1A193);
        e->timer3 = 0x4B;
        e->timer0 = 0x4B;
        create_orange_light_task(FIELD(e, void *, 0x28), &e->pos);
    }
    if (e->timer0-- < 0) {
        e->act[0]++;
        FIELD(e, u8, 0x115) |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
    }
}

typedef struct EffectPartTable54 {
    s16 ids[16];
    void *parts[16];
} EffectPartTable54;

typedef struct {
    s16 x, y, z, w;
} Rot3s;

typedef struct {
    Vec3 trans;
    Vec3 scale;
    Rot3s rot;
} PartSample54;

typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[4];
    Vec3 color;
    u8 pad18[4];
    s32 unk1C;
    s32 unk20;
    Vec3 pos;
    Rot3s angle;
    Vec3 scale;
} EffectPiece54;

void Effect_SampleTrackPose(Obj250L *e, PartSample54 *out, u16 group, s32 index);
void Eff_SamplePieceChannels(Obj250L *e, EffectPiece54 *piece);
void VER_LABEL(func_00547E10, Effect_StartSplashOnFloorHit)(Obj250L *e, f32 *pos);

/* Copies or rebuilds a joint-bound effect's parent matrix, samples each part's track and piece channels, places the
   parts in world space and hides the effect once its timer runs out.
   Both games. */
void Effect_UpdateParentJointParts(Obj250L *e) {
    Vec3 ofs;
    Mat44 m;
    PartSample54 ch;
    EffectPartTable54 *pt;
    EffectPiece54 *piece;
    Mat44 *src;
    s32 i;
    s32 id;

    e->timer1 -= 2;
    if (e->timer1 >= 0) {
        src = (Mat44 *)e->target;
        pt = (EffectPartTable54 *)e->partIds;
        if (!(e->timer2 < 0x18)) {
            flmatInit((f32 *)&m);
            src = &m;
            *(Vec3 *)m.m[0] = *(Vec3 *)((u8 *)e + 0x98);
            *(Vec3 *)m.m[1] = *(Vec3 *)&e->scale;
            *(Vec3 *)m.m[2] = *(Vec3 *)e->velocity;
            *(Vec3 *)m.m[3] = *(Vec3 *)((u8 *)e + 0xCC);
        } else {
            *(Vec3 *)((u8 *)e + 0x98) = *(Vec3 *)src->m[0];
            *(Vec3 *)&e->scale = *(Vec3 *)src->m[1];
            *(Vec3 *)e->velocity = *(Vec3 *)src->m[2];
            *(Vec3 *)((u8 *)e + 0xCC) = *(Vec3 *)src->m[3];
        }
        flvecApplyMat33(&ofs.x, e->ofs, (f32 *)src);
        for (i = 0; i < e->nparts; i++) {
            piece = pt->parts[i];
            id = pt->ids[i];
            if (i == 1) {
                *(Vec3 *)&e->unk_C0 = piece->pos;
            }
            if (id != 0 && piece != NULL) {
                ch.trans.x = ch.trans.y = ch.trans.z = 0.0f;
                ch.scale.x = ch.scale.y = ch.scale.z = 1.0f;
                ch.rot.x = ch.rot.y = ch.rot.z = 0;
                Effect_SampleTrackPose(e, &ch, e->unk206, id - 1);
                Eff_SamplePieceChannels(e, piece);
                piece->pos.x = src->m[3][0] + (ofs.x + ch.trans.x);
                piece->pos.y = src->m[3][1] + (ofs.y + ch.trans.y);
                piece->pos.z = src->m[3][2] + (ofs.z + ch.trans.z);
                piece->angle.x = ch.rot.x;
                piece->angle.y = ch.rot.y;
                if (!(piece->flags & 0x800)) {
                    piece->angle.y += e->unk92;
                }
                piece->angle.z = ch.rot.z;
                piece->scale = ch.scale;
                piece->color.x = piece->color.y = piece->color.z = 1.0f;
                piece->unk20 = 0;
                piece->unk1C = 0;
                e->unkF4[i] = 1;
            } else {
                e->unkF4[i] = 0;
            }
            if (i == 1) {
                VER_LABEL(func_00547E10, Effect_StartSplashOnFloorHit)(e, &piece->pos.x);
            }
        }
        e->timer2 += 2;
    } else {
        e->visible = 0;
        e->act[0] = 2;
    }
}

#ifdef VERSION_F1
typedef struct {
    u8 unk0[0x36];
    u16 itemId;         /* 0x36 */
    u8 unk38[0x200 - 0x38];
    Vec3 pos;           /* 0x200 */
    Vec3 initVel;       /* 0x20C */
    u8 unk218[4];
    s16 rot[3];         /* 0x21C */
    u8 unk222[2];
    Rot3s rotVel;       /* 0x224 */
    u8 unk22C[0x23C - 0x22C];
    u32 flags;          /* 0x23C */
} HeldItemObj;

typedef struct {
    HeldItemObj *obj;
    u8 pad[0x3C - 4];
} HeldItemSlot;

typedef struct {
    s8 active;
    s8 visible;         /* 0x01 */
    u8 pad2;
    u8 slot;            /* 0x03 */
    u8 pad4[4];
    u8 state;           /* 0x08 */
    u8 pad9[3];
    s16 timer;          /* 0x0C */
    u8 padE[4];
    s16 done;           /* 0x12 */
    u8 pad14[0x28 - 0x14];
    void *owner;        /* 0x28 */
    u8 pad2C[0x38 - 0x2C];
    Vec3 pos;           /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 heading;        /* 0x92 */
    u8 pad94[4];
    Rot3s rotVel;       /* 0x98 */
    u8 padA0[0xC0 - 0xA0];
    Vec3 vel;           /* 0xC0 */
    u8 padCC[0x114 - 0xCC];
    u8 hitInfo[8];      /* 0x114: [1]=flags, [2]=hit, [3..6]=parts */
    u8 pad11C[0x160 - 0x11C];
    Vec3 normal;        /* 0x160 */
} ThrownHeldWork;

extern HeldItemSlot D_003967EC[];
/* match: volatile so the contact byte is reloaded after clearing bit 0 of hitInfo[1]. */
extern volatile u8 D_006D55F0[][3];
extern f32 D_00239CF0;
extern f32 D_00239D54;

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void construct_actor_surface_tagged_orange(void *owner, Vec3 *pos);
void route_packed_sound_byte(void *w, u8 snd);
void attach_contact_descriptor_from_three_banks_to_owner_packet(void *w, u8 a, s32 b);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

/* Steps a thrown held item's flight, wall bounce or break, sound/contact response and spin, updating its item object
   until it settles.
   File 1 only. */
void PoseWork_TickThrownHeldItem(ThrownHeldWork *w) {
    u8 kind;
    u8 hit;
    Vec3 floorPos;
    Vec3 refl;
    s32 i;
    HeldItemObj *it = D_003967EC[w->slot].obj;
    u8 *hi;

    if (it == NULL || (it->flags & 0x20000)) {
        w->state = 0xFF;
    }
    hi = w->hitInfo;
    switch (w->state) {
    case 0:
        w->state++;
        w->visible = 0;
        w->timer = 60;
        w->vel = it->initVel;
        w->rotVel = it->rotVel;
        it->rot[1] += w->heading;
        /* fallthrough */
    case 1:
        w->timer -= (s16)(1 << gOptions.halfRate);
        if (w->timer < 0) {
            w->state++;
        } else if ((hit = w->hitInfo[2]) != 0) {
            switch (it->itemId) {
            case 0x72:
                floorPos = w->pos;
                floorPos.y = 3.0f + Coll_GetFloorHeight(&floorPos.x, &kind, 0xFF);
                if (kind != 0xFF) {
                    create_shot(w->owner, 0, 0x14, 0x6A, 0, &floorPos.x, 2);
                    construct_actor_surface_tagged_orange(w->owner, &floorPos);
                }
                /* fallthrough */
            case 0x9C:
            case 0x9F:
            case 0x9D:
            case 0x9E:
            case 0x9B:
                for (i = 0; i < 6; i++) {
                    if (it->itemId == D_006D55F0[i][0]) {
                        if (hi[3] == 0xFF && hi[4] == 0xFF && hi[5] == 0xFF && hi[6] == 0xFF &&
                            (hi[2] == 1 || hi[2] == 2)) {
                            route_packed_sound_byte(w, D_006D55F0[i][2]);
                        }
                        if (D_006D55F0[i][1] != 0) {
                            w->hitInfo[1] &= 0xFE;
                            attach_contact_descriptor_from_three_banks_to_owner_packet(w, D_006D55F0[i][1], 0);
                        }
                        break;
                    }
                }
                w->state++;
                break;
            default:
                if (w->hitInfo[3] == 0xFF && w->hitInfo[4] == 0xFF && w->hitInfo[5] == 0xFF && w->hitInfo[6] == 0xFF) {
                    if (hit == 1) {
                        flvecOuterProduct(&refl, &w->normal, &w->vel);
                        Vec3_Scale(&refl.x, &refl.x, 2.0f);
                        flvecOuterProduct(&refl, &refl, &w->normal);
                        Vec3_Sub(&refl.x, &refl.x, &w->vel.x);
                        w->vel.x = D_00239CF0 * refl.x;
                        w->vel.z = D_00239CF0 * refl.z;
                    } else {
                        w->state++;
                    }
                } else {
                    w->vel.x *= D_00239D54;
                    w->vel.z *= D_00239D54;
                }
                break;
            }
            w->hitInfo[2] = 0;
        }
        w->vel.y -= (gOptions.halfRate != 0) ? 2.0f : 1.0f;
        func_003404F0(&w->pos.x, &w->pos.x, &w->vel.x);
        it->pos = w->pos;
        it->rot[0] += w->rotVel.x;
        it->rot[1] += w->rotVel.y;
        it->rot[2] += w->rotVel.z;
        break;
    case 2:
        if (it != NULL) {
            it->flags |= 0x40000000;
        }
        /* fallthrough */
    default:
        w->hitInfo[1] |= 1;
        w->done = 1;
        break;
    }
}
#endif

