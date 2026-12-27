// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_push_checks_and_sync_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's characters: whether they may push a thing of the room, how they use an item, and what the others are
   told. */

#include "common.h"
#include "enums/actor_type.h"
#include "enums/condition.h"
#include "char_push_checks_and_sync_f2.h"
#include "ctrl_bits.h"

const char D_00752B48[] = "BOX MASTER";

const char D_00752B60[64] = "%08x : Box00C: nboCheckObjOshi PLID %02d TYPE %02d %s \n";

const char D_00752BA0[64] = "%08x : Box00C: nbSendPlayerOther 04 PLID %02d %s\n";

const char D_00752C00[64] = "%08x : Box01C: nboCheckObjOshi PLID %02d TYPE %02d %s \n";

const char D_00752C80[64] = "%08x : Box04C: nboCheckObjOshi PLID %02d TYPE %02d %s \n";

const char D_00752CE0[64] = "%08x : Box06C: nboCheckObjOshi PLID %02d TYPE %02d %s \n";

const char D_00753370[48] = "Route Ga Okashii Rashii Desuyo!!";

/* Stands the character up again: action 1, step 0, with its standing motion.

extern union {

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x369]; PlayerByteWide v[1]; } f_D_47C27B;
} D_47BF12;
#undef D_47C27B
#define D_47C27B (D_47BF12.f_D_47C27B.v)
    u8 _non_gp[16];
    struct { u8 _pad[0x6]; PlayerByteWide v[1]; } f_D_47BD39;
} D_47BD33;
#undef D_47BD39
#define D_47BD39 (D_47BD33.f_D_47BD39.v)
   File 2 only. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    ActorF2 *a = (ActorF2 *)o;

    a->motionKind = 0;
    o->actionFlags &= ~1;
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 1;
    a->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, blend);
    activate_actor_animation_track_banks(o);
}

/* Starts a step of an action.
   File 2 only. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* While it waits to push a thing of the room: goes on once the others have answered that it may and the thing is free,
   or asks again and stands when they have not. Returns 1 when it changed its step.
   Runs as entry 174 of the table that Char_RunActionOneChecks reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckPushAnswer(DrawObjFull *o) {
    s8 result;

    if (o->unkCB0 == 0) {
        stand_again(o, 10.0f);
        return 1;
    }
    if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
        o->serverAnswer = 0;
    }
    switch (o->serverAnswer) {
    case 1:
        o->serverAnswer = 0;
        start_step(o, 1, 0xAF);
        return 1;
    case 2:
        o->serverAnswer = 0;
        result = Grid_GetPushStatus(o->unkCB0, (ActorF2 *)o);
        printf(D_00752B60, gGame.playFrames, o->kind, result, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        switch (result) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 6:
        default:
            ((u8 *)o)[0xBD1] = 0;
            stand_again(o, 10.0f);
            return 1;
        case 1:
        case 5:
            start_step(o, 1, 0xAF);
            return 1;
        }
    default:
        if (o->timer0 != 0) {
            o->timer0--;
            break;
        }
        printf(D_00752BA0, gGame.playFrames, o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 4, o->unkCB0);
        ((u8 *)o)[0xBD1] = 0;
        stand_again(o, 10.0f);
        return 1;
    }
    return 0;
}

/* While it holds a thing of the room: lets go with the button; waits for the others who hold it too, and then pushes or
   lets go by the thing's state. Returns 1 when it changed its step.
   Runs as entry 180 of the table that Char_RunActionOneChecks reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckPushTogether(DrawObjFull *o) {
    s8 result;
    u8 i;

    if (o->unkCB0 == 0) {
        stand_again(o, 10.0f);
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        start_step(o, 1, 0xB1);
        return 1;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind != i && (gPlayers[i].status & 0x20000000) && o->unkCB0 == gPlayers[i].unkCB0) {
            switch (D_47BD39[i].v) {
            case 0xB2:
                o->act[0] = 1;
                o->act[1] = *(u8 *)&D_47BD39[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (D_47C27B[i].v != 8) {
                start_step(o, 1, 0xB1);
                return 1;
            }
            return 0;
        }
    }
    result = Grid_GetPushStatus(o->unkCB0, (ActorF2 *)o);
    printf(D_00752CE0, gGame.playFrames, o->kind, result, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
    switch (result) {
    case 0:
    case 5:
        o->status |= 0x20000000;
        start_step(o, 1, 0xB2);
        return 1;
    case 1:
        start_step(o, 1, 0xB0);
        return 1;
    case 2:
    case 3:
    case 4:
    case 6:
    default:
        start_step(o, 1, 0xB1);
        return 1;
    }
}

/* Step 0x24: uses the item it holds: a motion on two layers, with an effect; it is over when the item is used up.
   Runs as entry 36 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void actor_action_one_state24_request_wait_and_motion_candidate(DrawObjFull *o) {
    u8 condition = o->condition;
    void *task;
    ItemUser *w = (ItemUser *)o;

    o->moveFlags |= 0xD;
    o->flags |= 0x100;
    if ((o->flags & 0x400) && o->kind == gGamePlayerNo[0]) {
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, w->item);
        remove_item_object_for_actor(o, 0, w->item);
        ((ActorF2 *)o)->unkC74 = 0;
        start_step(o, 1, 0x25);
        serialize_actor_state_message_candidate(o, 1);
        return;
    }
    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        o->act[2] = 0;
        break;
    case 2:
        stand_again(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->motionKind = 0x15;
        ((ActorF2 *)o)->unkD14 = 1;
        Char_SaveStart(o);
    case 2:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        o->condition = CONDITION_FINE;
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        o->condition = condition;
        Char_StartMotion(o, 0x2056, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        tick_actor_animation_tracks_candidate((ActorF2 *)o, o->motionSpeed);
        if (!(w->frame2 < 70.0f)) {
            o->act[2] = 10;
            task = create_callback_task(o, start_owned_resource_action_nine_and_request_remote_actor_voice_then_cleanup_models_candidate);
            if (task != NULL) {
                ((u8 *)task)[0x80] = 0;
            }
            create_callback_task(o, Eff_StepBonePeriodicD0);
        }
        break;
    case 10:
    case 20:
        if (o->kind == gGamePlayerNo[0] && w->asked == 2) {
            w->asked = 0;
            start_step(o, 1, 0x25);
            serialize_actor_state_message_candidate(o, 1);
        }
        tick_actor_animation_tracks_candidate((ActorF2 *)o, o->motionSpeed);
        break;
    }
}
#endif

/* Whether the others have to be told again and again where the character is: in the steps in which it moves by itself.
   Returns 1 or 0.
   Runs when func_00638EE0, serialize_actor_state_message_candidate and Player_StepBeingMoved call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_NeedsPeriodicSync(DrawObjFull *o) {
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0x31:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0x24:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            return 1;
        }
        break;
    case 2:
        switch (o->act[1]) {
        case 1:
        case 50:
            return 1;
        case 2:
            if (gWeapons[(u16)o->weaponKind].v & 8) {
                return 1;
            }
            break;
        }
        break;
    }
    return 0;
}

/* Puts a character into the room that has been loaded: at its place when nobody else plays, else on with its step or
   back to standing.
   Runs when func_00640100 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_PlaceInNewRoom(DrawObjFull *o) {
    WaitPlace *w = (WaitPlace *)o;

    if (is_session_submode_1_or_2() == 0) {
        o->room = gOptionsRoom[0];
        *(Vec3 *)o->pos = D_00476E08;
        o->visible = 1;
        if (o->type == ACTOR_TYPE_PLAYER && o->isNpc != 0) {
            w->place = func_7D70C0(o->pos, o->room, 0);
            if (w->place == -1) {
                w->place = 0;
            }
            if (func_7D6770(o, o->pos, o->room) == -1) {
                cScriptBase_sm_printf(D_00753370);
            }
        }
        stand_again(o, 0.0f);
        return;
    }
    if (is_session_offline() == 1 && o->isNpc != 0) {
        if (o->status & 0x80) {
            o->flags |= 4;
            return;
        }
        if (!(o->flags & 0x80) || (o->flags & 1)) {
            o->flags &= ~0x81;
            start_step(o, 1, 0);
            return;
        }
    }
    if (o->status & 0x140) {
        o->status |= 0x80;
    }
    if (o->room == gOptionsRoom[0]) {
        if (o->act[0] == 1 && o->act[1] == 0xD7) {
            o->flags &= ~1;
        }
        if (o->flags & 1) {
            o->flags &= ~1;
            switch (o->act[0]) {
            case 4:
                o->flags |= 4;
                break;
            case 1:
                if (o->act[1] == 0x60) {
                    o->flags |= 4;
                    break;
                }
            case 0:
            case 2:
            case 3:
            case 5:
            default:
                start_step(o, 1, 0);
                break;
            case 6:
            case 7:
                break;
            }
        } else {
            o->flags |= 4;
        }
    } else if (o->status & 0x80) {
        o->flags &= ~1;
    } else {
        o->flags &= ~0x81;
    }
}

/* What a character who holds an object does next: joins the one who pushes it already, begins to push, or lets go.
   Returns 1 when it has begun another step.
   Runs as entry 175 of the table that Char_RunActionOneChecks reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckPushWhileHolding(DrawObjFull *o) {
    s8 result;
    u8 i;

    if (o->unkCB0 == 0) {
        stand_again(o, 10.0f);
        return 1;
    }
    o->status &= ~0x20000000;
    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind != i && (gPlayers[i].status & 0x20000000) && o->unkCB0 == gPlayers[i].unkCB0) {
            result = Grid_GetPushStatus(o->unkCB0, (ActorF2 *)o);
            printf(D_00752C00, gGame.playFrames, o->kind, result, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
            switch (result) {
            default:
            case 1:
            case 2:
            case 3:
            case 6:
                start_step(o, 1, 0xB1);
                return 1;
            case 0:
            case 4:
            case 5:
                break;
            }
            switch (D_47BD39[i].v) {
            case 0xB2:
                o->act[0] = 1;
                o->act[1] = *(u8 *)&D_47BD39[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (D_47C27B[i].v != 8) {
                start_step(o, 1, 0xB1);
                return 1;
            }
            return 0;
        }
    }
    if (o->act[2] == 3) {
        result = Grid_GetPushStatus(o->unkCB0, (ActorF2 *)o);
        printf(D_00752C00, gGame.playFrames, o->kind, result, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        switch (result) {
        case 0:
        case 4:
        case 5:
            o->status |= 0x20000000;
            start_step(o, 1, 0xB2);
            return 1;
        case 1:
        default:
            start_step(o, 1, 0xB0);
            return 1;
        case 2:
        case 3:
        case 6:
            start_step(o, 1, 0xB1);
            return 1;
        }
    }
    return 0;
}

/* What a character who pushes does next: when two push, the one with the lower number leads; it lets go when the stick
   is let go, the object is stuck or the other one stops. Returns 1 when that was decided.
   Runs as entry 178 of the table that Char_RunActionOneChecks reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckPushWhilePushing(DrawObjFull *o) {
    s8 result;
    u8 i;
    DrawObjFull *p;
    RoomObjRec *r = &gRoomObjects[o->unkCB0];

    if (o->unkCB0 == 0) {
        stand_again(o, 10.0f);
        return 1;
    }
    if (o->status & 0x20000000) {
        for (i = 0; i < D_0023BE14; i++) {
            if (o->kind != i) {
                p = &gPlayers[i];
                if ((p->status & 0x20000000) && o->unkCB0 == p->unkCB0 && p->kind < o->kind) {
                    o->status &= ~0x20000000;
                }
            }
        }
    }
    switch (o->act[2]) {
    case 4:
        result = Grid_GetPushStatus(o->unkCB0, (ActorF2 *)o);
        printf(D_00752C80, gGame.playFrames, o->kind, result, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        switch (result) {
        case 0:
        case 4:
        case 5:
            if (!(o->ctrl.cur & CTRL_FORWARD)) {
                start_step(o, 1, 0xB1);
                return 1;
            }
            if (!(o->ctrl.cur & CTRL_FORWARD)) {
                start_step(o, 1, 0xB1);
            } else {
                o->act[2] = 0;
                serialize_actor_state_message_candidate(o, 1);
            }
            return 1;
        case 1:
        case 2:
        case 3:
        case 6:
        default:
            start_step(o, 1, 0xB1);
            return 1;
        }
    case 2:
        if (o->status & 0x20000000) {
            if (!(r->flags & 2)) {
                if (!(o->ctrl.cur & CTRL_FORWARD)) {
                    start_step(o, 1, 0xB1);
                    return 1;
                }
                if (Grid_PushWeightOk(r->index)) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
                return 1;
            }
            if (--o->timer0 <= 0) {
                o->act[2] = 3;
                serialize_actor_state_message_candidate(o, 1);
                return 1;
            }
            if (((ActorF2 *)o)->unkC58 > 50.0f) {
                o->act[2] = 3;
                serialize_actor_state_message_candidate(o, 1);
                return 1;
            }
            break;
        }
        p = (DrawObjFull *)func_0060F750(o);
        if (p == NULL) {
            if (!(o->ctrl.cur & CTRL_FORWARD)) {
                start_step(o, 1, 0xB1);
                return 1;
            }
            if (Grid_PushWeightOk(o->unkCB0)) {
                start_step(o, 1, 0xB1);
            }
            return 1;
        }
        if (p->motionKind != 8) {
            start_step(o, 1, 0xB1);
            return 1;
        }
        if (!(r->flags & 2)) {
            if (!(o->ctrl.cur & CTRL_FORWARD)) {
                start_step(o, 1, 0xB1);
                return 1;
            }
            return 1;
        }
        if ((r->flags & 2) && ((ActorF2 *)r->unk2C)->act[0] > 1) {
            if (!(o->ctrl.cur & CTRL_FORWARD)) {
                start_step(o, 1, 0xB1);
                return 1;
            }
            return 1;
        }
        break;
    }
    return 0;
}
