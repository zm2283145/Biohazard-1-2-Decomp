/* BOTH GAMES | include > game_enemies_giant_spider_decls.h */
#ifndef GAME_ENEMIES_GIANT_SPIDER_DECLS_H
#define GAME_ENEMIES_GIANT_SPIDER_DECLS_H

#include "common.h"
#include "thing.h"

s32 GiantSpider_IsBlockedByUnclimbableWall(Thing *t);
s32 GiantSpider_SteerOffSurface(Thing *t);
extern void (*jtbl_006FD120[])(Thing *); /* the steps of action 3 */
extern void (*const jtbl_006FD130[6])(Thing *t); /* the steps of action 4 */
extern void (*D_0073E050[])(Thing *t); /* the steps of action 1 */
extern void (*jtbl_0073E090[])(Thing *t); /* the steps of action 3 */
extern void (*jtbl_0073E0A0[])(Thing *t); /* the steps of action 4 */

#endif
