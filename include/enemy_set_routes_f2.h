#ifndef ENEMY_SET_ROUTES_F2_H
#define ENEMY_SET_ROUTES_F2_H

/* File 2's enemy set route code that enemy_set_routes_f2.c and scenario_room_tasks_f2.c call or define: the route
   search, the online message that moves a set, and the two scenario operations. Adds to the route functions of
   enemy_set_routes.h. */

#include "common.h"
#include "actor_f2.h"
#include "enemy_set_routes.h"

s32 run_underbelly_enemy_set_operation(void *set, void *work, u8 x, u8 y);
s32 run_desperate_times_enemy_set_operation(void *set, void *work, u8 x, u8 y);
s32 get_enemy_type_route_value(EnemySet *set);
void EnemySet_MoveToRoomOnline(EnemySet *set, s32 room, s32 kind);
s8 search_room_route(s8 from, s8 to, s8 *tbl, s32 depth, s32 *steps);
s32 initialize_record_route_work_phase_from_flags_candidate(void *set, void *work);
s32 func_006B2460(void *set, void *work);

/* Room graph pointers and the two scenario 40 node lists in MAIN. */
extern s8 *gDefaultRoomGraph[];
extern s8 D_00249A90[];
extern s8 D_00249A98[];
extern u32 D_0071ADA0[];
extern u32 D_0071AE60[];
extern u32 D_0071AEB0[];
extern u32 D_0071AF70[];
extern s8 *D_006D8EB0[];

extern u8 gNetMsg[];
extern u8 gEnemyPool[][0xDB0];      /* the room's enemies, 0xDB0 bytes each */
extern s8 D_0070E650[];     /* the rooms the route search has passed, so that none is entered twice (128 of them) */
s32 is_session_submode_1_or_2();
u8 *encode_float_xyz(f32 *xyz, u8 *out, s32 a, u8 *b);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
void func_0057D4E0(ActorF2 *entity, NetRecord *rec);
s8 *find_route_graph_node_list_by_signed_id_candidate(s8 id, s8 *tbl);

#endif
