/* BOTH GAMES | game > player > player_6.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "item.h"
#include "gamedecl.h"
#include "talkcond.h"

extern u8 D_006D5958[];
extern u8 D_006D5968[];
extern u8 D_006D5998[];
extern u8 D_006D59A8[];
void Char_ClearStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
s32 Char_TakeMotionChange(DrawObjFull *o);
void activate_actor_animation_track_banks(void *o);   /* a DrawObjFull or a Thing */
void or_primary_animation_track_flags_82(DrawObjFull *o);
void InteractionJob_FinishForPlayer(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */

typedef struct {
    u8 kind;            /* 0x00 */
    u8 len;             /* 0x01 */
    u8 unk2;
    u8 unk3;
    u8 data[0x3C];      /* 0x04 */
} CharMsg;

typedef struct {
    s8 used;
    u8 room;
    u8 unk2[0x16];
    s8 x;               /* 0x18 */
    s8 y;               /* 0x19 */
    u8 unk1A[0x3C - 0x1A];
} PlacedSlot;

/* An item message to the server (8 bytes). */
typedef struct {
    u8 kind;            /* 1 ask to pick up, 2 give up ... */
    u8 len;
    u8 unk2;
    u8 unk3;
    u8 item;
    u8 who;             /* the player's id */
    u8 req;             /* the request's number */
    s8 dir;             /* the heading's high byte (3, 5) */
} ItemMsg;

/* The message's bytes by their place in the original's stack frame (the message is at 0x50). */
#define M8(off) (*(u8 *)&m.data[(off) - 0x54])

#define M16(off) (*(s16 *)&m.data[(off) - 0x54])
#define M32(off) (*(s32 *)&m.data[(off) - 0x54])
#define MF(off) (*(f32 *)&m.data[(off) - 0x54])

extern s8 D_0048BF88;
extern u16 D_0023BF0C;          /* the last kind sent */
extern DrawObjFull gPlayers[];
extern PlacedSlot gRoomObjects[32];

s32 is_session_submode_1_or_2(void);
s32 get_first_room_owner(u16 room);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
DrawObjFull *func_00634C00(s32 i);
void flMemcpy(void *dst, void *src, s32 size);
s32 is_locally_controlled_actor(DrawObjFull *o);
f32 Virus_ToPercent(u32 n);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);

extern u8 gClaimHolders[];
extern s16 gClaimTimes[];
extern s16 D_0048AE50[];
extern s16 gClaimCounts[];

u8 D_006D59A0[16] = {
    0x10, 0, 0, 0, 0x7F, 3, 0x7F, 3, 0x10, 0, 0, 0, 0x7C, 3, 0x7C, 3,
};

u8 D_006D59B0[16] = {
    0x10, 0, 0, 0, 0x7D, 3, 0x7D, 3, 0x10, 0, 0, 0, 0x83, 3, 0x83, 3,
};

u32 gVirusMax[8] = {
    0x00024EA0u, 0x00042CC0u, 0x000189C0u, 0x00054600u, 0x00054600u, 0x00031380u,
    0x00054600u, 0x000189C0u,
};

/* Plays the motion D_006D5958 of action 0x30, ends the player's job that waits for it and puts the actor back in action
   1, standing (motion 0x2050); a pending motion change puts it back at once.
   File 1 only. */
