/* BOTH GAMES | game > scripts > scripts_24.c */
/* Scripts. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "zone.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "script.h"
#include "message.h"
#include "job.h"

typedef struct {
    s8 v;
    u8 pad[3];
} ByteSlot4;

typedef struct {
    u32 flags;
    u8 pad[0x3C - 4];
} Flags3C;

typedef struct {
    s32 c[2];
} Pair;

typedef struct {
    s8 used;
    u8 pad1;
    u8 id;
    u8 pad3[0x24 - 3];
    s16 count;
} OwnedSlot;

typedef struct {
    u8 pad0[8];
    s16 max;
} InfoView;
extern s32 gScriptIfDepth[];
extern u8 D_0048BF51[];
extern ByteSlot4 D_003967B3[];
extern Flags3C D_00395744[];
extern Pair D_0048BF00[];
extern u32 D_0048ACD0[];
extern s32 D_0023BE14;
extern EnemySet gEnemySets[];
extern u8 D_0048C01E[];
extern u8 D_0048C026[];

void reset_collision_proxy_type_five_contact_status_fields_candidate(Zone *z);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
OwnedSlot *ItemSlot_FindOwned(s16 id, u16 *who);
InfoView *ItemSlot_GetInfo(u8 item);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
void Item_TakeFromHolder(s16 id);
s32 Char_FindItemSlot(DrawObjFull *obj, u16 a, u8 who);
extern u8 D_0048BF89[];
extern u8 D_00389696[];
void publish_terminal_state(DrawObjFull *p);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate(void *task);
extern DrawObjFull gPlayers[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern s16 D_0070951C[];
extern Thing *D_0023C028;
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3980(Thing *t);

u32 D_00709280[4] = {
    0x005001C2U, 0x00050032U, 0x00050064U, 0x00050082U,
};

#ifdef VERSION_F1
/* script_op_restart_type_five_byte_parameter_candidate: room script command, restart type five byte parameter.
   Script op: restarts every type 5 zone with the given id and sets its on flag and three parameters.
   File 1 only. */
