/* FILE 1 ONLY | game > enemies > leechman > leechman_find_target_f1.c */
/* Leechman (type 27), File 1: finding something to go for (a target, an item or a remembered player), gliding to the
 * pose another player sent (action 1, step 15) and hiding for a while (action 5, step 4). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "camera.h"
#include "zone.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

/* The pose and action an enemy glides to (as Thing has them for File 1). */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    f32 savedPos[3];    /* 0xCA4 */
    f32 delta[3];       /* 0xCB0 */
    s16 count;          /* 0xCBC */
    s16 savedYaw;       /* 0xCBE */
    s16 turn;           /* 0xCC0 */
    u8 saved[4];        /* 0xCC2 */
    s16 savedC;         /* 0xCC6 */
    s16 savedE;         /* 0xCC8 */
    u8 flag;            /* 0xCCA */
} ActorLerp;

extern DrawObjFull gPlayers[];
extern s8 gRoomLeechmanPointCounts[];
extern u8 gFrameStep;
extern EnemySet gEnemySets[];
void func_003404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Leechman_PlayMotion(Thing *t, s32 id, f32 blend);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void Leechman_StartAction(Thing *t, s32 a, s32 b);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 Thing_PickTarget(Thing *t, s32 range);
u8 Leechman_ChooseItemOrPlayer(Thing *t);
u8 find_unowned_flagged_resource_id_by_group_and_content_candidate(void *a, s32 content);
void remove_type3200_and_route_operation_four_candidate(s32 id);
s8 Leechman_IsRoomClosed(u8 variant, u16 room);

/* Glides an enemy to the pose another player sent over 20 frames, walking with motion 2 (3 when it is more than 200
   away), then takes over the action and timers sent with it.
   File 1 only. */
void Leechman_GlideStep(Thing *t) {
    ActorLerp *l = (ActorLerp *)t;

    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            Leechman_PlayMotion(t, 3, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else {
            Leechman_PlayMotion(t, 2, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, l->delta, t->pos);
        t->rot[1] = t->rot[1] + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)l->savedPos;
            t->rot[1] = l->savedYaw;
            t->act[0] = l->saved[0];
            t->act[1] = l->saved[1];
            t->act[2] = l->saved[2];
            t->act[3] = l->saved[3];
            *(s16 *)t->unkC = l->savedC;
            t->timer1 = l->savedE;
        }
        break;
    }
}

/* Action 5, step 4: stays hidden for a minute in a room that has leechman points, then tells the other players and
   goes to action 5, step 1.
   File 1 only. */
void Leechman_HideForAWhileStep(Thing *t) {
    t->moveFlags |= 0x1F;
    t->visible = 0;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        if (gRoomLeechmanPointCounts[t->scenario] > 0) {
            t->act[2]++;
            t->timer1 = 0xE10 / gFrameStep;
            gEnemySets[t->set].unk23[1] = 0;
        } else {
            t->act[2] = 0xFF;
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 2;
            gEnemySets[t->set].hiddenStep = 2;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            Leechman_StartAction(t, 5, 1);
        }
        break;
    }
}

/* Looks for a target within 250 units and for an item to go for; returns whether it found either.
   File 1 only. */
u8 Leechman_FindTargetOrItem(Thing *t) {
    u8 target = Thing_PickTarget(t, 0xFA);
    u8 resource = Leechman_ChooseItemOrPlayer(t);

    return target || resource;
}

/* Goes for the nearest item lying about (action 1, step 8) or, when there is none, for the player it remembers when
   that player is in the room; returns whether it chose one.
   File 1 only. */
u8 Leechman_ChooseItemOrPlayer(Thing *t) {
    u8 nearest;
    u8 r = 0;
    s8 k;
    DrawObjFull *p;

    if (t->act[1] >= 8) {
        return 0;
    }
    nearest = ItemObj_FindNearestPickup(t->pos, &FIELD(t, f32, VER(0xD00, 0xD00)));
    if (nearest != 0) {
        Leechman_StartAction(t, 1, 8);
        t->pickup = nearest;
        r = 1;
        t->act[3] = nearest;
    } else {
        k = FIELD(t, s8, VER(0xD32, 0xD32));
        /* @bug: k is signed, so this is always true, and a stored 0xFF would read slot -1. */
        if (k != 0xFF) {
            if (gPlayers[k].active != 0 && gPlayers[k].visible != 0 && t->scenario == gPlayers[k].room) {
                p = &gPlayers[k];
                t->target = p;
                t->unkC25 = 0;
                t->targetIndex = k;
                t->interest[0][k] = 0x1FFF;
                r = 1;
            }
        }
    }
    return r;
}

/* Returns the number plus 1 of the player it remembers when that player is in another room that has leechman points
   and is not closed to it, otherwise 0.
   File 1 only. */
/* match: the original compares the signed byte with 0xFF (never true) and tests the other range ends separately; the
   three failures share one `return 0`. */
s8 Leechman_GetRememberedPlayer(Thing *t) {
    s8 slot = FIELD(t, s8, VER(0xD32, 0xD32));
    DrawObjFull *p;

    if (slot == 0xFF || slot < 0 || slot >= 4) {
        return 0;
    }
    p = &gPlayers[slot];
    if (p == NULL) {
        return 0;
    }
    if (p->active != 0 && p->room != t->scenario && gRoomLeechmanPointCounts[p->room] > 0 &&
        Leechman_IsRoomClosed(t->sceneFlag, p->room) == 0) {
        return slot + 1;
    }
    return 0;
}

/* Removes the first unowned resource of type 0x3200 in a room; returns 1 when there was one.
   File 1 only. */
s32 Room_RemoveFirstResource3200(void *room) {
    u8 id = find_unowned_flagged_resource_id_by_group_and_content_candidate(room, 0x3200);

    if (id != 0) {
        remove_type3200_and_route_operation_four_candidate(id);
        return 1;
    }
    return 0;
}
