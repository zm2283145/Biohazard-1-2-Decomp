// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > room_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's jobs that room scripts start: showing a file just found, chance sounds, putting a character on its spot, and
   the steps that end once an event flag is set. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "room_jobs_f2.h"

void InteractionJob_BeginAtStep1();
void InteractionJob_ClaimItemSlot();
void InteractionJob_ResumeOrCancel();
void InteractionJob_WaitForClaim();
void Job_PlaceCharacterAtStandPoint();
void func_00590010();

s32 (*D_007188F0[8])(Job *job, Character *o) = {
    (s32 (*)(Job *job, Character *o))InteractionJob_BeginAtStep1,
    (s32 (*)(Job *job, Character *o))InteractionJob_ClaimItemSlot,
    (s32 (*)(Job *job, Character *o))Job_PlaceCharacterAtStandPoint,
    (s32 (*)(Job *job, Character *o))func_00590010,
    (s32 (*)(Job *job, Character *o))InteractionJob_WaitForClaim,
    (s32 (*)(Job *job, Character *o))InteractionJob_ResumeOrCancel,
    NULL,
    NULL,
};

const ThreeSpots D_00750E60 = {
    {{2790.0f, -2600.0f, 1480.0f}, {2840.0f, -2600.0f, 1680.0f}, {2870.0f, -2725.0f, 1953.0f}},
};

StandSpot D_00750FB0[2] = {
    {29, 48, -32768, {10100.0f, 1100.0f, 10720.0f}, 200.0f},
    {29, 49, 0, {10100.0f, 1100.0f, 10500.0f}, 200.0f},
};

s32 D_00751010[12] = {
    0, 1, 2, 3, 4, 5, 9, 6, 7, 8, 0, 0,
};

u32 D_00751040[12] = {
    0x00000000U, 0x00000001U, 0x00000002U, 0x00000003U, 0x00000004U, 0x00000005U,
    0x00000006U, 0x00000007U, 0x00000008U, 0x00000009U, 0x00000000U, 0x00000000U,
};

f32 D_0074E100[8][3] = {
    { 15042.0f, 80.0f, 14231.0f },
    { 11648.0f, 0.0f, 11116.0f },
    { 5470.0f, 0.0f, 9379.0f },
    { 5286.0f, 150.0f, 6558.0f },
    { 0.0f, 0.0f, 4.066824f },
    { 1.3e-44f, 7.55309f, 1.8e-44f },
    { 50.53052f, 5.6e-44f, 51.61214f },
    { 5.9e-44f, 50.0f, 6.3e-44f },
};

/* Starts the task that runs func_0070AE60, with the picture the job names, then ends the job and lets our player go on
   (reaction 0).
   File 2 only. */
void Job_StartCallbackAndRelease(Job *job) {
    s32 *args = job->args;
    PictureTask *task;

    switch (job->step) {
    case 0:
        break;
    default:
        return;
    }
    if ((task = create_callback_task(job, func_0070AE60)) != NULL) {
        task->picture = resolve_resource_byte_id_table32(args[3]);
    }
    Job_Clear(job);
    Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
}

/* Runs the handler of the job's step; when its player has flag 0x04000000 or is in motion kind 0x16 or 0x3B, the thing
   it claimed is given back and it goes to step 4 first.
   File 2 only. */
void Job_RunClaimSteps(Job *job) {
    ActorF2 *o = (ActorF2 *)&gPlayers[job->player];
    ActorF2 *player = o;

    if ((o->unkBB8 & 0x04000000) || player->motionKind == 0x16 || player->motionKind == 0x3B) {
        request_or_release_timed_claim_slot_using_local_session_owner(job->args[2], 0, 0);
        Actor_QueueReaction((DrawObjFull *)player, 0);
        job->step = 4;
        job->unkC = 0;
    }
    if (o->unkBB4 == 0) {
        gGame.unkB9 = 3;
    } else {
        gGame.unkB9 = 2;
    }
    D_007188F0[job->step](job, (DrawObjFull *)player);
}

