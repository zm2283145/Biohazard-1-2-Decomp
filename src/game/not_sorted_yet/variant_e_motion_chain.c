/* BOTH GAMES | game > not sorted yet > variant_e_motion_chain.c */
/* GAME.BIN: actor turns and waits, effects and shots an actor makes, room points and the release of the NPC models. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"

f32 flConvertStoR(u32 a);
void Crow_SetMotion(DrawObjFull *o, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Crow_StartAction();
#ifdef VERSION_F2
void Crow_StartActionF2();
extern u8 D_0071A074[];
#endif
void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Actor_BuildRotationFromTurns();
s32 Grid_ShortenSegment(const f32 *from,
                                                                                           const f32 *to, f32 *hit,
                                                                                           f32 *normal, s32 mask, s32 b,
                                                                                           s32 *kind);
void func_003404F0(f32 *out, f32 *a, f32 *b);


/* A variant E actor's chain of three motions (0x11, 0x14, 0x17): each one starts the next when its animation ends,
   and the last one changes the actor's action to 4.
   File 2 starts action 4 at step 1 when its enemy set asks for it (byte 0x24 is 1).
   Both games. */
void tick_variant_e_stand_sequence(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Crow_SetMotion(o, 0x11, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            Crow_SetMotion(o, 0x14, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            Crow_SetMotion(o, 0x17, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
#ifdef VERSION_F2
            /* File 2 starts action 4 at step 1 when its enemy set's byte at 0x24 is 1. */
            if (D_0071A074[FIELD(o, u8, 0xBB0) * 0x60] == 1) {
                Crow_StartActionF2(o, 4, 1);
            } else {
                Crow_StartActionF2(o, 4, 0);
            }
#else
            Crow_StartAction(o, 4, 0);
#endif
        }
        break;
    }
}


/* Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder
   unless its first state byte is 2), moves the position by the local delta turned by the matrix plus the world
   delta, clears both deltas and writes the new position into the matrix.
   Both games; File 2 always turns by the three angles.
   Both games. */
void apply_variant_e_deltas(DrawObjFull *o) {
    f32 moved[3];
    Mat44 *m = (Mat44 *)o->unk50;

    flmatInit(m->m[0]);
#ifdef VERSION_F2   /* File 2 always turns by the three angles */
    flmatRotZXY33(m->m[0], flConvertStoR((u16)o->unk90), flConvertStoR((u16)o->unk92), flConvertStoR((u16)o->unk94));
#else
    if (o->act[0] == 2) {
        Mtx_RotAngles(o->unk90, o->unk92, o->unk94, m);
    } else {
        Actor_BuildRotationFromTurns(o->unk90, o->unk92, o->unk94, m);
    }
#endif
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

#ifdef VERSION_F1
/* Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus
   yawOffset, against the room; when it hits, returns 1 with the surface normal in `normal` and the hit point in
   `hit`.
   File 1 only. */
s32 probe_variant_e_forward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length) {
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
    func_003404F0(end, end, o->pos);
    if (
        Grid_ShortenSegment(o->pos, end, point,
                                                                                               forward, 0x20FFFF, 0,
                                                                                               &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)forward;
        *(Vec3 *)hit = *(Vec3 *)point;
        return 1;
    }
    return 0;
}
#endif
