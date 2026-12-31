/* FILE 2 ONLY | game > scripts > scripts_16_f2.c */
/* Scripts. */

#include "common.h"
#include "script_args.h"
#include "thing.h"
#include "object.h"

typedef struct ResNode {
    u8 pad0[0x28];
    struct ResNode *next;
    u8 pad2C[4];
    u8 kind;
    u8 pad31[0xF];
    s32 recIdx;
    s16 mode;
    u16 a;
    u16 b;
    u16 c;
} ResNode;

typedef struct {
    u8 pad0[3];
    s8 live;
    u16 key;
    u8 pad6[0x36];
} ResRecord;

extern s16 gFreeZoneCount;
extern ResNode *gZoneList;
extern ResRecord gRoomItems[];

/* A character's start position: whole-unit coordinates and heading. */
typedef struct {
    s32 x;              /* 0x00 */
    s32 z;              /* 0x04 */
    s16 yaw;            /* 0x08 */
    u8 padA[0x14 - 0xA];
    s32 y;              /* 0x14 */
    u8 pad18[0x20 - 0x18];
} SpawnPoint;

extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern u8 D_0048BF50[];
extern u8 D_4900F0[][3];    /* per player: 0 until it is placed, args[4], its start point */
extern SpawnPoint D_48EC70[];
void restore_actor_saved_transform(DrawObjFull *t);

typedef struct {
    f32 rot[3];
    f32 off[3];
} MatrixAdjust;

extern u8 D_00470090[];

u8 resolve_resource_byte_id_table32(u8 model);
/* match: the original caller leaves the table and the index in a1 and a2 for flmatInit, so they are passed on. */
void flmatInit();
void flvecApplyMat33(void *vertex_out, const void *vertex_in, const void *lpmat);
void flmatRotXYZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatMul33_2(void *lpsrc1andres, const void *lpsrc2);
void flmatCopy33(void *lpdst, const void *lpsrc);

typedef struct {
    s8 used;
    u8 pad1;
    u8 id;
    u8 slot;
    u8 pad4[0x16 - 4];
    u8 x;
    u8 y;
    u8 pad18[0x40 - 0x18];
} GridObjectSlot;

extern GridObjectSlot gRoomObjects[];
extern u8 gRoomGrid[16];
#undef D_0039721C
#define D_0039721C ((s16 *)(((u8 *)&gRoomGrid) + 0xC))
#undef D_0039721E
#define D_0039721E ((s16 *)(((u8 *)&gRoomGrid) + 0xE))

void publish_room_grid_object_center(u8 slot);

extern s32 gScriptIfDepth[];
extern u8 D_0048BF51[];
extern u32 gScriptCounters[];
void Script_SkipFalseIf();

