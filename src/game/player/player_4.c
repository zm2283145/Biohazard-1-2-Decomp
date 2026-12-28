// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > player_4.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"

extern u8 D_006D5820[];
extern u8 D_006D5920[];
extern u8 D_006DC328[];
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
s32 Char_TakeMotionChange(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

typedef struct {
    u8 used;            /* 0x00 */
    u8 type;            /* 0x01 */
    u8 unk2;
    u8 owner;           /* 0x03: player + 1, or 0xFF */
    s16 id;             /* 0x04 */
    u8 state;           /* 0x06 */
    u8 operation;       /* 0x07 */
    s8 targetRoom;      /* 0x08 */
    u8 delaySeconds;    /* 0x09 */
    u8 padA[0x10 - 0xA];
    u16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 unk18[4];
} Mark;                 /* 0x1C */

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    u8 data[0x6C];
} NetMsg;

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    s8 i;
    s8 take;
    s16 count;
    u8 pad[0x28];
} LockMsg;

typedef struct {
    u8 unk0[0x210];
    u8 owner[0x10];         /* 0x210 */
    s16 timer[0x10];        /* 0x220 */
    s16 unk240[0x10];       /* 0x240 */
    u8 unk260[0x3A4 - 0x260];
    u16 rooms[0x40][6];     /* 0x3A4: per room, [0] its switches done (D_0048AFB4) */
} SceneData210;

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    s8 a;
    s8 b;
    s8 c;
    u8 pad;
    s16 d;
    u8 data[0x24];
} OwnerMsg;

typedef struct {
    u8 unk0[0x1214];
    u8 unk1214[4];
    u8 unk1218[4];
    u16 unk121C[4];
} SceneData1214;

typedef struct {
    s32 n;              /* 0x00: queued */
    s32 changes;        /* 0x04 */
    u8 msg[0x40][5];    /* 0x08 */
} MarkQueue;

typedef struct {
    u8 type;
    u8 len;
    u8 unk2[2];
    s16 id;
    s8 on;
    u8 unk7[0x29];
} FlagMsg;

/* Each frame: the room's switches being worked (their progress at D_00470090 + 0x4700) move
   on (RoomCounter_Decrease), and the switches their zones stand for; online, the changes go out in
   one message (up to 10). */

typedef struct {
    u8 room;
    u8 bit;
    s16 value;
} SwitchMove;

typedef struct {
    u8 type;            /* 0x0 */
    u8 len;             /* 0x1 */
    u8 unk2[2];
    u8 n;               /* 0x4 */
    u8 unk5[3];
    SwitchMove e[10];   /* 0x8 */
} SwitchMsg;

typedef struct {
    u8 unk0[0x30];
    u8 kind;            /* 0x30 */
    u8 unk31[0x44 - 0x31];
    s32 room;           /* 0x44 */
    s32 bit;            /* 0x48 */
} SwitchZoneRef;

typedef struct {
    u8 unk0[VER(0x4700, 0x4F00)];
    s16 sw[VER(0x18, 0x20)];   /* 0x4700 / 0x4F00: per switch, how far it is worked */
} RoomSwitches;

/* Which net player (+ 1, 0xFF: none) has the room a mark's thing is in: a player's (type 0),
   a D_003614F0 record's (1) or an enemy set entry's (2). */
typedef struct {
    u8 unk0;
    u8 room;            /* 0x01 */
    u8 unk2[0x78 - 2];
} Rec3614F0;

typedef struct {
    u8 unk0[0x22];
    u8 room;            /* 0x22 */
    u8 unk23[0x60 - 0x23];
} EnemySetRoom;

typedef struct {
    u8 unk0;
    u8 room;            /* 0x01 */
    u8 unk2[2];
    u16 model;          /* 0x04: the NPC's model + 1 */
    u8 unk6[2];
    Vec3 pos;           /* 0x08 */
    u16 unk14;          /* 0x14: heading */
    u16 unk16;          /* 0x16: health */
    u8 unk18[0x1E - 0x18];
    u8 unk1E;           /* 0x1E */
    u8 unk1F;
    u8 unk20;           /* 0x20 */
    u8 unk21;           /* 0x21 */
    u8 unk22[2];
    s8 unk24;           /* 0x24 */
    s8 unk25;           /* 0x25 */
    u8 unk26[2];
    s32 unk28;          /* 0x28 */
    u8 unk2C[4];
    s32 unk30;          /* 0x30 */
    u8 unk34[0x78 - 0x34];
} ThingRec;             /* 0x78 */

/* An NPC's message: its header, then what each kind carries. */
typedef struct {
    u16 model;          /* 0x04 */
    u8 b6;              /* 0x06 */
    u8 b7;              /* 0x07 */
    union {
        struct {
            s32 state;
            s32 w;
            u16 hp;
        } k0;
        struct {
            s32 state;
            f32 pos[3];
            s32 w;
            u16 dir;
        } k1;
        struct {
            s32 state;
            f32 pos[3];
            u16 dir;
            u16 hp;
            s32 w;
            s32 b;
        } k6;
        struct {
            f32 pos[3];
            u16 dir;
        } k7;
    } u;
    u8 unk2C[4];
} NpcBody;

typedef struct {
    u8 kind;            /* 0x00 */
    u8 size;            /* 0x01 */
    u8 from;            /* 0x02: the sender's player number */
    u8 unk3;
    NpcBody b;          /* 0x04 */
} NpcMsg;               /* 0x30 */

typedef struct {
    u8 unk0[0x820];
    s16 n;              /* 0x820 */
    s16 unk822;
    s16 ids[1];         /* 0x824 */
} MarkIdList;

extern Mark gRoomEntityRegistry[0x40];
extern u8 gClaimHolders[0x10];         /* holder, 0xFF none */
extern s16 gClaimTimes[8];
extern s16 gClaimCounts[8];
extern SceneData210 D_0048AC10;
extern u32 D_0023BE14;              /* players */
extern DrawObjFull gPlayers[8];
extern u8 D_0048BFF8[];        /* our effects as last seen */
extern u8 D_0048BFFC[];
extern DrawObjFull gPlayers[];

/* Event flag changes, online told to the others; who changed each flag last (0xFF: kept). */

extern RoomSwitches D_00470090;
extern Rec3614F0 D_003614F0[];
extern EnemySetRoom gEnemySets[];
extern ThingRec D_3614F0[];
extern Npc *gNpcList;

