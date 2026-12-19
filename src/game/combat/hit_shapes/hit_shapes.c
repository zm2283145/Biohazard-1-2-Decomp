// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > combat > hit shapes > hit_shapes.c */
/* Hit shapes: the sphere or capsule round each character, pushing overlapping characters apart, and the shadow that
   follows the shape. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "model.h"
#include "game.h"
#include "gamedecl.h"
#include "ver.h"
#include "actor_step.h"
#include "vu0.h"

/* Records the attacker and target actor identities on a hit, increments the attacker's hit serial, and mirrors the
   log to a projectile's owner when present.
   Both games. */
void Hit_RecordActorPair(void *target, void *packet) {
    HitPairActor *t = (HitPairActor *)target;
    HitPairPacket *p = (HitPairPacket *)packet;
    HitRecvLog *recv = &t->recv;
    HitPairActor *atk = p->owner->parent;
    HitPairActor *sub = NULL;
    HitSendLog *send;
    HitPairActor *tp;

    t->recv.hitGroup = p->group;
    switch (p->owner->kind) {
    case 2:
        recv->atkId = p->owner->set;
        recv->atkKind = p->owner->kind;
        break;
    default:
        recv->atkId = p->owner->id;
        recv->atkKind = p->owner->kind;
        break;
    }
    if (atk == NULL) {
        recv->atkParentId = 0xFF;
        recv->atkParentKind = 0xFF;
        atk = p->owner;
    } else {
        switch (atk->kind) {
        case 2:
            recv->atkParentId = atk->set;
            recv->atkParentKind = atk->kind;
            break;
        default:
            recv->atkParentId = atk->id;
            recv->atkParentKind = atk->kind;
            break;
        }
        sub = p->owner;
    }
    atk->send.serial++;
    send = &atk->send;
    switch (t->kind) {
    case 2:
        send->tgtId = t->set;
        send->tgtKind = t->kind;
        break;
    default:
        send->tgtId = t->id;
        send->tgtKind = t->kind;
        break;
    }
    tp = t->parent;
    if (tp == NULL) {
        send->tgtParentId = 0xFF;
        send->tgtParentKind = 0xFF;
    } else {
        /* @bug: checks tp->kind == 2, then records atk's set/id and kind instead of tp's. */
        switch (tp->kind) {
        case 2:
            send->tgtParentId = atk->set;
            send->tgtParentKind = atk->kind;
            break;
        default:
            send->tgtParentId = atk->id;
            send->tgtParentKind = atk->kind;
            break;
        }
    }
    if (sub != NULL) {
        sub->send.serial = send->serial;
        sub->send.tgtParentId = send->tgtParentId;
        sub->send.tgtParentKind = send->tgtParentKind;
        sub->send.tgtId = send->tgtId;
        sub->send.tgtKind = send->tgtKind;
    }
}