void play_action30_descriptor709288(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5958, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        InteractionJob_FinishForPlayer(o);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* As play_action30_descriptor709288, with the motion D_006D5968.
   File 1 only. */
void play_action30_descriptor709298(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5968, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        InteractionJob_FinishForPlayer(o);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Plays the motion D_006D5998 of action 0x30 and stays in it.
   File 1 only. */
void hold_action30_descriptor7092c8(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5998, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays the motion D_006D59A0 of action 0x30, then puts the actor in action 1, substate 0xC8.
   Both games. */
void play_ba0_ba4_flagged_action30(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D59A0, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0xC8;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Plays the motion D_006D59A8 of action 0x30 and stays in it.
   File 1 only. */
void hold_action30_descriptor7092d8(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D59A8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* As play_ba0_ba4_flagged_action30, with the motion D_006D59B0 and substate 0xC5.
   Both games. */
void play_ba0_ba4_flagged_action30_c5(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D59B0, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0xC5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

#ifdef VERSION_F1
extern u8 D_006D59B8[];
void Char_DropHeldItems(DrawObjFull *o, s32 a);

/* The model's root part, whose offset the sinking sequence moves. */
typedef struct {
    u8 pad0[0x70];
    f32 offset[3];          /* 0x70 */
} SinkRoot;

/* Plays the motion D_006D59B8 of action 0x30, then sinks the model's root (falling faster each frame) for 60 frames
   (120 at the full frame rate) and dies: health 0, the held items dropped, action 4 step 5, and the state sent.
   File 1 only. */
void Char_StepSinkToDeath(DrawObjFull *o) {
    SinkRoot *root;

    o->moveFlags |= 0x1F;
    o->status |= 0x800000;
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D59B8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
            o->timer0 = gOptions.halfRate ? 0x3C : 0x78;
            o->accel[0] = 0.0f;
            o->accel[1] = -8.0f / (f32)(gOptions.halfRate ? 1 : 2);
            o->accel[2] = 0.0f;
            root = (SinkRoot *)o->model->unk828;
            root->offset[0] += o->accel[0];
            root->offset[1] += o->accel[1];
            root->offset[2] += o->accel[2];
            o->accel[1] += -2.0f / (f32)(gOptions.halfRate ? 1 : 2);
        }
        break;
    case 3:
        if (--o->timer0 != 0) {
            root = (SinkRoot *)o->model->unk828;
            root->offset[0] += o->accel[0];
            root->offset[1] += o->accel[1];
            root->offset[2] += o->accel[2];
            o->accel[1] += -2.0f / (f32)(gOptions.halfRate ? 1 : 2);
            break;
        }
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        InteractionJob_FinishForPlayer(o);
        o->status |= 0x120;
        o->hp = 0;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->status |= 0x1000;
        serialize_actor_state_message_candidate(o, 1);
        break;
    }
}
#endif

/* Player i's health in four steps: 0 from 75%, 1 from 50%, 2 from 25%, 3 below. */
/* likely: Player_GetHealthLevel (high; a player's health in four steps;
   not applied: another overlay has its own function at this address)
   Both games. */
s32 Player_GetHealthLevel(s32 i) {
    DrawObjFull *p = &gPlayers[i];
    f32 v;

    if (p->maxHp != 0) {
        v = (f32)p->hp / (f32)p->maxHp;
    } else {
        v = 1.0f;
    }
    if (v >= 0.75f) {
        return 0;
    }
    if (v >= 0.5f) {
        return 1;
    }
    if (v >= 0.25f) {
        return 2;
    }
    return 3;
}

/* Player i's virus gauge in four steps: 0 below 50%, 1 below 80%, 2 below 90%, 3.
   Both games. */
s32 Player_GetVirusLevel(s32 i) {
    DrawObjFull *p = &gPlayers[i];
    s32 v = 100.0f * ((f32)(u32)p->virus / (f32)gVirusMax[p->character]);

    if (v >= 90) {
        return 3;
    }
    if (v >= 80) {
        return 2;
    }
    return v >= 50;
}

/* Whether o (action 1) is in one of the steps that count as standing for the others.
   File 1 only. */
s32 test_actor_action_one_substate_admission_set_candidate(DrawObjFull *o) {
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x31:
        case 0x32:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0x24:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            return 1;
        }
        break;
    }
    return 0;
}

/* (Online) the message for our virus passing 50, 70 or 90% (0x21-0x23) going from to to.
   Both games. */
void notify_progression_gauge_threshold_crossings_candidate(DrawObjFull *o, u32 from, u32 to) {
    f32 a;
    f32 b;

    if (is_locally_controlled_actor(o)) {
        a = Virus_ToPercent(from);
        b = Virus_ToPercent(to);
        if (a < 50.0f && !(b < 50.0f)) {
            Log_EventRecordWithValues(0x21, 0, 0);
            return;
        }
        if (a < 70.0f && !(b < 70.0f)) {
            Log_EventRecordWithValues(0x22, 0, 0);
            return;
        }
        if (a < 90.0f && !(b < 90.0f)) {
            Log_EventRecordWithValues(0x23, 0, 0);
            return;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Our player's virus gauge, in % (o isn't used).
   File 1 only. */
f32 Player_GetVirusPercent(DrawObjFull *o) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];

    return 100.0f * ((f32)(u32)p->virus / (f32)gVirusMax[p->character]);
}

/* A virus count n as our player's %.
   Both games. */
f32 Virus_ToPercent(u32 n) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];

    return 100.0f * ((f32)n / (f32)gVirusMax[p->character]);
}

