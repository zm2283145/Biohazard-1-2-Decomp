/* FILE 2 ONLY | game > not sorted yet > effects_pools_and_room_camera_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Effects, the shot pool, the room camera's special views and small character actions. A catch-all file whose subjects
 * are not split yet.
 *
 * The room camera's override (RoomCamera_UpdateOverride, once a frame) has five kinds: 1 follow a character busy at
 * a door, 2 look through a door (RoomCamera_RunItemOrDoorView runs both), 3 and 4 a timed forced camera, 5 a task with
 * four values (Camera_AskForKind5View).
 *
 * Other groups: effects (those that spawn the scenario 1 room effects, end the flagged ones, show one after a delay,
 * and find the first of a kind); the joint effect (func_00554810, JointEffect_UpdateParts); shots (Shot_Alloc,
 * clear_pose_work_active_and_render_flags_then_return_pool_record, Shot_ShowOnFirstFrame); character actions that
 * start or play a short motion (Char_StartStepD9 and its kin, Char_PlayShortMotionThenStand, the one that walks to a
 * door's spot, Char_StartPush); the sliding model (SlidingModel_Update, SlidingModel_FinishCycle); and zone functions
 * (Zone_SetRoomBitOnEntry, Zone_SetOrClearRoomBit, Zone_TurnOff).
 *
 * Games: Both games.
 * Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "shot.h"
#include "actor_step.h"
#include "cam_height_step.h"
#include "actor_motion_step.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "zombie_f1.h"
#include "prompt_wait_step.h"
#include "game_setup.h"
#include "regis_licker.h"
#include "room_model_turn.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "game_enemies_placement_decls.h"
#include "alpha_hunter_actions.h"
#include "game_partner_ai_decls.h"
#include "and_scripted_tilt_and_turn_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "effects_pools_and_room_camera_decls.h"
#include "enums/condition.h"
#include "enums/actor_type.h"
#ifdef VERSION_F2
#include "effects_pools_and_room_camera_f2_names.h"
#endif

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
extern void *D_0023BD48;
extern void *D_0023BD4C;
extern u8 *D_003065F4[];
extern Obj250L *D_0023BDDC;
extern void (*D_006D5680[])(DrawObjFull *o);
extern u8 D_003AEF52[];
extern u8 D_003AEF75[];
void Shot_Free(void *p);
s32 Effect_UpdateOnJoint(DrawObjFull *o);
void Task_FlickerThenFadeLight();
void Job_SetStepOfOwnJob(DrawObjFull *o, s32 cat, u8 phase);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void allocate_eight_moving_work_variants_only_in_scenario1_room17(void);
void JointEffect_FadeOutWhenOwnerGone(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);

typedef struct Rec40 {
    struct Rec40 *next; /* 0x00 */
    struct Rec40 *prev; /* 0x04 */
    u8 pad[0x38];
} Rec40;

/* The six phase handlers, copied to a local array by the original (D_006D5FF0 is the data the compiler made for its
   initialiser). */
typedef struct {
    void (*f[6])(Thing *t);
} Phase6;
extern s16 D_0023BD98;      /* how many 0x40-byte records are free */
extern Rec40 *D_0023BD9C;   /* the list's back */
extern Rec40 *D_0023BDA0;   /* its front */
extern Rec40 *D_00386750[]; /* the free ones */
extern Shot *D_0023BDA8;    /* the last shot */
extern Shot *D_0023BDAC;    /* the first */
extern Shot *gFreeShotStack[];
extern Shot D_003BD5B0[];
extern Phase6 D_006D5FF0;
extern void (*D_006D5E70[])(Job *j, DrawObjFull *p);
extern u8 D_0048C019[];
extern u8 gCharacterModelSlots[];
s32 Player_IsBusy(void);
#ifdef VERSION_F2
s32 func_0058EBD0(void);
#endif

typedef struct {
    u8 unk0[2];
    s8 step;            /* 0x02 */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05: the entry running (0xFF: none) */
    u16 timer;          /* 0x06: 0xFFFF, 0xFFFE: no count-down */
    u8 unk8[0x24 - 8];
    u8 player;          /* 0x24 */
    s8 mode;            /* 0x25 */
    u8 unk26;
    u8 unk27;           /* 0x27 */
    u8 unk28[4];
    s16 unk2C;          /* 0x2C */
    s16 unk2E;          /* 0x2E */
    f32 unk30;          /* 0x30 */
    struct {
        s8 active;      /* 0x00 */
        u8 unk1[0x198 - 1];
    } entries[1];       /* 0x34 */
} ItemUse;

/* The camera task that follows a player while it is busy at a door (the door zones ask for it). */
typedef struct {
    u8 unk0[4];
    u8 kind;            /* 0x04: 1 behind our player, 2 at the door it went through */
    u8 unk5[3];
    u8 step;            /* 0x08 */
    u8 unk9[0x30 - 9];
    f32 m[16];          /* 0x30: (kind 1) the player's turn when it started, inverted */
    f32 at[3];          /* 0x70: (kind 1) what the camera looked at then */
} CamFollow;

typedef struct {
    u8 unk0[0x54];
    s32 unk54;          /* 0x54: which view (D_006D7A60, D_006D7A90) */
} DoorDef;

extern ItemUse gRoomCameras;
extern u8 D_00470090[];

void RoomCamera_RunItemOrDoorView();
void Task_PlaceDoorLight(void);
s32 Room_FindModelIndex(u8 door);
void *Zone_FindDoor(u8 id);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

#ifdef VERSION_F2
extern f32 D_00249800; /* (kind 2) the eye's height over the player's scale (95 in File 1; in danger D_00249804) */

extern f32 D_00249804;
#endif

#ifdef VERSION_F2
extern u16 D_24980A;
#endif
s32 Char_TooBusyToUseItem(DrawObjFull *o, u8 item);
void Zombie_SetWait();
void Enemy_Wither(Thing *t);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, u8 motion);

u8 D_006D54D0[24] = {
    0x10, 0, 0, 0, 0x93, 3, 0x93, 3, 0x10, 0, 0, 0, 0x95, 3, 0x95, 3, 0x10, 0, 0, 0, 0x94, 3, 0x94, 3,
};

/* Starts the moving room effects of one of two rooms in the scenario "Outbreak": mode 0 is room 23 (eight scrolling
   effects), mode 1 is room 20 (seven effects that follow along). The two part names count rooms in hex: 0x17 is 23
   and 0x14 is 20. A room script op and the event scenes (Msg_RunEffects) start it; the player sees the room's
   effects start moving.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void func_005479C0(s32 mode) {
    switch (mode) {
    case 0:
        allocate_eight_moving_work_variants_only_in_scenario1_room17();
        break;
    case 1:
        spawn_seven_parentless_follow_work_variants_in_scenario1_room14();
        break;
    }
}
#endif

/* Ends every room effect that carries the end mark (its flag bit 0x20000): it puts each one in step 2, its last
   step, which takes it away. The room script op that ends effects calls it; the player sees those effects
   go.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void func_00547A10(void) {
    Obj250L *p;

    for (p = D_0023BDDC; p != NULL; p = p->next) {
        if (p->flags & 0x20000) {
            p->act[0] = 2;
        }
    }
}
#endif

/* Each frame of a room effect that starts after a delay: counts its wait down by one (frames, 30 a second), then
   shows it and runs its first moving step (step 2). It is step 1 of the room-effect step table (D_006D5480); the
   player sees the effect pop up when the wait runs out.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void func_00548970(DrawObjFull *o) {
    /* match: (kept this way to rebuild the original exactly) the count goes through a small signed number first, as
       the original does; the game plays the same. */
    s16 n = o->timer0 - 1;

    o->timer0 = n;
    if (n < 0) {
        o->act[0] = 2;
        o->visible = 1; /* drawn */
        Effect_UpdateRoomMotionTrack(o);
    }
}
#endif

