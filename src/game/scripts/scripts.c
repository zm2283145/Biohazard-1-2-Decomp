// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scripts.c */
/* The room script's instructions (the table at D_006E3870, by opcode). Each gets the words after
   the opcode and returns 0 to go on to the next instruction, 1 when it set the pc itself, or 2
   when it jumped (the interpreter re-reads the instruction at the new pc). An if-instruction
   counts a level in unk78 and, when false, skips to the matching else/endif (Script_SkipFalseIf). */

#include "common.h"
#include "script_args.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"

#define CUR ((u8)gScript.cur)
#define BIT_SET(a, n) ((a)[(u32)(n) >> 5] |= 1 << ((n) & 0x1F))
#define BIT_CLR(a, n) ((a)[(u32)(n) >> 5] &= ~(1 << ((n) & 0x1F)))

/* (0x198 bytes each; the first also holds the globals) */
#ifdef VERSION_F2
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
#else
#ifdef VERSION_F2
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
#else
#ifdef VERSION_F2
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
#else
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x34 - 0x26];
    s8 unk34;           /* 0x34 */
    u8 unk35[0x198 - 0x35];
} Unk3AEF50;
#endif
#endif
#endif

typedef struct {
    s8 unk0;
    u8 unk1[0x24 - 1];
    s16 unk24;          /* 0x24 */
} Unk584500;

typedef struct {
    u8 unk0;
    u8 unk1[3];
    u16 unk4;           /* 0x04 */
    u8 unk6[0x4C - 6];
    u8 unk4C[4];        /* 0x4C */
    u8 unk50[0x78 - 0x50];
} Unk3614F0;

/* Room table entry [args[0]][args[1]] = the difficulty's value args[2] (< 100), or the script's
   own table's (100 and up). */
typedef struct {
    u16 v[0x10];
} DiffVals;

/* Adds (args[1], args[2]) to room args[0]'s 4 pairs (in the first free one). */
typedef struct {
    u16 a;
    u16 b;
} RoomPair;

/* The scene's bytes 0x294-0x295 (in D_0048AC10). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[0xE];
} Scene294;

typedef struct {
    u8 unk0[0x11F2];
    u16 ids[8];         /* 0x11F2: (of the zones script_op_random_filtered_type_five armed) */
} SceneArmed;           /* (D_0048AC10's view here) */

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

typedef struct {
    s8 u, v, w, h;
} PicRect;

typedef struct {
    PicRect r[12];
} PicRects;

/* Script op: if placed thing (D_003967B0[args[0]][3]) is in state args[1] and not moving. */
typedef struct {
    u8 unk0[2];
    u8 state;           /* 0x02 */
    u8 unk3[0x24 - 3];
    s32 flags;          /* 0x24: 2 moving */
    u8 unk28[0x3C - 0x28];
} PlacedView;

/* (part of D_0048AC10) */
typedef struct {
    u8 unk0[0x280];
    u8 e[4][3];         /* 0x280: four entries of 3 bytes (0xFF first: none) */
} SceneSlots;

/* The scene's bit arrays (inside D_0048AC10). */
extern u32 D_0048AC10[];

extern u32 D_0048ACD0[];
extern u32 gEventFlags[];        /* the event flags */
extern u32 gGlobalFlags[];
extern Unk3AEF50 gRoomCameras[];
extern s8 D_0023BE14;                   /* characters in the game */
extern DrawObjFull gPlayers[];
extern Unk3614F0 D_003614F0[0x40];
extern u32 D_006E3510[];        /* the message when our character can't talk */
extern u8 D_00470090[];
#ifdef VERSION_F2   /* File 2's names for the two tables; its rooms keep 32 counters */
#define D_006E36D0 D_007253B0
#define gRoomCounters D_004776E0
#endif
extern DiffVals D_006E36D0[];
extern u16 gRoomCounters[0x80][VER(0x18, 0x20)];
extern void (*D_006D67A0[])(Job *j);      /* the jobs' functions by kind (us) */
extern void (*D_006D67D0[])(Job *j);      /* (the other players, offline) */

/* Script op: start job args[1] of kind args[0] for us (offline: for player 1 or 2 when they
   are "us") with args[2..6], unless it runs already. */
extern void (*D_006D66F0[])(Job *j); /* the room's job, by room */
extern u16 D_0048BF28[8];
extern s16 D_0048BF18[8];
extern RoomPair D_0048A010[][4];

/* NPCs by model id: ids from 200 are the room's (gRoomNpcIds[id] + 200). */
extern u8 gRoomNpcIds[];

extern s8 D_0048AF30[];
extern Scene294 D_0048AEA4;
extern u8 D_006E3860[][4];      /* by difficulty: which of four choices, by a random 0-3 */
extern s8 D_003967B0[][4];
extern PlacedView gRoomObjects[32];

u32 *Script_SkipInstructions(u32 *pc, u32 n);
void EvFlag_PutAsOurs(s32 id, u8 arg);
void EvFlag_PutAsScenario(s32 id, u8 arg);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 a, u16 b);
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(f32 scale, s16 a, u8 b, s16 c);
void RoomLightSet_Select(u8 a);
void RoomLightSet_LightOn(u8 a);
void RoomLightSet_LightOff(u8 a);
void ItemPlace_Restore(s16 a);
ItemSlot *ItemPlace_Take(s16 place);
void ItemPlace_Show(s16 a);
void enable_resource_alternate_create(s16 a);
s8 ItemPlace_IsTaken(s16 a);
void Item_TakeFromHolder(s16 a);
Unk584500 *ItemSlot_FindOwned(s16 id, s16 *out);
ItemSlot *ItemPlace_SetGlint(s16 place, s32 on);
ItemSlot *ItemSlot_NewOwned(u16 owner, u16 id, s16 arg);
void Script_SkipElse(void);
s32 Scr_IfFlagAB(u32 *args);
void *memset(void *p, s32 c, u32 n);
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);
u8 resolve_resource_byte_id_table32(u8 model);
void FlagWord_Clear(s32 row, s32 bit, s32 col);
void FlagWord_Set(s32 row, s32 bit, s32 col);
void Char_AddExtraItem(DrawObjFull *p, u8 slot);
s32 script_op_add_resource_to_type7_actor(u32 *args);
void func_00652820(u32 id);
void set_inactive_auxiliary_descriptor_room_position_and_heading(u16 id, s32 a, f32 *pos, u16 b);
void Npc_FindRecord(u16 id, s32 a, s32 flags);
void reset_collision_proxy_type_five_contact_status_fields_candidate(Zone *z);
s32 is_locally_controlled_actor(DrawObjFull *o);
#ifdef PLATFORM_PC
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
#else
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);   /* (returns u8, but this file saw s32: no masking) */
#endif
s32 Zone_Contains(Zone *z, f32 *p);
void create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(Zone *z);
void set_first_matching_record2e_and_emit(u8 a, u8 b, u8 c);
s32 get_first_room_owner(s32 room);
void func_001B2C70(void);
void func_001B2C80(void);
s32 request_stream_or_prior_transition(s32 n, s32 bgm, s32 c);
s32 Sprite2D_DrawTexRectScreen();

#ifndef VERSION_F2
void Char_RunHandlerForType();
void Job_ClaimSpotAndRunPoseAction();
void Job_EndRegistered();
void clear_flag60_for_record_owner();
void dispatch_guest_callback_category();
void dispatch_scenario_task_by_session_owner();
void dispatch_work_class_callback_through();
void tick_optional_notification_prompt_flag64();
void tick_prompt_with_flag64_completion();
void tick_request_five_prompt_flag64();
#endif
void set_flag60_for_record_owner();
#ifdef VERSION_F2
void Job_EndAtOnceC();
void Job_RunClaimSteps();
#endif

