/* GAME.BIN: script flag test, enemy actions, reactions and a motion window test (both games). */

#include "common.h"
#include "ver.h"
#include "thing.h"

/* File 2 has this function at 0x6CBA10 under its address name. */
#ifdef VERSION_F2
#define func_006BBBD0 func_006CBA10
#endif
#include "object.h"

typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60B;

/* The room's start state of an actor: a nonzero byte selects the first step directly. */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 startStep; /* 0xC2B in File 1, 0xC48 in File 2 */
} StartView;

/* The waypoints the actor walks to (0x40 bytes each; the used flag and the position sit in two arrays). */
typedef struct {
    u8 used; /* 0x00 */
    u8 pad1[0x3F];
} WaypointUsed;

typedef struct {
    f32 pos[3]; /* 0x00 */
    u8 pad0C[0x34];
} WaypointPos;

/* The route step and the destination of an actor that walks between waypoints. */
typedef struct {
    u8 pad0[VER(0xC44, 0xC60)];
    f32 dest[3]; /* 0xC44 in File 1, 0xC60 in File 2 */
    u8 padC50[VER(0xD6F, 0xD8B) - VER(0xC50, 0xC6C)];
    u8 step; /* 0xD6F in File 1, 0xD8B in File 2 */
} RouteView;

extern u16 D_003065AC[];
extern u8 D_006FB560[];
extern Row60B D_0071A052[];
extern s32 D_0048BEE8[];
extern u8 D_0048BF51[];
extern Row60B D_0071A05E[];
extern Row60B D_0071A071[];
extern Row60B D_0071A052[];
extern Row60B D_0071A075[];
extern u8 D_0023BF7C;
extern Thing *D_0023C028;
extern s8 D_00709290[];
extern WaypointUsed D_00394F20[];
extern WaypointPos D_00394F24[];

typedef struct {
    u8 pad0[VER(0xBB6, 0xBCE)];
    u8 player[4]; /* 0xBB6 in File 1, 0xBCE in File 2: the players it can pick */
    u8 padBBA[VER(0xBD4, 0xBEC) - VER(0xBBA, 0xBD2)];
    f32 dist; /* 0xBD4 in File 1, 0xBEC in File 2 */
} TargetView;

typedef struct {
    f32 speed;
    f32 col1;
    f32 unk8;
} SpeedRow;

extern SpeedRow D_006F4DC0[];
extern s16 D_006FBA98[16];
extern DrawObjFull *D_0023BF8C;
extern u8 D_0023BF90;
extern u8 D_006FB900[][8];
extern u8 D_0023AFD8[];
extern u8 D_0023AFE0[8];
extern s16 D_0023AFF0[4];
extern DrawObjFull D_00476DD0[];

void func_005524F0(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 variant);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void func_0068DF20(Thing *t, s32 motion, u32 blend, s32 unused, f32 start);
void func_0068DF90(Thing *t, s32 mode);
void func_0068E6C0(Thing *t);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 gate_related_actor_admission_by_room_owner_authority_candidate(
    f32 range, Thing *t, DrawObjFull *target, s32 b, s32 c);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);

typedef struct {
    s16 frame;
    u16 pad[2];
} MotionRow;

/* The two action tables jtbl_006FB890 and jtbl_006FB8B0 share the sound delay and step timers. */
typedef struct {
    u8 pad0[VER(0xCD8, 0xCF0)];
    f32 floorHeight; /* 0xCD8 in File 1, 0xCF0 in File 2 */
    u8 padCDC[0xCE8 - 0xCDC];
    s32 soundId; /* 0xCE8 in File 1, 0xD00 in File 2 */
    s16 soundTimer; /* 0xCEC in File 1, 0xD04 in File 2 */
    s16 step0Timer; /* 0xCEE in File 1, 0xD06 in File 2 */
    s16 step2Timer; /* 0xCF0 in File 1, 0xD08 in File 2 */
    u8 effectCount; /* 0xCF2 in File 1, 0xD0A in File 2 */
    s8 step3Phase; /* 0xCF3 in File 1, 0xD0B in File 2 */
    u8 response; /* 0xCF4 in File 1, 0xD0C in File 2 */
    u8 unkCF5; /* 0xCF5 in File 1, 0xD0D in File 2 */
} WaitView;

typedef struct {
    s16 hp;
    u8 pad2[0x60 - 2];
} SetHealth;

extern SetHealth D_0071A04C[];
extern DrawObjFull *D_0023BF88;
extern void (*D_006F74F0[])(Thing *, u8);
void *Thing_GetHeldObject(Thing *t);
s32 classify_substate_eighty_bcd_modes_into_one_two_three_candidate(DrawObjFull *o);
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, void *p, s16 limit);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void Player_CountHit(DrawObjFull *o);
void clear_reaction_selector140(void *o);
s32 accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(Thing *t);

