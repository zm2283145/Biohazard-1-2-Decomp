/* FILE 1 ONLY | game > enemies > scissortail > scissortail_f1.c */
/* Scissortail (type 36).
 *
 * t->unkBA3 says how it is aligned: 0 upright on the floor, 1 or 2 to the normal of the surface it clings to. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"

/* Four angles copied as one value. */
typedef struct {
    s16 v[4];
} Angles;

/* A kind of weapon (0x44 bytes): its flags. */
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} ActionWeaponRow;

/* Where an enemy comes back into a room, from the room's respawn points (.epp). */
typedef struct {
    u8 kind;
    u8 pad1;
    u16 yaw;
    s32 pos[3];
} RelocDescriptor;

/* The scissortail's own two bytes: the probe point it has reached, and whether it has one. */
typedef struct {
    u8 pad0[0xD2E];
    u8 unkD2E;
    u8 unkD2F;
} ProbeView;

extern void (*D_006DE5C0[])(Thing *t);  /* its actions */
extern u8 D_006DE6A8[];
extern f32 D_00239E34;
extern ActionWeaponRow D_006E5940[];
extern u8 D_00389695[];
extern s32 D_0038965C[];
extern u8 D_0023BF7C;                   /* frames per game frame */
extern EnemySet D_0071A030[];
extern f32 D_00239D80;
extern f32 D_00239D14;
extern f32 D_00239D7C;
extern u8 D_00386310[];
extern Vec3 D_006DE7B0;
extern f32 D_006DE6C0[];
extern f32 D_006DE6C8[];

