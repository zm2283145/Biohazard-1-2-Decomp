/* FILE 1 ONLY | game > player > commands > commands_f1.c */
/* GAME.BIN: per-enemy-type update wrappers: refresh the previous position while in one particular state, run the
   shared step (build_up_alignment_quaternion_for_one_or_two_modes_candidate), then the type's own update. */

#include "actor.h"

#include "object.h"

extern DrawObjFull gPlayers[];
extern u16 gOptionsRoom[];

f32 Char_GetDistance(Npc *n, f32 *pos);
void func_00347240(f32 a, f32 *pos, u16 b);
void resolve_interaction_pose_through_two_id_banks_candidate(u8 a, Npc *n, f32 *pos, s32 *out, s32 b);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 a, u8 *b, u8 *c, u8 *d);
void publish_actor_transition_pair_payload_candidate(u8 id, s32 b, s32 c);
void queue_actor_control_publication_mode_candidate(Npc *n, u8 kind);
void Npc_SetState(Npc *n, s8 s);

/* Sets the way an NPC moves (unless a status bit forbids it) and shows it. */
#define SET_WAY(n, w)                                                                                                  \
    if (!((n)->status & 0x80000)) {                                                                                    \
        if ((n)->way != (w)) {                                                                                      \
            (n)->act[0] = 0;                                                                                           \
            (n)->act[1] = 0;                                                                                           \
            (n)->act[2] = 0;                                                                                           \
            (n)->act[3] = 0;                                                                                           \
            (n)->wayStep[0] = 0; \
        }                                                                                                              \
        (n)->way = (w);                                                                                             \
        (n)->visible = 1;                                                                                              \
    }

/* Walks an NPC to the endpoint of its route and on through the room transfer.
   File 1 only. */
void tick_actor_route_endpoint_and_room_transfer_sequence_candidate(Npc *n);
#ifdef NON_MATCHING   /* 8 extra words: instructions copied into branch delay slots are also left on the fall-through */
void tick_actor_route_endpoint_and_room_transfer_sequence_candidate(Npc *n) {
    u8 sp3F;
    u8 sp3E;
    u8 sp3D;
    s32 sp38;
    DrawObjFull *p;
    f32 d;

    n->status |= 0x1000000;
    n->moveFlags |= 5;
    n->unk31[1] = 0xFF;
    switch (n->scriptStep[0]) {
    case 0:
        *(Vec3 *)n->walkGoal = *(Vec3 *)n->pos;
        resolve_interaction_pose_through_two_id_banks_candidate(n->unk1154, n, n->walkGoal, &sp38, 0);
        n->walkHeading = sp38;
        n->scriptStep[0]++;
        if (n->unk1154 >= 0x10) {
            p = &gPlayers[n->unk1020 - 1];
            *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
        }
    case 1:
        if (n->status & 0x80000) {
            n->unk1020 = 0;
            queue_actor_control_publication_mode_candidate(n, 1);
            Npc_SetState(n, 2);
            return;
        }
        n->status &= ~0x80000;
        if (n->unk1154 < 0x10) {
            d = Char_GetDistance(n, n->walkGoal);
            p = &gPlayers[n->unk1020 - 1];
            if (!(20.0f <= d && n->room == p->room)) {
                if (n->way != 1) {
                    SET_WAY(n, 1)
                    queue_actor_control_publication_mode_candidate(n, 1);
                }
                func_00347240(160.0f, n->walkGoal, n->walkHeading);
                n->scriptStep[0]++;
                return;
            }
            SET_WAY(n, 1)
        } else {
            p = &gPlayers[n->unk1020 - 1];
            d = Char_GetDistance(n, n->walkGoal);
            if (!(20.0f <= d && n->room == p->room)) {
                n->scriptStep[0]++;
                if (n->way != 0) {
                    SET_WAY(n, 0)
                    queue_actor_control_publication_mode_candidate(n, 1);
                }
                return;
            }
            SET_WAY(n, 1)
        }
        break;
    case 2:
        d = Char_GetDistance(n, n->walkGoal);
        p = &gPlayers[n->unk1020 - 1];
        if (!(30.0f <= d && n->room == p->room)) {
            sp3F = 0;
            if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(n->unk1154, &sp3F, &sp3E, &sp3D) == 1) {
                if (sp3F != 0) {
                    n->scriptStep[0] = 2;
                    n->unk1154 = sp3D;
                    n->room = sp3E;
                    publish_actor_transition_pair_payload_candidate(n->slot, sp3E, 4);
                    queue_actor_control_publication_mode_candidate(n, 2);
                } else {
                    queue_actor_control_publication_mode_candidate(n, 1);
                    Npc_SetState(n, 2);
                }
                n->status &= ~0x1000000;
                n->status &= ~0x80000;
            }
        }
        break;
    case 3:
        if (!(n->room == gOptionsRoom[0])) {
            n->visible = 0;
        } else {
            n->visible = 1;
        }
        break;
    }
}
#endif