extern SpeedRow D_006F4DC8[];
extern MotionRow D_006FBA74[];
extern u8 D_0023AFE8[8];
u16 func_001ADEF0(s32 n);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

typedef struct {
    u8 pad0[VER(0xB9E, 0xBB6)];
    u8 unkB9E; /* 0xB9E in File 1, 0xBB6 in File 2 */
    u8 padB9F[VER(0xD2C, 0xD44) - VER(0xB9F, 0xBB7)];
    u8 unkD2C; /* 0xD2C in File 1, 0xD44 in File 2 */
    u8 padD2D[VER(0xD40, 0xD58) - VER(0xD2D, 0xD45)];
    u8 unkD40; /* 0xD40 in File 1, 0xD58 in File 2 */
} V6BAF40;

extern Row60B D_0071A075[];
extern void *D_0023B268;
extern u8 D_0023BFD8[8];
extern u8 D_0023BFDC[8];
void func_006BBBD0(Thing *t);
void func_006BBF30(Thing *t, s32 motion);

typedef struct {
    u8 pad0[0xC];
    s16 wait; /* 0x0C */
} PhaseWaitView;

u16 func_001ADEF0(s32 n);
s16 func_00603480(s32 a);
void randomize_actor_6d_phase_b(Thing *t);

typedef struct {
    s16 a;
    s16 b;
    s16 motion;
} MotionIdRow;

extern MotionIdRow D_00709500[];
s32 configure_actor_animation_track_candidate(Thing *t, EnemyMotions *ms, s32 motion, u16 layer, f32 start, f32 blend);

void Script_SkipFalseIf();
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void func_006CCC80(Thing *t);
void *memset(void *p, s32 c, u32 n);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

/* Script condition: tests one bit of flag bank 0 to 2 and skips the false branch when it is set (or clear, with
   the third word set). */
s32 script_op_condition_flag_bank(u32 *args) {
    u32 n = args[1];
    u32 bank = args[0];
    s32 flag = args[2];
    u32 *word;

    if (bank >= 3) {
        return 0;
    }
    D_0048BEE8[D_0048BF51[0]]++;
    if (flag != 0) {
        word = (u32 *)((u8 *)&D_0048AC10 + (bank << 6)) + (n >> 5);
        if (!((1 << (n & 0x1F)) & *word)) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        word = (u32 *)((u8 *)&D_0048AC10 + (bank << 6)) + (n >> 5);
        if ((1 << (n & 0x1F)) & *word) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Waiting step of a roster actor: shows it for a moment, then arms a countdown from the roster table and publishes its
   position record, and finally enters state 2, step 0xA. */
void func_006732E0(Thing *t) {
    s16 delay;

    t->unk54A = 0xD;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00679280(t, VER(0x24, 0x35), 0, 50.0f);
    case 1:
        t->visible = 0;
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            delay = D_0071A071[t->set].v;
            t->unkE = delay * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->visible = 1;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0xA);
        }
        break;
    }
}

/* Waiting step of a roster actor that enters hidden: plays its motion, counts the roster delay down and returns to
   state 1, step 0x21. */
