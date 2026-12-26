#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_enemies_giant_bee_decls.h */
#ifndef GAME_ENEMIES_GIANT_BEE_DECLS_H
#define GAME_ENEMIES_GIANT_BEE_DECLS_H

#include "common.h"
#include "thing.h"

extern s16 gGiantBeeBobFrames[4];
extern f32 gGiantBeeBobSpeeds[2];
extern Vec3 gGiantBeeForwardStep;
extern Vec3 gGiantBeeDartMove;
extern f32 D_2492F8;

extern f32 gGiantBeeHoverPoint[]; /* the point the bees with unk4 at 1 stay near */
void GiantBee_StartApproach(Thing *t);
extern void (*gGiantBeeAttackSteps[2])(Thing *t);
extern void (*gGiantBeeRespawnedSteps[2])(Thing *t);
extern void (*D_006FC180[])(Thing *);
extern void (*jtbl_006FC1B0[])(Thing *);
extern void (*gGiantBeeIdleChoosers[2])(Thing *);
extern Vec3 D_006FC280;
extern Vec3 D_006FC290;
extern void (*gGiantBeeAttackChoosers[2])(Thing *t); /* by unk4: how it picks an action toward its target */
void GiantBee_ReadStepOnly(Thing *t);
extern void (*gGiantBeeMoveSteps[])(Thing *); /* the steps of action 1 */
extern void (*gGiantBeeHiddenSteps[])(Thing *); /* the steps of action 5 */
extern void (*gGiantBeeHiddenStepsF2[])(Thing *t); /* the steps of action 5 */
extern void (*gGiantBeeMoveStepsF2[])(Thing *t); /* the steps of action 1 */
void GiantBee_NoteWaterBelow(Thing *t);
void GiantBee_PlaySplashSound(Thing *t);

#endif
#endif
