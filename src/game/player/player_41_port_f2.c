/* FILE 2 ONLY | game > player > player_41_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2: online pose checks and the slide to a sent place, two character helpers (apply pushes, look ahead for a
   wall), an End of the Road room task, and two room-script job steps. Distances are in game units; frames are 30 a
   second.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "actor_f2.h"
#include "thing.h"
#include "job.h"
#include "options.h"
#include "vu0.h"
#include "game_types.h"
#include "actor_step.h"
#include "prompt_wait_step.h"
#include "game_player_f2_decls.h"
#include "engine_drawing_decls.h"
#include "player_41_f2_decls.h"

void activate_actor_animation_track_banks(ActorF2 *o);
s8 tick_actor_animation_tracks_candidate(ActorF2 *o, f32 speed);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorF2 *o, s32 id);

/* The scissortail's movement step 12 in File 2 (entry 12 of its step list, D_0071F680): online, it slides to the
   place and facing another player's machine sent, so every machine shows it in the same spot. Piece 0 splits the move
   and the turn into 20 equal parts (20 frames, two thirds of a second at 30 a second) and starts one of its two
   sliding animations (animation 9 of its set when byte unkCE2 is set, else 8; what picks between them is not known
   yet). Piece 1 plays the animation and moves and turns one part a frame; after the last part it stands exactly on
   the sent place and facing and takes back the action, step and timers it had before. Runs every frame while the
   slide lasts.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Enemy_SlideToSavedPos(ActorF2 *o) {
    /* for this frame: walls do not stop it and nothing can hit it */
    o->moveFlags = 5;
    o->unkC9E = 1; /* set every frame of the slide (what it does is not known yet) */
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkCD4 = 0x14;
        o->unkCC8[0] /= o->unkCD4;
        o->unkCC8[1] /= o->unkCD4;
        o->unkCC8[2] /= o->unkCD4;
        o->unkCD8 /= o->unkCD4;
        if (o->unkCE2 != 0) {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 9);
            activate_actor_animation_track_banks(o);
        } else {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_003404F0(o->pos, o->unkCC8, o->pos);
        o->rot[1] = o->rot[1] + o->unkCD8;
        if (--o->unkCD4 <= 0) {
            *(Vec3 *)o->pos = *(Vec3 *)o->unkCBC;
            o->rot[1] = o->unkCD6;
            o->act[0] = o->unkCDA[0];
            o->act[1] = o->unkCDA[1];
            o->act[2] = o->unkCDA[2];
            o->act[3] = o->unkCDA[3];
            o->timer0 = o->unkCDE;
            o->timer1 = o->unkCE0;
        }
        break;
    }
}
#endif