void func_00673800(Thing *t) {
    s16 delay;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            delay = D_0071A071[t->set].v;
            t->unkE = delay * 0x3C / D_0023BF7C;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
            t->act[0] = 1;
            t->act[1] = 0x21;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Tests whether the first motion layer is inside the strike window of one of four motions (the frame range where
   the blow lands). */
s32 func_006C1150(Thing *t) {
    switch ((u16)t->layers[0].frame) {
    case 0x12C:
        if (t->layers[0].unk0 >= 30.0f && t->layers[0].unk0 <= 44.0f) {
            return 1;
        }
        break;
    case 0xCB:
        if (t->layers[0].unk0 >= 16.0f && t->layers[0].unk0 <= 32.0f) {
            return 1;
        }
        break;
    case 0x12D:
        if (t->layers[0].unk0 >= 158.0f && t->layers[0].unk0 <= 168.0f) {
            return 1;
        }
        break;
    case 0x139:
        if (t->layers[0].unk0 >= 16.0f && t->layers[0].unk0 <= 36.0f) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Moves the actor to the next waypoint of its route (the player's position when the route has none) and wraps the
   step counter after 16. */
void func_006D1FC0(Thing *t) {
    RouteView *v = (RouteView *)t;
    s8 wp;

    if (v->step == 0) {
        *(Vec3 *)v->dest = *(Vec3 *)D_0023C028->pos;
        t->pos[0] = v->dest[0];
        t->pos[2] = v->dest[2];
        return;
    }
    wp = D_00709290[(s8)((s8)((s8)v->step - 1) & 0xF)];
    if (wp != -1 || D_00394F20[wp].used != 0) {
        *(Vec3 *)v->dest = *(Vec3 *)D_00394F24[wp].pos;
        t->pos[0] = v->dest[0];
        t->pos[2] = v->dest[2];
    } else {
        *(Vec3 *)v->dest = *(Vec3 *)D_0023C028->pos;
        t->pos[0] = v->dest[0];
        t->pos[2] = v->dest[2];
    }
    v->step = v->step + 1;
    if (v->step > 0x10) {
        v->step = 1;
    }
}

/* Resets the roster actor 0x6FFCA0 when the room admits it: rebuilds its matrix, clears the shape and motion fields
   and enters the state the room's scenario selects. */
void init_admitted_actor_state(Thing *t) {
    StartView *v = (StartView *)t;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 0;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    t->unkC9A = 0xFF;
    t->unkC9B = 0xFF;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk1A8 = 0;
    t->unk1D8 = D_006FB560;
    memset(t->unkBE8, 0, 4);
    memset(t->unkC, 0, 8);
    if (D_003065AC[0] != D_0071A052[t->set].v) {
        t->act[0] = 5;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        return;
    }
    if (v->startStep != 0) {
        t->act[0] = 5;
        t->act[1] = v->startStep;
        t->act[2] = 0;
        t->act[3] = 0;
        return;
    }
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006CCC80(t);
    t->unkC36 = 1;
}

/* Steps 0 and 1 of jtbl_006FB890 start the waiting motion. Pick a new target when the wait runs out. */
void func_0068C860(Thing *t) {
    WaitView *v = (WaitView *)t;
    u8 motion;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x3D;
    case 0:
        t->act[2] = 1;
        v->soundId = 3;
        v->soundTimer = 10 / D_0023BF7C;
        motion = D_0023AFD8[t->act[1]];
        t->unkE = D_0023AFF0[func_001ADEF0(1) & 3];
        t->unkE /= D_0023BF7C;
        if ((u16)t->layers[0].frame != D_006FBA74[motion].frame) {
            func_0068DF20(t, D_0023AFD8[t->act[1]], 10, 0, 0.0f);
            return;
        }
        t->unk12 = 1;
        break;
    case 1:
        if (--t->unkE <= 0) {
            func_0068DF90(t, 1);
        }
        if (Thing_PickTarget(t, 250) &&
            gate_related_actor_admission_by_room_owner_authority_candidate(1100.0f, t, D_0023BF8C, 0x2AA8, 0)) {
            func_0068E6C0(t);
            return;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Waiting state of a character that stands and tracks one of its targets: plays the idle motion, then picks the
   target and hands over when the room allows it. */
void func_0068CA30(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x3D;
    case 0:
        t->act[2] = 1;
        if ((u16)t->layers[0].frame != 0x66) {
            func_0068DF20(t, 2, 0xA, 0, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            break;
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed) > 0) {
            t->act[2]++;
            func_0068DF20(t, 3, 0xA, 0, 0.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            func_0068DF90(t, 0);
        }
        if (Thing_PickTarget(t, 0xFA) != 0) {
            if (gate_related_actor_admission_by_room_owner_authority_candidate(1100.0f, t, D_0023BF8C, 0x2AA8, 0) != 0) {
                func_0068E6C0(t);
                return;
            }
        }
        break;
    }
}

/* Waiting state of a character that watches its target: arms the wait, starts motion 6 and hands over once a target
   is picked and the room allows it. */
void func_0068CBE0(Thing *t) {
    WaitView *v = (WaitView *)t;

    if (((s16 *)t->unkBF8)[t->unkC26] < 0xFA) {
        func_0068DF90(t, 1);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        v->soundId = 3;
        v->soundTimer = 0xA / D_0023BF7C;
        if (D_006FBA98[0] != (u16)t->layers[0].frame) {
            func_0068DF20(t, 6, 0xA, 0, 0.0f);
        }
        return;
    case 1:
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].col1);
        if (Thing_PickTarget(t, 0xFA) != 0) {
            if (gate_related_actor_admission_by_room_owner_authority_candidate(1100.0f, t, D_0023BF8C, 0x2AA8, 0) != 0) {
                func_0068E6C0(t);
                return;
            }
        }
        break;
    }
}

/* Rates how far the target stands from the actor: returns the action step to take (1, 2 or 3), 0 when none or 0xFF
   when the target is too far (or the room does not allow it). */
u8 func_0068E490(Thing *t, f32 dist) {
    WaitView *v = (WaitView *)t;
    u16 motion;

    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        return 0xFF;
    }
    if (t->pos[2] < 0xF14) {
        return 2;
    }
    if (!(dist <= 0x44C)) {
        return 0xFF;
    }
    motion = t->layers[0].frame;
    if ((u32)(motion - 0x66) <= 1U || motion == 0x70) {
        if (dist <= 700.0f) {
            return 1;
        }
        if (dist <= 900.0f) {
            return 3;
        }
        return 0xFF;
    }
    if (v->step0Timer == 0 && dist <= 700.0f) {
        return 0;
    }
    if (v->step2Timer <= 0) {
        return 2;
    }
    return 0;
}

/* Looks for one of the four players the actor can pick that is in the game and close enough, and enters the action
   chosen by func_0068E490 with that player as its target. */
s32 func_0068E370(Thing *t) {
    TargetView *v = (TargetView *)t;
    s16 i;
    DrawObjFull *p;
    u8 r;

    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        p = &D_00476DD0[v->player[i]];
        if (p->unkBA0 == VER(0x178, 0x1C8)) {
            continue;
        }
        if (Char_IsOutOfGame(p, 0) == 0) {
            r = func_0068E490(t, v->dist);
            if (r != 0xFF) {
                t->act[0] = 2;
                t->act[1] = r;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                t->unkC26 = i;
                t->target = &D_00476DD0[v->player[i]];
                return 1;
            }
        }
    }
    return 0;
}

/* Returns 0xFF when the room owner test fails, otherwise the 1-based index of the first player in the game, passing the
   substate test, whose distance to the actor is under limit (0: none). */
s32 func_0068E5C0(Thing *t, f32 limit) {
    s16 i;
    DrawObjFull *o;

    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        return 0xFF;
    }
    for (i = 0; i < 4; i++) {
        o = &D_00476DD0[i];
        if (Char_IsOutOfGame(o, 0) == 0 && !(o->unkBA0 & 8) &&
            test_actor_category_two_substate_forty_one_candidate(o) == 0 && Thing_GetPlayerDistance(t, (s8)i) < limit) {
            return (i + 1) & 0xFF;
        }
    }
    return 0;
}

/* After checking the target and motion, try a player-specific action. Otherwise pick one of
   eight steps from the row for this motion and the result of the player distance check. */
void func_0068E200(Thing *t) {
    u8 row;
    u16 motion;

    if (test_actor_category_two_substate_forty_one_candidate(D_0023BF8C) ||
        Char_IsOutOfGame(D_0023BF8C, 0) || (D_0023BF8C->unkBA0 & 8)) {
        t->act[0] = 1;
        t->act[1] = 4;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        return;
    }
    if (D_006FBA74[10].frame == (u16)t->layers[0].frame) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        return;
    }
    if (func_0068E370(t)) {
        return;
    }
    motion = t->layers[0].frame;
    if ((u32)(motion - 0x66) <= 1U || motion == 0x70) {
        if (func_0068E5C0(t, 800.0f)) {
            row = 3;
        } else {
            row = 2;
        }
    } else {
        if (func_0068E5C0(t, 500.0f)) {
            row = 1;
        } else {
            row = 0;
        }
    }
    D_0023BF90 = func_001ADEF0(1) & 7;
    t->act[0] = 1;
    t->act[1] = D_006FB900[row][D_0023BF90];
    t->act[2] = 0xFF;
    t->act[3] = 0;
}

