/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_30_f2.c */
/* File 2 code that has no folder of its own yet. It holds the enter-step functions of the reaction and enemy tables
 * (Reaction23_EnterStepDA, GammaHunter_EnterStep7, Crow_EnterStepD, TentacleTip_EnterStep7, Dog_EnterStep8 and the
 * others named for their table slot), the scenario special steps (Scenario_RunSpecialStep), the room's collision
 * proxies (CollisionProxy_...), effect starters, and the crow's attack steps
 * (Crow_AttackStep0, Crow_AttackSetUp, Crow_AttackStep1). */

#include "common.h"
#include "scenarios.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "gamedecl.h"
#include "job.h"
#include "actor_f2.h"
#include "actorm.h"
#include "item.h"
#include "options.h"
#include "talkcond.h"
#include "motionm.h"
#include "ver.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "actord.h"
#include "ctrl.h"
#include "script.h"
#include "vu0.h"

void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

Obj250L *Effect_Spawn();
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void Actor_QueueReaction(void *o, u8 code);

typedef struct {
    s32 unk0;
    Thing *unk4;
    s32 unk8[0x20];
} Unk3896D0;

#undef D_3896D0
#define D_3896D0 (*(Unk3896D0 *)(((u8 *)gJobs) + 0x8E0))
extern u8 D_0071A05A[];     /* unk2A of the enemy sets (0x60 bytes each) */

/* The members of a callback task that func_00595390 fills in. */
typedef struct {
    u8 pad0[4];
    u8 unk4;            /* 0x04 */
    u8 pad5[0x10 - 5];
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12 */
    u8 pad14[0x70 - 0x14];
    f32 unk70;          /* 0x70 */
} TaskArgs;

void func_005AAB90(void *task);

void update_pose_following_effect();
extern u8 D_0071F5CB[];

extern s32 D_007518EC[][4];

extern DrawObjFull gPlayers[];
extern u8 gCharacterModelSlots[];

extern f32 D_00239CCC;
void Effect_UpdateThenFadeOut(void *fx);

extern u8 D_0071F59F[];
void Effect_UpdateSimple(Obj250L *e);

void func_0068C650(f32 *pos, f32 *ref, f32 *out);

/* A character touching a trigger zone, as the zone's callbacks read it. */
typedef struct {
    u8 pad0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 pad38[0x3C - 0x38];
    s8 unk3C;           /* 0x3C */
    u8 pad3D[0x40 - 0x3D];
    s32 unk40;          /* 0x40 */
    u8 unk44;           /* 0x44 */
} ZoneTouch;
extern void (*D_00718824[])(void *job);
s32 is_locally_controlled_actor(DrawObjFull *o);
void clear_pose_work_active_and_render_flags_then_return_pool_record(ActorF2 *e);
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(
    s32 slot, s32 kind, void (*fn)(void *job), u8 player);
/* match: the original calls the starter with a full integer for `life`; a halfword prototype adds a sign extension. */
Obj250L *func_005B2910(s32 id, Mat44 *m, f32 *ofs, s32 life);
void Char_SaveStart(ActorF2 *a);
void serialize_actor_state_message_candidate(ActorF2 *a, s32 kind);
void route_matching_actor_event_record(void *a);
void Char_EndSlot7Job(Thing *a);
#ifdef NON_MATCHING
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
#endif

extern u8 D_00470090[];
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
#ifdef NON_MATCHING

extern u8 D_00470090[];
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);

/* The record of a room object being pushed against (File 2 layout), named by offset. */
/* A collision proxy record (File 2 layout), named by offset. */
typedef struct ProxyRec {
    u8 pad00[0x24];
    s32 unk24; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    s8 type; /* 0x30 */
    s8 value; /* 0x31 */
    u8 unk32; /* 0x32 */
    u8 pad33[0x3C - 0x33];
    s8 unk3C; /* 0x3C */
    s8 unk3D; /* 0x3D */
    u8 pad3E;
    s8 index; /* 0x3F: place in the list, from 1 */
    s32 unk40; /* 0x40 */
    s32 unk44; /* 0x44 */
    u8 pad48[0x4C - 0x48];
    s32 unk4C; /* 0x4C */
    u8 pad50[0x54 - 0x50];
    s32 unk54; /* 0x54 */
    s32 unk58; /* 0x58 */
    s32 unk5C; /* 0x5C */
    s32 unk60; /* 0x60 */
    u8 pad64[0x68 - 0x64];
    s32 unk68; /* 0x68 */
    s32 unk6C; /* 0x6C */
    u8 pad70[0x74 - 0x70];
    s32 unk74; /* 0x74 */
    s32 unk78; /* 0x78 */
    u8 pad7C[0x86 - 0x7C];
    s16 unk86; /* 0x86 */
} ProxyRec;