/* Reaction 0x17 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step
   0xD9, where it gets up after a grab ends (Char_RecoverFromGrab), and saves where it starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Char_StartStepD9(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD9);
    Char_SaveStart(o); /* remember where it stands as this begins */
}
#endif

/* Reaction 0x23 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step
   0xDA, where it walks to a spot and slides into place with an animation (Char_WalkToSpotThenSlideWithMotion), saves
   where it starts and sends its new action and step to the other players' machines (online).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Char_StartStepDASynced(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDA);
    Char_SaveStart(o); /* remember where it stands as this begins */
    serialize_actor_state_message_candidate(o, 3); /* (online) send its new action and step to the other players' machines */
}
#endif

/* Reaction 0xB (Char_StartReaction runs it; placing a character at a zone of kind 6 queues it): puts the character
   into action 1, step 0xDB, where it plays a short animation and then stands (Char_PlayShortMotionThenStand), and
   saves where it starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Char_StartStepDB(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDB);
    Char_SaveStart(o); /* remember where it stands as this begins */
}
#endif

/* Reaction 0x16 (Char_StartReaction runs it; Below Freezing Point's stand-the-player job queues it): puts the
   character into action 1, step 0xDC, where it walks to its spot at a door and plays an animation there
   (Char_WalkToDoorSpotThenPlayMotion), saves where it starts and sends its new action and step to the other players'
   machines (online).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Char_StartStepDCSynced(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDC);
    Char_SaveStart(o); /* remember where it stands as this begins */
    serialize_actor_state_message_candidate(o, 3); /* (online) send its new action and step to the other players' machines */
}
#endif

/* Reaction 0x19 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step
   0xDF, where it walks to a spot, holds an animation for about 7 seconds and stands
   (Char_WalkToSpotThenHoldMotionWithFlag), saves where it starts and sends its new action and step to the other
   players' machines (online).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Char_StartStepDFSynced(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDF);
    Char_SaveStart(o); /* remember where it stands as this begins */
    serialize_actor_state_message_candidate(o, 3); /* (online) send its new action and step to the other players' machines */
}
#endif

/* Action 1, step 0xDB, every frame (reaction 0xB starts it): the character plays one short animation from the
   game's data (D_0023A7D0; which move it shows is not known yet) with no blend, waits for it to end, then stands
   (the standing animation blended in over 10 frames, a third of a second). The other players' machines are told it
   is doing move 0x26 (a number in the game's list of moves, not named yet) while it plays.
   Pieces (act[2]): 0 set up, 1 start the animation, 2 play it to its end, 3 stand.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Char_PlayShortMotionThenStand(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, and move bit 0x10 is on (what that bit does is not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF; /* set to 0xFF every frame of this step (what it does is not known yet) */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x26; /* what the other players' machines are told it is doing: move 0x26 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* the animation's own movement for this frame is none, so it does not slide */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1: /* (piece 0 runs on into this one) start the short animation from its first frame, with no blend */
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0023A7D0);
        activate_actor_animation_track_banks(o); /* mark every animation layer to start over */
        break;
    case 2: /* play it one frame at a time until it ends */
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        activate_actor_animation_track_banks(o); /* mark every animation layer to start over */
        break;
    }
}
#endif

/* Action 1, step 0xDC, every frame (reaction 0x16 starts it; in File 1's step table the slot still carries the
   address name func_0054F1C0): walks the character to its spot in front of a door (Char_StepToDoorSpot), plays one
   animation from the game's data there (D_0023A7D8; which move it shows is not known yet), then stands (the standing
   animation blended in over 10 frames, a third of a second). The other players' machines are told it is doing move
   0x35 (not named yet).
   Pieces (act[2]): 0 set up and take the first step of the walk; 0xF0 to 0xF3 the walk (Char_StepToDoorSpot's own
   pieces; on arrival back to 1); 1 start the animation; 2 play it to its end; 3 stand.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Char_WalkToDoorSpotThenPlayMotion(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, and move bit 0x10 is on (what that bit does is not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF; /* set to 0xFF every frame of this step (what it does is not known yet) */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x35; /* what the other players' machines are told it is doing: move 0x35 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* the animation's own movement for this frame is none */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        /* the walk's goal: the door's stand spot (across and along), at the height it stands at now, facing the way
           the spot says */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0); /* the first step of the walk */
    default: /* (piece 0 runs on into this one) keep walking; on arrival go to piece 1 */
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1: /* there: start the animation from its first frame, with no blend */
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0023A7D8);
        activate_actor_animation_track_banks(o); /* mark every animation layer to start over */
        break;
    case 2: /* play it one frame at a time until it ends */
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        activate_actor_animation_track_banks(o); /* mark every animation layer to start over */
        break;
    }
}
#endif

/* Action 1, step 0xDF, every frame (reaction 0x19 starts it): the character walks to its stand spot (unless it is
   already within 40 game units of it), slides the last bit into place over a third of a second while its first
   animation plays, then plays a second animation and holds it for about 7 seconds, then plays a third and stands.
   The three animations are in the game's data (D_006D54D0, D_006D54E0, D_006D54F0; which moves they show is not known
   yet). Starting the hold also turns on a player flag the character carries (its number at unkAD6, when below 0x200,
   the player flags' range) for this console's own player. Told to change its animation, it stands at once. The other
   players' machines are told it is doing move 0x10 (not named yet).
   Pieces (act[2]): 0 set up (skip the walk when close); 0xF0 to 0xF3 the walk (Char_StepToDoorSpot's own pieces); 2
   start the slide and the first animation; 3 slide and play it; 4 start the hold; 5 hold; 6 play the hold to its end;
   7 start the last animation; 8 play it; 9 and 0xFF stand.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Char_WalkToSpotThenHoldMotionWithFlag(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    /* for this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does, and move bit
       0x10 is on (what that bit does is not known yet) */
    o->moveFlags |= 0x1D;
    o->unk31[1] = 0xFF; /* set to 0xFF every frame of this step (what it does is not known yet) */
    /* told to change its animation: stand at once */
#ifdef VERSION_F2
    o->status |= 0x800;
#endif
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        activate_actor_animation_track_banks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x10; /* what the other players' machines are told it is doing: move 0x10 (not named yet) */
        o->unkD10[0] = 1; /* set to 1 as the step begins (what it does is not known yet) */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* the animation's own movement for this frame is none */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        /* the goal is the stand spot at its present height; within 40 game units it skips the walk */
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 2;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default: /* walking to the spot; on arrival go to piece 2 */
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 2;
        }
        break;
