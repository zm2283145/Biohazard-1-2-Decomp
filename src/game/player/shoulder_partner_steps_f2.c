// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > shoulder_partner_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's characters who go with a partner at their shoulder. */

#include "common.h"
#include "enums/condition.h"
#include "shoulder_partner_steps_f2.h"
#include "enums/actor_type.h"

/* Turns the two about the place between them, faster for a player with status flag 0x800000, and puts both where they
   belong.
   Runs when func_00608D70 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_TurnWithPartner(DrawObjFull *o) {
    f32 m[4][4];
    Vec3 mid;
    Vec3 v;
    DrawObjFull *other = Char_GetLinked(o);
    u16 n = gOptions.halfRate ? 2 : 1;

    flmatInit(m);
    func_00340310(0, o->rot[1], 0, m);
    v.x = 23.85f;
    v.y = 0.0f;
    v.z = 3.83f;
    flvecApplyMat33_2(&v, m);
    ((f32 *)&mid)[0] = ((f32 *)&o->pos)[0] + ((f32 *)&v)[0];
    ((f32 *)&mid)[1] = ((f32 *)&o->pos)[1] + ((f32 *)&v)[1];
    ((f32 *)&mid)[2] = ((f32 *)&o->pos)[2] + ((f32 *)&v)[2];
    if (o->status & 0x800000) {
        switch (o->act[1]) {
        case 0x99:
            o->rot[1] -= (s16)(n * 0xCC);
            break;
        case 0x9A:
            o->rot[1] += (s16)(n * 0xCC);
            break;
        case 0x9C:
            o->rot[1] -= (s16)(n * 0x180);
            break;
        case 0x9D:
            o->rot[1] += (s16)(n * 0x180);
            break;
        case 0x9F:
            o->rot[1] -= (s16)(n * 0x120);
            break;
        case 0xA0:
            o->rot[1] += (s16)(n * 0x120);
            break;
        case 0x98:
        case 0x9B:
        case 0x9E:
            break;
        }
    } else {
        switch (o->act[1]) {
        case 0x99:
            o->rot[1] -= (s16)(n * 0xCC);
            break;
        case 0x9A:
            o->rot[1] += (s16)(n * 0xCC);
            break;
        case 0x9C:
            o->rot[1] -= (s16)(n * 0x80);
            break;
        case 0x9D:
            o->rot[1] += (s16)(n * 0x80);
            break;
        case 0x9F:
            o->rot[1] -= (s16)(n * 0x60);
            break;
        case 0xA0:
            o->rot[1] += (s16)(n * 0x60);
            break;
        case 0x98:
        case 0x9B:
        case 0x9E:
            break;
        }
    }
    other->rot[1] = o->rot[1];
    flmatInit(m);
    func_00340310(0, o->rot[1], 0, m);
    v.x = 9.36f;
    v.y = 0.0f;
    v.z = -13.94f;
    flvecApplyMat33_2(&v, m);
    ((f32 *)&other->pos)[0] = ((f32 *)&mid)[0] + ((f32 *)&v)[0];
    ((f32 *)&other->pos)[1] = ((f32 *)&mid)[1] + ((f32 *)&v)[1];
    ((f32 *)&other->pos)[2] = ((f32 *)&mid)[2] + ((f32 *)&v)[2];
    flmatInit(m);
    func_00340310(0, o->rot[1], 0, m);
    v.x = -23.85f;
    v.y = 0.0f;
    v.z = -3.83f;
    flvecApplyMat33_2(&v, m);
    ((f32 *)&o->pos)[0] = ((f32 *)&mid)[0] + ((f32 *)&v)[0];
    ((f32 *)&o->pos)[1] = ((f32 *)&mid)[1] + ((f32 *)&v)[1];
    ((f32 *)&o->pos)[2] = ((f32 *)&mid)[2] + ((f32 *)&v)[2];
}

/* Steps 0xA3 to 0xAC: is held at the shoulder by its partner, with some health back when it lay on the floor, and comes
   off when the partner lets go.
   Runs as entries 163 to 172 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepLeanOnPartner(DrawObjFull *o) {
    DrawObjFull *p = Char_GetLinked(o);

    o->moveFlags |= 0x1F;
    o->actionFlags &= ~1;
    if (p == NULL) {
        o->status &= ~0x8000000;
        stand_again(o, 0.0f);
        serialize_actor_state_message_candidate(o, 1);
        return;
    }
    switch (o->act[1]) {
    case 0xAC:
        if (p->act[1] == 0xA1 && p->act[2] != 0xFF) {
            break;
        }
    default:
        if (o->status & 8) {
            o->status &= ~8;
            o->condition = CONDITION_DANGER;
            ((ActorF2 *)o)->unkBB3 = 2;
            if (o->hp == 0) {
                gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, (s16)(random_number(1) % 10 + 10), 1);
                if (is_locally_controlled_actor(o) == 1) {
                    D_0038AE0C[0]++;
                    if (p->type == ACTOR_TYPE_PLAYER) {
                        Log_EventRecordWithValues(14, ((p->character & 0xF) << 12) | (p->npcModel & 0xFFF), 0);
                    }
                }
            }
        }
    }
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (p->act[0]) {
    case 1:
        switch (p->act[1]) {
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0xA1:
            break;
        case 0xA2:
            if (o->kind == gGame.playerNo || p->kind == gGame.playerNo || o->act[1] != 0xA3) {
                o->moveFlags &= ~1;
                stop_root(o);
                start_step(o, 1, 0xAD);
                o->act[3] = 0;
                serialize_actor_state_message_candidate(o, 1);
                return;
            }
            break;
        default:
            switch (o->act[1]) {
            case 0xAC:
                if (o->kind == gGame.playerNo || p->kind == gGame.playerNo) {
                    o->status &= ~0x8000000;
                    stand_again(o, 20.0f);
                    serialize_actor_state_message_candidate(o, 1);
                    return;
                }
                break;
            default:
                start_step(o, 1, 0xAD);
                o->act[3] = 0;
                serialize_actor_state_message_candidate(o, 1);
                return;
            }
            break;
        }
        break;
    case 2:
        if (p->act[1] == 0x25) {
            start_step(o, 1, 0xAD);
            o->act[3] = 1;
            return;
        }
    default:
        switch (o->act[1]) {
        case 0xAC:
            o->status &= ~0x8000000;
            stand_again(o, 20.0f);
            serialize_actor_state_message_candidate(o, 1);
            return;
        default:
            start_step(o, 1, 0xAD);
            o->act[3] = 0;
            serialize_actor_state_message_candidate(o, 1);
            return;
        }
    }
    o->status |= 0x8000000;
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x3B;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->noHitTimer = gOptions.halfRate ? 60 : 120;
        stop_root(o);
        if (is_locally_controlled_actor(o) == 1 && o->act[1] == 0xAC && p->type == ACTOR_TYPE_PLAYER) {
            Log_EventRecordWithValues(6, ((p->character & 0xF) << 12) | (p->npcModel & 0xFFF), 0);
        }
        break;
    case 1:
        if (p->act[0] == 1 && p->act[1] == 0xA1 && p->act[2] <= 2) {
            break;
        }
        switch (o->act[1]) {
        case 0xAC:
            if ((((ActorF2 *)o)->unk1F2 == 0xB9 || ((ActorF2 *)o)->unk1F2 == 0xBA) && (((ActorF2 *)o)->unk1F1 & 0x40)) {
                start_step(o, 1, 0xA3);
                serialize_actor_state_message_candidate(o, 1);
                break;
            }
            if (p->act[0] == 1) {
                if (p->act[1] != 0xA1) {
                    start_step(o, 1, 0xA3);
                    serialize_actor_state_message_candidate(o, 1);
                } else if (p->act[2] == 0xFF) {
                    start_step(o, 1, 0xA3);
                    serialize_actor_state_message_candidate(o, 1);
                }
            }
            break;
        }
        break;
    }
}
