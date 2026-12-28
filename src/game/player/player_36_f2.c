/* FILE 2 ONLY | game > player > player_36_f2.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "enemy.h"
#include "savedtarget.h"
#include "actor_f2.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "message.h"
#include "ctrl.h"
#include "vu0.h"

extern EnemySet gEnemySets[];
extern u32 gEventFlags[];
extern void (*jtbl_0071C470[])(ActorD *a);
extern void (*jtbl_0071F6D0[])(ActorD *a);
#undef jtbl_0071F6F0
#define jtbl_0071F6F0 ((void (**)(ActorD *a))(((u8 *)jtbl_0071F6D0) + 0x20))
s32 Effect_Free();
s32 get_first_room_owner(u16 slot);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
u8 Eff_SampleChildTrack(RenderWork *p, RenderChild *part, s16 id, s16 a);
void activate_actor_animation_track_banks(ActorD *a);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 action);
void Actor_SetAction();
void func_005DA1D0(ActorD *a, s32 i);
void Scissortail_SetAction();
void func_0062E170(ActorD *a);
void Effect_ReleaseParts();
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorD *a, s32 motion);
extern f32 gEnemySpeedsColumn2[][3];
void attach_contact_descriptor_from_three_banks_to_owner_packet(ActorD *a, s32 x, s32 y);
RoomObjRec *func_0063E290(ActorD *a);
s32 func_0063E440(RoomObjRec *rec, f32 *out);
s32 func_0063E600(RoomObjRec *rec, f32 *out);
s32 func_0063E650(RoomObjRec *rec, f32 *pos, f32 *out);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(ActorD *a);

extern DrawObjFull gPlayers[];
f32 func_0063BCD0(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
/* A thing in the room's pool: 0xDB0 bytes, 4 more than Thing has for File 2. */
typedef struct {
    u8 pad[0xDB0];
} ThingSlot;
extern Npc gNpcPool[];
extern ThingSlot gEnemyPool[];
s32 serialize_actor_state_message_candidate(void *, s32);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);

extern s32 D_00720940[];
extern void (*f2_D_00720130[])(ActorF2 *a);
void func_0065A670(ActorF2 *a, s32 x);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
f32 read_category_resource_float_at_bba_index(ActorF2 *a);
u8 get_actor_weight(void *actor);
void Enemy_UpdatePlayerInterest(ActorF2 *a, f32 c, s32 n, f32 d, s32 m);
s32 Enemy_GoToNearestItem(ActorF2 *a);

extern NpcRecord D_003614F0[];
extern ActorFlagsF2 *gNpcList;
void Zone_CheckFloorSwitches(void *a);
void update_held_item(void *a);
void remap_actor_substate_after_surface_type_change_candidate(void *a);
void Char_UpdateHeadLook(void *a, u8 mode);
void Char_UpdateFace(void *a);

/* A job that sends one player's actor an interaction code: its step at 4, a countdown at 0xC, the proxy id at 0x60 and
   the player at 0x100. */
typedef struct {
    u8 pad00[4];
    s8 step; /* 0x04 */
    u8 pad05[7];
    s16 timer; /* 0x0C */
    u8 pad0E[0x60 - 0xE];
    u8 proxy; /* 0x60 */
    u8 pad61[0x100 - 0x61];
    u8 player; /* 0x100 */
} ProxyJob;
extern void *D_24B2EC;
extern void (*D_00750160[])(ActorF2 *a);
extern s16 D_0071A140[];
extern s16 D_0071A146[];
extern u8 gFrameStep;
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_006F21E0(ActorF2 *a, s32 motion);
void *memset(void *dst, s32 c, u32 n);
void func_00708430(ActorF2 *a);
void Thanatos_PickAttackSecondCopy(ActorF2 *a);
s32 func_00708350(ActorF2 *a);
s32 gate_related_actor_admission_by_room_owner_authority_candidate(ActorF2 *a, void *p, s32 c, s32 d, f32 range);
void Job_Clear(void *j);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void func_005B29C0(ActorF2 *a, s32 b);
void find_linked_interaction_proxy_kind_one_by_id_candidate(s32 id, s32 player);
void Actor_QueueReaction(ActorF2 *a, s32 code);

/* An effect job: the values it was started with are the words from 0x60; 0x68 and 0x100 are read by one handler
   each. */