s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 to, NetMsg *m, s32 kind, s32 a3);
s32 is_player_in_session(s32 i);
void send_or_apply_scenario_flag_owner_byte(s32 id, u8 on, s32 player);
void cancel_four_pending_commands(void);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
void service_disconnected_timed_claim_owners(void);
void serialize_actor_state_message_candidate(DrawObjFull *p, s32 what);
void memcpy(void *dst, const void *src, s32 n);
u8 derive_entity_registry_owner(Mark *m);
void initialize_scene_record_request(Mark *m, u8 state);
void service_scene_record_request(Mark *m);
SwitchZoneRef *Zone_FindDoor(u8 id);
s32 get_first_room_owner(u16 room);

/* A mark's thing gets ... by its type (0 a player: single's single_actor_goal_support_no_op, 1 a D_003614F0
   record, 2 an enemy). */
void service_auxiliary_descriptor_delayed(Mark *m);

void service_compact_record_delayed_route(Mark *m);
void single_actor_goal_support_no_op(Mark *m);
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 room, s8 a, u8 *out);
void EnemySet_MoveToRoomOnline(EnemySetRoom *e, u8 a, u8 b);
s32 dispatch_actor_resource_operation_by_family_and_mode_candidate(EnemySetRoom *e, Mark *m, u8 a, s32 b);
s32 run_hellfire_enemy_set_operation(EnemySetRoom *e, Mark *m, u8 a, s32 b);
s32 dispatch_optional_pair_handler_candidate_00543300(EnemySetRoom *e, Mark *m, u8 a, s32 b);
s32 dispatch_optional_zero_stubs(EnemySetRoom *e, Mark *m, u8 a, s32 b);
s32 dispatch_record_relocation_queries_when_auxiliary_gate_zero_candidate(EnemySetRoom *e, Mark *m, u8 a, s32 b);
s32 dispatch_optional_pair_handler_candidate_0058A9E0(EnemySetRoom *e, Mark *m, u8 a, s32 b);
s32 dispatch_scene_record_operation(EnemySetRoom *e, Mark *m, u8 a, s32 b);
void route_auxiliary_descriptor_room_and_parameter_type_eight_message(ThingRec *t, u8 a, u8 b);
void route_auxiliary_descriptor_position(ThingRec *t);
void func_1AF000(s32 type, void *msg, s32 a, s32 b);
void Char_StartPush(Npc *n, Vec3 *to, s32 a);
void show_item_notice_lines(u16 a, u8 b, u8 c);

#ifndef VERSION_F2
u8 D_006D5820[112] = {
    16, 0, 0, 0, 14, 3, 14, 3, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 32, 66, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 128, 191, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 128, 191, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};

u8 D_006D5920[16] = {
    0x10, 0, 0, 0, 0x64, 0, 0x64, 0, 0x10, 0, 0, 0, 0x64, 0, 0x64, 0,
};
#endif

Vec3 D_006D59C0[8] = {
    { 8046.4f, 0.0f, 13449.9f },
    { 7963.0f, 0.0f, 12852.3f },
    { 7935.0f, 0.0f, 12384.0f },
    { 8395.0f, 25.0f, 12355.5f },
    { 8942.6f, 25.0f, 12462.0f },
    { 8873.3f, 0.0f, 12932.3f },
    { 8488.7f, 0.0f, 13316.9f },
    { 0.0f, 0.0f, 0.0f },
};

/* A u8 read into a local: the call loads it before m->targetRoom (as the original does).
   Both games. */
static inline u32 U8Val(u8 v) {
    return v;
}

s32 dispatch_scene_record_operation(EnemySetRoom *e, Mark *m, u8 a, s32 b);

/* Plays the motion D_006D5820 of action 0x27, then puts the actor in action 1, substate 0xCD.
   File 1 only. */
void play_single_descriptor10_transition(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= 0x800000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x27;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5820, 0.0f, 10.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_animation_track_flags_82(o);
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Plays the motion D_006D5920 of action 0x2A, then puts the actor in action 1, substate 0xBA.
   File 1 only. */
void play_numeric_action2a_descriptor(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5920, 0.0f, 10.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[0] = 1;
            o->act[1] = 0xBA;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

/* Plays the motion D_006DC328 of action 0x3B and holds its last frame.
   Both games. */
void initialize_action3b_then_play(DrawObjFull *o) {
    o->moveFlags |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    o->unk31[1] = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x3B;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC328, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        break;
    }
}

/* match: the operation == 1 test is a one-case switch (the original branches over a jump).
   Both games. */
void initialize_auxiliary_descriptor_route(Mark *m) {
    Rec3614F0 *r = &D_003614F0[m->id];

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->operation) {
        case 1:
            m->unk12 = m->delaySeconds * 30;
            break;
        }
        break;
    case 2:
        m->unk10 = 0;
        m->unk12 = 0x96;
        break;
    case 3:
        m->unk10 = 0;
        m->unk12 = 0;
        dispatch_scene_record_operation((EnemySetRoom *)r, m, m->operation, 0);
        break;
    }
}

/* Sets the timers of a compact record by its state.
   Both games. */
void initialize_compact_resource_record_route(Mark *m) {
    EnemySetRoom *r = &gEnemySets[m->id];

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->operation) {
        case 1:
            m->unk12 = m->delaySeconds * 30;
            break;
        }
        break;
    case 2:
        m->unk10 = 0;
        m->unk12 = 0x96;
        break;
    case 3:
        m->unk10 = 0;
        m->unk12 = 0;
        dispatch_scene_record_operation(r, m, m->operation, 0);
        break;
    }
}

/* Runs the update for a scene record by its type.
   Both games. */
void service_scene_record_request(Mark *m) {
    switch (m->type) {
    case 1:
        service_auxiliary_descriptor_delayed(m);
        break;
    case 2:
        service_compact_record_delayed_route(m);
        break;
    case 0:
        single_actor_goal_support_no_op(m);
        break;
    }
}

/* A thing mark's step: 1 places it after its wait, 2 moves it round 7 spots every 150 frames.
   Both games. */
