/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_hit_f1.c */
/* Mutant shark Neptune (type 26), File 1: its start position, taking a hit (Neptune_TakeHit, Neptune_Flinch) and
   starting
   its idle and attack actions. */

#include "common.h"
#include "thing.h"
#include "enemy.h"

/* Neptune's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0x115];
    u8 unk115;               /* 0x115: (flags) */
} Neptune;

extern s16 D_0023B0B0[4]; /* by the side it was hit on: how fast it turns */
extern u8 gFrameStep; /* frames per game frame */
extern void *D_0023BFA8; /* who hit it */
extern Thing *D_0023BFAC;
extern void (*gHitEffects[])(Thing *, s32); /* the effects of the kinds of hits */
extern EnemySet gEnemySets[];

s32 Enemy_ApplyHitDamage(Thing *t, void *o, s16 lim);
void clear_class_zero_actor_d2c_word_candidate(void *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);
void Enemy_RunHitReaction(Thing *t, s32 a);
u16 random_number(s32 n);
int is_session_submode_1_or_2(void);
void Player_CountHit(void *o);
void Neptune_ResetForNextAttack(Thing *t);
u16 return_cached_target_bearing_relative(Thing *t, void *o);
void set_actor_6ce_descriptor_after_track_count_scan_candidate(Thing *t, s32 motion, s32 a, s32 b, f32 start);
void *Enemy_FindAttacker(Thing *t);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Puts the shark at its start: level with the player in z, or at a random point along the pool two times in three,
   facing across the pool.
   File 1 only. */
#ifdef NON_MATCHING /* 9 words: the random numbers are in other registers, an argument is set an instruction later */
void Neptune_PickStartPosition(Thing *t) {
    u32 pick;
    u32 n;

    FIELD(t, u32, 0x38) = 0x43E10000;
    t->pos[2] = D_0023BFAC->pos[2];
    t->rot[1] = 0x4000;
    pick = ((random_number(1) & 0xFFFF) % 3U) & 0xFFFF;
    if (pick != 0) {
        n = ((random_number(1) & 0xFFFF) % 20U) & 0xFFFF;
        t->pos[2] = (f32)0x1644 + 100.0f * (f32)n;
    }
}
#endif

/* Action 3, steps 0 to 2. Flinches from a hit: motion 0xC, or 0xD after the hardest (step 2), then starts over.
   File 1 only. */
void Neptune_Flinch(Thing *t) {
    s32 motion;

    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        t->unk9A = D_0023B0B0[t->hitWhere];
        switch (t->act[1]) {
        case 0:
        case 1:
            motion = 0xC;
            break;
        case 2:
            motion = 0xD;
            break;
        }
        /* match: one argument more than the function takes, as in the original */
        set_actor_6ce_descriptor_after_track_count_scan_candidate(t, motion, 0xA, 0, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            Neptune_ResetForNextAttack(t);
        }
        break;
    }
}

/* Starts action 1 at step 0, or at step 1 for the second kind of shark.
   File 1 only. */
void Neptune_StartIdleAction(Thing *t) {
    if (t->unk4 == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    } else {
        t->act[0] = 1;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    }
}

/* Starts action 1 at step 0, or action 2 at step 1 for the second kind of shark.
   File 1 only. */
void Neptune_StartIdleOrAttackAction(Thing *t) {
    if (t->unk4 == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    } else {
        t->act[0] = 2;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    }
}

/* Takes a hit: remembers the attacker and the side it came from (unkB1F, in quarter turns), takes the damage off and
   starts action 3 at the step for how hard it was (parts2[0]). Returns 0, with action 4 started, when the hit kills
   it.
   File 1 only. */
s32 Neptune_TakeHit(Thing *t) {
    s8 result;

    D_0023BFA8 = Enemy_FindAttacker(t);
    t->attacker = D_0023BFA8;
    t->hitWhere = (u16)((u32)(u16)(return_cached_target_bearing_relative(t, D_0023BFA8) & 0xC000) >> 14);
    *(s16 *)t->unk10 = 8 / gFrameStep;
    ((Neptune *)t)->unk115 |= 1;
    result = Enemy_ApplyHitDamage(t, D_0023BFA8, 1000);
    gHitEffects[t->parts2[1]](t, 0x1A);
    gEnemySets[t->set].hp = t->hp;
    clear_class_zero_actor_d2c_word_candidate(D_0023BFA8);
    if (result == 1) {
        t->noHitTimer = 0xFF;
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Player_CountHit(D_0023BFA8);
        return 0;
    }
    switch (t->parts2[0]) {
    case 0:
        break;
    case 1:
        t->act[0] = 3;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        break;
    case 2:
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        break;
    }
    return 1;
}

/* In an online session, tells the other players about the shark's new action.
   File 1 only. */
void Neptune_SendActionOnline(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    }
}