MatrixAdjust D_006E3530[8] = {
    {{0.0f, -2.792527f, 0.0f}, {0.0f, 0.0f, 0.0f}},
    {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 23.51646f}},
    {{0.8f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
    {{0.0f, -1.708981f, 0.0f}, {0.0f, 0.0f, 0.0f}},
    {{-0.087266f, 0.0f, 1.570796f}, {-30.0f, -25.0f, 0.0f}},
    {{0.0f, -0.191986f, 0.0f}, {0.0f, -258.8f, 0.0f}},
    {{0.0f, 0.0f, 0.113446f}, {0.0f, -77.0f, 115.5f}},
    {{3.612832f, 0.0f, 0.0f}, {0.0f, -77.0f, 115.5f}},
};

/* match: passing both values through parameters keeps the compiler's operand order of the equality tests.
   File 2 only. */
static inline s32 Equal(u32 a, u32 b) {
    return a == b;
}

/* An enemy as the hit-reaction code sees it. */
typedef struct HitThing {
    s8 active;              /* 0x000 */
    s8 visible;             /* 0x001 */
    u8 type;                /* 0x002 */
    u8 pad3;
    u8 unk4;                /* 0x004: 6 and 9 are the two kinds with their own reaction */
    u8 pad5[3];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 pad0C[0x38 - 0xC];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x115 - 0x94];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *held;             /* 0x11C: the object it is holding or held by */
    u8 pad120[0x138 - 0x120];
    s32 unk138;             /* 0x138 */
    u8 pad13C[4];
    u8 unk140;              /* 0x140: how it was hit: 1 or 2 count as a hard hit */
    u8 handler;             /* 0x141: its entry in gHitEffects */
    u8 pad142;
    u8 unk143;              /* 0x143: bit 4 raises the alarm */
    u8 pad144[0x544 - 0x144];
    s16 hp;                 /* 0x544 */
    u8 pad546[0xB1E - 0x546];
    u8 unkB1E;              /* 0xB1E: 1 hit by the held object, 6 hit */
    u8 behind;              /* 0xB1F: the held object is behind it */
    u8 padB20[0xB24 - 0xB20];
    struct HitThing *unkB24;    /* 0xB24: the one that hit it */
    u8 padB28[0xB98 - 0xB28];
    u8 set;                 /* 0xB98: its entry in gEnemySets */
    u8 padB99[2];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[2];
    u8 unkB9E;              /* 0xB9E */
    u8 padB9F[0xBA3 - 0xB9F];
    u8 unkBA3;              /* 0xBA3 */
    u8 padBA4[0xBE8 - 0xBA4];
    u8 lastAct[2];          /* 0xBE8: action and step before this update */
    u8 padBEA[0xCEF - 0xBEA];
    u8 unkCEF;              /* 0xCEF */
    u8 padCF0[0xD1C - 0xCF0];
    u8 slots[0x10];         /* 0xD1C */
} HitThing;

extern void (*gHitEffects[])(HitThing *t, u8 a);
extern u8 gOptionsHalfRate[];

/* The standing ready-weapon action of a player: takes the weapon out, starts the aim, the fire or the reload
   from the buttons, and counts down the repeat delay. Returns 1 when it started another action. */

/* A key of a move: the offset it reaches and the frame it is reached at (a negative frame ends the list). */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
typedef struct {
    u8 pad0[0x74];
    SlotTask *children[2]; /* 0x74 */
    u8 pad7C;
    u8 done;                /* 0x7D: how many of its children have finished */
} SlotOwner;

struct SlotTask {
    u8 pad0[4];
    u8 moveIndex;           /* 0x04: its entry in D_0023B320 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;                /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames into the current key pair */
    s16 key;                /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;              /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    SlotOwner *owner;      /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];           /* 0x30: the slot's matrix when it started; moved along x */
    u8 pad70[0x10];
    f32 angle;              /* 0x80: (the yaw task) its angle in degrees */
    f32 angleStep;          /* 0x84: degrees per frame */
};
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void request_bank2_sound_remapped(f32 *pos, s32 a);
extern u8 gOptionsHalfRate[];

/* The first time a player enters one of the listed room pairs, raises its event flag and starts the scene's matrix
   curve task and sound; returns the kind it started (2 when the pair was already done, 0 when it is not listed). */

/* A 4x4 matrix copied as one block. */
typedef struct {
    f32 m[16];
} Pose16;

/* match: the sum as a call keeps the matrix height as the first operand.
   File 2 only. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

extern MoveKey *D_0024A3A4;         /* the fixed lift keys */

extern MoveKey *D_0024A3AC;         /* the fixed lift keys */

extern MoveKey *D_0024A3B8;         /* the fixed lift keys */

/* Script command: finds the live kind 0x80 node with the given key and sets its mode to 1 with three values;
   returns 0.
   File 2 only. */