void service_auxiliary_descriptor_delayed(Mark *m) {
    ThingRec *t = &D_3614F0[m->id];
    u8 r;

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->operation) {
        case 1:
            if (m->unk12 <= 0) {
                if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate((s8)t->room, m->targetRoom, &r) >= 0) {
                    route_auxiliary_descriptor_room_and_parameter_type_eight_message(t, m->targetRoom, U8Val(r));
                }
                m->state = 0;
            } else {
                m->unk12--;
            }
            break;
        }
        break;
    case 2:
        if (m->unk12 == 0) {
            m->unk10 = (m->unk10 + 1) % 7;
            m->unk12 = 150;
            t->pos = D_006D59C0[m->unk10];
            route_auxiliary_descriptor_position(t);
        } else {
            m->unk12--;
        }
        break;
    case 3:
        dispatch_scene_record_operation((EnemySetRoom *)t, m, m->operation, 1);
        break;
    }
}

/* An enemy mark's step: 1 after its wait, 3 ...
   Both games. */
void service_compact_record_delayed_route(Mark *m) {
    EnemySetRoom *e = &gEnemySets[m->id];
    u8 r;

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->operation) {
        case 1:
            if (m->unk12 <= 0) {
                lookup_direct_or_recursive_route_neighbor_and_edge_candidate((s8)e->room, m->targetRoom, &r);
                EnemySet_MoveToRoomOnline(e, m->targetRoom, U8Val(r));
                m->state = 0;
            } else {
                m->unk12--;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        dispatch_scene_record_operation(e, m, m->operation, 1);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
/* The scenario's own handler for a mark (by gOptions.scenario); 0 when it has none.
   File 1 only. */
s32 dispatch_scene_record_operation(EnemySetRoom *e, Mark *m, u8 a, s32 b) {
    s32 r = 0;

    switch (gOptions.scenario) {
    case 1:
        r = dispatch_actor_resource_operation_by_family_and_mode_candidate(e, m, a, b);
        break;
    case 2:
        r = run_hellfire_enemy_set_operation(e, m, a, b);
        break;
    case 6:
        r = dispatch_optional_pair_handler_candidate_00543300(e, m, a, b);
        break;
    case 0x1A:
        r = dispatch_optional_zero_stubs(e, m, a, b);
        break;
    case 0x1C:
        r = dispatch_record_relocation_queries_when_auxiliary_gate_zero_candidate(e, m, a, b);
        break;
    case 0x23:
        r = dispatch_optional_pair_handler_candidate_0058A9E0(e, m, a, b);
        break;
    case 0x29:
        r = dispatch_optional_pair_handler_candidate_0058A9E0(e, m, a, b);
        break;
    }
    return r;
}

/* Sets a scenario flag's owner byte and, in an online session, sends the change to the others.
   Both games. */
void send_or_apply_scenario_flag_owner_byte(s32 id, u8 on, s32 player) {
    FlagMsg m;

    if (gPlayers[gGame.playerNo].status & VER(0x5C0, 0x1B0)) {
        return;
    }
    if (is_session_submode_1_or_2() == 0) {
        gEventFlagOwners[id] = player;
        return;
    }
    m.len = 8;
    m.on = on;
    m.type = 0;
    m.id = id;
    func_001AF000(5, (NetMsg *)&m, 0, 4);
    if (gEventFlagOwners[id] != 0xFF) {
        gEventFlagOwners[id] = player;
    }
}

/* Who holds each of 8 shared things (online: told to the others). */

/* Takes or releases a timed claim slot for this player and, in an online session, sends the change to the others.
   Both games. */
void request_or_release_timed_claim_slot_using_local_session_owner(s32 i, s32 take, s16 value) {
    LockMsg m;

    if (is_session_submode_1_or_2() == 1 && is_session_offline() == 0) {
        if (take != 0) {
            if (gClaimHolders[i] != 0xFF && gClaimHolders[i] != gGame.playerNo) {
                gClaimTimes[i] = 0;
                return;
            }
            gClaimTimes[i] = value;
            gClaimCounts[i]++;
        } else {
            gClaimTimes[i] = value;
        }
        m.i = i;
        m.type = 2;
        m.len = 8;
        m.unk3 = 3;
        m.take = take;
        m.count = gClaimCounts[i];
        func_001AF000(5, (NetMsg *)&m, 1, 4);
        return;
    }
    if (take != 0) {
        if (gClaimHolders[i] != 0xFF && gClaimHolders[i] != gGame.playerNo) {
            gClaimTimes[i] = 0;
            return;
        }
        gClaimHolders[i] = gGame.playerNo;
        return;
    }
#ifdef VERSION_F2
    /* File 2 lets go only of a thing this player holds. */
    if (gClaimHolders[i] == gGame.playerNo) {
        gClaimHolders[i] = 0xFF;
    }
#else
    gClaimHolders[i] = 0xFF;
#endif
}

/* Online: tells the others about a thing's holder.
   Both games. */
void route_claim_slot_owner_timer_update(u8 a, u8 b, u8 c, s16 d) {
    OwnerMsg m;

    if (is_session_submode_1_or_2() == 0 || is_session_offline() == 1) {
        return;
    }
    m.type = 3;
    m.len = 0xA;
    m.unk3 = 3;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    func_001AF000(7, (NetMsg *)&m, 0, 4);
}

/* Things whose holder is gone (dead offline, out of the session online) are let go. */
#pragma push

#pragma optimization_level 4

/* Releases the timed claims of players who have left the session.
   File 1 only. */
void service_disconnected_timed_claim_owners(void) {
    s32 i;

    if (is_session_submode_1_or_2() == 0) {
        return;
    }
    cancel_four_pending_commands();
    if (is_session_up() == 0) {
        return;
    }
    if (is_session_offline() == 1) {
        for (i = 0; i < 16; i++) {
            if (D_0048AC10.owner[i] != 0xFF && Char_IsOutOfGame(&gPlayers[D_0048AC10.owner[i]], 0) != 0) {
                D_0048AC10.owner[i] = 0xFF;
                D_0048AC10.unk240[i] = -1;
                route_claim_slot_owner_timer_update(D_0048AC10.owner[i], 0xFF, 0, -1);
            }
        }
        return;
    }
    for (i = 0; i < 16; i++) {
        if (D_0048AC10.owner[i] != 0xFF && is_player_in_session(D_0048AC10.owner[i]) == 0) {
            D_0048AC10.owner[i] = 0xFF;
            D_0048AC10.unk240[i] = -1;
            route_claim_slot_owner_timer_update(D_0048AC10.owner[i], 0xFF, 0, -1);
        }
    }
}

#pragma pop

/* Online: drops what players who left were holding. */
#pragma push

#pragma optimization_level 4

/* Cancels the four pending commands of each player slot and tells the others, unless the session is idle.
   File 1 only. */
void cancel_four_pending_commands(void) {
    s32 i;
    s32 j;
    SceneData1214 *d;

    if (is_session_offline() == 1) {
        return;
    }
    for (i = 0; i < (s32)D_0023BE14; i++) {
        if (is_player_in_session(i) != 0) {
            continue;
        }
        d = (SceneData1214 *)((u8 *)&D_0048AC10 + i * 0x10);
        for (j = 0; j < 4; j++) {
            if (d->unk1214[j] != 0) {
                send_or_apply_scenario_flag_owner_byte(d->unk121C[j], d->unk1218[j], 0);
                d->unk1214[j] = 0;
                d->unk1218[j] = 0;
                d->unk121C[j] = 0;
            }
        }
    }
}

#pragma pop

/* Counts down the timers of claims held by other players and releases a claim when its timer runs out.
   Both games. */
void decrement_remote_claim_timers(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_0048AC10.owner[i] != gGame.playerNo && D_0048AC10.timer[i] != 0) {
            D_0048AC10.timer[i]--;
            if (D_0048AC10.timer[i] == 0) {
                request_or_release_timed_claim_slot_using_local_session_owner(i, 0, 0);
            }
        }
    }
}

