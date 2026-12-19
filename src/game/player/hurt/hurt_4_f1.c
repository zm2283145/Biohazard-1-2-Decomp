/* FILE 1 ONLY | game > player > hurt > hurt_4_f1.c */
/* Falling, getting up, being shoved and dying. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"

void Char_SaveStart(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void announce_own_player_left_room(s32 id);
s32 is_locally_controlled_actor(void *o);
void request_class0_actor_sound(DrawObjFull *o, s32 a);

/* Takes a dead character out of the game: hidden, health 0, its status set and its movement stopped; a player also
   leaves the room.
   File 1 only. */
void hide_zero_health_actor_without_authority_event_zero_publication_candidate(DrawObjFull *o) {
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
        break;
    case 1:
        break;
    }
}

/* Sets up an actor whose health is gone: flags it, stops its motion, requests its room owner and plays its death
   sound.
   File 1 only. */
void enter_zero_health_terminal_actor_and_request_authority_sound_zero_variant_candidate(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xA0;
        o->status |= 0x120;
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
            gGame.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* The same as enter_zero_health_terminal_actor_and_request_authority_sound_zero_variant_candidate.
   File 1 only. */
void enter_zero_health_terminal_actor_and_request_authority_sound_zero_second_variant_candidate(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xA0;
        o->status |= 0x120;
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
            gGame.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}
