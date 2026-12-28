/* BOTH GAMES | game > enemies > g mutant > g_mutant_choose_next.c */
/* The G-Mutant: choosing its next action (GMutant_ChooseNext), syncing its motion layers, and the test whether it may
   act (GMutant_CanAct). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "enemy_update.h"
#include "g_mutant.h"

extern void *D_0023ACCC[];
extern void *D_0023ACD0[];
extern Vec4f **D_006F4CF4[];

#ifdef VERSION_F2
#else
#endif
s32 get_first_room_owner(u16 slot);
void Enemy_ForgetTargets(Thing *t);

#ifndef VERSION_F2
typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;
#endif

#ifndef VERSION_F2
ActorHitSphere D_006DF540[] = {
    { { 0.0f,   0.0f,  20.0f },  40.0f, 53 },
    { { 0.0f, -50.0f, -40.0f }, 110.0f, 55 },
    { { 0.0f,   0.0f,   0.0f },  40.0f, 22 },
    { { 0.0f,   0.0f,   0.0f },  90.0f, 26 },
    { { 0.0f,   0.0f,   0.0f },  50.0f, 34 },
    { { 0.0f, -30.0f,   0.0f },  80.0f,  8 },
    { { 0.0f,   0.0f,   0.0f },  -1.0f,  0 },
};

Vec4f D_006DF5D0 = { { 0.0f, 0.0f, 0.0f, 100.0f } };

u32 D_006DF6B0[4] = {
    0x00000000U, 0x42700000U, 0xC1A00000U, 0x42480000U,
};

u32 D_006DF6C0[4] = {
    0x00000000U, 0x43200000U, 0xC1A00000U, 0x43160000U,
};

u32 D_006DF6D0[4] = {
    0x00000000U, 0x43480000U, 0xC1A00000U, 0x433E0000U,
};

u32 D_006DF6E0[4] = {
    (u32)D_006DF6B0, (u32)D_006DF6C0, (u32)D_006DF6D0, 0x00000000U,
};
#endif

/* Picks the next action, with its shadow and drawing values back to normal: action 5 when its follow timer is set,
   else action 1 with nothing remembered about the players.
   Both games. */
void GMutant_ChooseNext(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->knockDown = 0;
    t->contactFlags |= 1;
    t->shadowDef = D_0023ACCC[0];
    t->hitShape = D_0023ACD0[0];
    t->unkC70 = **D_006F4CF4[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    FIELD(t, u8, VER(0xD2B, 0xD43)) = 0;
    if (t->unkC30 != 0) {
        GMutant_StartFollowPattern(t);
        return;
    }
    Enemy_ForgetTargets(t);
    FIELD(t, u8, VER(0xD24, 0xD3C)) = 6;
    GMutant_StartNextPatternStep(t);
    FIELD(t, s16, VER(0xD12, 0xD2A)) = 1;
}

/* Brings the second motion layer over to the motion of the first. Returns 0 only while the second one has not ended.
   Both games. */
s32 GMutant_SyncSecondLayer(Thing *t, s32 motion) {
    if ((u16)t->layers[0].motion == (u16)t->layers[1].motion) {
        return 1;
    }
    if (!(t->layers[1].frame < t->motionTracks[1].endFrame)) {
        GMutant_SetMotion(t, motion, 0, t->layers[0].frame, 10.0f);
        return 1;
    }
    return 0;
}

/* Tells whether it may act: no news for the other players waits to be sent and, online, this machine runs its room.
   Both games. */
s32 GMutant_CanAct(Thing *t) {
    s32 who;

    if ((u8)t->tellOthers != 0) {
        return 0;
    }
    if (is_session_submode_1_or_2() == 1) {
        who = get_first_room_owner(t->scenario);
        if (gGame.playerNo != who) {
            return 0;
        }
    }
    return 1;
}

#ifndef VERSION_F2
#undef D_006DF500
void (*D_006DF500[14])() = { (void (*)())0x500001, (void (*)())0xff13ff00, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
#endif
