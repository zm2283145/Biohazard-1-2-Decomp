/* BOTH GAMES | game > not sorted yet > not_sorted_yet_9.c */
/* GAME.BIN: changing an enemy's motion, with the blend time that suits the change. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"

/* A character as test_and_apply_related_actor_interaction_admission_candidate sees it. */
typedef struct {
    u8 unk0[3];
    u8 kind;            /* 0x003: the player number */
    u8 unk4[0x54F - 0x4];
    u8 motion;          /* 0x54F */
    u8 unk550[0xBA0 - 0x550];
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

/* A knockback: a push (vx, vz) dying away by (dx, dz) each frame. */
typedef struct {
    s16 vx;             /* 0x00 */
    s16 vz;             /* 0x02 */
    u8 unk4[4];
    s16 dx;             /* 0x08 */
    s16 dz;             /* 0x0A */
    u8 unkC[4];
    u8 state;           /* 0x10: 0 off, 1 waiting (timer), 2 start, 3 running */
    u8 arg;             /* 0x11 */
    u8 timer;           /* 0x12 */
    u8 pad13;
} Knock;                /* 0x14 */

/* A knockback's strength (along x and z) and how many frames it lasts. */
typedef struct {
    s16 x;
    s16 z;
    s16 frames;
} KnockDef;

typedef struct {
    f32 v[3];
} AxisVec;

extern u8 D_0023BF7C;           /* frames per game frame (1, or 2 at 30 fps) */
extern ThingMotion *D_006F4B70[];       /* by enemy type */
extern u8 *D_006D61E0[4];       /* per mode: per room, the message */
extern AxisVec D_006D61F0;      /* (an axis) */
extern AxisVec D_006D6200;      /* (another axis) */
extern u8 D_00386310[0x100];   /* per enemy set: a timer (0xFF: off) */
extern u8 D_006F7617[][64];     /* per difficulty: the timer an enemy set starts with */

s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, Victim *p, u32 range, s32 a, f32 far);
void configure_actor_animation_track_candidate(Thing *t, MotionSet *ms, s32 frame, u16 layer, f32 start, f32 blend);
#ifdef VERSION_F2
s32 is_session_submode_1_or_2();
#else
s32 is_session_submode_1_or_2(void);
#endif
void construct_actor_state_message_by_opcode_and_update_snapshot_candidate(Thing *t, s8 se, u8 *done);
void publish_shared_record_message(Thing *t);
void enqueue_four_byte_entity_payload_for_matching_registry_owner(s32 type, s32 id, u8 *b, s32 player);
s32 test_registry_kind_two_actor_id_owned_locally(Thing *t);
void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(Thing *t, u8 arg, Knock *k);
void build_direction_pair_quaternion_from_normalized_sum_candidate(const f32 *a, const f32 *b, f32 *q);
void flQuatMul(const f32 *a, const f32 *b, f32 *out);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00577870(Thing *t, KnockDef *defs, Knock *ks);
void *Char_Get(u8 type, u8 n);
s8 Thing_Notices(Thing *t, Victim *p, u32 range, s32 a, f32 far);
void draw_difficulty_bucket_value_into_actor_owner_control_slot_candidate(Thing *t, u8 a);
s32 get_first_room_owner(u16 slot);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start, f32 blend);

/* With is_session_submode_1_or_2 (Options.unk3B 1 or 2): passes t's event se (0: none) on. */
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se) {
    u8 done;

    if (is_session_submode_1_or_2() == 1 && se != 0) {
        done = 0;
        construct_actor_state_message_by_opcode_and_update_snapshot_candidate(t, se, &done);
        if (done) {
            publish_shared_record_message(t);
        }
    }
}

/* With is_session_submode_1_or_2: queues message (3, m) about t's slot (mark type 2) for our player. */
void send_four_byte_actor_record_event_candidate(Thing *t, s32 unused, u8 m) {
    u8 b[4];

    if (is_session_submode_1_or_2() && t->unkB9C != 1) {
        b[1] = m;
        b[0] = 3;
        b[2] = 0;
        b[3] = 0;
        enqueue_four_byte_entity_payload_for_matching_registry_owner(2, t->set, b, D_0048BF60.unk1D);
    }
}

