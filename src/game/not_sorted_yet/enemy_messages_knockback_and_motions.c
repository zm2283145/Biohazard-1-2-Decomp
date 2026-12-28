// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > enemy_messages_knockback_and_motions.c */
/* Telling other players about an enemy, enemy knockbacks and starting an enemy's motion. A catch-all file whose
 * subjects are not split yet.
 *
 * Online messages about an enemy: conditionally_encode_actor_action_and_flush_changed_record_candidate,
 * Enemy_TellOthersFlag and send_once_actor_event_from_four_scenario_tables_candidate. Knockbacks (a push that fades
 * out): Knockback_StartRandomPair sets two up and Enemy_RunKnockbacks runs them, using
 * build_up_alignment_quaternion_for_one_or_two_modes_candidate and
 * build_direction_pair_quaternion_from_normalized_sum_candidate. Motions:
 * configure_all_animation_tracks_from_category_motion_descriptor_candidate (all tracks) and Enemy_StartMotionOnTrack.
 * Reactions: refresh_actor_control_and_snapshot_current_substate_candidate and
 * refresh_actor_control_and_store_explicit_substate_candidate;
 * test_and_apply_related_actor_interaction_admission_candidate and read_category_resource_float_at_bba_index. */

#include "common.h"
#include "enemy_motion.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "knockback.h"

/* A character as test_and_apply_related_actor_interaction_admission_candidate sees it. */
typedef struct {
    u8 unk0[3];
    u8 kind;            /* 0x003: the player number */
    u8 unk4[0x54F - 0x4];
    u8 motion;          /* 0x54F */
    u8 unk550[VER(0xBA0, 0xBA0) - VER(0x550, 0x550)];
    s32 status;         /* 0xBA0 */
} Victim;

/* A motion of an enemy type: its set (in motions) and the frames its layers start on. */
typedef struct {
    s8 set;
    u8 unk1[7];
    s16 frame1;         /* 0x8: other layers */
    s16 frame0;         /* 0xA: layer 0 */
} ThingMotion;          /* 0xC */

typedef struct {
    u8 unk0;
    u8 nlayers;         /* 0x1 */
} MotionSet;

typedef struct {
    f32 v[3];
} AxisVec;

extern u8 gFrameStep;           /* frames per game frame (1, or 2 at 30 fps) */
extern u8 *D_006D61E0[4];       /* per mode: per room, the message */
extern AxisVec D_006D61F0;      /* (an axis) */
extern AxisVec D_006D6200;      /* (another axis) */
extern u8 gEnemySetTimer[0x100];   /* per enemy set: a timer (0xFF: off) */
extern u8 D_006F7617[][64];     /* per difficulty: the timer an enemy set starts with */

s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, Victim *p, u32 range, s32 a, f32 far);
void configure_actor_animation_track_candidate(Thing *t, MotionSet *ms, s32 frame, u16 layer, f32 start, f32 blend);
#ifdef VERSION_F2
s32 is_session_submode_1_or_2();
#else
s32 is_session_submode_1_or_2(void);
#endif
void Enemy_WriteMessage(Thing *t, s8 se, u8 *done);
void Enemy_PublishNetMessage(Thing *t);
void enqueue_four_byte_entity_payload_for_matching_registry_owner(s32 type, s32 id, u8 *b, s32 player);
s32 test_registry_kind_two_actor_id_owned_locally(Thing *t);
void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(Thing *t, u8 arg, Knock *k);
void build_direction_pair_quaternion_from_normalized_sum_candidate(const f32 *a, const f32 *b, f32 *q);
void flQuatMul(const f32 *a, const f32 *b, f32 *out);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void *Char_Get(u8 type, u8 n);
s8 Thing_Notices(Thing *t, Victim *p, u32 range, s32 a, f32 far);
void Enemy_StartSetTimerByDifficulty(Thing *t, u8 a);
s32 get_first_room_owner(u16 slot);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start, f32 blend);

