/* FILE 1 ONLY | game > enemies > zombie > zombie_route_starts_f1.c */
/* Zombie (type 1), File 1 only: the first sub-steps of several steps: the patrol (Zombie_PatrolStart), walking up to
   something solid (Zombie_ApproachObstacleStart), walking to a mark, waiting at a door (Zombie_WaitAtDoor), walking
   out of a door and returning to the room. */

#include "common.h"
#include "zombie_script_f1.h"
#include "thing.h"
#include "ver.h"
#include "vu0.h"

typedef struct {
    u8 v;
    u8 pad[0x5F];
} B60;

typedef struct {
    s16 v;
    u8 pad[0x5E];
} S60;

extern B60 gEnemySetsDead[];
extern B60 D_0071A054[];
extern S60 D_0071A06E[];
extern s16 D_006E56E0[];

void create_three_model_works();
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 a, Thing *t);

typedef struct {
    u8 pad0[0x38];
    Vec3 pos;
    u8 pad1[VER(0xBAF, 0xBAF) - VER(0x44, 0x44)];
    u8 point;
    u8 pad1b[0xC44 - 0xBB0];
    Vec3 next;
    u8 pad2[0xC9B - 0xC50];
    s8 node;
    u8 pad2b[0xD58 - 0xC9C];
    s8 slot;
    u8 pad3[0xD6C - 0xD59];
    Vec3 goal;
} TableDestView;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
void Enemy_EndAction(Thing *t);


void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);

typedef struct {
    u8 pad[VER(0xD62, 0xD62)];
    s16 motion;
} MotionView;
s16 func_00346C50(const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, Vec3 *a, s16 ang, Vec3 *c, Vec3 *b);
extern u8 gFrameStep;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 id);
void Actor_StartDoorModelProgram(Thing *t, u8 model);
typedef struct {
    u8 pad0[0xAD0];
    u8 link;
} LinkViewX;
extern B60 D_0071A073[];
extern B60 gEnemySetsStartDelay[];
extern B60 D_0071A069[];

void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_ResetColour(Thing *t);

/* Zombie_PatrolStart selects a group of eight motion choices, then
   uses the actor's timer at 0xC as the index within that group. */
u16 D_006E5280[64] = {
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
};

/* Action 1, step 0xA, sub-step 0: picks its next motion from a table and starts it.
   File 1 only. */
void Zombie_PatrolStart(Thing *t) {
    MotionView *m = (MotionView *)t;
    u16 v;

    if (t->prevAct[0] == 1 && t->prevAct[1] == 0xA) {
        t->act[2] = 2;
        Zombie_SetMotionBlend(t, m->motion, 0);
        activate_actor_animation_track_banks(t);
    } else {
        v = D_006E5280[t->timer0 + t->params[1] * 8];
        m->motion = v;
        if ((s16)(s32)v == 5) {
            t->act[2] = 2;
            Zombie_SetMotionBlend(t, m->motion, 0);
            activate_actor_animation_track_banks(t);
            t->unkC37 = 0;
        } else {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks(t);
            t->unkC37 = 1;
        }
    }
    Enemy_UpdateRouteGoal(t, 0, t->unkB9D);
}

/* Action 1, step 0x12, sub-step 0: probes ahead; when it finds something solid it records that spot as its goal and
   turns toward it, otherwise it picks what to do next.
   File 1 only. */
void Zombie_ApproachObstacleStart(Thing *t) {
    Vec3 c;
    Vec3 b;
    Vec3 a;

    t->act[2]++;
    a.y = 110.0f;
    a.z = 150.0f;
    a.x = 0.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, &a, t->rot[1], &c, &b) == 1) {
        Vec3_Scale(&b.x, &b.x, 20.0f);
        func_003404F0((f32 *)t->unkC44, &c.x, &b.x);
        t->unk9A = func_00346C50(t->pos, &c.x);
    } else {
        Enemy_EndAction(t);
        return;
    }
    Zombie_SetMotionBlend(t, 5, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Takes the next point of the zombie's route table as its goal, checks the path and starts the walking motion.
   File 1 only. */
void Zombie_WalkToMarkStart(Thing *t) {
    TableDestView *v = (TableDestView *)t;
    ZombieMark *r;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++;
    if (v->slot < 0) {
        Enemy_EndAction(t);
        return;
    }
    r = D_0023AD68[v->slot];
    v->goal.x = r[v->point].x;
    v->goal.y = r[v->point].y;
    v->goal.z = r[v->point].z;
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    Zombie_SetMotionBlend(t, 8, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 1;
}

/* Action 7, waiting at a door: runs its motion and, by what the door is doing, starts the matching reaction.
   File 1 only. */
void Zombie_WaitAtDoor(Thing *t) {
    t->moveFlags = 0xC;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)t->doorId)) {
    case 1:
    case 6:
        t->act[2] = 3;
        FIELD(t, u8, VER(0xD7A, 0xD7A)) = 1;
        t->timer1 = 0x78 / gFrameStep;
        t->noHitTimer = 0xFF;
        Zombie_SetMotionBlend(t, 8, 0);
        activate_actor_animation_track_banks(t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, ((LinkViewX *)t)->link);
        break;
    case 4:
        t->act[2] = 5;
        FIELD(t, u8, VER(0xD7A, 0xD7A)) = 1;
        t->timer1 = 0x1E;
        t->noHitTimer = 0xFF;
        Actor_StartDoorModelProgram(t, (u8)t->doorModel);
        Zombie_SetMotionBlend(t, 0, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 5:
        break;
    }
}

/* Action 7: shows the zombie at its saved place and starts the walking motion for its slope.
   File 1 only. */
void Zombie_WalkOutOfDoorStart(Thing *t) {
    s8 dir;

    t->act[2]++;
    t->visible = 1;
    if (gEnemySetsDead[t->set].v & 8) {
        create_three_model_works(t, 3);
    }
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (D_0071A054[t->set].v - 0x10) & 0xFF, t);
    t->rot[1] = t->standHeading;
    *(Vec3 *)t->pos = FIELD(t, Vec3, 0xABC);
    dir = t->unkD45;
    if (dir == 1) {
        FIELD(t, u8, VER(0xD7C, 0xD7C)) = 1;
        Zombie_SetMotionBlend(t, 0xC, 0);
    } else if (dir == -1) {
        FIELD(t, u8, VER(0xD7C, 0xD7C)) = 2;
        Zombie_SetMotionBlend(t, 0xE, 0);
    } else {
        FIELD(t, u8, VER(0xD7C, 0xD7C)) = 0;
        Zombie_SetMotionBlend(t, 8, 0);
    }
    activate_actor_animation_track_banks(t);
    t->timer1 = D_006E56E0[D_0071A06E[t->set].v];
}

/* Hides the zombie, puts its colour back to opaque white, and after 10 frames starts action 7, step 6.
   File 1 only. */
void Zombie_ReturnToRoomStart(Thing *t) {

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 0;
        t->visible = 0;
        D_0071A054[t->set].v = D_0071A073[t->set].v;
        D_0071A06E[t->set].v = gEnemySetsStartDelay[t->set].v % 8;
        t->timer1 = 0xA;
        Zombie_SetMotion(t, 0, 0);
        activate_actor_animation_track_banks(t);
        Enemy_ClearAndSendEvent(t, 1);
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A069[t->set].v = 0;
        }
        Enemy_ResetColour(t);
        break;
    case 1:
        t->visible = 0;
        if (--t->timer1 <= 0) {
            t->act[0] = 7;
            t->act[1] = 6;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
