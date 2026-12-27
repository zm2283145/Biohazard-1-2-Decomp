#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > contact_sweep_cone_f2.h */
#ifndef CONTACT_SWEEP_CONE_F2_H
#define CONTACT_SWEEP_CONE_F2_H

#include "common.h"
#include "contact_basis.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "vu0.h"
#include "game.h"
#include "job.h"
#include "actor_motion_step.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "game_not_sorted_yet_types.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "game_setup.h"
#include "room_model_turn.h"
#include "game_player_decls.h"
#include "game_rooms_collision_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "prompt_jobs_and_helpers_decls.h"
#include "enums/actor_type.h"
#include "contact_sweep_tracked_point_decls.h"
#include "contact_sweep_tracked_point_f2_names.h"
#include "effect.h"
#include "sprite2d.h"
#include "model.h"
#include "effect_parts.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "game_items_inventory_decls.h"
#include "prompt_wait_step.h"
#include "contact_sweep_types.h"

/* A cone: where it starts, which way it points, how wide and long it is, and its bone. */
typedef struct {
    f32 pos[3];         /* 0x00 */
    f32 dir[3];         /* 0x0C */
    u16 angle;          /* 0x18 */
    u16 reach;          /* 0x1A */
    u16 bone;           /* 0x1C */
} ConeShape;

/* What holds a cone. */
typedef struct {
    u8 unk0[4];
    ConeShape *seg;
} ConeShapeRef;



s32 Grid_FirstTriangleHit();
s32 Hit_SweepAngle(f32 openA, f32 openB, HitSweep *h, Vec3 *from, Vec3 *aim);

s32 Contact_SweepCone(SegHit *h, SegOwner *o, ConeShapeRef *d, s32 *k, s32 *done);

#endif
#endif

extern u8 D_004747C1[];
