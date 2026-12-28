/* BOTH GAMES | game > enemies > g mutant > g_mutant.c */
/* The G-Mutant: its stand, walk and attack steps, the death and stagger helpers and the choice of its next pattern
 * step.
 *
 * It moves by patterns of steps. act[0] is its action, act[1] the step and act[2] where in the step it is. When other
 * code sets act[2] to 0xFF, the step first tells the other players and then runs as act[2] = 0: those switches fall
 * through from case 0xFF into case 0 on purpose. Which function runs each action (the step tables are in the other
 * g_mutant files):
 *
 *   action 1, moving     GMutant_Move: GMutant_StandStep, GMutant_WalkStep, GMutant_PlayMotion7Step,
 *                        GMutant_PlayMotion6Step, GMutant_MoveStep5
 *   action 2, attacking  GMutant_Attack: GMutant_AttackStrike
 *   action 3, hurt       GMutant_Hurt: GMutant_Flinch, GMutant_HurtHard, GMutant_Stagger
 *   action 4, dead       GMutant_Dead: GMutant_DieBySide, GMutant_Die
 *   action 5, following  GMutant_FollowTarget: GMutant_FollowStep2
 *   action 6, gliding    GMutant_StartGlide, GMutant_GlideToSentPose */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "gamedecl.h"
#include "job.h"
#include "savedtarget.h"
#include "zonerec.h"
#include "enemy_update.h"
#include "g_mutant_health.h"
#include "g_mutant.h"
#include "g_mutant_pattern.h"

extern Thing gEnemyPool[50];
s32 Enemy_IsRunByThisMachine(Thing *t);

extern void (*D_006E0500[])(Thing *);
extern void (*D_006E0550[])(Thing *);
extern s32 D_0023BF24;

s32 Thing_PickTarget(Thing *t, s32 range);
s32 Enemy_TickEverySecond(Thing *t);

/* A thing that looks for the players (from 0xD10; File 2: 0xD28). */
typedef struct {
    u8 pad[VER(0xD10, 0xD28)];
    s16 found;          /* 0xD10: it has seen a player */
    s16 cooldown;       /* 0xD12: frames before it looks again */
    u8 padD14[VER(0xD26, 0xD3E) - VER(0xD14, 0xD2C)];
    s8 slot;            /* 0xD26: which player */
} ProbeView;

extern u8 gPlayers[];
extern s16 gLoopIndex;
extern f32 D_0023BF20;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

extern void (*jtbl_006E0520[])(Thing *t);

extern s16 D_006DF5F0[];
extern s16 D_006DF5F6[];

#ifndef VERSION_F2
void GMutant_DeathSequence();
#endif
void GMutant_AttackStrike();
void GMutant_Die();
void GMutant_MoveStep5();
void GMutant_PlayMotion6Step(Enemy *t);
void GMutant_PlayMotion7Step(Enemy *t);
void GMutant_StandStep(Enemy *t);
void GMutant_WalkStep(Enemy *t);
void GMutant_WalkStepFlagSpeed(Enemy *t);
#ifdef VERSION_F2
void GMutant_DieBySide();
#endif

/* Movement. */
void (*D_006E0500[7])(Enemy *) = {
    (void (*)(Enemy *))GMutant_StandStep, (void (*)(Enemy *))GMutant_WalkAlongRoute,
    (void (*)(Enemy *))GMutant_WalkAlongRoute, (void (*)(Enemy *))GMutant_WalkStep,
    (void (*)(Enemy *))GMutant_WalkStepFlagSpeed, (void (*)(Enemy *))GMutant_MoveStep5,
    (void (*)(Enemy *))GMutant_PlayMotion7Step,
};

/* Attacking. */
void (*jtbl_006E0520[3])(Enemy *t) = {
    (void (*)(Enemy *t))GMutant_PlayMotion7Step, (void (*)(Enemy *t))GMutant_AttackStrike,
    (void (*)(Enemy *t))GMutant_PlayMotion6Step,
};

#ifdef VERSION_F2
/* Death. */
void (*D_006E0550[7])(Enemy *) = {
    (void (*)(Enemy *))GMutant_DieBySide, (void (*)(Enemy *))GMutant_Die, (void (*)(Enemy *))GMutant_DieBySide,
    (void (*)(Enemy *))GMutant_DieBySide, (void (*)(Enemy *))GMutant_DieBySide, (void (*)(Enemy *))GMutant_DieBySide,
    (void (*)(Enemy *))GMutant_DieBySide,
};
#else
/* Death. */
void (*D_006E0550[7])(Enemy *) = {
    (void (*)(Enemy *))GMutant_DeathSequence, (void (*)(Enemy *))GMutant_Die,
    (void (*)(Enemy *))GMutant_DeathSequence, (void (*)(Enemy *))GMutant_DeathSequence,
    (void (*)(Enemy *))GMutant_DeathSequence, (void (*)(Enemy *))GMutant_DeathSequence,
    (void (*)(Enemy *))GMutant_DeathSequence,
};
#endif