s32 func_0066D4F0(u16 *args) {
    ResRecord *rec;
    u16 a;
    u16 b;
    u16 c;
    ResNode *n;
    u16 key;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    a = args[2];
    b = args[4];
    c = args[6];
    key = args[0];
    n = gZoneList;
    while (n != NULL) {
        rec = &gRoomItems[n->recIdx];
        if (n->kind == 0x80 && rec->key == key && rec->live != 0) {
            n->mode = 1;
            n->a = a;
            n->b = b;
            n->c = c;
            break;
        }
        n = n->next;
    }
    return 0;
}

/* Script command: finds the live kind 0x80 node with the given key and sets its mode to 2 with three values;
   returns 0.
   File 2 only. */
s32 func_0066D590(u16 *args) {
    ResRecord *rec;
    u16 a;
    u16 b;
    u16 c;
    ResNode *n;
    u16 key;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    a = args[2];
    b = args[4];
    c = args[6];
    key = args[0];
    n = gZoneList;
    while (n != NULL) {
        rec = &gRoomItems[n->recIdx];
        if (n->kind == 0x80 && rec->key == key && rec->live != 0) {
            n->mode = 2;
            n->a = a;
            n->b = b;
            n->c = c;
            break;
        }
        n = n->next;
    }
    return 0;
}

/* Script command: books start point args[8] for player args[0] (4: ours). args[4] 0xF0 puts the player there at once,
   0xF1 back where its action started. Returns 0.
   File 2 only. */
s32 func_0066E800(u8 *args) {
    u8 who;
    u8 a;
    u8 b;
    DrawObjFull *t;

#ifdef VERSION_F2_PAL
    { u32 *p = (u32 *)args; who = SCR_NEXT(p, 0); a = SCR_NEXT(p, 1); b = SCR_NEXT(p, 2); }
#else
    who = args[0];
    a = args[4];
    b = args[8];
#endif

    if (who == 4) {
        who = gGamePlayerNo[0];
    }
    t = &gPlayers[who];
    switch (a) {
    case 0xF0:
        t->standPos[0] = D_48EC70[b].x;
        t->standPos[1] = D_48EC70[b].y;
        t->standPos[2] = D_48EC70[b].z;
        t->standHeading = D_48EC70[b].yaw;
    case 0xF1:
        restore_actor_saved_transform(t);
        break;
    default:
        D_4900F0[who][0] = 0;
        D_4900F0[who][1] = a;
        D_4900F0[who][2] = b;
        break;
    }
    if (t->kind == gGamePlayerNo[0]) {
        D_0048BF50[0] = 1;
    }
    return 0;
}

/* Script command: books start point args[8] for player args[0] (4: ours). args[4] 0xF0 puts the player there at once,
   0xF1 back where its action started. Also asks for reaction args[0xC]. Returns 0.
   File 2 only. */
s32 func_0066E9B0(u8 *args) {
    s32 who;
    u8 a;
    u8 b;
    u8 mode;
    DrawObjFull *t;

#ifdef VERSION_F2_PAL
    { u32 *p = (u32 *)args; who = (u8)SCR_NEXT(p, 0); a = SCR_NEXT(p, 1); b = SCR_NEXT(p, 2); mode = SCR_NEXT(p, 3); }
#else
    who = args[0];
    a = args[4];
    b = args[8];
    mode = args[0xC];
#endif
    if (who == 4) {
        who = gGamePlayerNo[0];
    }
    t = &gPlayers[who];
    t->reactionPending = 1;
    t->reaction = mode;
    switch (a) {
    case 0xF0:
        t->standPos[0] = D_48EC70[b].x;
        t->standPos[1] = D_48EC70[b].y;
        t->standPos[2] = D_48EC70[b].z;
        t->standHeading = D_48EC70[b].yaw;
    case 0xF1:
        restore_actor_saved_transform(t);
        break;
    default:
        D_4900F0[who][0] = 0;
        D_4900F0[who][1] = a;
        D_4900F0[who][2] = b;
        break;
    }
    if (t->kind == gGamePlayerNo[0]) {
        D_0048BF50[0] = 1;
    }
    return 0;
}