extern u8 D_0070E440[];
#ifndef VERSION_F2
extern u8 D_0070E480[];
#endif

u32 D_006D6160[16] = {
    0x00000300U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D61A0[16] = {
    0x00000200U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

#ifdef VERSION_F2
u32 D_00718290[16] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u8 *D_006D61E0[4] = {
    (u8 *)D_006D6160, D_0070E440, (u8 *)D_006D61A0, (u8 *)D_00718290,
};
#else
u8 *D_006D61E0[4] = {
    (u8 *)D_006D6160, D_0070E440, (u8 *)D_006D61A0, D_0070E480,
};
#endif

AxisVec D_006D61F0 = {
    { 0.0f, 1.0f, 0.0f },
};

AxisVec D_006D6200 = {
    { 0.0f, -1.0f, 0.0f },
};

#ifndef VERSION_F2
extern u8 D_006D5780[];
extern u8 D_006D5BB0[];
extern u8 D_006D6430[];
extern u8 D_006D7EA0[];
extern u8 D_006DA9D0[];
extern u8 D_006DA9E0[];
extern u8 D_006DB040[];
extern u8 D_006DB940[];
extern u8 D_006DBAA0[];
extern u8 D_006DBE30[];
extern u8 D_006DBF30[];
extern u8 D_006DC5C0[];
extern u8 D_006DCFC0[];
extern u8 D_006DDF50[];
extern u8 D_006DE230[];
extern u8 D_006DE9B0[];
extern u8 D_006DF5E0[];
extern u8 D_006DF6F0[];
extern u8 D_006DFD60[];
extern u8 D_006FB6E0[];
extern u8 D_006FBA70[];
extern u8 D_006FBC20[];
extern u8 D_006FC350[];
extern u8 D_006FC5D0[];
extern u8 D_006FD2D0[];
extern u8 D_006FFF30[];
extern u8 D_00707E90[];
#endif

#ifndef VERSION_F2
/* Indexed by enemy type. The caller knows whether the motion records have 6, 8 or 12 bytes. */
void *gEnemyMotionTables[61] = {
    /*  0 */ D_006DE230,    D_006DFD60,    D_006DDF50,    D_006DFD60,
    /*  4 */ D_006DFD60,    D_006DC5C0,    D_006FC350,    D_006FD2D0,
    /*  8 */ D_006DFD60,    D_006DB040,    D_006D6430,    D_006DFD60,
    /* 12 */ D_006DFD60,    D_006DFD60,    D_006DFD60,    D_006DFD60,
    /* 16 */ D_006DBF30,    D_006DFD60,    D_006DF6F0,    D_006FBA70,
    /* 20 */ D_006DBAA0,    D_006DFD60,    D_006DA9E0,    D_006DB280,
    /* 24 */ D_006DFD60,    D_006DFD60,    D_006FC5D0,    D_006FBC20,
    /* 28 */ D_006DFD60,    D_006DF5E0,    D_006DBE30,    D_006DFD60,
    /* 32 */ D_006DCFC0,    D_006FB6E0,    D_006DFD60,    D_006DFD60,
    /* 36 */ D_006DE9B0,    D_006DFD60,    D_006D5780,    D_006DFD60,
    /* 40 */ D_006DFD60,    D_006D7EA0,    D_006DFD60,    D_00707E90,
    /* 44 */ D_00707E90,    D_006DA9D0,    D_006DFD60,    D_006DFD60,
    /* 48 */ D_006DFD60,    D_006DFD60,    D_006DFD60,    D_006DFD60,
    /* 52 */ D_006DFD60,    D_006DFD60,    D_006DFD60,    D_006DB940,
    /* 56 */ D_006D5BB0,    D_006DFD60,    D_006DFD60,    D_006FFF30,
    /* 60 */ D_006DFD60,
};
#endif

/* In an online game, tells the other players about an enemy (event se; 0 means none) when its message has something
   new.
   Both games. */
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se) {
    u8 done;

    if (is_session_submode_1_or_2() == 1 && se != 0) {
        done = 0;
        Enemy_WriteMessage(t, se, &done);
        if (done) {
            Enemy_PublishNetMessage(t);
        }
    }
}

/* In an online game, queues a four-byte message (3, m) about an enemy set for this machine's player, unless the
   enemy is scripted.
   Both games. */
void Enemy_TellOthersFlag(Thing *t, s32 unused, u8 m) {
    u8 b[4];

    if (is_session_submode_1_or_2() && t->scripted != 1) {
        b[1] = m;
        b[0] = 3;
        b[2] = 0;
        b[3] = 0;
        enqueue_four_byte_entity_payload_for_matching_registry_owner(2, t->set, b, gGame.playerNo);
    }
}

/* Once for each enemy (when its enemy set is run by this machine), tells the other players one of four messages (0
   to 3) taken from a table for the scenario.
   Both games. */
void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 mode) {
#ifdef VERSION_F2
    if (is_session_submode_1_or_2() && t->scripted != 1 && t->always == 1 && (u8)mode < 4 && t->f2unkC49 == 0
            && test_registry_kind_two_actor_id_owned_locally(t)) {
#else
    if (is_session_submode_1_or_2() && t->scripted != 1 && t->always == 1 && (u8)mode < 4 && t->toldOthers == 0
            && test_registry_kind_two_actor_id_owned_locally(t)) {
#endif
        Enemy_TellOthersFlag(t, 0, D_006D61E0[(u8)mode][gOptions.scenario]);
#ifdef VERSION_F2
        t->f2unkC49 = 1;
#else
        t->toldOthers = 1;
#endif
    }
}

/* Sets up an enemy's two knockbacks to wait 2 frames, with arguments from one of four pairs picked at random (0xFF
   means none).
   Both games. */
void Knockback_StartRandomPair(u8 *args, Knock *ks) {
    s8 i;
    u8 *pair;

    pair = &args[(random_number(1) & 0xFFFF & 3) * 2];
    for (i = 0; i < 2; i++) {
        ks[i].arg = pair[i];
        ks[i].state = 1;
        ks[i].timer = 2 / gFrameStep;
        if (ks[i].arg == 0xFF) {
            ks[i].state = 0;
        }
    }
}

/* Builds the turn that lines a direction up with a fixed axis: kind 1 is one turn, kind 2 two turns multiplied
   together, any other kind is no turn.
   Both games. */
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode) {
    AxisVec a = D_006D61F0;
    AxisVec b = D_006D6200;
    f32 q1[4];
    f32 q2[4];

    switch (mode) {
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(a.v, v, q);
        break;
    case 2:
        build_direction_pair_quaternion_from_normalized_sum_candidate(a.v, v, q1);
        build_direction_pair_quaternion_from_normalized_sum_candidate(v, b.v, q2);
        flQuatMul(q1, q2, q);
        break;
    default:
        q[2] = 0.0f;
        q[1] = 0.0f;
        q[0] = 0.0f;
        q[3] = 1.0f;
        break;
    }
}

/* Builds the turn that carries direction a onto direction b (from the normalised sum of the two, their outer and
   inner products).
   Both games. */
void build_direction_pair_quaternion_from_normalized_sum_candidate(const f32 *a, const f32 *b, f32 *q) {
    f32 axis[4];
    f32 v[4];

    func_003404F0(axis, a, b);
    flvecNormalize(axis);
    flvecOuterProduct(v, a, axis);
    q[0] = v[0];
    q[1] = v[1];
    q[2] = v[2];
    q[3] = flvecInnerProduct(a, axis);
}
/* Runs an enemy's two knockbacks (a push that fades out), with their strengths in defs. Both games. */
typedef struct {
    s16 vx;
    s16 vz;
    u8 unk4[4];
    s16 dx;
    s16 dz;
    u8 unkC[4];
    u8 state;
    u8 arg;
    u8 timer;
    u8 pad13;
} KnockView;

#pragma push
#pragma optimization_level 4 /* match: -O4 keeps i * 20 in $s0, &ks[i] in $s1, and i in $s2 across both games */
void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks) {
    f32 m[16];
    f32 v[3];
    f32 ax;
    f32 az;
    u8 i;
    s32 idx;
    s16 step;

    for (i = 0; (idx = i) < 2; i++) {
        switch (ks[i].state) {
        case 1:
            if (--ks[i].timer <= 0) {
                ks[i].state++;
            }
            break;
        case 2:
            ks[i].state++;
            flmatInvert(m, t->mtx);
            flvecApplyMat33(v, t->hitDir, m);
            ax = flAbs(v[0]);
            az = flAbs(v[2]);
            ks[i].vx = defs[idx].x;
            ks[i].vz = defs[idx].z;
            if (!(ax <= az)) {
                ks[i].vx = v[0] * ks[i].vx;
                ks[i].vz = v[2] * ks[i].vz;
            } else {
                ks[i].vz = v[0] * ks[i].vz;
                ks[i].vx = v[2] * ks[i].vx;
            }
            ks[i].dx = -(ks[i].vx / defs[idx].frames);
            ks[i].dz = -(ks[i].vz / defs[idx].frames);
            step = gFrameStep;
            ks[i].dx /= step;
            ks[i].dz /= step;
            break;
        case 3:
            if (ks[i].vx != 0) {
                ks[i].vx += ks[i].dx;
                if (ks[i].dx > 0) {
                    if (ks[i].vx > 0) {
                        ks[i].vx = 0;
                    }
                } else if (ks[i].dx < 0) {
                    if (ks[i].vx < 0) {
                        ks[i].vx = 0;
                    }
                }
            }
            if (ks[i].vz != 0) {
                ks[i].vz += ((KnockView *)ks)[i].dz;
                if (((KnockView *)ks)[i].dz > 0) {
                    if (ks[i].vz > 0) {
                        ks[i].vz = 0;
                    }
                } else if (((KnockView *)ks)[i].dz < 0) {
                    if (ks[i].vz < 0) {
                        ks[i].vz = 0;
                    }
                }
            }
            if (ks[i].vx == 0 && ks[i].vz == 0) {
                ks[i].state = 0;
                return;
            }
            break;
        case 0:
            continue;
        }
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(
            t, ((KnockView *)ks)[i].arg, (Knock *)&((KnockView *)ks)[i]);
    }
}
#pragma pop