/* Once (0xC2C): message mode (0-3) for this room about t, when t's slot is ours. */
void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 mode) {
#ifdef VERSION_F2
    if (is_session_submode_1_or_2() && t->unkB9C != 1 && t->unkB9A == 1 && (u8)mode < 4 && t->f2unkC49 == 0 && test_registry_kind_two_actor_id_owned_locally(t)) {
#else
    if (is_session_submode_1_or_2() && t->unkB9C != 1 && t->unkB9A == 1 && (u8)mode < 4 && t->unkC2C == 0 && test_registry_kind_two_actor_id_owned_locally(t)) {
#endif
        send_four_byte_actor_record_event_candidate(t, 0, D_006D61E0[(u8)mode][D_00306590.scenario]);
#ifdef VERSION_F2
        t->f2unkC49 = 1;
#else
        t->unkC2C = 1;
#endif
    }
}

/* Sets up t's two knockbacks to wait 2 game frames, with args from one of four pairs in args
   (picked at random; 0xFF: none). */
void initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(u8 *args, Knock *ks) {
    s8 i;
    u8 *pair;

    pair = &args[(random_number(1) & 0xFFFF & 3) * 2];
    for (i = 0; i < 2; i++) {
        ks[i].arg = pair[i];
        ks[i].state = 1;
        ks[i].timer = 2 / D_0023BF7C;
        if (ks[i].arg == 0xFF) {
            ks[i].state = 0;
        }
    }
}

/* q for v by mode: 1 from v about D_006D61F0, 2 that times v about D_006D6200 (flQuatMul),
   otherwise the identity (0, 0, 0, 1). */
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

/* q from a and b's normalised func_003404F0: their outer product and inner product. */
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
/* Runs t's two knockbacks (k, with their strengths in defs). */
#ifdef NON_MATCHING   /* structure right; register use and a kept &state */
void func_00577870(Thing *t, KnockDef *defs, Knock *ks) {
    f32 m[16];
    f32 v[3];
    f32 ax;
    u8 i;
    Knock *k;
    KnockDef *d;

    for (i = 0; i < 2; i++) {
        k = &ks[i];
        switch (k->state) {
        case 1:
            if (--k->timer <= 0) {
                k->state++;
            }
            break;
        case 2:
            k->state++;
            flmatInvert(m, t->mtx);
            flvecApplyMat33(v, (f32 *)((u8 *)t + 0x12C), m);
            ax = flAbs(v[0]);
            d = &defs[i];
            k->vx = d->x;
            k->vz = d->z;
            if (!(ax <= flAbs(v[2]))) {
                k->vx = v[0] * k->vx;
                k->vz = v[2] * k->vz;
            } else {
                k->vz = v[0] * k->vz;
                k->vx = v[2] * k->vx;
            }
            k->dx = -(k->vx / d->frames);
            k->dz = -(k->vz / d->frames);
            k->dx /= (s16)D_0023BF7C;
            k->dz /= (s16)D_0023BF7C;
            break;
        case 3:
            if (k->vx != 0) {
                k->vx += k->dx;
                if (k->dx > 0) {
                    if (k->vx > 0) {
                        k->vx = 0;
                    }
                } else if (k->dx < 0) {
                    if (k->vx < 0) {
                        k->vx = 0;
                    }
                }
            }
            if (k->vz != 0) {
                k->vz += ks[i].dz;
                if (ks[i].dz > 0) {
                    if (k->vz > 0) {
                        k->vz = 0;
                    }
                } else if (ks[i].dz < 0) {
                    if (k->vz < 0) {
                        k->vz = 0;
                    }
                }
            }
            if (k->vx == 0 && k->vz == 0) {
                ks[i].state = 0;
                return;
            }
            break;
        case 0:
            continue;
        }
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(t, ks[i].arg, &ks[i]);
    }
}
#endif

/* Whether t's watched character (0x119/0x11A, or 0x117/0x118 when 0x11A is 0xFF) exists. */
s32 test_entity_reference_descriptor_resolves_to_object_candidate(Thing *t) {
    void *r;

    if (FIELD(t, u8, 0x116) != 0) {
        if (FIELD(t, u8, 0x11A) != 0xFF) {
            r = Char_Get(FIELD(t, u8, 0x119), FIELD(t, u8, 0x11A));
        } else {
            r = Char_Get(FIELD(t, u8, 0x117), FIELD(t, u8, 0x118));
        }
        if (r != NULL) {
            return 1;
        }
    }
    return 0;
}

/* Starts motion on all of t's layers. */
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start, f32 blend) {
    s32 i;
    ThingMotion *m = &D_006F4B70[t->kind][motion];
    MotionSet *ms = t->motions[m->set];
    s32 frames[2];
    s32 f;

    t->unk520 = motion;
    frames[0] = m->frame1;
    frames[1] = m->frame0;
    for (i = 0; i < ms->nlayers; i++) {
        if (i < 2) {
            f = frames[i];
        } else {
            f = frames[0];
        }
        configure_actor_animation_track_candidate(t, ms, f, i, start, blend);
        t->layers[i].frame = f;
    }
}

