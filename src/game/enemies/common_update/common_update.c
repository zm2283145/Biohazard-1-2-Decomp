/* BOTH GAMES | game > enemies > common update > common_update.c */
/* What every enemy shares: its target, its counters for hits and for each character, moving it, and the handlers its
   type has for messages from other machines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "vu0.h"
#include "gamedecl.h"

s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
void func_006050D0(Thing *t);

extern EnemySet D_0071A030[];
extern Npc D_003E8230[];
extern u8 D_006F7B20[];
extern u8 D_0023BF7C;
extern DrawObjFull D_00476DD0[];
extern s16 D_006F6EE0[][8];
s16 func_00346C50(const f32 *a, const f32 *b);
u8 Thing_TurnBy(void *t, s16 diff, s16 step);

typedef struct {
    s16 a[4];
} Angles;
extern u8 D_00719F80[];
extern u8 D_00386310[];
extern u8 D_006F75E0[4][8][8];
extern u8 D_006F76E0[][8];

extern void (*D_006DCE20[])(Thing *t);
#ifdef VERSION_F2
extern void (*jtbl_0074E600[])(Thing *t);
#endif
extern void (*D_006DC970[])(Thing *t);
extern void (*D_006DCB00[])(Thing *t);
extern void (*D_006DCC90[])(Thing *t);
extern void (*D_006DD850[])(DrawObjFull *o);

void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 is_locally_controlled_actor(DrawObjFull *o);

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/common_update_7_f2.c. */
/* With chance in 32, an enemy this machine runs turns on the one who hit it, when that is a player or NPC in its
   room, in the game and not poisoned (status 8): it becomes the enemy's target, its set gets flag 0x20 and the timers
   that hold on to it start. Returns 1 when it did. */
s32 bind_cached_target(Thing *t, u8 chance) {
    DrawObjFull *target;

    if (!(u8)test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
        return 0;
    }
    if (t->unkC94 & 0x20) {
        return 0;
    }
    if (t->unkB9C == 1) {
        return 0;
    }
    if ((random_number(1) & 0x1F) >= chance) {
        return 0;
    }
    target = (DrawObjFull *)t->attacker;
    if (target->unk1E2 != t->scenario) {
        return 0;
    }
    if (target->type != 0 && target->type != 1) {
        return 0;
    }
    if (target->active == 0) {
        return 0;
    }
    if (Char_IsOutOfGame(target, 0)) {
        return 0;
    }
    if (test_actor_category_two_substate_forty_one_candidate(target)) {
        return 0;
    }
    if (target->unkBA0 & 8) {
        return 0;
    }
    t->target = target;
    t->unkC94 |= 0x20;
    D_0071A030[t->set].unk45 |= 0x20;
    func_006050D0(t);
    t->unkC26 = target->kind;
    if (target->type == 0) {
        t->target = &D_00476DD0[target->unk6];
        t->unkC25 = 0;
    } else {
        t->target = &D_003E8230[target->unk6];
        t->unkC25 = 1;
    }
    t->unkBF8[(u8)t->unkC25][t->unkC26] = 0x1FFF;
    t->unkC30 = (s16)D_006F7B20[t->kind] * (s16)(60 / D_0023BF7C);
    FIELD(t, s16, VER(0xC32, 0xC50)) = 300 / D_0023BF7C;
    return 1;
}

/* Turns o toward the point `to` by at most step. */
void turn_actor_toward_xyz_via_signed_heading_error_and_bounded_step_candidate(DrawObjFull *o, f32 *to, s16 step) {
    Thing_TurnBy(o, func_00346C50(o->unk38, to) - o->unk92, step);
}

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/common_update_f2.c. */
/* Starts the next step of dst with the position and angles of src, and writes the position to its enemy set. */
void copy_actor_pose_to_snapshot(DrawObjFull *src, DrawObjFull *dst) {
    EnemySet *set;

    dst->act[1]++;
    *(Vec3 *)dst->unk38 = *(Vec3 *)src->unk38;
    *(Angles *)&dst->unk90 = *(Angles *)&src->unk90;
    set = &D_0071A030[dst->unkB98];
    /* @bug: the x coordinate is stored three times; y and z never reach the set. */
    set->pos[0] = dst->unk38[0];
    set->pos[1] = dst->unk38[0];
    set->pos[2] = dst->unk38[0];
}

