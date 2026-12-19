/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_event_flag_wait_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): waiting for its set and a scene flag before it arrives. */

#include "common.h"
#include "actorm.h"
#include "enemy.h"

extern u32 gEventFlags[];            /* the scene's flags */
extern EnemySet gEnemySets[];
extern u8 gFrameStep;                 /* frames per game frame */

void activate_actor_animation_track_banks(void *a);
void AlphaHunter_StartIdleOrRoam(ActorM *a);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorM *a, s32 flag);
void AlphaHunter_ChangeMotionNoBlendF2();
s8 tick_actor_animation_tracks_candidate(void *a, f32 speed);

/* Whether flag `bit` of a word is set. match: passing the table word through a parameter keeps the operand order.
   File 2 only. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Action 10, step 3. Waits until its set starts, then until the scene flag in its parameters is set (0: none), then as
   many seconds as the set says, and chooses to idle or roam.
   File 2 only. */
void AlphaHunter_WaitForEventFlag(ActorM *a) {
    u8 bit;
    s32 sbit;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        AlphaHunter_ChangeMotionNoBlendF2(a, 0);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (gEnemySets[a->unkBB0].released != 0) {
            a->unkE = (s16)gEnemySets[a->unkBB0].startDelay * 60 / gFrameStep;
            sbit = a->unkBC9;
            if (sbit == 0 || BitSet(gEventFlags[(u8)sbit >> 5], (u8)sbit & 0x1F)) {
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
        if (BitSet(gEventFlags[bit >> 5], bit & 0x1F)) {
            a->act[2]++;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->unkE <= 0) {
            AlphaHunter_StartIdleOrRoam(a);
        }
        break;
    }
}
