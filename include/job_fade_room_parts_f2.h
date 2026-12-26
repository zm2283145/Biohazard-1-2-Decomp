#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > job_fade_room_parts_f2.h */
#ifndef JOB_FADE_ROOM_PARTS_F2_H
#define JOB_FADE_ROOM_PARTS_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "job.h"
#include "npc.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"
#include "zone.h"
#include "clearbytes.h"
#include "game_player_types.h"

typedef struct {
    s8 room;
    s8 model[4];
} FadeRow;

typedef struct {
    u8 unk0[0x20];
    Obj250L *part[4];   /* 0x20 */
    f32 step;           /* 0x30 */
} FadeWork;

extern DrawObjFull gPlayers[];
extern u16 gOptionsScenario[];
extern FadeRow D_0074EEB0[];
extern Obj250L *D_0024AF94;

void Job_Clear();

void Job_FadeRoomParts(Job *j);

#endif
#endif
