/* BOTH GAMES | game > enemies > giant spider > giant_spider_bite.c */
/* Giant spider (type 7), both games: the stagger and bite steps. */

#include "common.h"
#include "thing.h"
#include "ver.h"
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

extern f32 gEnemySpeedsColumn2[][3];
extern u8 gFrameStep;

void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantSpider_StartAction(Thing *t, s32 act, s32 step);
void GiantSpider_ChooseAction(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);

/* Plays a stagger motion, then goes down (action 4, step 4 or 5, by its health) when it ends.
   Both games. */
void GiantSpider_StaggerStep(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantSpider_StartAction(t, 4, 4);
            } else {
                GiantSpider_StartAction(t, 4, 5);
            }
        }
        break;
    }
}

/* While it has a target, bites: plays the bite motion with a hit zone, then chooses its next action.
   Both games. */
void GiantSpider_BiteStep(Thing *t) {
    u8 profile;

    if (t->target != NULL) {
        t->moveFlags |= 8;
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            GiantSpider_PlayMotion(t, 0xC, 0.0f);
            t->parts[33] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x80, 1);
            break;
        case 1:
            profile = t->speedRow;
            if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
                GiantSpider_ChooseAction(t);
                t->timer3 = 0x12C / gFrameStep;
            }
            break;
        }
    }
}