/* The low two random bits select a row. The first 0xFF ends the pattern. */
u8 D_006E0710[4][6] = {
    { 2, 5, 3, 0, 0xFF, 0xFF },
    { 2, 5, 3, 0, 0xFF, 0xFF },
    { 2, 5, 3, 0, 0xFF, 0xFF },
    { 2, 5, 3, 0, 0xFF, 0xFF },
};

/* Tells whether one of the 50 enemies is of type 0x1E and in action 5 (waiting).
   Both games. */
s32 GMutant_IsOneWaiting(void) {
    s32 found = 0;
    s32 i;
    Thing *t = gEnemyPool;

    for (i = 0; i < 50; i++, t = (Thing *)((u8 *)t + ENEMY_SIZE)) {
        if (t->active != 0 && t->kind == 0x1E && t->act[0] == 5) {
            found = 1;
            break;
        }
    }
    return found;
}

/* Finds the first enemy of type 0x1E that waits in action 5 and gives it a hidden step, a position, a heading and a
   timer. Returns 1 when there was one.
   Both games. */
s32 GMutant_MoveWaitingOne(f32 *pos, s16 yaw,
                                                                                       s16 countdown) {
    s32 found = 0;
    s32 i;
    Thing *t = gEnemyPool;

    for (i = 0; i < 50; i++, t = (Thing *)((u8 *)t + ENEMY_SIZE)) {
        if (t->active != 0 && t->kind == 0x1E && t->act[0] == 5) {
            found = 1;
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 1;
            *(Vec3 *)t->pos = *(Vec3 *)pos;
            t->rot[1] = yaw;
            t->timer1 = countdown;
            break;
        }
    }
    return found;
}

/* Puts the G-Mutant in action 1 when this machine does not run its room; returns 1 if it did.
   Both games. */
s32 GMutant_IdleIfNotRoomOwner(Thing *t) {
    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        return 1;
    }
    return 0;
}

/* Action 1: looks for a target and starts pattern 0 at its last step for it, otherwise runs the step from the table.
   Both games. */
void GMutant_Move(Thing *t) {
    s32 r;

    t->parts[33] |= 1;
    r = Thing_PickTarget(t, 250);
    if (r != 0) {
        ((PatternView *)t)->pattern = 0;
        ((PatternView *)t)->cursor = 6;
        GMutant_StartFollowPattern(t);
    } else {
        D_006E0500[t->act[1]](t);
    }
}

/* Frees every motion layer and plays motion 0, then picks the next step of its pattern when it ends.
   Both games. */
void GMutant_StandStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x43;
    /* falls through into step 0 */
    case 0:
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        if ((u16)t->layers[0].motion != 0x6E) {
            GMutant_SetMotion(t, 0, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GMutant_StartNextPatternStep(t);
        }
        break;
    }
}

/* The same with motion 1, at the speed in the shared speed value.
   Both games. */
void GMutant_WalkStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x43;
    /* falls through into step 0 */
    case 0:
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        if ((u16)t->layers[0].motion != 0x69) {
            GMutant_SetMotion(t, 1, 0, 0.0f, 15.0f);
            break;
        }
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            GMutant_StartNextPatternStep(t);
        }
        break;
    }
}

/* The same as GMutant_WalkStep, but the animation runs at speed 1, or stands still while the shared speed value is
   below 1; the name is a guess, and the speed may be an original mistake.
   Both games. */
void GMutant_WalkStepFlagSpeed(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x43;
    /* falls through into step 0 */
    case 0:
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        if ((u16)t->layers[0].motion != 0x69) {
            GMutant_SetMotion(t, 1, 0, 0.0f, 15.0f);
            break;
        }
    case 1:
        if (tick_actor_animation_tracks_candidate(t, (D_0023BF20 >= 1.0f))) {
            GMutant_StartNextPatternStep(t);
        }
        break;
    }
}

/* Returns 10 when the current frame of its motion lies in an open window of the action, and 0 when it does not; the
   callers use it as the length of a blend.
   Both games. */
s32 GMutant_GetStaggerBlendFrames(Thing *t) {
    f32 f;

    switch ((u16)t->layers[0].motion) {
    case 0x6E:
        f = t->layers[0].frame;
        if (f == 0.0f) {
            return 0xA;
        }
        if (f >= 112.0f && f <= 130.0f) {
            return 0xA;
        }
        if (f >= 190.0f && f <= 212.0f) {
            return 0xA;
        }
        if (f >= 368.0f && f <= 426.0f) {
            return 0xA;
        }
        return 0;
    case 0x73:
        f = t->layers[0].frame;
        if (f >= 0.0f && f <= 14.0f) {
            return 0xA;
        }
        if (f >= 142.0f && f <= 196.0f) {
            return 0xA;
        }
        return 0;
    default:
        return 0xA;
    }
}

