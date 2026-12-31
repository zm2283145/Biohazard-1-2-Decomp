/* FILE 2 ONLY | game > player > player_f2.c */
/* Player. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "options.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "model.h"
#include "enemy.h"

extern u8 D_00472F10[];
extern u8 *D_006FC680[];
s32 Thing_PickTarget(Thing *t, s32 a);
extern EnemySet gEnemySets[];

void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void func_00600A70(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);
s32 Enemy_IsRunByThisMachine(Thing *t);
void Char_StepFaceMotions(void);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Actor_ChangeMotionSlow(DrawObjFull *o, s32 motion, f32 start);
void func_005D8CF0(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_StepReadyWeapon(DrawObjFull *o);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

void Char_SaveStart(DrawObjFull *o);

typedef struct {
    s16 v[16];
} TurnTable;


Thing *func_0063E0D0(u8 id);
void func_0057CC60(DrawObjFull *o, s16 motion, f32 start, f32 blend);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start,
    f32 blend);

extern s16 gDemoMusicState;
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);

TurnTable D_00717620 = {
    { 0, 0, 16384, 8192, -32768, 0, 24576, 0, -16384, -8192, 0, 0, -24576, 0, 0, 0 },
};

/* Returns b combined with the byte the current scene's table gives for entry D_00472F10[a].
   File 2 only. */
u32 func_00543FD0(u8 a, u8 b) {
    return b | D_006FC680[gOptions.scenario][D_00472F10[a]];
}

/* Returns 0.
   File 2 only. */
s32 func_00554C10(void) {
    return 0;
}

/* Tells whether the actor may break off its action: when the zone and idle checks start another one, or
   when a control in mask 0xB3F is held and its policy allows it.
   File 2 only. */