extern u8 D_006D6D60[];
Aot *Zone_Alloc(s32 at);
ProxyRec *create_type84_proxy(ProxyRec *p);
ProxyRec *create_inactive_type85_proxy(ProxyRec *p);
void reset_collision_proxy_type_five_contact_status_fields_candidate(ProxyRec *p);
void reproject_only_proxy_corners_one(ProxyRec *p);

/* The effect source of a class-zero owner (File 2 layout), named by offset. */
typedef struct EffectSource {
    u8 pad00[0xD];
    u8 unkD; /* 0x0D */
    u8 pad0E[0x1B - 0xE];
    u8 unk1B; /* 0x1B: which basis to build */
    f32 pos[3]; /* 0x1C */
    u8 pad28[0x2C - 0x28];
    struct EffectOwner *owner; /* 0x2C */
} EffectSource;

typedef struct EffectOwner {
    u8 pad00[2];
    u8 type; /* 0x02 */
} EffectOwner;

void spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(EffectOwner *o, f32 *m, f32 *pos, s32 a);
void Effect_SpawnTableHitWithSound(EffectOwner *o, s32 a, f32 *pos, s32 b);

void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
#endif

void Crow_AttackSetUp(Thing *t);
void func_005B7A30(Thing *t);
void func_005B7B10(Thing *t);
void func_005B7C80(Thing *t);
void Crow_AttackSpinFall(Thing *t);
void Crow_AttackTurnAway(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void Crow_SetMotion(Thing *t, s32 motion, f32 start);
extern u8 gFrameStep;

void Crow_ChooseNextMoveStep(Thing *t);
void Crow_StartStepTimersF2(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
u8 TentacleTip_PickNearestPlayer(Thing *t);

void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
void Crow_ChooseNextMoveStep(Thing *t);
extern f32 D_00239E34;
s32 animation_event_crosses_frame_candidate_00543460(ActorD *a, u8 layer, f32 frame, f32 speed);
void func_005B0640(ActorD *a, s32 x, f32 v);

extern void (*jtbl_249DA8[2])(Thing *t);
extern void (*jtbl_249DC0[2])(Thing *t);
extern s32 D_0023A7F4[];
extern u8 gFrameStep;
extern void (*D_0073E780[])(ActorF2 *);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorF2 *t, s32 a);
extern void (*jtbl_24A19C)(Thing *t);
extern void (*jtbl_24A1A0)(Thing *t);
extern u8 gFrameStep;
s32 Enemy_IsRoomOwnedHere(void);
u8 func_006B3580(ActorF2 *a);
extern void (*jtbl_24A3E4[2])(Thing *);
extern void (*jtbl_24A3E8[2])(Thing *t);
extern void (*jtbl_0074E9E0[])(Thing *t);

extern u32 gEventFlags[];
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
void func_006F1D20(ActorF2 *a);
s16 Enemy_RandomWaitFrames();
extern u8 D_0074FEEC[];

void func_005B1210(void *a, s32 b, s32 c, f32 d);
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);

void Enemy_PlayLoopingMotion();
void Enemy_RunStepA(Enemy *t);
void Enemy_RunStepB(Enemy *t);
void Enemy_StartHiddenWithOneHealth(ActorF2 *a);
void func_006F2010();
void func_006F20D0();
void func_006F21D0();

