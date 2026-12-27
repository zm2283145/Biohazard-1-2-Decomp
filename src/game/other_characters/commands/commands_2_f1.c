/* FILE 1 ONLY | game > other characters > commands > commands_2_f1.c */
/* Command states of computer-run characters. */

#include "common.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "savedtarget.h"
#include "gamedecl.h"

s32 Npc_GetLifeState(Npc *n);
void tick_room_script_only_when_scenario_3243da_equals29(Npc *n);
void dispatch_room_one_two_script(Npc *n);
s32 tick_actor_related_record_retry_sequence_candidate(Npc *n, u8 *c);
s32 publish_zero_actor_transition_payload_candidate(u8 id);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);
typedef struct {
    u8 pad[CHR(0xFB7)];
    u8 held;
    s8 heldB;
    u8 pad2[0xFD2 - 0xFB9];
    u8 phase;
} ScenView;
extern s32 D_0048AD94[];
void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(Thing *t);

/* A non-player character walking a fixed route, as its route task sees it. */
typedef struct {
    u8 pad0[1];
    s8 visible;             /* 0x001 */
    u8 pad2[6];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 padC[0x38 - 0xC];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[CHR(0xBA0) - CHR(0x94)];
    s32 flags;              /* 0xBA0: bit 19 keeps it from changing motion */
    u8 padBA4[CHR(0xFB7) - CHR(0xBA4)];
    u8 motion;              /* 0xFB7 */
    u8 unkFB8;              /* 0xFB8 */
    u8 padFB9[0xFCC - 0xFB9];
    s8 unkFCC;              /* 0xFCC */
    u8 padFCD[0xFD2 - 0xFCD];
    u8 stage;               /* 0xFD2: which part of the route it is on */
    u8 padFD3[0xFF4 - 0xFD3];
    u16 unkFF4;             /* 0xFF4 */
    u8 padFF6[0x1124 - 0xFF6];
    f32 target[3];          /* 0x1124: the point it walks to */
} RouteNpc;

typedef struct {
    f32 v[3];
} RouteSpot;

typedef struct {
    RouteSpot spot[2];
} RouteWaypoints;

extern RouteWaypoints D_006FBB30;   /* the route's two waypoints */
extern RouteSpot D_006FBB48;        /* where the route starts */
void Npc_WalkTo(RouteNpc *n, f32 *to);
f32 Char_GetDistance(RouteNpc *n, f32 *p);

/* Switches the character to motion `m` (unless its flags forbid it), restarting the motion's steps when it changes. */
#define ROUTE_SET_MOTION(n, m) \
    do { \
        if (!((n)->flags & 0x80000)) { \
            if ((n)->motion != (m)) { \
                (n)->act[0] = 0; \
                (n)->act[1] = 0; \
                (n)->act[2] = 0; \
                (n)->act[3] = 0; \
                (n)->unkFB8 = 0; \
            } \
            (n)->motion = (m); \
            (n)->visible = 1; \
        } \
    } while (0)

typedef struct {
    u8 pad0;
    s8 room;
    u8 pad2[6];
    Vec3 pos;
    s16 yaw;
    u8 pad16[0x28 - 0x16];
    s32 phase;
    u8 pad2C[0x78 - 0x2C];
} SavedRec;

extern SavedRec D_003614F0[];

/* Runs the room's script while the NPC lives; when it is hurt or dead, sets its state, zeroes its health and sends
   the change.
   File 1 only. */
void classify_command_admission_or_tick_room(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        dispatch_room_one_two_script(n);
        tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + CHR(0x10A4));
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}

/* Phase 0 clears the actor's held action bytes (when held) and makes it visible, then both phases wait for bit 0 of
   D_0048AD94 and advance the room route script phase.
   File 1 only. */
void idle_until_global_4b9c04_bit_one_then_advance_room_route_phase_candidate(Thing *t) {
    ScenView *v = (ScenView *)t;

    switch (v->phase) {
    case 0:
        if (!(FIELD(t, s32, CHR(0xBA0)) & 0x80000)) {
            if (v->held != 0) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->heldB = 0;
            }
            v->held = 0;
            t->visible = 1;
        }
        v->phase++;
    case 1:
        if (D_0048AD94[0] & 1) {
            advance_room_route_script_phase_and_clear_local_subphase_state_candidate(t);
        }
        return;
    }
}

/* Runs a six-stage route: it appears at the start, walks to each of two waypoints (the next stage begins within 50 units
   of the point), then turns, ends the walk motion and finally stands.
   File 1 only. */

/* Saves the actor's position, facing, room and phase into its slot of the saved record table.
   File 1 only. */
void save_actor_6d6de0_transform(Thing *t) {
    SavedRec *r = &D_003614F0[FIELD(t, u8, CHR(0xFB5))];

    r->pos = *(Vec3 *)&t->pos[0];
    r->yaw = t->rot[1];
    r->room = t->scenario;
    r->phase = FIELD(t, s32, CHR(0x1150));
}

/* Runs the room script while the NPC lives; when it is hurt or dead, sets its state, zeroes its health and sends
   the change.
   File 1 only. */
void classify_command_admission_or_tick(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        tick_room_script_only_when_scenario_3243da_equals29(n);
        tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + CHR(0x10A4));
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}