typedef struct {
    u8 pad00[0x60];
    s32 w[6]; /* 0x60 */
} EffectJob;
s16 *func_005521C0(s32 a, f32 *m, Vec3 *pos, s32 id);
void func_00709C60(ActorF2 *a, s32 x, f32 blend);
void func_00709E40(ActorF2 *a, f32 blend);
void func_0070DE40(ActorF2 *a, u8 x, u8 y);
s32 func_0070FC40(ActorF2 *a, s32 x, s32 y);
void Enemy_PickRoutePoint(Vec3 *out, s32 node, s32 scen);
void EnemySet_MoveThroughLinkAndTell(ActorF2 *a, void *b, s32 c, s16 d);
extern ActorF2 *gEnemyList;
void apply_three_signed_angles_to_selected_model_node_matrix40(ActorF2 *t, u8 node, s16 *ang);
void func_00703860(ActorF2 *t);
void func_007038F0(ActorF2 *t);
void func_007039B0(ActorF2 *t);
void func_00703A00(ActorF2 *t);
extern void (*D_00750150[])(ActorF2 *);
s32 func_00704D90(ActorF2 *a, s32 x, f32 y);
void func_007086A0(ActorF2 *a);

void func_00654A80();
void func_00654B50();
void func_00654D70();
void func_00654FD0();
void func_00655070();
void func_00655440();
void func_006555E0();
void func_00655A30();
void func_00655D20();
void func_00655F50();
void func_00656080();
void func_006561C0();
void func_006562A0();
void func_00704F40();
void func_007056D0();
void func_00705BD0();

void (*f2_D_00720130[16])(ActorF2 *a) = {
    (void (*)(ActorF2 *a))func_00654A80, (void (*)(ActorF2 *a))func_00654B50, (void (*)(ActorF2 *a))func_00654D70,
    (void (*)(ActorF2 *a))func_00654FD0, (void (*)(ActorF2 *a))func_00655070, (void (*)(ActorF2 *a))func_00655440,
    (void (*)(ActorF2 *a))func_00655440, (void (*)(ActorF2 *a))func_006555E0, (void (*)(ActorF2 *a))func_00655A30,
    (void (*)(ActorF2 *a))func_00655D20, (void (*)(ActorF2 *a))func_00655F50, (void (*)(ActorF2 *a))func_00656080,
    (void (*)(ActorF2 *a))func_00656080, (void (*)(ActorF2 *a))func_006561C0, (void (*)(ActorF2 *a))func_006562A0,
    NULL,
};

Vec3 D_0074FD70[4] = {
    { 2445.0f, -600.0f, 7950.0f },
    { 2445.0f, -600.0f, 8050.0f },
    { 2445.0f, -600.0f, 8150.0f },
    { 2445.0f, -600.0f, 8250.0f },
};

u8 D_00750050[16][4] = {
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
};

void (*D_00750150[4])(ActorF2 *) = {
    (void (*)(ActorF2 *))func_00704F40, (void (*)(ActorF2 *))func_00704F40, (void (*)(ActorF2 *))func_00704F40, NULL,
};

void (*D_00750160[4])(ActorF2 *a) = {
    (void (*)(ActorF2 *a))func_007056D0, (void (*)(ActorF2 *a))func_00705BD0, (void (*)(ActorF2 *a))func_00705BD0,
    NULL,
};

u8 D_00750240[16][4] = {
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
    { 6, 0, 0, 0 },
};

void func_005D7F70();
void func_005D80E0();
void func_005D8370();
void func_005D8620();
void func_005D89C0();
void func_005D8BC0();
void hold_actor_hidden_until_scene_ready(ActorD *a);

void (*jtbl_0071C470[8])(ActorD *a) = {
    (void (*)(ActorD *a))hold_actor_hidden_until_scene_ready, (void (*)(ActorD *a))func_005D7F70,
    (void (*)(ActorD *a))func_005D80E0, (void (*)(ActorD *a))func_005D8370, (void (*)(ActorD *a))func_005D8620,
    (void (*)(ActorD *a))func_005D89C0, (void (*)(ActorD *a))func_005D8BC0, NULL,
};

/* Runs the handler for the actor's current step; on the first tick it first sets the actor's alpha (0xCE7) to full and
   its 0x115 flag.
   File 2 only. */
void dispatch_step_5D7DE0(ActorD *a) {
    a->noHitTimer = 0xFF;
    if (a->act[2] == 0) {
        a->unkCE7 = 0xFF;
        a->contactFlags |= 1;
    }
    jtbl_0071C470[a->act[1]](a);
}

/* Holds the actor hidden: step 0 hides it, step 1 ends the action when the scene flags ask for it, otherwise, once we
   own its room and the flag of its enemy set is raised, it places the actor and starts action 5 step 1.
   File 2 only. */
