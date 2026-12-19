/* BOTH GAMES | game > enemies > giant spider > giant_spider_actions.c */
/* Giant spider (type 7), both games: playing motions, starting actions and reacting to a hit. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern u8 gFrameStep; /* frames per game frame */

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantSpider_SetStepTimers(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* NOT USED BY FILE 2: its own is in game/enemies/giant_spider/giant_spider_f2.c. */
/* Starts a motion, blending into it over 5 frames in action 1 (except from some motions). Leaving a motion that
   ends facing the other way turns the spider round. A motion that is already playing plays on.
   File 1 only. */
void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (cur == 0x11) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x18) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x1B) {
            t->rot[1] += 0x8000;
        } else if (cur == 0xC) {
            t->rot[1] += 0x8000;
        }
        if (t->act[0] == 1 && cur != 2 && cur != 3 && cur != 0x11 && cur != 0x16 && cur != 5 && cur != 0xC) {
            blend = 5.0f * gFrameStep;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Starts the given action at the given step and sets that step's timers.
   Both games. */
void GiantSpider_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    GiantSpider_SetStepTimers(t);
    t->tellOthers = 7;
}

/* Starts what follows a hit that takes the spider down. On the floor that is action 4: step 0 after the hardest
   hit, else step 5 dead or 3 alive. From a wall or the ceiling it is action 3, step 1 or 2.
   Both games. */
void GiantSpider_StartDownAfterHit(Thing *t) {
    switch (t->posture) {
    case 0:
        if (t->parts2[0] == 2) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            t->act[0] = 4;
            if (t->hp <= 0) {
                t->act[1] = 5;
            } else {
                t->act[1] = 3;
            }
        }
        break;
    case 1:
        t->act[0] = 3;
        t->act[1] = 1;
        break;
    case 2:
        t->act[0] = 3;
        t->act[1] = 2;
        break;
    }
}

/* Starts its walking motion when the step is 1 or 4 (walking about or chasing), its standing motion for any other
   step.
   Both games. */
void GiantSpider_PlayWalkOrStandMotion(Thing *t, s8 k) {
    switch (k) {
    case 1:
    case 4:
        GiantSpider_PlayMotion(t, 1, 0.0f);
        break;
    default:
        GiantSpider_PlayMotion(t, 0, 0.0f);
        break;
    }
    activate_actor_animation_track_banks(t);
}

/* Starts what follows a hit. Without health it goes down; the hardest hit knocks it over (action 4, step 0) or off
   its wall or ceiling (action 3, step 1 or 2); any other hit makes it flinch (action 3, step 0).
   Both games. */
void GiantSpider_StartHitReaction(Thing *t) {
    if (t->hp <= 0) {
        GiantSpider_StartDownAfterHit(t);
        return;
    }
    if (t->parts2[0] == 2) {
        switch (t->posture) {
        case 0:
            t->act[0] = 4;
            t->act[1] = 0;
            break;
        case 1:
            t->act[0] = 3;
            t->act[1] = 1;
            break;
        case 2:
            t->act[0] = 3;
            t->act[1] = 2;
            break;
        }
    } else {
        t->act[0] = 3;
        t->act[1] = 0;
    }
}
