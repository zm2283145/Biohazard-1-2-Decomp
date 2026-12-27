/* PAL FILE 1 ONLY | regional > game > claim_jobs_pal.c */
/* Room jobs that SLES_515.89 has and the Japanese File 1 does not.

   The PAL disc of File 1 was built from later code than the Japanese one. File 2 has these jobs
   (src/game/rooms/room_jobs_f2.c and src/game/not_sorted_yet/not_sorted_yet_30_f2.c), under the names used here;
   the offsets and flags are this disc's. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "job.h"

extern DrawObjFull gPlayers[];
extern void (*gClaimJobSteps[])(Job *job, DrawObjFull *player);

/* Where a character stands for a claim job, by whether the job's first argument is 10. */
extern Vec3 gStandPoints[];
extern s16 gStandHeadings[][1];
extern u8 gStandReactions[][2];

void request_or_release_timed_claim_slot_using_local_session_owner(s32 slot, s32 a, s32 b);
void Actor_QueueReaction(DrawObjFull *o, s32 reaction);

/* Runs the handler of the job's step; when its player has status flag 0x20000 or is in motion kind 0x16 or 0x3B, the
   thing it claimed is given back and it goes to step 4 first.
   PAL File 1 only (File 2 has the same function). */
void Job_RunClaimSteps(Job *job) {
    DrawObjFull *o = &gPlayers[job->player];
    DrawObjFull *player = o;

    if ((o->status & 0x20000) || player->motionKind == 0x16 || player->motionKind == 0x3B) {
        request_or_release_timed_claim_slot_using_local_session_owner(job->args[2], 0, 0);
        Actor_QueueReaction(player, 0);
        job->step = 4;
        job->unkC = 0;
    }
    if (o->isNpc == 0) {
        gGame.unkB9 = 3;
    } else {
        gGame.unkB9 = 2;
    }
    gClaimJobSteps[job->step](job, player);
}

/* A job that, once, gives the character the place to stand and the heading of its entry in the table (entry 0 when
   the job's first argument is 10, or else entry 1), and then sends the character's reaction for that entry.
   PAL File 1 only (File 2 has the same function, with a table entry for each argument). */
void Job_PlaceCharacterAtStandPoint(Job *j, DrawObjFull *who) {
    if ((s8)j->unk5 == 0) {
        s32 n = j->args[0] != 10;

        j->unk5 = 1;
        *(Vec3 *)who->standPos = gStandPoints[n];
        who->standHeading = gStandHeadings[n][0];
        Actor_QueueReaction(who, gStandReactions[n][0]);
    }
}
