/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter_resume_and_turn.c */
/* Gamma hunter (type 23), both games: restarting the motion it should be playing and the side-step turn. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "enemy_ai.h"

void activate_actor_animation_track_banks(DrawObjFull *o);

/* File 2's names for the same functions and data. */
#ifdef VERSION_F2
#define D_00341EB0 func_00341EB0
#define select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390 select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30
#define configure_all_animation_tracks_from_category_motion_descriptor_candidate func_0057CC60
#endif
extern u8 gFrameStep;
extern u8 D_00341EB0[];
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s16 S16_ClampAbs(s16 v, s16 lim);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(DrawObjFull *o, s16 motion, f32 start,
                                                                              f32 blend);
void GammaHunter_PlayMotion(DrawObjFull *o, s32 motion,
                                                                                    f32 start);
void GammaHunter_StartAction(DrawObjFull *o, s32 a, s32 b);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(DrawObjFull *o, s32 motion, f32 start);

/* Starts again the motion the gamma hunter should be playing for its action and step (a lying-down motion in action
   4, otherwise an idle one, the water one in water) and switches its motion tracks on.
   Both games. */
void GammaHunter_RestartMotion(DrawObjFull *o) {
    if (o->act[0] == 4) {
        switch (o->act[1]) {
        case 0:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x2C, 0.0f, 0.0f);
            break;
        case 3:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x2F, 0.0f, 0.0f);
            break;
        case 6:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x32, 0.0f, 0.0f);
            break;
        default:
            if (o->inWater != 0) {
                configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x32, 0.0f, 0.0f);
            } else {
                configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0x2C, 0.0f, 0.0f);
            }
            break;
        }
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->inWater != 0) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 3, 0.0f, 0.0f);
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(o);
}

/* Action 1, step 5: turns toward its target with a side-step motion (which one depends on water and on the side the
   target is on) until its wait ends or the target is nearly ahead, then returns to the step saved in act[3].
   Both games. */
void GammaHunter_SideStepTurnStep(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->inWater != 0) {
            if (((Thing *)o)->targetAngle < 0) {
                GammaHunter_PlayMotion(o, 9, 0.0f);
            } else {
                GammaHunter_PlayMotion(o, 0xA, 0.0f);
            }
            ((Thing *)o)->unk9A = gFrameStep * 0xB6;
        } else {
            if (((Thing *)o)->targetAngle < 0) {
                GammaHunter_PlayMotion(o, 7, 0.0f);
            } else {
                GammaHunter_PlayMotion(o, 8, 0.0f);
            }
            ((Thing *)o)->unk9A = gFrameStep * 0xA3;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (--o->timer1 < 0 || (((Thing *)o)->targetAngle < 0x800 && ((Thing *)o)->targetAngle > -0x800)) {
            GammaHunter_StartAction(o, 1, o->act[3]);
        } else {
            o->unk92 += S16_ClampAbs(((Thing *)o)->targetAngle, ((Thing *)o)->unk9A);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
