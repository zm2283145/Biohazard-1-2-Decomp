/* BOTH GAMES | online > game session > keeping players in step > online.c */
/* Online. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "camera.h"
#include "zone.h"
#include "vu0.h"

void func_340560(f32 *a, f32 *b, f32 *c);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

u16 Char_GetNetId(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

/* NOT USED BY FILE 2: its own is in online/game_session/keeping_players_in_step/online_f2.c. */
/* Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0 to 13,
   18 to 20), neither its 0xBA3 nor its 0xCCB is set, and it is more than 10 and less than 500 away. Keeps the way
   there, the turn and whether it is more than 200 away. */
s32 prepare_actor_61c3e0_saved_snapshot_interpolation_when_distance_admitted_candidate(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (FIELD(t, u8, VER(0xBA3, 0xBBB)) == 0) {
        if (FIELD(t, u8, VER(0xCCB, 0xCE3)) == 0) {
            if (t->hasSaved == 1) {
                switch (t->savedKind) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 18:
                case 19:
                case 20:
                    func_340560(t->toTarget, t->savedPos, t->pos);
                    d = flvecCalcLength(t->toTarget);
                    t->turnError = t->savedYaw - t->yaw;
                    if (d <= 10.0f || d >= 500.0f) {
                        return 0;
                    }
                    if (d <= 200.0f) {
                        t->farBand = 0;
                    } else {
                        t->farBand = 1;
                    }
                    r = 1;
                    break;
                }
            }
        }
    }
    return r;
}

/* Starts action 1, step 0x15 without saving where it starts. */
void enter_actor_61c3e0_primary_one_snapshot_interpolation_state_candidate(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x15);
}

/* Puts o in action 1, substate 0xA1 (step 2 when p is an NPC) and makes the request between o and p known: p is
   asked by o, and the others are told. */
void start_substate_a1_and_publish_related_actor_request_candidate(DrawObjFull *o, DrawObjFull *p) {
    switch (p->type) {
    case 0:
        o->act[0] = 1;
        o->act[1] = 0xA1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->unkC64 = 2;
        o->unkC65 = 1;
        o->unkC66 = Char_GetNetId(p);
        serialize_actor_state_message_candidate(o, 8);
        p->unkC64 = 2;
        p->unkC65 = 1;
        p->unkC68[0] = 0;
        p->unkC66 = o->kind;
        o->unkC64 = 0;
        o->unkC65 = 0;
        o->unkC66 = Char_GetNetId(p);
        break;
    case 1:
        o->act[0] = 1;
        o->act[1] = 0xA1;
        o->act[2] = 2;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->unkC64 = 2;
        o->unkC65 = 1;
        o->unkC66 = Char_GetNetId(p);
        serialize_actor_state_message_candidate(o, 8);
        p->unkC64 = 2;
        p->unkC65 = 1;
        p->unkC68[0] = 0;
        p->unkC66 = o->kind;
        o->unkC64 = 0;
        o->unkC65 = 0;
        o->unkC66 = Char_GetNetId(p);
        break;
    }
}
