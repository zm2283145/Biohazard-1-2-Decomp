// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > not_sorted_yet_17.c */
/* Making effects. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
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

/* (weapon flags, D_006E5940: 0x1E0 its class) */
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
    u8 pad[0xD90 - 1];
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

extern EffWeapon D_006E5940[];
extern SetSlotByte D_0071A031[];        /* an enemy set slot's thing */
extern ThingByte D_004001F1[];          /* a thing's bone others aim at (0x551) */
extern Thing D_003FFCA0[50];
extern EffectKindF D_006D5660[];
void tick_owner_floor_effect(Obj250L *p);
void update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate(Obj250L *p);
void func_005B99B0(Obj250L *p);
s16 get_resource_action_class_as_signed_byte_adapter_candidate(s32 slot);
ItemInfo *ItemSlot_GetInfo(s32 i);
u8 select_actor_inventory_slot_compatible_with_resource_candidate(DrawObjFull *o, s32 slot, s32 kind);
s32 single_actor_special_reason_or_slot_flag(DrawObjFull *o);
void func_00346E40(DrawObjFull *o, s32 bone, Thing *t, u8 at, s16 *angle);
void func_00346BB0(s16 *v, s32 to, s32 step);
void func_00554810(Obj250L *p);
void clear_pose_work_active_and_render_flags_then_return_pool_record(Obj250L *e);
void create_orange_light_task(void *owner, Vec3 *pos);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant);
void resolve_global_scene_track_header_and_relative_group_pointer(s32 unused, void **out, s32 n);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);

/* (A poisoned player) its effect. */
void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *player) {
    Obj250L *p;

    if ((p = create_render_work_for_resolved_resource_candidate(7)) != NULL) {
        select_render_work_resource_variant_candidate(p, 7, -1);
        p->unk0 = 1;
        p->unk1 = 0;
        p->update = tick_owner_floor_effect;
        p->draw = D_00341EB0;
        p->kind = 0x15;
        p->unk4 = 0;
        p->target = player;
        p->unkC = (s16)random_number(1) & 0xF;
    }
}

/* The effects some items carry (a glow and the like), started on their thing o. */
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
        e = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0, 0x27, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 0;
        n = 1;
        break;
    case 0x3200:
        ofs[1] = -1.0f;
        e = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0xFFFF, 0x7F, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 6;
        n = 1;
        if (quiet == 0) {
            e->unk10 = e->unkE;
            e->unkE = 2;
        }
        break;
    case 0x1C:
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0, 0x44, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 3;
        n = 0xE;
        break;
    case 0x1D:
        ofs[1] = D_00239D08;
        ofs[2] = 3.5f;
        e2 = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0, 0x40, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        if (e2 != NULL) {
            e2->target = o;
            e2->unk1FF = 4;
            e2->unk234 = o->id;
            e2->unk23C = 0x15;
        }
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0x20, 0x3F, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 3;
        n = 0x4E;
        break;
    case 0x135:
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0, 0x43, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
        kind = 3;
        n = 0xE;
        break;
    case 0x75:
        ofs[0] = D_00239D0C;
        ofs[1] = D_00239D10;
        e = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, 0, 0x91, 0, 0x1A193, update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate);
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

/* Starts t's effect n (a kind 0x32 effect following t), except for type 1's flagged variants. */
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n) {
    Obj250L *p;

    if (t->kind == 1 && D_00357500[1].defs[t->def].unk5 == 1) {
        return;
    }
    p = func_00620280(NULL, 0, 1);
    if (p != NULL) {
        p->unk0 = 1;
        p->unk1 = 0;
        p->update = func_005B99B0;
        p->draw = D_00341EB0;
        p->kind = 0x32;
        p->unk4 = n;
        p->target = t;
    }
}

/* Whether o can load the weapon in slot now (not full, and ammunition of its kinds at hand,
   select_actor_inventory_slot_compatible_with_resource_candidate). */
