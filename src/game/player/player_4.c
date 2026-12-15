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
    u8 unk3;            /* 0x03 */
    s16 id;             /* 0x04 */
    u8 state;           /* 0x06 */
    u8 unk7;            /* 0x07 */
    s8 unk8;            /* 0x08 */
    u8 unk9[0x10 - 9];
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
   on (decrement_room_object_counter_with_flag_gates_and_reload_scene_program_on_expiry), and the switches their zones stand for; online, the changes go out in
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
    u8 unk0[0x4700];
    s16 sw[0x18];           /* 0x4700: per switch, how far it is worked */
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

extern Mark D_0070F9F8[0x40];
extern u8 D_0048AE20[0x10];         /* holder, 0xFF none */
extern s16 D_0048AE30[8];
extern s16 D_0048AE70[8];
extern SceneData210 D_0048AC10;
extern u32 D_0023BE14;              /* players */
extern DrawObjFull D_00476DD0[8];
extern u8 D_0048BFF8[];        /* our effects as last seen */
extern u8 D_0048BFFC[];
extern DrawObjFull D_00476DD0[];

/* Event flag changes, online told to the others; who changed each flag last (0xFF: kept). */

extern RoomSwitches D_00470090;
extern Rec3614F0 D_003614F0[];
extern EnemySetRoom D_0071A030[];
extern ThingRec D_3614F0[];
extern Vec3 D_006D59C0[];
extern Npc *D_0023BE04;

s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 to, NetMsg *m, s32 kind, s32 a3);
s32 query_session_overlay(s32 i);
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
void send_type33_record_position_event_and_refresh_linked_entity_candidate(EnemySetRoom *e, u8 a, u8 b);
s32 dispatch_actor_resource_operation_by_family_and_mode_candidate(EnemySetRoom *e, Mark *m, u8 a, s32 b);
s32 dispatch_record_pair_query_only_when_gate_byte_zero_candidate(EnemySetRoom *e, Mark *m, u8 a, s32 b);
s32 dispatch_optional_pair_handler_candidate_00543300(EnemySetRoom *e, Mark *m, u8 a, s32 b);
s32 dispatch_optional_zero_stubs(EnemySetRoom *e, Mark *m, u8 a, s32 b);
s32 dispatch_record_relocation_queries_when_auxiliary_gate_zero_candidate(EnemySetRoom *e, Mark *m, u8 a, s32 b);
s32 dispatch_optional_pair_handler_candidate_0058A9E0(EnemySetRoom *e, Mark *m, u8 a, s32 b);
s32 dispatch_scene_record_operation(EnemySetRoom *e, Mark *m, u8 a, s32 b);
void route_auxiliary_descriptor_room_and_parameter_type_eight_message(ThingRec *t, u8 a, u8 b);
void route_auxiliary_descriptor_position(ThingRec *t);
void parse_type_zero_single(s32 unused, u8 *msg);
void func_1AF000(s32 type, void *msg, s32 a, s32 b);
void set_actor_d90_target_xyz_and_clear_delta_fields_candidate(Npc *n, Vec3 *to, s32 a);
void func_006ACE70(u16 a, u8 b, u8 c);

/* A u8 read into a local: the call loads it before m->unk8 (as the original does). */
static inline u32 U8Val(u8 v) {
    return v;
}

s32 dispatch_scene_record_operation(EnemySetRoom *e, Mark *m, u8 a, s32 b);

