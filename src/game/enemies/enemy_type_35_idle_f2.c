// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_35_idle_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 35: waiting. */

#include "common.h"
#include "enemy_type_35_idle_f2.h"

FiveFrames D_00717EE0 = {
    { 0.0f, 5.0f, 8.0f, 12.0f, 15.0f },
};

EightMotions D_00717F00 = {
    { 101, 102, 101, 103, 101, 102, 101, 104 },
};

/* Waits with a second motion that comes and goes over the first, with a sound now and then, and grabs a target that
   comes near on its left.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy35_StepIdle(ActorF2 *o) {
    FiveFrames start = D_00717EE0;
    EightMotions ids = D_00717F00;
    FourMotions first = D_00249768;
    ActorF2 *who = o->target;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        initialize_animation_channel((DrawObjFull *)o, first.v[o->unk4], 0, 0, start.v[o->unk4]);
        initialize_animation_channel((DrawObjFull *)o, ids.v[random_number(1) & 7], 0, 1, 0.0f);
        o->unkC55 = 0;
        o->unkC5C = D_002492DC;
        o->timer1 = 60 / gFrameStep;
        o->timer0 = random_number(1) % 120 + 60;
        blend_actor_primary_and_secondary_channel_nodes_candidate((DrawObjFull *)o, 0, 1.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (--o->timer1 < 0) {
            if (Thing_PickTarget(o, 250) != 0 && o->targetAngle > 0x2000 && o->targetAngle < 0x6000 &&
                test_and_apply_related_actor_interaction_admission_candidate((Thing *)o, (DrawObjFull *)who, 0x10000, 8, 180.0f) != 0) {
                f2_func_0057A480(o, 2, 0);
            }
        }
        advance_and_evaluate_actor_animation_channel_in_bank_candidate((DrawObjFull *)o, 0, 1.0f, 0);
        if (advance_and_evaluate_actor_animation_channel_in_bank_candidate((DrawObjFull *)o, 0, 1.0f, 1)) {
            initialize_animation_channel((DrawObjFull *)o, ids.v[random_number(1) & 7], 0, 1, 0.0f);
            blend_actor_primary_and_secondary_channel_nodes_candidate((DrawObjFull *)o, 0, o->unkC5C, 1.0f - o->unkC5C);
        } else {
            if (o->unkC55 == 0) {
                o->unkC5C -= D_00239E14;
            } else {
                o->unkC5C += D_00239E14;
            }
            if (!(o->unkC5C <= 1.0f)) {
                o->unkC55 = 0;
            } else if (o->unkC5C < 0.0f) {
                o->unkC55 = 1;
            }
            if (--o->timer0 <= 0) {
                request_spatial_actor_sound_bank12(o, random_number(1) & 1, 0);
                o->timer0 = random_number(1) % 120 + 60;
            }
            blend_actor_primary_and_secondary_channel_nodes_candidate((DrawObjFull *)o, 0, o->unkC5C, 1.0f - o->unkC5C);
        }
        break;
    }
}