#ifdef VERSION_F2
#define func_0068C5D0 func_006A0F40
#define find_first_active_player_index_from_actor_bb6_slot_list_candidate func_00615170
#define D_006F4CCC D_0073508C
#endif

extern s16 D_0023BF94;
extern Thing *D_0023BF98;
extern void *D_0023AFF8[];
extern void *D_0023B000[];
extern Vec4f **D_006F4CCC[];
void register_auxiliary_collision_boundary(s8 kind, Thing **actor);
u8 find_first_active_player_index_from_actor_bb6_slot_list_candidate(DrawObjFull *o);
f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void init_joint_oscillators(Thing *t);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n);

/* Pick the first active target and set up the enemy's pose and colours, 20 units above the floor. */
void func_0068C5D0(Thing *t) {
    WaitView *v = (WaitView *)t;
    u8 kind;
    Thing *actor;
    u8 player;

    if (t->hp <= 0) {
        t->visible = 0;
        t->act[0] = 4;
        t->act[1] = 0;
        /* Both stores go to the same substep in each game. */
        t->act[2] = 99;
        t->act[2] = 99;
        return;
    }
    actor = t;
    register_auxiliary_collision_boundary(0, &actor);
    player = find_first_active_player_index_from_actor_bb6_slot_list_candidate((DrawObjFull *)t);
    t->target = D_0023BF8C = &D_00476DD0[player];
    t->unkC26 = D_0023BF8C->kind;
    t->unkBD4 = (f32)99999999;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    func_0068E200(t);
    t->visible = 1;
    t->shadow = 0;
    t->unkC94 |= 0x201;
    func_0068DF20(t, 0, 0, 0, 0.0f);
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unkC82 = 0;
    v->unkCF5 = 0;
    t->unkC2E = 0;
    t->unkC94 = 0;
#ifdef VERSION_F2
    v->step0Timer = 0;
    v->step2Timer = 0;
#endif
    t->unkC9B = 0;
    t->unkC9A = 0;
    t->maxHp = t->hp;
    v->floorHeight = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
    t->pos[1] = 20.0f + v->floorHeight;
    for (D_0023BF94 = 0; D_0023BF94 < t->anims->per; D_0023BF94++) {
        t->layers[D_0023BF94].unk10[0xB] = 0;
    }
    t->unk1A8 = D_0023AFF8[0];
    t->unk1D8 = D_0023B000[0];
    t->unkC70 = **D_006F4CCC[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 12;
    t->unk552 = 0;
    D_0023BF98 = t;
    v->effectCount = func_001ADEF0(0) & 0x7F;
    init_joint_oscillators(t);
    construct_actor_attached_type32_effect_unless_definition_excludes_candidate(t, 0);
    memset(t->unkBE8, 0, 4);
    memset(t->unkC, 0, 8);
}

/* Step 4 continues motion 2 or 3 if it is already playing. A player in range takes the actor to step 5. */
void tick_primary_one_motion_two_three_and_retarget_tuple_five_candidate(Thing *t) {
    f32 speed;
    u8 player;

    if (t->act[1] == 6) {
        speed = 1.5f;
    } else {
        speed = D_006F4DC0[t->unkBA1].speed;
    }
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        if (t->act[1] == 6) {
            t->unkC2E = 0;
        }
        switch ((u16)t->layers[0].frame) {
        case 0x66:
            t->act[2] = 1;
            break;
        case 0x67:
            t->act[2] = 2;
            break;
        default:
            t->act[2] = 1;
            func_0068DF20(t, 2, 10, 0, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        tick_actor_animation_tracks_candidate(t, speed);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, speed);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            player = func_0068E5C0(t, 1100.0f);
            switch (player) {
            case 0:
            case 0xFF:
                t->act[2]++;
                func_0068DF20(t, 3, 10, 0, 0.0f);
                break;
            default:
                t->act[0] = 1;
                t->act[1] = 5;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                break;
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, speed);
        player = func_0068E5C0(t, 1100.0f);
        if (player != 0xFF && player != 0) {
            t->act[0] = 1;
            t->act[1] = 5;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        if (Thing_PickTarget(t, 250) &&
            gate_related_actor_admission_by_room_owner_authority_candidate(1100.0f, t, D_0023BF8C, 0x2AA8, 0)) {
            func_0068E6C0(t);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        break;
    }
}

/* Step 5 enters motion 7, finishing motion 2 first if necessary.
   Fall back to step 4 when no player is near. */
void tick_primary_one_motion_seven_entry_and_priority_action_reselection_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        switch ((u16)t->layers[0].frame) {
        case 0x66:
            if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed) > 0) {
                t->act[2] = 2;
                func_0068DF20(t, 7, 10, 0, 0.0f);
                activate_actor_animation_track_banks(t);
            } else {
                t->act[2] = 1;
            }
            break;
        case 0x67:
            t->act[2] = 2;
            func_0068DF20(t, 7, 10, 0, 0.0f);
            activate_actor_animation_track_banks(t);
            break;
        case 0x70:
            t->act[2] = 2;
            tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
            break;
        default:
            t->act[2] = 1;
            func_0068DF20(t, 2, 10, 0, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            break;
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            t->act[2]++;
            func_0068DF20(t, 7, 10, 0, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        Thing_PickTarget(t, 250);
        if (func_0068E370(t)) {
            return;
        }
        if ((u8)func_0068E5C0(t, 1100.0f) == 0) {
            t->act[0] = 1;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    }
}

/* Step 0 of jtbl_006FB8B0 plays motion 12 before the idle motion selected by the current step. */
void func_0068D260(Thing *t) {
    WaitView *v = (WaitView *)t;

    if (t->act[1] == 3) {
        v->step3Phase = 1;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x4A;
    case 0:
        t->act[2]++;
        func_0068DF20(t, 12, 10, 0, 0.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1].speed);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            t->act[2]++;
            func_0068DF20(t, D_0023AFE8[t->act[1]], 10, 0, 0.0f);
            v->soundId = 2;
            v->soundTimer = 10 / D_0023BF7C;
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            t->unkC37 = func_001ADEF0(1) & 7;
        }
        return;
    case 2:
        tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1].speed);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->act[1] == 0) {
                v->step0Timer = 360 / D_0023BF7C;
            }
            func_0068DF90(t, 0);
        }
        break;
    }
}

