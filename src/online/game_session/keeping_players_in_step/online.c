/* BOTH GAMES | online > game session > keeping players in step > online.c */
/* Online: the licker's saved-pose check and step 15 (Licker_CheckSavedPose and Licker_EnterStep15, slot 0 of the
   per-type tables) and the request that pairs two actors. */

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
#include "vu0.h"

void Vec3_Sub(f32 *a, f32 *b, f32 *c);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

u16 Char_GetNetId(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

/* Tells whether a licker can glide to the pose another player sent: it has one in action 1 with an allowed step and
   is more than 10 and less than 500 units away. It keeps the way there, the turn and whether it is more than 200
   away.
   Both games. */
s32 Licker_CheckSavedPose(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (FIELD(t, u8, VER(0xBA3, 0xBBB)) == 0) {
        if (FIELD(t, u8, VER(0xCCB, 0xCE3)) == 0) {
            if (t->hasSaved == 1) {
                switch (t->savedKind) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
#ifndef VERSION_F2
                /* File 2 checks kinds 0 to 10 only. */
                case 11:
                case 12:
                case 13:
                case 18:
                case 19:
                case 20:
#endif
                    Vec3_Sub(t->toTarget, t->savedPos, t->pos);
                    d = flvecCalcLength(t->toTarget);
                    t->turnError = t->savedYaw - t->yaw;
                    if (d <= 10.0f || d >= 500.0f) {
                        return 0;
                    }
                    if (d <= 200.0f) {
                        t->farBand = 0;
                    } else {
                        t->farBand = 1;
                    }
                    r = 1;
                    break;
                }
            }
        }
    }
    return r;
}

/* Puts the licker in step 0x15 of action 1 without saving where it starts.
   File 1 only. */
void Licker_EnterStep15(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x15);
}

/* Starts a request between two actors: the first goes into step 0xA1 of action 1 (sub-step 2 when the other is an
   NPC), the request is recorded on both and the other players are told. When the other actor is of neither type 0 nor
   type 1 it does nothing.
   Both games. */
void start_substate_a1_and_publish_related_actor_request_candidate(DrawObjFull *o, DrawObjFull *p) {
    switch (p->type) {
    case 0:
        o->act[0] = 1;
        o->act[1] = 0xA1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->unkC64 = 2;
        o->unkC65 = 1;
        o->unkC66 = Char_GetNetId(p);
        serialize_actor_state_message_candidate(o, 8);
        p->unkC64 = 2;
        p->unkC65 = 1;
        p->unkC68[0] = 0;
        p->unkC66 = o->kind;
        o->unkC64 = 0;
        o->unkC65 = 0;
        o->unkC66 = Char_GetNetId(p);
        break;
    case 1:
        o->act[0] = 1;
        o->act[1] = 0xA1;
        o->act[2] = 2;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->unkC64 = 2;
        o->unkC65 = 1;
        o->unkC66 = Char_GetNetId(p);
        serialize_actor_state_message_candidate(o, 8);
        p->unkC64 = 2;
        p->unkC65 = 1;
        p->unkC68[0] = 0;
        p->unkC66 = o->kind;
        o->unkC64 = 0;
        o->unkC65 = 0;
        o->unkC66 = Char_GetNetId(p);
        break;
    }
}

s32 pick_related_actor(DrawObjFull *o, s32 mode, f32 bound);
s32 func_0063A750(DrawObjFull *o, s32 mode, f32 bound);
s32 is_session_offline(void);
s32 is_locally_controlled_actor(DrawObjFull *o);
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
extern s8 D_0048BF88[];
extern u16 D_0038968A[];        /* (file notes) players helped up */

/* Picks a player within 100 units that this player can help: one standing, walking or in motion kind 3 that is in
   danger or dying. This player must be a player character, not hurt or busy and not in motion kind 0x16. Offline in
   File 1, a partner does not pick player 0 unless player 0 is dying; File 2 also requires this player to be in a calm
   motion kind without infected-or-busy flags. When this player is played here and the other is dying, it counts that
   in the file notes and, for a player character, logs event 9 with its character (and npcModel in File 2). Returns
   the player, or 0.
   Both games. */
s32 Char_PickPlayerToHelp(DrawObjFull *o) {
    DrawObjFull *p;

    if (D_0048BF88[0] != 0) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->motionKind == 0x16) {
        return 0;
    }
    if (o->status & 0x1E8) {
        return 0;
    }
#ifdef VERSION_F2
    switch (o->motionKind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
        break;
    default:
        return 0;
    }
    if (o->flags & 0x30000) {
        return 0;
    }
    if (o->status & 0x400) {
        return 0;
    }
    p = (DrawObjFull *)func_0063A750(o, 3, 100.0f);
#else
    p = (DrawObjFull *)pick_related_actor(o, 4, 100.0f);
#endif
    if (p == NULL) {
        return 0;
    }
    if (p->unkBD0 != 0) {
        return 0;
    }
#ifndef VERSION_F2
    if (is_session_offline() == 1 && o->isNpc != 0 && p->kind == 0 && !(p->status & 8)) {
        return 0;
    }
#endif
    switch (p->motionKind) {
    case 0:
    case 1:
    case 3:
        if (p->condition == 2 || (p->status & 8)) {
            if (is_locally_controlled_actor(o) == 1 && (p->status & 8)) {
                D_0038968A[0]++;
                if (p->type == 0) {
#ifdef VERSION_F2
                    Log_EventRecordWithValues(9, ((p->character & 0xF) << 12) | (p->npcModel & 0xFFF), 0);
#else
                    Log_EventRecordWithValues(9, p->character, 0);
#endif
                }
            }
            return (s32)p;
        }
        break;
    }
    return 0;
}