/* Shows the file our player has just found and marks it found: the player waits (reaction 5), then goes on.
   File 2 only. */
void Job_ShowObtainedFile(Job *job) {
    s32 *args = job->args;
    DrawObjFull *o;

    set_callback_cancel_phase(job, 2, 1);
    if (gGame.unkBD != 0) {
        job->step = 2;
    }
    o = &gPlayers[gGame.playerNo];
    switch (job->step) {
    case 0:
        Actor_QueueReaction(o, 5);
        job->step = 1;
        break;
    case 1:
        show_obtained_file(args[0]);
        FlagBank_Set(args[0]);
        job->step = 2;
    case 2:
        Actor_QueueReaction(o, 0);
        Job_Clear(job);
        break;
    }
}

/* One chance in args[4]: sets the job's player flag and plays its sound at its place. Then ends the job.
   File 2 only. */
void Job_RollSoundAndFlag(Job *job) {
    s32 *args = job->args;

    switch (job->step) {
    case 0:
        if ((s16)(random_number(1) % (u32)args[4]) == 1) {
            job->step++;
            PlayerFlag_Put(args[0], 1, job->player);
            request_bank2_sound_remapped(D_0074E100[args[1]], args[2]);
            return;
        }
        job->step++;
        break;
    case 1:
        Job_Clear(job);
        break;
    }
}

/* Calls Shot_CreateAt with effect 5 at three set places, then ends the job.
   File 2 only. */
void Job_StartThreeEffects(Job *job) {
    ThreeSpots spots = D_00750E60;
    f32 m[16];
    s32 i;

    flmatInit(m);
    for (i = 0; i < 3; i++) {
        Shot_CreateAt(0, m, &spots.pos[i], 5);
    }
    Job_Clear(job);
}

/* Turns a part of the room about the upright axis by its timer, and leaves it where the room has it.
   File 2 only. */
void RoomPart_TurnByTimer(TurningPart *part) {
    f32 turn = 1.570796f;
    f32 *room;

    if (part->flags & 0x80) {
        turn = -turn;
    }
    room = D_00470090.mtx[part->part];
    flmatInit(part->mtx);
    flmatSetYXZ33(part->mtx, 0.0f, turn * (f32)part->timer / 10.0f, 0.0f);
    flmatMul33_2(part->mtx, room);
    part->mtx[12] = room[12];
    part->mtx[13] = room[13];
    part->mtx[14] = room[14];
    part->mtx[15] = room[15];
}

/* Gives the character the place and heading that the list has for this scenario and the job's number, and has it walk
   there (reaction 0x18). Once per job.
   File 2 only. */
void Job_SendToListedSpot(Job *job, ActorF2 *o) {
    u16 i;

    if (job->markerSet == 0) {
        job->markerSet = 1;
        for (i = 0; D_00750FB0[i].scenario >= 0; i++) {
            if (gOptions.scenario == D_00750FB0[i].scenario && job->args[0] == D_00750FB0[i].id) {
                *(Vec3 *)o->standPos = D_00750FB0[i].pos;
                o->standHeading = D_00750FB0[i].heading;
                o->walkOn = D_00750FB0[i].walkOn;
                Actor_QueueReaction((DrawObjFull *)o, 0x18);
                return;
            }
        }
    }
}

/* Runs the first of ten steps whose event flag is not set yet, and sets the flag once Job_CheckGuideStep says it is
   done.
   File 2 only. */
void Job_RunFirstUnsetStep(Job *job) {
    u32 i;

    for (i = 1; i < 11; i++) {
        u32 flag = D_00751040[D_00751010[i]];
        if (!(D_0048AC10.flagBanks[6][flag >> 5] & (1 << (flag & 0x1F)))) {
            if (Job_CheckGuideStep(job, D_00751010[i])) {
                EvFlag_PutAsOurs(D_00751040[D_00751010[i]], 1);
            }
            break;
        }
    }
}
