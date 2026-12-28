/* FILE 2 ONLY | game > scripts > scripts_18_f2.c */
/* Scripts. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "job.h"

extern u8 gFrameStep;
extern s16 D_0023B2F0[4];
void func_003404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(ActorF2 *a);
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
s32 func_006D4BB0(ActorF2 *a);
void func_006D36F0(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4300(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);

void Thanatos_ScriptedChaseWalkStep();
void func_006DC9D0();
void func_006DCF50();

void (*D_0074DAA0[4])(ActorF2 *) = {
    (void (*)(ActorF2 *))Thanatos_ScriptedChaseWalkStep,
    (void (*)(ActorF2 *))func_006DC9D0,
    (void (*)(ActorF2 *))func_006DCF50,
    NULL,
};

/* match: an identity inline, so that the divisor is read first, as in the original.
   File 2 only. */
static inline s16 S16Val(s16 v) {
    return v;
}

/* Parked drafts: each behaves like the original function but does not rebuild its bytes yet. */
/* One 0x1100 byte player record (only its address is used here). */
typedef struct {
    u8 pad[0x1100];
} PlayerRec;

extern PlayerRec gPlayers[];
void func_7EA9E0(ActorF2 *a, s32 b);
void func_7DA650(ActorF2 *a, s32 b);
extern Thing *D_0024B298;
extern void (*D_0074DAA0[])(ActorF2 *);
void Enemy_RecoverFromHit(ActorF2 *t);

s32 resolve_resource_byte_id_table32(u8 id);
void Task_LiftRoomModelWithSound(void);
void Job_Clear(Job *t);
extern u8 gRoomCamerasCurrent[];     /* the camera in use */
extern u16 D_003AEF56[];
extern u8 D_003AEF84[];     /* per camera, 0x198 bytes apart */

/* Returns 1 when the enemy is ours to run (func_006D4BB0); otherwise puts it in action 5 with a random wait from
   D_0023B2F0 (over gFrameStep) and returns 0.
   File 2 only. */
s32 func_006D4B20(ActorF2 *a) {
    if ((u8)func_006D4BB0(a) == 0) {
        a->act[0] = 5;
        a->act[1] = 0;
        a->act[2] = 0;
        a->act[3] = 0;
        a->timer1 = D_0023B2F0[random_number(1) & 3];
        a->timer1 = a->timer1 / gFrameStep;
        return 0;
    }
    return 1;
}

/* The same steps as func_00679230 with motions 4 and 3; the halfword at 0xBD2 chooses between two motion routines.
   File 2 only. */
void func_006D5890(ActorF2 *a) {
    s16 n;

    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        if (a->unkCE2 != 0) {
            if (a->unkBD2 != 0) {
                func_006D36F0(a, 4, 0, 0.0f, 10.0f);
            } else {
                func_006C4300(a, 4, 0, 0.0f, 10.0f);
            }
            activate_actor_animation_track_banks(a);
        } else {
            if (a->unkBD2 != 0) {
                func_006D36F0(a, 3, 0, 0.0f, 10.0f);
            } else {
                func_006C4300(a, 3, 0, 0.0f, 10.0f);
            }
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}

/* When the player record named by the first value is in use and its byte 0xBB4 is set, clears its fields at 0x10C4 and 0x10C8 and runs two reset calls. Returns 0.
   File 2 only. */
s32 func_006D9760(s32 *id) {
    ActorF2 *a = (ActorF2 *)&gPlayers[*id];

    if (a->active == 0 || a->unkBB4 == 0) {
        return 0;
    }
    a->unk10C8 = 0;
    a->unk10C4 = -1;
    func_7EA9E0(a, 0);
    func_7DA650(a, 0);
    return 0;
}

/* Runs the handler for the enemy's current substate with its target in D_0024B298 and the target's position in unkC60;
   Enemy_RecoverFromHit without a target.
   File 2 only. */
void func_006DC4F0(ActorF2 *t) {
    Thing *tg = (Thing *)t->target;

    D_0024B298 = tg;
    if (tg == NULL) {
        Enemy_RecoverFromHit(t);
        return;
    }
    /* match: read through its address so that the global is loaded again after the store. */
    *(Vec3 *)t->unkC60 = *(Vec3 *)(*(Thing **)&D_0024B298)->pos;
    D_0074DAA0[t->act[1]](t);
}

/* Job: starts the callback task Task_LiftRoomModelWithSound, resets camera args[2] when it is the one in use, and ends.
   File 2 only. */
void func_006E5030(Job *j) {
    u8 *task;
    u32 cur;
    s32 n;

    switch (j->step) {
    case 0:
        if ((task = create_callback_task(j, Task_LiftRoomModelWithSound)) != NULL) {
            task[6] = resolve_resource_byte_id_table32(3);
        }
        n = j->args[2];
        cur = gRoomCamerasCurrent[0];
        if (cur == n) {
            D_003AEF56[0] = 0;
            D_003AEF84[cur * 0x198] = 0;
        }
        Job_Clear(j);
        break;
    }
}