#ifdef VERSION_F2
/* File 2's own room counter decrease (it is longer than File 1's). */
void func_00543A60(u8 room, u8 slot, s32 amount);
#define RoomCounter_Decrease func_00543A60
#endif

/* File 2 has 32 switches (at 0x4F00) and sends only the entries it fills.
   Both games. */
void apply_pending_route_edge_values(void) {
    s32 i;
    u32 b;
    f32 f;
    u8 *n;
    SwitchZoneRef *z;
    SwitchMsg m;

    n = &m.n;
    for (i = 0, *n = 0; i < VER(24, 32); i++) {
        f = D_00470090.sw[i];
        if (f < 1.0f) {
            continue;
        }
        b = 1 << i;
        if (!(D_0048AC10.rooms[gOptions.room][0] & b)) {
            RoomCounter_Decrease(gOptions.room, i,
                    (s32)f);
            if (!(D_0048AC10.rooms[gOptions.room][0] & b)) {
                m.e[*n].value = (s32)f;
                m.e[*n].bit = i;
                m.e[*n].room = gOptions.room;
                (*n)++;
                if (*n >= 10) {
                    break;
                }
            } else {
                FlagWord_SetTold(gOptions.room, i, 2);
            }
        }
        if (i < 0x10 && (z = Zone_FindDoor(i)) != NULL && z->kind == 0 &&
            !(D_0048AC10.rooms[z->room][0] & (1 << z->bit))) {
            RoomCounter_Decrease(z->room, z->bit, (s32)f);
            if (!(D_0048AC10.rooms[z->room][0] & (1 << z->bit))) {
                m.e[*n].value = (s32)f;
                m.e[*n].bit = z->bit;
                m.e[*n].room = z->room;
                (*n)++;
                if (*n >= 10) {
                    break;
                }
            } else {
                FlagWord_SetTold(z->room, z->bit, 2);
            }
        }
    }
    if (*n != 0) {
        m.type = 4;
#ifdef VERSION_F2
        m.len = *n * 4 + 8;   /* only the entries used */
#else
        m.len = 0x30;
#endif
        if (is_session_submode_1_or_2() == 1) {
            func_001AF000(5, (NetMsg *)&m, 0, 2);
        }
    }
}

extern s16 gRoomCounters[0x80][0x18];
extern u8 D_004747CB[];

/* Moves a held switch's counter by value (a fifth of it for a room's column 1 bit) and tells the others as
   message 4 when the switch is still not done. A switch already done (column 0) only has its counter and its
   running flag cleared. Online only.
   File 1 only. */
void Switch_HoldCounter(u8 room, u8 bit, s32 value) {
    u32 b;
    f32 f;
    u8 *n;
    SwitchMsg m;

    if (is_session_submode_1_or_2() != 1) {
        return;
    }
    b = 1 << (u8)bit;
    if (D_0048AC10.rooms[room][0] & b) {
        gRoomCounters[room][bit] = 0;
        D_004747CB[bit * 0x60] = 0;
        return;
    }
    n = &m.n;
    *n = 0;
    f = value;
    if (D_0048AC10.rooms[room][1] & b) {
        f /= 5.0f;
    }
    if (f < 1.0f) {
        return;
    }
    RoomCounter_Decrease(room, bit, (s32)f);
    if (!(D_0048AC10.rooms[gOptions.room][0] & b)) {
        m.e[*n].value = (s32)f;
        m.e[*n].bit = bit;
        m.e[*n].room = room;
        (*n)++;
    }
    m.type = 4;
    m.len = 0x30;
    func_001AF000(5, (NetMsg *)&m, 0, 2);
}
#ifdef VERSION_F2
#undef RoomCounter_Decrease
#endif

/* Tells the others enemy i's unk2E (v).
   Both games. */
void route_six_byte_type_six_two_argument(s8 i, s8 v) {
    struct {
        u8 type;
        u8 len;
        u8 unk2[2];
        s8 i;
        s8 v;
        u8 unk6[0x2A];
    } m;

    if (is_session_submode_1_or_2() != 0) {
        m.type = 6;
        m.len = 6;
        m.i = i;
        m.v = v;
        func_001AF000(5, (NetMsg *)&m, 0, 4);
    }
}

/* Tells the others three bytes (a, b, c) as message 7.
   Both games. */
void route_eight_byte_type_seven_three(s32 a, s32 b, s32 c) {
    struct {
        u8 type;
        u8 len;
        u8 unk2[2];
        u8 a;
        u8 b;
        u8 c;
        u8 unk7[0x29];
    } m;

    if (is_session_submode_1_or_2() != 0) {
        m.type = 7;
        m.len = 8;
        m.a = a;
        m.b = b;
        m.c = c;
        func_001AF000(5, (NetMsg *)&m, 0, 4);
    }
}

/* For a message about our player (its byte 3): show_item_notice_lines with its word at 4 and bytes 2
   and 6.
   Both games. */