#ifdef VERSION_F2
    case 2: /* start the first animation and the slide into place */
        o->act[2]++; /* on to the next piece */
        Char_StartMotion(o, 0x2051, 0.0f, ((ActorF2 *)o)->unkBB2 == 2 ? -16.0f : -8.0f);
        break;
    case 3:
        if (((ActorAltF2 *)o)->unk1F1 & 0x10) {
            o->act[2]++;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
#endif
    case VER(2, 4):
        o->act[2]++;
        o->motionKind = 0x10; /* what the other players' machines are told it is doing: move 0x10 (not named yet) */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, VER(10.0f, -8.0f),
                            D_006D54D0); /* the first animation, blended in over 10 frames */
        /* the slide starts where it stands now, facing as it faces now */
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20; /* the slide's time: a third of a second either way */
        /* the slide ends where the animation's root bone has carried the character by its frame 20, turned to the
           spot's heading (0x10000 is one full turn) and added to the spot */
        flCalcTransVelocity(0.0f, 20.0f, v, ((void **)((Slot1468 *)o->model)->blockTable)[1]);
        flvecRotY(v, VER_LABEL(D_00239D30, kGpTwoPi) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
        break;
    case VER(3, 5): /* slide a little each frame, easing in and out, while the first animation plays to its end */
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) { /* the slide is over: put it exactly on the spot */
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case VER(4, 6): /* start the held animation (blended in over 4 frames) */
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 4.0f, VER_LABEL(D_006D54E0, D_006D54D0 + (o->act[3] != 0 ? 2 : 1) * 8));
        activate_actor_animation_track_banks(o); /* mark every animation layer to start over */
        /* for this console's player: turn on the player flag the character carries, when it is one */
        if (*(u16 *)o->unkAD6 < 0x200 && o->kind == gGamePlayerNo[0]) {
            PlayerFlag_Put(*(u16 *)o->unkAD6, 1, o->kind);
        }
        o->timer0 = gOptions.halfRate ? 0xD9 : 0x1B2; /* the hold: 217 frames at 30 a second (434 at 60), about 7 s */
        break;
    case VER(5, 7): /* hold: play on until the time runs out */
        tick_actor_animation_tracks_candidate(o, 1.0f); /* move the animation on by one frame */
        if (o->timer0-- == 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case VER(6, 8): /* let the held animation reach its end */
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case VER(7, 9): /* start the last animation (blended in over 4 frames) */
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 4.0f, D_006D54F0);
        break;
    case VER(8, 10): /* play it to its end, then stand */
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case VER(9, 11):
    case 0xFF:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, VER(10.0f, -8.0f));
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Answers which of the room's 3D models (a door, a shelf, a part of the scenery) sits in place `id` of the room's
   list of 16 parts that scripts can show, hide or move; 0 for a place past 16. The list is in the room's loaded data
   (its first table). The Leechman's door test and the room script ops that show or hide room parts use it, so the
   player sees the right part change.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
#if 0
s32 Room_ModelOfTableEntry(u8 id) {
    if (id >= 16) {
        return 0;
    }
    return (*(u8 **)(D_003065F4[0] + 0x8000))[id];
}
#endif

/* Takes a free shot from the game's fixed store of shots (the pool), clears it, notes its place in the store, and
   puts it in the line-up of live shots: at the back when `last` is not 0, else at the front. Answers the shot, or
   nothing (NULL, an empty answer) when every shot is in use. A shot is the short-lived object of an attack (a bullet,
   a swing's hit area); the shot makers (Shot_Create and others) call this whenever a weapon fires or swings.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
Shot *Shot_Alloc(s32 last) {
    Shot *t;

    if (gFreeShotCount == 0) {
        return NULL;
    }
    gFreeShotCount--;
    t = gFreeShotStack[gFreeShotCount];
    memset(t, 0, sizeof(Shot));
    t->index = (u32)((u8 *)t - (u8 *)D_003BD5B0) / sizeof(Shot);
    if (D_0023BDAC == NULL) {
        D_0023BDA8 = t;
        D_0023BDAC = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (last == 0) {
        t->next = D_0023BDAC;
        t->prev = NULL;
        D_0023BDAC->prev = t;
        D_0023BDAC = t;
    } else {
        t->next = NULL;
        t->prev = D_0023BDA8;
        D_0023BDA8->next = t;
        D_0023BDA8 = t;
    }
    return t;
}
#endif

/* Ends a shot or effect: clears its first byte (its in-use mark) and its second (its drawn mark), then gives it back
   to the free shots (Shot_Free). The shot and effect tasks call it when their object's time is up or it has hit.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
void clear_pose_work_active_and_render_flags_then_return_pool_record(u8 *w) {
    w[0] = 0; /* not in use */
    w[1] = 0; /* not drawn */
    Shot_Free(w);
}
#endif

/* For shots of kinds 0 and 3 to 5, every frame (Shot_Update runs it): on the shot's first frame it turns on its
   drawn mark, so it shows from then on; later frames do nothing more.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Shot_ShowOnFirstFrame(DrawObjFull *o) {
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1; /* drawn */
        break;
    case 1:
        break;
    }
}
#endif

/* Each frame of an effect stuck to a joint of a character's model (func_00554740 makes it): first starts its
   fade-out when its owner is gone, dead or no longer the one it was made for (JointEffect_FadeOutWhenOwnerGone),
   then runs the effect's step from the joint-effect step table (D_006D5680: 0 show it on its bone, 1 update it each
   frame, 2 update its parts, 3 free it). The player sees the effect ride along on the character.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void func_00554810(DrawObjFull *o) {
    JointEffect_FadeOutWhenOwnerGone(o);
    D_006D5680[o->act[0]](o);
}
#endif

/* Step 2 of the joint-effect step table (D_006D5680): updates the parts of an effect on a joint and, once they have
   played through, moves it to step 3, which frees it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void JointEffect_UpdateParts(DrawObjFull *o) {
    if (Effect_UpdateOnJoint(o)) {
        o->act[0] = 3;
    }
}
#endif

/* The check for step 8 of action 2 (holding an item ready), asked every frame of that step by Char_RunItemActionStep:
   answers 1 when the player's character has stepped into a zone (an invisible area of the room that does something)
   or has stood still long enough to stop (Char_CheckZonesAndIdle); else 0. 1 ends the step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
s32 Char_ItemStep8ZoneCheck(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}
#endif

/* The same check as Char_ItemStep8ZoneCheck, for step 12 of action 2 (another way of holding an item ready); asked
   every frame of that step by Char_RunItemActionStep.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
s32 Char_ItemStep12ZoneCheck(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}
#endif

/* Finds which of a character's four item places holds a given item with the smallest count (mode 0) or the largest
   (mode 1), leaving out counts of 0; answers 0xFF when none does. select_actor_inventory_slot_compatible_with_resource_candidate uses it to pick which of
   several stacks of one item to use (the player sees that stack go down).
   Name: worked out from what it does (first given by a fan's label list).
   Code note: match: (kept this way to rebuild the original exactly) the largest-count test is written `q >= bestq`;
   the game plays the same.
   Games: Both games.
   Versions: Japanese. */
#if 0
u8 select_actor_inventory_slot_by_type_and_positive_quantity_candidate(DrawObjFull *o, u8 mode, u16 id) {
    u16 q;
    u8 slot;
    ItemSlot *e;
    u8 best = 0xFF;
    u8 i;
    u16 bestq = 0xFFFF;

    switch (mode) {
    case 0:
        break;
    case 1:
        bestq = 0;
        break;
    }
    for (i = 0; i < 4; i++) {
        slot = o->items[i];
        if (slot != 0) {
            e = &gRoomItems[slot];
            if (id == e->itemId) {
                switch (mode) {
                case 0:
                    q = (u16)e->count;
                    if (!(q > bestq) && q != 0) {
                        bestq = q;
                        best = i;
                    }
                    break;
                case 1:
                    q = (u16)e->count;
                    if (q >= bestq && q != 0) {
                        bestq = q;
                        best = i;
                    }
                    break;
                }
            }
        }
    }
    return best;
}
#endif

/* Answers 1 when another active player is caught and struggling (action 1, step 0xC5 or the harder catch 0xC8), else
   0; always 0 for a job whose first setting is 10 (which interaction that is is not known yet). func_005719B0 asks it as an
   interaction finishes: on 1 it sends the finishing character to a fixed spot (reaction 0x15) in place of showing
   them a text.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
s32 Job_IsOtherPlayerInStepC5OrC8(Job *j, DrawObjFull *self) {
    DrawObjFull *p;

    if (j->args[0] != 0xA) {
        for (p = gPlayers; p < (DrawObjFull *)gCharacterModelSlots; p++) {
            if (p == self) {
                continue;
            }
            if (p->active != 0 && p->act[0] == 1 && (p->act[1] == 0xC5 || p->act[1] == 0xC8)) {
                return 1;
            }
        }
    }
    return 0;
}
#endif

/* Each frame of a pose job (a job that holds a character in a pose): when the game holds the player's controls (File
   1: Player_IsBusy; File 2: func_0058EBD0) it jumps to step 2 (finish the pose) and clears its counter. For a human
   player (not a computer partner) it sets gGame's byte 0xB9 (seen here as D_0048C019) to 3 each frame: that byte
   locks the map (1: it cannot be opened); what 3 does is not known yet. Then
   it runs its step from the pose-job step table (D_006D5E70: 0 start, 1 set up four poses, 2 finish the pose, 3
   resume or cancel).
   Name: worked out from what it does.
   How the games differ: File 2 asks func_0058EBD0 where File 1 asks Player_IsBusy.
   Games: Both games.
   Versions: Japanese. */
