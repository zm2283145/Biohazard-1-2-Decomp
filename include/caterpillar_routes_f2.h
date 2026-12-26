/* FILE 2 ONLY | include > caterpillar_routes_f2.h */
#ifndef CATERPILLAR_ROUTES_F2_H
#define CATERPILLAR_ROUTES_F2_H

#include "common.h"
#include "caterpillar_long_crawl_f2.h"

extern s16 gCaterpillarChaseMotion[];
extern u8 D_24B1F8;

s32 Thing_PickTarget();
void Caterpillar_ChooseMove();
void Nav_GetNodePos();
s8 Nav_NextPoint();
s32 Caterpillar_PickByMotionFrame(ActorF2 *o);
u16 random_number(s32);
s32 Caterpillar_TryCloseAttack();
s32 Caterpillar_TryMoveAtTarget();
s32 Caterpillar_FindPlayerToCatch();
s32 Caterpillar_CanKeepTarget();
s32 Caterpillar_IsPathBlocked();
s32 Caterpillar_ShouldDropTarget();
s8 resolve_actor_route_goal();
s32 Enemy_GetSideInView(ActorF2 *o, ActorF2 *p, s32 angle, s32 bone, f32 range);
void or_primary_animation_track_flags_82();
/* match: Caterpillar_IsGoalSavedPoint is not declared here: its answer is read as a whole word. */
s32 Caterpillar_IsInZBandAtHeading();
void Caterpillar_StartMoveStep4();
s32 Caterpillar_SlideToSpot();
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void attach_contact_descriptor_from_three_banks_to_owner_packet();
void clear_active_byte_zero_for_both_actor_animation_track_banks();

void Caterpillar_CrawlAlongRoute(ActorF2 *o);
void Caterpillar_CrawlAfterTarget(ActorF2 *o);
void Caterpillar_RunToSpot(ActorF2 *o);

#endif
