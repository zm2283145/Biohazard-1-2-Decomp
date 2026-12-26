/* BOTH GAMES | include > thanatos_wander_step_decls.h */
#ifndef THANATOS_WANDER_STEP_DECLS_H
#define THANATOS_WANDER_STEP_DECLS_H

#include "common.h"
#include "game_enemies_thanatos_types.h"
#include "world_state.h"
#include "thing.h"
#include "thanatos.h"
#include "object.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_thanatos_decls.h"
#include "game_rooms_decls.h"
#include "enemy_splash.h"
#include "hit_shapes_decls.h"
#include "enums/act_thanatos.h"
#include "thanatos_f1_decls.h"

extern u8 gFrameStep;
s32 Thing_PickTarget(Thing *t, s32 range);
u32 func_006C21E0(Thing *t);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
u8 flGetHierarchySI(f32 *pos, s32 idx);
void Nav_GetNodePos(f32 *out, s32 i);
void func_006C4410(Thing *t);
s16 Enemy_TurnTowardPos(Thing *t, void *pos, s32 a, u16 view,
                                                                                 s8 frames);
#ifdef VERSION_F2
s16 Enemy_TurnTowardPosF2();
s32 Thanatos_PickRoomNode();
s32 Enemy_IsRunHere();
/* The frames for which it does not look for a target after a walk began (File 2). */
typedef struct {
    u8 pad0[0xD70];
    s16 frames;             /* 0xD70 */
} ThanatosCalm;
#endif

#endif