s32 func_00555A60(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xB3F) {
            if (Char_StepReadyWeapon(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 f2_func_00555F80(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00556370(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Tells whether the actor may break off its action: when the zone and idle checks start another one, or
   when a control in mask 0xB3F is held and its policy allows it.
   File 2 only. */
s32 func_00556590(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xB3F) {
            if (Char_StepReadyWeapon(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* The heading the held direction buttons give a character: the stick's when none is held (or with status 0x800000),
   otherwise its own plus the turn D_00717620 gives for the buttons.
   File 2 only. */
s16 func_00557E10(DrawObjFull *o) {
    TurnTable turn = D_00717620;
    s32 held = 0;

    if (o->status & 0x800000) {
        return o->stickHeading;
    }
    if (o->ctrl.cur & 1) {
        held |= 1;
    }
    if (o->ctrl.cur & 4) {
        held |= 2;
    }
    if (o->ctrl.cur & 2) {
        held |= 4;
    }
    if (o->ctrl.cur & 8) {
        held |= 8;
    }
    if (held == 0) {
        return o->stickHeading;
    }
    return o->unk92 + turn.v[held];
}

/* Tells whether the character's aim target (0xCE4) is gone: no longer there, or an enemy with flag 1.
   File 2 only. */
s32 f2_func_00557EC0(Thing *t) {
    Thing *p = func_0063E0D0(t->color[0]);

    if (p == NULL) {
        return 1;
    }
    if (p->active == 0) {
        return 1;
    }
    if (p->type != 2) {
        return 0;
    }
    return (p->enemyFlags & 1) != 0;
}

/* When control bit 8 is released, puts the actor in action 1, substate 0xCD, and returns 1.
   File 2 only. */
s32 func_005582B0(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* When control bit 4 is released, puts the actor in action 1, substate 0xCD, and returns 1.
   File 2 only. */
s32 func_00558300(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Sets an enemy up: turns its matrix to its angles, then starts it in action 1 with 1 health and its four timers at 0,
   or leaves it hidden in action 4 when it has no health.
   File 2 only. */
void func_0055B2F0(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    if (t->hp <= 0) {
        t->act[0] = 4;
        t->visible = 0;
    } else {
        t->hp = 1;
        t->act[0] = 1;
        t->visible = 1;
        for (gDemoMusicState = 0; gDemoMusicState < 4; gDemoMusicState++) {
            *(s16 *)((u8 *)t + 0xC + gDemoMusicState * 2) = 0;
        }
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        { extern void *D_00249708[]; t->hitShape = D_00249708[0]; }
#else
        t->hitShape = *(void **)0x249708;
#endif
    }
}

/* Returns 0.
   File 2 only. */
s32 func_0055BA30(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_0055BA40(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_0055BA50(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_0055BA60(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_0055BB50(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_0055BCA0(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_0055BCB0(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_0055BED0(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_0055BEE0(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_0055BEF0(void) {
    return 0;
}

/* Sets an animation track of the actor from its resource and records the chosen motion on that layer.
   File 2 only. */
void func_0055E5E0(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend) {
    configure_actor_animation_track_candidate(o, o->motions[1], motion, layer, start, blend);
    /* match: the layer's offset is added first; layers[layer].frame adds it last. */
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* Sets an animation track of the actor from its second resource and records the chosen motion on that layer.
   File 2 only. */
void func_0055E640(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend) {
    configure_actor_animation_track_candidate(o, o->motions[2], motion, layer, start, blend);
    /* match: the layer's offset is added first; layers[layer].frame adds it last. */
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* Keeps motion id playing on o: advances it when it is already the second motion of a character in state 1, otherwise
   starts it (with a slower blend for 0x15F).
   File 2 only. */
void func_0056A560(DrawObjFull *o, s32 id) {
    f32 blend = 20.0f;

    if (o->act[0] != 1 || o->unk1F2 != id) {
        if (id == 0x15F) {
            blend = -26.0f;
        }
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, id, 0.0f, blend);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

/* Starts motion id on o unless it is already the current one, which it then just advances. The blend is 0, but 20 in
   action 1 unless motion 5 or 6 was playing, and 10 for motion 0xB in action 2.
   File 2 only. */
void Char_StartMotionIfNew(DrawObjFull *o, s32 id, f32 start) {
    f32 blend = 0.0f;

    if (o->motion != id) {
        if (o->act[0] == 1) {
            if (o->motion != 5 && o->motion != 6) {
                blend = 20.0f;
            }
        } else if (o->act[0] == 2) {
            if (id == 0xB) {
                blend = 10.0f;
            }
        }
        func_0057CC60(o, id, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

/* Starts motion 2, then runs the actor's next step when the animation ends.
   File 2 only. */
void func_005D5510(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow(o, 0x2, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_005D8CF0(o);
        }
        break;
    }
}

/* Returns 0.
   File 2 only. */
s32 func_00601D60(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00601D70(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00601E60(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00601E70(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00601E80(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00601E90(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00601EA0(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00602590(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_006025A0(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_006025B0(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00602600(void) {
    return 0;
}

/* When control bit 8 is released, puts the actor in action 1, substate 0x81, and returns 1.
   File 2 only. */
s32 func_00602810(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* When control bit 4 is released, puts the actor in action 1, substate 0x81, and returns 1.
   File 2 only. */
s32 func_00602860(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_006028B0(void) {
    return 0;
}

/* While control bit 1 is not held, puts the actor in action 1, substate 0x8A, and returns 1.
   File 2 only. */
s32 func_006028C0(DrawObjFull *o) {
    if (!(o->ctrl.cur & 1)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00602910(void) {
    return 0;
}

/* While control bit 1 is not held, puts the actor in action 1, substate 0x8A, and returns 1.
   File 2 only. */
s32 func_00602920(DrawObjFull *o) {
    if (!(o->ctrl.cur & 1)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00602970(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00602980(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00602990(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00602AC0(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00620110(void) {
    return 0;
}

/* Looks for a target for the enemy, unless byte unk39 of its enemy set is on; returns 0 when there is none.
   File 2 only. */
s32 func_00630940(Thing *t) {
    if (gEnemySets[t->set].unk39 != 0) {
        return 0;
    }
    return Thing_PickTarget(t, 0xFA);
}

/* Sets the actor a push to pos that lasts frames frames (at least 1), with no step or turn of its own yet.
   File 2 only. */
void func_00638950(DrawObjFull *o, f32 *pos, s32 frames) {
    s32 n = 1;

    if (frames != 0) {
        n = (u16)frames;
    }
    o->pushTime = n;
    *(Vec3 *)o->pushEnd = *(Vec3 *)pos;
    o->pushStep[0] = 0.0f;
    o->pushStep[1] = 0.0f;
    o->pushStep[2] = 0.0f;
    o->pushTurn = 0;
}

/* Empty function.
   File 2 only. */
void func_00640860(void) {
}

/* Empty function.
   File 2 only. */
void func_006448A0(void) {
}

/* Empty function.
   File 2 only. */
void func_00652CA0(void) {
}

/* Calls Char_StepFaceMotions.
   File 2 only. */
void func_00652D20(void) {
    Char_StepFaceMotions();
}

/* Returns 0.
   File 2 only. */
s32 func_006A3F90(void) {
    return 0;
}

/* Whether this player owns the actor's room, where the session asks for an owner.
   File 2 only. */
s32 func_00701F00(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}

/* State 5 of an NPC: steps its return to the saved place.
   File 2 only. */
void func_007036F0(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* State 6 of an NPC: steps its walk to the end of its route and into the next room.
   File 2 only. */
void func_00703700(Npc *n) {
    func_00600A70(n);
}

/* State 3 of an NPC (dying): looks for a change of its command.
   File 2 only. */
void func_00703710(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Whether this player owns the actor's room, where the session asks for an owner.
   File 2 only. */
s32 func_00708350(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}

#include "actord.h"

s32 Char_CheckReload(DrawObjFull *o);
void Char_RunAction(ActorD *a);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void activate_actor_animation_track_banks(ActorD *a);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);

/* Tells whether the player breaks off its action: when the zone and idle checks or the reload check start another
   one, or, once its motion passed its mark, when a control in mask 0xF3F is held: it then starts action 1 (sub-step
   1) with motion 0x2050 and tells the others.
   File 2 only. */
s32 func_00555E80(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckReload(o)) {
        return 1;
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xF3F) {
            o->motionPassed |= 0x20;
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks((ActorD *)o);
            serialize_actor_state_message_candidate(o, 1);
            Char_RunAction((ActorD *)o);
            return 1;
        }
    }
    return 0;
}
