/* FILE 1 ONLY | game > rooms > scenario_room_tasks_f1.c */
/* Room tasks of two File 1 scenarios, and the step that moves an enemy set along its route.

   resolve_scenario_callback_pointer gives each scenario a table of tasks that its script starts by number. This file
   holds the tasks of two of them, in the game's order:
   - Below Freezing Point (table at 0x6FD720): sounds that follow a model in the room (a yaw limit, the model of kind
     16, two low parameters), a random ambient sound at a fixed spot, two sounds that depend on event flags, a sound
     at a fixed spot, and one that waits for an event flag;
   - The Hive (table at 0x6FD7C0): a sound that follows a model's height, and the same ambient sound as Below Freezing
     Point at the same spot.
   advance_enemy_set_route, which sets an enemy set up for its next walk along its route, sits at the start of the file
   because the original compiled it here; the bytes show it (it calls the door lookup with another declaration than the
   route functions in enemy_set_routes_f1.c). */

#include "common.h"
#include "enemy_set_routes_wide.h"
#include "gamedecl.h"
#include "vu0.h"
#include "scenario_room_tasks.h"

/* Below Freezing Point: the yaw limits for the three variants and the source of the ambient sound. */
s16 gBelowFreezingYawLimits[6] = { 0x2A00, 0x0D00, 0x2A00, -0x1C00, -0x2A00, -0x1C00 };
Vec3 gBelowFreezingAmbientPos = { 5527.0f, -2308.0f, 4024.0f };

PosPair gBelowFreezingSideSoundPos = {
    { { 5893.0f, -3238.0f, 9128.0f }, { 4922.0f, -3445.0f, 9125.0f } },
};

PosPair gBelowFreezingFlagSoundPos = {
    { { 4367.0f, -877.0f, 2480.0f }, { 2634.0f, -962.0f, 775.0f } },
};

Vec3 gHiveAmbientPos = {
    5527.0f, -2308.0f, 4024.0f,
};

/* match: reads the first parameter before the small number, as the original does.
   File 1 only. */
static inline f32 IdF32(f32 v) { return v; }

/* Where the model's sound comes from: its anchor matrix's position moved by the model's own position. */
#define MODEL_SOUND_POS(pos, m) \
    do { \
        flmatGetTrans(pos, (m)->anchor); \
        (pos)[0] += (m)->pos[0]; \
        (pos)[1] += (m)->pos[1]; \
        (pos)[2] += (m)->pos[2]; \
    } while (0)

/* Sets an enemy set up for its next walk along its route, toward room `to`: steps the route cursor, picks the route
   points to walk to (the first, then a jittered end point), restarts its wait and tells the other players what it is
   about to do. The set does not change room here. Answers 0 when the route has no door to `to`.
   File 1 only. */
s32 advance_enemy_set_route(EnemySet *rec, EnemySetRouteWork *place, ROUTE_TARGET_TYPE to, s8 *seq) {
    u8 edge;
    f32 pos[3];
    s8 from;
    s8 a;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec->room, to, (s8 *)&edge) < 0) {
        return 0;
    }
    advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(rec, seq);
    a = seq[rec->routeNode + 1];
    from = rec->room;
    if (a < 0) {
        a = seq[0];
    }
    place->endPoint = Enemy_PickRoutePoint(pos, to, from);
    if (place->endPoint >= 0) {
        place->nearestPoint = Route_FindNearestLinkPoint(pos, to, a, from);
        place->endPoint = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(
            pos, to, a, from, (s8)place->nearestPoint);
    }
    seed_record_route_work_timer(rec, place);
    Npc_SendRouteArrivePacket(rec, (u8)to, edge, random_number(1) & 7);
    write_record40_and_optionally_send_type39_event_candidate(rec, rec->routeNode);
    return 1;
}

/* Follows the model of the kind this job's variant names; when its yaw passes the variant's threshold (one way, then
   the other) requests a sound and waits ten frames before it can fire the other way.
   File 1 only. */