/* That in four steps: 0 below 50%, 1 below 80%, 2 below 90%, 3.
   Both games. */
u8 classify_selected_actor_stat_percent(DrawObjFull *o) {
    f32 v = Player_GetVirusPercent(o);
    u8 r;

    if (!(v < 90.0f)) {
        r = 3;
    } else if (!(v < 80.0f)) {
        r = 2;
    } else if (!(v < 50.0f)) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

/* Action 1, substates 0x4D to 0x4F: holds motion 0x1011 while standing still (0x4D) or turning one way (0x4E) or the
   other (0x4F); a pending motion change goes to substate 0x4A.
   File 1 only. */
void actor_action_one_states4d_4e_4f(DrawObjFull *o) {
    o->moveFlags |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x4D:
        break;
    case 0x4E:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x4F:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->motionKind = 0x22;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        if (o->motion != 0x1011) {
            Char_StartMotion(o, 0x1011, 0.0f, 40.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* As actor_action_one_states4d_4e_4f, for substates 0x50 to 0x52 and motion 0x1015.
   File 1 only. */
void actor_action_one_states50_51_52(DrawObjFull *o) {
    o->moveFlags |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x50:
        break;
    case 0x51:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x52:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->motionKind = 0x24;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        if (o->motion != 0x1015) {
            Char_StartMotion(o, 0x1015, 0.0f, 40.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* About item: online, our player tells the server (kinds 1, 3, 5 are new requests, answered in
   unkB34); offline those are granted at once.
   Both games. */
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, u8 kind, u8 item) {
    ItemMsg m;

    memset(&o->serverAnswer, 0, 4);
    if (is_session_submode_1_or_2() == 1) {
        if (o->type == 0 && o->kind == gGame.playerNo && item != 0) {
            m.unk3 = 0;
            m.unk2 = 0;
            switch (kind) {
            case 1:
                o->requestId = ++o->lastRequest;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 2:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 3:
                o->requestId = ++o->lastRequest;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.dir = o->unk92 >> 8;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 4:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 5:
                o->requestId = ++o->lastRequest;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.dir = o->unk92 >> 8;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 6:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            }
            func_001AF000(o->kind + 1, &m, 1, 4);
        }
    } else {
        switch (kind) {
        case 1:
            o->serverAnswer = 1;
            break;
        case 3:
            o->serverAnswer = 1;
            break;
        case 5:
            o->serverAnswer = 1;
            break;
        }
    }
}

/* The server's answer r (1 yes, 2 no) to player to's (1-based) item request req.
   File 1 only. */
void set_actor_room_object_reply_code(s32 to, s32 r, s32 req) {
    DrawObjFull *p;

    if (is_session_submode_1_or_2() != 0) {
        p = &gPlayers[to - 1];
        p->serverAnswer = r;
        p->serverAnswerTo = req;
    }
}

/* Tells who holds a timed claim slot: 0 the owner (online: us, with its two values at 0x48AE50 and 0x48AE70 equal),
   1 nobody (its value at 0x48AE30 is 0), 2 someone else.
   Both games. */
s32 classify_timed_claim_slot_with_explicit_owner_fallback(s32 slot, s32 owner) {
    if (is_session_offline() == 1 || is_session_submode_1_or_2() == 0) {
        if ((u8)owner == gClaimHolders[slot]) {
            return 0;
        }
    } else if (gGamePlayerNo[0] == gClaimHolders[slot]) {
        if (gClaimCounts[slot] == D_0048AE50[slot]) {
            return 0;
        }
    }
    return gClaimTimes[slot] == 0 ? 1 : 2;
}
