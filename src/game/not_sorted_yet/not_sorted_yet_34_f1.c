/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_34_f1.c */
/* GAME.BIN (File 1): motion crossing dispatchers. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "vu0.h"

/* A label the code reads by its absolute address. */
extern u8 gGamePlayerNo[];

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x8 - 0x0];
    u8 unk8;                    /* 0x8 */
    u8 unk9;                    /* 0x9 */
    u8 unkA;                    /* 0xA */
    u8 padB[0x1E4 - 0xB];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[VER(0xBCD, 0xBCD) - VER(0x264, 0x264)];
    u8 unkBCD;                  /* 0xBCD */
    u8 padBCE[0xCE2 - 0xBCE];
    u8 unkCE2;                  /* 0xCE2 */
    u8 padCE3[VER(0xF78, 0xF78) - VER(0xCE3, 0xCE3)];
    s32 unkF78;                 /* 0xF78 */
    u8 padF7C[0xF80 - 0xF7C];
    s32 unkF80;                 /* 0xF80 */
} MotionActor;

void MotEvent_Attack(s32 frame, MotionActor *t, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, MotionActor *t, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 unused, s32 se, f32 speed);

/* Plays the footsteps, sounds, effects and attack events of the motions in motion set 6 as their listed frames
   pass.
   File 1 only. */
void dispatch_ce_six_primary(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].motion) {
    case 0x65:
        MotEvent_Footstep(0x2E, t, 0, speed);
        MotEvent_Footstep(0x66, t, 0, speed);
        MotEvent_Effect(0x2E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x66, t, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, t, 0, speed);
        MotEvent_Footstep(0x46, t, 0, speed);
        MotEvent_Footstep(0x72, t, 0, speed);
        MotEvent_Footstep(0xA0, t, 0, speed);
        MotEvent_Effect(0x1C, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x14, t, 1, speed);
        MotEvent_Footstep(0x2A, t, 1, speed);
        MotEvent_Sound(0x2E, t, 2, 8, speed);
        MotEvent_Effect(0x14, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x2A, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x172:
        MotEvent_Footstep(0x14, t, 0, speed);
        break;
    case 0x174:
        MotEvent_Footstep(0x10, t, 0, speed);
        break;
    case 0x12C:
        MotEvent_Footstep(0xE, t, 0, speed);
        MotEvent_Sound(0x10, t, 2, 3, speed);
        break;
    case 0x12D:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
        MotEvent_Sound(0xE, t, 2, 3, speed);
        MotEvent_Attack(0xA, t, 2, 0, speed);
        MotEvent_Attack(0x12, t, 3, 0, speed);
        break;
    case 0x12E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 1, speed);
        MotEvent_Sound(0x12, t, 2, 3, speed);
        MotEvent_Attack(0xE, t, 2, 0, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    case 0x12F:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 1, speed);
        MotEvent_Sound(0xA, t, 2, 3, speed);
        MotEvent_Attack(6, t, 2, 0, speed);
        MotEvent_Attack(0xE, t, 3, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x173:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        break;
    }
    switch ((u16)t->layers[0].motion) {
    case 0x17A:
        MotEvent_Footstep(4, t, 0, speed);
        MotEvent_Footstep(0x1A, t, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep(0x14, t, 0, speed);
        MotEvent_Footstep(0x24, t, 0, speed);
        break;
    }
}

/* Plays the footsteps, sounds and effects of the motions in motion set 8 as their listed frames pass.
   File 1 only. */
void dispatch_ce_eight_motion_surface(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].motion) {
    case 0x65:
        MotEvent_Footstep(0x24, t, 0, speed);
        MotEvent_Footstep(0x4C, t, 0, speed);
        MotEvent_Effect(0x24, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x4C, t, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x16, t, 0, speed);
        MotEvent_Footstep(0x4E, t, 0, speed);
        MotEvent_Footstep(0x84, t, 0, speed);
        MotEvent_Footstep(0xB4, t, 0, speed);
        MotEvent_Effect(0x16, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x84, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB4, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1A, t, 1, speed);
        MotEvent_Footstep(0x32, t, 1, speed);
        MotEvent_Footstep(0x4A, t, 1, speed);
        MotEvent_Sound(0x34, t, 2, 8, speed);
        MotEvent_Effect(0x1A, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x32, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x4A, t, 6, 0x81, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
    case 0x173:
    case 0x177:
    case 0x179:
        break;
    case 0x12C:
        MotEvent_Sound(0xA, t, 0, 0x10, speed);
        MotEvent_Footstep(0xE, t, 0, speed);
        MotEvent_Footstep(0x10, t, 0, speed);
        MotEvent_Footstep(0x20, t, 4, speed);
        break;
    case 0x12D:
        MotEvent_Footstep(4, t, 4, speed);
        MotEvent_Footstep(8, t, 4, speed);
        MotEvent_Footstep(0x16, t, 4, speed);
        MotEvent_Footstep(0x24, t, 4, speed);
        MotEvent_Footstep(0x30, t, 4, speed);
        MotEvent_Footstep(0x3E, t, 4, speed);
        break;
    case 0x12E:
        MotEvent_Footstep(0xC, t, 0, speed);
        MotEvent_Footstep(0x1E, t, 0, speed);
        MotEvent_Footstep(0x2A, t, 0, speed);
        break;
    }
}

