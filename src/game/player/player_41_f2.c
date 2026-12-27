/* FILE 2 ONLY | game > player > player_41_f2.c */
/* Player. */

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

void func_003404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(ActorF2 *o);
s8 tick_actor_animation_tracks_candidate(ActorF2 *o, f32 speed);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorF2 *o, s32 id);

void Vec3_Sub();

/* The action, position and heading the actor saved, as thing.h names them for File 1 (0x18 lower there). */
typedef struct {
    u8 pad0[0xCBC];
    Vec3 unkCA4;        /* 0xCBC: the position to restore */
    Vec3 unkCB0;        /* 0xCC8: the way to it */
    u8 padCD4[2];
    s16 unkCBE;         /* 0xCD6: the heading to restore */
    s16 unkCC0;         /* 0xCD8: the turn to it */
    u8 unkCC2[4];       /* 0xCDA: the saved action, its step and sub-steps */
    u8 padCDE[4];
    u8 unkCCA;          /* 0xCE2: which of two ranges it is in */
} SavedPlace;
void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Actor_BuildRotationFromTurns();
s32 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void func_3404F0(f32 *out, f32 *a, f32 *b);

extern u8 D_0048BF50[];
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(Job *j);

/* Moves the actor to its saved position and heading over 20 frames, playing motion 9 (far) or 8 (near), then puts its
   saved action back.
   File 2 only. */
void func_0062B5F0(ActorF2 *o) {
    o->moveFlags = 5;
    o->unkC9E = 1;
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

/* When the actor's saved action is 1 and its step one of those listed, works out the way and the turn back to the
   saved position; returns 1 when it is between 10 and 500 units away.
   File 2 only. */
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

/* Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder unless its first state byte is 2), moves the position by the local delta turned by the matrix plus the world delta, clears both deltas and writes the new position into the matrix.
   File 2 only. */
void func_006F77F0(DrawObjFull *o) {
    f32 moved[3];
    Mat44 *m = (Mat44 *)o->unk50;

    flmatInit(m->m[0]);
    if (o->act[0] == 2) {
        Mtx_RotAngles(o->unk90, o->unk92, o->unk94, m);
    } else {
        Actor_BuildRotationFromTurns(o->unk90, o->unk92, o->unk94, m);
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

/* Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus yawOffset, against the room; when it hits, returns 1 with the surface normal in `normal` and the hit point in `hit`.
   File 2 only. */
s32 func_006F78F0(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length) {
    s32 kind;
    f32 point[3];
    f32 forward[3];
    f32 end[3];
    Mat44 m;
    s16 pitch = o->unk90;
    s16 yaw = o->unk92 + yawOffset;

    forward[2] = length;
    forward[1] = 0;
    forward[0] = 0;
    flmatInit(m.m[0]);
    Mtx_RotAngles((s16)pitch, (s16)yaw, 0, &m);
    flvecApplyMat33(end, forward, m.m[0]);
    func_3404F0(end, end, o->pos);
    if (Grid_ShortenSegment(o->pos, end, point,
            forward, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)forward;
        *(Vec3 *)hit = *(Vec3 *)point;
        return 1;
    }
    return 0;
}

/* Job: goes on to state 3, keeping the state it was in as its step, while the character has flag 0x40 of unkBA4 (a
   partner also has to be in room unk22); otherwise clears its two player flags and ends.
   File 2 only. */
void func_006FC230(Job *j, DrawObjFull *a) {
    if ((a->isNpc == 0 || a->room == gOptions.nextRoom) && D_0048BF50[0] == 0 && (a->flags & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 3;
        return;
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* When the actor's saved action is 1 and its step one of those listed, works out the way and the turn back to the
   saved position; returns 1 when it is between 10 and 500 units away.
   File 2 only. */
s32 func_007100D0(Thing *t) {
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

typedef struct {
    s16 v[2][4];
} Times8;
typedef struct {
    u8 pad0[4];
    u8 id;
    u8 delay;
    u8 pad6[2];
    u8 state;
    u8 pad9[0xC - 0x9];
    s16 timer;
    u8 padE[0x24 - 0xE];
    Obj250L *fx;
    u8 pad28[0x74 - 0x28];
    f32 speed;
} SinkTask;
extern Times8 D_0074FD60;

extern f32 D_24923C;
extern DrawObjFull gPlayers[];
s32 Task_Free(void *t);
Obj250L *func_005ABAA0(u8 id);
extern s32 gScriptCounters[];
s32 is_session_offline(void);

/* A task that sinks an effect: after `delay` frames it finds the effect of kind `id` and moves it down by -200 / 60 a
   frame for 60 frames, then ends. A delay of 0xFF puts the effect at -200 at once and ends.
   File 2 only. */
void func_006F7F80(void *task) {
    SinkTask *t = task;
    Obj250L *fx;

    if (t->delay == 0xFF) {
        fx = func_005ABAA0(t->id);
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
        t->fx = func_005ABAA0(t->id);
    }
    if (t->fx != NULL) {
        t->fx->pos.y += t->speed;
    }
    if (--t->timer < 0) {
        Task_Free(t);
    }
}

/* Job: ends at once for a computer partner; otherwise sets event flag args[0] as the player's when script counter 0
   has reached the time D_0074FD60 gives for the difficulty (one row offline, the other online), then ends.
   File 2 only. */
void func_006FCFF0(Job *j) {
    Times8 t = D_0074FD60;
    DrawObjFull *p = &gPlayers[j->player];

    if (p->isNpc != 0) {
        Job_Clear(j);
        return;
    }
    if (t.v[is_session_offline() != 1][gGame.difficulty % 4] <= gScriptCounters[0]) {
        PlayerFlag_Put(j->args[0], 1, j->player);
    }
    Job_Clear(j);
}

Times8 D_0074FD60 = {
    { { 10, 20, 25, 30 }, { 30, 40, 45, 50 } },
};
