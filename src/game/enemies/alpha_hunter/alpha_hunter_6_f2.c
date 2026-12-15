/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_6_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): waiting for its set and a scene flag before it arrives. */

#include "common.h"
#include "actorm.h"
#include "enemy.h"

extern u32 D_0048AD90[];            /* the scene's flags */
extern EnemySet D_0071A030[];
extern u8 D_24B1D0;                 /* frames per game frame */

void activate_actor_animation_track_banks(void *a);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(ActorM *a);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorM *a, s32 flag);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(ActorM *a, s32 motion);
s8 tick_actor_animation_tracks_candidate(void *a, f32 speed);

/* Whether flag `bit` of a word is set. match: passing the table word through a parameter keeps the operand order. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Action 10, step 3. Waits until its set starts, then until the scene flag in unkBC9 is set (0: none), then as many
   seconds as the set says, and chooses to idle or roam. */
void tick_wait_for_scene_bit(ActorM *a) {
    u8 bit;
    s32 sbit;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(a, 0);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->unkE = (s16)D_0071A030[a->unkBB0].unk41 * 60 / D_24B1D0;
            sbit = a->unkBC9;
            if (sbit == 0 || BitSet(D_0048AD90[(u8)sbit >> 5], (u8)sbit & 0x1F)) {
                a->act[2] = 3;
            } else {
                a->act[2]++;
            }
            a->unkC48 = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        bit = a->unkBC9;
        if (BitSet(D_0048AD90[bit >> 5], bit & 0x1F)) {
            a->act[2]++;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->unkE <= 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(a);
        }
        break;
    }
}
