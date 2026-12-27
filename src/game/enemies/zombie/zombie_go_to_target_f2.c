/* FILE 2 ONLY | game > enemies > zombie > zombie_go_to_target_f2.c */
/* The zombie walking to a target that is waiting for it (File 2): steps 1 to 3 of action 1, step 0x1D.

   Zombie_GoToTargetNodeStart (zombie_steps.c) is step 0: it picks the route point nearest the target. Then, run by
   Zombie_GoToTargetNode (zombie.c) from its table of steps:
     step 1  Zombie_GoToTargetWalkAndTurn  walks to the point and turns to the heading, then starts motion 0x32;
     step 2  Zombie_GoToTargetPlayTurn     plays motion 0x32 out and starts motion 0x33;
     step 3  Zombie_GoToTargetProbeAhead    keeps walking while a probe straight ahead answers 2, then starts motion
             0x34.
   Each step hands the zombie on to another action when its target is gone or no longer has status flag 0x800 (the flag
   is guessed to mean the target is waiting; its meaning is not known). What the probe looks for is a guess too: the
   surface it hits behaves like a door with a lock state, but no caller or data shows a door (unknowns.tsv). File 1's
   version of step 3 is Zombie_GoToTargetNodeProbe in zombie_chase_and_grab_hold_f1.c. */

#include "common.h"
#include "actor_f2.h"
#include "enemy_f2_steps.h"
#include "gamedecl.h"
#include "vu0.h"


/* Step 1: walks to within 10 units of the route point while turning to the heading in unk9A, and starts motion 0x32
   once it faces that way. Hands the zombie on to another action when the target is gone or no longer has flag 0x800
   (guessed: waiting).
   File 2 only. */
void Zombie_GoToTargetWalkAndTurn(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    if (target == NULL) {
        Enemy_EndAction(a);
        return;
    }
    if (!(target->unkBB8 & 0x800)) {
        Enemy_EndAction(a);
        return;
    }
    move_actor_by_rotated_offset(a, 10.0f, a->unkC60, D_007267C8);
    if (Enemy_TurnYawLimited(a, a->unk9A - a->rot[1], 0x400) != 0) {
        a->act[2]++;
        Zombie_SetMotionBlend((Thing *)a, 0x32, 0);
    }
}

/* Step 2: plays motion 0x32 out and then starts motion 0x33 (keeping only bit 0 of contactFlags, which step 3 sets
   again), keeping within 10 units of the route point. Hands the zombie on to another action when the target is gone or
   no longer has flag 0x800 (guessed: waiting).
   File 2 only. */
void Zombie_GoToTargetPlayTurn(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        a->act[2]++;
        a->contactFlags &= 1;
        Zombie_SetMotionBlend((Thing *)a, 0x33, 0);
        activate_actor_animation_track_banks(a);
    }
    if (target == NULL) {
        Enemy_EndAction(a);
        return;
    }
    if (!(target->unkBB8 & 0x800)) {
        Enemy_EndAction(a);
        return;
    }
    move_actor_by_rotated_offset(a, 10.0f, a->unkC60, D_007267C8);
}

/* Step 3: probes 120 units straight ahead at height 110 (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate
   in collision.c). While the probe answers 2 the zombie keeps walking to the route point; as soon as it does not, the
   zombie starts motion 0x34. Guess: the probe tests for a door-like surface and 2 is its locked state. Hands the zombie
   on to another action when the target is gone or no longer has flag 0x800 (guessed to mean waiting).
   File 2 only. */
void Zombie_GoToTargetProbeAhead(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;
    ActorF2 *target;

    target = a->target;
    a->unkC9E = 1;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    if (target == NULL) {
        Enemy_EndAction(a);
        return;
    }
    if (!(target->unkBB8 & 0x800)) {
        Enemy_EndAction(a);
        return;
    }
    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, &off, a->rot[1], &hit, &normal) != 2) {
        a->act[2]++;
        a->contactFlags |= 1;
        Zombie_SetMotionBlend((Thing *)a, 0x34, 0);
        return;
    }
    move_actor_by_rotated_offset(a, 10.0f, a->unkC60, (f32 *)D_007267C8);
}