/* Idle step of a character that walks: starts the motion its mode selects (or keeps ticking it when already playing),
   arms the walk wait and a random turn byte, then ticks until the motion ends. */
void func_0068D430(Thing *t) {
    WaitView *v = (WaitView *)t;
    u8 motion;

    if (t->act[1] == 3) {
        v->step3Phase = 1;
    }
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x4A;
    case 0:
        t->act[2]++;
        if (t->act[1] == 3) {
            v->step3Phase = 2;
        }
        motion = D_0023AFE8[t->act[1]];
        if ((u16)t->layers[0].frame == D_006FBA74[motion].frame) {
            tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1].speed);
        } else {
            func_0068DF20(t, motion, 0xA, 0, 0.0f);
        }
        v->soundId = 2;
        v->soundTimer = 0xA / D_0023BF7C;
        t->unkC37 = func_001ADEF0(1) & 7;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1].speed);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->act[1] == 0) {
                v->step0Timer = 0x168 / D_0023BF7C;
            }
            func_0068DF90(t, 0);
        }
        break;
    }
}

/* Step 2 of jtbl_006FB8B0 uses the same offset from bone 17 for all four effects.
   Start them at frame 50, finish the motion and return to idle. */
void func_0068D5F0(Thing *t) {
    WaitView *v = (WaitView *)t;
    s32 i;
    f32 *pos;

    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x4A;
    case 0:
        t->act[2]++;
        func_0068DF20(t, D_0023AFE8[t->act[1]], 10, 0, 0.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        if (!(t->layers[0].unk0 < 50.0f)) {
            t->act[2]++;
            pos = ((FlBone **)t->model->unk820)[17]->world[3];
            pos[1] += 90.0f;
            pos[2] -= 90.0f;
            i = 0;
            do {
                func_005524F0((DrawObjFull *)t, t->mtx, pos, t->rot, VER(11, 6), i);
                i = (u8)(i + 1);
            } while (i < 4);
            v->effectCount++;
            v->effectCount &= 0x7F;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed) > 0) {
            v->step2Timer = 180 / D_0023BF7C;
            t->act[0] = 1;
            t->act[1] = D_0023AFE0[func_001ADEF0(1) & 7];
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    }
}