/* script_op_adjust_actor_matrix: room script command, adjust actor matrix.
   Script op: turns the mapped actor's matrix by a table entry and shifts it by the entry's offset.
   File 2 only. */
s32 script_op_adjust_actor_matrix(u8 *args) {
    f32 shift[3] = {0.0f, 0.0f, 0.0f};
    f32 rot[16];
    MatrixAdjust *adjust;
    f32 *actorMat;
    s32 index;

    actorMat = (f32 *)(D_00470090 + (resolve_resource_byte_id_table32(args[0]) << 6) + 0xB20);
    index = *(s32 *)(args + 4);
    adjust = &D_006E3530[index];
    flmatInit(rot, D_006E3530, index);
    flvecApplyMat33(shift, adjust->off, actorMat);
    flmatRotXYZ33(rot, adjust->rot[0], adjust->rot[1], adjust->rot[2]);
    flmatMul33_2(rot, actorMat);
    flmatCopy33((Mat44 *)actorMat, (Mat44 *)rot);
    actorMat[12] += shift[0];
    actorMat[13] += shift[1];
    actorMat[14] += shift[2];
    return 0;
}

/* Script op: moves the grid object with the given id to a cell inside the room and republishes its center.
   File 2 only. */
s32 script_op_set_grid_object_pos(u32 *args) {
    s16 i;
    u8 x;
    GridObjectSlot *obj;
    u8 id;
    u8 y;

    x = args[1];
    y = args[2];
    id = args[0];
    if (id < 0 || id >= 0x10) {
        return 0;
    }
    if (x < 0 || x >= D_0039721C[0]) {
        return 0;
    }
    if (y < 0 || y >= D_0039721E[0]) {
        return 0;
    }
    obj = gRoomObjects;
    for (i = 0; i < 16; i++, obj++) {
        if (obj->used != 0 && obj->id == id) {
            obj->x = x;
            obj->y = y;
            publish_room_grid_object_center(obj->slot);
            break;
        }
    }
    return 0;
}

/* script_op_condition_counter_four_unsigned_compare: room script command, condition counter four unsigned compare.
   Script condition: compares one of eight counters with a value (by the mode word: equal, different, below, above, at
   most or at least) and skips the false branch when the test holds.
   File 2 only. */
s32 script_op_condition_counter_four_unsigned_compare(u32 *args) {
    u32 value = args[1];
    u32 mode = args[2];
    u32 counter = args[0];

    if (counter > 7) {
        return 0;
    }
    gScriptIfDepth[D_0048BF51[0]]++;
    switch (mode) {
    case 0:
        if (!Equal(gScriptCounters[counter], value)) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 1:
        if (Equal(gScriptCounters[counter], value)) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 2:
        if (gScriptCounters[counter] < value) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 3:
        if (value < gScriptCounters[counter]) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 4:
        if (gScriptCounters[counter] <= value) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 5:
        if (gScriptCounters[counter] >= value) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    }
    return 0;
}

#pragma push
#pragma opt_loop_invariants off
/* File 2 only. */
void func_006E50E0(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        request_bank2_sound_remapped(NULL, 1);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0024A3A4[t->key];
            y = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            y += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = Raised(((f32 *)(base + (t->slot << 6)))[0xB54 / 4], y);
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop

#pragma push
#pragma opt_loop_invariants off
/* File 2 only. */
void func_006E5550(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        request_bank2_sound_remapped(NULL, 4);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0024A3AC[t->key];
            y = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            y += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = Raised(((f32 *)(base + (t->slot << 6)))[0xB54 / 4], y);
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop

#pragma push
#pragma opt_loop_invariants off
/* File 2 only. */
void func_006E5C40(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        request_bank2_sound_remapped(NULL, 1);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0024A3B8[t->key];
            y = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            y += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = Raised(((f32 *)(base + (t->slot << 6)))[0xB54 / 4], y);
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop
