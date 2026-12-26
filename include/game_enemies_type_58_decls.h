/* BOTH GAMES | include > game_enemies_type_58_decls.h */
#ifndef GAME_ENEMIES_TYPE_58_DECLS_H
#define GAME_ENEMIES_TYPE_58_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 D_006E0751[];

extern u8 gRoomModelFlags[];
extern void (*gEnemy58Actions[])(Thing *);   /* its actions */
extern void (*gEnemy58IntactSteps[])(Thing *);   /* whole, by variant */
extern void (*gEnemy58HitAnswers[])(Thing *);   /* hit, by variant */
extern void (*gEnemy58DestroySteps[])(Thing *t);
extern void (*gEnemy58DestroyedSteps[])(Thing *t);
extern Vec3 gEnemy58BurstOffset;
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos);
extern void (*gEnemy58VariantInits[])(Thing *t);
extern void *gEnemy58HitShapes[];
extern void *gEnemy58Shadows[2];
extern Vec3 gEnemy58BurstOffsetV1;
extern Vec3 gEnemy58BurstOffsetV2;

#endif