/* Resolve a hit, write the new health back to the room set and select the reaction.
   Result 2 overrides either reaction with step 6, keeping the timer and flag. */
s32 func_0068E760(Thing *t) {
    WaitView *v = (WaitView *)t;
    u16 motion;
    u8 mode;
    s8 result;

    D_0023BF88 = Thing_GetHeldObject(t);
    FIELD(t, DrawObjFull *, 0x11C) = D_0023BF88;
    if (D_0023BF88->type == 0) {
        motion = t->layers[0].frame;
        if ((u32)(motion - 0x66) <= 1U || motion == 0x70) {
            mode = classify_substate_eighty_bcd_modes_into_one_two_three_candidate(D_0023BF88);
            if (mode == 2 || mode == 0) {
                t->unk13F = 0;
                return 0;
            }
        }
    }
    result = apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, D_0023BF88, 1000);
    D_006F74F0[FIELD(t, u8, 0x141)](t, 0x13);
    D_0071A04C[t->set].hp = t->hp;
    clear_class_zero_actor_d2c_word_candidate(D_0023BF88);
    if (result == 1) {
        t->unk32 = 0xFF;
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Player_CountHit(D_0023BF88);
        return 0;
    }
    clear_reaction_selector140(t);
    v->response = accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(t);
    switch (FIELD(t, u8, 0x140)) {
    case 0:
        if (result == 2) {
            t->act[0] = 1;
            t->act[1] = 6;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return 1;
        }
        return 0;
    case 1:
        FIELD(t, s16, 0x10) = 8 / D_0023BF7C;
        FIELD(t, u8, 0x115) |= 1;
        t->act[0] = 3;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (result == 2) {
            t->act[0] = 1;
            t->act[1] = 6;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        FIELD(t, s16, 0x10) = 8 / D_0023BF7C;
        FIELD(t, u8, 0x115) |= 1;
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (result == 2) {
            t->act[0] = 1;
            t->act[1] = 6;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    default:
        t->act[1] = 0;
        break;
    }
    return 1;
}

#ifdef VERSION_F2
#define func_0068C2A0 func_006A0C10
#define D_006FB870 D_0073C950
#endif

typedef struct {
    s16 v[4];
} Rot4;

typedef struct {
    u8 phase;
    s8 delay;
    Rot4 angles;
    Rot4 speed;
    Rot4 acceleration;
    u8 bone;
    u8 pad1B;
} JointSwing;

extern JointSwing D_00720130[16];
extern void (*D_006FB870[])(Thing *);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void decrement_actor_c2e_timer(Thing *t);
void func_00658630(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void apply_three_signed_angles_to_selected_model_node_matrix40(Thing *t, u8 node, s16 *ang);
#ifdef VERSION_F2
void func_006A33C0(void *arg);
#else
void forward_actor_6f18a0_transition_code_one(Thing *t);
#endif

void func_0068EBF0(Thing *t, u8 index);

#ifdef VERSION_F2
#define func_0068DA60 f2_func_006A23D0
#define D_00239D4C D_249198
#define D_006FB8E0 D_0073C9C0
#endif

typedef struct {
    s16 x, z;
} EffectOffset;

extern EffectOffset D_006FB8E0[];
extern f32 D_00239D4C; /* 0.8f in both games */
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, s32 kind);
void func_005457D0(s32 kind, s32 flag);
void unregister_matching_auxiliary_collision(s8 kind);
void spawn_surface81_effect_at_query_height_with_optional_scale_candidate(f32 *pos, f32 *scale, s32 kind);
s32 pulse_and_reset_actor_c39_counter_after_clock_scaled_threshold_candidate(Thing *t);

/* Action 4 plays the two death motions. The second moves the enemy to its final position
   and places pairs of effects around it between frames 160 and 340. */
void func_0068DA60(Thing *t) {
    f32 pos[3];
    f32 scale[3];
    u8 finished;
    s32 sound;
    s32 effect;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023BF88 = FIELD(t, DrawObjFull *, 0x11C);
    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
        Player_CountHit(D_0023BF88);
        /* fall through */
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x46;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        t->unkC39 = 0;
#ifdef VERSION_F2
        t->rot[1] = -0x8000;
#endif
        t->hp = -1;
        D_0071A04C[t->set].hp = -1;
        *(s16 *)t->unkC = 90 / D_0023BF7C;
        t->unkC38 = func_001ADEF0(1) & 7;
        t->unk12 = 1;
#ifndef VERSION_F2
        /* File 1 writes the set health again after the random choice. */
        D_0071A04C[t->set].hp = -1;
#endif
        func_0068DF20(t, 13, 0, 0, 0.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        break;
    case 1:
        finished = 0;
        if (--*(s16 *)t->unkC <= 0) {
            finished = 1;
        }
        if (tick_actor_animation_tracks_candidate(t, D_00239D4C)) {
            finished = 1;
        }
        if (finished) {
            t->act[2]++;
            func_0068DF20(t, 14, 10, 0, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
#ifndef VERSION_F2
            func_005457D0(0x13, 0);
#endif
            unregister_matching_auxiliary_collision(0);
            t->act[3] = 1;
            *(s16 *)t->unkC = 1;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, D_00239D4C);
        if (!(t->layers[0].unk0 < 334.0f)) {
            t->act[2]++;
            t->unk54A |= 7;
        }
        break;
    case 3:
        t->unk54A |= 7;
        if (tick_actor_animation_tracks_candidate(t, D_00239D4C)) {
            t->act[2] = 99;
            t->visible = 0;
#ifndef VERSION_F2
            func_005457D0(0x13, 1);
#endif
            unregister_matching_auxiliary_collision(0);
        }
        break;
    default:
        t->unk54A |= 7;
        break;
    }
    /* The timer at 0xC switches from the motion timeout to the delay before moving. */
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        if (--*(s16 *)t->unkC < 0) {
            t->act[3]++;
            t->unk54A |= 7;
            t->pos[0] = 5800.0f;
            t->pos[1] = -950.0f;
            t->pos[2] = 4525.0f;
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        }
        break;
    default:
        t->unk54A |= 7;
        break;
    }
    if (D_006FBA74[14].frame == (u16)t->layers[0].frame) {
        if (!(t->layers[0].unk0 < 160.0f) && t->layers[0].unk0 <= 340.0f && --t->unk12 <= 0) {
            sound = 0;
            t->unk12 = (func_001ADEF0(1) & 7) + 10;
            scale[0] = 2.0f;
            scale[1] = 2.0f;
            scale[2] = 2.0f;
            t->unkC38 &= 7;
            effect = t->unkC38;
            pos[0] = t->pos[0] + D_006FB8E0[effect].x;
            pos[1] = 100.0f + t->pos[1];
            pos[2] = t->pos[2] + D_006FB8E0[effect].z;
            spawn_surface81_effect_at_query_height_with_optional_scale_candidate(pos, scale, 1);
            spawn_surface81_effect_at_query_height_with_optional_scale_candidate(pos, scale, 4);
            sound += func_001ADEF0(1) & 1;
            request_spatial_actor_sound_bank12(t, sound, 0);
            t->unkC38++;
            if (t->unkC38 >= 7) {
                t->unkC38 = func_001ADEF0(1) & 7;
            }
        }
        if (pulse_and_reset_actor_c39_counter_after_clock_scaled_threshold_candidate(t)) {
            t->unkC36 = 0x59;
        }
    }
}

/* Advance the current action and its sound delay, then pose the eight pairs of joints. */
void func_0068C2A0(Thing *t) {
    WaitView *v = (WaitView *)t;
    JointSwing *joint;

    t->unk54A = 0x10;
    t->unkC36 = 0;
    t->unkC94 &= ~1;
    v->step3Phase = 0;
    t->unkBA5 = 1;
    t->unkC82 = 0;
    t->unk32 = 0;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk4E4[0] = t->unk4E4[1] = t->unk4E4[2] = 0.0f;
    if ((D_0023BF8C = t->target) != NULL) {
        t->unkBD4 = Thing_GetPlayerDistance(t, (s8)D_0023BF8C->kind);
    }
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0);
    if (t->act[0] != 0 && t->act[0] != 4 && t->unk13F) {
        func_0068E760(t);
    }
    if (v->step0Timer > 0) {
        v->step0Timer--;
    }
    if (v->step2Timer > 0) {
        v->step2Timer--;
    }
    decrement_actor_c2e_timer(t);
    D_006FB870[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_00658630(t);
    } else {
        memset(t->pad0C0, 0, 12);
    }
    if (v->soundTimer != 0 && --v->soundTimer <= 0) {
        request_spatial_actor_sound_bank12(t, v->soundId, 0);
        v->soundTimer = 0;
    }
    enqueue_work_pointer_with_tags2_7(t);
    /* The odd joints swing independently. The preceding even joint mirrors each one. */
    if (t->act[0] != 4 && t->active) {
        for (D_0023BF94 = 1; D_0023BF94 < 16; D_0023BF94 += 2) {
            func_0068EBF0(t, D_0023BF94);
        }
        for (D_0023BF94 = 1; D_0023BF94 < 16; D_0023BF94 += 2) {
            joint = &D_00720130[D_0023BF94];
            apply_three_signed_angles_to_selected_model_node_matrix40(t, joint->bone, joint->angles.v);
        }
        for (D_0023BF94 = 0; D_0023BF94 < 16; D_0023BF94 += 2) {
            joint = &D_00720130[D_0023BF94];
            joint->angles = joint[1].angles;
            joint->angles.v[0] = -joint->angles.v[0];
            joint->angles.v[1] = -joint->angles.v[1];
            joint->angles.v[2] = -joint->angles.v[2];
            apply_three_signed_angles_to_selected_model_node_matrix40(t, joint->bone, joint->angles.v);
        }
    }
#ifdef VERSION_F2
    t->unkBAC[8] = *(u8 *)&t->unkC36;
    func_006A33C0(t);
#else
    forward_actor_6f18a0_transition_code_one(t);
#endif
    if (t->act[0] != 4) {
        t->pos[1] = 20.0f + v->floorHeight;
    }
    D_0071A04C[t->set].hp = t->hp;
}

