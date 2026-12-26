#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > hurt_terminal_step.h */
#ifndef HURT_TERMINAL_STEP_H
#define HURT_TERMINAL_STEP_H

/* Shared bone view and helper prototypes for Char_StepTerminalMotion
   in hurt_die_without_motion.c. */

#include "common.h"
#include "character.h"
#include "object.h"

typedef struct {
    u8 pad0[0x30];
    f32 trans[3];
} TerminalBoneTrans;

typedef struct {
    u8 pad0[0x874];
    TerminalBoneTrans *bone21;
} TerminalModelView;

void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s16 func_00346C50(const f32 *a, const f32 *b);
void Char_StepTerminalMotion(Character *o);

#endif

#else
#ifndef HURT_TERMINAL_STEP_H
#define HURT_TERMINAL_STEP_H

/* Shared bone view and helper prototypes for Char_StepTerminalMotion in hurt_5.c. */

#include "common.h"
#include "character.h"
#include "object.h"

typedef struct {
    u8 pad0[0x30];
    f32 trans[3];
} TerminalBoneTrans;

typedef struct {
    u8 pad0[0x874];
    TerminalBoneTrans *bone21;
} TerminalModelView;

void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s16 func_00346C50(const f32 *from, const f32 *to);
extern u32 gVirusMax[];
f32 Player_GetVirusPercent(void);
s32 is_session_offline(void);
void Char_EnterDownOrDead(DrawObjFull *o, u8 sub);
void Char_StepZeroHpCrawl(DrawObjFull *o);
void Char_StepTerminalMotion(Character *o);

#endif

#endif
