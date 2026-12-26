#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > item_step_weapon_parts_f2.h */
#ifndef ITEM_STEP_WEAPON_PARTS_F2_H
#define ITEM_STEP_WEAPON_PARTS_F2_H

#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "thing.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "collection_f2.h"
#include "caterpillar_init_f1.h"
#include "game_items_types.h"
#include "effect_parts.h"
#include "game_items_room_items_decls.h"
#include "game_items_decls.h"



f32 interpolate_key_pairs_and_mark_end(KeyPair *k, s32 t, s32 n, s32 *end);

void Item_StepWeaponParts(ItemObj *o);

#endif
#endif