/* Online: answers 1 when a monster of enemy type 18 or 64 (neither identified yet) may slide to the place another
   player's machine sent for it, else 0. This is their entry in the list of such checks by enemy type
   (gEnemyPoseChecks). It may only when the action it was sent in is 1 (its normal moves) and the step is one of 0,
   1, 3, 5, 6, 8, 9, 11, 12 or 13 (what each step is for these monsters is not known yet). It then works out the move
   and the turn to that place, and says yes when the place is more than 10 and under 500 game units away. Runs when
   such a monster's news arrives (through the type's entry, by common_update.c).

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_0065B580(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 3:
        case 5:
        case 6:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
            Vec3_Sub(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                v->unkCCA = 0;
                r = 1;
            }
            break;
        }
    }
    return r;
}
#endif

/* Moves a character by the pushes waiting for it this frame and clears them. There are two: one along the way the
   character faces (pushLocal, such as a step forward) and one in the room's own directions (pushWorld, such as being
   shoved). It works out the character's turn from its three angles (in action 2 with the other of the game's two
   ways of doing that; why is not known yet), turns the facing push by it, adds both to the character's place, and
   puts the new place into the character's matrix (the table of numbers that places and turns its model). Its callers
   are not in C yet, so when it runs is not shown here.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Actor_ApplyPush(DrawObjFull *o) {
    f32 moved[3];
    Mat44 *m = (Mat44 *)o->unk50;

    flmatInit(m->m[0]);
    if (o->act[0] == 2) {
        Mtx_RotAngles(o->rot[0], o->rot[1], o->rot[2], m);
    } else {
        Actor_BuildRotationFromTurns(o->rot[0], o->rot[1], o->rot[2], m);
    }
    flvecApplyMat33(moved, o->pushLocal, m->m[0]);
    o->pos[0] += moved[0] + o->pushWorld[0];
    o->pos[1] += moved[1] + o->pushWorld[1];
    o->pos[2] += moved[2] + o->pushWorld[2];
    o->pushLocal[0] = o->pushLocal[1] = o->pushLocal[2] = 0;
    o->pushWorld[0] = o->pushWorld[1] = o->pushWorld[2] = 0.0f;
    m->m[3][0] = o->pos[0];
    m->m[3][1] = o->pos[1];
    m->m[3][2] = o->pos[2];
}
#endif

/* Looks ahead of a character for a wall: draws an invisible line `length` game units long from where it stands, tilted
   up or down as the character is (its pitch) and turned the way it faces plus yawOffset (0x10000 is a full turn),
   and tests it against the room's walls (the collision kinds 0x20FFFF picks). Out: 1 when the line hits a wall, with
   the way the wall faces in `normal` and the point hit in `hit`; else 0. Its callers are not in C yet, so when it
   runs is not shown here.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Actor_ProbeForward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length) {
    s32 kind;
    f32 point[3];
    f32 forward[3];
    f32 end[3];
    Mat44 m;
    s16 pitch = o->rot[0];
    s16 yaw = o->rot[1] + yawOffset;

    forward[2] = length;
    forward[1] = 0;
    forward[0] = 0;
    flmatInit(m.m[0]);
    Mtx_RotAngles((s16)pitch, (s16)yaw, 0, &m);
    flvecApplyMat33(end, forward, m.m[0]);
    func_003404F0(end, end, o->pos);
    if (Grid_ShortenSegment(o->pos, end, point,
            forward, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)forward;
        *(Vec3 *)hit = *(Vec3 *)point;
        return 1;
    }
    return 0;
}
#endif

/* A room task in End of the Road (entry 2 of that scenario's task list, D_0074ECF0): lowers one of the room's effects
   (a model drawn as an effect; which one is not known yet) into the floor. After `delay` frames (30 a second) it
   finds the effect of kind `id` and moves it down by 200/60 game units a frame (D_24923C holds -200 / 60) for 61
   frames, about 2 seconds, so it ends 200 game units down; then the task ends. A delay of 0xFF (255) puts the effect
   at once at height -200 game units, already lowered, and ends.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006F7F80(void *task) {
    SinkTask *t = task;
    Obj250L *fx;

    if (t->delay == 0xFF) {
        fx = Effect_FindByKind(t->id);
        if (fx != NULL) {
            fx->pos.y = fx->ofs[1] = -200.0f;
        }
        Task_Free(t);
        return;
    }
    if (t->state == 0) {
        if (t->delay != 0) {
            t->delay--;
            return;
        }
        t->state = 1;
        t->timer = 60;
        t->speed = D_24923C;
        t->fx = Effect_FindByKind(t->id);
    }
    if (t->fx != NULL) {
        t->fx->pos.y += t->speed;
    }
    if (--t->timer < 0) {
        Task_Free(t);
    }
}
#endif

/* A room-script job step (a job is one running task of a room script) that waits on a character. When the character
   has flag 0x40 (what sets it is not known yet), the game-wide byte D_0048BF50 is 0, and the character is a player or
   is a computer partner already in the room the game goes to next (gOptions.nextRoom), the job moves on to the step it
   saved for later (unk3) and sets that saved step to 3. Otherwise it clears the job's two player flags (whose numbers
   are its first two settings) for this player and the job ends. Runs once a frame from the job's step list while the
   job waits.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Job_WaitForActor(Job *j, DrawObjFull *a) {
    if ((a->isNpc == 0 || a->room == gOptions.nextRoom) && D_0048BF50[0] == 0 && (a->flags & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 3;
        return;
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}
#endif

/* A room-script job that raises an event flag once enough time has passed in the scenario. The player sees nothing
   directly; the room script can read the flag later. Runs once, as one of the jobs a room script starts for a player,
   and ends at once.
   In: j, the job, with the player it is for and the number of the flag to raise (its first setting). Out: nothing.
   The time is the room script's counter 0 (gScriptCounters[0]; the unit is whatever the script counts in, which is
   not shown here). The table D_0074FD60 gives the time to reach: one row for offline and one for online, one time in
   each for each of the four difficulties. A computer-run partner never gets the flag.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006FCFF0(Job *j) {
    Times8 t = D_0074FD60; /* a copy of the table of times */
    DrawObjFull *p = &gPlayers[j->player]; /* the player the job is for */

    /* A computer-run partner: end the job, no flag. */
    if (p->isNpc != 0) {
        Job_Clear(j);
        return;
    }
    /* Row 0 when offline, row 1 when online; the column is the difficulty (0 to 3). If the counter has reached that
       time, raise the flag as this player's. */
    if (t.v[is_session_offline() != 1][gGame.difficulty % 4] <= gScriptCounters[0]) {
        PlayerFlag_Put(j->args[0], 1, j->player);
    }
    Job_Clear(j); /* either way the job is done */
}
#endif

/* Online: answers 1 when a monster of enemy type 44 (not identified yet) may slide to the place another player's
   machine sent for it, else 0 (its entry in gEnemyPoseChecks). The same test as for types 18 and 64 just above: the
   action it was sent in must be 1 and the step one of 0 to 5 or 7, and the place more than 10 and under 500 game units
   away. Runs when such a monster's news arrives (common_update.c).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Enemy_IsNearSavedPlaceB(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            Vec3_Sub(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                v->unkCCA = 0;
                r = 1;
            }
            break;
        }
    }
    return r;
}
#endif

/* Fades the first effect of each of eleven kinds in or out over half a second, or at once, and frees itself when all
   are done.
   Runs as entry 0 of the table that resolve_scenario_callback_pointer reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Task_FadeKindEffects(FadeJob *job) {
    FadedEffect **list = (FadedEffect **)job->effects;
    FadedEffect *e;
    f32 *alpha;
    s32 i;
    s32 full;

    switch (job->step) {
    case 0:
        job->step = 1;
        job->timer = 30;
        job->fade = -0.06666667f;
        if (job->atOnce == 1) {
            job->timer = 0;
            job->fade = -1.0f;
        }
        if (job->fadeIn == 1) {
            job->fade = -job->fade;
        }
        for (i = 0; i < 11; i++) {
            list[i] = (FadedEffect *)Effect_FindByKind(i);
        }
    case 1:
        full = 0;
        for (i = 0; i < 11; i++) {
            e = list[i];
            if (e != NULL) {
                if ((1 << i) & 0x61E) {
                    e->unk214 = 1.0f;
                }
                alpha = &e->alpha;
                e->alpha += job->fade;
                if (*alpha < 0.0f) {
                    *alpha = 0.0f;
                    full--;
                }
                if (*alpha > 1.0f) {
                    *alpha = 1.0f;
                    full++;
                }
            }
        }
        if (--job->timer < 0 || full * full == 121) {
            Task_Free(job);
        }
        break;
    }
}