/* Plays the motion D_006D5820 of action 0x27, then puts the actor in action 1, substate 0xCD. */
void play_single_descriptor10_transition(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= 0x800000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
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

/* Plays the motion D_006D5920 of action 0x2A, then puts the actor in action 1, substate 0xBA. */
void play_numeric_action2a_descriptor(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2A;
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

/* Plays the motion D_006DC328 of action 0x3B and holds its last frame. */
void initialize_action3b_then_play(DrawObjFull *o) {
    o->unk54A |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    o->unk31[1] = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x3B;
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

/* match: the unk7 == 1 test is a one-case switch (the original branches over a jump). */
void initialize_auxiliary_descriptor_route(Mark *m) {
    Rec3614F0 *r = &D_003614F0[m->id];

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->unk7) {
        case 1:
            m->unk12 = m->unk9[0] * 30;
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
        dispatch_scene_record_operation((EnemySetRoom *)r, m, m->unk7, 0);
        break;
    }
}

/* Sets the timers of a compact record by its state. */
void initialize_compact_resource_record_route(Mark *m) {
    EnemySetRoom *r = &D_0071A030[m->id];

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->unk7) {
        case 1:
            m->unk12 = m->unk9[0] * 30;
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
        dispatch_scene_record_operation(r, m, m->unk7, 0);
        break;
    }
}

/* Runs the update for a scene record by its type. */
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

/* A thing mark's step: 1 places it after its wait, 2 moves it round 7 spots every 150 frames. */
void service_auxiliary_descriptor_delayed(Mark *m) {
    ThingRec *t = &D_3614F0[m->id];
    u8 r;

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->unk7) {
        case 1:
            if (m->unk12 <= 0) {
                if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate((s8)t->room, m->unk8, &r) >= 0) {
                    route_auxiliary_descriptor_room_and_parameter_type_eight_message(t, m->unk8, U8Val(r));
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
        dispatch_scene_record_operation((EnemySetRoom *)t, m, m->unk7, 1);
        break;
    }
}

/* An enemy mark's step: 1 after its wait, 3 ... */
void service_compact_record_delayed_route(Mark *m) {
    EnemySetRoom *e = &D_0071A030[m->id];
    u8 r;

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->unk7) {
        case 1:
            if (m->unk12 <= 0) {
                lookup_direct_or_recursive_route_neighbor_and_edge_candidate((s8)e->room, m->unk8, &r);
                send_type33_record_position_event_and_refresh_linked_entity_candidate(e, m->unk8, U8Val(r));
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
        dispatch_scene_record_operation(e, m, m->unk7, 1);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
/* The scenario's own handler for a mark (by D_00306590.scenario); 0 when it has none. */
s32 dispatch_scene_record_operation(EnemySetRoom *e, Mark *m, u8 a, s32 b) {
    s32 r = 0;

    switch (D_00306590.scenario) {
    case 1:
        r = dispatch_actor_resource_operation_by_family_and_mode_candidate(e, m, a, b);
        break;
    case 2:
        r = dispatch_record_pair_query_only_when_gate_byte_zero_candidate(e, m, a, b);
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

/* NOT USED BY FILE 2: its own is in game/player/player_26_f2.c. */
/* Sets a scenario flag's owner byte and, in an online session, sends the change to the others. */
void send_or_apply_scenario_flag_owner_byte(s32 id, u8 on, s32 player) {
    FlagMsg m;

    if (D_00476DD0[D_0048BF60.unk1D].unkBA0 & 0x5C0) {
        return;
    }
    if (is_session_submode_1_or_2() == 0) {
        D_0048BBE0[id] = player;
        return;
    }
    m.len = 8;
    m.on = on;
    m.type = 0;
    m.id = id;
    func_001AF000(5, (NetMsg *)&m, 0, 4);
    if (D_0048BBE0[id] != 0xFF) {
        D_0048BBE0[id] = player;
    }
}

/* Who holds each of 8 shared things (online: told to the others). */

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Takes or releases a timed claim slot for this player and, in an online session, sends the change to the others. */
void request_or_release_timed_claim_slot_using_local_session_owner(s32 i, s32 take, s16 value) {
    LockMsg m;

    if (is_session_submode_1_or_2() == 1 && is_idle() == 0) {
        if (take != 0) {
            if (D_0048AE20[i] != 0xFF && D_0048AE20[i] != D_0048BF60.unk1D) {
                D_0048AE30[i] = 0;
                return;
            }
            D_0048AE30[i] = value;
            D_0048AE70[i]++;
        } else {
            D_0048AE30[i] = value;
        }
        m.i = i;
        m.type = 2;
        m.len = 8;
        m.unk3 = 3;
        m.take = take;
        m.count = D_0048AE70[i];
        func_001AF000(5, (NetMsg *)&m, 1, 4);
        return;
    }
    if (take != 0) {
        if (D_0048AE20[i] != 0xFF && D_0048AE20[i] != D_0048BF60.unk1D) {
            D_0048AE30[i] = 0;
            return;
        }
        D_0048AE20[i] = D_0048BF60.unk1D;
        return;
    }
    D_0048AE20[i] = 0xFF;
}

/* Online: tells the others about a thing's holder. */
void route_claim_slot_owner_timer_update(u8 a, u8 b, u8 c, s16 d) {
    OwnerMsg m;

    if (is_session_submode_1_or_2() == 0 || is_idle() == 1) {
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

/* Releases the timed claims of players who have left the session. */
void service_disconnected_timed_claim_owners(void) {
    s32 i;

    if (is_session_submode_1_or_2() == 0) {
        return;
    }
    cancel_four_pending_commands();
    if (is_session_up() == 0) {
        return;
    }
    if (is_idle() == 1) {
        for (i = 0; i < 16; i++) {
            if (D_0048AC10.owner[i] != 0xFF && Char_IsOutOfGame(&D_00476DD0[D_0048AC10.owner[i]], 0) != 0) {
                D_0048AC10.owner[i] = 0xFF;
                D_0048AC10.unk240[i] = -1;
                route_claim_slot_owner_timer_update(D_0048AC10.owner[i], 0xFF, 0, -1);
            }
        }
        return;
    }
    for (i = 0; i < 16; i++) {
        if (D_0048AC10.owner[i] != 0xFF && query_session_overlay(D_0048AC10.owner[i]) == 0) {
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

/* Cancels the four pending commands of each player slot and tells the others, unless the session is idle. */
void cancel_four_pending_commands(void) {
    s32 i;
    s32 j;
    SceneData1214 *d;

    if (is_idle() == 1) {
        return;
    }
    for (i = 0; i < (s32)D_0023BE14; i++) {
        if (query_session_overlay(i) != 0) {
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

/* Counts down the timers of claims held by other players and releases a claim when its timer runs out. */
void decrement_remote_claim_timers(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_0048AC10.owner[i] != D_0048BF60.unk1D && D_0048AC10.timer[i] != 0) {
            D_0048AC10.timer[i]--;
            if (D_0048AC10.timer[i] == 0) {
                request_or_release_timed_claim_slot_using_local_session_owner(i, 0, 0);
            }
        }
    }
}

void apply_pending_route_edge_values(void) {
    s32 i;
    u32 b;
    f32 f;
    u8 *n;
    SwitchZoneRef *z;
    SwitchMsg m;

    n = &m.n;
    for (i = 0, *n = 0; i < 24; i++) {
        f = D_00470090.sw[i];
        if (f < 1.0f) {
            continue;
        }
        b = 1 << i;
        if (!(D_0048AC10.rooms[D_00306590.unk1C][0] & b)) {
            decrement_room_object_counter_with_flag_gates_and_reload_scene_program_on_expiry(D_00306590.unk1C, i, (s32)f);
            if (!(D_0048AC10.rooms[D_00306590.unk1C][0] & b)) {
                m.e[*n].value = (s32)f;
                m.e[*n].bit = i;
                m.e[*n].room = D_00306590.unk1C;
                (*n)++;
                if (*n >= 10) {
                    break;
                }
            } else {
                FlagWord_SetTold(D_00306590.unk1C, i, 2);
            }
        }
        if (i < 0x10 && (z = Zone_FindDoor(i)) != NULL && z->kind == 0 &&
            !(D_0048AC10.rooms[z->room][0] & (1 << z->bit))) {
            decrement_room_object_counter_with_flag_gates_and_reload_scene_program_on_expiry(z->room, z->bit, (s32)f);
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
        m.len = 0x30;
        if (is_session_submode_1_or_2() == 1) {
            func_001AF000(5, (NetMsg *)&m, 0, 2);
        }
    }
}

/* Tells the others enemy i's unk2E (v). */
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

/* Tells the others three bytes (a, b, c) as message 7. */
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

/* For a message about our player (its byte 3): func_006ACE70 with its word at 4 and bytes 2
   and 6. */
void apply_type_D_resource_notification_only(s32 unused, u8 *m) {
    if (m[3] == D_0048BF60.unk1D) {
        func_006ACE70(FIELD(m, u16, 0x4), m[2], m[6]);
    }
}

/* Tells whether the room's registry already holds an entry with the given type and id. */
static s32 test_room_entity_registry_contains_kind(u8 type, s16 id) {
    s32 i;
    Mark *m = D_0070F9F8;

    for (i = 0; i < 64; i++, m++) {
        if (m->used != 0 && m->type == type && m->id == id) {
            return 1;
        }
    }
    return 0;
}

/* Adds a type and id to the room's registry of 64 entries, unless it is already there. */
void register_unique_room_entity_kind_and_id_in_first_free_slot(u8 type, s16 id) {
    Mark *m;
    s32 i;

    if (test_room_entity_registry_contains_kind(type, id) != 0) {
        return;
    }
    for (i = 0, m = D_0070F9F8; i < 64; i++, m++) {
        if (m->used == 0) {
            m->used = 1;
            m->type = type;
            m->id = id;
            m->unk16 = 0;
            m->unk14 = 0;
            m->unk12 = 0;
            m->unk10 = 0;
            m->unk3 = 0xFF;
            return;
        }
    }
}

/* Returns the owner of a room entity (its room's first owner plus 1), 0xFF when it has none, or 0 for unknown
   types. */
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
        es = &D_0071A030[m->id];
        r = get_first_room_owner(es->room);
        if (r == -1) {
            v = 0xFF;
        } else {
            v = r + 1;
        }
        return v;
    case 0:
        o = &D_00476DD0[m->id];
        r = get_first_room_owner(o->unk1E2);
        if (r == -1) {
            return 0xFF;
        }
        return r + 1;
    default:
        return 0;
    }
}

/* Once a frame: sends the marks' changes (and the queued 5-byte messages) to the others. */
#ifdef NON_MATCHING /* 122 words against 129: the original keeps the message and payload addresses in two registers set after the loop test, and src in its own register through the first loop */
void service_room_entity_owner_changes_and_flush_queued_payloads(void) {
    MarkQueue *q = (MarkQueue *)D_0070F8B0;
    u8 msg[0x10];
    NetMsg *pm = (NetMsg *)msg;
    u8 *src;
    u8 *out;
    Mark *m;
    s32 i;
    u8 s;
    s32 up = is_session_up();

    src = q->msg[0];
    if (up != 0) {
        for (i = 0, m = D_0070F9F8; i < 64; i++, m++) {
            if (m->used != 0) {
                if (m->unk2 == 0) {
                    m->unk2 = 1;
                } else if (m->unk3 == 0xFF) {
                    service_scene_record_request(m);
                }
            }
        }
        src = q->msg[0];
    }
    while (q->n != 0) {
        pm->type = 0;
        pm->len = 9;
        pm->unk3 = 0;
        pm->idx = D_0048BF60.unk1D | 0x80;
        memcpy(pm->data, src, 5);
        func_001AF000(0xA, pm, 0, 4);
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
    for (i = 0, m = D_0070F9F8; i < 64; i++, m++) {
        if (m->used == 0) {
            continue;
        }
        s = derive_entity_registry_owner(m);
        if (m->unk3 != s) {
            m->unk3 = s;
            out[0] = i;
            out[1] = s;
            out += 2;
            q->changes++;
            if (s == 0xFF) {
                initialize_scene_record_request(m, s);
            }
        }
    }
    if (q->changes > 0) {
        ((u8 *)q)[8] = 1;
        ((u8 *)q)[9] = q->changes * 2 + 4;
        ((u8 *)q)[0xB] = 0;
        ((u8 *)q)[0xA] = 0xFF;
        func_001AF000(0xA, (NetMsg *)((u8 *)q + 8), 0, 4);
    }
}
#endif

/* The mark (type, id) of a player (-1: none), or -1. */
static s32 find_entity_registry_index_matching_kind(Mark *m, s32 type, s32 id, s32 player) {
    u8 p;
    s32 i;

    if (player == -1) {
        p = 0xFF;
    } else {
        p = (u8)player + 1;
    }
    for (i = 0; i < 64; i++, m++) {
        if (m->used != 0 && m->type == type && m->id == id && m->unk3 == p) {
            return i;
        }
    }
    return -1;
}

/* Queues a 5-byte message about that mark: its index and b[0..3]. */
void enqueue_four_byte_entity_payload_for_matching_registry_owner(s32 type, s32 id, u8 *b, s32 player) {
    MarkQueue *q = (MarkQueue *)D_0070F8B0;
    s32 i = find_entity_registry_index_matching_kind(D_0070F9F8, type, id, player);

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

/* One mark's state from a message: kind 0 the four state bytes, kind 1 (unless is_session_up) unk3. */
void func_0064FC00(u8 id, u8 *data, u8 a, u8 kind) {
    s32 r = is_session_up();
    Mark *m = (Mark *)((u8 *)&((Mark *)D_0070F8B0)[id & 0x3F] + 0x148);

    if (kind == 0) {
        m->state = data[0];
        m->unk7 = data[1];
        m->unk8 = data[2];
        m->unk9[0] = data[3];
    } else if (kind == 1 && r == 0) {
        m->unk3 = data[0];
    }
}

/* A mark-state message: kind 0 carries one mark, otherwise pairs of (id, byte) fill the rest. */
#ifdef NON_MATCHING   /* p = msg + 4 computed from s3, not a1 */
void parse_type_zero_single(s32 unused, u8 *msg) {
    u8 *p = msg + 4;
    s32 i;
    s32 n;

    if (msg[0] == 0) {
        func_0064FC00(p[0], p + 1, msg[2], msg[0]);
        return;
    }
    n = (u32)(msg[1] - 4) >> 1;
    for (i = 0; i < n; i++) {
        func_0064FC00(p[0], p + 1, msg[2], msg[0]);
        p += 2;
    }
}
#endif

/* Whether (type, id) is marked by us (unk3: the player + 1). */
s32 test_registry_entity_owned_by_current_local_actor(s32 type, s32 id) {
    Mark *m;
    s32 i;

    for (m = D_0070F9F8, i = 0; i < 64; i++, m++) {
        if (m->used == 1 && m->type == type && m->id == id && m->unk3 == D_0048BF7D[0] + 1) {
            return 1;
        }
    }
    return 0;
}

/* Player's marks lose their owner (0xFF) when it leaves. */
void invalidate_registry_owner(u8 player) {
    Mark *m;
    s32 i;

    for (m = D_0070F9F8, i = 0; i < 64; i++, m++) {
        if (m->used == 1 && m->unk3 == player + 1) {
            m->unk3 = 0xFF;
        }
    }
}

/* Once a frame: tells (serialize_actor_state_message_candidate) when our character's effects change. */
void publish_changed_local_actor_action(void) {
    DrawObjFull *p = &D_00476DD0[D_0048BF60.unk1D];
    u8 *a;
    u8 *b;
    s32 i;

    if (p->active == 0) {
        return;
    }
    for (a = p->unkC84, b = D_0048BFF8, i = 0; i < 4; i++, a++, b++) {
        if (*a != *b) {
            if (FIELD(&D_0048BF60, u8, 0xA0) == 0) {
                serialize_actor_state_message_candidate(p, 0xC);
                memcpy(D_0048BFF8, p->unkC84, 4);
            }
            break;
        }
    }
    if (p->unkB98 == 6) {
        for (b = D_0048BFFC, a = &p->unkC88[1], i = 0; i < 4; i++, a++, b++) {
            if (*a != *b) {
                if (FIELD(&D_0048BF60, u8, 0xA0) == 0) {
                    serialize_actor_state_message_candidate(p, 0xF);
                    memcpy(D_0048BFFC, &p->unkC88[1], 4);
                }
                break;
            }
        }
    }
    FIELD(&D_0048BF60, u8, 0xA0) = 0;
}

/* Whether o's enemy slot (type 2, id unkB98) has a mark of our player's (unk3: player + 1). */
s32 test_registry_kind_two_actor_id_owned_locally(DrawObjFull *o) {
    u8 me = D_0048BF60.unk1D;
    s32 found = 0;
    Mark *m = D_0070F9F8;
    u16 i;
    u8 p;

    if (me == -1) {
        p = 0xFF;
    } else {
        p = (me & 0xFF) + 1;
    }
    for (i = 0; i < 64; i++, m++) {
        if (m->used != 0 && m->id == o->unkB98 && m->type == 2 && m->unk3 == p) {
            found = 1;
            break;
        }
    }
    return found;
}

/* (Online) tells the others we are leaving the game. */
void invalidate_local_registry_ownership(void) {
    struct {
        u8 type;
        u8 len;
        u8 data[38];
    } m;

    if (is_session_submode_1_or_2() == 1) {
        invalidate_registry_owner(D_0048BF60.unk1D);
        if (is_session_up() == 0) {
            m.type = 5;
            m.len = 4;
            func_001AF000(5, (NetMsg *)&m, 0, 4);
        }
    }
}

/* Where id is in the frame scratch's list of s16s (count at 0x820, ids from 0x824); -1 when
   it is not there. */
s16 find_resource_id(s16 id) {
    MarkIdList *w = (MarkIdList *)(D_00306590.unk4C + 0x2FF000);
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
/* Sends an NPC's state (kinds 0-7) to the other players, keeping its D_3614F0 record up to date. */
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
            msg.b.u.k0.state = o->unkFCF;
            msg.b.u.k0.hp = o->unk544;
            msg.b.b6 = o->unk1E2;
            msg.b.model = o->unkBB4;
            msg.b.b7 = o->unkB9B;
            msg.b.u.k0.w = o->unk1150;
            func_1AF000(9, &msg, 0, 4);
            t->unk30 = o->unkFCF;
            t->room = o->unk1E2;
            t->unk16 = o->unk544;
            t->unk20 = o->unkB9B;
            t->unk28 = o->unk1150;
            t->unk1E = 0;
            break;
        case 1:
            msg.size = 0x20;
            msg.b.u.k1.state = o->unkFCF;
            msg.b.u.k1.pos[0] = o->unk38[0];
            msg.b.u.k1.pos[1] = o->unk38[1];
            msg.b.u.k1.pos[2] = o->unk38[2];
            msg.b.u.k1.dir = o->unk92;
            msg.b.model = o->unkBB4;
            msg.b.b6 = o->unk1020;
            msg.b.b7 = o->unk101F;
            msg.b.u.k1.w = o->unk1150;
            t->unk30 = o->unkFCF;
            t->pos.x = o->unk38[0];
            t->pos.y = o->unk38[1];
            t->pos.z = o->unk38[2];
            t->unk14 = o->unk92;
            t->unk24 = o->unk1020;
            t->unk25 = o->unk101F;
            t->unk28 = o->unk1150;
            t->unk1E = 0;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 2:
            msg.size = 0x1C;
            msg.b.u.k1.state = o->unkFCF;
            msg.b.u.k1.pos[0] = o->unk38[0];
            msg.b.u.k1.pos[1] = o->unk38[1];
            msg.b.u.k1.pos[2] = o->unk38[2];
            msg.b.b6 = o->unk1E2;
            msg.b.model = o->unkBB4;
            msg.b.b7 = o->unk1154;
            msg.b.u.k1.w = o->unk1150;
            t->unk30 = o->unkFCF;
            t->pos.x = o->unk38[0];
            t->pos.y = o->unk38[1];
            t->pos.z = o->unk38[2];
            t->room = o->unk1E2;
            t->unk21 = o->unk1154;
            t->unk28 = o->unk1150;
            t->unk1E = 2;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 3:
            msg.size = 0xC;
            msg.b.u.k0.state = o->unkFCF;
            msg.b.b6 = o->unk1020;
            msg.b.b7 = o->unk101F;
            msg.b.model = o->unkBB4;
            func_1AF000(9, &msg, 0, 4);
            t->unk30 = o->unkFCF;
            t->room = o->unk1E2;
            t->unk24 = o->unk1020;
            t->unk25 = o->unk101F;
            t->unk1E = 0;
            break;
        case 4:
            msg.size = 0x1C;
            msg.b.u.k1.state = o->unkFCF;
            msg.b.u.k1.pos[0] = o->unk38[0];
            msg.b.u.k1.pos[1] = o->unk38[1];
            msg.b.u.k1.pos[2] = o->unk38[2];
            msg.b.b6 = o->unk1E2;
            msg.b.model = o->unkBB4;
            msg.b.b7 = o->unk1154;
            t->unk30 = o->unkFCF;
            t->pos.x = o->unk38[0];
            t->pos.y = o->unk38[1];
            t->pos.z = o->unk38[2];
            t->room = o->unk1E2;
            t->unk21 = o->unk1154;
            t->unk1E = 1;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 5:
            msg.size = 0x20;
            msg.b.u.k1.state = o->unkFCF;
            msg.b.model = o->unkBB4;
            msg.b.b6 = o->unk1020;
            msg.b.b7 = o->unk101F;
            msg.b.u.k1.w = o->unk1150;
            msg.b.u.k1.pos[0] = o->unk38[0];
            msg.b.u.k1.pos[1] = o->unk38[1];
            msg.b.u.k1.pos[2] = o->unk38[2];
            t->unk30 = o->unkFCF;
            t->pos.x = o->unk38[0];
            t->pos.y = o->unk38[1];
            t->pos.z = o->unk38[2];
            t->unk24 = o->unk1020;
            t->unk25 = o->unk101F;
            t->unk28 = o->unk1150;
            t->unk1E = 0;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 6:
            msg.size = 0x24;
            msg.b.u.k6.state = o->unkFCF;
            msg.b.u.k6.pos[0] = o->unk38[0];
            msg.b.u.k6.pos[1] = o->unk38[1];
            msg.b.u.k6.pos[2] = o->unk38[2];
            msg.b.u.k6.dir = o->unk92;
            msg.b.u.k6.hp = o->unk544;
            msg.b.b6 = o->unk1E2;
            msg.b.model = o->unkBB4;
            msg.b.b7 = o->unkB9B;
            msg.b.u.k6.w = o->unk1150;
            msg.b.u.k6.b = o->unk113C;
            func_1AF000(9, &msg, 0, 4);
            t->unk30 = o->unkFCF;
            t->pos.x = o->unk38[0];
            t->pos.y = o->unk38[1];
            t->pos.z = o->unk38[2];
            t->room = o->unk1E2;
            t->unk14 = o->unk92;
            t->unk16 = o->unk544;
            t->unk20 = o->unkB9B;
            t->unk28 = o->unk1150;
            t->unk1E = 0;
            break;
        case 7:
            msg.size = 0x18;
            msg.b.model = o->unkBB4;
            msg.b.u.k7.pos[0] = o->unk38[0];
            msg.b.u.k7.pos[1] = o->unk38[1];
            msg.b.u.k7.pos[2] = o->unk38[2];
            msg.b.u.k7.dir = o->unk92;
            func_1AF000(9, &msg, 0, 2);
            t->pos.x = o->unk38[0];
            t->pos.y = o->unk38[1];
            t->pos.z = o->unk38[2];
            t->unk14 = o->unk92;
            break;
        }
    }
}

/* Receives an NPC's state message (pack_actor_transition_selector_message_and_update_local_record_mirror_candidate's kinds) into its D_3614F0 record and the NPC. */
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
    n = D_0023BE04;
    found = NULL;
    if (D_0048BF60.unk28 == 0) {
        while (n != NULL) {
            if (n->active && n->unkBB4 == b->model) {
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
            if (from == D_0048BF60.unk1D) {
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
            if (t->room != n->unk1E2) {
                n->visible = 0;
            }
            n->unk1E2 = t->room;
            n->unk544 = t->unk16;
            n->unkB9B = b->b7;
            if (n->unkFCF == 5 && t->unk30 != 5) {
                n->unkBA0 &= ~0x01000000;
            }
            n->unk1150 = t->unk28;
            n->unkFCF = t->unk30;
            n->unkFD0[0] = 0;
            n->unkFD0[1] = 0;
            n->unkFD0[2] = 0;
            n->unkFD0[3] = 0;
            t->unk1E = 0;
            break;
        case 1:
        case 5:
            if (from == D_0048BF60.unk1D) {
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
                if (t->room != n->unk1E2) {
                    n->visible = 0;
                    n->unk38[0] = t->pos.x;
                    n->unk38[1] = t->pos.y;
                    n->unk38[2] = t->pos.z;
                    n->unk92 = t->unk14;
                } else if (!(n->unkBA0 & 0x80000)) {
                    if (kind == 5) {
                        n->unk38[0] = t->pos.x;
                        n->unk38[1] = t->pos.y;
                        n->unk38[2] = t->pos.z;
                        n->unk92 = t->unk14;
                    } else {
                        set_actor_d90_target_xyz_and_clear_delta_fields_candidate(n, &t->pos, 15);
                        n->unkD8C = t->unk14;
                        n->unk92 = t->unk14;
                    }
                }
                if (n->unkFCF == 5 && t->unk30 != 5) {
                    n->unkBA0 &= ~0x01000000;
                }
                n->unk1020 = t->unk24;
                n->unk101F = t->unk25;
                if (n->unk1150 != t->unk28) {
                    n->unk1150 = t->unk28;
                    n->unkFCF = t->unk30;
                    n->unkFD0[0] = 0;
                    n->unkFD0[1] = 0;
                    n->unkFD0[2] = 0;
                    n->unkFD0[3] = 0;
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
            n->unkFCF = 5;
            n->unk1154 = t->unk21;
            n->unk1E2 = t->room;
            n->visible = 0;
            n->unkFD0[0] = 0;
            n->unkFD0[1] = 0;
            n->unkFD0[2] = 0;
            n->unkFD0[3] = 0;
            n->unkFB7 = 0x10;
            n->unkBA0 &= ~0x80000;
            break;
        case 3:
            if (from == D_0048BF60.unk1D) {
                break;
            }
            t->unk30 = b->u.k0.state;
            t->unk24 = *(s8 *)&b->b6;
            t->unk25 = *(s8 *)&b->b7;
            t->model = b->model;
            if (n == NULL) {
                break;
            }
            if (t->room != n->unk1E2) {
                n->visible = 0;
            } else {
                n->visible = 1;
            }
            if (n->unkFCF == 5 && t->unk30 != 5) {
                n->unkBA0 &= ~0x01000000;
                n->unkFCF = t->unk30;
                n->unkFD0[0] = 0;
                n->unkFD0[1] = 0;
                n->unkFD0[2] = 0;
                n->unkFD0[3] = 0;
            }
            n->unk1E2 = t->room;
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
            n->unkFCF = 5;
            n->unk1E2 = t->room;
            n->visible = 0;
            n->unk1150 = t->unk28;
            n->unkFD0[0] = 0;
            n->unkFD0[1] = 0;
            n->unkFD0[2] = 0;
            n->unkFD0[3] = 0;
            n->unkFB7 = 0x10;
            break;
        case 7:
            if (from == D_0048BF60.unk1D) {
                break;
            }
            t->pos.x = b->u.k7.pos[0];
            t->pos.y = b->u.k7.pos[1];
            t->pos.z = b->u.k7.pos[2];
            t->model = b->model;
            if (n != NULL) {
                set_actor_d90_target_xyz_and_clear_delta_fields_candidate(n, &t->pos, 15);
            }
            t->unk1E = 0;
            break;
        case 6:
            if (from == D_0048BF60.unk1D) {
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
            if (t->room != n->unk1E2) {
                n->visible = 0;
                n->unk38[0] = t->pos.x;
                n->unk38[1] = t->pos.y;
                n->unk38[2] = t->pos.z;
                n->unk92 = t->unk14;
            } else if (!(n->unkBA0 & 0x80000)) {
                set_actor_d90_target_xyz_and_clear_delta_fields_candidate(n, &t->pos, 15);
                n->unkD8C = t->unk14;
                n->unk92 = t->unk14;
            }
            n->unk1E2 = t->room;
            n->unk544 = t->unk16;
            n->unkB9B = b->b7;
            n->unk113C = b->u.k6.b;
            if (n->unkFCF == 5 && t->unk30 != 5) {
                n->unkBA0 &= ~0x01000000;
            }
            if (n->unk1150 != t->unk28) {
                n->unk1150 = t->unk28;
                n->unkFCF = t->unk30;
                n->unkFD0[0] = 0;
                n->unkFD0[1] = 0;
                n->unkFD0[2] = 0;
                n->unkFD0[3] = 0;
            }
            t->unk1E = 0;
            n->unkFD0[2] = 1;
            break;
        }
    }
}
