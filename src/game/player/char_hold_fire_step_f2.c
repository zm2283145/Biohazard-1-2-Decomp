// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_hold_fire_step_f2.c */
#define UPSTREAM_F2_PORT 1
/* A File 2 character that keeps firing. */

#include "common.h"
#include "enums/actor_type.h"
#include "char_hold_fire_step_f2.h"

/* While a weapon of hold style 9 is fired: stops when it is empty or the button is let go, and sets an event flag when
   enemies of two types were close for long enough. Returns 1 when another action was started.
   Runs when Char_CheckAimStep calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_StepHoldFire(ActorF2 *o) {
    u32 i;
    Thing *e;
    ItemHolder *c = (ItemHolder *)o;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 0x15:
        if (D_006E5945[((ActorAltF2 *)o)->unkCB8 * 0x44] == 9) {
            if (gRoomItemCount[c->held][0] <= 0) {
                o->act[2] = 0x16;
                serialize_actor_state_message_candidate(o, 1);
            } else if (!(o->motionTracks < 24.0f) && !(o->unkF90 & 0x20)) {
                o->act[2] = 0x16;
                serialize_actor_state_message_candidate(o, 1);
            } else if (is_locally_controlled_actor(o) == 1 && gRoomItemId[c->held][0] == 0x6C &&
                       !(gEventFlags[18] & 0x200000) && !(((SecondMotion *)o)->at < ((SecondMotion *)o)->end)) {
                for (i = 0; i < 50; i++) {
                    e = &gEnemyPool[i];
                    if (e->active != 0 && e->visible != 0) {
                        switch (e->kind) {
                        case 0x29:
                            if (e->act[0] == 7 || e->act[0] == 8 ||
                                (gOptionsScenario[0] == 0x17 && gOptionsRoom[0] == 11)) {
                                break;
                            }
                        case 0x2C:
                            if (gPlayerRelations[o->kind][e->index].dist < 200.0f) {
                                if (o->timer0 != 0) {
                                    o->timer0--;
                                    if (o->timer1 != 0) {
                                        o->timer1--;
                                    }
                                    if (o->timer1 == 0) {
                                        request_actor_sound_or_class1_remap(o, 1);
                                        o->timer1 = 1;
                                    }
                                }
                                if (o->timer0 == 0) {
                                    EvFlag_PutAsOurs(85, 1);
                                }
                                return 0;
                            }
                            break;
                        }
                    }
                }
                o->timer0 = gOptions.halfRate ? 60 : 120;
            }
        }
        break;
    }
    if (o->unkCEA & 0x80) {
        if (!(o->unkF90 & 0x440)) {
            return 0;
        }
        if (Char_StepReadyWeapon(o) != 0) {
            return 1;
        }
    }
    return 0;
}
