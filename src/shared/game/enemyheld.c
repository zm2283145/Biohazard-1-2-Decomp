/* GAME.BIN: held-object motions and pursuit while the player is hidden. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

typedef struct {
    u8 pad0[VER(0xD1A, 0xD32)];
    u8 variant;
    u8 padD1B[0xD27 - 0xD1B];
    u8 motionIndex;
    u8 padD28[3];
    u8 followingRoute;
} HeldActor;

extern s16 D_0023BF30;
extern DrawObjFull *D_0023BF24;
extern s8 D_0023BF2C;
extern u8 D_0023ACE8[8];
extern u8 D_0023ACF0[8];
extern Thing *D_0023BF28;
extern void (*D_006E0570[])(Thing *t);

DrawObjFull *Thing_GetHeldObject(Thing *t);
void func_00659BF0(Thing *t);
void func_00658760(Thing *t, s32 motion, s8 mode, f32 a, f32 b);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00658520(Thing *t);
s32 Thing_IsPlayerHidden(Thing *t, s8 kind);
u8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);

/* Rotate through eight opening motions. The variant also selects the follow-up motion. */
void func_006578A0(Thing *t) {
    HeldActor *actor = (HeldActor *)t;
    s32 mot;

    switch (t->act[2]) {
    case 0xFF:
        actor->motionIndex++;
        actor->motionIndex &= 7;
        t->unkC36 = 0x11;
    case 0:
        D_0023BF24 = Thing_GetHeldObject(t);
        FIELD(t, DrawObjFull *, 0x11C) = D_0023BF24;
        func_00659BF0(t);
        t->act[2] = 1;
        for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
            FIELD((u8 *)t + (D_0023BF30 << 5), u8, 0x1FF) = 0;
        }
        if (actor->variant == 1) {
            mot = D_0023ACE8[actor->motionIndex];
        } else {
            mot = D_0023ACF0[actor->motionIndex];
        }
        func_00658760(t, mot, 0, 0.0f, 0.0f);
        break;
    case 1:
        D_0023BF2C = tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--*(s16 *)t->unk10 <= 0) {
            t->act[2]++;
            mot = 0x16;
            if (actor->variant == 1) {
                mot = 0x15;
            }
            func_00658760(t, mot, 0, 0.0f, 7.0f);
        }
        break;
    default:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_00658520(t);
        }
        break;
    }
}

/* Aim straight at a visible player. While hidden, refresh the route after 600 frames
   or within 40 units of the next node. */
void func_00657DC0(Thing *t) {
    HeldActor *actor = (HeldActor *)t;

    if (t->target != NULL) {
        if (Thing_IsPlayerHidden(t, D_0023BF28->kind)) {
            if (actor->followingRoute != 0) {
                if (--*(s16 *)t->unk10 <= 0) {
                    t->unkBD4 = 0.0f;
                }
            } else {
                t->unkBD4 = 0.0f;
            }
            if (t->unkBD4 <= 40.0f) {
                t->unkC9A = t->unkC9B;
                t->unkC9B = Nav_NextPoint((f32 *)t->unkC44, D_0023BF28->pos, t->pos);
                *(s16 *)t->unk10 = 600;
            }
            actor->followingRoute = 1;
            D_006E0570[t->act[1]](t);
            return;
        }
        actor->followingRoute = 0;
        ((Vec3 *)t->unkC44)->x = D_0023BF28->pos[0];
        ((Vec3 *)t->unkC44)->z = D_0023BF28->pos[2];
    }
    D_006E0570[t->act[1]](t);
}