#ifdef VERSION_F2
void (*D_006D67D0[12])(Job *j) = {
    (void (*)(Job *j))Job_EndAtOnceC, (void (*)(Job *j))Job_EndAtOnceC, (void (*)(Job *j))Job_EndAtOnceC,
    (void (*)(Job *j))Job_EndAtOnceC, (void (*)(Job *j))Job_EndAtOnceC, (void (*)(Job *j))set_flag60_for_record_owner,
    (void (*)(Job *j))Job_EndAtOnceC, (void (*)(Job *j))Job_EndAtOnceC, (void (*)(Job *j))Job_EndAtOnceC,
    (void (*)(Job *j))Job_EndAtOnceC, (void (*)(Job *j))Job_RunClaimSteps, (void (*)(Job *j))Job_EndAtOnceC,
};
#else
void (*D_006D66F0[44])(Job *j) = {
    NULL, (void (*)(Job *j))dispatch_scenario_task_by_session_owner,
    (void (*)(Job *j))dispatch_scenario_task_by_session_owner, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    (void (*)(Job *j))dispatch_work_class_callback_through, NULL, NULL, NULL, NULL, NULL, NULL,
    (void (*)(Job *j))dispatch_guest_callback_category, NULL, NULL, NULL, NULL, NULL,
    (void (*)(Job *j))Char_RunHandlerForType, NULL, NULL,
};

void (*D_006D67A0[4])(Job *j) = {
    (void (*)(Job *j))tick_optional_notification_prompt_flag64, (void (*)(Job *j))tick_request_five_prompt_flag64,
    (void (*)(Job *j))tick_prompt_with_flag64_completion, (void (*)(Job *j))Job_ClaimSpotAndRunPoseAction,
};

void (*D_006D67D0[12])(Job *j) = {
    (void (*)(Job *j))clear_flag60_for_record_owner, (void (*)(Job *j))clear_flag60_for_record_owner,
    (void (*)(Job *j))set_flag60_for_record_owner, (void (*)(Job *j))Job_EndRegistered,
    (void (*)(Job *j))Job_EndRegistered, (void (*)(Job *j))set_flag60_for_record_owner,
    (void (*)(Job *j))Job_EndRegistered, (void (*)(Job *j))Job_EndRegistered, (void (*)(Job *j))Job_EndRegistered,
    (void (*)(Job *j))Job_EndRegistered, NULL, NULL,
};

u32 D_006E3510[8] = {
    0x00000000u, 0x00000062u, 0x00000000u, 0x00000002u, 0x000000FFu, 0x00000000u,
    0x00000000u, 0x00000000u,
};
#endif

s16 D_006E35F0[16] = {
    512, 524, 532, 544, 556, 564, 576, 588, 532, 0, 0, 0,
    0, 0, 0, 0,
};

PicRects D_006E3610 = {
    {
        { 0, 0, 12, 20 },
        { 12, 0, 12, 20 },
        { 24, 0, 12, 20 },
        { 36, 0, 12, 20 },
        { 48, 0, 12, 20 },
        { 0, 20, 12, 20 },
        { 12, 20, 12, 20 },
        { 24, 20, 12, 20 },
        { 36, 20, 12, 20 },
        { 48, 20, 12, 20 },
        { 0, 40, 8, 20 },
        { 8, 40, 56, 20 },
    },
};

#ifndef VERSION_F2
u8 D_006E3860[4][4] = {
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 2, 2, 3, 3 },
    { 2, 2, 3, 3 },
};
#endif

#ifdef VERSION_F2
DiffVals D_007253B0[4] = {
    { { 700, 900, 1100, 1300, 1500, 1700, 1900, 2100, 2300, 2500, 2700, 3000, 3300, 3600, 4000, 0x1130 } },
    { { 700, 900, 1100, 1300, 1500, 1700, 1900, 2100, 2300, 2500, 2700, 3000, 3300, 3600, 4000, 0x1130 } },
    { { 1100, 1300, 1500, 1700, 1900, 2100, 2300, 2500, 2700, 2900, 3100, 3400, 3700, 4000, 0x1130, 0x12C0 } },
    { { 1500, 1700, 1900, 2100, 2300, 2500, 2700, 2900, 3100, 3300, 3500, 3800, 0x1004, 0x1130, 0x12C0, 0x1450 } },
};
#else
DiffVals D_006E36D0[4] = {
    { { 700, 900, 1100, 1300, 1500, 1700, 1900, 2100, 2300, 2500, 2700, 3000, 3300, 3600, 4000, 0x1130 } },
    { { 700, 900, 1100, 1300, 1500, 1700, 1900, 2100, 2300, 2500, 2700, 3000, 3300, 3600, 4000, 0x1130 } },
    { { 1100, 1300, 1500, 1700, 1900, 2100, 2300, 2500, 2700, 2900, 3100, 3400, 3700, 4000, 0x1130, 0x12C0 } },
    { { 1500, 1700, 1900, 2100, 2300, 2500, 2700, 2900, 3100, 3300, 3500, 3800, 0x1004, 0x1130, 0x12C0, 0x1450 } },
};
#endif

/* Scr_Nop: room script command nop.
   0x00, and the unused opcodes
   File 1 only. */
s32 Scr_Nop(u32 *args) {
    return 0;
}

/* Scr_LoopStart: room script command loop start.
   Op 0x01: marks the loop start (the next instruction)
   Both games. */
s32 Scr_LoopStart(u32 *args) {
    gScript.loop[CUR] = gScript.pc[CUR] + SCRIPT_LEN(*gScript.pc[CUR]);
    return 0;
}

/* Scr_LoopBack: room script command loop back.
   Op 0x02: back to the loop start
   File 1 only. */
s32 Scr_LoopBack(u32 *args) {
    gScript.pc[CUR] = gScript.loop[CUR];
    return 1;
}

/* Scr_Skip: room script command skip.
   Op 0x03: goes forward args[0] instructions
   Both games. */
s32 Scr_Skip(u32 *args) {
    gScript.pc[CUR] = Script_SkipInstructions(gScript.pc[CUR], args[0]);
    return 1;
}

/* Scr_Sleep: room script command sleep.
   Op 0x04: sleeps args[0] frames
   Both games. */
s32 Scr_Sleep(u32 *args) {
    gScript.wait[CUR] = args[0];
    return 0;
}

/* Scr_StartTimer: room script command start timer.
   Op 0x05: starts our timer args[0] (args[1] frames, args[2] what for) unless it runs
   File 1 only. */
s32 Scr_StartTimer(u32 *args) {
    u32 i = args[0];
    s32 c = args[1];
    u8 a = args[2];

    if (gScriptTimers[gGame.playerNo].on[i] != 0) {
        return 0;
    }
    gScriptTimers[gGame.playerNo].on[i] = 1;
    gScriptTimers[gGame.playerNo].arg[i] = a;
    gScriptTimers[gGame.playerNo].count[i] = c;
    return 0;
}

/* Scr_StopTimer: room script command stop timer.
   Op 0x06: stops our timer args[0]
   File 1 only. */
s32 Scr_StopTimer(u32 *args) {
    gScriptTimers[gGame.playerNo].on[args[0]] = 0;
    return 0;
}

/* Scr_NextRoutine: room script command next routine.
   Op 0x07: on to the next routine
   File 1 only. */
s32 Scr_NextRoutine(u32 *args) {
    gScript.entry[CUR]++;
    gScript.pc[CUR] = gScript.base[CUR][gScript.entry[CUR]];
    return 1;
}

/* Scr_IfEventFlag: room script command if event flag.
   Op 0x08: if event flag args[0] is (byte) args[1]
   Both games. */
