/* FILE 2 ONLY | game > game flow > game_flow_f2.c */
/* Game flow. */

#include "common.h"
#include "actor_f2.h"
#include "actorm.h"
#include "effect.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "talkcond.h"
#include "thing.h"
#include "job.h"
#include "vu0.h"

void Char_SaveStart(ActorF2 *a);
void serialize_actor_state_message_candidate(ActorF2 *a, s32 kind);

void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);

/* The action, position and heading the actor saved, as thing.h names them for File 1 (0x18 lower there). */
typedef struct {
    u8 pad0[0xCBC];
    Vec3 unkCA4;        /* 0xCBC: the position to restore */
    Vec3 unkCB0;        /* 0xCC8: the way to it */
    u8 padCD4[2];
    s16 unkCBE;         /* 0xCD6: the heading to restore */
    s16 unkCC0;         /* 0xCD8: the turn to it */
    u8 unkCC2[4];       /* 0xCDA: the saved action, its step and sub-steps */
    u8 padCDE[4];
    u8 unkCCA;          /* 0xCE2: which of two ranges it is in */
} SavedPlace;

/* An NPC's retry sequence work, at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);

void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void func_00600A70(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);

/* Puts the actor in action 1, step 0xCE, saves its start position and sends its state to the other players. */
void func_00558140(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xCE;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Puts the actor in action 1, step 0xC2, saves its start position and sends its state to the other players. */
void func_0055B810(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xC2;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Puts the actor in action 1, step 0xC3, saves its start position and sends its state to the other players. */
void func_0055B860(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xC3;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* When the actor's saved action is 1 and its step one of the first seven, works out the way and the turn back to the
   saved position and which of two ranges it is in; returns 1 when it is between 10 and 500 units away. */
s32 func_00583A20(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            func_00340560(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    v->unkCCA = 0;
                } else {
                    v->unkCCA = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* When the actor's saved action is 1 and its step one of the first seven, works out the way and the turn back to the
   saved position and which of two ranges it is in; returns 1 when it is between 10 and 500 units away. */
s32 func_0058DCB0(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            func_00340560(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    v->unkCCA = 0;
                } else {
                    v->unkCCA = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* When the actor's saved action is 1 and its step one of those listed, works out the way and the turn back to the
   saved position; returns 1 when it is between 10 and 500 units away. */
s32 func_005DA9C0(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case 11:
        case 12:
        case 13:
        case 14:
        case 17:
            func_00340560(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                v->unkCCA = 0;
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* When the actor's saved action is 1 and its step one of the first eight, works out the way and the turn back to the
   saved position and which of two ranges it is in; returns 1 when it is between 10 and 500 units away. */
s32 func_005DFC50(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            func_00340560(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    v->unkCCA = 0;
                } else {
                    v->unkCCA = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* When the actor's saved action is 1 and its step one of the first eight, works out the way and the turn back to the
   saved position and which of two ranges it is in; returns 1 when it is between 10 and 500 units away. */
s32 func_005E4A60(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            func_00340560(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    v->unkCCA = 0;
                } else {
                    v->unkCCA = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* Puts the actor in action 1, step 0x1D, saves its start position and sends its state to the other players. */
void func_00601460(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x1D;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Puts the actor in action 1, step 0x1A, saves its start position and sends its state to the other players. */
void func_006014B0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x1A;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Puts the actor in action 1, step 0x6B, saves its start position and sends its state to the other players. */
void func_00601730(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x6B;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Puts the actor in action 1, step 0x61, saves its start position and sends its state to the other players. */
void func_00601860(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x61;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Puts the actor in action 1, step 0x39, saves its start position and sends its state to the other players. */
void func_00601940(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x39;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Puts the actor in action 1, step 0x7F, saves its start position and sends its state to the other players. */
void func_00601990(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x7F;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Puts the actor in action 1, step 0x41, saves its start position and sends its state to the other players. */
void func_00601C10(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x41;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Puts the actor in action 1, step 0xB6, saves its start position and sends its state to the other players. */
void func_00601CC0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xB6;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 1);
}

/* Shows the actor, sets its state to 2 and steps its retry sequence. */
void func_006B4540(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* State 5 of an NPC: steps its return to the saved place. */
void func_006B4560(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* State 6 of an NPC: steps its walk to the end of its route and into the next room. */
void func_006B4570(Npc *n) {
    func_00600A70(n);
}

/* State 3 of an NPC (dying): looks for a change of its command. */
void func_006B4580(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Steps the actor's retry sequence. */
void func_006B4590(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* Empty function. */
void func_006B45A0(void) {
}

/* Shows the actor, sets its state to 2 and steps its retry sequence. */
void func_006CA670(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* State 5 of an NPC: steps its return to the saved place. */
void func_006CA690(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* State 6 of an NPC: steps its walk to the end of its route and into the next room. */
void func_006CA6A0(Npc *n) {
    func_00600A70(n);
}

/* State 3 of an NPC (dying): looks for a change of its command. */
void func_006CA6B0(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Steps the actor's retry sequence. */
void func_006CA6C0(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* Empty function. */
void func_006CA6D0(void) {
}