/* Action 2, attacking: runs the step from the table.
   Both games. */
void GMutant_Attack(Thing *t) {
    jtbl_006E0520[t->act[1]](t);
}

/* Plays motion 7, then picks the next step of its pattern when the animation ends.
   Both games. */
void GMutant_PlayMotion7Step(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->tellOthers = 0x41;
    /* falls through into step 0 */
    case 0:
        t->act[2]++;
        t->parts[33] = 0;
        GMutant_SetMotion(t, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            t->parts[33] |= 1;
            if (t->act[0] == 1) {
                GMutant_StartNextPatternStep(t);
                return;
            }
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Plays motion 6, then hands over to the next action.
   Both games. */
void GMutant_PlayMotion6Step(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x41;
    /* falls through into step 0 */
    case 0:
        t->act[2] = 1;
        GMutant_SetMotion(t, 6, 0, 0.0f, 7.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 4, dead: sets its flags, runs the step from the table and asks for event 0x59 when its counter runs out.
   Both games. */
void GMutant_Dead(Thing *t) {
    t->noHitTimer = 0xFF;
    t->parts[33] |= 1;
    t->enemyFlags |= 0x201;
    D_0023BF24 = FIELD(t, s32, 0x11C);
    D_006E0550[t->act[1]](t);
    if (Enemy_TickEverySecond(t) != 0) {
        t->tellOthers = 0x59;
    }
}

/* When a hit effect is pending and its motion is one of the two reaction motions, steps through an eight-entry motion
   table and starts the next motion for the side it was hit on.
   Both games. */
void GMutant_NextStaggerMotion(Thing *t) {
    if (t->unkD2C != 0 && GMutant_IsInStaggerMotion(t) != 0) {
        GMutant_RunHitEffect(t);
        t->unkD1C[0xB]++;
        t->unkD1C[0xB] &= 7;
        if (t->hitWhere == 1) {
            GMutant_SetMotion(t, D_0023ACD8[t->unkD1C[0xB]], 1, 0.0f, 0.0f);
        } else {
            GMutant_SetMotion(t, D_0023ACE0[t->unkD1C[0xB]], 1, 0.0f, 0.0f);
        }
    }
    t->unkD2C = 0;
}

/* Picks one of four patterns at random when the step is 0xFF, then tries to step the pattern's cursor; the test is the
   wrong way round, so the cursor goes back to 0 at once and stays there.
   Both games. */
void GMutant_StepPatternCursor(Thing *t) {
    PatternView *v = (PatternView *)t;

    if (t->act[1] == 0xFF) {
        v->pattern = random_number(1) & 3;
        v->cursor = 0;
        t->act[1] = D_006E0710[v->pattern][0];
    }
    v->cursor++;
    /* @bug: the test is the wrong way round: a cursor below 5 goes back to 0, so it never reaches 5. */
    if (v->cursor < 5) {
        v->cursor = 0;
    }
}

/* Looks behind the G-Mutant, with its heading turned half a circle, for one of the four players; returns the first it
   notices and waits 180 frames before looking again, else -1.
   Both games. */
s8 GMutant_LookBehind(Thing *t) {
    ProbeView *v = (ProbeView *)t;
    u8 *p;

    if (v->cooldown > 0) {
        v->cooldown--;
        return -1;
    }
    p = gPlayers;
    t->rot[1] ^= -0x8000;
    for (gLoopIndex = 0; gLoopIndex < 4; gLoopIndex++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, p, 0x5550, 0x35, 500.0f)) {
            v->found = 1;
            v->cooldown = 180;
            v->slot = gLoopIndex;
            t->rot[1] ^= -0x8000;
            return gLoopIndex;
        }
        p += CHARACTER_SIZE;
    }
    t->rot[1] ^= -0x8000;
    return -1;
}

/* Returns, from its share of health left, the percent chance with which the pattern choice keeps step 5 or 6 (a roll
   of 100 at or above it skips the step).
   Both games. */
u8 GMutant_GetKeepChanceFromHealth(Thing *t) {
    s8 left;

    left = (u32)(t->hp * 100) / (u32)t->maxHp;
    gLoopIndex = 0;
    while (gLoopIndex < 3) {
        left -= D_0023AD10[gLoopIndex].hit;
        if (left <= 0) {
            return D_0023AD10[gLoopIndex].id;
        }
        gLoopIndex++;
    }
    return D_0023AD10[gLoopIndex].id;
}

/* Tells whether the G-Mutant's current motion is one of two reaction motions.
   Both games. */
s32 GMutant_IsInStaggerMotion(Thing *t) {
    u16 id = t->layers[0].motion;

    if (D_006DF5F0[0] == id) {
        return 1;
    }
    return D_006DF5F6[0] == id;
}
