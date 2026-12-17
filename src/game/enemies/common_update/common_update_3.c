// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > common update > common_update_3.c */
/* What every enemy shares: how it stands on slopes, its floor, turning, what it holds on to, and moving them all. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "common_update.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"

/* An object whose first byte says it is in use. */
typedef struct {
    s8 active;
    u8 unk1[0x1EF];
} Obj1F0View;

/* The same, for a pool of smaller objects. */
typedef struct {
    s8 active;
    u8 unk1[0xBF];
} ObjC0View;

extern Thing D_003FFCA0[50];        /* the enemies */
extern Thing *D_0023BDF4;           /* the first of them in use */
extern Npc D_003E8230[];            /* the NPCs */
extern DrawObjFull D_00476DD0[];    /* the players */
extern u8 D_0023BF7C;           /* frames per game frame */
extern u16 D_0023AC80[2];       /* the slope's headings: across, then down */
extern f32 D_00239CE4;          /* a tiny x */
extern Obj1F0View D_003BD5B0[];
extern ObjC0View D_003E6A30[];
extern u8 D_006F7B20[];         /* per enemy type: seconds it holds on to who hit it */
extern EnemySet D_0071A030[];
extern void *D_006F74F0[];
void Char_MoveCollSphere(Thing *t);
void func_006050D0(Thing *t);
void Char_FindFloor(Thing *t, f32 *p, s32 want);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Coll_PutOnFloor(const f32 *p, f32 *m, s32 want);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void *Thing_GetHeldObject(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(void *o);
u16 lookup_actor_motion_variant_through_current_descriptor_adapter_candidate(Thing *t, u16 id);
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);

/* How thing t stands on the slope of the floor under p: -1 across it, 0 along it, 1 facing down
   it (by the turn from its heading to the slope's, D_0023AC80); 0 off a kind-1 floor. */
