#if defined(UPSTREAM_F2_PORT_2)
/* FILE 2 ONLY | include > enemy_set_routes_f2.h */
#ifndef ENEMY_SET_ROUTES_F2_H
#define ENEMY_SET_ROUTES_F2_H

/* File 2's enemy set route code that enemy_set_routes_f2.c and scenario_room_tasks_f2.c call or define: the route
   search, the online message that moves a set, and the two scenario operations. Adds to the route functions of
   enemy_set_routes.h. */

#include "common.h"
#include "switch_message.h"
#include "options.h"
#include "actor_f2.h"
#include "enemy_set_routes.h"

s32 run_underbelly_enemy_set_operation(void *set, void *work, u8 x, u8 y);
s32 run_desperate_times_enemy_set_operation(void *set, void *work, u8 x, u8 y);
s32 get_enemy_type_route_value(EnemySet *set);
void EnemySet_MoveToRoomOnline(EnemySet *set, s32 room, s32 kind);
s8 search_room_route(s8 from, s8 to, s8 *tbl, s32 depth, s32 *steps);
s32 EnemySet_InitRouteWorkPhase();
s32 EnemySet_RunRouteSteps(void *set, void *work);
/* The route's next rooms both ways: from `from` toward `to` into *fwd and back into *back; < 0 when there is none. */
s8 Room_FindRouteStep(s8 from, s8 to, s8 *a, s8 *b);
void Door_DamageAndTellOthers(u8 node, u8 edge, s32 value);

/* Room graph pointers and the two scenario 40 node lists in MAIN. */
extern s8 *gDefaultRoomGraph[];
extern s8 D_00249850[];
extern s8 D_00249858[];
extern s8 D_00249860[];
extern s8 D_00249868[];
extern s8 D_00249870[];
extern s8 D_00249878[];
extern s8 D_00249880[];
extern s8 D_00249888[];
extern s8 D_00249890[];
extern s8 D_00249898[];
extern s8 D_002498A0[];
extern s8 D_002498A8[];
extern s8 D_002498B0[];
extern s8 D_002498B8[];
extern s8 D_002498C0[];
extern s8 D_002498C8[];
extern s8 D_002498D0[];
extern s8 D_002498D4[];
extern s8 D_002498D8[];
extern s8 D_002498E0[];
extern s8 D_002498E8[];
extern s8 D_002498F0[];
extern s8 D_002498F8[];
extern s8 D_00249900[];
extern s8 D_00249908[];
extern s8 D_00249910[];
extern s8 D_00249918[];
extern s8 D_00249920[];
extern s8 D_00249928[];
extern s8 D_00249930[];
extern s8 D_00249938[];
extern s8 D_00249940[];
extern s8 D_00249948[];
extern s8 D_00249950[];
extern s8 D_00249958[];
extern s8 D_00249960[];
extern s8 D_00249968[];
extern s8 D_00249970[];
extern s8 D_00249978[];
extern s8 D_00249980[];
extern s8 D_00249988[];
extern s8 D_00249990[];
extern s8 D_00249998[];
extern s8 D_002499A0[];
extern s8 D_002499A8[];
extern s8 D_002499B0[];
extern s8 D_002499B8[];
extern s8 D_002499C0[];
extern s8 D_002499C8[];
extern s8 D_002499D0[];
extern s8 D_002499D8[];
extern s8 D_002499E0[];
extern s8 D_002499E8[];
extern s8 D_002499F0[];
extern s8 D_002499F8[];
extern s8 D_00249A00[];
extern s8 D_00249A08[];
extern s8 D_00249A10[];
extern s8 D_00249A18[];
extern s8 D_00249A20[];
extern s8 D_00249A28[];
extern s8 D_00249A30[];
extern s8 D_00249A38[];
extern s8 D_00249A40[];
extern s8 D_00249A48[];
extern s8 D_00249A50[];
extern s8 D_00249A58[];
extern s8 D_00249A60[];
extern s8 D_00249A68[];
extern s8 D_00249A70[];
extern s8 D_00249A78[];
extern s8 D_00249A80[];
extern s8 D_00249A88[];
extern s8 D_00249A90[];
extern s8 D_00249A98[];
extern s8 *D_006D8EB0[];

extern u8 gNetMsg[];
extern u8 gEnemyPool[][0xDB0];      /* the room's enemies, 0xDB0 bytes each */
extern s8 D_0070E650[];     /* the rooms the route search has passed, so that none is entered twice (128 of them) */
s32 is_session_submode_1_or_2();
u8 *encode_float_xyz();
void Session_SendMessage(s32 kind, void *buf, s32 a, s32 size);
void EnemySet_ApplyToEnemy();
s8 *Route_FindNodeList(s8 id, s8 *tbl);

void Door_TakeDamage(u8 room, u8 slot, s32 amount);
void Door_DamageAndTellOthers(u8 room, u8 slot, s32 amount);

extern u8 gEnemySetTimer[];
s8 EnemySet_Respawns(EnemySet *e);
s8 EnemySet_DeadRespawnsNoTimer(EnemySet *e);
void EnemySet_PlaceOnRoute(EnemySet *e, EnemySetRouteWork *t);
void EnemySet_MoveAndTell(EnemySet *rec, f32 *pos);
void EnemySet_StartRouteWork(EnemySet *e, EnemySetRouteWork *t, s32 a, s32 b, s8 *v, s32 c);
s32 func_006B2B60(EnemySet *rec, EnemySetRouteWork *place, s8 to);

