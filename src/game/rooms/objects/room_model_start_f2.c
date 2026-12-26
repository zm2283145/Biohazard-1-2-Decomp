// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > room_model_start_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 starts a room model that someone uses. */

#include "common.h"
#include "room_model_start_f2.h"
#include "enums/actor_type.h"

/* Whether a bit of a half-word is set.
   File 2 only. */
static inline s32 Flags_HasBit(u16 flags, u8 bit) {
    return flags & (1 << bit);
}

/* Starts the movement of a door's model that goes with what the character does at it.
   File 2 only. */
void RoomModel_StartDoorProgram(void *who, u8 model) {
    DoorProgramSlot *e;
    DrawObjFull *o = who;
    u8 n;
    u8 *a;

    n = Room_FindModelIndex(model);
    if (Flags_HasBit(D_0048AFB4[gOptions.room].broken, n)) {
        return;
    }
    e = &D_00470090.doors[n];
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (gGame.playerNo != o->kind && e->unk4 != 0) {
            return;
        }
    } else if (e->unk4 != 0) {
        return;
    }
    bind_model_slot_to_pose(model, &e->mtx);
    e->model = model;
    e->state = 1;
    e->unk4 = 1;
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        switch (o->doorAction) {
        case 2:
            e->anim = 0;
            break;
        case 1:
            e->anim = 1;
            break;
        case 6:
            e->anim = 2;
            break;
        case 5:
            e->anim = 3;
            break;
        case 0x1A:
            e->anim = 4;
            break;
        case 0x29:
            e->anim = 0x16;
            break;
        case 0x1D:
            e->anim = 5;
            break;
        case 0x1E:
            e->anim = 6;
            break;
        case 0x20:
            e->anim = 7;
            break;
        case 0x1F:
            e->anim = 8;
            break;
        case 0x2E:
        case 0x34:
            e->anim = 0x23;
            break;
        case 0x2F:
            e->anim = 9;
            break;
        case 0x30:
            e->anim = 0x17;
            break;
        case 0x33:
            e->anim = 0x24;
            break;
        }
        a = D_006ED840[e->anim];
        e->step = 0;
        e->unkA = a[e->step];
        e->step++;
        e->unk1 = D_006ED780[a[e->step]][0];
        if (((ActorF2 *)o)->unkBB2 != 2) {
            e->unk9 = ((ActorF2 *)o)->unkBB1 + a[e->step] * 4;
        } else {
            e->unk9 = ((ActorF2 *)o)->unkBB1 + (a[e->step] * 4 + 2);
        }
        break;
    case ACTOR_TYPE_ENEMY:
        switch (o->doorAction) {
        case 2:
            e->anim = 0xA;
            break;
        case 1:
            e->anim = 0xB;
            break;
        case 6:
            e->anim = 2;
            break;
        case 5:
            e->anim = 3;
            break;
        case 0x1A:
            e->anim = 4;
            break;
        case 0x29:
            e->anim = 0x16;
            break;
        case 0x1D:
            e->anim = 5;
            break;
        case 0x1E:
            e->anim = 6;
            break;
        case 0x20:
            e->anim = 7;
            break;
        case 0x1F:
            e->anim = 8;
            break;
        }
        a = D_006ED840[e->anim];
        e->step = 0;
        e->unkA = a[e->step];
        e->step++;
        e->unk1 = D_006ED780[a[e->step]][0];
        e->unk9 = a[e->step] << 2;
        break;
    }
}