s8 D_006D8030[5][3] = {
    { 0, 5, 3 },
    { 0, 2, 3 },
    { 0, 6, 4 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

void (*D_0073E780[4])(ActorF2 *) = {
    (void (*)(ActorF2 *))Enemy_StartHiddenWithOneHealth, (void (*)(ActorF2 *))Enemy_RunStepA,
    (void (*)(ActorF2 *))Enemy_RunStepB, NULL,
};

f32 D_0074E948[3] = {
    8204.0f, 0.0f, 4074.0f,
};

void (*jtbl_0074E9E0[5])(Enemy *t) = {
    (void (*)(Enemy *t))func_006F2010, (void (*)(Enemy *t))func_006F20D0, (void (*)(Enemy *t))Enemy_PlayLoopingMotion,
    (void (*)(Enemy *t))Enemy_PlayLoopingMotion, (void (*)(Enemy *t))func_006F21D0,
};

u8 D_0074FEE0[48] = {
    0, 0x58, 0xA8, 0x45, 0, 0, 0x16, 0x43, 0, 0x98, 0xDD, 0x45, 0, 0, 0, 0, 0, 0x50, 0xA1, 0x45, 0, 0, 0x16, 0x43, 0,
    0x98, 0xDD, 0x45, 0, 0, 0, 0, 0, 0x18, 0x9A, 0x45, 0, 0, 0x16, 0x43, 0, 0x98, 0xDD, 0x45, 0, 0, 0, 0,
};

f32 D_007518E0[8][4] = {
    { 7545.0f, 1500.0f, 3800.0f, 6.8877e-41f },
    { 7360.0f, 1600.0f, 3800.0f, 2.2959e-41f },
    { 7670.0f, 400.0f, 3500.0f, 2.2959e-41f },
    { 7840.0f, 500.0f, 3500.0f, 6.8877e-41f },
    { 1000.0f, 200.0f, 1535.0f, 4.5918e-41f },
    { 1000.0f, 300.0f, 1350.0f, 0.0f },
    { 10035.0f, 1700.0f, 13540.0f, 2.2959e-41f },
    { 10220.0f, 1800.0f, 13525.0f, 6.8877e-41f },
};

u8 D_00751960[8][2] = {
    { 0x13, 0 },
    { 0x14, 0 },
    { 0x13, 0 },
    { 0x14, 0 },
    { 0x13, 0 },
    { 0x14, 0 },
    { 0x13, 0 },
    { 0x14, 0 },
};

f32 D_00751970[4][4] = {
    { 7360.0f, 1600.0f, 3800.0f, 2.2959e-41f },
    { 7834.0f, 500.0f, 3496.0f, 6.8877e-41f },
    { 1000.0f, 300.0f, 1330.0f, 2.2959e-41f },
    { 10237.465f, 1800.0f, 13540.0f, 6.8877e-41f },
};

Vec3 D_0074E958 = { 0.0f, 0.0f, 30.0f };

u32 D_0074E9A0[16] = {
    0x00000002U, 0x00000000U, 0x00640064U, 0x00000002U, 0x00000000U, 0x006E006EU, 0x00000002U, 0x00000000U,
    0x006F006FU, 0x00000000U, 0x45E83800U, 0x42C80000U, 0x45268000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;

ActorHitSphere D_0074E970[2] = {
    { { 0.0f, 0.0f, 0.0f }, 20.0f, 3 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

/* Starts a motion on every track of the actor, blended over 10 frames, unless it is already playing; then it just
   moves the animation on.
   File 2 only. */
void func_00548E30(DrawObjFull *o, s32 motion) {
    if (o->unk1F2 != motion) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, motion, 0.0f, 10.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

/* Finds where a character that moves from `ref` to `pos` ends up: at `pos`, unless objects are placed in the room
   and `ref` is 50 to 250 units above the floor mark; then a collision helper decides.
   File 2 only. */
void func_0054B4F0(f32 *pos, f32 *ref, f32 *out) {
    f32 dy;

    if (gRoomObjectsPlaced == 0) {
        *(Vec3 *)out = *(Vec3 *)pos;
    } else {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        { extern u8 gRoomGrid[]; dy = ref[1] - *(f32 *)(gRoomGrid + 4); }
#else
        dy = ref[1] - *(f32 *)0x397214;
#endif
        if (dy >= 50.0f && dy <= 250.0f) {
            func_0068C650(pos, ref, out);
        } else {
            *(Vec3 *)out = *(Vec3 *)pos;
        }
    }
}

/* Reaction 0x23: puts the character into step 0xDA of action 1, saves where it starts and sends its state to the
   other players.
   File 2 only. */
void Reaction23_EnterStepDA(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xDA;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Reaction 0x16: puts the character into step 0xDC of action 1, saves where it starts and sends its state to the
   other players.
   File 2 only. */
void Reaction16_EnterStepDC(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xDC;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Step 0xDF of action 1 never chooses a new action: it always returns 0.
   File 2 only. */
s32 Char_ChooseNoActionInStepDF(void) {
    return 0;
}

/* Ends an effect when its timer runs out or when it has been touched, and gives its pool record back.
   File 2 only. */
void func_00554250(ActorF2 *e) {
    if (e->touched != 0 || --e->timer0 <= 0) {
        e->contactFlags |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
    }
}

/* Puts the gamma hunter in step 7 of action 1.
   File 2 only. */
void GammaHunter_EnterStep7(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts enemy type 16 in step 7 of action 1.
   File 2 only. */
void Enemy16_EnterStep7(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Moves a counter of the enemy set of the enemy the zone touch records up (1) or down (0) by one, unless the
   counter is unused (0xFF) or a game byte is off.
   File 2 only. */
void EnemySet_StepCounter(u8 dir) {
    Unk3896D0 *slots = &D_3896D0;
    u8 *counter;

    if (gGame.unkC7[0] != 0) {
        counter = &D_0071A05A[slots->unk4->set * 0x60];
        if (*counter != 0xFF) {
            switch (dir) {
            case 0:
                (*counter)--;
                break;
            case 1:
                (*counter)++;
                break;
            }
        }
    }
}

/* A job that, once, gives the character the place to stand and the heading of its entry in the table, and then
   sends the character's reaction for that entry.
   File 2 only. */
void Job_PlaceCharacterAtStandPoint(Job *j, DrawObjFull *who) {
    if ((s8)j->unk5 == 0) {
        j->unk5 = 1;
        *(Vec3 *)who->standPos = *(Vec3 *)D_007518E0[j->args[0]];
        who->standHeading = D_007518EC[j->args[0]][0];
        Actor_QueueReaction(who, D_00751960[j->args[0]][0]);
    }
}

/* A job test: returns 1 when args[0] has bit 0 set and another player is in action 1, step 0xC5 or 0xC8; otherwise
   0.
   File 2 only. */
s32 Job_IsOtherPlayerBusy(Job *j, DrawObjFull *self) {
    DrawObjFull *p;

    if (j->args[0] & 1) {
        for (p = gPlayers; (u8 *)p < gCharacterModelSlots; p++) {
            if (p != self && p->active != 0 && p->act[0] == 1 && (p->act[1] == 0xC5 || p->act[1] == 0xC8)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Runs the extra step that some scenarios have: the actor event record in Desperate Times, and a helper in the
   three elimination scenarios.
   File 2 only. */
void Scenario_RunSpecialStep(void *a) {
    switch (gOptions.scenario) {
    case SCENARIO_DESPERATE_TIMES:
        route_matching_actor_event_record(a);
        break;
    case SCENARIO_ELIMINATION_3:
    case SCENARIO_ELIMINATION_1:
    case SCENARIO_ELIMINATION_2:
        Char_EndSlot7Job(a);
        break;
    }
}

/* Starts the callback task that runs a scripted move with the given numbers, and keeps a game flag raised while
   that task exists.
   File 2 only. */
void func_00595390(s16 a, u8 b, f32 d, s16 c) {
    TaskArgs *task;

#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    { extern u8 D_003AEF75[]; D_003AEF75[2] = 1; }
#else
    *(u8 *)0x3B31F7 = 1;
#endif
    task = create_callback_task(NULL, func_005AAB90);
    if (task != NULL) {
        task->unk4 = b;
        task->unk10 = a;
        task->unk12 = c;
        task->unk70 = d;
    } else {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        extern u8 D_003AEF75[];
        D_003AEF75[2] = 0;
#else
        *(u8 *)0x3B31F7 = 0;
#endif
    }
}
#ifdef NON_MATCHING

/* Builds one collision proxy for each record in the room's proxy list. Each kind sets up its own state, and kinds 0
   and 2 also build the model-side proxy. The three blocks of the record are copied into the proxy.
   File 2 only. */
void CollisionProxy_LoadRoomRecords(u8 *list) {
    u32 count = *(u32 *)(list + 4);
    u8 *table = *(u8 **)(*(u8 **)&D_003065F4 + 0x8000);
    u32 i;

    for (i = 0; i < count; i++) {
        u8 *rec = list + ((u32 *)(list + 8))[i];
        ProxyRec *proxy = Zone_Alloc(0);
        s32 kind = *(s32 *)rec;

        proxy->type = kind;
        proxy->value = *(s32 *)(rec + 4);
        proxy->unk3D = 0;
        proxy->index = i + 1;
        proxy->unk32 = D_006D6D60[kind];
        memcpy(proxy, rec + 8, 0x20);
        memcpy((u8 *)proxy + 0x20, rec + 0x28, 8);
        memcpy((u8 *)proxy + 0x40, rec + 0x30, 0x80);
        switch (kind) {
        case 0:
            proxy->unk4C = table[proxy->unk40];
            D_00470090[proxy->unk4C + 0x2E80] = proxy->unk5C;
            *(s16 *)&proxy->unk68 = 0xFFFF;
            proxy->unk3C = 1;
            proxy->unk6C = -1;
            D_00470090[proxy->unk40 * 0x60 + 0x4F54] = *(s32 *)rec;
            create_type84_proxy(proxy);
            break;
        case 1:
            proxy->unk3C = 1;
            proxy->unk86 = 0xFFFF;
            if (proxy->unk6C == 8 || proxy->unk6C == 7 || proxy->unk6C == 0) {
                proxy->unk68 = (proxy->unk58 - 0x8000) & 0xFFFF;
            }
            break;
        case 2:
            proxy->unk44 = table[proxy->unk40];
            *(s16 *)&proxy->unk68 = 0xFFFF;
            D_00470090[proxy->unk44 + 0x2E80] = proxy->unk54;
            proxy->unk6C = -1;
            D_00470090[proxy->unk40 * 0x60 + 0x4F54] = *(s32 *)rec;
            create_inactive_type85_proxy(proxy);
            proxy->unk3C = 1;
            if (*(u16 *)&gOptionsScenario == 1 && *(u16 *)&gOptionsRoom == 1) {
                proxy->unk3C = 0;
            }
            break;
        case 3:
            proxy->unk3C = 0;
            *(u16 *)&proxy->unk58 = 0xFFFF;
            break;
        case 4:
            proxy->unk3C = 0;
            proxy->unk68 = -1;
            break;
        case 5:
            reset_collision_proxy_type_five_contact_status_fields_candidate(proxy);
            break;
        case 6:
            proxy->unk3C = 1;
            proxy->unk60 = table[proxy->unk40 + 0x20];
            reproject_only_proxy_corners_one(proxy);
            break;
        case 7:
            proxy->unk3C = 1;
            if (proxy->unk4C == 0x21) {
                proxy->unk78 = table[proxy->unk40];
            } else {
                proxy->unk78 = table[proxy->unk40 + 0x20];
            }
            if (proxy->unk4C == 0xD || proxy->unk4C == 0xE || proxy->unk4C == 4 || proxy->unk4C == 3 || proxy->unk4C == 2) {
                D_00470090[proxy->unk78 + 0x2E80] = proxy->unk74;
            }
            break;
        case 8:
        case 11:
        case 12:
        case 13:
            proxy->unk3C = 0;
            break;
        case 10:
            *(f32 *)&D_0047092C = proxy->unk24;
            proxy->unk3C = 0;
            break;
        }
    }
}
#endif

/* The touch handler of collision proxy type 12: clears the zone's active flag.
   File 2 only. */
void CollisionProxy_ClearTouch(ZoneTouch *z) {
    z->unk3C = 0;
}
/* When a character we control touches the zone, starts job 9 in slot 8 with the zone's values.
   File 2 only. */
void CollisionProxy_StartJobOnTouch(ZoneTouch *z) {
    DrawObjFull *who = z->who;

    if (who->type == 0 && is_locally_controlled_actor(who) != 0) {
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(
            8, 9, D_00718824[0], who->kind);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        D_3896D0.unk0 = z->unk44;
        *(s32 *)&D_3896D0.unk4 = z->unk40;
#else
        *(s32 *)0x3896D0 = z->unk44;
        *(s32 *)0x3896D4 = z->unk40;
#endif
    }
}

/* Starts an effect and, unless `scale` is 1, gives it that scale.
   File 2 only. */
void func_005B27F0(s32 id, void *m, f32 *ofs, s32 life, f32 scale) {
    Obj250L *e = func_005B2910(id, m, ofs, life);

    if (e != NULL && scale != 1.0f) {
        e->velocity[2] = scale;
        e->velocity[1] = scale;
        e->velocity[0] = scale;
        e->unk23E = 4;
    }
}

/* Starts effect 7 three units above the floor under a point, lasting 90 frames.
   File 2 only. */
void Effect_SpawnAtFloorBelow(f32 *pos) {
    f32 at[3];
    u8 kind;
    Obj250L *fx;

    at[0] = pos[0];
    at[1] = Coll_GetFloorHeight(pos, &kind, 0xFF) + 3.0f;
    at[2] = pos[2];
    fx = Effect_Spawn(NULL, at, -1, 7, -1, 0x1A193, Effect_UpdateThenFadeOut);
    if (fx != NULL) {
        fx->timer3 = 0x5A;
        fx->unkF0 = D_00239CCC;
    }
}

/* Starts effect 0x5F 424 units under an actor and clears one flag of its first part.
   File 2 only. */
void Effect_StartBelowActor(DrawObjFull *o) {
    f32 at[3];
    Obj250L *fx;
    u32 *part;

    at[0] = o->pos[0];
    at[1] = o->pos[1] - 424.0f;
    at[2] = o->pos[2];
    fx = Effect_Spawn(NULL, at, D_0071F59F[0], 0x5F, -1, 0x1A193,
        Effect_UpdateSimple);
    if (fx != NULL && fx->parts[0] != NULL) {
        part = fx->parts[0];
        part[1] &= ~0x10000;
    }
}

/* Starts effect 0x24 or 0x25, picked at random, at the other actor's point and links it to both actors.
   File 2 only. */
void Effect_LinkRandomPairToActor(void *self, DrawObjFull *other) {
    Obj250L *fx;

    if (other != NULL && self != NULL) {
        fx = Effect_Spawn(NULL, (f32 *)other->unk200, 0,
            0x24 + (random_number(1) & 1), 0, 0x1A193, update_pose_following_effect);
        if (fx != NULL) {
            FIELD(fx, void *, 0x28) = self;
            fx->target = other;
        }
    }
}

/* Starts effect 0x8B at one actor's position, turned to the other actor's heading, and links it to both actors.
   File 2 only. */
void Effect_LinkTurnedToActor(DrawObjFull *self, DrawObjFull *other) {
    Mat44 m;
    Obj250L *fx;

    flmatInit((f32 *)&m);
    flmatRotY33((f32 *)&m, flConvertStoR((u16)other->unk92));
    fx = Effect_SpawnStandard(&m, self->pos, D_0071F5CB[0], 0x8B, 0,
        0x1A193);
    if (fx != NULL) {
        fx->target = self;
        FIELD(fx, void *, 0x28) = other;
    }
}

/* Attack step 0 of the crow: runs the function of its current sub-step (there are six).
   File 2 only. */
void Crow_AttackStep0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        Crow_AttackSetUp(t);
        break;
    case 1:
        func_005B7A30(t);
        break;
    case 2:
        func_005B7B10(t);
        break;
    case 3:
        func_005B7C80(t);
        break;
    case 4:
        Crow_AttackSpinFall(t);
        break;
    case 5:
        Crow_AttackTurnAway(t);
        break;
    }
}

/* Attack sub-step 0 of the crow: clears its tilt, sets a half-second countdown and a speed, and starts motion 9.
   File 2 only. */
void Crow_AttackSetUp(Thing *t) {
    t->act[2]++;
    t->rot[2] = 0;
    t->rot[0] = 0;
    t->timer1 = 30 / gFrameStep;
    t->unkD0 = 4.0f;
    Crow_SetMotion(t, 9, 0.0f);
    activate_actor_animation_track_banks(t);
}

/* Attack step 1 of the crow: runs the function of its current sub-step, the same six as step 0.
   File 2 only. */
void Crow_AttackStep1(Thing *t) {
    switch (t->act[2]) {
    case 0:
        Crow_AttackSetUp(t);
        break;
    case 1:
        func_005B7A30(t);
        break;
    case 2:
        func_005B7B10(t);
        break;
    case 3:
        func_005B7C80(t);
        break;
    case 4:
        Crow_AttackSpinFall(t);
        break;
    case 5:
        Crow_AttackTurnAway(t);
        break;
    }
}

/* Chooses the crow's next step in action 1 by cycling through its table at random, and tells the other players.
   File 2 only. */
void Crow_ChooseNextMoveStep(Thing *t) {
    s8 i;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] < 7) {
        switch ((u8)t->unkB9F & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 3; i++) {
                if (t->act[1] == D_006D8030[(u8)t->unkB9F & 3][i]) {
                    break;
                }
            }
            if (i >= 3) {
                i = 2;
            }
            t->nextStep = D_006D8030[(u8)t->unkB9F & 3][(s8)((i + (random_number(1) & 1) + 1) % 3)];
            break;
        }
    } else {
        t->nextStep = 9;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Crow_StartStepTimersF2(t);
    t->tellOthers = 1;
}

/* With a target, takes off (action 1, step 7), or goes on to the next move step when its interest in the target is
   under 250 and its timer is clear.
   File 2 only. */
void Crow_TakeOffOrChooseNextStepF2(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->timer3 == 0 && t->interest[(u8)t->unkC25][t->targetIndex] <= 249) {
        Crow_ChooseNextMoveStep(t);
        return;
    }
    t->nextStep = 7;
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    t->act[3] = 0;
    t->act[2] = 0;
    Crow_StartStepTimersF2(t);
    t->tellOthers = 1;
}

/* Starts an action at a step, keeps the old pair and tells the other players. Action 10 tells them with 0x20, the
   others with 1.
   File 2 only. */
void Crow_StartActionF2(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Crow_StartStepTimersF2(t);
    if ((u8)act == 10) {
        t->tellOthers = 0x20;
    } else {
        t->tellOthers = 1;
    }
}

/* Puts the crow in step 0xD of action 1.
   File 2 only. */
void Crow_EnterStepD(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xD;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Starts the tentacle tip's base motion: motion 0xB from frame 50 when it is down (action 4), otherwise motion 0.
   File 2 only. */
void reset_variant_f_base_motion_with_action4_special_case_candidate(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0xB, 50.0f, 0.0f);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}

/* Picks the tentacle tip's target within 250 units and checks its contact; returns 1 when either finds something.
   File 2 only. */
u8 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t) {
    u8 a = Thing_PickTarget(t, 0xFA);
    u8 b = TentacleTip_PickNearestPlayer(t);

    return a || b;
}

/* Puts the tentacle tip in step 7 of action 1.
   File 2 only. */
void TentacleTip_EnterStep7(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts enemy type 32 in step 0x12 of action 1.
   File 2 only. */
void Enemy32_EnterStep12(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x12;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts the dog (and type 65, which shares the slot) in step 8 of action 1.
   File 2 only. */
void Dog_EnterStep8(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts enemy type 30 in step 8 of action 1.
   File 2 only. */
void Enemy30_EnterStep8(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Starts the effect at bone 5 when the actor's animation passes the given frame.
   File 2 only. */
void Actor_StartBoneEffectOnFrame(s32 frame, ActorD *a, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(a, 0, (f32)frame, speed)) {
        func_005B0640(a, 5, D_00239E34);
    }
}

/* Puts the licker in step 0xF of action 1.
   File 2 only. */
void Licker_EnterStepF(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xF;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Reaction 0x24: sets a command flag of the actor.
   File 2 only. */
void Reaction24_SetCommandFlag(ActorF2 *a) {
    a->unkBB8 |= 0x1000;
}

/* Reaction 0x28: sets the command flag of the actor and a second mark byte.
   File 2 only. */
void Reaction28_SetCommandFlagAndMark(ActorF2 *a) {
    a->unkBB8 |= 0x1000;
    ((ActorAltF2 *)a)->unkBE8 = 1;
}

/* Action 1, step 0x1C (lying after a grab): runs the function of its current sub-step.
   File 2 only. */
void Zombie_LieAfterGrab(Thing *t) {
    jtbl_249DA8[t->act[2]](t);
}

/* Action 1, step 0x24 (lying for a while): runs the function of its current sub-step.
   File 2 only. */
void Zombie_LieForAWhile(Thing *t) {
    jtbl_249DC0[t->act[2]](t);
}

/* Starts the zombie's grab: goes to the next sub-step and sets a one-second timer.
   File 2 only. */
void Zombie_StartGrabPull(ActorF2 *a) {
    a->act[2]++;
    a->timer2 = 60 / gFrameStep;
    a->unkC9E = 1;
}

/* Puts the giant spider in step 8 of action 1.
   File 2 only. */
void GiantSpider_EnterStep8(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Runs one frame of this enemy: sets its flags, runs the handler for its action and sends the action it chose to
   the other players.
   File 2 only. */
void Enemy_RunFrameByActionWithMessage(ActorF2 *a) {
    a->moveFlags = 0x17;
    a->unkC54 = 0;
    a->enemyFlags |= 0x201;
    a->noHitTimer = 0xFF;
    a->enemyFlags |= 2;
    a->noFloor = 1;
    D_0073E780[a->act[0]](a);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(a, (s8)a->unkC54);
}

/* The enemy's first action: it starts hidden with one health, and its timer runs out after one update.
   File 2 only. */
void Enemy_StartHiddenWithOneHealth(ActorF2 *a) {
    a->act[0] = 1;
    a->visible = 0;
    a->hp = 1;
    a->timer0 = 1;
    a->hitShape = D_0023A7F4[0];
}

/* Runs the handler for the enemy's current step.
   File 2 only. */
void Enemy_RunStepA(Thing *t) {
    (&jtbl_24A19C)[t->act[1]](t);
}

/* While this machine owns the room and the step is 0, counts down a wait. When it ends, it picks a target: with one
   found it starts action 2, otherwise it waits another 180 frames (scaled by the frame rate).
   File 2 only. */
void Enemy_WaitForTarget(ActorF2 *a) {
    if (Enemy_IsRoomOwnedHere() & 0xFF) {
        switch (a->act[2]) {
        case 0:
            if (--a->timer0 <= 0) {
                a->targetIndex = func_006B3580(a);
                if (a->targetIndex != 0xFF) {
                    a->act[0] = 2;
                    a->act[1] = 0;
                    a->act[2] = 0;
                    a->act[3] = 0;
                    a->timer3 = 1;
                    a->unkC54 = 0x37;
                    return;
                }
                a->timer0 = 0xB4 / gFrameStep;
            }
            break;
        }
    }
}

/* Runs the handler for the enemy's current step in its second table.
   File 2 only. */
void Enemy_RunStepB(Thing *t) {
    (&jtbl_24A1A0)[t->act[1]](t);
}

/* Marks the enemy's set as having been hurt and runs the handler for its current step.
   File 2 only. */
void Enemy_RunStepFlagged(Thing *t) {
    gEnemySetsDead[t->set * 0x60] |= 0x10;
    jtbl_24A3E4[t->act[1]](t);
}

/* Makes the enemy unhittable and runs the handler for its current step.
   File 2 only. */
void Enemy_RunStepUnhittable(Thing *t) {
    t->enemyFlags |= 0x209;
    t->noHitTimer = 0xFF;
    jtbl_24A3E8[t->act[1]](t);
}

/* Remembers the enemy's action and step, then picks a new step of action 1: 2 once the event flag is up, 0 within
   70 units of a fixed point and 1 otherwise.
   File 2 only. */
void func_006F1C10(ActorF2 *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    if (gEventFlags[2] & 0x200000) {
        a->act[1] = 2;
    } else if (Enemy_IsPointWithinRange(D_0074E948, a->pos, 70.0f) != 0) {
        a->act[1] = 0;
    } else {
        a->act[1] = 1;
    }
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    func_006F1D20(a);
    a->unkC54 = 1;
}

/* Saves the enemy's action and step, starts the given ones with their timers and tells the other players.
   File 2 only. */
void func_006F1CB0(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_006F1D20(a);
    a->unkC54 = 1;
}

/* Reads the enemy's target and a byte and does nothing else. The read stays only so that the compiler keeps the
   original's registers.
   File 2 only. */
static void Enemy_ReadTargetForMatch(ActorF2 *a) {
    if (a->target != NULL) {
        /* match: the unused read of the action byte is what the original leaf compiles to; volatile keeps it */
        (void)*(volatile u8 *)&a->act[2];
    }
}

/* Clears the enemy's two timers and, in action 1, sets a random wait at step 0 or 90 frames at step 1.
   File 2 only. */
void func_006F1D20(ActorF2 *a) {
    a->timer1 = 0;
    a->timer0 = 0;
    switch (a->act[0]) {
    case 1:
        switch (a->act[1]) {
        case 0:
            a->timer1 = Enemy_RandomWaitFrames(1, a->act[0]);
            break;
        case 1:
            a->timer1 = 0x5A;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    Enemy_ReadTargetForMatch(a);
}

/* Runs one frame of this enemy: sets its movement and enemy flags and runs the handler for its action.
   File 2 only. */
void Enemy_RunFrameFlagged(Thing *t) {
    t->moveFlags = 1;
    t->enemyFlags = 0x209;
    jtbl_0074E9E0[t->act[0]](t);
}

/* A task that starts the effect listed in a table, picked by the task's own byte, and then ends.
   File 2 only. */
void Task_StartTableEffect(ActorF2 *a) {
    s32 off = a->unk4 * 0x10;

    func_005B1210(D_0074FEE0 + off, *(s16 *)(D_0074FEEC + off), 0x27, 2.0f);
    Task_Free(a);
}

/* Hides the enemy.
   File 2 only. */
void Enemy_Hide(ActorF2 *a) {
    a->visible = 0;
}

extern f32 D_00751970[][4];
extern s32 D_0075197C[][4];

void Job_Clear(void *j);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void TimedText_ShowMode0WithPriority(s32 text, s32 life, s32 prio);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 i, s32 take, s16 value);
extern f32 D_0047092C[];
s16 S16_ClampAbs(s16 v, s16 limit);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);

/* Completes an interaction job. With a count, the character is sent to the stand place of entry args[0] / 2 when
   another player is busy (Job_IsOtherPlayerBusy), otherwise a real player sees text args[4]; the job then ends.
   Without a count it releases its claim slot and goes to step 4. Job_End's steps with File 2's table and text.
   File 2 only. */
void func_00590010(Job *r, Thing *t) {
    DrawObjFull *o = (DrawObjFull *)t;

    if ((s8)r->unk7[0] == 0) {
        Actor_QueueReaction(o, 0);
    }
    if (r->count != 0) {
        if (Job_IsOtherPlayerBusy(r, o) == 1) {
            *(Vec3 *)o->standPos = *(Vec3 *)D_00751970[(u32)r->args[0] / 2];
            o->standHeading = D_0075197C[(u32)r->args[0] / 2][0];
            Actor_QueueReaction(o, 0x15);
        } else if (o->isNpc == 0) {
            TimedText_ShowMode0WithPriority((u16)r->args[4], 0x3C, 4);
        }
        PlayerFlag_Put(r->args[1], 0, r->player);
        Job_Clear(r);
    } else {
        if ((s8)r->unk7[1] != 0) {
            request_or_release_timed_claim_slot_using_local_session_owner(r->args[2], 0, 0);
            r->unk7[1] = 0;
            r->unkC = 0x12C;
        }
        r->step = 4;
    }
}

/* Attack sub-step 1 of the crow: rises by its speed (no root motion), kept 20 below the room's ceiling for variants
   other than 0, and turns toward its target; when the countdown runs out it goes on to sub-step 2 with motion 0xA and
   a cry.
   File 2 only. */
void func_005B7A30(Thing *t) {
    t->unkC82 = 1;
    t->pos[1] += t->unkD0;
    if (t->unk_4 != 0 && D_0047092C[0] - 20.0f <= t->pos[1]) {
        t->pos[1] = D_0047092C[0] - 20.0f;
    }
    t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
    if (--t->timer1 < 0) {
        t->act[2]++;
        Crow_SetMotion(t, 0xA, 0.0f);
        activate_actor_animation_track_banks(t);
        request_spatial_actor_sound_bank12(t, 8, 0);
    }
}

/* Moves to the next action step, sets a blend length from the frame rate and spreads its velocity and the return to
   level pitch over that time (the same function as Actor_BeginSlide).
   File 2 only. */
void func_005B7DE0(ActorF2 *a) {
    a->act[2]++;
    a->contactFlags |= 1;
    a->timer1 = 0xA / gFrameStep;
    Vec3_Scale(((ActorAltF2 *)a)->accel, &a->unkD18, 1.0f / (f32)(a->timer1 + 1));
    a->unk98 = (f32)-a->rot[0] / (f32)a->timer1;
}
