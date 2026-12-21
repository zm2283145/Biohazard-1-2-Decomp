/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_8_f1.c */
/* GAME.BIN (File 1): guarded drafts of large functions that behave like the original but are not byte-matched. Each sits
   under NON_MATCHING with one line on what differs; the original assembly still builds. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"
#include "gamedecl.h"

s32 count_other_visual_state8_actors_sharing_room_object_id_candidate(DrawObjFull *o);
s8 get_room_grid_object_type_signed_parameter4_candidate(u8 type, s32 a);
s8 get_room_grid_object_type_primary_request_threshold_candidate(u8 type);
s32 classify_actor_room_grid_object_direction_interaction_candidate(s32 id, DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);

/* match: macros, not functions: the original writes both endings out at each use */
/* Lets go of the room object the actor pushes: back to the first action with the stop motion. */
#define RELEASE_ROOM_OBJECT(o)                    \
    do {                                          \
        o->motionKind = 0;                            \
        o->unk548 &= ~1;                          \
        o->act[0] = 1;                            \
        o->act[1] = 0;                            \
        o->act[2] = 1;                            \
        o->act[3] = 0;                            \
        Char_SaveStart(o);                        \
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); \
        activate_actor_animation_track_banks(o);  \
    } while (0)

/* Keeps hold of the room object: waits in action 1, step 0xAF. */
#define HOLD_ROOM_OBJECT(o) \
    do {                    \
        o->act[0] = 1;      \
        o->act[1] = 0xAF;   \
        o->act[2] = 0;      \
        o->act[3] = 0;      \
        Char_SaveStart(o);  \
    } while (0)

/* Decides, from the server's answer (online) or the number of other actors sharing the room object, whether the actor
   keeps pushing it or lets go. Returns 1 when the actor changed action, else 0.
   File 1 only. */
s32 route_room_object_request_count_and_direction_states_candidate(DrawObjFull *o) {
    s32 limit;

    if (o->unkCB0 == 0) {
        RELEASE_ROOM_OBJECT(o);
        return 1;
    }
    if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
        o->serverAnswer = 0;
    }
    switch (o->serverAnswer) {
    case 1:
        o->serverAnswer = 0;
        limit = get_room_grid_object_type_signed_parameter4_candidate(o->unkCB0, 1);
        if (limit < (u8)count_other_visual_state8_actors_sharing_room_object_id_candidate(o) + 1) {
            FIELD(o, s8, CHR(0xBBD)) = 0;
            RELEASE_ROOM_OBJECT(o);
            return 1;
        }
        limit = get_room_grid_object_type_primary_request_threshold_candidate(o->unkCB0);
        if ((u8)count_other_visual_state8_actors_sharing_room_object_id_candidate(o) + 1 < limit) {
            FIELD(o, s8, CHR(0xBBD)) = 0;
            RELEASE_ROOM_OBJECT(o);
            return 1;
        }
        HOLD_ROOM_OBJECT(o);
        return 1;
    case 2:
        o->serverAnswer = 0;
        switch ((s8)classify_actor_room_grid_object_direction_interaction_candidate(o->unkCB0, o)) {
        case 0:
            FIELD(o, s8, CHR(0xBBD)) = 0;
            RELEASE_ROOM_OBJECT(o);
            return 1;
        case 1:
            HOLD_ROOM_OBJECT(o);
            return 1;
        case 2:
            FIELD(o, s8, CHR(0xBBD)) = 0;
            RELEASE_ROOM_OBJECT(o);
            return 1;
        case 3:
            FIELD(o, s8, CHR(0xBBD)) = 0;
            RELEASE_ROOM_OBJECT(o);
            return 1;
        case 4:
            FIELD(o, s8, CHR(0xBBD)) = 0;
            RELEASE_ROOM_OBJECT(o);
            return 1;
        }
        break;
    default:
        if (o->timer0 != 0) {
            o->timer0--;
            break;
        }
        FIELD(o, s8, CHR(0xBBD)) = 0;
        RELEASE_ROOM_OBJECT(o);
        return 1;
    }
    return 0;
}