/* Plays the footsteps, sounds, effects and attack events of the motions in motion set 5 as their listed frames
   pass.
   File 1 only. */
void dispatch_ce_five_motion_events(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].motion) {
    case 0x65:
        MotEvent_Footstep(0x18, t, 0, speed);
        MotEvent_Footstep(0x46, t, 0, speed);
        MotEvent_Footstep(0x74, t, 0, speed);
        MotEvent_Effect(0x18, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x74, t, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, t, 0, speed);
        MotEvent_Footstep(0x46, t, 0, speed);
        MotEvent_Footstep(0x72, t, 0, speed);
        MotEvent_Footstep(0xA0, t, 0, speed);
        MotEvent_Effect(0x1C, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1E, t, 1, speed);
        MotEvent_Footstep(0x36, t, 1, speed);
        MotEvent_Sound(0x2A, t, 2, 8, speed);
        MotEvent_Effect(0x1E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
    case 0x126:
        break;
    case 0x12D:
        MotEvent_Footstep(0x18, t, 0, speed);
        MotEvent_Footstep(0x2A, t, 0, speed);
        MotEvent_Footstep(0x4E, t, 0, speed);
        MotEvent_Sound(0xE, t, 2, 3, speed);
        if (t->unk9 == 0xF) {
            MotEvent_Attack(0xA, t, 0, 0x79, speed);
        } else {
            MotEvent_Attack(0xA, t, 0, 0x7D, speed);
        }
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    }
}

extern DrawObjFull gPlayers[];
typedef union {
    f32 f;
    u8 b[4];            /* the same word, a byte per player */
} PlayerBytes;
extern PlayerBytes D_0023A878;
u8 *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(u8 *proxy);
void Job_Clear(void *j);

/* Hands the kind-1 zone with id 0 to this machine's player (stores the player in it), runs the zone's function and
   ends the job.
   File 1 only. */
void Job_RunKind1ZoneForLocalPlayer(void *job) {
    PlayerBytes v = D_0023A878;
    u8 *proxy;

    proxy = find_linked_interaction_proxy_kind_one_by_id_candidate(0);
    *(s32 *)(proxy + 0x48) = v.b[*(u8 *)gGamePlayerNo];
    *(u8 **)(proxy + 0x34) = (u8 *)gPlayers + *(u8 *)gGamePlayerNo * CHARACTER_SIZE;
    proxy[0x3E] = proxy[0x31];
    dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(proxy);
    Job_Clear(job);
}
typedef struct {
    u8 pad0[0x12];
    s16 cursor;                 /* 0x12 */
    s16 digit[4];               /* 0x14 */
} CodeEntry;