void hold_actor_hidden_until_scene_ready(ActorD *a) {
    u32 flags;

    a->moveFlags |= 5;
    a->unkCB0 |= 0x301;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        break;
    case 1:
        flags = gEventFlags[1];
        if ((flags & 0x100000) != 0 || (flags & 0x10000000) != 0) {
            a->act[2] = 0xFF;
            break;
        }
        if ((flags & 0x400000) != 0 && (flags & 0x800000) == 0) {
            break;
        }
        if (gGamePlayerNo[0] == get_first_room_owner(a->room)) {
            if (gEnemySets[a->unkBB0].released != 0) {
                func_005DA1D0(a, 2);
                a->unkC48 = 2;
                gEnemySets[a->unkBB0].hiddenStep = 2;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
                Actor_SetAction(a, 5, 1);
            }
        }
        break;
    }
}

/* Render work that follows an actor's pose: it starts with a 60 tick pause, then shows only while the source actor is
   in action 1 step 0xB6 or 0x40 with motion 0x125, copies the target's offset, samples each child's transform and winds
   down by 2 a tick.
   File 2 only. */
void update_pose_following_effect(RenderWork *rw) {
    ActorD *target;
    ActorD *src;
    RenderChild **list;
    s32 i;

    if (rw->state == 0) {
        rw->state++;
        rw->visible = 0;
        rw->unkC = 0x3C;
        rw->unk1F8 = (s32)rw->unk1F4->data;
        rw->unkBC = 0.5f;
        rw->unkB8 = 0.5f;
        rw->unkB4 = 0.5f;
    }
    if (rw->unkC > 0) {
        rw->unkC--;
        return;
    }
    src = rw->unk28;
    target = rw->unk24;
    if (src->act[0] != 1 || (src->act[1] != 0xB6 && src->act[1] != 0x40) || src->unk212 != 0x125) {
        rw->visible = 0;
        rw->unkE = -1;
    } else {
        rw->visible = 1;
        *(Vec3 *)rw->ofs = *(Vec3 *)target->unk200;
    }
    list = rw->list;
    if (rw->unkE < 0) {
        Effect_ReleaseParts(rw);
        Effect_Free(rw);
        return;
    }
    for (i = 0; i < rw->count; i++) {
        s32 id = *((s16 *)list + i);

        rw->unkF4[i] = Eff_SampleChildTrack(rw, list[i + 8], id, 4);
    }
    rw->unkE -= 2;
    rw->unk10 += 2;
}

/* While the actor has a target, plays motion 0x12 with a contact descriptor, waits for the animation (timed from a
   table) and then responds to the target.
   File 2 only. */
void play_target_motion_then_respond(ActorD *a) {
    if (a->target != NULL) {
        switch (a->act[2]) {
        case 0:
            a->act[2]++;
            a->contactFlags &= 0xFE;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x12);
            attach_contact_descriptor_from_three_banks_to_owner_packet(a, 0x17, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(a, gEnemySpeedsColumn2[a->unkBB8.byte[1]][0]) > 0) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(a);
            }
            break;
        }
    }
}

/* Runs the handler for the actor's current step after flagging its enemy set (0x10), marking it when it has no health
   left and, on the first tick, showing it with full colour.
   File 2 only. */
void dispatch_step_62C6B0(ActorD *a) {
    if (a->hp <= 0) {
        a->noHitTimer = 0xFF;
    }
    gEnemySets[a->unkBB0].dead |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
    }
    jtbl_0071F6D0[a->act[1]](a);
}

/* Starts a category motion chosen by the action's variant, waits for the animation to end, then switches to the
   follow-up action.
   File 2 only. */
void play_category_motion_then_follow_up(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, a->act[3] + 0x1C);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_0062E170(a);
        }
        break;
    }
}

/* Plays reaction motion 0x21 and, when the animation ends, switches to action 4 step 0.
   File 2 only. */
void play_reaction_then_enter_action_4(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x21);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            Scissortail_SetAction(a, 4, 0);
        }
        break;
    }
}

/* Runs the handler for the actor's current step after marking it when it has no health left and, on the first tick,
   showing it with full colour.
   File 2 only. */
void dispatch_step_62CF20(ActorD *a) {
    if (a->hp <= 0) {
        a->noHitTimer = 0xFF;
    }
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkBB8.byte[3] = 0;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
    }
    jtbl_0071F6F0[a->act[1]](a);
}

