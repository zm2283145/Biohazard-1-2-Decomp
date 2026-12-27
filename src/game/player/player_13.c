/* BOTH GAMES | game > player > player_13.c */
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
#include "motion_layout_decls.h"

/* Where bone slot off of t's model is (its world translation). */
#define BONE(t, off) ((f32 *)(FIELD((t)->model, u8 *, off) + 0x30))
extern Thing *D_0023BE58;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);   /* > 0: the motion has ended */
s32 Thing_PickTarget(Thing *t, s32 a);
void *mflRetrieve(s32 handle);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(Thing *t, s32 motion, f32 start, f32 blend);
/* Starts motion from frame start: blend -5 (action 1 step 11) or 5 (action 1) per game frame,
   none otherwise. */
#ifdef NON_MATCHING   /* 7 words: the original also loads 5 for a last act[0] test that does nothing */
#pragma opt_propagation off
#pragma opt_propagation reset
#endif
void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void Enemy_FireShotAtFrame(s32 frame, Thing *t, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
void Enemy_SelectDoorModelAtFrame(s32 frame, Thing *t, f32 speed);
void crossing_gated_descriptor_update_excluding_actions3_and4_candidate(s32 frame, Thing *t, s32 sound, f32 speed);
void Enemy_PlaySoundAtPointAtFrame(s32 frame, Thing *t, f32 *pos, s32 sound, s32 range, f32 speed);

#ifdef VERSION_F2
#define DISTANCE_LEFT f2unkC50
#else
#define DISTANCE_LEFT unkC40
#endif

u16 D_006D7330[2][0x50] = {
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2,
        2, 3, 3, 3, 3, 4, 4, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2,
        2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
        3, 3, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5, 6, 6, 6, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0,
    },
};

/* Counts t's distance left down by its speed (unk4E4); at 0 the speed is cleared and act[2] becomes
   step.
   Both games. */
