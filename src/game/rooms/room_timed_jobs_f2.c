// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > room_timed_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's jobs that repeat or wait: sounds by turns or by chance, things of the room shown again, a player sent
   through a door, an effect that comes back while its flags are set. */

#include "common.h"
#include "room_timed_jobs_f2.h"

const Vec3 D_0074FD50 = {
    3391.0f,
    75.0f,
    7891.0f,
};

/* Whether event flag n is set.
   File 2 only. */
static inline u32 EvFlag_Test(s32 n) {
    u32 word = gEventFlags[(u32)n >> 5];

    return word & (1 << (n & 0x1F));
}

/* Shows five pairs of the room's models again, a pair every 15 frames, then ends the job. Ends at once when the player
   is busy.
   File 2 only. */
void Job_ShowFiveModelPairs(Job *job) {
    if (test_selected_player_BA0_mask20000()) {
        job->step = 2;
    } else {
        gGame.unkB9 = 3;
    }
    switch (job->step) {
    case 0:
        job->step = 1;
        job->unkC = 15;
        job->round = 0;
    case 1:
        if (--job->unkC < 0) {
            job->unkC = 15;
            if (job->round < 5) {
                D_475080[resolve_resource_byte_id_table32(job->round + 1)] &= 0x7F;
                D_475080[resolve_resource_byte_id_table32(job->round + 6)] &= 0x7F;
                job->round++;
            } else {
                job->step = 2;
            }
        }
        break;
    case 2:
        Job_Clear(job);
        break;
    }
}

/* Plays sound 0x68 or 0x69 by chance, twice, 32 frames apart, then sound 0x6A, and ends the job. A player who is out
   ends it at once.
   File 2 only. */
void Job_PlayTwoChanceSounds(Job *job) {
    TwoSounds sounds = D_0024A420;

    if (((ActorF2 *)&gPlayers[job->player])->unkBB4 != 0) {
        Job_Clear(job);
        return;
    }
    switch (job->step) {
    case 0:
        job->step++;
        job->unkC = 0;
        job->round = 0;
        break;
    case 1:
        if (--job->unkC <= 0) {
            job->unkC = 32;
            request_bank2_sound_remapped(0, sounds.id[random_number(1) & 1]);
            if (++job->round >= 2) {
                job->step++;
                job->unkC = 12;
            }
        }
        break;
    case 2:
        if (--job->unkC > 0) {
            break;
        }
        job->step++;
        request_bank2_sound_remapped(0, 0x6A);
    case 3:
        Job_Clear(job);
        break;
    }
}

/* Plays sounds 0x6D and 0x6E by turns, 150 and 900 frames apart. A player who is out ends the job.
   @bug: the place is copied only in the first step, so every later sound gets whatever is on the stack.
   File 2 only. */
void Job_AlternateTwoSounds(Job *job) {
    Vec3 at = D_0074FD50;
    Vec3 pos;

    if (((ActorF2 *)&gPlayers[job->player])->unkBB4 != 0) {
        Job_Clear(job);
        return;
    }
    switch (job->step) {
    case 0:
        job->step++;
        job->unkC = 0;
        job->round = 0;
        pos = at;
        request_bank2_sound_remapped(&pos, 0x6D);
        break;
    case 1:
        if (--job->unkC <= 0) {
            if (job->round != 0) {
                job->unkC = 900;
                job->round = 0;
                request_bank2_sound_remapped(&pos, 0x6E);
            } else {
                job->unkC = 150;
                job->round = 1;
                request_bank2_sound_remapped(&pos, 0x6D);
            }
        }
        break;
    case 2:
        Job_Clear(job);
        break;
    }
}

/* After 150 frames with the camera held, sends our player through the room's door 0 to the place the job names.
   File 2 only. */
void Job_SendPlayerThroughDoor(Job *job) {
    s32 *args = job->args;
    Zone *zone;

    switch (job->step) {
    case 0:
        job->unkC = 150;
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0x28);
        publish_selected_notification_ID_duration_and_active_record_candidate(args[1], 0xFFFE);
        close_status_menu();
        job->step++;
    case 1:
        if (--job->unkC <= 0) {
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
            zone = (Zone *)find_linked_interaction_proxy_kind_one_by_id_candidate(0);
            zone->unk44 = args[0];
            zone->unk48 = gGame.playerNo;
            zone->who = &gPlayers[gGame.playerNo];
            zone->unk3E = zone->unk31;
            dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(zone);
            job->step++;
        }
        break;
    case 2:
        break;
    }
}

/* While the job's event flag and world flag are both set, starts effect 6 at our player every args[2] frames; ends when
   no effect can be made.
   File 2 only. */
void Job_RepeatEffectWhileFlags(Job *job) {
    DrawObjFull *o = &gPlayers[gGame.playerNo];
    f32 m[16];
    s16 *e;
    s32 who;

    switch (job->step) {
    case 0:
        job->unkC = 0;
        job->step = 1;
    case 1:
        who = is_session_offline() == 1 ? job->player : 0;
        if (EvFlag_Test(job->args[0]) &&
            (D_0048AC10.flagBanks[who][(u32)job->args[1] >> 5] & (1 << (job->args[1] & 0x1F)))) {
            if (job->unkC <= 0) {
                job->unkC = job->args[2];
                flmatInit(m);
                e = (s16 *)Shot_CreateAt(0, m, o->pos, 6);
                if (e != NULL) {
                    e[6] = 5;
                } else {
                    job->step = 2;
                }
            }
            job->unkC--;
        }
        break;
    default:
        Job_Clear(job);
        break;
    }
}

/* Sets the job's flag when a player in action 1, step 0x2C stands in the zone of kind 0xC with the job's number.
   File 2 only. */
void Job_SetFlagIfPlayerInZone(Job *job) {
    Zone *z;
    s32 i;

    if (gFreeZoneCount != 0x80) {
        for (z = gZoneList; z != NULL; z = z->next) {
            if (z->kind == 0xC && z->u.id == 0 && z->unk44 == job->args[0]) {
                break;
            }
        }
        for (i = 0; i < 4; i++) {
            if (gPlayers[i].act[0] == 1 && gPlayers[i].act[1] == 0x2C) {
                if (Zone_Contains(z, gPlayers[i].pos) == 1) {
                    D_0048AC10.flagBanks[0][(u32)job->args[1] >> 5] |= 1 << (job->args[1] & 0x1F);
                }
            }
        }
    }
}