/* Reaction action: step 0 starts the motion (turning the actor a little when it was playing motion 0x23 or 0x24; an
   actor with no health left goes to step 2), step 1 counts down and starts action 4 step 1 or 2 by its health, step 2
   waits for the animation to end.
   File 2 only. */
void run_reaction_motion_steps(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->motion == 0x23 || a->motion == 0x24) {
            a->rot[1] += 0xE39;
        }
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x25);
        activate_actor_animation_track_banks(a);
        if (a->hp <= 0) {
            a->act[2] = 2;
        }
        break;
    case 1:
        if (--a->timer1 < 0) {
            if (a->hp > 0) {
                Scissortail_SetAction(a, 4, 1);
            } else {
                Scissortail_SetAction(a, 4, 2);
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            Scissortail_SetAction(a, 4, 2);
        }
        break;
    }
}

/* Sends the actor to its dying state or to a recovery state by its flags, drops what it holds and tells the
   others.
   File 2 only. */
void Char_PickEndAction(DrawObjFull *o, s32 step) {
    if ((o->status & 0x200000) || (o->hitFlags & 8)) {
        o->hp = 0;
        o->status |= 0x210000;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        Char_DropHeldItems(o, 0);
    } else {
        o->hp = 0;
        o->status &= ~0x68;
        o->status |= 0x8;
        o->act[0] = 1;
        o->act[1] = 0x60;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
    }
}

/* Returns the current player's virus percentage.
   File 2 only. */
f32 Player_GetVirusPercent(void) {
    return func_0063BCD0(&gPlayers[gGame.playerNo]);
}

/* Tells whether the actor is hidden, flagged out, or in one of the action 1 states that must not be broken off.
   File 2 only. */
s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(DrawObjFull *o) {
    if (o->visible == 0) {
        return 1;
    }
    if (o->status & 0x1C8) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 0;
    }
    switch (o->motionKind) {
    case 8:
    case 0xA:
    case 0xB:
    case 0xD:
    case 0x1A:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x27:
    case 0x2B:
    case 0x30:
    case 0x31:
    case 7:
    case 0x44:
    case 0x46:
        return 1;
    }
    return 0;
}

/* Carries the actor along with the room object it stands on (one whose word at 0x2C is set), unless its flags forbid
   it; returns whether it moved.
   File 2 only. */
s32 nudge_actor_by_surface_offset(ActorD *a) {
    RoomObjRec *rec;
    f32 delta[3];

    if ((a->unkBB8.word & 0x1000000) != 0) {
        return 0;
    }
    if ((a->moveFlags & 1) != 0) {
        return 0;
    }
    rec = func_0063E290(a);
    if (rec == NULL) {
        return 0;
    }
    if (rec->used == 0) {
        return 0;
    }
    if (rec->unk2C == 0) {
        return 0;
    }
    delta[0] = 0.0f;
    delta[1] = 0.0f;
    delta[2] = 0.0f;
    if (func_0063E440(rec, delta) == 0) {
        if (func_0063E600(rec, delta) == 0) {
            a->pos[0] += delta[0];
            a->pos[1] += delta[1];
            a->pos[2] += delta[2];
            return 1;
        }
    }
    if (func_0063E650(rec, a->pos, delta) == 0) {
        a->pos[0] += delta[0];
        a->pos[1] += delta[1];
        a->pos[2] += delta[2];
        return 1;
    }
    return 0;
}

/* State dispatcher of an enemy's free actions: runs Enemy_UpdatePlayerInterest, which counts how often it came close
   to a player,
   looks for a target in steps 3 to 6, 0xB and 0xC, and on the first step shows the enemy at its type's size and sets
   its collision mask and its value from D_00720940. Every frame it runs the handler for its step from f2_D_00720130,
   and below step 7 it may go after an item pickup.
   File 2 only. */
void func_00654900(ActorF2 *a) {
    f32 size;

    Enemy_UpdatePlayerInterest(a, a->unkBE4, a->unkCA8, a->unkBE8, 0x11);
    if ((a->act[1] >= 3 && a->act[1] <= 6) || a->act[1] == 0xB || a->act[1] == 0xC) {
        Thing_PickTarget(a, 0xFA);
    }
    if (a->act[2] == 0) {
        a->visible = 1;
        a->castsShadow = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2 && a->act[1] < 0xA) {
            if (((ActorAltF2 *)a)->unkBBB >= a->unkBC4 + 1) {
                func_0065A670(a, 1);
            } else {
                func_0065A670(a, 0);
            }
            size = read_category_resource_float_at_bba_index(a);
            a->unkB4 = a->unkB8 = a->unkBC = size;
        }
        if (is_session_offline() == 1 && a->unk5 != 2) {
            a->weight = get_actor_weight(a);
        }
        if (a->unk5 == 0) {
            a->shadowDef = D_00720940[a->unk5];
        }
    }
    f2_D_00720130[a->act[1]](a);
    if (a->act[1] < 7) {
        Enemy_GoToNearestItem(a);
    }
}