void below_freezing_play_yaw_limit_sound(ModelSoundJob *job) {
    ListedModel *m;
    f32 pos[3];
    s32 crossed;
    s32 yaw;

    switch (job->step) {
    case 0:
        for (m = D_0023BDDC; m != NULL; m = m->next) {
            if (m->active != 0 && m->kind == gYawSoundModelKinds[job->variant]) {
                break;
            }
        }
        if (m == NULL) {
            job->step = 2;
            return;
        }
        job->model = m;
        job->time = 0;
        job->flip = 0;
        job->step++;
        /* fall through */
    case 1:
        m = job->model;
        yaw = m->yaw;
        crossed = 0;
        if (job->flip == 0) {
            if (gBelowFreezingYawLimits[job->variant] < yaw) {
                crossed = 1;
            }
        } else {
            /* @bug: the limit for the other direction is read at index variant * 3 while the first is read at index
               variant. If the table is two rows of three (the layout in scenario_room_tasks.h; the values are 0x2A00,
               0x0D00, 0x2A00, 0xE400, 0xD600, 0xE400), variant 0 reads index 0 (the first row), variant 1 reads index
               3 and variant 2 reads index 6, past the end. Index variant + 3 would give each variant the second row.
               Not proven: the row order of the data at 0x6FD748 has not been checked by a second reader. */
            if (yaw < gBelowFreezingYawLimits[job->variant * 3]) {
                crossed = 1;
            }
        }
        if (crossed) {
            MODEL_SOUND_POS(pos, m);
            request_bank2_sound_remapped(pos, 0x40);
            job->time = 10;
            job->flip ^= 1;
            job->step = 2;
        }
        break;
    case 2:
        if (job->time == 0) {
            job->step = 1;
        } else {
            job->time--;
        }
        break;
    case 3:
        Task_Free(job);
        break;
    }
}

/* Every 30 frames plays one of two sounds at a fixed position.
   File 1 only. */
void below_freezing_play_ambient_sound(ModelSoundJob *job) {
    Vec3 pos = gBelowFreezingAmbientPos;

    switch (job->step) {
    case 0:
        job->time = 0;
        job->step++;
    case 1:
        if (job->time == 0) {
            if (random_number(1) & 1) {
                request_bank2_sound_remapped(&pos.x, 0x2E);
            } else {
                request_bank2_sound_remapped(&pos.x, 0x2F);
            }
            job->time = 30;
        } else {
            job->time--;
        }
        break;
    case 2:
        Task_Free(job);
        break;
    }
}

/* Follows the first model of kind 16: every 20 frames that its first parameter is not positive, requests sound 0x44 at
   the model's position (its anchor matrix moved by its own position). Ends at once when the room has no such model.
   File 1 only. */
void below_freezing_play_kind16_sound(ModelSoundJob *job) {
    ListedModel *m;
    f32 pos[3];

    switch (job->step) {
    case 0:
        for (m = D_0023BDDC; m != NULL; m = m->next) {
            if (m->active != 0 && m->kind == 0x10) {
                break;
            }
        }
        if (m == NULL) {
            job->step = 2;
            return;
        }
        job->model = m;
        job->time = 8;
        job->step++;
        /* fall through */
    case 1:
        m = job->model;
        flmatGetTrans(pos, m->anchor);
        pos[0] += m->pos[0];
        pos[1] += m->pos[1];
        pos[2] += m->pos[2];
        if (job->time == 0) {
            if (m->param[0] <= 0.0f) {
                request_bank2_sound_remapped(pos, 0x44);
                job->time = 20;
            }
        } else {
            job->time--;
        }
        break;
    case 2:
        Task_Free(job);
        break;
    }
}

/* Follows the model of the kind this job's variant names and requests one of two sounds from it when either of its
   second and third parameters is at or below the small positive number; a start in one room turns variant 1 into 2.
   File 1 only. */
void below_freezing_play_low_param_sound(ModelSoundJob *job) {
    ModelKinds kinds = *(ModelKinds *)gLowParamSoundModelKinds;
    ListedModel *m;
    f32 pos[3];

    switch (job->step) {
    case 0:
        if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x11 && job->variant == 1) {
            job->variant = 2;
        }
        for (m = D_0023BDDC; m != NULL; m = m->next) {
            if (m->active != 0 && m->kind == kinds.kind[job->variant]) {
                break;
            }
        }
        if (m == NULL) {
            job->step = 2;
            return;
        }
        job->model = m;
        job->time = 8;
        job->step++;
        /* fall through */
    case 1:
        m = job->model;
        MODEL_SOUND_POS(pos, m);
        if (job->time == 0) {
            if (IdF32(m->param[1]) <= D_00239DC0 || m->param[2] <= D_00239DC0) {
                request_bank2_sound_remapped(pos, 0x39 + (random_number(1) & 1));
                job->time = 4;
            }
        } else {
            job->time--;
        }
        break;
    case 2:
        Task_Free(job);
        break;
    }
}