#if 0
void PoseJob_Run(Job *j) {
    DrawObjFull *p = &gPlayers[j->player];

#ifdef VERSION_F2
    if (func_0058EBD0()) {
        j->step = 2; /* finish the pose now */
        FIELD(j, s16, 0xC) = 0; /* and clear its counter */
    }
#else
    if (Player_IsBusy()) {
        j->step = 2; /* finish the pose now */
        FIELD(j, s16, 0xC) = 0; /* and clear its counter */
    }
#endif
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    }
    D_006D5E70[j->step](j, p);
}
#endif

/* Step 0 of a pose job: moves on to step 1 (set up four poses), with step 3 (resume or cancel) as the step to come
   back to, clears its two counts and queues reaction 5 for the character (a script takes its controls and a command
   waits). Runs once, on the job's first frame; the player's character stops answering the controls.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void PoseJob_Start(Job *j, DrawObjFull *o) {
    j->step = 1; /* next: set up the four poses */
    j->unk5 = 0; /* both counts start at 0 */
    j->count = 0;
    j->unk3 = 3; /* the step to come back to: resume or cancel */
    Actor_QueueReaction(o, 5);
}
#endif

/* A job that starts a fading room effect for an event scene and ends at once. In event 0x2F (47) it starts fade 1;
   in event 0x29 (41) fade 0 or fade 2, by the job's fourth setting (0 or 1). Each fade is a room effect (effect 0x51)
   at one of the room's models (by its place in the room's list) that fades away once its event flag is set: 0x12D
   for fade 1, 0x130 for fade 0, 0x131 for fade 2. Which models those are in the room is not known yet. A room script
   starts it as job kind 23 (the job table of Outbreak and Hellfire, D_006D5CD0); the player sees the effect, then
   sees it fade.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) a switch with one case; the game plays the same.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Job_FadeRoomModelsByEvent(Job *j) {
    switch (j->step) {
    case 0:
        if (j->args[4] == 0x2F) {
            spawn_fade_effect51(1, 0x12D);
        }
        if (j->args[4] == 0x29) {
            if (j->args[3] == 0) {
                spawn_fade_effect51(0, 0x130);
            }
            if (j->args[3] == 1) {
                spawn_fade_effect51(2, 0x131);
            }
        }
        Job_Clear(j);
        break;
    }
}
#endif

/* Action 2 of the sliding model (a big room part, run as an enemy, that slides back and forth along a track), every
   frame: runs the phase it is in (its act[1], one of six: 0 wait, 1 start back along the track, 2 move, 3 slow to a
   stop, 4 start the way back after a pause, 5 come back and snap home), then pushes any character touching it out of
   its floor rectangle, so nobody ends up inside it. The player sees the part slide and gets pushed along by it.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the six phases are copied into a local list
   before use, as the original does; the game plays the same.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void SlidingModel_Update(Thing *t) {
    Phase6 phases = D_006D5FF0; /* the six phases (see the code note) */

    phases.f[t->act[1]](t);
    push_shape_contacts_outside_sliding_model_xz_rectangle_candidate(t);
}
#endif

/* Action 3 of the sliding model, at the end of one run: clears event flag 0x60 when it is set (what else reads that
   flag is not known yet), plays bank-2 sound 0x7B (the same sound as its stop) where it is, and goes back to action 1
   to start the next slide.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void SlidingModel_FinishCycle(DrawObjFull *o) {
    if (D_0048AC10.flagBanks[6][3] & 1) {
        EvFlag_PutAsOurs(0x60, 0);
    }
    o->act[0] = 1;
    request_bank2_sound_remapped(o->pos, 0x7B);
}
#endif

/* In an online game, tells the other players' machines that one enemy set's timer has run out (func_006897A0
   counts each set's timer down once every five seconds of game time and calls this at 0). An enemy set is a group
   of enemies the room places. Sets run by a script are left out. What the other machines do with the message is not
   known yet.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
void send_type49_record_event_with_ff_payload_candidate(EnemySet *rec) {
    if (is_session_submode_1_or_2()) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x49;          /* the message's number */
        D_0071A001[0] = 6;          /* 6, as in the other enemy-set messages */
        D_0071A003[0] = rec->index; /* which set */
        D_0071A004[0] = 0xFF;       /* no value goes with it */
        func_001AF000(8, gNetMsg, 0, 4);
    }
}
#endif