/* Runs the per-frame update of every active actor in the list that is in the local player's room.
   File 2 only. */
void func_00651660(void) {
    ActorFlagsF2 *n = gNpcList;

    while (n != NULL) {
        /* @bug: the list does not advance here, so an inactive actor in it would hang the game. */
        if (n->active == 0) {
            continue;
        }
        if (n->unk1E2 != gPlayers[gGamePlayerNo[0]].room) {
            n = n->next;
            continue;
        }
        Zone_CheckFloorSwitches(n);
        n->unkBBC &= ~0x80;
        if (n->unkBB8 & 0x80000000) {
            update_held_item(n);
        }
        remap_actor_substate_after_surface_type_change_candidate(n);
        Char_UpdateHeadLook(n, 6);
        n->unkFBB = 0;
        Char_UpdateFace(n);
        n = n->next;
    }
}

/* Marks the first free record of an NPC model as not placed (File 2 skips records with the byte at 3 set).
   File 2 only. */
s32 Npc_UnplaceModel(u32 model) {
    u8 i;

    for (i = 0; i < 64; i++) {
        if (model == D_003614F0[i].unk4) {
            if (D_003614F0[i].unk3 == 0) {
                D_003614F0[i].unk7 &= 0xFE;
                break;
            }
        }
    }
    return 0;
}

/* Once, hands the player's actor the interaction proxy named by the job (its own position and heading become the place
   to stand), then waits 150 frames and ends the job.
   File 2 only. */
void func_006E7BD0(ProxyJob *job) {
    ActorF2 *a;

    if (job->step == 0) {
        a = (ActorF2 *)&gPlayers[job->player];
        find_linked_interaction_proxy_kind_one_by_id_candidate(job->proxy, job->player);
        a->standHeading = a->rot[1];
        *(Vec3 *)a->standPos = *(Vec3 *)a->pos;
        a->walkOn = 100.0f;
        a->unkAEA = 0;
        Actor_QueueReaction(a, 0x1D);
        job->step = 1;
        job->timer = 0x96;
    }
    if (--job->timer < 0) {
        Job_Clear(job);
    }
}

/* Puts the actor into its start pose: builds its matrix from its rotation, clears its counters and flags and starts
   action 4 (hidden) when event flag 0x55 is up, otherwise action 1.
   File 2 only. */