void accumulate_aligned_root_translation(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void decrement_actor_c2e_timer(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void func_00577870(Thing *t, void *defs, void *ks);
void func_00629340(Thing *t);
s32 func_006295B0(Thing *t);
void func_00629B30(Thing *t);
void func_00629C30(Thing *t);
void func_00629F70(Thing *t);
void func_0062AE20(Thing *t);
s16 heading_to_target_aligned(void *v, f32 *target);
void hide_c37_actor_and_periodically_request_state_e_under_room_owner_gate_candidate(Thing *t);
void *memset(void *p, s32 c, u32 n);
f32 Thing_UpdateTargetDistance(Thing *t, void *target);
s8 func_00581A00(s32 item, DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
void Char_TidyItems(DrawObjFull *o);
void func_006290E0(Thing *t, s32 act, s32 step);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 n);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 get_first_room_owner(u16 room);
RelocDescriptor *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void choose_actor_approach_or_attack_state_from_target_distance_bearing_and_alignment_mode(Thing *t);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from,
                                                                                           const f32 *to,
                                                                                           f32 *hit, f32 *normal, s32 mask,
                                                                                           s32 b, s32 *kind);

/* The scissortail's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of
   its current action, moves it and keeps it above the floor. Outside scenario 6 a live one of variant 0 also has bones
   41 and 42 scaled. */
void update_aligned_actor(Thing *t) {
    DrawObjFull *target;
    s32 r;
    s32 step;
    f32 lowest;

    *(f32 *)&t->unkD1C[0xC] = t->unk170;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Angles *)t->prevRot = *(Angles *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    target = t->target;
    if (target != NULL) {
        t->unkBD4 = Thing_UpdateTargetDistance(t, target);
        t->unkBD8 = heading_to_target_aligned(t, target->unk38) - t->rot[1];
    }
    decrement_actor_c2e_timer(t);
    if (t->unk13F != 0) {
        r = func_006295B0(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                func_00629340(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0 || t->unkC37 != 0) {
        t->unkC94 |= 0x301;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC29 = t->unkBA3;
    D_006DE5C0[t->act[0]](t);
    if (t->unkC82 == 0) {
        accumulate_aligned_root_translation(t);
    } else {
        memset(t->pad0C0, 0, 0xC);
    }
    if (t->unkC37 != 0) {
        t->shadow = 0;
    } else {
        t->shadow = 1;
    }
    func_0062AE20(t);
    hide_c37_actor_and_periodically_request_state_e_under_room_owner_gate_candidate(t);
    if (t->unkBA3 == 1) {
        t->unk54A |= 4;
    }
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006DE6A8, t->unkCD8);
    if (t->unkBA3 != 0) {
        t->unkBA5 = 1;
    }
    /* match: steps 6 and 7, and 0xA and 0xB, as ranges; plain tests compile another way. */
    if (t->act[0] == 1 &&
        (t->act[1] == 2 || (u32)(t->act[1] - 6) <= 1 || (u32)(t->act[1] - 0xA) <= 1 || t->act[1] == 0x10) &&
        t->act[2] != 0) {
        switch (t->unkBA3) {
        case 0:
            func_00629C30(t);
            break;
        case 1:
            func_00629F70(t);
            break;
        }
    }
    if (t->act[1] != 0xF) {
        step = t->unkBA3;
        if (step != 2) {
            if (step == 1) {
                lowest = *(f32 *)&t->unkD1C[0xC] + 50.0f * t->scale[2];
                if (t->pos[1] < lowest) {
                    t->pos[1] = lowest;
                }
            }
            func_00629B30(t);
        }
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    if (D_003065AA[0] != 6 && t->hp > 0 && t->def == 0) {
        flmatScale33(((FlBone **)t->model->unk820)[41]->local[0], D_00239E34);
        flmatScale33(((FlBone **)t->model->unk820)[42]->local[0], D_00239E34);
    }
}

/* Fades it out over a second, with sound 0x11; then starts action 5, step 6, notes 7 in its enemy set and tells the
   others. */
void fade_actor_out_with_sound(Thing *t) {
    s32 fade;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = *(s16 *)t->unkC = 0x3C / D_0023BF7C;
        request_spatial_actor_sound_bank12(t, 0x11, 0);
        break;
    case 1:
        if (--t->unkE <= 0) {
            func_006290E0(t, 5, 6);
            t->unkC2B = 7;
            D_0071A030[t->set].unk2A = 7;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        } else {
            fade = t->unkE * 0xFF / *(s16 *)t->unkC;
            t->color[3] = t->color[0] = t->color[1] = t->color[2] = fade;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 0.0f);
}

/* Hides it with full health, then, once D_00386310 has no entry for its set, puts it at its respawn point (number
   0xBB5) and starts the step of action 5 that point's kind asks for. */
void relocate_actor_to_room_slot(Thing *t) {
    ProbeView *v = (ProbeView *)t;
    RelocDescriptor *desc;
    s8 state;

    t->unkBA5 = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->hp = t->maxHp;
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        v->unkD2F = 0;
        v->unkD2E = 0;
        break;
    case 1:
        if (D_00386310[t->set] == 0xFF) {
            desc = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(D_00306590.unk1C,
                                                                                      D_00306590.unk1E, t->unkBAC[9]);
            if (desc != NULL) {
                t->pos[0] = desc->pos[0];
                t->pos[1] = desc->pos[1];
                t->pos[2] = desc->pos[2];
                t->rot[1] = desc->yaw;
                switch (desc->kind) {
                case 2:
                    func_006290E0(t, 5, 7);
                    break;
                case 4:
                    func_006290E0(t, 5, 8);
                    break;
                default:
                    t->act[2]++;
                    break;
                }
                if (t->act[0] == 5) {
                    state = t->act[1] + 1;
                    t->unkC2B = state;
                    D_0071A030[t->set].unk2A = state;
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
                }
            } else {
                t->act[2]++;
            }
        }
        break;
    case 2:
        break;
    }
}

/* Picks the next action from what it can do to its target: come closer, wait near it or attack, at random for some of
   the answers. Returns the answer, 0 with no target. */
s32 choose_state_from_response(Thing *t) {
    DrawObjFull *target = t->target;
    s32 code;

    if (target == NULL) {
        return 0;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x2AA8, 0x19,
                                                                                        ((DrawObjFull *)t)->unkBC0);
    switch (code) {
    case 1:
        t->act[0] = 1;
        if ((random_number(1) & 0xF) < 0xA) {
            t->act[1] = 6;
        } else {
            t->act[1] = 7;
        }
        break;
    case 2:
        t->act[0] = 1;
        t->act[1] = 9;
        break;
    case 3:
        if ((random_number(1) & 0xF) < 0xA && !(target->unkBA0 & 0x02000000) && t->unkBE8[0] != 2) {
            choose_actor_approach_or_attack_state_from_target_distance_bearing_and_alignment_mode(t);
        } else if (t->unkBD4 <= t->unkBBC) {
            t->act[0] = 1;
            t->act[1] = 5;
        } else {
            t->act[0] = 1;
            t->act[1] = 4;
        }
        break;
    case 4:
        choose_actor_approach_or_attack_state_from_target_distance_bearing_and_alignment_mode(t);
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 4;
        break;
    }
    return code;
}

/* On the floor with byte 0xC38 set, one that is ours to run sometimes starts action 1, step 0xD: 4, 8, 20 or 80 times
   in 100, more often the less health it has left. Otherwise it picks what to do about its target. */
void flinch_when_wounded(Thing *t) {
    f32 ratio;
    u16 chance;

    if (D_0048BF60.unk1D == get_first_room_owner(t->scenario) && t->unkC38 != 0 && t->unkBA3 == 0) {
        ratio = (f32)t->hp / (f32)t->maxHp;
        if (ratio >= D_00239D80) {
            chance = 4;
        } else if (ratio >= D_00239D14) {
            chance = 8;
        } else if (ratio >= D_00239D7C) {
            chance = 0x14;
        } else {
            chance = 0x50;
        }
        if ((random_number(1) % 100) < chance) {
            func_006290E0(t, 1, 0xD);
            if (t->unk520 == 0x1E || t->unk520 == 0x1F) {
                t->act[2] = 2;
            }
            return;
        }
    }
    select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
}

/* Picks act[3], the variant of the current action and step: at random for most, by which side its target is on for
   action 1 step 9, by the distance to its target for action 2 step 1, and by its motion when hurt. */
void select_variant_for_step(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            t->act[3] = random_number(1) % 3;
            break;
        case 3:
            t->act[3] = random_number(1) & 1;
            break;
        case 4:
            t->act[3] = random_number(1) % 3;
            break;
        case 5:
            /* match: motions 3 and 4 as one range; three plain tests, or 3 to 5, compile another way. */
            if ((u32)(t->unk520 - 3) <= 1 || t->unk520 == 5) {
                t->act[3] = random_number(1) % 3;
            }
            break;
        case 9:
            if (t->unkBD8 > 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        }
    } else if (t->act[0] == 2) {
        if (t->act[1] == 1) {
            if (t->unkBD4 > 300.0f) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
        }
    } else if (t->act[0] == 3 && t->act[1] == 0) {
        if (t->unk520 >= 3 && t->unk520 < 6) {
            t->act[3] = (random_number(1) & 1) + 2;
        } else {
            t->act[3] = random_number(1) & 1;
        }
    } else if (t->act[0] == 4 && t->act[1] == 3) {
        t->act[3] = random_number(1) & 7;
    }
}

/* Looks for a wall a quarter turn to one side of yaw. When there is one it starts step 8 of action 1 (from steps 4 to
   8) or step 3, turning to the other side, and returns 1. */
s32 probe_sideways_and_turn(Thing *t, s32 yaw, s8 side) {
    s32 kind;
    Vec3 dir = D_006DE7B0;
    f32 hit[3];
    f32 normal[3];
    s32 angle;

    func_003405D0(&dir.x, &dir.x, t->scale[2]);
    if (side == 0) {
        angle = (s16)((s16)yaw + 0x4000);
    } else {
        angle = (s16)((s16)yaw - 0x4000);
    }
    /* match: the angle is narrowed to 16 bits here as well, both signed and unsigned. */
    flvecRotY(&dir.x, D_00239E18 * (f32)(s32)(u16)(s16)angle / 65536.0f);
    func_003404F0(&dir.x, &dir.x, t->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(t->pos, &dir.x, hit,
                                                                                               normal, 0x20FFFF, 0,
                                                                                          &kind) != 0) {
        if (t->act[1] >= 4 && t->act[1] < 9) {
            func_006290E0(t, 1, 8);
        } else {
            func_006290E0(t, 1, 3);
            t->act[3] = side ^ 1;
        }
        return 1;
    }
    return 0;
}

/* When it has reached a probe point, starts action 1 at step 0x12 (within 100 of the point) or 0x11 and returns 1. */
s32 enter_probe_state_by_distance(Thing *t) {
    ProbeView *v = (ProbeView *)t;
    f32 dx;
    f32 dz;
    u8 idx;

    /* match: idx * 4 + idx * 2 (a probe point is six floats); idx * 6 and an array of structs multiply another way. */
    if (v->unkD2F != 0) {
        idx = v->unkD2E;
        dx = D_006DE6C0[idx * 4 + idx * 2] - t->pos[0];
        dz = D_006DE6C8[idx * 4 + idx * 2] - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) < 100.0f) {
            func_006290E0(t, 1, 0x12);
        } else {
            func_006290E0(t, 1, 0x11);
        }
        return 1;
    }
    return 0;
}

/* Character o uses an item. Counts the use for our own player's results; a use with result 0 only sounds, and result 2
   uses the held item up, which empties the hand. Returns the result. */
s32 apply_item_use_result(DrawObjFull *o, s32 item) {
    s32 result;
    u8 *held = &o->unkC7C;

    if ((u8)item == 0) {
        return 0;
    }
    result = func_00581A00(item, o);
    if (is_locally_controlled_actor(o) == 1 && result != 0) {
        D_00389695[0] = 1;
        if (D_006E5940[(u16)o->unkCA8].flags & 0x10) {
            D_0038965C[0]++;
        }
    }
    switch ((s8)result) {
    case 0:
        request_actor_sound_or_class1_remap(o, 1);
        break;
    case 1:
        break;
    case 2:
        Char_TakeOutItem(o, *held);
        *held = 0;
        o->unkCA8 = Char_GetHeldWeaponKind(o);
        Char_TidyItems(o);
        break;
    case 3:
        break;
    }
    return result;
}