void apply_type_D_resource_notification_only(s32 unused, u8 *m) {
    if (m[3] == gGame.playerNo) {
        show_item_notice_lines(FIELD(m, u16, 0x4), m[2], m[6]);
    }
}

/* Tells whether the room's registry already holds an entry with the given type and id.
   Both games. */
static s32 test_room_entity_registry_contains_kind(u8 type, s16 id) {
    s32 i;
    Mark *m = gRoomEntityRegistry;

    for (i = 0; i < 64; i++, m++) {
        if (m->used != 0 && m->type == type && m->id == id) {
            return 1;
        }
    }
    return 0;
}

/* Adds a type and id to the room's registry of 64 entries, unless it is already there.
   Both games. */
void register_unique_room_entity_kind_and_id_in_first_free_slot(u8 type, s16 id) {
    Mark *m;
    s32 i;

    if (test_room_entity_registry_contains_kind(type, id) != 0) {
        return;
    }
    for (i = 0, m = gRoomEntityRegistry; i < 64; i++, m++) {
        if (m->used == 0) {
            m->used = 1;
            m->type = type;
            m->id = id;
            m->unk16 = 0;
            m->unk14 = 0;
            m->unk12 = 0;
            m->unk10 = 0;
            m->owner = 0xFF;
            return;
        }
    }
}

/* Returns the owner of a room entity (its room's first owner plus 1), 0xFF when it has none, or 0 for unknown
   types.
   Both games. */
u8 derive_entity_registry_owner(Mark *m) {
    Rec3614F0 *rec;
    EnemySetRoom *es;
    DrawObjFull *o;
    s32 r;
    u8 v;

    switch (m->type) {
    case 1:
        rec = &D_003614F0[m->id];
        r = get_first_room_owner(rec->room);
        if (r == -1) {
            v = 0xFF;
        } else {
            v = r + 1;
        }
        return v;
    case 2:
        es = &gEnemySets[m->id];
        r = get_first_room_owner(es->room);
        if (r == -1) {
            v = 0xFF;
        } else {
            v = r + 1;
        }
        return v;
    case 0:
        o = &gPlayers[m->id];
        r = get_first_room_owner(o->room);
        if (r == -1) {
            return 0xFF;
        }
        return r + 1;
    default:
        return 0;
    }
}

/* Once a frame: sends the marks' changes (and the queued 5-byte messages) to the others.
   Both games. */
void service_room_entity_owner_changes_and_flush_queued_payloads(void) {
    s32 i1;
    MarkQueue *q;
    s32 up;
    Mark *m1;
    u8 *src;
    u8 msg[0x10];
    Mark *m2;
    s32 i2;
    u8 *out;
    u8 *dst;
    NetMsg *pm;
    u8 s;

    q = (MarkQueue *)D_0070F8B0;
    up = is_session_up();
    if (up != 0) {
        m1 = (Mark *)((u8 *)q + 0x148);
        for (i1 = 0; i1 < 64; i1++, m1++) {
            if (m1->used != 0) {
                if (m1->unk2 == 0) {
                    m1->unk2 = 1;
                } else if (m1->owner == 0xFF) {
                    service_scene_record_request(m1);
                }
            }
        }
    }
    src = q->msg[0];
    while (q->n != 0) {
        dst = &msg[4];
        pm = (NetMsg *)msg;
        pm->type = 0;
        pm->len = 9;
        pm->unk3 = 0;
        pm->idx = gGame.playerNo | 0x80;
        memcpy(dst, src, 5);
        func_001AF000(0xA, (NetMsg *)msg, 0, 4);
        src += 5;
        q->n--;
    }
    if (up == 0) {
        return;
    }
    out = (u8 *)q + 0xC + q->changes * 2;
    if ((u32)(q->changes * 2 + 4) >= 0x141) {
        return;
    }
    m2 = (Mark *)((u8 *)q + 0x148);
    for (i2 = 0; i2 < 64; i2++, m2++) {
        if (m2->used == 0) {
            continue;
        }
        s = derive_entity_registry_owner(m2);
        if (m2->owner != s) {
            m2->owner = s;
            out[0] = i2;
            out[1] = s;
            out += 2;
            q->changes++;
            if (s == 0xFF) {
                initialize_scene_record_request(m2, s);
            }
        }
    }
    if (q->changes > 0) {
        pm = (NetMsg *)((u8 *)q + 8);
        pm->type = 1;
        pm->len = q->changes * 2 + 4;
        pm->unk3 = 0;
        ((u8 *)pm)[2] = 0xFF;
        func_001AF000(0xA, pm, 0, 4);
    }
}

/* The mark (type, id) of a player (-1: none), or -1.
   Both games. */
static s32 find_entity_registry_index_matching_kind(Mark *m, s32 type, s32 id, s32 player) {
    u8 p;
    s32 i;

    if (player == -1) {
        p = 0xFF;
    } else {
        p = (u8)player + 1;
    }
    for (i = 0; i < 64; i++, m++) {
        if (m->used != 0 && m->type == type && m->id == id && m->owner == p) {
            return i;
        }
    }
    return -1;
}

/* Queues a 5-byte message about that mark: its index and b[0..3].
   Both games. */
void enqueue_four_byte_entity_payload_for_matching_registry_owner(s32 type, s32 id, u8 *b, s32 player) {
    MarkQueue *q = (MarkQueue *)D_0070F8B0;
    s32 i = find_entity_registry_index_matching_kind(gRoomEntityRegistry, type, id, player);

    if (i != -1 && q->n != 0x40) {
        u8 *e = q->msg[q->n];

        e[0] = i & 0x3F;
        e[1] = b[0];
        e[2] = b[1];
        e[3] = b[2];
        e[4] = b[3];
        q->n++;
    }
}

/* One mark's state from a message: kind 0 the four state bytes, kind 1 (unless is_session_up) the owner.
   Both games. */
void RoomMark_ApplyUpdate(u8 id, u8 *data, u8 sender, u8 kind) {
    s32 r = is_session_up();
    Mark *m = (Mark *)((u8 *)&((Mark *)D_0070F8B0)[id & 0x3F] + 0x148);

    if (kind == 0) {
#ifdef VERSION_F2_PAL
        /* match: the PAL File 2 reader advances the pointer between the two pairs. */
        m->state = *data++;
        m->operation = *data++;
        m->targetRoom = *data++;
        m->delaySeconds = *data;
#else
        m->state = data[0];
        m->operation = data[1];
        m->targetRoom = data[2];
        m->delaySeconds = data[3];
#endif
    } else if (kind == 1 && r == 0) {
        m->owner = data[0];
    }
}

