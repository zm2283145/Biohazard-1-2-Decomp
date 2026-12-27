/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_43_f1.c */
/* GAME.BIN, File 1: event jobs that hold a player in place for a moment. */

#include "common.h"
#include "object.h"
#include "job.h"

/* Where a scripted player is made to stand. */
typedef struct {
    f32 pos[3];
    s16 heading;
    u8 unkE[2];
} PosePoint;

/* The job's frames left. */
typedef struct {
    u8 unk0[0xC];
    s16 timer;          /* 0x0C */
} PoseJob;

extern DrawObjFull gPlayers[];
#include "game.h"
extern u16 gOptionsRoom[];

void Actor_QueueReaction(DrawObjFull *o, s32 code);
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(Job *job);

PosePoint D_006D6660[2] = {
    {{430.0f, -1800.0f, 1700.0f}, -32768, {0, 0}},
    {{3350.0f, -1200.0f, 3950.0f}, -8192, {0, 0}},
};

/* Event job: stands this machine's player at a table point (the job's third argument) with reaction 22, waits (half
   as long in room 19), then sets the event flag named by the second argument and ends.
   File 1 only. */
void Job_StandPlayerThenSetFlag(Job *job) {
    PoseJob *wait = (PoseJob *)job;
    DrawObjFull *o;
    PosePoint *at;

    switch (job->step) {
    case 0:
        at = &D_006D6660[job->args[2]];
        o = &gPlayers[gGame.playerNo];
        o->standPos[0] = at->pos[0];
        o->standPos[1] = at->pos[1];
        o->standPos[2] = at->pos[2];
        o->standHeading = at->heading;
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0x16);
        o->reactionPending = 2;
        if (gOptionsRoom[0] == 0x13) {
            wait->timer = 0x1E;
        } else {
            wait->timer = 0x3C;
        }
        job->step++;
        job->unk3 = 2;
    case 1:
        if (--wait->timer >= 0) {
            break;
        }
    case 2:
        EvFlag_PutAsOurs(job->args[1], 1);
        Job_Clear(job);
        break;
    }
}
