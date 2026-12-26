/* BOTH GAMES | include > giant_bee_update_decls.h */
#ifndef GIANT_BEE_UPDATE_DECLS_H
#define GIANT_BEE_UPDATE_DECLS_H

#include "giant_bee.h"
#include "enums/act_giant_bee.h"
#include "enums/floor_kind.h"


#ifdef VERSION_F2
extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern f32 D_0047092C[];
extern void (*gGiantBeeActionsF2[])(Thing *t);
#endif

#endif