/* Resets the roster actor 0x6BAF40 when the room admits it: rebuilds its matrix, clears its fields and enters the
   state its record and the room's scenario select. */
void func_006BAF40(Thing *t) {
    V6BAF40 *v = (V6BAF40 *)t;
    StartView *sv = (StartView *)t;
    u8 set;
    s32 start;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC9A = 0xFF;
    t->unkC9B = 0xFF;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk1A8 = 0;
    t->unk1D8 = D_0023B268;
    t->unk551 = 0;
    t->unk552 = 0;
    v->unkD2C = 0;
    v->unkD40 = 0;
    memset(t->unkBE8, 0, 4);
    memset(t->unkC, 0, 8);
    set = t->set;
    if (D_003065AC[0] != D_0071A052[set].v) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        return;
    }
    if (D_0071A075[set].v & 3) {
        func_006BBF30(t, D_0023BFD8[v->unkB9E]);
        t->act[0] = 4;
        t->act[1] = v->unkB9E;
        t->act[2] = 0;
        t->act[3] = 0;
        t->hp = 0;
        t->visible = 0;
    } else {
        start = sv->startStep;
        if (start != 0) {
            func_006BBF30(t, D_0023BFDC[start & 0xFF]);
            t->act[0] = 5;
            t->act[1] = sv->startStep;
            t->act[2] = 0;
            t->act[3] = 0;
            t->visible = 0;
            return;
        }
        func_006BBF30(t, 0);
        t->unkBA3 = 0;
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        func_006BBBD0(t);
    }
    t->unkC36 = 1;
}

