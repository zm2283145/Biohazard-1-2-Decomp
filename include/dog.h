#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > dog.h */
#ifndef DOG_H
#define DOG_H

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"

/* The dog's steps that other files of the dog call (the dog's prototypes with one type for every caller). */

/* from dog.c */
void Dog_ChooseAfterHit(Thing *t);
void Dog_PickIdleStep(Thing *t);
void Dog_StartReactToTarget(Thing *t);
void Dog_PickStepVariant(Thing *t);

/* from dog_f1.c */
s32 Dog_IsPathBlocked(Thing *t, f32 length);
void Dog_MoveByMotionStep(Thing *t);

/* from dog_motion_and_actions.c */
void Dog_StraightenUpperBody(Thing *t);
void Dog_StartSetupMotion(Thing *t);

/* from dog_update_f1.c */
s8 Dog_ClassifyFloorAhead(Thing *t);
s8 Dog_IsDropAheadTowardTarget(Thing *t);

/* from dog_update_f2.c */
void Dog_ChooseByDistance(Thing *t);

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[0x9A];
            s16 turnRate;       /* 0x9A */
            u8 pad9C[0x1EC - 0x9C];
            f32 trackEndFrame;     /* 0x1EC */
            u8 pad1F0[ENM(0xC82) - 0x1F0];
            u8 pushActive;      /* 0xC82 */
            u8 padC83[0xD00 - 0xC83];
            u8 seqByte;         /* 0xD00 */
        };
    };
} DogRushView;

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[0x115];
            u8 hitOff;          /* 0x115 */
            u8 pad116[ENM(0xC82) - 0x116];
            u8 pushActive;      /* 0xC82 */
            u8 padC83[0xD10 - 0xC83];
            f32 dropStepY;      /* 0xD10 */
        };
    };
} DogLeapView;

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[ENM_VER(0xC26, 0xC43)];
            u8 targetSlot;      /* 0xC26 / 0xC43 */
            u8 padC27[ENM_VER(0xC38, 0xC56) - ENM_VER(0xC27, 0xC44)];
            u8 prevTargetSlot;  /* 0xC38 / 0xC56 */
            u8 padC39[ENM_VER(0xD01, 0xD19) - ENM_VER(0xC39, 0xC57)];
            u8 trackActive;     /* 0xD01 / 0xD19 */
            s16 trackTimer;     /* 0xD02 / 0xD1A */
            s16 stepX;          /* 0xD04 / 0xD1C */
            s16 stepY;          /* 0xD06 / 0xD1E */
            s16 curX;           /* 0xD08 / 0xD20 */
            s16 curY;           /* 0xD0A / 0xD22 */
        };
    };
} DogHeadTrackView;

#endif

#else
#ifndef DOG_H
#define DOG_H

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"

/* The dog's steps that other files of the dog call (the dog's prototypes with one type for every caller). */

/* from dog.c */
void Dog_ChooseAfterHit(Thing *t);
void Dog_PickIdleStep(Thing *t);
void Dog_StartMoveStep3(Thing *t);
void Dog_PickStepVariant(Thing *t);

/* from dog_f1.c */
s32 Dog_IsPathBlocked(Thing *t, f32 length);
void Dog_MoveByMotionStep(Thing *t);

/* from dog_motion_and_actions.c */
void Dog_StraightenUpperBody(Thing *t);
void Dog_StartSetupMotion(Thing *t);

/* from dog_update_f1.c */
s8 Dog_ClassifyFloorAhead(Thing *t);
s8 Dog_IsDropAheadTowardTarget(Thing *t);

/* from dog_update_f2.c */
void Dog_ChooseByDistance(Thing *t);

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[0x9A];
            s16 turnRate;       /* 0x9A */
            u8 pad9C[0x1EC - 0x9C];
            f32 trackEndFrame;     /* 0x1EC */
            u8 pad1F0[ENM(0xC82) - 0x1F0];
            u8 pushActive;      /* 0xC82 */
            u8 padC83[0xD00 - 0xC83];
            u8 seqByte;         /* 0xD00 */
        };
    };
} DogRushView;

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[0x115];
            u8 hitOff;          /* 0x115 */
            u8 pad116[ENM(0xC82) - 0x116];
            u8 pushActive;      /* 0xC82 */
            u8 padC83[0xD10 - 0xC83];
            f32 dropStepY;      /* 0xD10 */
        };
    };
} DogLeapView;

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[ENM_VER(0xC26, 0xC43)];
            u8 targetSlot;      /* 0xC26 / 0xC43 */
            u8 padC27[ENM_VER(0xC38, 0xC56) - ENM_VER(0xC27, 0xC44)];
            u8 prevTargetSlot;  /* 0xC38 / 0xC56 */
            u8 padC39[ENM_VER(0xD01, 0xD19) - ENM_VER(0xC39, 0xC57)];
            u8 trackActive;     /* 0xD01 / 0xD19 */
            s16 trackTimer;     /* 0xD02 / 0xD1A */
            s16 stepX;          /* 0xD04 / 0xD1C */
            s16 stepY;          /* 0xD06 / 0xD1E */
            s16 curX;           /* 0xD08 / 0xD20 */
            s16 curY;           /* 0xD0A / 0xD22 */
        };
    };
} DogHeadTrackView;

extern Vec3 D_006DA978;
extern f32 kTwoPi;
void Dog_StartTurnToTarget(Thing *t);
void Dog_StartTurnToTargetSide(Thing *t);
s32 Dog_StartWallTurn(Thing *t, s16 *turnStep);
void Dog_StepHeadTrack(Thing *t, s16 *angles);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
typedef struct SndOwner SndOwner;
void attach_contact_descriptor_from_three_banks_to_owner_packet(SndOwner *owner, s32 id, u8 table);
s32 Enemy_HasTouchedCharacter(Thing *t);
/* match: empty parameter list agrees with dog_steps.h while taking DogLeapView * / DogRushView *. */
void Dog_LeapAttackStep();
void Dog_RushTargetStep();

#endif

#endif