s32 script_op_restart_type_five_byte_parameter_candidate(u32 *args) {
    Zone *z;
    s32 id;
    u8 b;
    u16 w;
    u16 v;

    id = args[0];
    v = args[1];
    b = args[2];
    w = args[3];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk50 = v;
                FIELD(z, u8, 0x58) = b;
                FIELD(z, u16, 0x56) = w;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* script_op_selected_actor_transition_candidate: room script command, selected actor transition.
   Script command: unless the selected player is out of the game, sets two flags and publishes its terminal state.
   File 1 only. */
s32 script_op_selected_actor_transition_candidate(u32 *args) {
    if (Char_IsOutOfGame(&gPlayers[gGamePlayerNo[0]], 0) != 0) {
        return 0;
    }
    D_0048BF89[0] = 1;
    D_00389696[0] = 1;
    publish_terminal_state(&gPlayers[gGamePlayerNo[0]]);
    return 0;
}

/* Script command: stores a byte in every player actor's field at 0x54D.
   File 1 only. */
s32 script_op_set_all_actor_byte54d(u32 *args) {
    s32 i;
    u8 v = args[0];

    for (i = 0; i < D_0023BE14; i++) {
        gPlayers[i].form = v;
    }
    return 0;
}

/* Creates a callback task bound to the room script model named by args[0] (through the script's byte table at
   0x8004), with the task's fields filled from the other script arguments.
   File 1 only. */
s32 script_op_create_resource_callback_task_6b7000(u8 *args) {
    u8 *e;
    u8 *w;

    if ((e = create_callback_task(0, tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate)) != NULL) {
        w = gOptions.script + 0x8000;
        e[6] = (*(u8 **)(w + 4))[args[0]];
        bind_model_slot_to_external_pose_and_copy_current_pose(e[6], e + 0x30);
        e[4] = *(s32 *)(args + 4);
        *(u8 **)(e + 0x24) = w + (*(s32 **)(w + 0x10))[args[8]];
        *(s16 *)(e + 0x10) = *(s32 *)(args + 0xC);
    }
    return 0;
}

/* script_op_condition_mapped_resource_presence: room script command, condition mapped resource presence.
   Script condition: tests whether the resource mapped to the given slot exists (second byte set) or is absent, and
   skips the false branch otherwise.
   File 1 only. */
s32 script_op_condition_mapped_resource_presence(u8 *args) {
    s8 k;
    s8 idx;
    u8 flag;

    idx = args[0];
    flag = args[4];
    gScriptIfDepth[D_0048BF51[0]]++;
    k = D_003967B3[idx].v;
    if (flag != 0) {
        if (k < 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else if (k >= 0) {
        if (!(D_00395744[k].flags & 2)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* script_op_condition_consume_session_counter: room script command, condition consume session counter.
   Script condition: takes one from the per-player counter (the local player's while idle, else player 0) and
   skips the false branch when the test on it fails.
   File 1 only. */
s32 script_op_condition_consume_session_counter(u32 *args) {
    s32 idx;
    s32 flag;
    s32 p;
    s32 *c;

    idx = args[0];
    flag = args[1];
    gScriptIfDepth[D_0048BF51[0]]++;
    if (is_session_offline() == 1) {
        p = gGamePlayerNo[0];
    } else {
        p = 0;
    }
    if (flag != 0) {
        c = &D_0048BF00[p].c[idx];
        if (*c == 0) {
            Script_SkipFalseIf();
            return 2;
        }
        (*c)--;
    } else {
        c = &D_0048BF00[p].c[idx];
        if (*c != 0) {
            (*c)--;
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition on a pair of flag banks (D_0048AC10 and D_0048ACD0): with the second word set both bits must be
   set and clear respectively to continue, otherwise the first bit decides; skips the false branch otherwise.
   File 1 only. */
s32 script_op_condition_alternate_flag_transition_pair(u32 *args) {
    u32 n;
    s32 v;
    u32 w;

    n = args[0];
    v = args[1];
    gScriptIfDepth[D_0048BF51[0]]++;
    if (v != 0) {
        if ((1 << (n & 0x1F)) & ((u32 *)&D_0048AC10)[n >> 5]) {
            w = D_0048ACD0[n >> 5];
            if (w & (1 << (n & 0x1F))) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((1 << (n & 0x1F)) & ((u32 *)&D_0048AC10)[n >> 5]) {
            w = D_0048ACD0[n >> 5];
            if ((w & (1 << (n & 0x1F))) == 0) {
                Script_SkipFalseIf();
                return 2;
            }
        }
    }
    return 0;
}

/* Script op: like script_op_restart_type_five_byte_parameter_candidate with the full parameter set.
   File 1 only. */
s32 func_00660F70(u32 *args) {
    Zone *z;
    s32 id;
    s32 x;
    u16 w;
    s16 h;
    s32 c;
    u16 t;

    id = args[0];
    x = args[1];
    t = args[2];
    w = args[3];
    h = args[4];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    c = t;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk50 = w;
                z->unk6A = h;
                FIELD(z, s16, 0x6C) = 0;
                z->unk74 = x;
                FIELD(z, s32, 0x70) = c;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* script_op_condition_any_actor_excluded_predicate: room script command, condition any actor excluded predicate.
   Script condition over the actors (gPlayers, D_0023BE14 of them): with the flag set it skips the false branch as
   soon as one is out of the game; with the flag clear it skips unless one is.
   File 1 only. */
s32 script_op_condition_any_actor_excluded_predicate(s32 *args) {
    s32 i;
    s32 f;

    f = *args;
    gScriptIfDepth[D_0048BF51[0]]++;
    if (f != 0) {
        for (i = 0; i < D_0023BE14; i++) {
            if (Char_IsOutOfGame(&gPlayers[i], 0) != 0) {
                Script_SkipFalseIf();
                return 2;
            }
        }
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (Char_IsOutOfGame(&gPlayers[i], 0) != 0) {
            return 0;
        }
    }
    Script_SkipFalseIf();
    return 2;
}

/* script_op_update_matching_scene_record_transform: room script command, update matching scene record transform.
   Script op: rewrites the position and one word of the first scene record that matches the given two bytes.
   File 1 only. */
s32 script_op_update_matching_scene_record_transform(u32 *args) {
    u16 w;
    s16 i;
    EnemySet *r;
    s32 x;
    u8 m;
    s32 y;
    u8 k;
    s32 z;

    x = args[2];
    y = args[3];
    z = args[4];
    w = args[5];
    k = args[0];
    m = args[1];
    r = gEnemySets;
    for (i = 0; i < D_0048C01E[0]; i++, r++) {
        if (r->flag == k) {
            if (r->groupNumber == m) {
                r->pos[0] = x;
                r->pos[1] = y;
                r->pos[2] = z;
                r->rot[1] = w;
                break;
            }
        }
    }
    return 0;
}

/* script_op_set_resource_quantity_with_cap_candidate: room script command, set resource quantity with cap.
   Script op: sets the owned item's count, capped at its maximum; an item that cannot be kept at zero is taken from
   its holder instead. Does nothing for item 0x1F while idle with bit 0 of D_0048C026 set.
   File 1 only. */
s32 script_op_set_resource_quantity_with_cap_candidate(u16 *args) {
    OwnedSlot *slot;
    u16 who;
    u16 id;
    s16 n;

    id = args[0];
    n = args[2];
    if (is_session_offline() == 1 && (D_0048C026[0] & 1) && id == 0x1F) {
        return 0;
    }
    slot = ItemSlot_FindOwned((s16)id, &who);
    if (slot != NULL) {
        if (slot->used != 0) {
            if (ItemSlot_GetInfo(slot->id)->max < n) {
                n = ItemSlot_GetInfo(slot->id)->max;
            }
            if (ItemSlot_TestFlags(slot->id, 0x40000) != 0 && n == 0) {
                Item_TakeFromHolder((s16)id);
            } else {
                slot->count = n;
            }
        }
    }
    return 0;
}

/* Script op: sets or clears a bit of the session flag words according to Char_FindItemSlot on the local player.
   File 1 only. */
s32 script_op_set_session_flag_from_actor_resource_test(u32 *args) {
    DrawObjFull *o;
    u32 n;
    u8 p;
    u16 id;

    p = gGamePlayerNo[0];
    id = args[0];
    n = args[1];
    o = &gPlayers[p];
    if (o == NULL || o->active == 0 || o->isNpc != 0) {
        return 0;
    }
    if (Char_FindItemSlot(o, id, p) & 0xFF) {
        ((u32 *)&D_0048AC10)[n >> 5] |= 1 << (n & 0x1F);
    } else {
        ((u32 *)&D_0048AC10)[n >> 5] &= ~(1 << (n & 0x1F));
    }
    return 0;
}

/* Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x19/0x1A by the current frame and act[1], waits for the
   animation and the view check, then hands over to func_006D3980.
   File 1 only. */
void func_006D1360(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 2;
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            func_006D36F0(t, 5, 0, 0.0f, 5.0f);
            t->parts[33] |= 1;
        }
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 2;
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
            break;
        }
        t->act[2] = 1;
        func_006D36F0(t, 5, 0, 0.0f, 5.0f);
        t->parts[33] |= 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (Thing_IsInView(t, D_0023C028->pos, 0x1554)) {
            t->act[2] = 2;
            t->timer0 = -1;
        }
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_006D3980(t);
        }
        break;
    }
}
#endif

extern s16 D_0070958E[];
extern void *D_00707D74[];
extern u32 D_00709280[];
s32 disabled_feature_query_zero(s32 flag);
void flmatInit(Mat44 *m);
void *Effect_SpawnWithCounter(s32 id, Mat44 *m, f32 *ofs, s32 counter);

/* Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x17 by the motion now playing, and at frame 110 of 0x17
   puts effect 0x81 on the floor under two bones of its model; then hands over to func_006D3980 unless feature 0x27
   is off. Alongside (act[3]), motion D_0070958E swaps its shadow from frame 104 to frame 284.
   Both games. */
void Scr_MotionStepSpawningFloorEffects(Thing *t) {
    Mat44 m;
    f32 *bone;

    switch (t->act[2]) {
    case 0xFF:
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            func_006D36F0(t, 0x17, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            func_006D36F0(t, 5, 0, 0.0f, 5.0f);
            t->parts[33] |= 1;
        }
        t->tellOthers = 0x3C;
        break;
    case 0:
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            func_006D36F0(t, 0x17, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            func_006D36F0(t, 5, 0, 0.0f, 5.0f);
            t->parts[33] |= 1;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            func_006D36F0(t, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 110.0f)) {
            t->act[2]++;
            FIELD(t, u8, VER(0xD6D, 0xD89)) = 1;
            flmatInit(&m);
            bone = FIELD(t->model, f32 *, 0x8C4);
            bone[13] = t->floorY;
            Effect_SpawnWithCounter(0x81, &m, &bone[12], 0);
            bone = FIELD(t->model, f32 *, 0x8D0);
            bone[13] = t->floorY;
            Effect_SpawnWithCounter(0x81, &m, &bone[12], 0);
        }
        break;
    case 3:
        if (!disabled_feature_query_zero(0x27) && tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_006D3980(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (D_0070958E[0] == (u16)t->layers[0].motion && !(t->layers[0].frame < 104.0f)) {
            t->act[3] = 1;
            t->shadowDef = D_00707D74[1];
            t->unkC80 = 1;
            t->unkC81 = 1;
            t->unkC70.v[2] = (f32)(u32)((u16 *)D_00709280)[0];
            t->unkC68 = (f32)(u32)((u16 *)D_00709280)[1];
        }
        break;
    case 1:
        if (D_0070958E[0] == (u16)t->layers[0].motion && !(t->layers[0].frame < 284.0f)) {
            t->act[3]++;
            t->shadowDef = D_00707D74[0];
        }
        break;
    }
}

extern s16 D_0023C034;
extern void *D_00707D74[];
extern void *D_0023B31C[];
extern Vec4f **D_006F4D2C[];
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
void func_00340310(s32 x, s32 y, s32 z, Mat44 *m);
void *memset(void *p, s32 c, u32 n);

#ifdef VERSION_F1
/* Sets up an enemy of the kind func_006D3980 finishes: targets the first player in play (D_0023C028), builds its
   matrix, shows it, starts motion 0, sets its full hp and the hp it staggers at (1000 less), clears its motion
   layers' byte 0x1B, its timers and prevAct, and gives it its collision mask, shadow, hit shape and start pose.
   Its name stays a number: the File 1 pointer tables hold 0x006D0150 as a pair of screen coordinates.
   File 1 only. */
void func_006D0150(Thing *t) {
    t->target = D_0023C028 = (Thing *)&gPlayers[Enemy_FindFirstPlayerInPlay(t)];
    t->targetIndex = D_0023C028->kind;
    t->unkD45 = 0;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1;
    t->castsShadow = 0;
    t->enemyFlags |= 0x201;
    func_006D36F0(t, 0, 0, 0.0f, 0.0f);
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->unk_D56 = 0;
    t->unkD66[1] = 0;
    t->unk_D4A = 1;
    t->unk_D50 = 0;
    t->nextNode = 0;
    t->node = 0;
    t->maxHp = t->hp;
    t->staggerHp = t->hp - 1000;
    for (D_0023C034 = 0; D_0023C034 < t->anims->per; D_0023C034++) {
        t->layers[D_0023C034].unk10[0xB] = 0;
    }
    t->unkD30[1] = 8;
    t->unkD41[2] = 12;
    t->shadowDef = D_00707D74[0];
    t->hitShape = D_0023B31C[0];
    t->unkC70 = *D_006F4D2C[0][1];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 0x10;
    t->lookBone = 0x16;
    t->unkC84 = 1;
    t->unkD48 = 0;
    FIELD(t, u8, VER(0xCE8, 0xCE8)) = 0;
    FIELD(t, u8, VER(0xCFC, 0xCFC)) = 0;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    func_006D3980(t);
}
#endif

/* The next point of its route. */
typedef struct {
    u8 pad0[VER(0xC44, 0xC60)];
    Vec3 goal;              /* 0xC44 / 0xC60 */
} RouteGoalView;

extern u8 gFrameStep;
extern s16 D_0023B3D8[4];
u16 random_number(s32 n);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
void or_primary_animation_track_flags_82(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *owner, s32 id, u8 table);
#ifdef VERSION_F2
/* File 2's own copy of this. */
#define periodically_recompute_target_heading_and_return_limited_turn_step_candidate func_00613E30
#endif

s16 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, void *pos, s16 a, u16 view,
    s8 b);

/* A scripted Thanatos's route step (from D_00709210): like Thanatos_RouteAheadStep it goes from node to node of the
   route map, each time taking the neighbour most nearly ahead (Nav_NeighbourToward), and moves with motion 4. It
   takes its collision sphere from the model's third entry, waits 90 frames before it steers, turns twice as fast,
   and ends the action (func_006D3980) when there is no next node, at the end of motion 2's turn or when its timer
   (D_0023B3D8) runs out. Looks for a target within 250 unless unkD65 is set.
   File 2 gives it two more seconds when it starts.
   Both games. */
void Thanatos_ScriptedRouteAheadStep(Thing *t) {
    RouteGoalView *g = (RouteGoalView *)t;

    t->unkC70 = *D_006F4D2C[0][2];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    if (t->unkD65 == 0) {
        Thing_PickTarget(t, 0xFA);
    }
    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(&g->goal.x, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            func_006D36F0(t, 4, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        if (Thing_IsInView(t, &g->goal.x, 0xAAA0) == 0) {
            t->act[0] = 1;
            t->act[1] = 2;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        } else {
            t->act[2] = 1;
            t->act[3] = 0;
        }
        t->timer1 = D_0023B3D8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->tellOthers = 0x3B;
        return;
    case 0:
        t->act[2]++;
#ifdef VERSION_F2
        t->timer1 += 120 / gFrameStep; /* File 2 gives it two more seconds */
#endif
        if ((u16)t->layers[0].motion != 0x6E) {
            or_primary_animation_track_flags_82(t);
            func_006D36F0(t, 4, 0, 0.0f, 10.0f);
            t->parts[33] = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x70, 1);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        t->timer0 = 90 / gFrameStep;
        break;
    case 1:
        if (--t->timer0 <= 0) {
            t->timer0 = 0;
            if (t->unkBD4 <= 100.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NeighbourToward(&g->goal.x, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
                if (t->nextNode == 0xFF) {
                    func_006D3980(t);
                    return;
                }
                t->tellOthers = 0x44;
                if (Thing_IsInView(t, &g->goal.x, 0x71C) == 0) {
                    return;
                }
                t->act[2] = 1;
                t->timer1 = D_0023B3D8[random_number(1) & 3];
                t->timer1 = t->timer1 / gFrameStep;
            }
        }
        if (VER_LABEL(t->targetHidden, (s8)t->targetHidden) != 0) { /* File 2 reads it signed */
            t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
                t->turnSpeed * 2, 0xE38, 0);
        } else {
            t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
                t->turnSpeed * 2, 0x6AA4, t->unkC84);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_006D3980(t);
        }
        return;
    }
    if (--t->timer1 <= 0) {
        func_006D3980(t);
    }
}

extern s16 D_00709516[];
extern f32 D_0023C020;
extern f32 D_0023C01C;
extern f32 D_0023C018;
u32 func_006D2B30(Thing *t);
s32 Thanatos_ScriptedTryRetarget(Thing *t);
s32 Scr_PickRangeAction(Thing *t);
s32 func_006D4040(Thing *t, u8 kind);
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
f32 Math_SafeSqrt(f32 x);

#ifdef VERSION_F2
s32 func_006DE5A0(Thing *t);
#endif
#ifdef VERSION_F2
/* File 2's own name for this. */
#define func_00604690 func_006128C0
#endif
s32 func_00604690(DrawObjFull *a, s16 idx);

/* Whether a scripted Thanatos turns on a player now (then it starts action 2, step 3, and this gives 1). Only the
   machine that runs it decides, and not while unk_D50 is set. Half the time it goes for its current target
   (D_0023C028) when that one can be picked (func_00604690) and is more than 100 above or below it. Otherwise, with a
   chance of 8 in 16 (1 in 16 once it is interested in any player), it takes the first player in its unkBB6 order
   that it can pick.
   File 2 asks its own copies of the room-owner check and the target check.
   Both games. */
s32 Thanatos_ScriptedTryRetarget(Thing *t) {
    s8 r;
    s32 k;
    s16 j;
    s16 n;
    s16 i;
    f32 d;

#ifdef VERSION_F2
    if ((u8)func_006DE5A0(t) == 0) { /* File 2 asks its own copy */
#else
    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
#endif
        return 0;
    }
    if (t->unk_D50 != 0) {
        return 0;
    }
    if ((random_number(1) & 0xF) < 8 &&
        func_00604690((DrawObjFull *)t, (s16)D_0023C028->kind == 1)) {
        d = D_0023C028->pos[1] - t->pos[1];
        if (!(d <= 100.0f) || d < -100.0f) {
            t->act[0] = 2;
            t->act[1] = 3;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return 1;
        }
    }
    for (j = 0, n = 0; j < 4; j++) {
        if (t->interest[0][j] != 0) {
            n = 7;
        }
    }
    if ((random_number(1) & 0xF) < 8 - n) {
        for (i = 0; k = i, k < 4; i++) {
            r = func_00604690((DrawObjFull *)t, t->unkBB6[k]);
            if (r == -1) {
                continue;
            }
            if (r == 1) {
                break;
            }
        }
        if (r == 1) {
            t->targetIndex = t->unkBB6[k];
            t->target = D_0023C028 = (Thing *)&gPlayers[t->unkBB6[k]];
            t->act[0] = 2;
            t->act[1] = 3;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return 1;
        }
    }
    return 0;
}


/* A scripted Thanatos's chase walk (a step from its tables): like Thanatos_ChaseWalkStep it walks after its
   target, by the route map (Nav_NextPoint) while func_006D4040 finds the way blocked, and starts running as soon as
   func_006D2B30 gives a speed (not while unkD65 is set). Once unkD48 has run out it may switch target
   (Thanatos_ScriptedTryRetarget) or, within 500, pick a range attack (Scr_PickRangeAction). It gives up (action 5) when its target
   no longer interests it.
   File 2 turns away and checks its speed only on the machine that runs it, measures the distance before the timer, and asks the room owner with 13.
   Both games. */
void Thanatos_ScriptedChaseWalkStep(Thing *t) {
    RouteGoalView *g = (RouteGoalView *)t;
    f32 speed;

    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (VER(1, func_006DE5A0(t)) && Thing_IsInView(t, &g->goal.x, 0xAAA0) == 0) { /* File 2: only on the machine that runs it */
            t->act[2] = 2;
            func_006D36F0(t, 10, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        if (D_00709516[0] != (u16)t->layers[0].motion) {
            func_006D36F0(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (t->unkD65 == 0 && VER(1, func_006DE5A0(t))) {
            speed = (f32)func_006D2B30(t);
            if (speed) {
                t->act[1] = 1;
#ifdef VERSION_F2
                t->act[2] = 0xFF;
#endif
                or_primary_animation_track_flags_82(t);
                func_006D36F0(t, 4, 0, speed, 10.0f);
                return;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->unkD48 != 0) {
            break;
        }
        if (Thanatos_ScriptedTryRetarget(t)) {
            return;
        }
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, D_0023C028, 0x4718, VER(0, 13), 500.0f)
            && Scr_PickRangeAction(t)) {
            return;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 4 / gFrameStep;
            func_006D36F0(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000;
        }
        return;
    }
    if (func_006D4040(t, D_0023C028->kind)) {
#ifdef VERSION_F2
        D_0023C020 = g->goal.x - t->pos[0];
        D_0023C01C = g->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        if (t->unkD68 != 0) {
            if (--t->timer1 <= 0) {
                t->unkBD4 = 0.0f;
            }
        } else {
            t->unkBD4 = 0.0f;
        }
#else
        if (t->unkD68 != 0) {
            if (--t->timer1 <= 0) {
                t->unkBD4 = 0.0f;
            }
        } else {
            t->unkBD4 = 0.0f;
        }
        D_0023C020 = g->goal.x - t->pos[0];
        D_0023C01C = g->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
#endif
        if (D_0023C018 <= 100.0f) {
            t->node = t->nextNode;
            t->nextNode = Nav_NextPoint(&g->goal.x, D_0023C028->pos, t->pos);
            t->timer1 = 0x258 / gFrameStep;
        }
        t->unkD68 = 1;
    } else {
        t->unkD68 = 0;
        g->goal.x = D_0023C028->pos[0];
        g->goal.z = D_0023C028->pos[2];
    }
    if (t->interest[0][D_0023C028->kind] == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        return;
    }
    if (VER_LABEL(t->targetHidden, (s8)t->targetHidden) != 0) {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
            t->turnSpeed2, 0xE38, 0);
    } else {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
            t->turnSpeed, 0x6AA4, t->unkC84);
    }
}


/* Its jump: what its speed gains a frame (0xCC) and its speed (0xD58, in File 2 0xD74). */
typedef struct {
    u8 pad0[0xCC];
    f32 accel[3];           /* 0xCC */
    u8 padD8[VER(0xC44, 0xC60) - 0xD8];
    Vec3 goal;              /* 0xC44 / 0xC60 */
    u8 padC50[VER(0xD58, 0xD74) - VER(0xC50, 0xC6C)];
    f32 vel[3];             /* 0xD58 / 0xD74 */
} JumpAtView;

extern s16 D_0070956A[];
extern s16 D_00709522[];
s32 Enemy_PlayVariedSoundAtFrame(s32 frame, void *t, s32 sound, s32 vary, f32 speed);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
void flvecApplyMat33(void *out, const void *in, const void *m);
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(f32 a, s32 b, s32 c, s16 d);
#ifdef VERSION_F2
void func_00595390(f32 a, s32 b, s32 c, s16 d, s32 e);
#endif


/* A scripted Thanatos's leap onto its target: it crouches (motion 5) unless already standing in motion 4, jumps up
   and forward with motion 0x11 (rising at 150, falling by 5 a frame), hangs over its target for a time that grows
   with the distance, comes down on it with sound 0x33, then lands with motion 0x12, a dust effect (0x81) and a camera
   shake, and ends the action (func_006D3980) when the landing motion ends. Sub-step 3 (act[3]) may move it over its
   target's spot once more after a random wait.
   File 2 keeps its goal at 0xC60 and its speed at 0xD74, and its camera call takes one more value.
   Both games. */
void Thanatos_ScriptedJumpAtTarget(Thing *t) {
    JumpAtView *v = (JumpAtView *)t;
    Mat44 m;
    Vec3 dir;
    Vec3 fwd;
    s16 ang[4];

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x41;
        /* fall through */
    case 0:
        t->act[3] = 0;
        t->unk_D50 = 0x2D0 / gFrameStep;
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            if (D_0070956A[0] != (u16)t->layers[0].motion) {
                func_006D36F0(t, 0x11, 0, 0.0f, 10.0f);
            }
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
            break;
        }
        t->act[2] = 1;
        func_006D36F0(t, 5, 0, 0.0f, 5.0f);
        t->parts[33] |= 1;
        return;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            func_006D36F0(t, 0x11, 0, 0.0f, 10.0f);
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
        }
        return;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++;
            t->noHitTimer = 0xFF;
            t->castsShadow = 0;
        }
        break;
    case 3:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        t->pos[0] += v->vel[0];
        v->vel[0] += v->accel[0];
        t->pos[2] += v->vel[2];
        v->vel[2] += v->accel[2];
        if (v->vel[1] < 0.0f) {
            t->act[2]++;
        }
        break;
    case 4:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        t->act[2]++;
        D_0023C020 = v->goal.x - t->pos[0];
        D_0023C01C = v->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        t->timer0 = D_0023C018 / 500.0f;
        t->timer0 = t->timer0 * 4;
        t->timer0 = t->timer0 / gFrameStep;
        break;
    case 5:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        if (--t->timer0 <= 0) {
            t->act[2]++;
            t->castsShadow = 1;
            Enemy_PlayVariedSoundAtFrame(t->layers[0].frame, t, 0x33, 1, 1.0f);
            if (t->act[3] < 2) {
                t->act[3] = 0x63;
                v->goal = *(Vec3 *)D_0023C028->pos;
                t->pos[0] = v->goal.x;
                t->pos[2] = v->goal.z;
            }
        }
        Geom_PitchAndHeadingTo(ang, t->pos, D_0023C028->pos);
        t->rot[1] = ang[1];
        break;
    case 6:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        if (t->pos[1] < t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            func_006D36F0(t, 0x12, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            flmatInit(&m);
            Effect_SpawnWithCounter(0x81, &m, t->pos, 0);
#ifdef VERSION_F2
            func_00595390(2.0f, 0, 0, 30 / gFrameStep, 0); /* File 2's camera call takes one more value */
#else
            queue_camera_mode_five_task_parameters_and_clear_phase_candidate(2.0f, 0, 0, 30 / gFrameStep);
#endif
        }
        break;
    case 7:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_006D3980(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (D_0070951C[0] != (u16)t->layers[0].motion && D_00709522[0] != (u16)t->layers[0].motion) {
            t->act[3]++;
            t->timer3 = random_number(1) & 0x7F;
            t->timer3 = t->timer3 + 0x3F;
            t->timer3 = t->timer3 & 0x7F;
        }
        break;
    case 1:
        if (--t->timer3 <= 0 && t->act[2] >= 4) {
            t->act[3]++;
            v->goal = *(Vec3 *)D_0023C028->pos;
            t->pos[0] = v->goal.x;
            t->pos[2] = v->goal.z;
        }
        break;
    }
}


s32 func_006D2C20(Thing *t);

#ifdef VERSION_F1
/* A scripted Thanatos's chase run: it runs after its target for up to 240 frames (then rests, action 2 step 3),
   steering like the walk step at four times its turn speed, and stops to swipe (sub-step 2, then action 1) once its
   wait runs out and func_006D2C20 says so, or once the target is within 150. It gives up (action 5) when its target
   no longer interests it, and turns half round when the target starts out of view.
   File 1 only. */
void Thanatos_ScriptedChaseRunStep(Thing *t) {
    RouteGoalView *g = (RouteGoalView *)t;

    t->unkC70 = *D_006F4D2C[0][2];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        t->timer1 = 0xF0 / gFrameStep;
        if (Thing_IsInView(t, &g->goal.x, 0xAAA0) == 0) {
            t->act[2] = 3;
            t->parts[33] |= 1;
            func_006D36F0(t, 10, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            or_primary_animation_track_flags_82(t);
            func_006D36F0(t, 4, 0, 0.0f, 10.0f);
        }
        t->parts[33] = 0;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x70, 1);
        break;
    case 1:
        t->noHitTimer = 0xFF;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[0] = 2;
            t->act[1] = 3;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        if (--t->timer0 <= 0) {
            t->timer0 = 0;
            if (func_006D2C20(t)) {
                t->act[2] = 2;
                func_006D36F0(t, 5, 0, 0.0f, 5.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(t);
                t->parts[33] |= 1;
                return;
            }
        } else if (t->unkBD4 <= 150.0f) {
            t->act[2] = 2;
            func_006D36F0(t, 5, 0, 0.0f, 5.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            t->parts[33] |= 1;
            return;
        }
        if (t->interest[0][D_0023C028->kind] == 0) {
            t->act[2] = 5;
            return;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        return;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            t->timer3 = 4 / gFrameStep;
            func_006D36F0(t, 4, 0, 0.0f, 10.0f);
        }
        return;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer3 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000;
            t->parts[33] = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x70, 1);
        }
        return;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        return;
    }
    if (func_006D4040(t, D_0023C028->kind)) {
        if (t->unkD68 != 0) {
            if (--t->timer1 <= 0) {
                t->unkBD4 = 0.0f;
            }
        } else {
            t->unkBD4 = 0.0f;
        }
        D_0023C020 = g->goal.x - t->pos[0];
        D_0023C01C = g->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        if (D_0023C018 <= 100.0f) {
            t->node = t->nextNode;
            t->nextNode = Nav_NextPoint(&g->goal.x, D_0023C028->pos, t->pos);
            t->timer1 = 0x258 / gFrameStep;
        }
        t->unkD68 = 1;
    } else {
        t->unkD68 = 0;
        g->goal.x = D_0023C028->pos[0];
        g->goal.z = D_0023C028->pos[2];
    }
    if (t->targetHidden != 0) {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
            t->turnSpeed2 * 4, 0xE38, 0);
    } else {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
            t->turnSpeed * 4, 0x6AA4, 1);
    }
}

void func_006D3B60(Thing *t);

#endif

/* A scripted Thanatos's patrol walk: it walks (motion 3) from route node to node, each time taking the neighbour
   most nearly ahead, steering at its own turn speed, and ends the action (func_006D3980) when there is no next node
   or its timer (D_0023B3D8) runs out. Unless unkD65 is set, a target within 250 makes it pick a calm action
   (func_006D3B60); in action 1 step 0 it then starts to run (motion 4) at the speed func_006D2B30 gives.
   Thanatos_ScriptedTryRetarget may switch it to its target on the way.
   File 2 looks for a target only past the first steps, and after each start holds off for 30 frames (the counter at 0xD70); starting also adds 120 frames to its time.
   Both games. */
void Thanatos_ScriptedPatrolWalkStep(Thing *t) {
    RouteGoalView *g = (RouteGoalView *)t;
    f32 speed;

    t->parts[33] |= 1;
    if (VER(1, t->act[2] != 0xFF && t->act[2] != 0) && t->unkD65 == 0 && Thing_PickTarget(t, 0xFA)) {
        func_006D3B60(t);
        if (t->act[0] == 1 && t->act[1] == 0) {
            speed = (f32)func_006D2B30(t);
            if (speed) {
                t->act[1] = 1;
                t->parts[33] = 0;
                or_primary_animation_track_flags_82(t);
                func_006D36F0(t, 4, 0, speed, 10.0f);
                return;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
#ifdef VERSION_F2
        t->unkD65 = 1;
        FIELD(t, s16, 0xD70) = 30 / gFrameStep;
#endif
        t->nextNode = Nav_NeighbourToward(&g->goal.x, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
        if (t->nextNode == 0xFF) {
            func_006D3980(t);
            return;
        }
        if (D_00709516[0] != (u16)t->layers[0].motion) {
            func_006D36F0(t, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        if (Thing_IsInView(t, &g->goal.x, 0xAAA0) == 0) {
            t->act[0] = 1;
            t->act[1] = 2;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        } else {
            t->act[2] = 1;
            t->act[3] = 0;
        }
        t->timer1 = D_0023B3D8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->tellOthers = 0x3B;
        return;
    case 0:
        t->act[2]++;
#ifdef VERSION_F2
        t->unkD65 = 1;
        FIELD(t, s16, 0xD70) = 30 / gFrameStep;
        t->timer1 += 120 / gFrameStep;
#endif
        if (D_00709516[0] != (u16)t->layers[0].motion) {
            func_006D36F0(t, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        t->timer0 = 60 / gFrameStep;
        break;
    case 1:
        if (Thanatos_ScriptedTryRetarget(t)) {
            tick_actor_animation_tracks_candidate(t, 1.0f);
            return;
        }
        D_0023C020 = g->goal.x - t->pos[0];
        D_0023C01C = g->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        if (--t->timer0 <= 0) {
            t->timer0 = 0;
            if (D_0023C018 <= 100.0f) {
                t->node = t->nextNode;
                if (Thanatos_ScriptedTryRetarget(t)) {
                    return;
                }
                t->nextNode = Nav_NeighbourToward(&g->goal.x, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
                if (t->nextNode == 0xFF) {
                    func_006D3980(t);
                    return;
                }
                t->tellOthers = 0x44;
                if (Thing_IsInView(t, &g->goal.x, 0x71C) == 0) {
                    return;
                }
                t->act[2] = 1;
                t->timer1 = D_0023B3D8[random_number(1) & 3];
                t->timer1 = t->timer1 / gFrameStep;
            }
        }
        if (VER_LABEL(t->targetHidden, (s8)t->targetHidden) != 0) {
            t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
                t->turnSpeed, 0xE38, 0);
        } else {
            t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
                t->turnSpeed, 0x6AA4, t->unkC84);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
    if (--t->timer1 <= 0) {
        func_006D3980(t);
    }
#ifdef VERSION_F2
    /* File 2 holds off looking for a target until this runs out. */
    if (--FIELD(t, s16, 0xD70) <= 0) {
        t->unkD65 = 0;
    } else {
        t->unkD65 = 1;
    }
#endif
}

#ifdef VERSION_F1

/* Its jumps: what its speed gains a frame (0xCC), its speed (0xD58), that it has landed (0xD6D) and its route step
   (0xD6F, as func_006D1FC0 keeps it). */
typedef struct {
    u8 pad0[0xCC];
    f32 accel[3];           /* 0xCC */
    u8 padD8[ENM(0xD58) - 0xD8];
    f32 vel[3];             /* 0xD58 */
    u8 padD64[ENM(0xD6D) - ENM(0xD58) - 0xC];
    u8 landed;              /* 0xD6D */
    u8 padD6E;
    u8 step;                /* 0xD6F */
} LeapsView;

extern s8 D_0023B3B8[4];
void func_006D1FC0(Thing *t);

/* A scripted Thanatos's run of leaps: like Thanatos_ScriptedJumpAtTarget it crouches, leaps up and comes down,
   but each time it comes down on the next waypoint of its route (func_006D1FC0, starting at a random one), and it
   leaps again 30 frames into each landing until its count of leaps (D_0023B3B8, 1 to 4 picked at random) runs out.
   Each landing raises dust (0x81) and sets landed; the last ends the action (func_006D3980) when its motion ends.
   File 1 only. */
void Thanatos_ScriptedLeapAlongRoute(Thing *t) {
    LeapsView *v = (LeapsView *)t;
    Mat44 m;
    Vec3 dir;
    Vec3 fwd;
    s16 ang[4];
    s16 ang2[4];

    switch (t->act[2]) {
    case 0xFF:
        t->timer1 = D_0023B3B8[random_number(1) & 3];
        v->step = random_number(1) & 0xF;
        v->step++;
        t->tellOthers = 0x57;
        /* fall through */
    case 0:
        t->act[3] = 0;
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            if (D_0070956A[0] != (u16)t->layers[0].motion) {
                func_006D36F0(t, 0x11, 0, 0.0f, 10.0f);
            }
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
            break;
        }
        t->act[2] = 1;
        func_006D36F0(t, 5, 0, 0.0f, 5.0f);
        t->parts[33] |= 1;
        return;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            func_006D36F0(t, 0x11, 0, 0.0f, 10.0f);
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
        }
        return;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++;
            t->noHitTimer = 0xFF;
            t->castsShadow = 0;
        }
        break;
    case 3:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        t->pos[0] += v->vel[0];
        v->vel[0] += v->accel[0];
        t->pos[2] += v->vel[2];
        v->vel[2] += v->accel[2];
        if (v->vel[1] < 0.0f) {
            t->act[2]++;
        }
        break;
    case 4:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        t->act[2]++;
        D_0023C020 = ((RouteGoalView *)t)->goal.x - t->pos[0];
        D_0023C01C = ((RouteGoalView *)t)->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        t->timer0 = D_0023C018 / 1000.0f;
        t->timer0 = t->timer0 / gFrameStep;
        break;
    case 5:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        if (--t->timer0 <= 0) {
            t->act[2]++;
            t->castsShadow = 1;
            Enemy_PlayVariedSoundAtFrame(t->layers[0].frame, t, 0x33, 1, 1.0f);
            if (t->act[3] < 2) {
                t->act[3] = 0x63;
                func_006D1FC0(t);
                Geom_PitchAndHeadingTo(ang, t->pos, D_0023C028->pos);
                t->rot[1] = ang[1];
            }
        }
        break;
    case 6:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->noHitTimer = 0xFF;
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        if (t->pos[1] < t->floorY) {
            if (--t->timer1 <= 0) {
                t->act[2] = 8;
            } else {
                t->act[2]++;
            }
            t->pos[1] = t->floorY;
            func_006D36F0(t, 0x12, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            flmatInit(&m);
            Effect_SpawnWithCounter(0x81, &m, t->pos, 0);
            v->landed = 1;
        }
        break;
    case 7:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 30.0f)) {
            t->act[2] = 2;
            t->act[3] = 0;
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
            func_006D36F0(t, 0x11, 0, 20.0f, 16.0f);
        }
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_006D3980(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (D_0070951C[0] != (u16)t->layers[0].motion && D_00709522[0] != (u16)t->layers[0].motion) {
            t->act[3]++;
            t->timer3 = random_number(1) & 0x7F;
            t->timer3 = t->timer3 + 0x3F;
            t->timer3 = t->timer3 & 0x7F;
        }
        break;
    case 1:
        if (--t->timer3 <= 0 && t->act[2] >= 4) {
            t->act[3]++;
            func_006D1FC0(t);
            Geom_PitchAndHeadingTo(ang2, t->pos, D_0023C028->pos);
            t->rot[1] = ang2[1];
        }
        break;
    }
}
#endif
