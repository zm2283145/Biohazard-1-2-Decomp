// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > push and scripted > push_together_f1.c */
/* GAME.BIN: pushing a heavy object of the room, alone or several characters together. */

#include "common.h"
#include "gamedecl.h"
#include "grabbed.h"
#include "push_together_f1.h"

u32 D_006DC380[4] = {
    0x00000010U, 0x021A021AU, 0x00000010U, 0x021B021BU,
};

/* How many others push the same object with this character.
   File 1 only. */
static inline u8 count_helpers(DrawObjFull *o) {
    u8 i;
    u8 n = 0;

    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind != i) {
            if (o->pushObject == gPlayers[i].pushObject && o->act[0] == gPlayers[i].act[0] &&
                o->act[1] == gPlayers[i].act[1]) {
                n++;
            }
        }
    }
    return n;
}

/* Status bit: leads the push. */
#define PUSH_LEADER 0x4000000

/* Moves the pushed object the way its pusher goes, by the pusher's step.
   File 1 only. */
#define MOVE_LOAD(object)                                                   \
    switch ((u16)o->rot[1]) {                                               \
    case 0:                                                                 \
        object.body->z += o->rootMove[2];                                 \
        break;                                                              \
    case 0x4000:                                                            \
        object.body->x += o->rootMove[2];                                 \
        break;                                                              \
    case 0x8000:                                                            \
        object.body->z -= o->rootMove[2];                                 \
        break;                                                              \
    case 0xC000:                                                            \
        object.body->x -= o->rootMove[2];                                 \
        break;                                                              \
    }

/* Keeps a helper as far along as the one who leads the push.
   File 1 only. */
#define KEEP_LEVEL_WITH(lead)                                               \
    switch ((u16)o->rot[1]) {                                               \
    case 0:                                                                 \
        o->pos[2] = lead->pos[2];                                           \
        break;                                                              \
    case 0x4000:                                                            \
        o->pos[0] = lead->pos[0];                                           \
        break;                                                              \
    case 0x8000:                                                            \
        o->pos[2] = lead->pos[2];                                           \
        break;                                                              \
    case 0xC000:                                                            \
        o->pos[0] = lead->pos[0];                                           \
        break;                                                              \
    }

/* Pushes an object of the room, together with whoever pushes it too: more hands push faster. The character with status
   bit PUSH_LEADER leads: it moves the object with it, 50 units a push; the others keep level with it.
   File 1 only. */
void Char_PushTogether(DrawObjFull *o) {
    u8 slot;
    u8 i;
    u8 helpers;
    DrawObjFull *p;

    o->moveFlags |= 0xD;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->status &= ~PUSH_LEADER;
        stand_again(o, 10.0f);
        return;
    }
    slot = o->pushObject;
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].body == NULL) {
        o->status &= ~PUSH_LEADER;
        stand_again(o, 0.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8;
        o->unk_D10 = 1;
        Char_ClearStart(o);
        o->act[2]++;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
    case 1:
        o->act[2]++;
        if (o->status & PUSH_LEADER) {
            accumulate_room_grid_object_primary_direction_request_candidate(o->pushObject, o->rot[1]);
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006DC380);
            activate_actor_animation_track_banks(o);
            o->moveSum[2] = o->rootMove[2];
            serialize_actor_state_message_candidate(o, 9);
            request_bank2_sound_unremapped(gRoomObjects[o->pushObject].pos, 0x1B, get_room_grid_object_type_param5(o->pushObject));
            MOVE_LOAD(gRoomObjects[o->pushObject]);
        } else {
            for (i = 0; i < D_0023BE14; i++) {
                p = &gPlayers[i];
                if (p->status & PUSH_LEADER) {
                    if (o->pushObject == p->pushObject) {
                        or_primary_animation_track_flags_82(o);
                        Char_StartMotionRef(o, *(f32 *)p->motionTracks, 10.0f, (MotRef *)D_006DC380);
                        activate_actor_animation_track_banks(o);
                        o->moveSum[2] = p->moveSum[2];
                        KEEP_LEVEL_WITH(p);
                    }
                }
            }
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 2:
        helpers = count_helpers(o);
        tick_actor_animation_tracks_candidate(o, 1.0f + helpers);
        if (o->status & PUSH_LEADER) {
            o->moveSum[2] += o->rootMove[2];
            if (o->moveSum[2] >= 50.0f) {
                o->rootMove[2] -= o->moveSum[2] - 50.0f;
                o->act[2]++;
                serialize_actor_state_message_candidate(o, 9);
                return;
            }
            MOVE_LOAD(gRoomObjects[o->pushObject]);
        } else {
            for (i = 0; i < D_0023BE14; i++) {
                p = &gPlayers[i];
                if ((p->status & PUSH_LEADER) && o->pushObject == p->pushObject) {
                    KEEP_LEVEL_WITH(p);
                    if (o->act[1] != p->act[1] || o->act[2] != p->act[2]) {
                        o->act[2]++;
                        o->rootMove[0] = 0.0f;
                        o->rootMove[1] = 0.0f;
                        o->rootMove[2] = 0.0f;
                        break;
                    }
                }
            }
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 3:
        break;
    }
}
