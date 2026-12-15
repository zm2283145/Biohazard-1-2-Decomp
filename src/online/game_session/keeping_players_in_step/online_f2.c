/* FILE 2 ONLY | online > game session > keeping players in step > online_f2.c */
/* Online. */

#include "common.h"
#include "actor_f2.h"
#include "thing.h"
#include "object.h"
#include "zonerec.h"
#include "vu0.h"

void func_00340560(f32 *out, f32 *a, f32 *b);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 random_number(s32 n);

extern u8 D_00491291[];
extern s32 D_0048BEE8[];

/* Prepares the way back to the saved position (interpolate_received_actor_transform...): returns 1, with the distance
   and turn to go and unkCE2 set beyond 200 units, when the saved action is 1, substate 0 to 10, and the place is over
   10 and under 500 units away. */
s32 prepare_actor_61c3e0_saved_snapshot_interpolation_when_distance_admitted_candidate(ActorF2 *o) {
    f32 d;
    s32 r = 0;

    if (FIELD(o, u8, 0xBBB) == 0) {
        if (FIELD(o, u8, 0xCE3) == 0) {
            if (o->unkCDA[0] == 1) {
                switch (o->unkCDA[1]) {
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
                    func_00340560(o->unkCC8, o->unkCBC, o->pos);
                    d = flvecCalcLength(o->unkCC8);
                    o->unkCD8 = o->unkCD6 - o->rot[1];
                    if (d <= 10.0f || d >= 500.0f) {
                        return 0;
                    }
                    if (d <= 200.0f) {
                        o->unkCE2 = 0;
                    } else {
                        o->unkCE2 = 1;
                    }
                    r = 1;
                    break;
                }
            }
        }
    }
    return r;
}

/* Puts the actor in action 1, substate 0xB9, saves its start state, picks a random variant and publishes the
   change. */
void func_00601C60(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xB9;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t);
    t->act[3] = (u16)random_number(1);
    serialize_actor_state_message_candidate((DrawObjFull *)t, 1);
}

/* Counts one off the session counter for the current index. */
s32 func_006709C0(void) {
    D_0048BEE8[D_00491291[0]] -= 1;
    return 0;
}