typedef struct {
    u8 style;                   /* 0x31 selected, 0x37 not */
    u8 unk1;
    u8 hi;
    u8 lo;
    u8 unk4[2];
} CodeCell;

typedef struct {
    u8 unk0[8];
    CodeCell cell[4];           /* 0x8 */
} CodeLine;

extern CodeLine *D_0070E2A4[];
extern u8 D_0023A860[2];
extern u8 D_0023A864[2];

/* The two-byte character code step places after the pair's first one.
   File 1 only. */
static inline u16 DigitCode(const u8 *pair, u8 step) {
    u16 hi = pair[0] << 8;
    u16 code = hi | pair[1];

    return code + step;
}

/* match: built as -O4,s */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* Fills the four cells of the code line: the selected one in the highlight style, each with the glyph code of its
   digit (digits from 10 up use the second table).
   File 1 only. */
void CodeEntry_WriteCellsWithLetters(CodeEntry *e) {
    s32 i;
    CodeLine *line = D_0070E2A4[0];

    for (i = 0; i < 4; i++) {
        s16 d;
        u16 code;

        line->cell[i].style = i == e->cursor ? 0x31 : 0x37;
        d = e->digit[i];
        code = d < 10 ? DigitCode(D_0023A860, d) : DigitCode(D_0023A864, d - 10);
        line->cell[i].hi = (u16)code >> 8;
        line->cell[i].lo = (u16)code;
    }
}
#pragma pop
s32 is_locally_controlled_actor(void *o);
#include "room.h"
#include "job.h"
#include "message.h"

/* The actor a door or pickup contact proxy acts on. */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;                    /* 0x2: the contact's group */
    u8 player;                  /* 0x3 */
    u8 pad4[0x34 - 0x4];
    struct ContactOwner *owner; /* 0x34 */
    u8 pad38[0xAB8 - 0x38];
    s8 unkAB8;                  /* 0xAB8 */
    u8 unkAB9;                  /* 0xAB9: the message */
    s8 unkABA;                  /* 0xABA */
    s8 unkABB;                  /* 0xABB: the model */
    f32 stand[3];               /* 0xABC */
    s32 unkAC8;                 /* 0xAC8 */
    f32 unkACC;                 /* 0xACC */
    s8 unkAD0;                  /* 0xAD0 */
    s8 unkAD1;                  /* 0xAD1 */
    u8 padAD2[VER(0xC82, 0xC82) - VER(0xAD2, 0xAD2)];
    u8 unkC82;                  /* 0xC82: the item slot in hand */
} ContactActor;

struct ContactOwner {
    u8 pad0[0x85C];
    s32 unk85C;                 /* 0x85C */
};

/* A contact proxy: its door, its answer and what the touch costs or sets. */
typedef struct {
    u8 pad0[0x34 - 0x0];
    ContactActor *actor;        /* 0x34 */
    u8 pad38[0x3E - 0x38];
    u8 kind;                    /* 0x3E */
    u8 pad3F;
    s32 slot;                   /* 0x40 */
    u8 part;                    /* 0x44 */
    u8 pad45[0x48 - 0x45];
    s32 door;                   /* 0x48 */
    s32 heading;                /* 0x4C */
    s32 id;                     /* 0x50 */
    u8 pad54[0x58 - 0x54];
    s32 mode;                   /* 0x58 */
    u8 pad5C[0x64 - 0x5C];
    s16 hp;                     /* 0x64 */
    s16 power;                  /* 0x66 */
    u16 text;                   /* 0x68 */
    s32 item;                   /* 0x6C */
    u8 pad70[0x72 - 0x70];
    s8 unk72;                   /* 0x72 */
    u8 pad73;
    u16 unk74;                  /* 0x74 */
} ContactProxy;