/* Starts motion on one of t's layers. */
void configure_one_animation_track_from_category_motion_descriptor_candidate(Thing *t, s16 motion, s8 layer, f32 start, f32 blend) {
    ThingMotion *m = &D_006F4B70[t->kind][motion];
    MotionSet *ms = t->motions[m->set];
    s32 f;

    t->unk520 = motion;
    if (layer == 0) {
        f = m->frame0;
    } else {
        f = m->frame1;
    }
    configure_actor_animation_track_candidate(t, ms, f, layer, start, blend);
    t->layers[layer].frame = f;
}
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

/* Action 1 step 0x1F when idle, else step 6. */
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t) {
#ifdef VERSION_F2
    is_idle();
#else
    if (is_idle() == 1) {
#endif
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x1F);
#ifndef VERSION_F2
    } else {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 6);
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
/* Whether t can hit p: not in action 2, p not out (0x2000000) or down (0x178: t forgets p,
   unkBF8) nor in motions 0x90, 0xA0, 0xB0, 0xD or 0x2B; then Thing_Notices. */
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
        t->unkBF8[0][p->kind] = 0;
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

/* The enemy's size (its variant's scale). */
f32 read_category_resource_float_at_bba_index(Thing *t) {
    return D_00357500[t->kind].defs[t->def].scale;
}

/* t leaves: online, when another player runs it, its enemy set's timer restarts (by difficulty,
   plus 2 up to 0xFF); otherwise draw_difficulty_bucket_value_into_actor_owner_control_slot_candidate. Then it keeps its step and sounds 9. */
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t) {
    u8 me;

    if (is_session_submode_1_or_2() == 1) {
        me = D_0048BF60.unk1D;
        if (me != get_first_room_owner(t->scenario)) {
            D_00386310[t->set] = D_006F7617[D_0048C01A[0] & 3][0];
            if (D_00386310[t->set] <= 0xFC) {
                D_00386310[t->set] += 2;
            }
        } else {
            draw_difficulty_bucket_value_into_actor_owner_control_slot_candidate(t, t->unkC85);
        }
    } else {
        draw_difficulty_bucket_value_into_actor_owner_control_slot_candidate(t, t->unkC85);
    }
    t->unkB9E = t->act[1];
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 9);
}

/* As refresh_actor_control_and_snapshot_current_substate_candidate, keeping step in unkB9E. */
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, s32 step) {
    u8 me;

    if (is_session_submode_1_or_2() == 1) {
        me = D_0048BF60.unk1D;
        if (me != get_first_room_owner(t->scenario)) {
            D_00386310[t->set] = D_006F7617[D_0048C01A[0] & 3][0];
            if (D_00386310[t->set] <= 0xFC) {
                D_00386310[t->set] += 2;
            }
        } else {
            draw_difficulty_bucket_value_into_actor_owner_control_slot_candidate(t, t->unkC85);
        }
    } else {
        draw_difficulty_bucket_value_into_actor_owner_control_slot_candidate(t, t->unkC85);
    }
    t->unkB9E = step;
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 9);
}
