/* FILE 2 ONLY | game > enemies > queen leech > queen_leech_helpers_f2.c */
/* Queen leech (type 19), File 2: starting a motion, finding the nearest player, sending its action online and
   starting its glide. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "ver.h"
#include "actor_f2.h"
#include "options.h"
#include "gamedecl.h"
#include "actord.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "item.h"

void QueenLeech_WatchPlayersStep(Thing *t);
extern s16 D_006FBA74[][3];
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(DrawObjFull *o, s16 motion,
    s8 blend, f32 start);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

extern DrawObjFull gPlayers[];
extern s16 D_0023BF94;
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
f32 Thing_MeasurePlayerDistance(ActorF2 *t, s8 p);
s32 test_actor_category_two_substate_forty_one_candidate(ActorF2 *a);
s32 is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorF2 *a, s8 se);

/* Action 1, step 6. Becomes unhittable, then runs the watching step.
   File 2 only. */
void QueenLeech_WatchPlayersInvulnerable(Thing *t) {
    t->noHitTimer = 0xFF;
    QueenLeech_WatchPlayersStep(t);
}

/* Starts a motion with a blend of the given length from a frame (a motion that is playing already plays on) and
   turns its tracks on.
   File 2 only. */
void QueenLeech_StartMotion(DrawObjFull *o, s32 motion, s32 blend, f32 start) {
    if (o->unk1F2 != D_006FBA74[motion][0]) {
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, motion, blend, start);
        activate_actor_animation_track_banks(o);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

/* Returns the number (0 to 3) of the in-game player nearest to the given actor, leaving out
   character 2 while the byte at 0x54B is 0x41; 0xFF when there is none.
   File 2 only. */
u8 QueenLeech_FindNearestPlayer(ActorF2 *who) {
    u8 best;
    f32 bestDist;
    f32 dist;

    best = 0xFF;
    bestDist = 999999;
    for (D_0023BF94 = 0; D_0023BF94 < 4; D_0023BF94++) {
        /* @bug: the flag 8 test reads the best player so far instead of the one being looked at; until one is found
           that is entry 0xFF, past the table. */
        if (Char_IsOutOfGame((ActorF2 *)&gPlayers[D_0023BF94], 0) == 0
            && !(((ActorF2 *)&gPlayers[best])->unkBB8 & 8)
            && test_actor_category_two_substate_forty_one_candidate((ActorF2 *)&gPlayers[D_0023BF94]) == 0) {
            dist = Thing_MeasurePlayerDistance(who, D_0023BF94);
            if (dist < bestDist) {
                best = D_0023BF94;
                bestDist = dist;
            }
        }
    }
    return best;
}

/* In an online session, tells the other players about the queen leech's new action.
   File 2 only. */
void QueenLeech_SendActionOnline(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate((ActorF2 *)t, t->tellOthers);
    }
}

/* Starts action 5 (gliding back to its saved place) at step 0.
   File 2 only. */
void QueenLeech_StartGlide(ActorF2 *a) {
    a->act[0] = 5;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}
