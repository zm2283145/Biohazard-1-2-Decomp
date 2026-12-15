/* FILE 2 ONLY | game > enemies > dog > dog_5_f2.c */
/* GAME.BIN, File 2: step handlers of enemies that appear or get up again, between 0x5C0000 and 0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"

extern EnemySet D_0071A030[];
extern u8 D_00386310[];

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(ActorD *a, s32 motion, f32 start);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(ActorD *a, s32 act, s32 step);
/* match: the original passes these callees an argument register it did not set (a third value in a2, the character
   slot in a1), so they are declared without a prototype. */
void conditionally_encode_actor_action_and_flush_changed_record_candidate();

/* Step handler of an enemy getting up: step 0 turns it by an amount that fits the motion it was in (a quarter turn back
   for 26, 0x16C1 forward for 30, half a turn and a flip of the first angle for 21 and 22), starts motion 0x21, switches
   off its set's timer in D_00386310, gives it full health when it had none and clears its set's flags. Step 1 waits for
   the motion to end and then goes to action 1, step 6, or step 7 when the target is 0x1556 or more to either side. */
void func_005DD3E0(ActorD *a) {
    s16 t;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unk520 == 26) {
            a->rot[1] = a->rot[1] - 0x4000;
        } else if (a->unk520 == 30) {
            a->rot[1] = a->rot[1] + 0x16C1;
        } else if (a->unk520 == 21 || a->unk520 == 22) {
            a->rot[0] = -a->rot[0];
            a->rot[1] = a->rot[1] - 0x8000;
        }
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(a, 0x21, 0.0f);
        D_00386310[a->unkBB0] = 0xFF;
        if (a->unk540 <= 0) {
            a->unk540 = a->unk542;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 8);
        }
        a->unkC4C = 0;
        D_0071A030[a->unkBB0].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            t = a->unkBF4;
            if (t >= 0x1556 || t < -0x1555) {
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(a, 1, 7);
                a->act[2] = 0;
                a->act[3] = 6;
                return;
            }
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(a, 1, 6);
        }
        break;
    }
}