/* Job kind 20 of Below Freezing Point's job table (D_006D65A0): it only ends the job (Job_Clear). A room script that
   starts this kind of job gets one that stops at once.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Job_EndKind20(void *j) {
    Job_Clear(j);
}
#endif

/* Moves this console's player's door job (job kind 3) on to its step 7. Step 0x6E of action 1, where the character
   closes a door and turns half round, calls it at its end to tell the door job it is done.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Job_SendKind3ToStep7(void *h) {
    Job_SetStepOfOwnJob(h, 3, 7);
}
#endif

/* Moves this console's player's job of kind 4 on to its step 5 (which job that is is not known yet). Step 0x1B of
   action 1 (the character side-steps 120 game units, then goes back to standing) calls it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Job_SendOwnKind4ToStep5(void *h) {
    Job_SetStepOfOwnJob(h, 4, 5);
}
#endif

/* A job that only ends itself (Job_Clear). It fills six rows (3, 4 and 6 to 9) of the job table D_006D67D0 (which
   scenario's table that is is not known yet); a room script that starts one of those kinds gets a job that stops at
   once.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Job_EndRegistered(void *j) {
    Job_Clear(j);
}
#endif

/* Starts gliding a character to a point over `frames` frames (at least 1; 30 a second); the step and turn for each
   frame start at none and the moving code works them out. Online, when another machine sends where one of its
   characters is, apply_auxiliary_actor_descriptor uses it to glide that character there over 15 frames (half a
   second) in place of jumping it; the player sees it slide into place.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Char_StartPush(Person *o, f32 *pos, s32 frames) {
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
#endif

/* Every frame of play (Game_UpdateFrame): runs the room camera's special view, if one is asked for, then picks the
   normal room camera. The special views (gRoomCameras.mode):
   1 follow our player while they are busy at a door (while the player's move is 0xA, busy at a door, or 0x3A);
   2 look through the door they open (while the move is 0xA);
   both start RoomCamera_RunItemOrDoorView and a door light, and the view ends when the move ends;
   3 end a forced camera at once;
   4 count a forced camera's time down (frames, 30 a second; the times 0xFFFF and 0xFFFE never run out; any time but
     0xFFFE also ends when the player becomes busy, status bit 0x20000); the map cannot be opened meanwhile;
   5 start the camera height curve (Task_StepCamHeightCurve) with the four values Camera_AskForKind5View left.
   Name: worked out from what it does.
   A draft: it does not rebuild the original yet (File 1: 145 of the original's 228 machine steps differ; File 2: 160
   of 204).
   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING
#if 0
void RoomCamera_UpdateOverride(void) {
    ItemUse *f = &gRoomCameras;
    DrawObjFull *p = &gPlayers[gRoomCameras.player];
    u8 *o;

    switch (gRoomCameras.mode) {
    case 1: /* follow the player while they are busy at a door */
        switch (f->step) {
        case 0: /* wait for the door move to begin */
            if (p->motionKind != 0xA && p->motionKind != 0x3A) {
                break;
            }
            f->step++;
        case 1: /* (step 0 runs on into this one) start the following camera and the door light */
            if (p->motionKind != 0xA && p->motionKind != 0x3A) {
                f->mode = 0;
                break;
            }
            o = create_callback_task(0, RoomCamera_RunItemOrDoorView);
            if (o != NULL) {
                o[4] = 1; /* the view's kind: 1, behind the player */
                create_callback_task(0, Task_PlaceDoorLight);
                f->unk3 = 0xFF; /* set to 0xFF as the view starts (what it does is not known yet) */
                f->step++;
            } else {
                f->mode = 0;
            }
            Camera_SendToRenderer();
            return;
        case 2: /* hold the view until the door move ends */
            if (p->motionKind == 0xA || p->motionKind == 0x3A) {
                Camera_SendToRenderer();
                return;
            }
            f->mode = 0;
            break;
        default:
            Camera_SendToRenderer();
            return;
        }
        break;
    case 2: /* look through the door the player opens */
        switch (f->step) {
        case 0: /* one frame of the normal camera first */
            f->step++;
            RoomCam_Choose();
        case 1: /* (runs on from step 0) once the door move begins, start the door view and the door light */
            if (p->motionKind == 0xA) {
                o = create_callback_task(0, RoomCamera_RunItemOrDoorView);
                if (o != NULL) {
                    o[4] = 2; /* the view's kind: 2, through the door */
                    create_callback_task(0, Task_PlaceDoorLight);
                    f->unk3 = 0xFF;
                    f->step++;
                } else {
                    f->mode = 0;
                }
            }
            Camera_SendToRenderer();
            return;
        case 2: /* hold the view until the door move ends */
            if (p->motionKind == 0xA) {
                Camera_SendToRenderer();
                return;
            }
            f->mode = 0;
            break;
        default:
            Camera_SendToRenderer();
            return;
        }
        break;
    case 3: /* end the forced camera at once */
        if (f->timer != 0) {
            f->entries[f->cur].active = 0;
            f->cur = 0xFF;
            f->timer = 0;
            f->mode = 0;
            break;
        }
        Camera_SendToRenderer();
        f->mode = 0;
        return;
    case 4: /* a forced camera with a time */
        if (f->timer != 0) {
            gGame.unkB9 = 1; /* the map cannot be opened meanwhile */
            if (f->timer != 0xFFFF && f->timer != 0xFFFE) {
                gRoomCameras.timer--;
            }
            if (f->timer != 0xFFFE && (p->status & 0x20000)) {
                f->timer = 0;
            }
            if (f->timer == 0) {
                f->entries[f->cur].active = 0;
                f->cur = 0xFF;
                f->mode = 0;
            }
        } else {
            f->mode = 0;
            f->unk3 = 0xFF;
        }
        break;
    case 5: /* the camera height curve */
        switch (f->step) {
        case 0:
            o = create_callback_task(0, Task_StepCamHeightCurve);
            if (o != NULL) {
                /* hand over Camera_AskForKind5View's four values */
                o[4] = f->unk27;                    /* which curve */
                *(s16 *)(o + 0x10) = f->unk2C;      /* the wait before it starts (frames) */
                *(s16 *)(o + 0x12) = f->unk2E;      /* how long it runs (frames; -1 no end) */
                *(f32 *)(o + 0x70) = f->unk30;      /* how strongly it moves the camera */
                f->step++;
            } else {
                f->mode = 0;
            }
            break;
        case 1:
            break;
        }
        break;
    }
    RoomCam_Choose();
}
#endif
#endif

/* Asks for the room camera's height-curve view (special view 5), which starts on the next frame: after `a` frames
   (the wait), the camera's height follows curve `b` (0 or 1 of D_0023A91C, a list of heights at set frames) times `d`
   (the scale), for `c` frames (-1: no end). Frames are 30 a second. RoomCamera_UpdateOverride hands the four values
   to Task_StepCamHeightCurve. Thanatos bursting in, a sliding door stopping and the scripted camera moves use it; the
   player sees the view bob or shake.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Camera_AskForKind5View(s16 a, u8 b, s16 c, f32 d) {
    /* each value goes into the room camera's special-view record (gRoomCameras) */
    D_003AEF77[0] = b; /* which curve */
    D_003AEF7E[0] = c; /* how long it runs */
    D_003AEF75[0] = 5; /* which special view: 5 */
    D_003AEF7C[0] = a; /* the wait */
    D_003AEF80[0] = d; /* the scale */
    D_003AEF52[0] = 0; /* its step: start from the beginning */
}
#endif

/* When an event scene loads (Msg_LoadResources): forgets the two event camera records RoomCamera_RememberRecord
   keeps, ends the forced camera's time and turns off the four camera switches (on/off settings in the world state
   that the room camera code reads; the two door views turn three of them on). The scene then starts from the
   normal room camera.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void RoomCamera_ClearOverrides(void) {
    s32 i;

    D_0023BD48 = NULL;
    D_0023BD4C = NULL;
    D_003AEF56[0] = 0;
    for (i = 3; i >= 0; i--) {
        D_0048AC10.cameraSwitch[i] = 0;
    }
}
#endif

/* Keeps an event scene's camera record (the data of one camera move in the scene) in one of two places, chosen by
   the record's second byte: 0 the first place, any other value the second. Msg_RunSectionMoves calls it as the scene
   plays.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void RoomCamera_RememberRecord(s8 *p) {
    if (p[1] == 0) {
        D_0023BD48 = p;
    } else {
        D_0023BD4C = p;
    }
}
#endif

/* When an event scene loads (Msg_LoadResources): wipes the event camera's working record (D_0035FF60, where the
   scene's camera cuts keep their place and timers), so the new scene's camera starts fresh.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void CutWork_Clear(void) {
    memset(&D_0035FF60, 0, sizeof(CutWork));
}
#endif

/* A zone's function (a zone is an invisible area of the room that does something when touched). When a player's
   character steps in and the zone's id is 0, it switches on one of the room script's on/off flags (the
   "timer running" flags, D_00719628; which one is in the zone's data); an id of 1 does nothing. The room's
   script then reads the flag and reacts, for example by starting an event.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Zone_SetRoomBitOnEntry(Zone *z) {
    if (((DrawObjFull *)z->who)->type == ACTOR_TYPE_PLAYER) {
        switch (z->u.id) {
        case 0:
            set_scene_auxiliary_work_bit_by_signed_index_candidate(z->unk48);
            break;
        case 1:
            break;
        }
    }
}
#endif

/* A zone's function: when a character steps in, switches one of the room script's "timer running" on/off flags
   (D_00719628; which one is in the zone's data) on when the zone's value is not 0, or off when it is 0. Then
   it turns the zone off, unless the zone's stay-on mark (its byte at 0x4C) is set. The room's script reads the flag.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Zone_SetOrClearRoomBit(Zone *z) {
    if (z->unk44 != 0) {
        set_scene_auxiliary_work_bit_by_signed_index_candidate(z->unk48);
    } else {
        clear_scene_auxiliary_work_bit_by_signed_index_candidate(z->unk48);
    }
    if (z->unk4C == 0) {
        z->on = 0;
    }
}
#endif

/* A zone's function: turns the zone off, so it does nothing more. The game runs it when a character enters it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Zone_TurnOff(Zone *z) {
    z->on = 0;
}
#endif

/* Online, when another machine sends where a Leechman (enemy type 27) is: Enemy_StartSlideToSavedPose runs this from
   the slide-start table (gEnemySlideStarts, row 27). It puts the Leechman into action 1, step 0xF, its glide to the
   sent place (Leechman_GlideStep), without saving where it starts. The player sees it glide there. (The name says
   "Char", but only this enemy uses it.)
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Char_StartStepF(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xF);
}
#endif

/* Adds event marks to a character's first two animation layers (each layer plays its own animation; an event mark
   tells the game something happens at that point, such as a footstep sound): the low half of the byte (its last
   four bits) goes to the first layer and the high half to the second. Char_ApplyMotionRef uses it when it starts an
   animation.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Char_OrMotionTrackEvents(DrawObjFull *o, s8 packed) {
    s8 lo = packed & 0xF;
    s8 hi = (packed & 0xF0) >> 4;

    o->motionTracks[0].event |= lo;
    o->motionTracks[1].event |= hi;
}
#endif

/* Each frame of the orange light that a shot step lays down for a character (spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work starts it through
   create_orange_light_task): ends the light once that character leaves action 2, step 0xB (the item step it was made
   for), then runs the light's flicker and fade (Task_FlickerThenFadeLight). The player sees an orange glow flicker on
   the character.
   Games: Both games.
   Versions: Japanese. */