/* Tells whether the character that an enemy has touched still exists (the second one it touched, or the first when
   there is no second).
   Both games. */
s32 Enemy_HasTouchedCharacter(Thing *t) {
    void *r;

    if (t->touched != 0) {
        if (t->touch2Index != 0xFF) {
            r = Char_Get(t->touch2Type, t->touch2Index);
        } else {
            r = Char_Get(t->touch1Type, t->touch1Index);
        }
        if (r != NULL) {
            return 1;
        }
    }
    return 0;
}

/* Starts a motion on all of an enemy's motion tracks, from the motion table of its type.
   File 1 only. */
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start, f32 blend) {
    s32 i;
    ThingMotion *m = &((ThingMotion *)gEnemyMotionTables[t->kind])[motion];
    MotionSet *ms = t->motions[m->set];
    s32 frames[2];
    s32 f;

    t->motion = motion;
    frames[0] = m->frame1;
    frames[1] = m->frame0;
    for (i = 0; i < ms->nlayers; i++) {
        if (i < 2) {
            f = frames[i];
        } else {
            f = frames[0];
        }
        configure_actor_animation_track_candidate(t, ms, f, i, start, blend);
        t->layers[i].motion = f;
    }
}

/* Starts a motion on one motion track of an enemy, from the motion table of its type.
   File 1 only. */
