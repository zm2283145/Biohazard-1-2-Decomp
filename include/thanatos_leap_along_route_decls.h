/* BOTH GAMES | include > thanatos_leap_along_route_decls.h */
#ifndef THANATOS_LEAP_ALONG_ROUTE_DECLS_H
#define THANATOS_LEAP_ALONG_ROUTE_DECLS_H

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "zone.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "script.h"
#include "message.h"
#include "job.h"
#include "effect.h"
#include "actor_steps_f2.h"
#include "caterpillar_init_f1.h"
#include "collection_f2.h"
#include "game_phases_decls.h"
#include "script_range_step.h"
#include "game_scripts_decls.h"
#include "shared_decls.h"
#include "neptune_shark.h"
#include "game_items_room_items_decls.h"
#include "scripts_12_f1_decls.h"

extern Thing *D_0023C028;
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Enemy_RecoverFromHit(Thing *t);
Obj250L *Effect_SpawnWithCounter(s32 id, Mat44 *m, f32 *ofs, s32 counter);

#endif