#if 0
void func_005A7D30(DrawObjFull *o) {
    DrawObjFull *t = (DrawObjFull *)o->unk24;

    if (t != NULL) {
        if (t->act[0] != 2 || t->act[1] != 0xB) {
            o->act[0] = 3;
        }
    }
    Task_FlickerThenFadeLight();
}
#endif

/* Each frame of the orange light that enemy type 60 lights as it appears (Enemy60_AppearStep starts it through
   construct_actor_surface_tagged_orange): only runs the light's flicker and fade (Task_FlickerThenFadeLight).
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void func_005A7D70(void) {
    Task_FlickerThenFadeLight();
}
#endif

#ifdef VERSION_F1
/* The flicker and fade of an orange light (func_005A7D30 and func_005A7D70 run it each frame). For 22 frames (about
   three quarters of a second at 30 a second) its red and green flicker: each is its base amount (D_00239CF4 for red,
   D_00239CF8 for green) plus a swing (D_00239CF0) that follows a wave in eight steps. Then both fade to nothing over
   10 frames (a third of a second), and the light and the task are freed.
   Steps (state): 0 set the times; 1 flicker; 2 fade; 3 free.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Task_FlickerThenFadeLight(FlickerTask *task) {
    FlickerLight *l = task->light;
    f32 *from = task->from;

    switch (task->state) {
    case 0: /* the times; each pair is the same time at 30 and at 60 frames a second */
        task->state++;
        task->flickerTime = gOptions.halfRate ? 0x16 : 0x2C; /* flicker for 22 frames */
        task->phase = gOptions.halfRate ? 0xF : 0x1E;        /* the wave's count starts at 15 */
        task->fadeLeft = gOptions.halfRate ? 0xA : 0x14;     /* fade over 10 frames */
        task->fadeTime = task->fadeLeft;
        /* fall through */
    case 1: /* flicker: step the wave, set red and green from it, and start the fade when the time is up */
        if (--task->phase < 0) {
            task->phase = gOptions.halfRate ? 0xF : 0x1E;
        }
        l->color[0] = D_00239CF4 + D_00239CF0 * Angle_SinEighthTurns(task->phase & 7);
        l->color[1] = D_00239CF8 + D_00239CF0 * Angle_SinEighthTurns(task->phase & 7);
        if (--task->flickerTime < 0) {
            from[0] = l->color[0];
            from[1] = l->color[1];
            task->state++;
        }
        break;
    case 2: /* fade: red and green shrink evenly to nothing from where the flicker left them */
        if (--task->fadeLeft < 0) {
            task->state++;
            break;
        }
        l->color[0] = from[0] * ((f32)task->fadeLeft / (f32)task->fadeTime);
        l->color[1] = from[1] * ((f32)task->fadeLeft / (f32)task->fadeTime);
        break;
    case 3: /* done: free the light and the task */
        func_00680CA0(l);
        Task_Free(task);
        break;
    }
}
#endif
#endif

/* Each frame, holds the room camera on this machine's player in one of two views: kind 1 sits behind the character
   and turns with it while it is busy at a door; kind 2 looks through the door it opens. The door zones ask for them
   (RoomCamera_SetOverride); the name's "item" is an older guess. It ends itself when the room
   camera's special view is over or has become the timed forced camera (gRoomCameras.mode 0 or 4).
   RoomCamera_UpdateOverride starts it. Each frame it also sets the four camera switches for this view (the first
   off, the other three on).
   Kind 1, step 0 (first frame): the camera looks at one bone of the character (the one its model keeps at 0x82C;
   which bone is not known yet) plus a fixed lift (D_006D7AC0) and sits at a fixed offset behind it (D_006D7ACC, or
   D_006D7AD8 for a player in danger), turned the way the character faces; it keeps that look-at point and the
   character's turn. Step 1 (each later frame): it follows that bone's movement forward and back only (the sideways
   and up-down parts are dropped), and the eye stays at the same offset.
   Kind 2, step 0: the eye goes 95 game units above the door's spot (times the player's size) and both the eye and the
   look-at point are set from the door's own turn and its view number (two lists of offsets, D_006D7A60 for the eye and
   D_006D7A90 for the look-at point); step 1 keeps them.
   Name: worked out from what it does.
   How the games differ: File 2 puts the eye higher by its own number (D_00249800, or D_00249804 for a player in danger)
   where File 1 uses 95 game units, takes the danger eye offsets from D_006D7A60's second half (four rows on), and has
   its own lens width for the door view (D_24980A).
   Games: Both games.
   Versions: Japanese. */