/* Task step: plays sound 0x49 when event flag 0x40000 is set; otherwise, for variant 1, reserves room sound 0x47 at a
   fixed spot. For variant 2 it also reserves room sound 0x68 at a second spot when event flag 0x80000 of word 16 is
   set. Then it ends. (What the sounds are is not known.)
   File 1 only. */
void below_freezing_play_flag_sounds(ModelSoundJob *job) {
    PosPair pos = gBelowFreezingFlagSoundPos;

    if (gEventFlags[0] & 0x40000) {
        request_bank2_sound_remapped(NULL, 0x49);
    } else if (job->variant == 1) {
        reserve_room_sound_record(0x47, 0, 0, &pos.v[0].x);
    }
    if (job->variant == 2) {
        if (gEventFlags[16] & 0x80000) {
            reserve_room_sound_record(0x68, 0, 0, &pos.v[1].x);
        }
    }
    Task_Free(job);
}

/* Task step: plays sound 8 of bank 1 at a fixed position and ends the task.
   File 1 only. */
void below_freezing_play_fixed_sound(void *task) {
    Vec3 p = gBelowFreezingFixedSoundPos;

    request_bank1_sound_at_pos(&p.x, 8);
    Task_Free(task);
}

/* Reserves a room sound record at the fixed spot of the side the job's variant names (0 or 1), with that side's sound
   number, and ends the task.
   File 1 only. */
void below_freezing_reserve_side_sound(ModelSoundJob *job) {
    PosPair pos = gBelowFreezingSideSoundPos;
    IdPair ids = gBelowFreezingSideSoundIds;

    reserve_room_sound_record(ids.id[job->variant], 0, 0, &pos.v[job->variant].x);
    Task_Free(job);
}

/* Task step: waits for flag 0x100000 and then plays sound 0x20 of bank 1 and ends the task.
   File 1 only. */
void below_freezing_wait_for_event_sound(void *task) {
    if (gEventFlags[0] & 0x100000) {
        request_bank1_sound_no_owner(NULL, 0x20);
        Task_Free(task);
    }
}

/* Follows the model of the kind this job's variant names and requests one of two sounds from it: for variant 0 when
   its third parameter sits between the small negative number and minus a half, otherwise when its height falls below
   -799.
   File 1 only.
 */
void hive_play_height_sound(ModelSoundJob *job) {
    ListedModel *m;
    f32 pos[3];

    switch (job->step) {
    case 0:
        for (m = D_0023BDDC; m != NULL; m = m->next) {
            if (m->active != 0 && m->kind == gHeightSoundModelKinds[job->variant]) {
                break;
            }
        }
        if (m == NULL) {
            job->step = 2;
            return;
        }
        job->model = m;
        job->time = 0;
        job->step++;
        /* fall through */
    case 1:
        m = job->model;
        MODEL_SOUND_POS(pos, m);
        if (job->time == 0) {
            if (job->variant != 0) {
                if (pos[1] < (f32)-799) {
                    if (random_number(1) & 1) {
                        request_bank2_sound_remapped(pos, 0x2E);
                    } else {
                        request_bank2_sound_remapped(pos, 0x2F);
                    }
                    job->time = 30;
                }
            } else if (m->param[2] < -0.5f && !(m->param[2] <= D_00239DBC)) {
                if (random_number(1) & 1) {
                    request_bank2_sound_remapped(pos, 0x2E);
                } else {
                    request_bank2_sound_remapped(pos, 0x2F);
                }
                job->time = 10;
            }
        } else {
            job->time--;
        }
        break;
    case 2:
        Task_Free(job);
        break;
    }
}

/* Every 30 frames plays one of two sounds at a second fixed position.
   File 1 only. */
void hive_play_ambient_sound(ModelSoundJob *job) {
    Vec3 pos = gHiveAmbientPos;

    switch (job->step) {
    case 0:
        job->time = 0;
        job->step++;
    case 1:
        if (job->time == 0) {
            if (random_number(1) & 1) {
                request_bank2_sound_remapped(&pos.x, 0x2E);
            } else {
                request_bank2_sound_remapped(&pos.x, 0x2F);
            }
            job->time = 30;
        } else {
            job->time--;
        }
        break;
    case 2:
        Task_Free(job);
        break;
    }
}

Vec3 gBelowFreezingFixedSoundPos = { 2710.0f, -2890.0f, 2030.0f };
