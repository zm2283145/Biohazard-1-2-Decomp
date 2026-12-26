#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > severed_arms.h */
#ifndef SEVERED_ARMS_H
#define SEVERED_ARMS_H

#include "common.h"
#include "enemy_hit.h"
#include "gamedecl.h"

typedef struct {
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    u8 pad0[0xD34];
#else
    u8 pad0[0xD1C];
#endif
    u8 hitSlots[0x28];  /* 0xD1C / 0xD34: two 20-byte knockback slots */
} SeveredArmsKnocks;

/* match: declared with 2 entries (8 bytes) so that it is addressed through gp, as in the original; its real length is
   not known. */
extern void (*D_0023B248[2])(Thing *t);
extern void (*D_0023B250[2])(Thing *t);
extern void (*D_0023B254[2])(Thing *t);
extern void (*D_0023B258[2])(Thing *t);
extern u8 D_0023B260[8];
extern void (*D_0023B270[2])(Thing *t);
extern void (*D_0023B278[2])(Thing *t);
extern u8 gFrameStep;
extern void (*jtbl_006FFFB8[])(Thing *t);

/* match: empty parameter list accepts Thing * while agreeing with player_3.c. */
void activate_actor_animation_track_banks();
void func_006BBB60(Thing *t, s32 a, s32 b);
void SeveredArms_SetMotion(Thing *t, s32 motion);
s32 Thing_PickTarget(Thing *t, s32 range);
void enter_actor_6edec0_primary_four_clear_secondary_and_phase_candidate(Thing *t);
s32 enter_actor_6edec0_primary_three_and_classify_byte140_candidate(Thing *t);

s32 SeveredArms_TakeHit(Thing *t, s32 unused);

#endif

#else
#ifndef SEVERED_ARMS_H
#define SEVERED_ARMS_H

#include "common.h"
#include "ver.h"
#include "enemy_hit.h"
#include "gamedecl.h"

typedef struct {
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    u8 pad0[VER(0xD34, 0xD34)];
#else
    u8 pad0[VER(0xD1C, 0xD1C)];
#endif
    u8 hitSlots[0x28];  /* 0xD1C / 0xD34: two 20-byte knockback slots */
} SeveredArmsKnocks;

/* match: declared with 2 entries (8 bytes) so that it is addressed through gp, as in the original; its real length is
   not known. */
extern void (*D_0023B248[2])(Thing *t);
extern void (*D_0023B250[2])(Thing *t);
extern void (*D_0023B254[2])(Thing *t);
extern void (*D_0023B258[2])(Thing *t);
extern u8 D_0023B260[8];
extern void (*D_0023B270[2])(Thing *t);
extern void (*D_0023B278[2])(Thing *t);
extern u8 gFrameStep;
extern void (*jtbl_006FFFB8[])(Thing *t);

/* match: empty parameter list accepts Thing * while agreeing with player_3.c. */
void activate_actor_animation_track_banks();
void func_006BBB60(Thing *t, s32 a, s32 b);
void SeveredArms_SetMotion(Thing *t, s32 motion);
s32 Thing_PickTarget(Thing *t, s32 range);
void enter_actor_6edec0_primary_four_clear_secondary_and_phase_candidate(Thing *t);
s32 enter_actor_6edec0_primary_three_and_classify_byte140_candidate(Thing *t);

s32 SeveredArms_TakeHit(Thing *t, s32 unused);

#endif

#endif