s32 test_resource_below_capacity_and_available_compatible_inventory_quantity(DrawObjFull *o, s32 slot) {
    u16 w = get_resource_action_class_as_signed_byte_adapter_candidate(slot);
    s16 n;

    if (o->unkBA0 & 8) {
        return 0;
    }
    if (slot == 0) {
        return 0;
    }
    n = D_003967D0[slot & 0xFF].unk24;
    if (!(n < ItemSlot_GetInfo(slot)->max)) {
        return 0;
    }
    switch (D_006E5940[w].flags & 0x1E0) {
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

void func_00346CD0(s16 *angle, f32 *from, f32 *to);

void Angle_Ease(s16 *out, s16 *v, s16 *to, f32 a, f32 b);
#endif

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
/* Our player's gun elevation (0xBC8) from the stick's up and down (ctrl bits 1, 2): eased toward +-0x1FFF when
   smooth, else set to +-0x2000; a computer partner (offline) aims at its target's thing (0xCDC, an enemy set slot)
   instead, within +-0x2000. File 2 aims that way at the target for our player too while button 0x800 is held,
   easing toward it (from the model's bone 0x84C to the thing's bone 0x551, 80 lower for weapons with flag
   0x1000000). */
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
    if (o->kind != D_0048BF60.unk1D) {
        return;
    }
    if (is_idle() == 1 && o->unkB9C && single_actor_special_reason_or_slot_flag(o)) {
        o->unkBC8 = 0;
        return;
    }
    if (o->unkCDC != 0xFF) {
        t = func_0063E0D0(o->unkCDC);
    }
    if ((is_idle() == 1 && o->unkB9C) || (o->ctrl.cur & 0x800)) {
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
            if (ItemSlot_GetInfo(o->unkC7C)->flags & 0x1000000) {
                to[1] -= 80.0f;
            }
            func_00346CD0(angle, from, to);
            Angle_Ease(&o->unkBC8, &o->unkBC8, angle, 1.0f, 4.0f);
            if (o->unkBC8 > 0x2000) {
                o->unkBC8 = 0x2000;
            }
            if (o->unkBC8 < -0x2000) {
                o->unkBC8 = -0x2000;
            }
        }
        return;
    }
    if (smooth) {
        switch (o->ctrl.cur & 3) {
        case 1:
            func_00346BB0(&o->unkBC8, 0x1FFF, 0x492);
            break;
        case 2:
            func_00346BB0(&o->unkBC8, -0x1FFF, 0x492);
            break;
        default:
            func_00346BB0(&o->unkBC8, 0, 0xAAA);
            break;
        }
    } else {
        switch (o->ctrl.cur & 3) {
        case 1:
            o->unkBC8 = 0x2000;
            break;
        case 2:
            o->unkBC8 = -0x2000;
            break;
        default:
            o->unkBC8 = 0;
            break;
        }
    }
}
#else
/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 smooth) {
    s16 angle[4];

    Thing *t;

    u8 k;

    if (o->type == 1) {
        return;
    }

    if (o->kind != D_0048BF60.unk1D) {
        return;
    }

    if (is_idle() == 1 && o->isNpc) {
        if (single_actor_special_reason_or_slot_flag(o)) {
            o->unkBC8 = 0;

            return;
        }

        if (o->unkCDC != 0xFF && (k = D_0071A031[o->unkCDC].v, t = &D_003FFCA0[k], t->active != 0)) {
            func_00346E40(o, 0xB, t, D_004001F1[k].v, angle);

            o->unkBC8 = angle[0];

            if (o->unkBC8 > 0x2000) {
                o->unkBC8 = 0x2000;
            }

            if (o->unkBC8 < -0x2000) {
                o->unkBC8 = -0x2000;
            }
        } else {
            o->unkBC8 = 0;
        }

        return;
    }

    if (smooth) {
        switch (o->ctrl.cur & 3) {
        case 1:
            func_00346BB0(&o->unkBC8, 0x1FFF, 0x492);

            break;

        case 2:
            func_00346BB0(&o->unkBC8, -0x1FFF, 0x492);

            break;

        default:
            func_00346BB0(&o->unkBC8, 0, 0xAAA);

            break;
        }
    } else {
        switch (o->ctrl.cur & 3) {
        case 1:
            o->unkBC8 = 0x2000;

            break;

        case 2:
            o->unkBC8 = -0x2000;

            break;

        default:
            o->unkBC8 = 0;

            break;
        }
    }
}
#endif

/* Moves t by its unkC0 vector turned by its rotation. */

/* Sets effect p up as kind 0xF, entry k of D_006D5660 (with b), for owner. */
void func_00554740(Obj250L *p, s32 k, s32 b, DrawObjFull *owner) {
    void *def[2];

    p->kind = 0xF;
    p->unk4 = k;
    p->unk5 = b;
    p->update = func_00554810;
    p->draw = NULL;
    p->unk32[0] = 0;
    p->unk32[1] = owner->unkB98;
    p->flags = D_006D5660[k].flags;
    p->target = owner;
    select_render_work_resource_variant_candidate(p, D_006D5660[k].id, 0);
    resolve_global_scene_track_header_and_relative_group_pointer((s32)p, def, (u16)p->unk206);
    initialize_render_work_child_matrix_records_candidate(p, def[0], def[1], (p->flags & 0x800) ? 0 : -1);
    FIELD(p, void *, 0x98) = owner;
}

/* An effect's update: step 0 takes its owner's position as its offset and waits 10 frames in
   step 1, then clear_pose_work_active_and_render_flags_then_return_pool_record. */
void func_00553300(Obj250L *e) {
    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->unkC = 10;
        *(Vec3 *)e->ofs = *(Vec3 *)FIELD(e, DrawObjFull *, 0x28)->unk38;
        break;
    case 1:
        if (--e->unkC <= 0) {
            clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        }
        break;
    }
}

/* An effect's update: step 0 lowers its z by 400; step 1 counts unkC down while unk116 is
   clear. */
void func_00553990(Obj250L *e) {
    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->pos.z -= 400.0f;
        break;
    case 1:
        if (FIELD(e, u8, 0x116) == 0) {
            e->unkC--;
        }
        break;
    }
}

/* An effect's update: step 0 hides it, makes effect 0x55 at its position and tells its owner
   (create_orange_light_task); after 0x4B frames it sets bit 0 of unk115 and clear_pose_work_active_and_render_flags_then_return_pool_record. */
void spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(Obj250L *e) {
    if (e->unk8[0] == 0) {
        e->unk8[0] = 1;
        e->unk1 = 0;
        create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, &e->pos.x, D_006DE480[0x55], 0x55, 0, 0x1A193);
        e->unk12 = 0x4B;
        e->unkC = 0x4B;
        create_orange_light_task(FIELD(e, void *, 0x28), &e->pos);
    }
    if (e->unkC-- < 0) {
        e->unk8[0]++;
        FIELD(e, u8, 0x115) |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
    }
}