s8 classify_floor_basis_up_heading_relative_to_work_yaw_candidate(Thing *t, f32 *p) {
    f32 v[3];
    f32 n[4];
    f32 m[16];
    u32 i;
    s32 d;
    u8 kind;
    u8 r = 0xFF;

    Coll_GetFloorHeight(p, &kind, 1);
    if (kind != 1) {
        return 0;
    }
    Coll_PutOnFloor(p, m, 0xFF);
    v[1] = 1.0f;
    v[0] = 0.0f;
    v[2] = 0.0f;
    flvecApplyMat33(n, v, m);
    if (n[0] == 0.0f) {
        n[0] = D_00239CE4;
    }
    d = (s16)flAbs((s16)(t->rot[1] - (s16)flConvertRtoS(flArcTan2(n[0], n[2])))) & 0xFFFF;
    for (i = 0; i < 2; i++) {
        if (d < D_0023AC80[i]) {
            break;
        }
    }
    switch (i) {
    case 0:
        r = 0xFF;
        break;
    case 1:
        r = 0;
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

/* Turns t (rot[1]) by diff when within step either way (1), else by step towards it (0). */
u8 Thing_TurnBy(Thing *t, s16 diff, s16 step) {
    u8 r;

    if (diff <= step && diff >= -step) {
        t->rot[1] += diff;
        r = 1;
    } else {
        if (diff > 0) {
            t->rot[1] += step;
        } else {
            t->rot[1] -= step;
        }
        r = 0;
    }
    return r;
}

/* Finds the floor under t, and whether the point it leans on is over a slope: s[1] 0 is 18 ahead of it, -1 18 behind
   it, 1 its middle. Keeps the answer in s[1] and in unk174. */
void update_surface_and_probe_signed_offset_state_candidate(Thing *t, s8 *s) {
    f32 p[3];
    f32 v[4];
    f32 w[3];
    u8 kind;

    Char_FindFloor(t, t->pos, 0xFF);
    if (t->unk174 == 1) {
        t->unk170 = Coll_GetFloorHeight(t->pos, &kind, 1);
    }
    if (t->unkBA5 == 0) {
        t->pos[1] = t->unk170;
    }
    switch (s[1]) {
    case 0:
        v[2] = 18.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        Thing_RotateVector(t, v, w);
        p[0] = t->pos[0] + w[0];
        p[1] = t->pos[1];
        p[2] = t->pos[2] + w[2];
        break;
    case 1:
        *(Vec3 *)p = *(Vec3 *)t->pos;
        break;
    case -1:
        v[2] = -18.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        Thing_RotateVector(t, v, w);
        p[0] = t->pos[0] + w[0];
        p[1] = t->pos[1];
        p[2] = t->pos[2] + w[2];
        break;
    }
#ifdef VERSION_F2
    if ((s[1] = classify_floor_basis_up_heading_relative_to_work_yaw_candidate(t, p)) != 0) {
#else
    if ((s[1] = classify_floor_basis_up_heading_relative_to_work_yaw_candidate(t, p)) == 0) {
        t->unk174 = 0;
    } else {
#endif
        t->unk174 = 1;
    }
}

/* Once its set's flag 0x20 is raised, clears it and makes the player or NPC that number unkC26 stands for the target
   of t, for as long as D_006F7B20 gives its type (none: 0). Returns whether it did. */
s32 consume_category_pending_target_rebind_and_restore_score_hold_candidate(Thing *t) {
    s16 n;
    DrawObjFull *p;

    if (!(D_0071A030[t->set].unk45 & 0x20)) {
        return 0;
    }
    D_0071A030[t->set].unk45 &= ~0x20;
    n = D_006F7B20[t->kind];
    if (n == 0) {
        return 0;
    }
    func_006050D0(t);
    t->unkC30 = n * (s16)(60 / D_0023BF7C);
    FIELD(t, s16, VER(0xC32, 0xC50)) = 300 / D_0023BF7C;
    t->unkC94 |= 0x20;
    p = &D_00476DD0[t->unkC26];
    if (p->type == 0) {
        t->target = &D_00476DD0[p->unk6];
        t->unkC25 = 0;
    } else {
        t->target = &D_003E8230[p->unk6];
        t->unkC25 = 1;
    }
    t->unkBF8[(u8)t->unkC25][t->unkC26] = 0x1FFF;
    return 1;
}

/* Clears flag 0x20 of an enemy set. */
void clear_work_byte45_bit20_candidate(EnemySet *set) {
    set->unk45 &= ~0x20;
}

/* When t owns the room, already holds flag 0x20, is not scripted, and notices its partner within sightRange, binds that
   player or NPC as t->target with interest 0x1FFF and seeds its hold timers. */
s32 Enemy_TakeNoticedTarget(Thing *t, s32 flag) {
    Thing *src;
    s16 mult;

    if ((u8)test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        return 0;
    }
    if (!(t->enemyFlags & 0x20)) {
        return 0;
    }
    if (t->scripted == 1) {
        return 0;
    }
    src = t->partner;
    if (Thing_Notices(t, src, 0x10000, flag, t->sightRange) != 0) {
        func_006050D0(t);
        t->targetIndex = src->kind;
        if (src->type == 0) {
            t->target = &D_00476DD0[src->index];
            t->targetIsNpc = 0;
        } else {
            t->target = &D_003E8230[src->index];
            t->targetIsNpc = 1;
        }
        t->interest[t->targetIsNpc][t->targetIndex] = 0x1FFF;
        t->enemyFlags |= 0x20;
        D_0071A030[t->set].dead |= 0x20;
        mult = D_0023AFC8[random_number(0) & 7];
        t->unkC30 = mult * (s16)(60 / D_0023BF7C);
        ((TargetHoldView *)t)->holdTimer = 300 / D_0023BF7C;
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Who or what hit t: the character, enemy or object that bytes 0x14A (its kind) and 0x14B (its number) name, else
   bytes 0x148 and 0x149. Kind 0 is a player, 1 an NPC, 2 the enemy of a set, 9 and 5 an object of two pools, when in
   use. */
void *Thing_GetHeldObject(Thing *t) {
    void *p = NULL;
    u8 i;

    switch (t->parts2[10]) {
    case 0:
        p = &D_00476DD0[t->parts2[11]];
        break;
    case 1:
        p = &D_003E8230[t->parts2[11]];
        break;
    case 2:
        for (i = 0; i < 50; i++) {
            if (D_003FFCA0[i].active != 0 &&
                t->parts2[11] == D_003FFCA0[i].set) {
                p = &D_003FFCA0[i];
                break;
            }
        }
        break;
    case 9:
        if (D_003BD5B0[t->parts2[11]].active != 0) {
            p = &D_003BD5B0[t->parts2[11]];
        }
        break;
    case 5:
        if (D_003E6A30[t->parts2[11]].active != 0) {
            p = &D_003E6A30[t->parts2[11]];
        }
        break;
    default:
        switch (t->parts2[8]) {
        case 0:
            p = &D_00476DD0[t->parts2[9]];
            break;
        case 1:
            p = &D_003E8230[t->parts2[9]];
            break;
        case 2:
            for (i = 0; i < 50; i++) {
                if (D_003FFCA0[i].active != 0 &&
                    t->parts2[9] == D_003FFCA0[i].set) {
                    p = &D_003FFCA0[i];
                    break;
                }
            }
            break;
        case 9:
            if (D_003BD5B0[t->parts2[9]].active != 0) {
                p = &D_003BD5B0[t->parts2[9]];
            }
            break;
        case 5:
            if (D_003E6A30[t->parts2[9]].active != 0) {
                p = &D_003E6A30[t->parts2[9]];
            }
            break;
        }
        break;
    }
    return p;
}

/* Answers a hit: remembers who or what hit t, runs the handler for the kind of hit (0x141) with a, and calls
   clear_class_zero_actor_d2c_word_candidate for the one who hit it. */
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, s32 a) {
    void *p = Thing_GetHeldObject(t);

    t->attacker = p;
    ((void (*)(Thing *, u8))D_006F74F0[t->parts2[1]])(t, a);
    clear_class_zero_actor_d2c_word_candidate(p);
}

/* Moves every enemy: by what carries it (0x54A bit 5) or into the walls, then onto its floor. Types 1, 0x29 and 0x2D
   have their own way to stand on a floor. */
void walk_secondary_actor_list_apply_collision_and_surface_state_candidate(void) {
    Thing *t;
    u8 kind;

    for (t = D_0023BDF4; t != NULL; t = t->next) {
        if (t->unk54A & 0x20) {
            t->pos[0] += t->unkB28[0];
            t->pos[1] += t->unkB28[1];
            t->pos[2] += t->unkB28[2];
        } else {
            Char_MoveCollSphere(t);
        }
        switch (t->kind) {
        case 1:
            update_surface_and_probe_signed_offset_state_candidate(t, (s8 *)t + VER(0xD44, 0xD5C));
            break;
        case 0x29:
            update_surface_and_probe_signed_offset_state_candidate(t, (s8 *)t + VER(0xD38, 0xD50));
            break;
        case 0x2D:
            update_surface_and_probe_signed_offset_state_candidate(t, (s8 *)t + VER(0xD24, 0xD3C));
            break;
        default:
            Char_FindFloor(t, t->pos, 0xFF);
            if (t->unk174 == 1) {
                t->unk170 = Coll_GetFloorHeight(t->pos, &kind, 1);
            }
            if (t->unkBA5 == 0) {
                t->pos[1] = t->unk170;
            }
            break;
        }
    }
}

/* One of the ids in list at random (0xFFFF ends it), out of the first 16 that
   lookup_actor_motion_variant_through_current_descriptor_adapter_candidate accepts for t; 0 when it accepts none. */
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, u16 *list) {
    u16 ok[16];
    s32 n = 0;

    while (*list != 0xFFFF && n < 16) {
        if (lookup_actor_motion_variant_through_current_descriptor_adapter_candidate(t, *list) != 0) {
            ok[n++] = *list;
        }
        list++;
    }
    if (n != 0) {
        n = ok[random_number(1) % n];
    }
    return n;
}

/* Returns 1 once a second for an enemy that is ours to run (unkC39 counts the frames), 0 otherwise. */
s32 pulse_and_reset_actor_c39_counter_after_clock_scaled_threshold_candidate(Thing *t) {
    u8 n;

    if ((u8)test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        return 0;
    }
    n = t->unkC39 + 1;
    t->unkC39 = n;
    if (n > 60 / D_0023BF7C) {
        t->unkC39 = 0;
        return 1;
    }
    return 0;
}