#if 0
void RoomCamera_RunItemOrDoorView(CamFollow *t) {
    DrawObjFull *p = &gPlayers[gRoomCameras.player];
    f32 m[16];
    f32 b[3];
    f32 a[3];
    DoorDef *d;

    /* the special view is over, or the timed forced camera has taken over: end this view */
    if ((u8)gRoomCameras.mode == 0 || (u8)gRoomCameras.mode == 4) {
        Task_Free(t);
        return;
    }
    switch (t->kind) {
    case 1: /* behind the player while they are busy at a door */
        switch (t->step) {
        case 0: /* first frame: place the camera behind the character */
            t->step++;
            /* look at the character's bone (see above), lifted by a fixed amount */
            flmatGetTrans((f32 *)&gCamera.target, (f32 *)p->model->unk82C);
            func_003404F0((f32 *)&gCamera.target, (f32 *)&gCamera.target, D_006D7AC0);
            /* the eye's offset: one for a player in danger, one for the rest */
            if (p->condition != CONDITION_DANGER) {
                *(Vec3 *)a = *(Vec3 *)D_006D7ACC;
            } else {
                *(Vec3 *)a = *(Vec3 *)D_006D7AD8;
            }
            /* turn the offset the way the character faces and put the eye there; set the lens, no tilt */
            func_00340310(0, p->rot[1], 0, (Mat44 *)m);
            flvecApplyMat33(b, a, m);
            func_003404F0((f32 *)&gCamera.pos, b, (f32 *)&gCamera.target);
            gCamera.fov = D_0023A918;
            gCamera.roll = 0;
            /* keep the character's turn (undone) and the look-at point for the later frames */
            flmatInvert(t->m, m);
            *(Vec3 *)t->at = gCamera.target;
            break;
        case 1: /* later frames: follow the bone forward and back only */
            flmatGetTrans(b, (f32 *)p->model->unk82C);
            Vec3_Sub(b, b, t->at); /* how far the bone has moved since the first frame */
            flvecApplyMat33(a, b, t->m); /* as seen from the character's first facing */
            a[0] = a[1] = 0.0f; /* drop the sideways and up-down parts */
            func_00340310(0, p->rot[1], 0, (Mat44 *)m);
            flvecApplyMat33(b, a, m);
            func_003404F0((f32 *)&gCamera.target, t->at, b);
            if (p->condition != CONDITION_DANGER) {
                *(Vec3 *)a = *(Vec3 *)D_006D7ACC;
            } else {
                *(Vec3 *)a = *(Vec3 *)D_006D7AD8;
            }
            flvecApplyMat33(b, a, m);
            func_003404F0((f32 *)&gCamera.pos, b, (f32 *)&gCamera.target);
            break;
        }
        break;
    case 2: /* through the door the player opens */
        switch (t->step) {
        case 0: /* first frame: place the camera from the door */
            t->step++;
            /* the door's zone (for its view number) and the door model's place (its 64-byte place-and-turn record in
               the room's model list) */
            d = Zone_FindDoor(Room_FindModelIndex((u8)p->doorModel));
            flmatGetTrans(b, (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
#ifdef VERSION_F2
            if (p->condition != CONDITION_DANGER) {
                b[1] += D_00249800 * p->scale[1];
                flvecApplyMat33(a, D_006D7A60[d->unk54], (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
            } else {
                b[1] += D_00249804 * p->scale[1];
                flvecApplyMat33(a, D_006D7A60[d->unk54 + 4], (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
            }
#else
            b[1] += 95.0f * p->scale[1];
            flvecApplyMat33(a, D_006D7A60[d->unk54], (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
#endif
            func_003404F0((f32 *)&gCamera.pos, b, a); /* the eye */
            /* the look-at point: the view's second offset, turned the way the door faces */
            flvecApplyMat33(a, D_006D7A90[d->unk54], (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
            func_003404F0((f32 *)&gCamera.target, b, a);
#ifdef VERSION_F2
            gCamera.fov = D_24980A;
#else
            gCamera.fov = D_0023A918;
#endif
            gCamera.roll = 0;
            break;
        case 1:
            break;
        }
        break;
    }
    /* this view's camera switches */
    D_0048AC10.cameraSwitch[0] = 0;
    D_0048AC10.cameraSwitch[1] = 1;
    D_0048AC10.cameraSwitch[2] = 1;
    D_0048AC10.cameraSwitch[3] = 1;
}
#endif

/* Takes a free sound slot from the game's fixed store, clears it, and puts it in the line-up of playing sounds: at
   the front when `at` is 0, else at the back. Answers the slot, or nothing (NULL, an empty answer) when every slot is
   in use, and then the sound does not play. A sound slot is a 64-byte (0x40) record of one sound playing.
   attach_contact_descriptor_from_three_banks_to_owner_packet calls it each time the game starts a sound.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
Rec40 *SoundSlot_Alloc(s32 at) {
    Rec40 *a;

    if (D_0023BD98 == 0) {
        return NULL;
    }
    D_0023BD98--;
    a = D_00386750[D_0023BD98];
    memset(a, 0, sizeof(Rec40));
    if (D_0023BDA0 == NULL) {
        D_0023BD9C = a;
        D_0023BDA0 = a;
        a->prev = NULL;
        a->next = NULL;
    } else if (at == 0) {
        a->next = D_0023BDA0;
        a->prev = NULL;
        D_0023BDA0->prev = a;
        D_0023BDA0 = a;
    } else {
        a->next = NULL;
        a->prev = D_0023BD9C;
        D_0023BD9C->next = a;
        D_0023BD9C = a;
    }
    return a;
}
#endif

/* Makes effect 0x62 (98) at a point and gives it mark 0x80 (its byte at 0x23E; what the mark does is not known yet).
   The room job that watches a room counter and makes bursts (Job_WatchRoomCounterWithBurstsB) makes one at each
   burst; which effect 98 is on screen is not known yet.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Effect_Spawn62AtPoint(f32 *pos) {
    Obj250L *e = Effect_Spawn(NULL, pos, 0xC, 0x62, 0, 0x1A193,
                                                                       Effect_UpdateSimple);

    if (e != NULL) {
        e->unk23E = 0x80;
    }
}
#endif

/* Answers the first effect of kind `kind` in the first list of live effects (gRenderWorkHead[0], the start of that
   list), or nothing (NULL) when there is none. Nothing in either game's code calls it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
Obj250L *Effect_FindFirstOfKind(s32 kind) {
    Obj250L *p;

    for (p = gRenderWorkHead[0]; p != NULL; p = p->next) {
        if (p->kind == kind) {
            break;
        }
    }
    return p;
}
#endif

/* Answers 1 when a character cannot start item action `what` now, else 0. The item screen and the item actions ask it
   first: what 1 equip, 3 load or combine, 6 use on something in the room (online), 7 use, 9 use on another person;
   2 is let through some of the busy marks. It answers 1 when: one of the character's status bits 0x20, 0x40 or 0x100
   is on (the marks of being held up, not known in detail yet); it is not in action 1 (moving about); a script holds
   its controls (unkBD0); status bit 0x80 is on; status bit 8 or 0x10 is on, except for what 2; or, for 1, 3, 6, 7 and
   9, it is too busy to use an item (Char_TooBusyToUseItem); 7 is also refused on a floor of kind 1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
#if 0
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what) {
    s32 f = o->status;

    if (f & 0x160) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->unkBD0 != 0) {
        return 1;
    }
    if (f & 0x80) {
        return 1;
    }
    if ((f & 0x18) && what != 2) {
        return 1;
    }
    switch (what) {
    case 9:
    case 1:
    case 3:
    case 6:
        if (Char_TooBusyToUseItem(o, what) != 0) {
            return 1;
        }
        break;
    case 7:
        if (Char_TooBusyToUseItem(o, what) != 0) {
            return 1;
        }
        if (o->floorKind == 1) {
            return 1;
        }
        break;
    }
    return 0;
}
#endif

/* Turns on the game's hold-everything mark (gGame's byte 0xBD, seen here as D_0048C01D) to 1: while it is on, the
   computer partners pick no new goals
   and the item-text job ends early. The room script op that picks a paired control action calls it.
   Name: worked out from what it does (first given by a fan's label list; the number in it is the mark's address in
   File 2).
   Games: Both games.
   Versions: Japanese. */
#if 0
void set_control_gate_4bae8d(void) {
    D_0048C01D[0] = 1;
}
#endif

/* Online, when another machine sends where a dog (enemy type 2) is: Enemy_StartSlideToSavedPose runs this from the
   slide-start table (gEnemySlideStarts, row 2). It puts the dog into action 1, step 0xF, its glide to the sent place
   (Dog_GlideToSentPose), without saving where it starts. The same code as Char_StartStepF, the Leechman's. (The name
   says "Char", but only this enemy uses it.)
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Char_StartStepFByTable(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xF);
}
#endif

/* Online, when another machine sends where an enemy of type 30 (not named yet) is: Enemy_StartSlideToSavedPose runs
   this from the slide-start table (gEnemySlideStarts, row 30). It puts the enemy into action 1, step 8, its glide to
   the sent place (Enemy30_GlideToSentPose), without saving where it starts. (The name says "Char", but only this enemy
   uses it.)
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Char_StartStep8(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 8);
}
#endif

/* While a character is drawn (Actor_DrawByKindF2 asks it for each part of its model): when the part being drawn is the
   one the character has picked to show see-through (the part's number is in the character's byte at 0xCA0 in File 1,
   0xCBA in File 2; -1 for none), it sets the drawing colour to white at the character's stored opacity (the next
   byte), so that part is drawn faded. Which parts the game fades this way is not known yet.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Char_SetPartOpacity(Thing *t, s32 selector) {
    s8 sel = FIELD(t, s8, VER(0xCA0, 0xCBA));

    if (sel != -1 && sel == selector) {
        /* drawing setting 0x67, the colour: white, with the opacity in the top byte */
        flSetRenderState(0x67, (FIELD(t, u8, VER(0xCA1, 0xCBB)) << 24) | 0xFFFFFF);
    }
}
#endif

/* Empties the list of the room objects' collision triangles (the flat pieces the game tests walls and floors
   against) before the room's grid (the room cut into squares, each with the triangles inside it) fills it again:
   Grid_SetUpRoom and RoomObj_AddAllCollision call it as a room loads. The count goes to 0 and the list's first entry
   becomes -1, the end mark.
   Games: Both games.
   Versions: Japanese. */
#if 0
void func_005E8600(void) {
    D_0023BEC4 = 0;
    D_0070E6D0[0] = -1;
}
#endif

#ifdef VERSION_F2
s32 f2_func_00688010(Thing *t);
#endif

/* While its enemy set is marked to wither (the set's mark 8), an enemy that is standing (action 1, or action 2 at step
   7) loses 5 health a frame (150 a second at 30 frames a second). An enemy whose health is 0x7FFF (32,767, the mark
   of one that cannot be hurt) or already 0 is left alone. When the loss would kill it: on the machine that runs this
   enemy it goes down (action 3) and the set is marked dead; on any other machine it keeps 1 health and waits for the
   running machine's word. Zombie_Update runs it every frame; the player sees zombies fall.
   The step of action 3 it goes to, by the enemy's variant (byte 4), and the step it saves for the online reaction
   timer (refresh_actor_control_and_store_explicit_substate_candidate): variant 6 goes to step 6 (File 2: 7) and saves 8; variant 9 goes to step
   8 (File 2: 9) and saves 9; any other goes to step 2 and saves 0xB when it will fade out and come back at a respawn
   point, else 2.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the two "leave alone" tests are written as one;
   the game plays the same.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Enemy_Wither(Thing *t) {
    s32 die = 0;
    u8 m;
    s16 hp;

    if (!(gEnemySets[t->set].dead & 8)) {
        return;
    }
    if (t->act[0] == 1 || (t->act[0] == 2 && t->act[1] == 7)) {
    } else {
        return;
    }
    hp = t->hp;
    if (hp == 0x7FFF || hp <= 0) { /* cannot be hurt, or already down */
        return;
    }
    t->hp = hp - 5;
    if (hp > 0) {
        if (t->hp <= 0) {
            if (Enemy_IsRunByThisMachine(t)) {
                die = 1;
            } else {
                die = 0;
                t->hp = 1;
            }
        }
    }
    if (die) {
        if (t->unk4 == 6) {
#ifdef VERSION_F2
            t->act[1] = 7;
            t->posture = 2;
            m = 8;
#else
            t->act[1] = 6;
            m = 8;
            t->posture = 2;
#endif
        } else if (t->unk4 == 9) {
            m = 9;
            t->act[1] = VER(8, 9);
            t->posture = 1;
        } else {
            t->act[1] = 2;
            t->posture = 1;
#ifdef VERSION_F2
            if (f2_func_00688010(t)) {   /* File 2's own version */
                m = 0xB;
            } else {
                m = 2;
            }
#else
            if (Zombie_IsDeadToRespawn(t)) {
                m = 0xB;
            } else {
                m = 2;
            }
#endif
        }
        refresh_actor_control_and_store_explicit_substate_candidate(t, m);
        gEnemySets[t->set].dead = 1;
        t->act[0] = 3;
        t->act[2] = 0;
        t->act[3] = 0;
        Zombie_SetWait(t);
        Enemy_SetEventCode(t, 1);
    }
}
#endif

/* Does nothing. It fills a row of a list of functions (a table the game picks a function from by number) where that
   row needs no work; Door_SetLockedAndBindPose names it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Overlay_EmptyStub(void) {
}
#endif

#ifndef VERSION_F2
/* A zone's function, when a player touches a shutter or a lock (any other character is ignored). A shutter (zone kind
   2) gets 200 lock points, the item screen's status line is closed, and the player starts door action 0x2A (the row
   of the door-animation table D_006E78F0 it plays, here pushing the shutter). A lock (kind 6) loses the points the
   lock pick's roll gives (Lockpick_RollProgress, by the tool used); at 0 it opens: the player plays door action 0x2C,
   this console's player sees text line 2 after 40 frames for 60 frames (2 seconds), and the lock's flag is set (an
   event flag, or a player flag). Otherwise the player plays door action 0x2B (a failed try) and sound 0xD (bank 1)
   plays at the lock. Last, the player is placed at the zone's stand spot and heading.
   Name: worked out from what it does.
   How the games differ: File 2's copy is Zone_StepShutterHit (collision_proxies_f2.c).
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Zone_StepShutterHit(ShutterZone *z) {
    DrawObjFull *o = z->who;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    switch (z->kind) {
    case 2:
        o->doorAction = 0x2A;
        z->lock = 200;
        clear_gameplay_ui_owner_gate_and_close_candidate();
        o->doorPending = 1;
        break;
    case 6:
        if (z->lock != 0) {
            z->lock -= (s16)Lockpick_RollProgress(z->power, o->usedSlot);
            if (z->lock <= 0) {
                o->doorAction = 0x2C;
                if (is_locally_controlled_actor(o) != 0) {
                    TimedText_ShowMode2Delayed(2, 0x28, 0x3C);
                }
                if (z->flagScope == 0) {
                    EvFlag_PutAsOurs(z->flagId, 1);
                } else if (z->flagScope == 1) {
                    if (is_session_offline() == 1) {
                        PlayerFlag_Put(z->flagId, 1, o->kind);
                    } else {
                        PlayerFlag_Put(z->flagId, 1, 0);
                    }
                }
                o->doorPending = 1;
            } else {
                o->doorAction = 0x2B;
                o->doorPending = 0;
                request_bank1_sound_no_owner(&z->standPos.x, 0xD);
            }
        }
        break;
    }
    o->standHeading = z->standHeading;
    *(ShutterStandPos *)o->standPos = z->standPos;
    o->doorPending = 1;
}
#endif
#endif

#ifndef VERSION_F2
/* Each frame of the room camera's height-curve view (special view 5; Camera_AskForKind5View asks for it): after its
   wait, it raises or lowers the camera's eye and look-at point together (gCameraPos[1], the eye's height, and
   gCameraPos[4], the look-at point's height) by a curve: a list of heights at set frames (one of two lists,
   D_0023A91C), read between its points and times the scale. The curve starts over when it runs out. It stops at its
   time (maxAge frames, 30 a second; -1 for no end) or when the special view changes. The player sees the view bob or
   shake, for example as Thanatos bursts in.
   Steps: 0 the wait; 1 follow the curve.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Task_StepCamHeightCurve(void *taskIn) {
    CamHeightTask *t = (CamHeightTask *)taskIn;
    CamHeightKey *k;
    f32 delta;

    if (D_003AEF75[0] != 5) {
        Task_Free(t);
        return;
    }
    switch (t->step) {
    case 0:
        if (--t->age >= 0) {
            break;
        }
        t->frame = 0;
        t->keyIdx = 0;
        t->age = 0;
        t->step++;
    case 1:
        k = &D_0023A91C[t->bank][t->keyIdx];
        delta = ((k[1].val - k[0].val) * (f32)(t->frame - k[0].frame)) / (f32)(k[1].frame - k[0].frame);
        delta += k[0].val;
        delta *= t->scale;
        gCameraPos[1] += delta;
        gCameraPos[4] += delta;
        t->frame++;
        if (t->maxAge != -1) {
            t->age++;
            if (t->age >= t->maxAge) {
                Task_Free(t);
                break;
            }
        }
        if (k[1].frame < t->frame) {
            t->keyIdx++;
            if (k[2].frame == -1) {
                t->frame = 0;
                t->keyIdx = 0;
            }
        }
        break;
    }
}
#endif
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u8 D_006D54F0[8] = {
    0x10, 0, 0, 0, 0x97, 3, 0x97, 3,
};
