#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > effect_place_part_by_track_f2.h */
#ifndef EFFECT_PLACE_PART_BY_TRACK_F2_H
#define EFFECT_PLACE_PART_BY_TRACK_F2_H

#include "common.h"
#include "vu0.h"
#include "effect_parts.h"
#include "effect_child_pose.h"



void Effect_SampleTextureOffsets();

u8 Effect_PlacePartByTrack(Obj250L *e, ChildXform *part, s32 id, s32 how);

#endif
#endif
