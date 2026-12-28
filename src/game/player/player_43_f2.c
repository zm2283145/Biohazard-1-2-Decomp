/* FILE 2 ONLY | game > player > player_43_f2.c */
/* File 2 near misses kept for later work (build with -DNON_MATCHING to compile them), after those that match. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "sce.h"
#include "actor_f2.h"

extern u8 gGamePlayerNo[];        /* this machine's player */
void func_001AF000(s32 cmd, u8 *data, s32 a, s32 size);

/* Sends the 5-byte message (id, 8, local player, 0, local player) with command 6.
   File 2 only. */
void func_00660FD0(u8 id) {
    u8 msg[5];
    u8 me = gGamePlayerNo[0];

    msg[0] = id;
    msg[1] = 8;
    msg[2] = me;
    msg[3] = 0;
    msg[4] = me;
    func_001AF000(6, msg, 0, 4);
}
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

extern ActorF2 *D_24B2C4;
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
/* Returns 1 when the player record in D_24B2C4 is in play and not busy, or the actor's byte at 0xC4A when that
   record's type is not 0 or 1. Caterpillar_CanKeepTarget is the same function with another gp pointer.
   File 2 only. */
u8 func_006FFCC0(ActorF2 *a) {
    switch (D_24B2C4->type) {
    case 0:
    case 1:
        if (Char_IsOutOfGame(D_24B2C4, 0) == 0 && !(D_24B2C4->unkBB8 & 0x400) && D_24B2C4->motionKind != 0xA
                && !(D_24B2C4->unkBB8 & 8)) {
            return 1;
        }
        break;
    default:
        return a->unkC4A;
    }
    return 0;
}

s32 func_00704D90(ActorF2 *a, s32 x, f32 y);
void func_007086A0(ActorF2 *a);
void Thanatos_PickAttackSecondCopy(ActorF2 *a);
void func_00708F90(ActorF2 *a);
extern void (*D_00750190[])(ActorF2 *);

/* Moves the actor toward its target when one is picked, otherwise runs the handler for its current phase.
   File 2 only. */
void func_00705F50(ActorF2 *a) {
    a->unkC4A = 0;
    if ((a->act[1] != 3 || a->act[1] != 6) && Thing_PickTarget(a, 0xFA) != 0) {
        if (func_00704D90(a, 0x8000, 150.0f) != 0) {
            Thanatos_PickAttackSecondCopy(a);
            return;
        }
        func_007086A0(a);
    } else {
        D_00750190[a->act[1]](a);
        func_00708F90(a);
    }
}
#ifdef NON_MATCHING
/* Script op: sets bit args[4] in the byte row of gGame for area args[0]. Parked, REG-ONLY, 15 words off: the row
   pointer is hoisted in the original. */
typedef struct {
    u8 area; /* 0x00 */
    u8 pad1[3];
    u8 bit; /* 0x04 */
} BitArgs;

/* Sets a bit in the byte row of the game state that the arguments name.
   File 2 only. */
void func_00661020(BitArgs *args) {
    s32 row = args->area - 1;
    u16 mask = 1 << args->bit;
    u8 *p;

    if (row < 0) {
        row = 0;
    }
    p = (u8 *)&gGame + row;
    p[0xCE] &= ~mask;
    p[0xCE] |= mask;
}
#endif

extern u8 gFrameStep;
void func_006F7500(ActorF2 *a, s32 motion, f32 start);
void Enemy_EnterActionStep();
void activate_actor_animation_track_banks(ActorF2 *a);
f32 func_003400C0(s16 angle);
f32 func_00340100(s16 angle);

/* Starts motion 0x12 and moves the actor along its heading, reversing at half the animation, then starts motion 7
   when it ends.
   File 2 only. */
/* match: the second read of the heading goes through the integer address, so its address is not kept in a register. */
void func_006F5C50(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkD18 = 1.5f * (f32)gFrameStep;
        func_006F7500(a, 0x12, 0.0f);
        break;
    case 1:
        a->pos[0] += a->unkD18 * func_003400C0(((ActorAltF2 *)a)->unkD24);
        a->pos[2] += a->unkD18 * func_00340100(*(s16 *)((s32)a + 0xD24));
        if (!(a->motionTracks < a->unk1E8 / 2.0f)) {
            a->unkD18 = -1.5f * (f32)gFrameStep;
        }
        if ((s8)tick_actor_animation_tracks_candidate((DrawObjFull *)a, 1.0f) > 0) {
            func_006F7500(a, 7, 20.0f);
            activate_actor_animation_track_banks(a);
            Enemy_EnterActionStep(a, 1, 8);
        }
        break;
    }
}

extern void *D_24B2EC;

/* Returns 0 while the player record in D_24B2C4 is in play and not busy, else 1; for a record whose type is not 0 or
   1, 1 when the actor's byte at 0xC4A is 0. Caterpillar_ShouldDropTarget is the same function with another gp
   pointer.
   File 2 only. */
s32 func_006FFC20(ActorF2 *a) {
    ActorF2 *player;

    player = D_24B2C4;
    switch (player->type) {
    case 0:
    case 1:
        if (Char_IsOutOfGame(player, 0) == 0) {
            player = D_24B2C4;
            if (!(player->unkBB8 & 0x400)) {
                if (player->motionKind != 0xA && !(player->unkBB8 & 8)) {
                    break;
                }
            }
        }
        return 1;
    default:
        if (a->unkC4A == 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Returns 1 when the player record in D_24B2EC is in play and not busy, or the actor's byte at 0xC4A when that
   record's type is not 0 or 1. Caterpillar_CanKeepTarget is the same function with another gp pointer.
   File 2 only. */
u8 func_00705B40(ActorF2 *a) {
    ActorF2 *player;

    player = D_24B2EC;
    switch (player->type) {
    case 0:
    case 1:
        if (Char_IsOutOfGame(player, 0) == 0) {
            player = D_24B2EC;
            if (!(player->unkBB8 & 0x400)) {
                if (player->motionKind != 0xA && !(player->unkBB8 & 8)) {
                    return 1;
                }
            }
        }
        break;
    default:
        return a->unkC4A;
    }
    return 0;
}

#undef D_00750190
extern u8 func_00706010[];
extern u8 func_00706140[];
extern u8 func_007062D0[];
extern u8 func_00706A10[];
extern u8 func_00706EC0[];
extern u8 func_00707600[];
void (*D_00750190[8])() = { (void (*)())func_00706010, (void (*)())func_00706140, (void (*)())func_007062D0, (void (*)())func_00706A10, (void (*)())func_00706140, (void (*)())func_00706EC0, (void (*)())func_00707600, NULL };