/* A mark-state message: kind 0 carries one mark, otherwise pairs of (id, byte) fill the rest.
   Both games. */
void RoomMark_ReadMessage(u8 channel, void *data, s32 unused) {
    u8 *msg = (u8 *)data;
    u8 *entry = (u8 *)data + 4;
    s32 i;
    s32 n;

    if (msg[0] == 0) {
        RoomMark_ApplyUpdate(entry[0], entry + 1, msg[2], msg[0]);
        return;
    }
    n = (u32)(msg[1] - 4) >> 1;
    for (i = 0; i < n; i++) {
        RoomMark_ApplyUpdate(entry[0], entry + 1, msg[2], msg[0]);
        entry += 2;
    }
}

/* Whether (type, id) is marked by us (owner is the player number plus one).
   Both games. */
s32 test_registry_entity_owned_by_current_local_actor(s32 type, s32 id) {
    Mark *m;
    s32 i;

    for (m = gRoomEntityRegistry, i = 0; i < 64; i++, m++) {
        if (m->used == 1 && m->type == type && m->id == id && m->owner == gGamePlayerNo[0] + 1) {
            return 1;
        }
    }
    return 0;
}

/* Player's marks lose their owner (0xFF) when it leaves.
   Both games. */
void invalidate_registry_owner(u8 player) {
    Mark *m;
    s32 i;

    for (m = gRoomEntityRegistry, i = 0; i < 64; i++, m++) {
        if (m->used == 1 && m->owner == player + 1) {
            m->owner = 0xFF;
        }
    }
}

/* Once a frame: tells (serialize_actor_state_message_candidate) when our character's effects change.
   Both games. */
void publish_changed_local_actor_action(void) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];
    u8 *a;
    u8 *b;
    s32 i;

    if (p->active == 0) {
        return;
    }
    for (a = p->items, b = D_0048BFF8, i = 0; i < 4; i++, a++, b++) {
        if (*a != *b) {
            if (FIELD(&gGame, u8, 0xA0) == 0) {
                serialize_actor_state_message_candidate(p, 0xC);
                memcpy(D_0048BFF8, p->items, 4);
            }
            break;
        }
    }
    if (p->character == 6) {
        for (b = D_0048BFFC, a = &p->extraItems[1], i = 0; i < 4; i++, a++, b++) {
            if (*a != *b) {
                if (FIELD(&gGame, u8, 0xA0) == 0) {
                    serialize_actor_state_message_candidate(p, 0xF);
                    memcpy(D_0048BFFC, &p->extraItems[1], 4);
                }
                break;
            }
        }
    }
    FIELD(&gGame, u8, 0xA0) = 0;
}

/* Whether o's enemy slot (type 2, id unkB98) has a mark of our player's (owner is the player number plus one).
   Both games. */
s32 test_registry_kind_two_actor_id_owned_locally(DrawObjFull *o) {
    u8 me = gGame.playerNo;
    s32 found = 0;
    Mark *m = gRoomEntityRegistry;
    u16 i;
    u8 p;

    if (me == -1) {
        p = 0xFF;
    } else {
        p = (me & 0xFF) + 1;
    }
    for (i = 0; i < 64; i++, m++) {
        if (m->used != 0 && m->id == o->character && m->type == 2 && m->owner == p) {
            found = 1;
            break;
        }
    }
    return found;
}

/* (Online) tells the others we are leaving the game.
   Both games. */
void invalidate_local_registry_ownership(void) {
    struct {
        u8 type;
        u8 len;
        u8 data[38];
    } m;

    if (is_session_submode_1_or_2() == 1) {
        invalidate_registry_owner(gGame.playerNo);
        if (is_session_up() == 0) {
            m.type = 5;
            m.len = 4;
            func_001AF000(5, (NetMsg *)&m, 0, 4);
        }
    }
}

/* Where id is in the frame scratch's list of s16s (count at 0x820, ids from 0x824); -1 when
   it is not there.
   Both games. */