extern u8 D_004747C1[][0x60];
extern u16 gRoomItemId[][0x1E];
extern u16 gOptionsRoom[];
extern Vec3 D_006D7600[];
extern Vec3 D_006D7630[];
extern Vec3 D_006D7660[];
extern Vec3 D_006D7690[];

void RoomCamera_SetOverride(s32 a);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 is_locally_controlled_actor(void *o);
void TimedText_ShowMode2Delayed(s32 a, s32 b, s32 c);
void TimedText_ShowMode0Delayed(u16 text, s32 a, s32 b, s32 c);
void request_bank1_sound_no_owner(s32 pos, s32 id);
void consume_matching_primary_inventory(void *o, u16 item);
s16 Lockpick_RollProgress(s16 power, u8 slot, s32 a);
s32 Door_ChooseSoundCode(u8 part, s32 a);
void route_eight_byte_type_seven_three(u8 room, u8 slot, s32 a, s32 b);
void Door_SetLockedTold(u8 room, u8 slot, s32 a);
void set_missing_session_flag(s32 kind, s32 number);

#define CONTACT_MTX(p) ((f32 *)&D_00470090.partMtx[(p)->part])


extern u8 D_0023A880[5];        /* the rooms where a player counts as present */
extern u32 D_0048ACD0[];
extern u32 gEventFlags[];        /* the event flags */
extern u8 D_00477969[];         /* the actors' byte at 0xB99, 0x10E0 apart */
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
/* A job that decides which player an event belongs to and sets the event and player flags for that player; then, if
   another player is still in the game in room 20, it sets that player's flags. With first argument 0x18 player 0
   gets the event 3 times in 4 and nobody otherwise; with others the first of players 1 and 2 who is in the game and
   in one of five rooms gets it. Ends at once when event flag 47 is set.
   File 1 only. */
void Job_GiveEventToPlayer(Job *j) {
    s32 who = 0;
    s32 i;
    s32 k;
    u32 bit;
    DrawObjFull *p;

    if (gEventFlags[2] & 0x8000) {
        Job_Clear(j);
        return;
    }
    if (j->args[0] == 0x18) {
        if (random_number(1) & 3) {
            EvFlag_PutAsOurs(j->args[3], 1);
            PlayerFlag_Put(j->args[4], 1, 0);
            PlayerFlag_Put(0x85, 1, 0);
            bit = j->args[2];
            who = 1;
            D_0048ACD0[bit >> 5] |= 1 << (bit & 0x1F);
        }
    } else {
        for (i = 1; i < 3; i++) {
            p = &gPlayers[i];
            if ((u8)Char_IsOutOfGame(p, 0) || (p->status & 8)) {
                continue;
            }
            for (k = 0; k < 5; k++) {
                if (D_0023A880[k] == gPlayers[i].room) {
                    EvFlag_PutAsOurs(j->args[3], 1);
                    ((u8 *)&D_0048AC10)[j->args[3] + 0xFD0] = i + 1;   /* per event flag: who set it + 1 */
                    PlayerFlag_Put(j->args[4], 1, i);
                    PlayerFlag_Put(i + 0x85, 1, 0);
                    who = i + 1;
                    k = 100;
                    i = 100;
                }
            }
        }
    }
    if (who != 0) {
        for (i = 0; i < 3; i++) {
            p = &gPlayers[i];
            if (!(u8)Char_IsOutOfGame(p, 0) && p->room == 0x14 && i != who - 1) {
                if (who != 1) {
                    PlayerFlag_Put(0x54, 1, 0);
                }
                PlayerFlag_Put(0x8B, 1, 0);
                PlayerFlag_Put(D_00477969[i * CHARACTER_SIZE] + 0x88, 1, 0);
                PlayerFlag_Put(j->args[4], 0, who - 1);
                break;
            }
        }
    }
    Job_Clear(j);
}
