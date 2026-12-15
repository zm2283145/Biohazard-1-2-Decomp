/* FILE 2 ONLY | game > doors > doors_f2.c */
/* GAME.BIN, File 2: choosing the next action of an enemy, and the values its motion gives by frame, between 0x648000
   and 0x6A0900. */
#include "common.h"
#include "actor_f2.h"
#include "gamedecl.h"
extern f32 D_007267C8[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(ActorF2 *a, Vec3 *off, s16 ang, Vec3 *hit,
                                                                  Vec3 *normal);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void func_00615DB0(ActorF2 *a, f32 x, f32 *pos, f32 *offset);

/* Last step of following a target that has status flag 0x800: keeps near the point at 0xC60 while the door ahead
   (probed 120 units out at height 110) is in lock state 2, then starts motion 0x34. It picks another action when the
   target is gone or no longer has the flag. */
void func_00678720(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;
    ActorF2 *target;

    target = a->target;
    a->unkC9E = 1;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    if (target == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    if (!(target->unkBB8 & 0x800)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, &off, a->rot[1], &hit, &normal) != 2) {
        a->act[2]++;
        a->unk115 |= 1;
        func_00678E60(a, 0x34, 0);
        return;
    }
    func_00615DB0(a, 10.0f, a->unkC60, D_007267C8);
}