s16 find_resource_id(s16 id) {
    MarkIdList *w = (MarkIdList *)(gOptions.workMemory + WORK(0x2FF000));
    s16 n = w->n;
    s32 i;

    for (i = 0; i < n; i++) {
        if (id == w->ids[i]) {
            return i;
        }
    }
    return -1;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Sends an NPC's state (kinds 0-7) to the other players, keeping its D_3614F0 record up to date.
   File 1 only. */
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *o, u8 kind) {
    NpcMsg msg;
    ThingRec *t;

    if (o->type == 1 && test_registry_entity_owned_by_current_local_actor(1, o->slot)) {
        msg.unk3 = 0;
        msg.from = 0;
        msg.kind = kind;
        msg.size = 0x2C;
        t = &D_3614F0[o->slot];
        switch (kind) {
        case 0:
            msg.size = 0x14;
            msg.b.u.k0.state = o->state;
            msg.b.u.k0.hp = o->hp;
            msg.b.b6 = o->room;
            msg.b.model = o->npcModel;
            msg.b.b7 = o->condition;
            msg.b.u.k0.w = o->phase;
            func_1AF000(9, &msg, 0, 4);
            t->unk30 = o->state;
            t->room = o->room;
            t->unk16 = o->hp;
            t->unk20 = o->condition;
            t->unk28 = o->phase;
            t->unk1E = 0;
            break;
        case 1:
            msg.size = 0x20;
            msg.b.u.k1.state = o->state;
            msg.b.u.k1.pos[0] = o->pos[0];
            msg.b.u.k1.pos[1] = o->pos[1];
            msg.b.u.k1.pos[2] = o->pos[2];
            msg.b.u.k1.dir = o->unk92;
            msg.b.model = o->npcModel;
            msg.b.b6 = o->unk1020;
            msg.b.b7 = o->unk101F;
            msg.b.u.k1.w = o->phase;
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->unk14 = o->unk92;
            t->unk24 = o->unk1020;
            t->unk25 = o->unk101F;
            t->unk28 = o->phase;
            t->unk1E = 0;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 2:
            msg.size = 0x1C;
            msg.b.u.k1.state = o->state;
            msg.b.u.k1.pos[0] = o->pos[0];
            msg.b.u.k1.pos[1] = o->pos[1];
            msg.b.u.k1.pos[2] = o->pos[2];
            msg.b.b6 = o->room;
            msg.b.model = o->npcModel;
            msg.b.b7 = o->unk1154;
            msg.b.u.k1.w = o->phase;
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->room = o->room;
            t->unk21 = o->unk1154;
            t->unk28 = o->phase;
            t->unk1E = 2;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 3:
            msg.size = 0xC;
            msg.b.u.k0.state = o->state;
            msg.b.b6 = o->unk1020;
            msg.b.b7 = o->unk101F;
            msg.b.model = o->npcModel;
            func_1AF000(9, &msg, 0, 4);
            t->unk30 = o->state;
            t->room = o->room;
            t->unk24 = o->unk1020;
            t->unk25 = o->unk101F;
            t->unk1E = 0;
            break;
        case 4:
            msg.size = 0x1C;
            msg.b.u.k1.state = o->state;
            msg.b.u.k1.pos[0] = o->pos[0];
            msg.b.u.k1.pos[1] = o->pos[1];
            msg.b.u.k1.pos[2] = o->pos[2];
            msg.b.b6 = o->room;
            msg.b.model = o->npcModel;
            msg.b.b7 = o->unk1154;
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->room = o->room;
            t->unk21 = o->unk1154;
            t->unk1E = 1;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 5:
            msg.size = 0x20;
            msg.b.u.k1.state = o->state;
            msg.b.model = o->npcModel;
            msg.b.b6 = o->unk1020;
            msg.b.b7 = o->unk101F;
            msg.b.u.k1.w = o->phase;
            msg.b.u.k1.pos[0] = o->pos[0];
            msg.b.u.k1.pos[1] = o->pos[1];
            msg.b.u.k1.pos[2] = o->pos[2];
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->unk24 = o->unk1020;
            t->unk25 = o->unk101F;
            t->unk28 = o->phase;
            t->unk1E = 0;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 6:
            msg.size = 0x24;
            msg.b.u.k6.state = o->state;
            msg.b.u.k6.pos[0] = o->pos[0];
            msg.b.u.k6.pos[1] = o->pos[1];
            msg.b.u.k6.pos[2] = o->pos[2];
            msg.b.u.k6.dir = o->unk92;
            msg.b.u.k6.hp = o->hp;
            msg.b.b6 = o->room;
            msg.b.model = o->npcModel;
            msg.b.b7 = o->condition;
            msg.b.u.k6.w = o->phase;
            msg.b.u.k6.b = o->unk113C;
            func_1AF000(9, &msg, 0, 4);
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->room = o->room;
            t->unk14 = o->unk92;
            t->unk16 = o->hp;
            t->unk20 = o->condition;
            t->unk28 = o->phase;
            t->unk1E = 0;
            break;
        case 7:
            msg.size = 0x18;
            msg.b.model = o->npcModel;
            msg.b.u.k7.pos[0] = o->pos[0];
            msg.b.u.k7.pos[1] = o->pos[1];
            msg.b.u.k7.pos[2] = o->pos[2];
            msg.b.u.k7.dir = o->unk92;
            func_1AF000(9, &msg, 0, 2);
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->unk14 = o->unk92;
            break;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_4_port_f2.c. */
/* Receives an NPC's state message (pack_actor_transition_selector_message_and_update_local_record_mirror_candidate's kinds) into its D_3614F0 record and the NPC.
   File 1 only. */
void apply_auxiliary_actor_descriptor(NpcMsg *msg) {
    u8 kind = msg->kind;
    s32 from = msg->from;
    Npc *found;
    NpcBody *b = &msg->b;
    s32 i;
    Npc *n;
    ThingRec *t = NULL;

    for (i = 0; i < 64; i++) {
        if (b->model == D_3614F0[i].model) {
            t = &D_3614F0[i];
        }
    }
    n = gNpcList;
    found = NULL;
    if (gGame.unk28 == 0) {
        while (n != NULL) {
            if (n->active && n->npcModel == b->model) {
                found = n;
                break;
            }
            n = n->next;
        }
    }
    n = found;
    if (t != NULL && t->unk30 != 4 && t->unk30 != 7) {
        switch (kind) {
        case 0:
            if (from == gGame.playerNo) {
                break;
            }
            t->unk30 = b->u.k0.state;
            t->unk28 = b->u.k0.w;
            t->unk16 = b->u.k0.hp;
            t->room = b->b6;
            t->model = b->model;
            t->unk20 = b->b7;
            if (n == NULL) {
                break;
            }
            n->visible = 1;
            if (t->room != n->room) {
                n->visible = 0;
            }
            n->room = t->room;
            n->hp = t->unk16;
            n->condition = b->b7;
            if (n->state == 5 && t->unk30 != 5) {
                n->status &= ~0x01000000;
            }
            n->phase = t->unk28;
            n->state = t->unk30;
            n->scriptStep[0] = 0;
            n->scriptStep[1] = 0;
            n->scriptStep[2] = 0;
            n->scriptStep[3] = 0;
            t->unk1E = 0;
            break;
        case 1:
        case 5:
            if (from == gGame.playerNo) {
                break;
            }
            t->unk30 = b->u.k1.state;
            t->pos.x = b->u.k1.pos[0];
            t->pos.y = b->u.k1.pos[1];
            t->pos.z = b->u.k1.pos[2];
            t->unk14 = b->u.k1.dir;
            t->model = b->model;
            t->unk24 = *(s8 *)&b->b6;
            t->unk25 = *(s8 *)&b->b7;
            t->unk28 = b->u.k1.w;
            if (n != NULL) {
                n->visible = 1;
                if (t->room != n->room) {
                    n->visible = 0;
                    n->pos[0] = t->pos.x;
                    n->pos[1] = t->pos.y;
                    n->pos[2] = t->pos.z;
                    n->unk92 = t->unk14;
                } else if (!(n->status & 0x80000)) {
                    if (kind == 5) {
                        n->pos[0] = t->pos.x;
                        n->pos[1] = t->pos.y;
                        n->pos[2] = t->pos.z;
                        n->unk92 = t->unk14;
                    } else {
                        Char_StartPush(n, &t->pos, 15);
                        n->pushEndHeading = t->unk14;
                        n->unk92 = t->unk14;
                    }
                }
                if (n->state == 5 && t->unk30 != 5) {
                    n->status &= ~0x01000000;
                }
                n->unk1020 = t->unk24;
                n->unk101F = t->unk25;
                if (n->phase != t->unk28) {
                    n->phase = t->unk28;
                    n->state = t->unk30;
                    n->scriptStep[0] = 0;
                    n->scriptStep[1] = 0;
                    n->scriptStep[2] = 0;
                    n->scriptStep[3] = 0;
                }
            }
            t->unk1E = 0;
            break;
        case 2:
        case 8:
            t->pos.x = b->u.k1.pos[0];
            t->pos.y = b->u.k1.pos[1];
            t->pos.z = b->u.k1.pos[2];
            t->model = b->model;
            t->room = b->b6;
            t->unk21 = b->b7;
            t->unk1E = 2;
            if (n == NULL) {
                break;
            }
            n->state = 5;
            n->unk1154 = t->unk21;
            n->room = t->room;
            n->visible = 0;
            n->scriptStep[0] = 0;
            n->scriptStep[1] = 0;
            n->scriptStep[2] = 0;
            n->scriptStep[3] = 0;
            n->way = 0x10;
            n->status &= ~0x80000;
            break;
        case 3:
            if (from == gGame.playerNo) {
                break;
            }
            t->unk30 = b->u.k0.state;
            t->unk24 = *(s8 *)&b->b6;
            t->unk25 = *(s8 *)&b->b7;
            t->model = b->model;
            if (n == NULL) {
                break;
            }
            if (t->room != n->room) {
                n->visible = 0;
            } else {
                n->visible = 1;
            }
            if (n->state == 5 && t->unk30 != 5) {
                n->status &= ~0x01000000;
                n->state = t->unk30;
                n->scriptStep[0] = 0;
                n->scriptStep[1] = 0;
                n->scriptStep[2] = 0;
                n->scriptStep[3] = 0;
            }
            n->room = t->room;
            n->unk1020 = t->unk24;
            n->unk101F = t->unk25;
            break;
        case 4:
            t->unk30 = b->u.k1.state;
            t->pos.x = b->u.k1.pos[0];
            t->pos.y = b->u.k1.pos[1];
            t->pos.z = b->u.k1.pos[2];
            t->model = b->model;
            t->room = b->b6;
            t->unk1E = 1;
            if (n == NULL) {
                break;
            }
            n->state = 5;
            n->room = t->room;
            n->visible = 0;
            n->phase = t->unk28;
            n->scriptStep[0] = 0;
            n->scriptStep[1] = 0;
            n->scriptStep[2] = 0;
            n->scriptStep[3] = 0;
            n->way = 0x10;
            break;
        case 7:
            if (from == gGame.playerNo) {
                break;
            }
            t->pos.x = b->u.k7.pos[0];
            t->pos.y = b->u.k7.pos[1];
            t->pos.z = b->u.k7.pos[2];
            t->model = b->model;
            if (n != NULL) {
                Char_StartPush(n, &t->pos, 15);
            }
            t->unk1E = 0;
            break;
        case 6:
            if (from == gGame.playerNo) {
                break;
            }
            t->unk30 = b->u.k6.state;
            t->pos.x = b->u.k6.pos[0];
            t->pos.y = b->u.k6.pos[1];
            t->pos.z = b->u.k6.pos[2];
            t->unk28 = b->u.k6.w;
            t->unk14 = b->u.k6.dir;
            t->unk16 = b->u.k6.hp;
            t->room = b->b6;
            t->model = b->model;
            t->unk20 = b->b7;
            if (n == NULL) {
                break;
            }
            n->visible = 1;
            if (t->room != n->room) {
                n->visible = 0;
                n->pos[0] = t->pos.x;
                n->pos[1] = t->pos.y;
                n->pos[2] = t->pos.z;
                n->unk92 = t->unk14;
            } else if (!(n->status & 0x80000)) {
                Char_StartPush(n, &t->pos, 15);
                n->pushEndHeading = t->unk14;
                n->unk92 = t->unk14;
            }
            n->room = t->room;
            n->hp = t->unk16;
            n->condition = b->b7;
            n->unk113C = b->u.k6.b;
            if (n->state == 5 && t->unk30 != 5) {
                n->status &= ~0x01000000;
            }
            if (n->phase != t->unk28) {
                n->phase = t->unk28;
                n->state = t->unk30;
                n->scriptStep[0] = 0;
                n->scriptStep[1] = 0;
                n->scriptStep[2] = 0;
                n->scriptStep[3] = 0;
            }
            t->unk1E = 0;
            n->scriptStep[2] = 1;
            break;
        }
    }
}

typedef struct {
    u8 kind;
    u8 size;
    u8 unk2;
    u8 unk3;
    u16 id;
    u8 a;
    u8 b;
    u8 pad8[4];
    f32 pos[3];
    u8 tail[0x10];
} AuxMsg8;

void publish_zero_actor_transition_payload_candidate(s32 slot);

#ifdef VERSION_F2
#define SAME_BYTE3(a, b) ((a)->unk2[1] == (b)->unk2[1])
#else
#define SAME_BYTE3(a, b) 1
#endif

#pragma push
#pragma optimization_level 4
/* Sends the descriptor's position and id with two parameter bytes as message 9 (type 8), then publishes the actor
   transition for the record carrying the same id.
   Both games. */
void route_auxiliary_descriptor_room_and_parameter_type_eight_message(ThingRec *d, u8 a, u8 b) {
    AuxMsg8 m;
    s32 i;

    m.unk3 = 0;
    m.unk2 = 0;
    m.kind = 8;
    m.size = 0x1C;
    m.pos[0] = d->pos.x;
    m.pos[1] = d->pos.y;
    m.pos[2] = d->pos.z;
    m.id = d->model;
    d->unk21 = b;
    m.b = b;
    d->room = a;
    m.a = a;
    func_001AF000(9, (NetMsg *)&m, 0, 4);
    for (i = 0; i < 64; i++) {
        if (d->model == ((ThingRec *)D_003614F0)[i].model && SAME_BYTE3(d, &((ThingRec *)D_003614F0)[i])) {
            publish_zero_actor_transition_payload_candidate(i);
            return;
        }
    }
}
#pragma pop