/* Stores a byte of D_00719F80. */
void store_shared_control_byte_by_low8_index_candidate(u8 index, u8 value) {
    D_00719F80[index] = value;
}

/* Sets the timer of enemy set `owner` (D_00386310) to one of eight values at random, by the difficulty and kind.
   match: the difficulty is read as D_0048C01A[0]; D_0048BF60.unkBA, the same byte, gives other registers. */
void draw_difficulty_bucket_value(u8 owner, u8 kind) {
    u8 r = random_number(1) & 7;

    D_00386310[owner] = D_006F75E0[D_0048C01A[0] & 3][kind][r];
}

/* Moves a character by its motion's step (0x4E4), turned by its angles (the heading from 0x96), scaled along x and z
   unless 0x54A bit 3 is set, and times its speed factor. build_rotated_actor_displacement_candidate_0062CA30 is the
   same with the usual heading. */
void apply_local_motion_offset_through_actor(DrawObjFull *o) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    func_00340310(o->unk90, o->unk96, o->unk94, (Mat44 *)m);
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

/* Marks t as holding on to its target (flag 0x20) and returns for how many frames: one of eight numbers of seconds at
   random, from one of four rows picked at random. */
s16 mark_actor_contact_flag(Thing *t) {
    s16 a;
    s16 b;

    t->unkC94 |= 0x20;
    a = D_006F76E0[random_number(2) & 3][random_number(0) & 7];
    b = 60 / D_0023BF7C;
    return a * b;
}

/* The first of the four players listed at 0xBB6 that is in play, or 0. */
u8 find_first_active_player_index_from_actor_bb6_slot_list_candidate(Thing *t) {
    s16 i;

    for (i = 0; i < 4; i++) {
        u8 id = t->unkBB6[i];

        if (D_00476DD0[id].active != 0) {
            return id;
        }
    }
    return 0;
}

/* Whether the enemy's set is in another room than the current one. */
s32 compare_actor_snapshot_room_with_current_room_candidate(DrawObjFull *o) {
    return D_00306590.unk1C != D_0071A030[o->unkB98].room;
}

#ifdef VERSION_F2
extern u16 D_007374B0[][8];

/* Adds a hit to the enemy's knock-down counter (unkC2E): 200 for type 0x2B in any variant but its first, otherwise
   the table's points for the difficulty and what hit it, times the hit's strength in percent. Always returns 1. */
s32 accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(Thing *t) {
    s16 c;

    if (t->kind == 0x2B && t->def != 0) {
        t->unkC2E += 200;
    } else {
        c = FIELD(t, s16, 0xC52);
        if (c > 0) {
            t->unkC2E = t->unkC2E + (s16)(c * D_007374B0[D_0048BF60.unkBA & 3][t->unkC28] / 100);
            /* match: an integer address, so the store does not share the address of the read. */
            *(s16 *)((s32)t + 0xC52) = 0;
        }
    }
    return 1;
}
#else
/* As File 2's above, but the points are not scaled; only hits over 40 count, and it returns whether this one did. */
s32 accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(Thing *t) {
    if (FIELD(t, s32, 0x138) > 0x28) {
        if (t->kind == 0x2B && t->def != 0) {
            t->unkC2E += 200;
        } else {
            t->unkC2E = t->unkC2E + D_006F6EE0[D_0048BF60.unkBA & 3][t->unkC28];
        }
        return 1;
    }
    return 0;
}
#endif

/* Counts the knock-down counter down to 0, on every other frame. */
void decrement_actor_c2e_timer(Thing *t) {
    if (t->unkC2E != 0 && (D_0048BF60.unk18 & 1)) {
        t->unkC2E--;
        if (t->unkC2E <= 0) {
            t->unkC2E = 0;
        }
    }
}

