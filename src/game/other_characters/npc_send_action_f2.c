/* FILE 2 ONLY | game > other characters > npc_send_action_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2 tells the others what an NPC does. */

#include "common.h"
#include "npc_send_action_f2.h"

/* Sends the others what NPC `o` does, unless its record says not to, and keeps the same in its record; what goes in
   depends on `kind`.
   Runs when Npc65_UpdateNormal, Npc67_UpdateNormal, Npc_DispatchCommandStep and 29 more call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Npc_SendActionToOthers(Npc *o, u8 kind) {
    NpcMsg msg;
    ActorRec *t;
    s32 held;

    if (o->type == ACTOR_TYPE_NPC && (is_session_submode_1_or_2() != 1 || test_registry_entity_owned_by_current_local_actor(1, o->slot))) {
        msg.unk3 = 0;
        msg.from = 0;
        msg.kind = kind;
        msg.size = 0x2C;
        t = &((ActorRec *)D_003614F0)[o->slot];
        held = 0;
        if (t->unk2[1] != 0) {
            held = 1;
        }
        switch (kind) {
        case 0:
            if (held == 0) {
                msg.size = 0x14;
                msg.b.u.k0.state = o->state;
                msg.b.u.k0.hp = o->hp;
                msg.b.b6 = o->room;
                msg.b.model = o->npcModel;
                msg.b.b7 = o->condition;
                msg.b.u.k0.w = o->phase;
                func_001AF000(9, &msg, 0, 4);
            }
            t->unk30 = o->state;
            t->room = o->room;
            t->unk16 = o->hp;
            t->unk20 = o->condition;
            t->unk28 = o->phase;
            t->unk1E = 0;
            break;
        case 1:
            if (held == 0) {
                msg.size = 0x20;
                msg.b.u.k1.state = o->state;
                msg.b.u.k1.pos[0] = o->pos[0];
                msg.b.u.k1.pos[1] = o->pos[1];
                msg.b.u.k1.pos[2] = o->pos[2];
                msg.b.u.k1.dir = o->rot[1];
                msg.b.model = o->npcModel;
                msg.b.b6 = o->unk1022;
                msg.b.b7 = o->unk1021[0];
                msg.b.u.k1.w = o->phase;
                func_001AF000(9, &msg, 0, 4);
            }
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->unk14 = o->rot[1];
            t->unk24 = o->unk1022;
            t->unk25 = o->unk1021[0];
            t->unk28 = o->phase;
            t->unk1E = 0;
            break;
        case 2:
            if (held == 0) {
                msg.size = 0x1C;
                msg.b.u.k1.state = o->state;
                msg.b.u.k1.pos[0] = o->pos[0];
                msg.b.u.k1.pos[1] = o->pos[1];
                msg.b.u.k1.pos[2] = o->pos[2];
                msg.b.b6 = o->room;
                msg.b.model = o->npcModel;
                msg.b.b7 = o->unk1156[2];
                msg.b.u.k1.w = o->phase;
                func_001AF000(9, &msg, 0, 4);
            }
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->room = o->room;
            t->unk21 = o->unk1156[2];
            t->unk28 = o->phase;
            t->unk1E = 2;
            break;
        case 3:
            if (held == 0) {
                msg.size = 0xC;
                msg.b.u.k0.state = o->state;
                msg.b.b6 = o->unk1022;
                msg.b.b7 = o->unk1021[0];
                msg.b.model = o->npcModel;
                func_001AF000(9, &msg, 0, 4);
            }
            t->unk30 = o->state;
            t->room = o->room;
            t->unk24 = o->unk1022;
            t->unk25 = o->unk1021[0];
            t->unk1E = 0;
            break;
        case 4:
            if (held == 0) {
                msg.size = 0x1C;
                msg.b.u.k1.state = o->state;
                msg.b.u.k1.pos[0] = o->pos[0];
                msg.b.u.k1.pos[1] = o->pos[1];
                msg.b.u.k1.pos[2] = o->pos[2];
                msg.b.b6 = o->room;
                msg.b.model = o->npcModel;
                msg.b.b7 = o->unk1156[2];
                func_001AF000(9, &msg, 0, 4);
            }
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->room = o->room;
            t->unk21 = o->unk1156[2];
            t->unk1E = 1;
            break;
        case 5:
            if (held == 0) {
                msg.size = 0x20;
                msg.b.u.k1.state = o->state;
                msg.b.model = o->npcModel;
                msg.b.b6 = o->unk1022;
                msg.b.b7 = o->unk1021[0];
                msg.b.u.k1.w = o->phase;
                msg.b.u.k1.pos[0] = o->pos[0];
                msg.b.u.k1.pos[1] = o->pos[1];
                msg.b.u.k1.pos[2] = o->pos[2];
                func_001AF000(9, &msg, 0, 4);
            }
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->unk24 = o->unk1022;
            t->unk25 = o->unk1021[0];
            t->unk28 = o->phase;
            t->unk1E = 0;
            break;
        case 6:
            if (held == 0) {
                msg.size = 0x24;
                msg.b.u.k6.state = o->state;
                msg.b.u.k6.pos[0] = o->pos[0];
                msg.b.u.k6.pos[1] = o->pos[1];
                msg.b.u.k6.pos[2] = o->pos[2];
                msg.b.u.k6.dir = o->rot[1];
                msg.b.u.k6.hp = o->hp;
                msg.b.b6 = o->room;
                msg.b.model = o->npcModel;
                msg.b.b7 = o->condition;
                msg.b.u.k6.w = o->phase;
                msg.b.u.k6.b = o->unk113C;
                func_001AF000(9, &msg, 0, 4);
            }
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->room = o->room;
            t->unk14 = o->rot[1];
            t->unk16 = o->hp;
            t->unk20 = o->condition;
            t->unk28 = o->phase;
            t->unk1E = 0;
            break;
        case 7:
            if (held == 0) {
                msg.size = 0x18;
                msg.b.model = o->npcModel;
                msg.b.u.k7.pos[0] = o->pos[0];
                msg.b.u.k7.pos[1] = o->pos[1];
                msg.b.u.k7.pos[2] = o->pos[2];
                msg.b.u.k7.dir = o->rot[1];
                func_001AF000(9, &msg, 0, 2);
            }
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->unk14 = o->rot[1];
            break;
        }
    }
}
