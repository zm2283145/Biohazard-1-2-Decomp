// cc: mwcps2-3.0b52-030722 -O3
/* FILE 1 ONLY | game > enemies > zombie > zombie_timed_entrances_f1.c */
/* Zombie (type 1), File 1 only: two timed entrances (Zombie_HideThenWalkAndGetUp and Zombie_StandThenRaiseFlag) of a
   zombie that waits hidden for its enemy set or for an event flag. */
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"

extern u8 gFrameStep;          /* frames per game frame */
extern u8 gEnemySetsReleased[];
extern u8 gEnemySetsStartDelay[];
extern u32 gEventFlags[];       /* the event flags */

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
u16 random_number(s32 n);
void EvFlag_PutAsOurs();
void Enemy_EnterState(Thing *t, s32 act, s32 step);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
void Enemy_ClearAndSendEvent(Thing *t, s32 flag);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Enemy_SaveStateAndEndAction(Thing *t);

/* The entrance's own byte: its wait in seconds or its event flag. */
typedef struct {
    u8 pad0[VER(0xBB1, 0xBB1)];
    u8 value; /* 0xBB1 */
} EntranceThing;

/* Action 5, timed entrance: it stays hidden until its enemy set is ready and takes that set's delay; then it shows
   itself and walks for a time its parameters name, plays its next motion and gets up (action 4, step 0xC); when the
   stage values are all 1 it skips the walk.
   File 1 only. */
void Zombie_HideThenWalkAndGetUp(Thing *t) {
    s16 left;
    u8 who;
    s16 delay;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (gEnemySetsReleased[t->set * 0x60] != 0) {
            t->act[2]++;
            who = t->set;
            delay = gEnemySetsStartDelay[who * 0x60];
            t->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left <= 0) {
            t->visible = 1;
            if (gOptionsScenario[0] == 1 && gOptionsScenario[1] == 1 && gOptionsScenario[2] == 1) {
                t->act[2] = 3;
                Zombie_SetMotionBlend(t, 0x36, 0);
            } else {
                t->act[2]++;
                t->timer1 = ((EntranceThing *)t)->value * 0x3C / gFrameStep;
                Zombie_SetMotion(t, 8, 0);
                activate_actor_animation_track_banks(t);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left <= 0) {
            Enemy_SaveStateAndEndAction(t);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 8, 0);
        }
        break;
    case 4:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x68, 0);
        }
        break;
    case 5:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(t, 4, 0xC);
        }
        break;
    }
}

/* File 1 only. */
static inline s32 EvFlagIsSet(s32 id) {
    u8 b = id;
    u32 word = gEventFlags[b >> 5];
    return (word & (1 << (b & 0x1F))) != 0;
}

/* Action 5, entrance with an event flag: the zombie stands in view (or skips ahead when its event flag is already
   set), waits for its enemy set, counts the set's timer down, sets its event flag, plays its next motion and goes
   back to idling.
   File 1 only. */
void Zombie_StandThenRaiseFlag(Thing *t) {
    s16 left;
    u8 flag;
    s32 id;

    t->moveFlags = 0xD;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        if (((EntranceThing *)t)->value != 0) {
            if (EvFlagIsSet(((EntranceThing *)t)->value)) {
                t->act[2] = 3;
                Zombie_SetMotionBlend(t, 0, 0);
                Enemy_ClearAndSendEvent(t, 1);
                break;
            }
        }
        Zombie_SetMotionFromFrame(t, 0x58, 0, (f32)(s32)(random_number(1) % 0x50));
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (gEnemySetsReleased[t->set * 0x60] != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySetsStartDelay[t->set * 0x60] * 0x3C / gFrameStep;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left <= 0) {
            t->act[2]++;
            id = ((EntranceThing *)t)->value;
            if (id != 0) {
                flag = id;
                if (!EvFlagIsSet(flag)) {
                    EvFlag_PutAsOurs(flag, 1);
                }
            }
            Enemy_ClearAndSendEvent(t, 1);
            Zombie_SetMotionBlend(t, 0x59, 0);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(t, 1, 1);
        }
        break;
    }
}