/* Clears the action timers of a 6D actor and arms the wait of state 1 (a random time by its step), then rolls the
   second phase. */
void init_action_wait_timers(Thing *t) {
    PhaseWaitView *v = (PhaseWaitView *)t;

    t->unkE = 0;
    v->wait = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480(1);
            break;
        case 4:
            t->unkE = (func_001ADEF0(1) % 180 + 0x78) / D_0023BF7C;
            break;
        case 2:
        case 3:
            t->unkE = (func_001ADEF0(1) % 60 + 0x3C) / D_0023BF7C;
            break;
        case 1:
        case 5:
            t->unkE = (func_001ADEF0(1) % 120 + 0x3C) / D_0023BF7C;
            break;
        }
        break;
    }
    randomize_actor_6d_phase_b(t);
}

/* Starts the motion a table row names on every animation track of the actor that has no active bank. */
void func_006D3880(Thing *t, s32 motion, u32 blend, f32 start) {
    s16 i;
    s16 *id = &D_00709500[(s16)motion].motion;

    for (i = 0; i < t->anims->per; i++) {
        if (t->layers[i].unk10[0xB] == 0) {
            configure_actor_animation_track_candidate(t, t->anims, *id, i, start, (f32)blend);
            t->layers[i].frame = *id;
        }
    }
}