#endif
#elif defined(UPSTREAM_F2_PORT)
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
extern s8 D_00249850[];
extern s8 D_00249858[];
extern s8 D_00249860[];
extern s8 D_00249868[];
extern s8 D_00249870[];
extern s8 D_00249878[];
extern s8 D_00249880[];
extern s8 D_00249888[];
extern s8 D_00249890[];
extern s8 D_00249898[];
extern s8 D_002498A0[];
extern s8 D_002498A8[];
extern s8 D_002498B0[];
extern s8 D_002498B8[];
extern s8 D_002498C0[];
extern s8 D_002498C8[];
extern s8 D_002498D0[];
extern s8 D_002498D4[];
extern s8 D_002498D8[];
extern s8 D_002498E0[];
extern s8 D_002498E8[];
extern s8 D_002498F0[];
extern s8 D_002498F8[];
extern s8 D_00249900[];
extern s8 D_00249908[];
extern s8 D_00249910[];
extern s8 D_00249918[];
extern s8 D_00249920[];
extern s8 D_00249928[];
extern s8 D_00249930[];
extern s8 D_00249938[];
extern s8 D_00249940[];
extern s8 D_00249948[];
extern s8 D_00249950[];
extern s8 D_00249958[];
extern s8 D_00249960[];
extern s8 D_00249968[];
extern s8 D_00249970[];
extern s8 D_00249978[];
extern s8 D_00249980[];
extern s8 D_00249988[];
extern s8 D_00249990[];
extern s8 D_00249998[];
extern s8 D_002499A0[];
extern s8 D_002499A8[];
extern s8 D_002499B0[];
extern s8 D_002499B8[];
extern s8 D_002499C0[];
extern s8 D_002499C8[];
extern s8 D_002499D0[];
extern s8 D_002499D8[];
extern s8 D_002499E0[];
extern s8 D_002499E8[];
extern s8 D_002499F0[];
extern s8 D_002499F8[];
extern s8 D_00249A00[];
extern s8 D_00249A08[];
extern s8 D_00249A10[];
extern s8 D_00249A18[];
extern s8 D_00249A20[];
extern s8 D_00249A28[];
extern s8 D_00249A30[];
extern s8 D_00249A38[];
extern s8 D_00249A40[];
extern s8 D_00249A48[];
extern s8 D_00249A50[];
extern s8 D_00249A58[];
extern s8 D_00249A60[];
extern s8 D_00249A68[];
extern s8 D_00249A70[];
extern s8 D_00249A78[];
extern s8 D_00249A80[];
extern s8 D_00249A88[];
extern s8 D_00249A90[];
extern s8 D_00249A98[];
extern s8 *D_006D8EB0[];

extern u8 gNetMsg[];
extern u8 gEnemyPool[][0xDB0];      /* the room's enemies, 0xDB0 bytes each */
extern s8 D_0070E650[];     /* the rooms the route search has passed, so that none is entered twice (128 of them) */
s32 is_session_submode_1_or_2();
u8 *encode_float_xyz(f32 *xyz, u8 *out, s32 a, u8 *b);
#ifdef UPSTREAM_F2_PORT
void func_001AF000(s32 kind, void *buf, s32 a, s32 size);
#else
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
#endif
void func_0057D4E0(ActorF2 *entity, NetRecord *rec);
s8 *find_route_graph_node_list_by_signed_id_candidate(s8 id, s8 *tbl);

#endif

#else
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
extern s8 D_00249850[];
extern s8 D_00249858[];
extern s8 D_00249860[];
extern s8 D_00249868[];
extern s8 D_00249870[];
extern s8 D_00249878[];
extern s8 D_00249880[];
extern s8 D_00249888[];
extern s8 D_00249890[];
extern s8 D_00249898[];
extern s8 D_002498A0[];
extern s8 D_002498A8[];
extern s8 D_002498B0[];
extern s8 D_002498B8[];
extern s8 D_002498C0[];
extern s8 D_002498C8[];
extern s8 D_002498D0[];
extern s8 D_002498D4[];
extern s8 D_002498D8[];
extern s8 D_002498E0[];
extern s8 D_002498E8[];
extern s8 D_002498F0[];
extern s8 D_002498F8[];
extern s8 D_00249900[];
extern s8 D_00249908[];
extern s8 D_00249910[];
extern s8 D_00249918[];
extern s8 D_00249920[];
extern s8 D_00249928[];
extern s8 D_00249930[];
extern s8 D_00249938[];
extern s8 D_00249940[];
extern s8 D_00249948[];
extern s8 D_00249950[];
extern s8 D_00249958[];
extern s8 D_00249960[];
extern s8 D_00249968[];
extern s8 D_00249970[];
extern s8 D_00249978[];
extern s8 D_00249980[];
extern s8 D_00249988[];
extern s8 D_00249990[];
extern s8 D_00249998[];
extern s8 D_002499A0[];
extern s8 D_002499A8[];
extern s8 D_002499B0[];
extern s8 D_002499B8[];
extern s8 D_002499C0[];
extern s8 D_002499C8[];
extern s8 D_002499D0[];
extern s8 D_002499D8[];
extern s8 D_002499E0[];
extern s8 D_002499E8[];
extern s8 D_002499F0[];
extern s8 D_002499F8[];
extern s8 D_00249A00[];
extern s8 D_00249A08[];
extern s8 D_00249A10[];
extern s8 D_00249A18[];
extern s8 D_00249A20[];
extern s8 D_00249A28[];
extern s8 D_00249A30[];
extern s8 D_00249A38[];
extern s8 D_00249A40[];
extern s8 D_00249A48[];
extern s8 D_00249A50[];
extern s8 D_00249A58[];
extern s8 D_00249A60[];
extern s8 D_00249A68[];
extern s8 D_00249A70[];
extern s8 D_00249A78[];
extern s8 D_00249A80[];
extern s8 D_00249A88[];
extern s8 D_00249A90[];
extern s8 D_00249A98[];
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

#endif
