/* BOTH GAMES | include > enemy_message_send_f1_decls.h */
#ifndef ENEMY_MESSAGE_SEND_F1_DECLS_H
#define ENEMY_MESSAGE_SEND_F1_DECLS_H

#include "common.h"

void func_001AF000(s32 type, void *msg, s32 a, s32 b);
extern u8 gNetMsg[][0x60]; /* the message being written */
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, s8 *next);

#endif