void func_006F2010(ActorF2 *a) {
    func_00340310(a->rot[0], a->rot[1], a->rot[2], a->mtx);
    a->visible = 1;
    a->unkC9C = 0;
    a->motion = -1;
    a->shadowDef = 0;
    a->hitShape = 0;
    memset(&a->unkBFC, 0, 4);
    memset(&a->timer0, 0, 8);
    func_006F21E0(a, 0);
    if (gEventFlags[2] & 0x200000) {
        a->act[0] = 4;
        a->act[1] = 0;
        a->act[2] = 0;
        a->act[3] = 0;
        a->visible = 0;
        return;
    }
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Moves to the next action step, sets a blend length from the frame rate and spreads its velocity and the return to
   level pitch over that time.
   File 2 only. */
void func_006F5200(ActorF2 *a) {
    a->act[2]++;
    a->contactFlags |= 1;
    a->timer1 = 0xA / gFrameStep;
    Vec3_Scale(((ActorAltF2 *)a)->accel, &a->unkD18, 1.0f / (f32)(a->timer1 + 1));
    a->unk98 = (f32)-a->rot[0] / (f32)a->timer1;
}

/* Keeps the actor at or above its floor limit, finds the floor 500 units above its position down to it, and starts
   func_005B29C0 when it dropped through that floor this frame.
   File 2 only. */
void func_006F5440(ActorF2 *a) {
    u8 kind;
    Vec3 probe;

    if (a->floorKind != 0xFF) {
        if (!(a->floorY < a->pos[1])) {
            a->pos[1] = a->floorY;
        }
    }
    probe = *(Vec3 *)a->pos;
    probe.y += 500.0f;
    a->unkD40 = Coll_GetFloorHeight(&probe.x, &kind, 0x81);
    if (kind == 0x81) {
        if (!(a->prevPos[1] <= a->unkD40) && a->pos[1] <= a->unkD40) {
            func_005B29C0(a, 0);
        }
    }
}

/* Saves the actor's action and substate, enters a new action and substate and sets its control value (0x20 in
   action 10, 1 otherwise).
   File 2 only. */
void Enemy_EnterActionStep(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006F70D0(t);
    if ((u8)act == 10) {
        t->tellOthers = 0x20;
    } else {
        t->tellOthers = 1;
    }
}

/* Starts effect 12 at four positions, giving each the job's first two values, then ends the job.
   File 2 only. */
void func_006FD260(EffectJob *job) {
    f32 m[16];
    s32 i;
    s16 *e;

    flmatInit(m);
    for (i = 0; i < 4; i++) {
        e = func_005521C0(0, m, &D_0074FD70[i], 12);
        if (e != NULL) {
            e[6] = job->w[0];
            e[7] = job->w[1];
        }
    }
    Job_Clear(job);
}

/* Returns 1 while motion 0x82 is between frame 0 and 28 or motion 0xD3 is between frame 150 and 168, otherwise 0.
   File 2 only. */
s32 func_006FF560(ActorF2 *a) {
    f32 frame;

    switch (a->unk1F2) {
    case 0x82:
        frame = a->motionTracks;
        if (!(frame < 0.0f) && frame <= 28.0f) {
            return 1;
        }
        break;
    case 0xD3:
        frame = a->motionTracks;
        if (!(frame < 150.0f) && frame <= 168.0f) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Samples a node's first route point, which it does not use, and updates the actor's record with a random descriptor
   index 0 to 7.
   File 2 only. */
void func_00701590(ActorF2 *a, s32 node, s32 slot) {
    Vec3 pos;

    Enemy_PickRoutePoint(&pos, (s8)node, (s8)a->room);
    EnemySet_MoveThroughLinkAndTell(a, (void *)slot, 0x23,
                                                                              (s16)(random_number(1) & 7));
}

/* Tells whether the actor's motion at 0x1F2 is 0x6E, 0x6F or 0x70 and differs from the one at 0x212.
   File 2 only. */
s32 func_00702570(ActorF2 *a) {
    u16 second = a->unk1F2;

    if (second == a->unk212) {
        return 0;
    }
    if ((u32)(second - 0x6E) <= 1U || second == 0x70) {
        return 1;
    }
    return 0;
}

/* Applies the actor's two stored angle triples (at 0xD2C and 0xD3E) to model nodes (the first to the node at 0xD3D and
   to node 4, the second to the node at 0xD4F), or switches both off when the byte at 0xD51 is 0.
   File 2 only. */
void func_00702B90(ActorF2 *a) {
    if (a->unkD51 == 0) {
        a->unkD2C = 0;
        a->unkD3E = 0;
        return;
    }
    if (a->unkD2C != 0) {
        apply_three_signed_angles_to_selected_model_node_matrix40(a, a->unkD3D, &a->unkD2C);
        apply_three_signed_angles_to_selected_model_node_matrix40(a, 4, &a->unkD2C);
    }
    if (a->unkD3E != 0) {
        apply_three_signed_angles_to_selected_model_node_matrix40(a, a->unkD4F, &a->unkD3E);
    }
}

/* Runs the handler for the NPC's current phase (four phases).
   File 2 only. */
void func_007037C0(ActorF2 *t) {
    switch (t->unk1168) {
    case 0:
        func_00703860(t);
        break;
    case 1:
        func_007038F0(t);
        break;
    case 2:
        func_007039B0(t);
        break;
    case 3:
        func_00703A00(t);
        break;
    }
}

/* Runs the handler of the actor's current step; while the byte at 0xD6B is 0 and it finds a target it goes to
   Thanatos_PickAttackSecondCopy or func_007086A0 instead.
   File 2 only. */
void func_00704EA0(ActorF2 *a) {
    if (a->unkD6B == 0 && Thing_PickTarget(a, 0xFA) != 0) {
        if (func_00704D90(a, 0x8000, 150.0f) != 0) {
            Thanatos_PickAttackSecondCopy(a);
            return;
        }
        func_007086A0(a);
        return;
    }
    D_00750150[a->act[1]](a);
}

/* Follows the actor's target: with no target runs func_00708430; when the target gate admits it hands over to
   Thanatos_PickAttackSecondCopy; otherwise runs the handler for the current step.
   File 2 only. */
void func_00705610(ActorF2 *a) {
    void *target = a->target;

    D_24B2EC = target;
    if (target == NULL) {
        func_00708430(a);
        return;
    }
    if (func_00708350(a) != 0 && a->unk1F2 != D_0071A140[0] && a->unk1F2 != D_0071A146[0]
        && gate_related_actor_admission_by_room_owner_authority_candidate(a, D_24B2EC, 0x4718, 0xE, 100.0f) != 0) {
        Thanatos_PickAttackSecondCopy(a);
        return;
    }
    D_00750160[a->act[1]](a);
}

/* Same test as func_00702570, for another kind's table.
   File 2 only. */
s32 func_00708A10(ActorF2 *a) {
    u16 second = a->unk1F2;

    if (second == a->unk212) {
        return 0;
    }
    if ((u32)(second - 0x6E) <= 1U || second == 0x70) {
        return 1;
    }
    return 0;
}

/* Counts the frames in which func_00708350 holds and after 30 of them sets byte 0xC54 to 0x47 and starts again.
   File 2 only. */
void func_00708F90(ActorF2 *a) {
    if (func_00708350(a) != 0) {
        a->unkD66++;
        if (a->unkD66 >= 0x1E) {
            a->unkC54 = 0x47;
            a->unkD66 = 0;
        }
    }
}

/* Same as func_00702B90, for another kind.
   File 2 only. */
void func_00709220(ActorF2 *a) {
    if (a->unkD51 == 0) {
        a->unkD2C = 0;
        a->unkD3E = 0;
        return;
    }
    if (a->unkD2C != 0) {
        apply_three_signed_angles_to_selected_model_node_matrix40(a, a->unkD3D, &a->unkD2C);
        apply_three_signed_angles_to_selected_model_node_matrix40(a, 4, &a->unkD2C);
    }
    if (a->unkD3E != 0) {
        apply_three_signed_angles_to_selected_model_node_matrix40(a, a->unkD4F, &a->unkD3E);
    }
}

/* Step 0 sets the x and z scales to 1.0 and calls func_00709C60, step 1 runs func_00709E40, any other step hides the
   actor.
   File 2 only. */
void func_00709800(ActorF2 *a) {
    switch (a->act[1]) {
    case 0:
        a->act[1]++;
        a->unkBC = 1.0f;
        a->unkB4 = 1.0f;
        func_00709C60(a, 0, 0.0f);
        break;
    case 1:
        func_00709E40(a, 1.0f);
        break;
    default:
        a->visible = 0;
        break;
    }
}

/* Looks up the first live actors of kind 0xF and 0x2A in the actor list and links them at 0xD38 and 0xD3C when not
   linked yet.
   File 2 only. */
void func_0070EBA0(ActorLinksF2 *a) {
    ActorF2 *p;

    if (a->unkD38 == NULL) {
        for (p = gEnemyList; p != NULL; p = p->next) {
            if (p->active != 0 && p->kind == 0xF) {
                a->unkD38 = p;
                break;
            }
        }
    }
    if (a->unkD3C == NULL) {
        for (p = gEnemyList; p != NULL; p = p->next) {
            if (p->active != 0 && p->kind == 0x2A) {
                a->unkD3C = p;
                return;
            }
        }
    }
}

/* Switches the actor to action 4 (step 2 when it has no health left, step 0 when func_0070FC40 allows); returns 1 when
   it switched.
   File 2 only. */
s32 func_0070F9B0(ActorF2 *a) {
    if (a->hp <= 0) {
        func_0070DE40(a, 4, 2);
        return 1;
    }
    if (func_0070FC40(a, 0, 0) != 0) {
        func_0070DE40(a, 4, 0);
        return 1;
    }
    return 0;
}

extern u8 D_00750050[][4];
extern u8 D_00750053[];
extern s16 D_24A598[4];
extern u8 D_24B2C8;
extern s16 D_24B2D0;
void func_00702220(ActorF2 *a);
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
extern u8 D_00750240[][4];
extern u8 D_00750243[];
extern s16 D_24A5D0[4];
extern u8 D_24B2F0;
extern s16 D_24B2F8;
extern u32 D_0023BE14;
u16 Enemy_GetBearingToPlayer(Thing *t, s8 idx);

/* Thanatos_PickSpottedAction's copy without the room check and with its own random pick (D_24B2C8) and counter
   (D_24B2D0): picks one of sixteen actions at random from D_00750050, with its wait from D_24A598.
   File 2 only. */
void func_00702220(ActorF2 *a) {
    s32 i;

    D_24B2C8 = random_number(1) & 0xF;
    for (D_24B2D0 = 0; (i = D_24B2D0) < 3; D_24B2D0++) {
        a->act[i] = D_00750050[D_24B2C8][i];
    }
    a->act[2] = 0xFF;
    a->act[3] = 0;
    a->unkD6B = D_00750053[D_24B2C8 * 4];
    a->timer1 = D_24A598[random_number(1) & 3];
    a->timer1 = a->timer1 / gFrameStep;
}

/* 1 when the target in D_24B2EC should be dropped: a player or NPC who is out of the game, has bit 0x400 or 8 of
   0xBB8 set or is in motion kind 0xA; any other target when the actor's flag 0xC4A is clear.
   Caterpillar_ShouldDropTarget for this target.
   File 2 only. */
s32 func_00705AA0(ActorF2 *a) {
    ActorF2 *t;

    t = D_24B2EC;
    switch (t->type) {
    case 0:
    case 1:
        if (Char_IsOutOfGame(t, 0) == 0) {
            t = D_24B2EC;
            if (!(t->unkBB8 & 0x400)) {
                if (t->motionKind != 0xA && !(t->unkBB8 & 8)) {
                    break;
                }
            }
        }
        return 1;
    default:
        if (a->unkC4A == 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Thanatos_PickSpottedAction's copy without the room check and with its own random pick (D_24B2F0) and counter
   (D_24B2F8): picks one of sixteen actions at random from D_00750240, with its wait from D_24A5D0.
   File 2 only. */
void func_007086A0(ActorF2 *a) {
    s32 i;

    D_24B2F0 = random_number(1) & 0xF;
    for (D_24B2F8 = 0; (i = D_24B2F8) < 3; D_24B2F8++) {
        a->act[i] = D_00750240[D_24B2F0][i];
    }
    a->act[2] = 0xFF;
    a->act[3] = 0;
    a->unkD6B = D_00750243[D_24B2F0 * 4];
    a->timer1 = D_24A5D0[random_number(1) & 3];
    a->timer1 = a->timer1 / gFrameStep;
}

/* Whether, in motion 0 or 1, neither linked actor (kinds 0xF and 0x2A) is in motion 1 or 2 (a missing one counts as
   not).
   File 2 only. */
s32 func_0070F8F0(ActorLinksF2 *a) {
    s8 n;
    ActorF2 *p;

    if (a->motion == 0 || a->motion == 1) {
        n = 0;
        if ((p = a->unkD38) == NULL) {
            n++;
        } else if (p->motion != 1 && p->motion != 2) {
            n++;
        }
        if ((p = a->unkD3C) == NULL) {
            n++;
        } else if (p->motion != 1 && p->motion != 2) {
            n++;
        }
        if (n == 2) {
            return 1;
        }
    }
    return 0;
}

/* Wakes the first live actor of kind 0x3E whose unk4 is id: one frame less on its timer than this one, its angles
   cleared and, when byte 0xC56 names a player in the game, its heading turned to that player; then action 3.
   File 2 only. */
void func_0070FDC0(ActorF2 *a, u8 id) {
    ActorF2 *p;
    ActorF2 *found = NULL;

    for (p = gEnemyList; p != NULL; p = p->next) {
        if (p->active != 0 && p->kind == 0x3E && p->unk4 == id) {
            found = p;
            break;
        }
    }
    if (found != NULL) {
        found->timer1 = a->timer1 - 1;
        found->rot[2] = 0;
        found->rot[1] = 0;
        found->rot[0] = 0;
        if (a->unkC56 < D_0023BE14) {
            found->rot[1] = Enemy_GetBearingToPlayer((Thing *)a, a->unkC56);
        }
        found->act[0] = 3;
        found->act[3] = 0;
        found->act[2] = 0;
        found->act[1] = 0;
    }
}

#undef jtbl_0071F6D0
extern u8 play_reaction_motion20_until_completion_then_select_health_dependent_recovery[];
extern u8 Scissortail_LaunchOffWall[];
extern u8 Scissortail_KnockbackAndFall[];
extern u8 Scissortail_StepBackAndFall[];
void (*jtbl_0071F6D0[6])() = { (void (*)())play_category_motion_then_follow_up, (void (*)())play_reaction_motion20_until_completion_then_select_health_dependent_recovery, (void (*)())play_reaction_then_enter_action_4, (void (*)())Scissortail_LaunchOffWall, (void (*)())Scissortail_KnockbackAndFall, (void (*)())Scissortail_StepBackAndFall };
