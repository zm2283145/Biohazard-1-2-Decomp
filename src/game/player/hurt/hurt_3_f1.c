/* FILE 1 ONLY | game > player > hurt > hurt_3_f1.c */
/* GAME.BIN: the starts of single action steps, status and zone helpers, the button-mash control of action 5 and
   functions that only pass their arguments on. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
extern u8 D_0048C007[];
void Char_SaveStart(DrawObjFull *o);
void Char_StepStruck(void *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void announce_own_player_left_room(s32 id);
s32 is_locally_controlled_actor(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 a);

/* Only passes on to Char_StepStruck.
   File 1 only. */
void secondary_three_response_alias_to_directional_ballistic_handler_candidate(void *o) {
    Char_StepStruck(o);
}

/* Only passes on to Char_StepStruck.
   File 1 only. */
void secondary_three_second_response_alias_to_directional_ballistic_handler_candidate(void *o) {
    Char_StepStruck(o);
}

/* Takes a dead character out of the game: hidden, health 0, its status set and its movement stopped. A player leaves
   the room; ours also sets D_0048C007 and makes sound 0.
   File 1 only. */
void hide_zero_health_actor_and_publish_authority_event_zero_for_action_four_variant_candidate(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->motionKind = 0xA0;
        o->status |= 0x1120;
        o->unkD10[0] = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_0048C007[0] = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* The same again.
   File 1 only. */
void hide_zero_health_actor_and_publish_authority_event_zero_second_entry_candidate(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->motionKind = 0xA0;
        o->status |= 0x1120;
        o->unkD10[0] = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_0048C007[0] = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* The same again.
   File 1 only. */
void hide_zero_health_actor_and_publish_authority_event_zero_third_entry_candidate(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->motionKind = 0xA0;
        o->status |= 0x1120;
        o->unkD10[0] = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_0048C007[0] = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}
