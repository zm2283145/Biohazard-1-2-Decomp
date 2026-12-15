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

extern DrawObjFull D_00476DD0[];
#include "game.h"
extern PosePoint D_006D6660[];
extern u16 D_003065AC[];

void publish_actor_pending_interaction_code_candidate(DrawObjFull *o, s32 code);
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(Job *job);

/* Event job: stands our player at point args[2] of D_006D6660 with reaction 0x16, waits (half as long in room 0x13),
   then sets the event flag args[1]. */
void tick_selected_player_target_pose_then_room_dependent_countdown_candidate(Job *job) {
    PoseJob *wait = (PoseJob *)job;
    DrawObjFull *o;
    PosePoint *at;

    switch (job->step) {
    case 0:
        at = &D_006D6660[job->args[2]];
        o = &D_00476DD0[D_0048BF60.unk1D];
        o->unkABC[0] = at->pos[0];
        o->unkABC[1] = at->pos[1];
        o->unkABC[2] = at->pos[2];
        o->unkAC8 = at->heading;
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF60.unk1D], 0x16);
        o->unkAD4 = 2;
        if (D_003065AC[0] == 0x13) {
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