/* Sets the enemy's counts for each player and NPC (unkBF8) from four packed words of a message: which row in the top
   3 bits, the count in bits 4 to 12, the column in the low 4. All the others become 0.
   match: the row is shifted as an unsigned value, `(u32)(u16)(w & 0xE000) >> 13`, and the word goes through an s32
   local first. */
void restore_sparse_target_score_rows_from_four_compact_rank_words_candidate(Thing *t, u16 *words) {
    s16 i;
    s16 k;
    s32 v;
    u16 w;
    u16 row;

    for (i = 0; i < 4; i++) {
        t->unkBF8[0][i] = 0;
    }
    for (i = 0; i < 10; i++) {
        t->unkBF8[1][i] = 0;
    }
    for (k = 0; k < 4; k++, words++) {
        v = *words;
        if (v != 0) {
            w = v;
            row = (u32)(u16)(w & 0xE000) >> 13;
            t->unkBF8[row][w & 0xF] = w & 0x1FF0;
        }
    }
}

/* Whether an enemy may act on a message of class cls. Only type 1 ever refuses: classes 1 to 3 in action 7 or once
   its set is marked dead (bit 0 of unk45), and class 1 in action 5 as well. */
s32 admit_snapshot_response_mode_by_entity_class_state_and_record_flag_candidate(EnemySet *set, Thing *t, u8 cls) {
    if (t == NULL) {
        return 1;
    }
    if (cls == 0) {
        return 1;
    }
    if (cls == 1) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (set->unk45 & 1) {
                return 0;
            }
            if (t->act[0] == 5) {
                return 0;
            }
        }
        return 1;
    }
    if (cls == 2) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (set->unk45 & 1) {
                return 0;
            }
        }
        return 1;
    }
    if (cls == 3) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (set->unk45 & 1) {
                return 0;
            }
        }
    }
    return 1;
}

/* Returns 0. */
s32 func_0060F1C0(void) {
    return 0;
}

/* Empty function. */
void func_0060F1D0(void) {
}

/* Runs the handler D_006DC970 holds for t's kind. */
void dispatch_actor_snapshot_pose_application(Thing *t) {
    D_006DC970[t->kind](t);
}

/* Empty function. */
void func_0060F220(void) {
}

/* Runs the handler D_006DCB00 holds for t's kind. */
void dispatch_actor_snapshot_room_interaction(Thing *t) {
    D_006DCB00[t->kind](t);
}

/* Returns 0. */
s32 func_0060F250(void) {
    return 0;
}

/* Runs the handler D_006DCC90 holds for t's kind. */
void dispatch_actor_snapshot_response_packet(Thing *t) {
    D_006DCC90[t->kind](t);
}

/* Empty function. */
void func_0060F280(void) {
}

/* Runs the handler D_006DCE20 holds for t's kind. */
void dispatch_actor_snapshot_terminal(Thing *t) {
#ifdef VERSION_F2
    jtbl_0074E600[t->kind](t);
#else
    D_006DCE20[t->kind](t);
#endif
}

/* Whether t's count for its target, a player, has reached 4000 (type 1) or 250 (the others). */
s32 test_actor_current_player_target_score_against_class_threshold_candidate(s32 unused, Thing *t) {
    DrawObjFull *target = t->target;
    s32 limit;

    if (target == NULL) {
        return 0;
    }
    if (target->type != 0) {
        return 0;
    }
    if (t->kind == 1) {
        limit = 4000;
    } else {
        limit = 250;
    }
    if (t->unkBF8[0][target->kind] < limit) {
        return 0;
    }
    return 1;
}

/* Action 5 of a player or NPC: sets its status flags, on the first frame lets go of the direction kept since the
   camera cut when it is played here, and runs the step (D_006DD850). */
void actor_action_five_secondary_dispatch(DrawObjFull *o) {
    o->unkBA0 |= 0x20000;
    o->unkBA0 |= 0x2000000;
    o->unkBD0 = 0;
    o->unkBA0 |= 0x200;
    o->unk54A |= 0x4000;
    if (o->act[2] == 0) {
        o->unkBA4 |= 0x400000;
        if (is_locally_controlled_actor(o) == 1) {
            o->unkFAA = 0;
        }
    }
    D_006DD850[o->act[1]](o);
}
