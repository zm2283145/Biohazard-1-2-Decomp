// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common > actor_motion_by_layout_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's start and advance of an actor's motion: when the motion is made for a smaller skeleton, the model's parts
   lose their track numbers while it is read, and get them back after it. */

#include "actor_motion_by_layout_f2.h"

/* match: the three helpers here are static, for then the compiler knows which registers they leave alone. */
/* Whether motion n is made for the smaller skeleton of a character's or an npc's model (or there is none).
   match: a goto here, as the original jumps the same way.
   Runs when Motion_StartWithLayout and Motion_StepWithLayout call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
static s32 Motion_IsLayoutCompatible(Thing *t, s16 n) {
    MotionSlots *set = (MotionSlots *)t->motions[0];
    s16 *m;
    s32 h = set->slot[(n / 100) * 200 + (n % 100) * set->stride - set->base];

    if (h == 0) {
        return 1;
    }
    m = (s16 *)mflRetrieve((u16)h);
    switch (t->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        break;
    default:
        goto no;
    }
    if (t->form == 1) {
        switch (m[1]) {
        case 0x16:
        case 0x49:
            return 1;
        }
    } else {
        switch (m[1]) {
        case 0x16:
        case 0x24:
            return 1;
        }
    }
no:
    return 0;
}

/* match: the count is read from the motion each time round. */
#pragma push
#pragma opt_loop_invariants off
/* Takes the track number from each part of t's model that motion n lists.
   File 2 only. */
void func_005A1680(Thing *t, s16 n);
#pragma pop

/* Gives each part of t's model its track number again.
   File 2 only. */
void restore_model_node_track_ids_from_kind_table(Thing *t);

/* Advances the actor's motion by tick frames on every track. Returns whether the main one ended.
   Runs when initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s8 Motion_StepWithLayout(f32 tick, ActorF2 *o) {
    MotionSlots *set = (MotionSlots *)((Thing *)o)->motions[0];
    s8 ended;
    u32 i;

    if (set->stride == 1) {
        if (Motion_IsLayoutCompatible((Thing *)o, o->unk1F2) != 0) {
            func_005A1680((Thing *)o, o->unk1F2);
            ended = advance_actor_animation_track_and_extract_motion_candidate((DrawObjFull *)o, 0, tick);
            restore_model_node_track_ids_from_kind_table((Thing *)o);
        } else {
            ended = tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary((DrawObjFull *)o, tick);
        }
    } else {
        for (i = set->base + 1; i < set->base + set->stride; i++) {
            advance_actor_animation_track_and_extract_motion_candidate((DrawObjFull *)o, i, tick);
        }
        ended = advance_actor_animation_track_and_extract_motion_candidate((DrawObjFull *)o, set->base, tick);
    }
    return ended;
}
#endif

/* The id of a motion in a set; bit 0x8000 asks for the first track of a set of whole motions.
   File 2 only. */
static inline u16 find_motion(MotionSlots *set, s16 motion) {
    if (motion & 0x8000) {
        s32 n = motion & 0x7FFF;

        return set->slot[(n / 100) * 200 + n % 100];
    }
    return set->slot[(motion / 100) * 200 + (motion % 100) * set->stride - set->base];
}

/* Starts a motion on every track of the actor, blended in over blend frames, and notes where each one loops.
   Runs when initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Motion_StartWithLayout(f32 blend, DrawObjFull *o, s16 motion) {
    MotionSlots *set = (MotionSlots *)((Thing *)o)->motions[0];
    u32 flags;
    s32 id;
    u8 i;

    flags = o->flags;
    if (flags & 2) {
        blend = 0.0f;
        o->flags = flags & ~2;
    }
    if (set->stride == 1) {
        if (Motion_IsLayoutCompatible((Thing *)o, motion) != 0) {
            func_005A1680((Thing *)o, motion);
            configure_actor_animation_track_candidate(o, (MotionSet *)set, motion, 0, 0.0f, blend);
            restore_model_node_track_ids_from_kind_table((Thing *)o);
            o->motionTracks[0].restart = flGetMotionSetLoopInfo(find_motion(set, motion), &o->motionTracks[0].unk8);
            if (o->motionTracks[0].unk8 < 0.0f) {
                o->motionTracks[0].unk8 = 0.0f;
            }
        } else {
            bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta(o, (u16 *)set->slot, motion,
                                                                                          0.0f, blend);
        }
    } else {
        for (i = 0; i < set->stride; i++) {
            configure_actor_animation_track_candidate(o, (MotionSet *)set, motion, set->base + i, 0.0f, blend);
            if (motion & 0x8000) {
                id = set->slot[((motion & 0x7FFF) / 100) * 200 + (motion & 0x7FFF) % 100];
            } else {
                id = set->slot[(motion / 100) * 200 + (motion % 100) * set->stride + i];
            }
            o->motionTracks[set->base + i].restart =
                flGetMotionSetLoopInfo((u16)id, &o->motionTracks[set->base + i].unk8);
            if (o->motionTracks[set->base + i].unk8 < 0.0f) {
                o->motionTracks[set->base + i].unk8 = 0.0f;
            }
        }
    }
}
#endif