s32 Scr_IfEventFlag(u32 *args) {
    u32 n = args[0];
    s8 v = args[1];
    u32 *w;

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        w = &gEventFlags[n >> 5];
        if (!(*w & (1 << (n & 0x1F)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        w = &gEventFlags[n >> 5];
        if (*w & (1 << (n & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Scr_LoopBackAndYield: room script command loop back and yield.
   Op 0x0A: back to the loop start
   File 1 only. */
s32 Scr_LoopBackAndYield(u32 *args) {
    gScript.pc[CUR] = gScript.loop[CUR];
    return 1;
}

/* Op 0x0B: args[0] 0: EvFlag_PutAsOurs, 1: sets/clears a scene bit, 2: EvFlag_PutAsScenario
   Both games. */
#ifdef VERSION_F2_PAL
/* The PAL build reads the list into locals through a stepping copy of its pointer. */
s32 Scr_FlagOp(u32 *args) {
    u32 *q = args;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u32 a2 = *q++;

    u32 n = a1;
    u8 v = a2;

    switch (a0) {
    case 0:
        EvFlag_PutAsOurs(n, v);
        break;
    case 1:
        if (v == 0) {
            BIT_CLR(D_0048AC10, n);
        } else {
            BIT_SET(D_0048AC10, n);
        }
        break;
    case 2:
        EvFlag_PutAsScenario(n, v);
        break;
    }
    return 0;
}
#else
s32 Scr_FlagOp(u32 *args) {
    u32 n = args[1];
    u8 v = args[2];

    switch (args[0]) {
    case 0:
        EvFlag_PutAsOurs(n, v);
        break;
    case 1:
        if (v == 0) {
            BIT_CLR(D_0048AC10, n);
        } else {
            BIT_SET(D_0048AC10, n);
        }
        break;
    case 2:
        EvFlag_PutAsScenario(n, v);
        break;
    }
    return 0;
}
#endif

/* Scr_SetFlag: room script command set flag.
   Op 0x0C: sets/clears (args[2]) bit args[1] of gGlobalFlags (args[0] 0) or D_0048ACD0
   Both games. */
#ifdef VERSION_F2_PAL
/* Scr_SetFlag: room script command set flag.
   The PAL build reads the list into locals through a stepping copy of its pointer. */
s32 Scr_SetFlag(u32 *args) {
    u32 *q = args;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u32 a2 = *q++;

    u32 n = a1;
    s32 v = a2;

    if (a0 == 0) {
        if (v == 0) {
            gGlobalFlags[n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            gGlobalFlags[n >> 5] |= 1 << (n & 0x1F);
        }
    } else if (v == 0) {
        D_0048ACD0[n >> 5] &= ~(1 << (n & 0x1F));
    } else {
        D_0048ACD0[n >> 5] |= 1 << (n & 0x1F);
    }
    return 0;
}
#else
s32 Scr_SetFlag(u32 *args) {
    u32 n = args[1];
    s32 v = args[2];

    if (args[0] == 0) {
        if (v == 0) {
            gGlobalFlags[n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            gGlobalFlags[n >> 5] |= 1 << (n & 0x1F);
        }
    } else if (v == 0) {
        D_0048ACD0[n >> 5] &= ~(1 << (n & 0x1F));
    } else {
        D_0048ACD0[n >> 5] |= 1 << (n & 0x1F);
    }
    return 0;
}
#endif

/* Scr_NextRoutineAndYield: room script command next routine and yield.
   Op 0x0D.
   Both games. */
s32 Scr_NextRoutineAndYield(u32 *args) {
    gScript.entry[CUR]++;
    gScript.pc[CUR] = gScript.base[CUR][gScript.entry[CUR]];
    return 1;
}

/* Scr_CameraOn: room script command camera on.
   Op 0x10.
   Both games. */
s32 Scr_CameraOn(u32 *args) {
    gRoomCameras[args[0]].unk34 = 1;
    return 0;
}

/* Scr_CameraOff: room script command camera off.
   Op 0x11.
   Both games. */
s32 Scr_CameraOff(u32 *args) {
    gRoomCameras[args[0]].unk34 = 0;
    return 0;
}

/* Scr_AllCamerasOn: room script command all cameras on.
   Op 0x12.
   Both games. */
s32 Scr_AllCamerasOn(u32 *args) {
    Unk3AEF50 *p = gRoomCameras;
    s32 i;

    for (i = 0; i < p->count; i++) {
        p[i].unk34 = 1;
    }
    return 0;
}

/* script_op_sequence_parameter_adapter: room script command, sequence parameter adapter.
   Op 0x13.
   Both games. */
s32 script_op_sequence_parameter_adapter(u32 *args) {
    publish_selected_notification_ID_duration_and_active_record_candidate(args[0], args[1]);
    return 0;
}

/* Scr_ReleaseCamera: room script command release camera.
   Op 0x15.
   Both games. */
s32 Scr_ReleaseCamera(u32 *args) {
    u8 cur = gRoomCameras[0].cur;

#ifdef VERSION_F2_PAL
    if (gRoomCameras[0].cur == *(u8 *)args) {
        gRoomCameras[0].unk6 = 0;
        gRoomCameras[0].cur = 0xFF;
        gRoomCameras[gRoomCameras[0].cur].unk34 = 0;
    }
#else
    if (cur == *(u8 *)args) {
        gRoomCameras[0].unk6 = 0;
        gRoomCameras[cur].unk34 = 0;
    }
#endif
    return 0;
}

/* script_op_condition_sequence_state_four: room script command, condition sequence state four.
   Op 0x14: if (gRoomCameras.unk25 != 4) is args[0]
   Both games. */
s32 script_op_condition_sequence_state_four(u32 *args) {
    s32 v = args[0];

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        if (gRoomCameras[0].unk25 == 4) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (gRoomCameras[0].unk25 != 4) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* script_op_sequence_percent_parameter: room script command, sequence percent parameter.
   Op 0x16: args[3] is a percentage
   File 1 only. */
s32 script_op_sequence_percent_parameter(u32 *args) {
    queue_camera_mode_five_task_parameters_and_clear_phase_candidate((f32)args[3] / 100.0f, (s16)args[1], (u8)args[0], (s16)args[2]);
    return 0;
}

/* Scr_IfCamera: room script command if camera.
   Op 0x17: if (gRoomCameras.unk3 == args[0]) is args[1]
   Both games. */
s32 Scr_IfCamera(u32 *args) {
    s32 a = args[0];
    s32 b = args[1];

    gScript.ifDepth[CUR]++;
    if ((gRoomCameras[0].unk3 == a && b == 1) || (gRoomCameras[0].unk3 != a && b == 0)) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}

/* Scr_SelectLightSet: room script command select light set.
   Op 0x20.
   File 1 only. */
s32 Scr_SelectLightSet(u32 *args) {
    RoomLightSet_Select(*(u8 *)args);
    return 0;
}

/* Scr_LightOn: room script command light on.
   Op 0x23.
   File 1 only. */
s32 Scr_LightOn(u32 *args) {
    RoomLightSet_LightOn(*(u8 *)args);
    return 0;
}

/* Scr_LightOff: room script command light off.
   Op 0x24.
   File 1 only. */
s32 Scr_LightOff(u32 *args) {
    RoomLightSet_LightOff(*(u8 *)args);
    return 0;
}

/* Scr_AllLightsOn: room script command all lights on.
   Op 0x25.
   Both games. */
s32 Scr_AllLightsOn(u32 *args) {
    s32 i;

    for (i = 0; i < 32; i++) {
        RoomLightSet_LightOn(i);
    }
    return 0;
}

/* Scr_RestoreItem: room script command restore item.
   Op 0x30.
   File 1 only. */
s32 Scr_RestoreItem(u32 *args) {
    ItemPlace_Restore(*(s16 *)args);
    return 0;
}

/* Scr_TakeItem: room script command take item.
   Op 0x31.
   File 1 only. */
s32 Scr_TakeItem(u32 *args) {
    ItemPlace_Take(*(s16 *)args);
    return 0;
}

/* Scr_ShowItem: room script command show item.
   Op 0x32.
   File 1 only. */
s32 Scr_ShowItem(u32 *args) {
    ItemPlace_Show(*(s16 *)args);
    return 0;
}

/* Scr_MakeItemArea: room script command make item area.
   Op 0x33.
   File 1 only. */
s32 Scr_MakeItemArea(u32 *args) {
    enable_resource_alternate_create(*(s16 *)args);
    return 0;
}

/* Scr_IfItemTaken: room script command if item taken.
   Op 0x34: if ItemPlace_IsTaken(args[0])
   Both games. */
s32 Scr_IfItemTaken(u32 *args) {
    s16 a = *(s16 *)args;

    gScript.ifDepth[CUR]++;
    if (ItemPlace_IsTaken(a) == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* script_op_entity_parameter_adapter: room script command, entity parameter adapter.
   Op 0x35.
   File 1 only. */
s32 script_op_entity_parameter_adapter(u32 *args) {
    Item_TakeFromHolder(*(s16 *)args);
    return 0;
}

/* Scr_IfItemCount: room script command if item count.
   Op 0x36: compares ItemSlot_FindOwned(args[0])->unk24 with args[1] (args[2]: ==, !=, >=, <=, <, >)
   Both games. */
s32 Scr_IfItemCount(u32 *args) {
    s16 v = *(s16 *)&args[1];
    s16 mode = *(s16 *)&args[2];
    s16 tmp;
    Unk584500 *e;

    e = ItemSlot_FindOwned(*(s16 *)&args[0], &tmp);
    if (e == NULL || e->unk0 == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    switch (mode) {
    case 0:
        if (e->unk24 != v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 1:
        if (e->unk24 == v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 2:
        if (e->unk24 < v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 3:
        if (e->unk24 > v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 4:
        if (e->unk24 <= v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 5:
        if (e->unk24 >= v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    }
    return 0;
}

/* script_op_entity_signed_byte_parameter: room script command, entity signed byte parameter.
   Op 0x37.
   File 1 only. */
s32 script_op_entity_signed_byte_parameter(u32 *args) {
    ItemPlace_SetGlint((s16)args[0], (s8)args[1]);
    return 0;
}

/* Op 0x38: makes item args[1] for character args[0] and adds it to the character's extra items (unkC84, or unkC88 for
   items 400-420)
   File 1 only. */
s32 Scr_GiveCharExtraItem(u32 *args) {
    s16 n = *(s16 *)&args[0];
    s16 id = *(s16 *)&args[1];
    s16 c = *(s16 *)&args[2];
    ItemSlot *e;
    DrawObjFull *obj;
    s32 i;

    if (n < 0 || id < 0) {
        return 0;
    }
    e = ItemSlot_NewOwned(n, id, c);
    if (e == NULL) {
        return 0;
    }
    if (n < D_0023BE14) {
        obj = &gPlayers[n];
        if (obj->active == 0) {
            return 0;
        }
        if (id >= 400 && id < 421) {
            for (i = 0; i < 32; i++) {
                if (obj->extraItems[i] == 0) {
                    obj->extraItems[i] = e->index;
                    return 0;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (obj->items[i] == 0) {
                    obj->items[i] = e->index;
                    return 0;
                }
            }
        }
    }
    return 0;
}

/* Scr_GiveKindExtraItem: room script command give kind extra item.
   Op 0x39: as op 0x38, for every active character of kind args[0]
   File 1 only. */
s32 Scr_GiveKindExtraItem(u32 *args) {
    s32 i;
    s16 id = *(s16 *)&args[1];
    s32 n;
    s16 arg = *(s16 *)&args[2];
    s8 kind = *(s8 *)&args[0];
    ItemSlot *e;
    DrawObjFull *obj;

    if (kind < 0 || id < 0) {
        return 0;
    }
    obj = gPlayers;
    for (n = 0; n < D_0023BE14; n++, obj++) {
        if (obj->active == 0 || obj->character != kind) {
            continue;
        }
        e = ItemSlot_NewOwned(n, id, arg);
        if (e == NULL) {
            return 0;
        }
        if (id >= 400 && id < 421) {
            for (i = 0; i < 32; i++) {
                if (obj->extraItems[i] == 0) {
                    obj->extraItems[i] = e->index;
                    return 0;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (obj->items[i] == 0) {
                    obj->items[i] = e->index;
                    return 0;
                }
            }
        }
    }
    return 0;
}

/* Scr_GiveEnemyExtraItem: room script command give enemy extra item.
   Op 0x3A: makes item args[1] for enemy args[0] and adds it to the enemy's extra items (unk4C)
   File 1 only. */
s32 Scr_GiveEnemyExtraItem(u32 *args) {
    s32 k;
    ItemSlot *e;
    s32 i;
    s16 n = *(s16 *)&args[0];
    s16 id = *(s16 *)&args[1];
    s16 arg = *(s16 *)&args[2];
    Unk3614F0 *q;

    if (n < 0 || id < 0) {
        return 0;
    }
    e = ItemSlot_NewOwned(n + 4, id, arg);
    if (e == NULL) {
        return 0;
    }
    q = D_003614F0;
    for (k = 0; k < 64; k++, q++) {
        if (q->unk0 != 0 && q->unk4 == n) {
            for (i = 0; i < 4; i++) {
                if (q->unk4C[i] == 0) {
                    q->unk4C[i] = e->index;
                    return 0;
                }
            }
        }
    }
    return 0;
}

/* Scr_Message: room script command message.
   Op 0x62: a message (args[0..4]); a stock one when our character is in no state to (status 0x80)
   File 1 only. */
s32 Scr_Message(u32 *args) {
    EventMsg m;

    if (gPlayers[gGame.playerNo].status & 0x80) {
        if (gGame.unk28 == 0) {
            args = D_006E3510;
            gGame.unkA7 = 1;
        } else {
            return 0;
        }
    }
    gGame.unk28 = 1;
    if (gPlayers[gGame.playerNo].status & 0x120) {
        gGame.unkA7 = 1;
    } else {
        gGame.unk28 = 1;
        m.v[0] = args[0];
        m.v[1] = args[1];
        m.v[2] = args[2];
        m.v[3] = args[3];
        m.v[4] = args[4];
        m.v[7] = 0;
        m.v[6] = 0;
        m.v[5] = 0;
        Msg_Queue(&m);
    }
    if (gGame.unkA7 != 0) {
        force_player_terminal_state(0);
    }
    D_0048BF50[0] = 0;
    return 0;
}

/* Scr_SetFlagByZone: room script command set flag by zone.
   Op 0xE7: sets event flag args[0] once the kind 3 zone with that id holds every player (args[1] 0: players out of the
   game count as inside) or no player (args[1] 1).
   Both games. */
s32 Scr_SetFlagByZone(u32 *args) {
    s32 id = args[0];
    s32 found;
    u32 i;
    Zone *z;
    s32 n;
    DrawObjFull *p;

    switch (args[1]) {
    case 0:
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        found = 0;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2)) {
                if (z->u.id == id) {
                    found = 1;
                    break;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
        n = 0;
        if (found != 0) {
            for (i = 0; i < *(u32 *)&D_0023BE14; i++) {
                p = &gPlayers[i];
                if (Char_IsOutOfGame(p, 0) != 0) {
                    n++;
                } else if (Zone_Contains(z, p->pos) != 0) {
                    n++;
                }
            }
            if (*(u32 *)&D_0023BE14 == n) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        break;
    case 1:
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        found = 0;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2)) {
                if (z->u.id == id) {
                    found = 1;
                    break;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
        n = 0;
        if (found != 0) {
            for (i = 0; i < *(u32 *)&D_0023BE14; i++) {
                p = &gPlayers[i];
                if (Char_IsOutOfGame(p, 0) == 0 && Zone_Contains(z, p->pos) != 0) {
                    n++;
                }
            }
            if (n == 0) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        break;
    }
    return 0;
}

/* Scr_SetFlagWhenInZone: room script command set flag when in zone.
   Op 0x157: arms the kind 12 zone args[0] and, when the player picked by slot (args[3] 0, 4: ours) or by character
   args[4] stands in it, raises the flag args[2] (as our event flag when args[1] is 0, else in the scene's flags).
   Both games. */
s32 Scr_SetFlagWhenInZone(u32 *args) {
    u32 flag;
    s32 scene;
    u8 who;
    s32 id;
    s32 bySlot;
    Zone *z;
    DrawObjFull *p;

    id = SCR_NEXT(args, 0);
    scene = SCR_NEXT(args, 1);
    flag = SCR_NEXT(args, 2);
    bySlot = SCR_NEXT(args, 3);
    who = SCR_NEXT(args, 4);

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 0xC && z->u.id == 0 && z->unk44 == id) {
            break;
        }
        z = z->next;
    }
    if (z != NULL) {
        z->on = 1;
        if (bySlot == 0) {
            if (who == 4) {
                who = gGame.playerNo;
            }
            p = &gPlayers[who];
        } else {
            for (p = gPlayers; p < &gPlayers[4]; p++) {
                if (p->character == who) {
                    break;
                }
            }
        }
        if (p > &gPlayers[3] || (u8)Char_IsOutOfGame(p, 0) != 0) {
            return 0;
        }
        if (Zone_Contains(z, p->pos) == 1) {
            if (scene == 0) {
                EvFlag_PutAsOurs(flag, 1);
            } else {
                D_0048AC10[flag >> 5] |= 1 << (flag & 0x1F);
            }
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_12_f2.c. */
/* Scr_IfKindInGame: room script command if kind in game.
   Op 0xEA: if character kind args[0] is (args[1] 1) or isn't (0) one of the players
   File 1 only. */
s32 Scr_IfKindInGame(u32 *args) {
    u8 kind = *(u8 *)&args[0];
    u32 i;
    u8 v = *(u8 *)&args[1];
    u8 found = 0;

    gScript.ifDepth[CUR]++;
    for (i = 0; i < *(u32 *)&D_0023BE14; i++) {
        if (kind == gPlayers[i].character) {
            found = 1;
            break;
        }
    }
    if ((v == 1 && found == 0) || (v == 0 && found == 1)) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Scr_Else: room script command else.
   Op 0xE4: else (reached from the true branch: skip to the endif)
   Both games. */
s32 Scr_Else(u32 *args) {
    Script_SkipElse();
    return 2;
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_12_f2.c. */
/* Scr_IfOurKind: room script command if our kind.
   Op 0x155: if our character is (args[1] != 0) or isn't kind args[0]
   File 1 only. */
s32 Scr_IfOurKind(u32 *args) {
    u8 kind = *(u8 *)&args[0];
    s32 v = args[1];

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        if (kind != gPlayers[gGame.playerNo].character) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (kind == gPlayers[gGame.playerNo].character) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Scr_IfPlayerTest: room script command if player test.
   Op 0x156: if the player picked by slot (args[0] 0, 4: ours) or by character (args[0] 1) passes test args[2] with
   the value args[3] is (args[4] 1) or isn't (0) true; test 0 is the character's number, 1 its kind, 2 a state byte,
   3 out of the game, 4 in room args[3], 5 who set event flag args[3], 6 a status bit, 7 a computer-controlled partner
   File 1 only. */
s32 Scr_IfPlayerTest(u32 *args) {
    u32 by = args[0];
    u32 key = args[1];
    u32 test = args[2];
    s32 val = args[3];
    s32 want = args[4];
    u32 i;
    u32 idx = 0xFF;
    DrawObjFull *p;
    s32 hit;

    gScript.ifDepth[CUR]++;
    if (by == 0) {
        idx = key;
        if (key == 4) {
            idx = gGame.playerNo;
        }
    } else if (by == 1) {
        for (i = 0; i < *(u32 *)&D_0023BE14; i++) {
            if (key == gPlayers[i].character) {
                idx = i;
                break;
            }
        }
    }
    hit = 0;
    if (idx < *(u32 *)&D_0023BE14) {
        p = &gPlayers[idx];
        switch (test) {
        case 0:
            if (val & 0x80000000) {
                if ((val & 0xF) & (1 << p->kind)) {
                    hit = 1;
                }
            } else if (p->kind == val) {
                hit = 1;
            }
            break;
        case 1:
            if (val & 0x80000000) {
                if ((val & 0xFF) & (1 << p->character)) {
                    hit = 1;
                }
            } else if (p->character == val) {
                hit = 1;
            }
            break;
        case 2:
            if ((u8)p->motionGroup == val) {
                hit = 1;
            }
            break;
        case 6:
            if (is_session_offline() == 1) {
                if (p->status & 0x20) {
                    hit = 1;
                }
            } else if (p->status & 0x100) {
                hit = 1;
            }
            break;
        case 4:
            if ((u8)Char_IsOutOfGame(p, 0) == 0 && p->room == val) {
                hit = 1;
            }
            break;
        case 5:
            if (p->kind + 1 == gEventFlagOwners[val]) {
                hit = 1;
            }
            break;
        case 3:
            if (Char_IsOutOfGame(p, 0) != 0) {
                hit = 1;
            }
            if (val == 1 && hit == 0 && (p->status & 8)) {
                hit = 1;
            }
            break;
        case 7:
            if (is_session_offline() == 1 && p->isNpc != 0) {
                hit = 1;
            }
            break;
        }
    } else {
        hit = want ^ 1;
    }
    if (hit == want) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}

/* Scr_IfPlayerInRoom: room script command if player in room.
   Op 0x150: if character args[0] (4: ours) is (args[2] != 0) or isn't player args[1], and alive
   Both games. */
s32 Scr_IfPlayerInRoom(u32 *args) {
    s32 n = SCR_NEXT(args, 0);
    u16 id = SCR_NEXT(args, 1);
    s32 v = SCR_NEXT(args, 2);

    if (n == 4) {
        n = gGame.playerNo;
    }
    gScript.ifDepth[CUR]++;
    if (v != 0) {
        if ((u8)Char_IsOutOfGame(&gPlayers[n], 0) == 0 && id == gPlayers[n].room) {
            return 0;
        }
    } else {
        if ((u8)Char_IsOutOfGame(&gPlayers[n], 0) != 0 || id != gPlayers[n].room) {
            return 0;
        }
    }
    Script_SkipFalseIf();
    return 2;
}

/* Scr_EndIf: room script command end if.
   Op 0xE5: endif. It counts the depth up, not down; the skips only compare depths, so it does no
   harm.
   File 1 only. */
s32 Scr_EndIf(u32 *args) {
    gScript.ifDepth[CUR]++;
    return 0;
}

/* Op 0xE6: if bit args[0] of gGlobalFlags is args[1]
   Both games. */
s32 Scr_IfFlagB(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];
    u32 *w;

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        w = &gGlobalFlags[n >> 5];
        if (!(*w & (1 << (n & 0x1F)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        w = &gGlobalFlags[n >> 5];
        if (*w & (1 << (n & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Is event flag n set in flags? (The word is read into a local first: that is the original's
   operand order.)
   Both games. */
static inline u32 FlagTest(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}

/* Op 0xEC: if event flag args[0] is set and its gGlobalFlags bit clear, is args[1]
   Both games. */
s32 Scr_IfFlagAB(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        if (FlagTest(gEventFlags, n)) {
            if (FlagTest(gGlobalFlags, n)) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (FlagTest(gEventFlags, n) && !FlagTest(gGlobalFlags, n)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Scr_IfDifficulty: room script command if difficulty.
   Op 0xEE: if gGame.unkBA compares with (byte) args[0] by (byte) args[1]: ==, !=, >=, <=, >, <
   Both games. */
s32 Scr_IfDifficulty(u32 *args) {
    u8 v = *(u8 *)&args[0];
    u8 op = *(u8 *)&args[1];

    gScript.ifDepth[CUR]++;
    switch (op) {
    case 0:
        if (gGame.difficulty == v) {
            return 0;
        }
        break;
    case 1:
        if (gGame.difficulty != v) {
            return 0;
        }
        break;
    case 2:
        if (gGame.difficulty >= v) {
            return 0;
        }
        break;
    case 3:
        if (gGame.difficulty <= v) {
            return 0;
        }
        break;
    case 4:
        if (gGame.difficulty > v) {
            return 0;
        }
        break;
    case 5:
        if (gGame.difficulty < v) {
            return 0;
        }
        break;
    }
    Script_SkipFalseIf();
    return 2;
}

/* script_op_set_room_timer: room script command, set room timer.
   Op 0xF2.
   Both games; File 2 rooms keep 32 counters and the scenario block's table is at +0x30.
   Both games. */
s32 script_op_set_room_timer(s32 *args) {
    s32 a = SCR_NEXT(args, 0);
    s32 b = SCR_NEXT(args, 1);
    s32 v = SCR_NEXT(args, 2);

    if (v < 100) {
        gRoomCounters[a][b] = D_006E36D0[gGame.difficulty].v[v & 0xF];
    } else {
        gRoomCounters[a][b] = ((s32 *)(*(s32 *)(gOptions.script + VER(0x34, 0x30)) + (gGame.difficulty << 6)))[(v - 100)
                & 0xF];
    }
    return 0;
}

/* Scr_StartEvent: room script command start event.
   Op 0xD0: start job args[1] (kind args[0]) running the room's function with args[2..6],
   unless it runs.
   Both games. */
s32 Scr_StartEvent(u32 *args) {
    s32 p = 0;
    u8 slot;
    u8 kind;
    Job *j;
    s32 me;

    if (is_session_offline() == 1) {
        me = gGame.playerNo;
        if (me != 0) {
            if (me > 2) {
                return 0;
            }
            p = me;
        }
    }
    slot = *(u8 *)&args[1];
    j = &gJobs[p][slot];
    kind = *(u8 *)&args[0];
    if (j->active != 0) {
        return 0;
    }
    memset(j, 0, sizeof(Job));
    install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, kind,
            D_006D66F0[gOptions.scenario], gGame.playerNo);
    j->args[0] = args[2];
    j->args[1] = args[3];
    j->args[2] = args[4];
    j->args[3] = args[5];
    j->args[4] = args[6];
    return 0;
}

/* Scr_SetupEvent: room script command setup event.
   Op 0xD1.
   Both games. */
s32 Scr_SetupEvent(u32 *args) {
    u8 slot;
    u8 kind;
    Job *j;
    u32 p = 0;
    u32 me;

    if (is_session_offline() == 1) {
        me = gGame.playerNo;
        if (me != 0) {
            if (me > 2) {
                return 0;
            }
            p = me;
        }
    }
    slot = *(u8 *)&args[1];
    j = &gJobs[p][slot];
    kind = *(u8 *)&args[0];
    if (j->active != 0) {
        return 0;
    }
    memset(j, 0, sizeof(Job));
    if (p == 0) {
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, kind, D_006D67A0[kind],
                gGame.playerNo);
    } else {
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, kind, D_006D67D0[kind],
                gGame.playerNo);
    }
    j->args[0] = args[2];
    j->args[1] = args[3];
    j->args[2] = args[4];
    j->args[3] = args[5];
    j->args[4] = args[6];
    return 0;
}

/* script_op_set_strided_halfword_bank: room script command, set strided halfword bank.
   Op 0xF4.
   Both games. */
s32 script_op_set_strided_halfword_bank(s32 *args) {
    u32 b = args[1];

    gRoomState[args[0]][5] |= 1 << b;
    return 0;
}

/* Scr_FlagWordSet: room script command flag word set.
   Op 0x40: Flag word bits (gRoomState, column 0): set, clear, and set/clear telling the others.
   Both games. */
s32 Scr_FlagWordSet(s32 *args) {
#ifdef VERSION_F2_PAL
    FlagWord_Set(args[0], args[1], 0);
#else
    FlagWord_Set(args[0], *(s32 *)((s32)args + 4), 0);
#endif
    return 0;
}

/* Scr_FlagWordClear: room script command flag word clear.
   Op 0x41.
   Both games. */
s32 Scr_FlagWordClear(s32 *args) {
#ifdef VERSION_F2_PAL
    FlagWord_Clear(args[0], args[1], 0);
#else
    FlagWord_Clear(args[0], *(s32 *)((s32)args + 4), 0);
#endif
    return 0;
}

/* Scr_FlagWordSetTold: room script command flag word set told.
   Op 0x42.
   Both games. */
s32 Scr_FlagWordSetTold(s32 *args) {
#ifdef VERSION_F2_PAL
    FlagWord_SetTold(args[0], args[1], 0);
#else
    FlagWord_SetTold(args[0], *(s32 *)((s32)args + 4), 0);
#endif
    return 0;
}

/* Scr_FlagWordClearTold: room script command flag word clear told.
   Op 0x43.
   Both games. */
s32 Scr_FlagWordClearTold(s32 *args) {
#ifdef VERSION_F2_PAL
    FlagWord_ClearTold(args[0], args[1], 0);
#else
    FlagWord_ClearTold(args[0], *(s32 *)((s32)args + 4), 0);
#endif
    return 0;
}

#ifdef VERSION_F2
extern u16 D_0048AFB4[][6];
#endif
/* script_op_condition_strided_halfword: room script command, condition strided halfword.
   Op 0xB8: if flag word args[0]'s bit args[1] (column 0) is args[2]
   Both games. */
s32 script_op_condition_strided_halfword(u32 *args) {
    s32 row = SCR_NEXT(args, 0);
    s32 bit = SCR_NEXT(args, 1);
    s32 v = SCR_NEXT(args, 2);
    u16 *w;

    gScript.ifDepth[CUR]++;
    if (v != 0) {
#ifdef VERSION_F2
        w = &D_0048AFB4[row][0];
#else
        w = &gRoomState[row][0];
#endif
        if (!(*w & (1 << bit))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
#ifdef VERSION_F2
        w = &D_0048AFB4[row][0];
#else
        w = &gRoomState[row][0];
#endif
        if (*w & (1 << bit)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Scr_SetOption: room script command set option.
   Op 0x45: entry args[2] (of 8) of a table: args[1] (| 0x8000 with args[0]) and args[3].
   Both games. */
s32 Scr_SetOption(s32 *args) {
    s32 f = SCR_NEXT(args, 0);
    s32 a = SCR_NEXT(args, 1);
    u32 i = SCR_NEXT(args, 2);
    s32 w = SCR_NEXT(args, 3);
    u16 v;

    if (i >= 8) {
        return 0;
    }
    v = a;
    if (f != 0) {
        v |= 0x8000;
    }
    D_0048BF28[i] = v;
    D_0048BF18[i] = w;
    return 0;
}

/* script_op_queue_actor_type_control: room script command, queue actor type control.
   Op 0x68: For the players playing character args[0]: their 3-byte state in the scene (0x280) = {0,
   args[1], args[2]}; when that's us, a flag for the script.
   File 1 only. */
s32 script_op_queue_actor_type_control(u32 *args) {
    u8 kind;
    u8 me;
    s32 i;
    u8 b;
    u8 c;
    DrawObjFull *p;
    u8 *s;

    kind = args[0];
    b = args[1];
    c = args[2];
    me = gGame.playerNo;

    for (i = 0; i < 4; i++) {
#ifdef VERSION_F1_PAL
    /* SLES_515.89 indexes the players each time, as File 2 does, where the Japanese disc keeps a pointer. */
        if (kind == gPlayers[i].character) {
            s = (u8 *)D_0048AC10 + i * 3;
            s[0x280] = 0;
            s[0x281] = b;
            s[0x282] = c;
            if (me == gPlayers[i].kind) {
#else
        p = &gPlayers[i];
        if (kind == p->character) {
            s = (u8 *)D_0048AC10 + i * 3;
            s[0x280] = 0;
            s[0x281] = b;
            s[0x282] = c;
            if (me == p->kind) {
#endif
                gScript.unkE0 = 1;
            }
        }
    }
    return 0;
}

/* script_op_add_resource_to_type7_actor: room script command, add resource to type 7 actor.
   Gives the player playing character 7 (if she has item 0x19D) args[1] of item args[0]
   (0x12C-0x12E), up to 3 in all (op 0x173).
   File 1 only. */
s32 script_op_add_resource_to_type7_actor(u32 *args) {
    s32 n = 0;
    u8 has = 0;
    s32 count = args[1];
    s32 who = -1;
    u16 id = args[0];
    DrawObjFull *p;
    s32 i;
    s32 k;
    ItemSlot *e;
    u16 it;
    u8 slot;

    if (count == 0) {
        return 0;
    }
    if (!(id >= 0x12C && id <= 0x12E)) {
        return 0;
    }
    for (p = gPlayers, i = 0; i < *(s32 *)&D_0023BE14; i++, p++) {
        if (p->active != 0 && p->character == 7) {
            who = i;
            for (k = 0; k < 32; k++) {
                if ((slot = p->extraItems[k]) != 0) {
                    it = gRoomItems[slot].itemId;
                    if (it == 0x19D) {
                        has = 1;
                    } else if (id == it) {
                        n++;
                    }
                }
            }
            break;
        }
    }
    if (who < 0 || has == 0 || n >= 3) {
        return 0;
    }
    /* match: the conditional expression keeps the loop start out of the branch delay slot. */
    count = count + n > 3 ? 3 - n : count;
    for (k = 0; k < count; k++) {
        e = ItemSlot_NewOwned(who, id, 1);
        if (e == NULL) {
            return 0;
        }
        Char_AddExtraItem(p, e->index);
    }
    return 0;
}

/* script_op_insert_object_halfword_pair: room script command, insert object halfword pair.
   Op 0x85.
   Both games. */
s32 script_op_insert_object_halfword_pair(u32 *args) {
    s32 room = SCR_NEXT(args, 0);
    s32 i;
    u16 a = SCR_NEXT(args, 1);
    u16 b = SCR_NEXT(args, 2);

    for (i = 0; i < 4; i++) {
        if (D_0048A010[room][i].a == 0xFFFF && D_0048A010[room][i].b == 0xFFFF) {
            D_0048A010[room][i].a = a;
            D_0048A010[room][i].b = b;
            break;
        }
    }
    return 0;
}

/* Op 0x6B.
   Both games. */
s32 script_op_raise_global_request_4bae30(u32 *args) {
    gGame.unk60 = 1;
    return 0;
}

/* Op 0x82.
   Both games. */
s32 script_op_object_action_adapter_6844c0(u32 *args) {
    u32 id = args[0];

    if (id >= 200) {
        id = gRoomNpcIds[id] + 200;
    }
    func_00652820(id);
    return 0;
}

/* script_op_object_position_adapter: room script command, object position adapter.
   Op 0x89: A sound at (args[2..4]).
   Both games. */
s32 script_op_object_position_adapter(u32 *args) {
#ifdef VERSION_F2_PAL
    s32 id = (u16)SCR_NEXT(args, 0);
    f32 pos[3];
    s32 a;
    u16 h;

    if (id >= 200) {
        id = (u16)(gRoomNpcIds[id] + 200);
    }
    a = SCR_NEXT(args, 1);
    pos[0] = (s32)SCR_NEXT(args, 2);
    pos[1] = (s32)SCR_NEXT(args, 3);
    pos[2] = (s32)SCR_NEXT(args, 4);
    h = SCR_NEXT(args, 5);
    set_inactive_auxiliary_descriptor_room_position_and_heading(id, a, pos, h);
#else
    s32 id = *(u16 *)args;
    f32 pos[3];
    s32 a;

    if (id >= 200) {
        id = (u16)(gRoomNpcIds[id] + 200);
    }
    a = args[1];
    pos[0] = (s32)args[2];
    pos[1] = (s32)args[3];
    pos[2] = (s32)args[4];
    set_inactive_auxiliary_descriptor_room_position_and_heading(id, a, pos, args[5]);
#endif
    return 0;
}

/* script_op_object_flags_40000000: room script command, object flags 40000000.
   Op 0x8A.
   Both games. */
s32 script_op_object_flags_40000000(u16 *args) {
    s32 id = args[0];

    if (id >= 200) {
        id = (u16)(gRoomNpcIds[id] + 200);
    }
    Npc_FindRecord(id, *(s32 *)((s32)args + 4), 0x40000000);
    return 0;
}

/* script_op_object_flags_40000008: room script command, object flags 40000008.
   Op 0x8B.
   Both games. */
s32 script_op_object_flags_40000008(u32 *args) {
    s32 id = *(u16 *)args;

    if (id >= 200) {
        id = (u16)(gRoomNpcIds[id] + 200);
    }
    Npc_FindRecord(id, -1, 0x40000008);
    return 0;
}

/* script_op_object_flags_select_high_bit: room script command, object flags select high bit.
   Op 0x8C.
   Both games. */
s32 script_op_object_flags_select_high_bit(u32 *args) {
    s32 id = *(u16 *)args;

    if (id >= 200) {
        id = (u16)(gRoomNpcIds[id] + 200);
    }
    Npc_FindRecord(id, -1, (args[1] != 0 ? 0x80000000 : 0x40000000) | 0x10);
    return 0;
}

/* Op 0x83.
   File 1 only. */
s32 script_op_store_indexed_byte_4b9da0(u32 *args) {
    D_0048AF30[args[0]] = args[1];
    return 0;
}

/* Op 0x110: Script variable args[0] (0-3, at 0xC8) = args[1]
   Both games. */
s32 Scr_SetVar(u32 *args) {
    s32 i = args[0];

    if ((u32)i > VER(3, 7)) {
        return 0;
    }
    (&gScript.unkC8)[i] = args[1];
    return 0;
}

/* Op 0x114.
   Both games. */
s32 Scr_ClearVars(u32 *args) {
    s32 i;

#ifdef VERSION_F2_PAL
    for (i = 0; i < 8; i++) {
#else
    for (i = VER(3, 7); i >= 0; i--) {
#endif
        (&gScript.unkC8)[i] = 0;
    }
    return 0;
}

/* Scr_TimerOn: room script command timer on.
   Op 0x120.
   Both games. */
s32 Scr_TimerOn(u32 *args) {
    set_or_clear_auxiliary_spk_bit(args[0], 1);
    return 0;
}

/* Scr_TimerOff: room script command timer off.
   Op 0x121.
   Both games. */
s32 Scr_TimerOff(u32 *args) {
    set_or_clear_auxiliary_spk_bit(args[0], 0);
    return 0;
}

/* script_op_change_global_byte: room script command, change global byte.
   Op 0x122: Byte 0x295 = args[0]; when it changes, byte 0x294 = 0xFF.
   Both games. */
s32 script_op_change_global_byte(u32 *args) {
    if (D_0048AEA4.unk1 != args[0]) {
        D_0048AEA4.unk1 = args[0];
        D_0048AEA4.unk0 = 0xFF;
    }
    return 0;
}

/* Op 0x4A: The zones of kind 0 and 2 with id args[0]: flag 0x73 (kind 0) or 0x72 (kind 2) set and
   0x74 = args[1] << 12 | args[2].
   Both games. */
s32 func_0065C570(u32 *args) {
    Zone *z;
    s32 id = SCR_NEXT(args, 0);
    s32 a = SCR_NEXT(args, 1);
    s32 b = SCR_NEXT(args, 2);

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (z = gZoneList; z != NULL; z = z->next) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk73 = 1;
#ifdef VERSION_F2
                FIELD(z, u16, 0x6A) = (a << 12) | b;
#else
                *(u16 *)&z->unk74 = (a << 12) | b;
#endif
            }
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk72 = 1;
#ifdef VERSION_F2
                FIELD(z, u16, 0x6A) = (a << 12) | b;
#else
                *(u16 *)&z->unk74 = (a << 12) | b;
#endif
            }
        }
    }
    return 0;
}

/* Scr_SetDoorLock: room script command set door lock.
   Op 0x5F: The zones of kind 0 and 2 with id args[0]: 0x68 (unk5A[7]) = args[1].
   Both games. */
s32 Scr_SetDoorLock(u32 *args) {
    Zone *z;
    s32 id = args[0];
    u16 v = args[1];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk5A[7] = v;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk5A[7] = v;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Scr_SetActorState: room script command set actor state.
   Op 0xB5: The zones of kind 0 with id args[0], and of kind 2 (when unk50 is set): unk71 = args[1],
   and commit_admitted_scene_program_terminal_first_segment_matrix_candidate on their id.
   Both games. */
s32 Scr_SetActorState(u32 *args) {
    Zone *z;
    s32 id;
    u8 v;

    id = args[0];
    v = *(u8 *)&args[1];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk71 = v;
                commit_admitted_scene_program_terminal_first_segment_matrix_candidate(*(u8 *)&z->u.id);
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk71 = v;
                if (*(s32 *)&z->unk50 != 0) {
                    commit_admitted_scene_program_terminal_first_segment_matrix_candidate(*(u8 *)&z->u.id);
                }
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_14_f2.c. */
/* script_op_random_filtered_type_five: room script command, random filtered type five.
   Op 0x135: The kind-5 zone with id args[0] armed with one of args[1..4] (picked at random by the
   difficulty's table): none when it's -1, already among the scene's (up to 8) or meant for
   another character (high half: 8 any).
   File 1 only. */
s32 script_op_random_filtered_type_five(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 c[4];
    s32 *e;
    s32 i;
    u32 k;

    c[0] = args[1];
    c[1] = args[2];
    c[2] = args[3];
    c[3] = args[4];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    if (is_locally_controlled_actor(&gPlayers[gGame.playerNo]) == 0) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id != id) {
                z = z->next;
            } else {
                if (D_0048AEA9[0] >= 8) {
                    return 0;
                }
                e = &c[D_006E3860[gGameDifficulty[0]][random_number(2) & 3]];
                if (*e == -1) {
                    return 0;
                }
                for (i = 0; i < D_0048AEA9[0]; i++) {
                    if (((SceneArmed *)D_0048AC10)->ids[i] == *(u16 *)e) {
                        return 0;
                    }
                }
                k = (*e & 0xFFFF0000) >> 16;
                if (k != 8 && k != gPlayers[gGame.playerNo].character) {
                    return 0;
                }
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk32--;
                z->unk52 = *(u16 *)e | 0x4000;
                return 0;
            }
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* script_op_restart_type_five_three: room script command, restart type five three.
   Op 0x131: The kind-5 zones with id args[0]: armed (unk3C) with args[1..3].
   File 1 only. */
s32 script_op_restart_type_five_three(u32 *args) {
    Zone *z;
    s32 id;
    u16 b;
    u16 a;
    u16 c;

    id = args[0];
    a = args[1];
    b = args[2];
    c = args[3];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk32--;
                z->unk50 = a;
                z->unk52 = b;
                z->unk54 = c;
                create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(z);
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Op 0x136: The kind-5 zones with id args[0]: armed (unk3C) with args[1], byte 0x6E set.
   Both games. */
s32 script_op_restart_type_five_with_byte6e(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;

    id = args[0];
    v = args[1];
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
                ((u8 *)&z->unk6C)[2] = 1;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Scr_SetExamine: room script command set examine.
   Op 0x55: The kind-5 zones with id args[0]: armed (unk3C) afresh, with args[1] and args[2].
   Both games. */
s32 Scr_SetExamine(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;
    s16 w;

    id = SCR_NEXT(args, 0);
    v = SCR_NEXT(args, 1);
    w = SCR_NEXT(args, 2);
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
#ifdef VERSION_F2
                FIELD(z, s16, 0x68) = w;
                z->unk6A = 0;
#else
                z->unk6A = w;
                *(s16 *)&z->unk6C = 0;
#endif
                z->unk74 = -1;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* script_op_set_type_five_indexed_halfword: room script command, set type five indexed halfword.
   Op 0x130: The kind-5 zones with id args[0]: armed (unk3C), with args[1] for its slot args[2] & 7.
   Both games. */
s32 script_op_set_type_five_indexed_halfword(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;
    s32 slot;

    id = SCR_NEXT(args, 0);
    v = SCR_NEXT(args, 1);
    slot = SCR_NEXT(args, 2);
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                slot &= 7;
                z->on = 1;
                z->unk50 = v;
#ifdef VERSION_F2
                FIELD(z, u8, 0x6D) |= 1 << slot;
                *(u16 *)((u8 *)z + slot * 2 + 0x58) = v;
#else
                z->unk59 |= 1 << slot;
                z->unk5A[slot] = v;
#endif
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Scr_PlaceNpc: room script command place NPC.
   Op 0x88: The NPC of model args[0] placed at (args[1..3]).
   Both games. */
s32 Scr_PlaceNpc(u32 *args) {
    u32 id = SCR_NEXT(args, 0);
#ifdef VERSION_F2_PAL
    u32 a1, a2, a3;

    if (id >= 200) {
        id = gRoomNpcIds[id] + 200;
    }
    a1 = SCR_NEXT(args, 1);
    a2 = SCR_NEXT(args, 2);
    a3 = SCR_NEXT(args, 3);
    Npc_PlaceModel(id, a1, a2, a3);
#else
    if (id >= 200) {
        id = gRoomNpcIds[id] + 200;
    }
    Npc_PlaceModel(id, args[1], args[2], args[3]);
#endif
    return 0;
}

#ifdef VERSION_F2
extern u32 D_0048BFA0[];
#endif
/* Scr_SetEnemyGroupGone: room script command set enemy group gone.
   Op 0x164: Enemy group args[0] gone (its bit in D_0048BBC0).
   Both games. */
s32 Scr_SetEnemyGroupGone(u32 *args) {
    u32 n = args[0];

#ifdef VERSION_F2
    D_0048BFA0[n >> 5] |= 1 << (n & 0x1F);
#else
    D_0048BBC0[n >> 5] |= 1 << (n & 0x1F);
#endif
    return 0;
}

/* Op 0x166.
   File 1 only. */
s32 script_op_three_byte_adapter_5a8f40(u32 *args) {
    set_first_matching_record2e_and_emit(args[0], args[1], args[2]);
    return 0;
}

/* Scr_IfAllPlayersInRoom: room script command if all players in room.
   Op 0x151: if every player still in the game is in room args[0] (args[1] 1) / none is (args[1] 0);
   false when nobody is left
   Both games. */
s32 Scr_IfAllPlayersInRoom(u32 *args) {
    s32 n = 0;
    u16 room = args[0];
    s32 v = args[1];
    s32 i;
    DrawObjFull *p;

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        for (i = 0; i < *(s32 *)&D_0023BE14; i++) {
            p = &gPlayers[i];
            if (Char_IsOutOfGame(p, 0) == 0) {
                if (room != p->room) {
                    Script_SkipFalseIf();
                    return 2;
                }
                n++;
            }
        }
    } else {
        for (i = 0; i < *(s32 *)&D_0023BE14; i++) {
            p = &gPlayers[i];
            if (Char_IsOutOfGame(p, 0) == 0) {
                if (room == p->room) {
                    Script_SkipFalseIf();
                    return 2;
                }
                n++;
            }
        }
    }
    if (n == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* script_op_condition_selected_actor_room: room script command, condition selected actor room.
   Op 0x158: if we are the player in this room is args[0]
   File 1 only. */
s32 script_op_condition_selected_actor_room(u32 *args) {
    s32 v = args[0];

    gScript.ifDepth[CUR]++;
    if (v != 0) {
        if (gGame.playerNo != get_first_room_owner(gOptions.room)) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (gGame.playerNo == get_first_room_owner(gOptions.room)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* script_op_condition_session_mode_zero: room script command, condition session mode zero.
   Op 0x180: if is_session_offline (the talk state) is 1 (args[0] 0) or 0 (args[0] 1)
   Both games. */
s32 script_op_condition_session_mode_zero(u32 *args) {
    s32 r;

    gScript.ifDepth[CUR]++;
    r = 2;
    switch (args[0]) {
    case 0:
        if (is_session_offline() == 1) {
            r = 0;
        }
        break;
    case 1:
        if (is_session_offline() == 0) {
            r = 0;
        }
        break;
    }
    if (r != 0) {
        Script_SkipFalseIf();
    }
    return r;
}

/* script_op_file1_return_only: room script command, file 1 return only.
   Op 0x190: 0x190 (does nothing in the release)
   File 1 only. */
s32 script_op_file1_return_only(u32 *args) {
    func_001B2C70();
    return 0;
}

/* Op 0x191: (does nothing in the release either)
   File 1 only. */
s32 script_op_call_1b3c40(u32 *args) {
    func_001B2C80();
    return 0;
}

/* Op 0xA2: resets gScriptGlobalMask to -1 (as lights.c does on some frames) */
/* script_op_set_global_mask_all: room script command, set global mask all.
   likely: rsSofdecStop (low; automodellista exact match of a single store)
   Both games. */
s32 script_op_set_global_mask_all(u32 *args) {
    gScriptGlobalMask[0] = -1;
    return 0;
}

/* Scr_PlayMusic: room script command play music.
   Op 0x70: plays music args[0]
   Both games. */
s32 Scr_PlayMusic(u32 *args) {
    request_stream_or_prior_transition(0, args[0], 0);
    return 0;
}

/* Scr_HideRoomPart: room script command hide room part.
   Op 0xB1: hides the room part of model args[0]
   File 1 only. */
s32 Scr_HideRoomPart(u32 *args) {
    D_00470090[0x8A0 + resolve_resource_byte_id_table32(*(u8 *)args)] |= 0x80;
    return 0;
}

/* Draws picture pic of D_006E3610 at column col (D_006E35F0), opaque white.
   Both games. */
void emit_table_selected_timer_digit(s8 col, s8 pic) {
    PicRects t;
    SpriteQuad q;

    t = D_006E3610;
    q.x = D_006E35F0[col];
    q.y = 0x18;
    q.w = t.r[pic].w;
    q.h = t.r[pic].h;
    q.color = -1;
    q.u0 = t.r[pic].u;
    q.v0 = t.r[pic].v;
    q.u1 = q.u0 + q.w;
    q.v1 = q.v0 + q.h;
    Sprite2D_DrawTexRectScreen(&q);
}

/* script_op_condition_mapped_resource_type: room script command, condition mapped resource type.
   Op 0xC2.
   File 1 only. */
s32 script_op_condition_mapped_resource_type(u32 *args) {
    s32 i = (s8)args[0];
    s8 a = args[1];
    s8 k;

    gScript.ifDepth[CUR]++;
    k = D_003967B0[i][3];
    if (k < 0) {
        Script_SkipFalseIf();
        return 2;
    }
    if (a != gRoomObjects[k].state || (gRoomObjects[k].flags & 2)) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Scr_ResetExamine: room script command reset examine.
   Op 0x56: the doors' zones (kind 5) of switch args[0] are set off (reset_collision_proxy_type_five_contact_status_fields_candidate).
   Both games. */
s32 Scr_ResetExamine(u32 *args) {
    Zone *z;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Scr_ClearSceneSlots: room script command clear scene slots.
   Op 0x6A: clears the four entries at D_0048AC10 + 0x280.
   File 1 only. */
s32 Scr_ClearSceneSlots(u32 *args) {
    u32 i;

    for (i = 0; i < 4; i++) {
        ((SceneSlots *)D_0048AC10)->e[i][0] = 0xFF;
    }
    return 0;
}