void Enemy_StartMotionOnTrack(Thing *t, s16 motion, s8 layer, f32 start, f32 blend) {
    ThingMotion *m = &((ThingMotion *)gEnemyMotionTables[t->kind])[motion];
    MotionSet *ms = t->motions[m->set];
    s32 f;

    t->motion = motion;
    if (layer == 0) {
        f = m->frame0;
    } else {
        f = m->frame1;
    }
    configure_actor_animation_track_candidate(t, ms, f, layer, start, blend);
    t->layers[layer].motion = f;
}
void Enemy_EnterState(Thing *t, s32 act, s32 step);

/* Puts an enemy in action 1: step 31 in an offline game and step 6 in an online one in File 1; File 2 always uses
   step 31.
   Both games. */
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t) {
#ifdef VERSION_F2
    is_session_offline();
#else
    if (is_session_offline() == 1) {
#endif
        Enemy_EnterState(t, 1, 0x1F);
#ifndef VERSION_F2
    } else {
        Enemy_EnterState(t, 1, 6);
#endif
    }
#ifndef VERSION_F2
}
#endif
/* Starts motion from frame start: blend -5 (action 1 step 11) or 5 (action 1) per game frame,
   none otherwise. */
#ifdef NON_MATCHING   /* 7 words: the original also loads 5 for a last act[0] test that does nothing */
#pragma opt_propagation off
#pragma opt_propagation reset
#endif

/* NOT USED BY FILE 2: its own is in game/player/player_45_f2.c. */
/* Tells whether enemy t notices victim p: not while t is in action 2 or p is out of the fight (when p is down it
   forgets p), nor while p is in some motions; otherwise Thing_Notices decides.
   File 1 only. */
s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, Victim *p, u32 range, s32 a, f32 far) {
    if (t == NULL || p == NULL) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if (p->status & 0x2000000) {
        return 0;
    }
    if (p->status & 0x178) {
        t->interest[0][p->kind] = 0;
        return 0;
    }
    switch (p->motion) {
    case 0x90:
    case 0xA0:
    case 0xB0:
    case 0xD:
    case 0x2B:
        return 0;
    }
    return Thing_Notices(t, p, range, a, far) != 0;
}

/* Gives an enemy's size, the scale of its variant.
   Both games. */
f32 read_category_resource_float_at_bba_index(Thing *t) {
    return gThingKinds[t->kind].defs[t->def].scale;
}

/* Starts the timer of an enemy's reaction: online, when another player runs the enemy, its enemy set's timer
   restarts by difficulty (plus 2 up to 255); otherwise Enemy_StartSetTimerByDifficulty. Then it keeps its current
   step and tells the other players (event 9).
   File 1 only. */
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t) {
    u8 me;

    if (is_session_submode_1_or_2() == 1) {
        me = gGame.playerNo;
        if (me != get_first_room_owner(t->scenario)) {
            gEnemySetTimer[t->set] = D_006F7617[gGameDifficulty[0] & 3][0];
            if (gEnemySetTimer[t->set] <= 0xFC) {
                gEnemySetTimer[t->set] += 2;
            }
        } else {
            Enemy_StartSetTimerByDifficulty(t, t->unkC85);
        }
    } else {
        Enemy_StartSetTimerByDifficulty(t, t->unkC85);
    }
    t->unkB9E = t->act[1];
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 9);
}

/* The same as the function before it, but keeps the given step instead of the current one.
   Both games. */
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, s32 step) {
    u8 me;

    if (is_session_submode_1_or_2() == 1) {
        me = gGame.playerNo;
        if (me != get_first_room_owner(t->scenario)) {
            gEnemySetTimer[t->set] = D_006F7617[gGameDifficulty[0] & 3][0];
            if (gEnemySetTimer[t->set] <= 0xFC) {
                gEnemySetTimer[t->set] += 2;
            }
        } else {
            Enemy_StartSetTimerByDifficulty(t, t->unkC85);
        }
    } else {
        Enemy_StartSetTimerByDifficulty(t, t->unkC85);
    }
    t->unkB9E = step;
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 9);
}