void consume_motion_x_distance_budget_and_set_phase_when_nonpositive(Thing *t, s32 step) {
#ifdef VERSION_F1_PAL
    /* SLES_515.89 keeps the distance at 0xC50, where File 2 does. */
    typedef struct {
        u8 pad[0xC50];
        f32 left;
    } PalThing;
    PalThing *p = (PalThing *)t;

    p->left -= flAbs(t->rootMove[0]);
    if (p->left <= 0.0f) {
#else
    t->DISTANCE_LEFT -= flAbs(t->rootMove[0]);
    if (t->DISTANCE_LEFT <= 0.0f) {
#endif
        t->act[2] = step;
        t->rootMove[0] = 0.0f;
        t->rootMove[1] = 0.0f;
        t->rootMove[2] = 0.0f;
    }
}

/* Gives each part of t's model (0x24, or 0x49 with unk54D at 1) its word from D_006D7330.
   Both games. */
static void restore_model_node_track_ids_from_kind_table(Thing *t) {
    u32 i;
    u32 n = 0x24;
    void **parts;
    void *p;

    if (t->form == 1) {
        n = 0x49;
    }
    parts = (void **)((u8 *)t->model + 0x820);
    for (i = 0; i < n; i++) {
        p = parts[i];
        if (p != NULL) {
            FIELD(p, u16, 0xC6) = D_006D7330[t->form][i];
        }
    }
}

/* Clears the word at 0xC6 of the model parts that motion n (set n / 100, number n % 100 of
   t's motion file) lists.
   Both games. */
void func_005A1680(Thing *t, s64 n64) {
    s16 n = n64;
    u8 *m = t->motions[0];
    s32 k = ((n / 100) * 200 + (n % 100) * m[1] - m[0]) * 2;
    void *r = mflRetrieve(FIELD(k + (s32)m, u16, 4));
    u32 i;
    void **parts = (void **)((u8 *)t->model + 0x820);

    for (i = 0; i < FIELD(r, s16, 0x2); i++) {
        FIELD(parts[i], s16, 0xC6) = 0;
    }
}

#ifdef VERSION_F2
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(Thing *t, s32 motion, f32 start, f32 blend);
#endif
/* Keeps t in motion: starts it (blend 10, the old one noted in unk520) when layer 0 holds
   another, else advances the motion a frame.
   Both games. */
void blend_motion_when_requested_differs_but_write_current_id_to520_candidate(Thing *t, s32 motion) {
    if (motion != (u16)t->layers[0].motion) {
        t->motion = (u16)t->layers[0].motion;
#ifdef VERSION_F2
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, motion, 0.0f, 10.0f);
#else
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(t, motion, 0.0f, 10.0f);
#endif
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* A number for the motion D_0023BE58's first layer holds: 3, 4, 2 (0xD2 to 0xD4), 5 (0xCA),
   else 0.
   Both games. */
s32 func_0055F500(void) {
    s32 r;

    switch ((u16)D_0023BE58->layers[0].motion) {
    case 0xD2:
        r = 3;
        break;
    case 0xD3:
        r = 4;
        break;
    case 0xD4:
        r = 2;
        break;
    case 0xCA:
        r = 5;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

/* Starts motion on o with blend frames: single-layer sets with a compatible node layout clear the motion's part ids,
   bind layer 0, restore the part ids and clamp loop start to 0; incompatible single-layer sets bind the whole model;
   multi-layer sets configure each layer in set[0]..set[0]+set[1]-1 and record its loop info.
   Both games. */
/* match: -O4 schedules the motion-bank index arithmetic and loop register assignment in the original order. */
#pragma push
#pragma optimization_level 4
void Motion_StartWithLayout(f32 blend, DrawObjFull *o, s64 motion) {
    u8 *set = o->motions[0];
    s16 m;
    u16 id;
    u8 i;

    if (o->flags & 2) {
        o->flags &= ~2;
        blend = 0.0f;
    }
    if (set[1] == 1) {
        if (Motion_IsLayoutCompatible((Thing *)o, motion)) {
            func_005A1680((Thing *)o, motion);
            configure_actor_animation_track_candidate(o, set, (s16)motion, 0, 0.0f, blend);
            restore_model_node_track_ids_from_kind_table((Thing *)o);
            m = (s16)motion;
            if (m & 0x8000) {
                id = *(u16 *)((u8 *)((((m & 0x7FFF) / 100) * 200 + (m & 0x7FFF) % 100) << 1) + (s32)set + sizeof(u32));
            } else {
                id = *(u16 *)((u8 *)(((m / 100) * 200 + (m % 100) * set[1] - set[0]) << 1) + (s32)set + sizeof(u32));
            }
            o->motionTracks[0].restart = flGetMotionSetLoopInfo(id, &o->motionTracks[0].unk8);
            if (o->motionTracks[0].unk8 < 0.0f) {
                o->motionTracks[0].unk8 = 0.0f;
            }
        } else {
            bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta(
                o, ((MotionSetSlots *)set)->slots, (s16)motion, 0.0f, blend);
            return;
        }
    } else {
        for (i = 0; i < set[1]; i++) {
            configure_actor_animation_track_candidate(o, set, (s16)motion, set[0] + i, 0.0f, blend);
            if ((s16)motion & 0x8000) {
                id = *(u16 *)((s32)set + (((((s16)motion & 0x7FFF) / 100) * 200 + ((s16)motion & 0x7FFF) % 100) << 1) +
                              sizeof(u32));
            } else {
                id = *(u16 *)((s32)set + ((((s16)motion / 100) * 200 + ((s16)motion % 100) * set[1] + i) << 1) +
                              sizeof(u32));
            }
            o->motionTracks[set[0] + i].restart = flGetMotionSetLoopInfo(id, &o->motionTracks[set[0] + i].unk8);
            if (o->motionTracks[set[0] + i].unk8 < 0.0f) {
                o->motionTracks[set[0] + i].unk8 = 0.0f;
            }
        }
    }
}
#pragma pop

/* Steps o's motion by tick: single-layer sets with a compatible node layout advance layer 0 while its part track ids
   are cleared and restored; incompatible single-layer sets advance with root-motion wrap accumulation; multi-layer sets
   advance layers set[0]+1..set[0]+set[1]-1 and return layer set[0]'s result.
   Both games. */
s8 Motion_StepWithLayout(f32 tick, DrawObjFull *o) {
    u8 *set = o->motions[0];
    s8 done;
    u32 i;

    if (set[1] == 1) {
        if (Motion_IsLayoutCompatible((Thing *)o, (s16)o->motionTracks[0].motion)) {
            func_005A1680((Thing *)o, (s16)o->motionTracks[0].motion);
            done = advance_actor_animation_track_and_extract_motion_candidate(o, 0, tick);
            restore_model_node_track_ids_from_kind_table((Thing *)o);
            return done;
        }
        return tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary(o, tick);
    }
    for (i = set[0] + 1; i < (u32)(set[0] + set[1]); i++) {
        advance_actor_animation_track_and_extract_motion_candidate(o, i, tick);
    }
    return advance_actor_animation_track_and_extract_motion_candidate(o, set[0], tick);
}
