/* BOTH GAMES | game > enemies > regis licker > regis_licker_actions.c */
/* Regis Licker (type 20): starting an action (RegisLicker_SetAction) and a motion (RegisLicker_StartMotion), the
   timers a step
   starts with, and what happens after a hit. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

extern u8 gFrameStep;           /* frames per game frame (1, or 2 at 30 fps) */

void RegisLicker_SetStepTimers(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);   /* > 0: the motion has ended */
void activate_actor_animation_track_banks(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 bank, s32 a);
void RegisLicker_ChooseNextAction(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* Starts an action at a step: remembers the old action, sets the step's timers and tells the others.
   Both games. */
void RegisLicker_SetAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    RegisLicker_SetStepTimers(t);
    t->tellOthers = 1;
}

/* NOT USED BY FILE 2: its own is in game/enemies/regis_licker/regis_licker_actions_f2.c. */
/* Starts a motion from a frame, blending -16 into motion 6 and 10 frames in action 1; a motion that is playing
   already plays on.
   File 1 only. */
void RegisLicker_StartMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (motion == 6) {
            blend = -16.0f;
        } else if (t->act[0] == 1) {
            blend = 10.0f;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Sets what a step starts with: a wait of one second (60 frames) when it goes from attacking back to idling, and a
   random variant (0 to 2) for the reaction step.
   Both games. */
void RegisLicker_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    if (t->act[0] == 1 && t->act[1] == 0 && t->prevAct[0] == 2 && t->prevAct[1] == 0) {
        t->timer1 = 60 / gFrameStep;
    }
    if (t->act[0] == 3 && t->act[1] == 0) {
        t->act[3] = random_number(1) % 3;
    }
}

/* Goes on after a hit: with no health left it starts dying (action 4, step 0), otherwise it picks what to do next.
   Both games. */
void RegisLicker_AfterHitStep(Thing *t) {
    if (t->hp <= 0) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        RegisLicker_SetAction(t, 4, 0);
    } else {
        RegisLicker_ChooseNextAction(t);
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/regis_licker/regis_licker_actions_f2.c. */
/* Starts the motion of a Regis Licker that has just been set up: lying dead (motion 0x11) in action 4, else motion
   0.
   File 1 only. */
void RegisLicker_StartFirstMotion(Thing *t) {
    if (t->act[0] == 4) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x11, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 2, step 3: chains motions 8, 9 and 10 with paired hit descriptors (0x58/0x84, then 0x59/0x85).
   Both games. */
void RegisLicker_TripleSlash(Thing *t) {
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        RegisLicker_StartMotion(t, 8, 0.0f);
        activate_actor_animation_track_banks(t);
        t->timer1 = 2;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        RegisLicker_StartMotion(t, 9, 0.0f);
        activate_actor_animation_track_banks(t);
        t->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x58, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x84, 1);
        t->timer0 = 0;
        t->timer1 = 2;
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++;
            t->contactFlags |= 1;
        }
        break;
    case 4:
        t->act[2]++;
        RegisLicker_StartMotion(t, 10, 0.0f);
        t->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x59, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x85, 1);
        return;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            RegisLicker_ChooseNextAction(t);
        }
        break;
    }
}
