/* FILE 2 ONLY | game > player > player_39_f2.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#include "object.h"
#include "job.h"

#ifdef NON_MATCHING
s8 tick_actor_animation_tracks_candidate(void *a, f32 speed);
void activate_actor_animation_track_banks(void *a);
#endif
#ifdef NON_MATCHING

/* An auxiliary actor (File 2 layout), named by offset. */
typedef struct AuxActor {
    s8 active; /* 0x000 */
    u8 pad001[0x2 - 0x1];
    s8 type; /* 0x002 */
    u8 kind; /* 0x003 */
    u8 unk4; /* 0x004 */
    u8 pad005[0x14 - 0x5];
    void *unk14; /* 0x014 */
    void *unk18; /* 0x018 */
    u8 pad01C[0x34 - 0x1C];
    u8 *model; /* 0x034 */
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x90 - 0x44];
    s16 rot[3]; /* 0x090 */
    u8 pad096[0xB4 - 0x96];
    f32 scale[3]; /* 0x0B4 */
    u8 pad0C0[0xD8 - 0xC0];
    f32 unkD8[6]; /* 0x0D8 */
    f32 unkF0; /* 0x0F0 */
    u8 flags[0x1A8 - 0xF4]; /* 0x0F4 */
    s32 unk1A8; /* 0x1A8 */
    f32 unk1AC[4]; /* 0x1AC */
    f32 unk1BC[4]; /* 0x1BC */
    u8 pad1CC[0x1D8 - 0x1CC];
    s32 unk1D8; /* 0x1D8 */
    void *unk1DC; /* 0x1DC */
    u8 pad1E0[0x1E2 - 0x1E0];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0x514 - 0x1E4];
    void *unk514; /* 0x514 */
    void *unk518; /* 0x518 */
    void *unk51C; /* 0x51C */
    u8 pad520[0x522 - 0x520];
    s8 unk522; /* 0x522 */
    u8 pad523[0x540 - 0x523];
    u16 unk540; /* 0x540 */
    s16 unk542; /* 0x542 */
    u8 pad544[0x549 - 0x544];
    u8 unk549; /* 0x549 */
    u8 pad54A[0xAA8 - 0x54A];
    f32 unkAA8; /* 0xAA8 */
    u8 padAAC[0xAB0 - 0xAAC];
    s32 unkAB0; /* 0xAB0 */
    u8 padAB4[0xAEC - 0xAB4];
    u8 unkAEC[4]; /* 0xAEC */
    u8 padAF0[0xBB0 - 0xAF0];
    u8 unkBB0; /* 0xBB0 */
    u8 unkBB1; /* 0xBB1 */
    u8 padBB2[0xBBC - 0xBB2];
    u32 unkBBC; /* 0xBBC */
    u8 padBC0[0xBC8 - 0xBC0];
    s16 unkBC8; /* 0xBC8 */
    u8 padBCA[0xCC8 - 0xBCA];
    void *unkCC8; /* 0xCC8 */
    u8 padCCC[0xFD0 - 0xCCC];
    u8 unkFD0; /* 0xFD0 */
    u8 padFD1[0xFF5 - 0xFD1];
    s8 unkFF5; /* 0xFF5 */
} AuxActor;

/* One 0x14-byte record of the auxiliary actor table at gNpcModelTable. */
typedef struct AuxRecord {
    u8 pad00[2];
    u8 variant; /* 0x02: 0 or 1 */
    u8 pad03;
    u8 unk4; /* 0x04 */
    u8 pad05;
    u16 unk6; /* 0x06 */
    f32 unk8; /* 0x08: scale */
    f32 unkC; /* 0x0C */
    u8 pad10[0x14 - 0x10];
} AuxRecord;

extern AuxRecord gNpcModelTable[];
extern s32 D_006E2480[];
extern s32 D_00729430;
extern f32 **D_00729450;
extern u8 D_003F3090[];
extern u8 D_0048D990[];
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern u8 gCharacterMotionSets[];
AuxActor *Npc_Alloc(s32 back);
u8 claim_first_of_four_auxiliary_actor_attachment_slots(void);
void Npc_LoadModelSlot(u8 slot, u8 model, u8 a, u8 b);
void reset_player_frame_and_step(AuxActor *a);
void func_00341EB0(AuxActor *a);
#endif

typedef struct {
    f32 v[3];
} Vec3Copy;

s32 Char_TakeMotionChange(void *a);
void Char_SaveStart(void *a);
void Char_StartMotion(void *a, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(void *a, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(void *a);
void activate_actor_animation_track_banks(void *a);
s8 tick_actor_animation_tracks_candidate(void *a, f32 speed);
void flCalcTransVelocity(f32 from, f32 to, f32 *out, void *root);
void interpolate_position_smooth(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void Angle_Ease(s16 *out, s16 *v, s16 *to, f32 a, f32 b);
void func_00590380(void *a);
extern u8 D_006D5970[];
extern f32 D_00239CB0;

typedef struct {
    f32 x, y, z;
} VecXyz;

/* Back to the idle action with its motion. */
/* match: a macro, as the original writes it out in both places. */
#define FINISH_ALIGNMENT(a) \
    do { \
        (a)->unk54B = 0; \
        (a)->unk544 &= ~1; \
        (a)->act[0] = 1; \
        (a)->act[1] = 0; \
        (a)->act[2] = 1; \
        (a)->act[3] = 0; \
        Char_SaveStart(a); \
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f); \
        activate_actor_animation_track_banks(a); \
    } while (0)
#ifdef NON_MATCHING
void Char_SaveStart(void *a);

u16 random_number(s32 n);

s32 Char_TakeMotionChange(void *a);
void Char_StartMotion(void *a, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(void *a, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(void *a);
void flCalcTransVelocity(f32 from, f32 to, f32 *out, void *root);
void interpolate_position_smooth(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void Angle_Ease(s16 *out, s16 *v, s16 *to, f32 a, f32 b);
void func_00590380(void *a);
extern u8 D_006D5970[];
extern f32 D_00239CB0;
#endif

void activate_actor_animation_track_banks(void *a);
s8 tick_actor_animation_tracks_candidate(void *a, f32 speed);
#ifdef NON_MATCHING

extern f32 D_006D58F0[][6];
s32 Player_GetHealthLevel(u8 player);
void serialize_actor_state_message_candidate(ActorM *a, s32 flag);
#endif
extern u8 D_0048AC10[];
extern u8 D_007530B2[];
void initialize_each_bank_track_and_store_motion_selector_candidate(DrawObjFull *o, void *ms, s32 motion, f32 start, f32 blend);
s32 is_session_submode_1_or_2(void);
s32 Msg_TestLocalAck(u8 slot);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
void Msg_MarkPlayerAcknowledged(u8 slot, u16 *ack);

/* The code menu's work: which digit is selected, and the digits. */
typedef struct {
    u8 unk0[0x12];
    s16 cursor;         /* 0x12 */
    s16 digit[4];       /* 0x14 */
} CodeMenu;

extern u8 *D_0070E2A4[];
extern u8 D_24A414[2];
extern u8 D_24A418[2];

void Job_Clear(void *j);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Actor_QueueReaction(void *o, u8 code);
extern void (*D_0074FDB0[])(Job *j);
extern void (*D_00750B30[])(Job *j);
extern void (*D_007510B0[])(Job *j);
extern void (*D_0074FDA0[])(Job *j);
extern void (*D_00750AF0[])(Job *j);
extern void (*D_00751090[])(Job *j);

typedef struct {
    u8 pad0;
    s8 room;
    u8 pad2[6];
    Vec3 pos;
    s16 yaw;
    u8 pad16[0x28 - 0x16];
    s32 unk28;
    u8 pad2C[0x78 - 0x2C];
} SavedRec;
extern SavedRec D_003614F0[];

extern u8 func_00712A00[];
void Job_DoNothing();
void func_006FD380();
void func_006FD400();
void func_006FD540();
void func_006FD630();
void func_00714800();
void func_00714B80();
void func_00714C40();
void func_00714DE0();
void func_00714FC0();

u8 D_006D5970[16] = {
    0x10, 0, 0, 0, 0x86, 3, 0x86, 3, 0x10, 0, 0, 0, 0x82, 3, 0x82, 3,
};

void (*D_0074FDA0[4])(Job *j) = {
    (void (*)(Job *j))func_006FD380, (void (*)(Job *j))func_006FD400, (void (*)(Job *j))func_006FD540,
    (void (*)(Job *j))func_006FD630,
};

void (*D_0074FDB0[4])(Job *j) = {
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear,
};

void (*D_00750B30[16])(Job *j) = {
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))func_00712A00,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, NULL, NULL,
};

void (*D_00751090[8])(Job *j) = {
    (void (*)(Job *j))Job_DoNothing, (void (*)(Job *j))func_00714800, (void (*)(Job *j))func_00714B80,
    (void (*)(Job *j))func_00714C40, (void (*)(Job *j))func_00714DE0, (void (*)(Job *j))func_00714FC0, NULL, NULL,
};

void (*D_007510B0[8])(Job *j) = {
    (void (*)(Job *j))Job_DoNothing, (void (*)(Job *j))Job_DoNothing, (void (*)(Job *j))Job_DoNothing,
    (void (*)(Job *j))Job_DoNothing, (void (*)(Job *j))Job_DoNothing, (void (*)(Job *j))Job_DoNothing, NULL, NULL,
};

void Job_EndAtOnceD();
void Job_EndAtOnceE();
void func_00710EB0();
void func_00711040();
void func_007111F0();
void func_00711470();
void func_007119D0();
void func_00711C30();
void func_00711E10();
void func_007120E0();
void func_00712790();
void func_00712B50();
void func_00712C60();

void (*D_00750AF0[16])(Job *j) = {
    (void (*)(Job *j))func_00710EB0, (void (*)(Job *j))func_00711040, (void (*)(Job *j))func_007111F0,
    (void (*)(Job *j))func_00711470, (void (*)(Job *j))func_007119D0, (void (*)(Job *j))func_00711C30,
    (void (*)(Job *j))func_00711E10, (void (*)(Job *j))Job_EndAtOnceD, (void (*)(Job *j))func_007120E0,
    (void (*)(Job *j))Job_EndAtOnceE, (void (*)(Job *j))func_00712790, (void (*)(Job *j))func_00712A00,
    (void (*)(Job *j))func_00712B50, (void (*)(Job *j))func_00712C60, NULL, NULL,
};

u32 D_007530B0[52] = {
    0x80000604U, 0x45CCB000U, 0x00000000U, 0x46108800U, 0x40000506U, 0x460FC000U, 0x00000000U, 0x45D61000U,
    0x80000C05U, 0x4628C000U, 0x00000000U, 0x45B9F000U, 0x0000050CU, 0x4628C000U, 0x00000000U, 0x45960000U,
    0x00000405U, 0x462A5000U, 0x00000000U, 0x4601D800U, 0x80000504U, 0x462A5000U, 0x00000000U, 0x46135800U,
    0x80000406U, 0x45CCB000U, 0x00000000U, 0x46108800U, 0x40000605U, 0x460FC000U, 0x00000000U, 0x45D61000U,
    0x8000050CU, 0x4628C000U, 0x00000000U, 0x45B9F000U, 0x00000C05U, 0x4628C000U, 0x00000000U, 0x45960000U,
    0x00000504U, 0x462A5000U, 0x00000000U, 0x46016000U, 0x80000405U, 0x462A5000U, 0x00000000U, 0x4612E000U,
    0x8000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

/* Action 0x30 of an actor: walks it to a saved goal position and yaw (the goal moved on by the first motion's travel)
   over 10 or 20 frames, then plays out the motion and returns it to the idle action. A motion change in between ends it
   at once.
   File 2 only. */
/* match: the goal is moved on through x, y, z members, which gives the original's operand order. */
void Char_AlignAction30ToGoal(ActorAlign *a) {
    f32 delta[3];
    f32 total;
    s32 i;

    a->unk546 |= 0x1F;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        FINISH_ALIGNMENT(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk54B = 0x30;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
        a->goal[0] = a->savedPos[0];
        a->goal[2] = a->savedPos[2];
        a->goal[1] = a->pos[1];
        a->goalYaw = a->savedYaw;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006D5970, 0.0f, 10.0f);
        *(Vec3Copy *)a->start = *(Vec3Copy *)a->pos;
        a->startYaw = a->yaw;
        a->timer = (*(u8 *)&gOptionsHalfRate != 0) ? 0xA : 0x14;
        flCalcTransVelocity(0.0f, 20.0f, delta, *(void **)((u8 *)a->model + 0x824));
        flvecRotY(delta, D_00239CB0 * (f32)(s32)a->goalYaw / 65536.0f);
        ((VecXyz *)a->goal)->x += ((VecXyz *)delta)->x;
        ((VecXyz *)a->goal)->y += ((VecXyz *)delta)->y;
        ((VecXyz *)a->goal)->z += ((VecXyz *)delta)->z;
        break;
    case 2:
        if (a->timer != 0) {
            total = (*(u8 *)&gOptionsHalfRate != 0) ? 0xA : 0x14;
            a->timer--;
            interpolate_position_smooth(a->pos, a->start, a->goal, total - (f32)a->timer, total);
            Angle_Ease(&a->yaw, &a->startYaw, (s16 *)&a->goalYaw, total - (f32)a->timer, total);
            a->unk4E4[0] = 0.0f;
            a->unk4E4[1] = 0.0f;
            a->unk4E4[2] = 0.0f;
            if (a->timer == 0) {
                *(Vec3Copy *)a->pos = *(Vec3Copy *)a->goal;
                a->yaw = *(s16 *)&a->goalYaw;
            }
        }
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00590380(a);
        FINISH_ALIGNMENT(a);
        break;
    }
}

/* Starts the motion on every track of the actor's bank.
   File 2 only. */
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend) {
    initialize_each_bank_track_and_store_motion_selector_candidate(o, o->motions[2], motion, start, blend);
}

/* Returns the sum of four 16-bit counters.
   File 2 only. */
u16 func_0058B600(void) {
    u16 total = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        total += *(u16 *)(D_0048AC10 + 0x1318 + i * 2);
    }
    return total;
}

/* Returns entry i (0 to 11) of a halfword table, or 0 when out of range.
   File 2 only. */
s32 func_005DA920(u8 i) {
    if ((s32)i >= 0 && i < 0xC) {
        return *(s16 *)(D_007530B2 + i * 16);
    }
    return 0;
}

/* Sends the scene acknowledgement tuple (kind 0x10 and five halfwords) when the session sub-mode is 1 or 2 and the
   local slot has not acknowledged, then applies the acknowledgement locally.
   File 2 only. */
void optionally_send_scene_ack_tuple_then_apply_local_ack_candidate(u16 *ack) {
    u8 m[0x10];

    if (is_session_submode_1_or_2() == 1 && Msg_TestLocalAck(gGamePlayerNo[0]) == 0) {
        m[0] = 0;
        m[1] = 0x10;
        *(u16 *)(m + 4) = ack[0];
        *(u16 *)(m + 6) = ack[1];
        *(u16 *)(m + 8) = ack[2];
        *(u16 *)(m + 10) = ack[3];
        *(u16 *)(m + 12) = ack[4];
        func_001AF000(6, m, 0, 4);
    }
    Msg_MarkPlayerAcknowledged(gGamePlayerNo[0], ack);
}
#ifdef NON_MATCHING

/* REWRITE | 60 words off (176 vs 176) | confidence high | next: the original re-reads the table record for every field and keeps two copies of the four-float block (reads it back from the actor).
   Builds an auxiliary actor of a table record (kind 5 or 3 by its variant byte), with its model, resources, flags,
   zeroed pose and the shared tables; returns NULL when no actor is free.
   File 2 only. */
AuxActor *construct_auxiliary_actor_with_alternate_behavior_and_optional_child_slot(u16 id, u8 attachFlag) {
    AuxActor *a = Npc_Alloc(1);
    AuxRecord *rec;
    f32 *block;
    s32 i;

    if (a == NULL) {
        return NULL;
    }
    rec = &gNpcModelTable[id];
    a->active = 1;
    a->unkBB0 = rec->variant ? 5 : 3;
    a->unkBC8 = id;
    a->unk4 = rec->variant ? 5 : 3;
    a->type = 1;
    a->unk14 = reset_player_frame_and_step;
    a->unk18 = func_00341EB0;
    a->model = D_003F3090 + a->kind * 0x1468;
    a->unk549 = attachFlag;
    if (attachFlag == 1) {
        a->unkFD0 = claim_first_of_four_auxiliary_actor_attachment_slots();
    } else {
        a->unkFD0 = 0xFF;
    }
    Npc_LoadModelSlot(a->kind, a->unkBC8, a->unk549, a->unkFD0);
    a->unkBB1 = rec->variant;
    a->unk540 = rec->unk6;
    a->unk542 = a->unk540;
    a->unkAA8 = rec->unkC;
    for (i = 0; i < *(u16 *)(a->model + 0x812); i++) {
        a->flags[i] = 1;
    }
    if (a->unk549 != 1) {
        a->flags[1] = 0;
    }
    a->pos[0] = 0.0f;
    a->pos[1] = 0.0f;
    a->pos[2] = 0.0f;
    a->rot[0] = 0;
    a->rot[1] = 0;
    a->rot[2] = 0;
    a->scale[0] = rec->unk8;
    a->scale[1] = rec->unk8;
    a->scale[2] = rec->unk8;
    for (i = 0; i < 6; i++) {
        a->unkD8[i] = 0.0f;
    }
    a->unkF0 = 1.0f;
    a->unk1A8 = D_00729430;
    block = *D_00729450;
    a->unk1AC[0] = block[0];
    a->unk1AC[1] = block[1];
    a->unk1AC[2] = block[2];
    a->unk1AC[3] = block[3];
    a->unk1BC[0] = a->unk1AC[0];
    a->unk1BC[1] = a->unk1AC[1];
    a->unk1BC[2] = a->unk1AC[2];
    a->unk1BC[3] = a->unk1AC[3];
    a->unkCC8 = *D_00729450;
    a->unkAB0 = *(s32 *)&D_0023AE88;
    a->unk1D8 = D_006E2480[rec->unk4];
    a->unk1DC = a->unkAEC;
    a->unkBBC |= 2;
    a->unk514 = D_0048D990;
    a->unk518 = a->unkBB1 ? D_004B7BA0 : D_004B9AF0;
    a->unk522 = 1;
    a->unk51C = gCharacterMotionSets + a->unk4 * 0x1F48;
    a->unk1E2 = *(u16 *)&gOptionsRoom;
    a->unkFF5 = 1;
    return a;
}
#endif

/* Sets the two flags that tell whether the actor is far from or close to its target, by its motion and the distance.
   File 2 only. */
void func_006F75E0(DrawObjFull *o) {
    switch (o->unk1F2) {
    case 0x96:
        if (o->unk1E4 < 10.0f) {
            o->unkF4[0] = 0;
            o->unkF4[1] = 1;
        } else {
            o->unkF4[0] = 1;
            o->unkF4[1] = 0;
        }
        break;
    case 0x12C:
    case 0x12D:
        if (o->unk1E4 < 1.0f) {
            o->unkF4[0] = 0;
            o->unkF4[1] = 1;
        } else {
            o->unkF4[0] = 1;
            o->unkF4[1] = 0;
        }
        break;
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        o->unkF4[0] = 0;
        o->unkF4[1] = 1;
        break;
    default:
        o->unkF4[0] = 1;
        o->unkF4[1] = 0;
        break;
    }
}

/* Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit.
   File 2 only. */
void func_006FA8A0(CodeMenu *m) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;
    s16 v;

    tbl = D_0070E2A4[0];
    for (i = 0; i < 4; i++) {
        mark = 0x37;
        if (i == m->cursor) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        v = m->digit[i];
        if (v < 10) {
            base = (u16)(D_24A414[0] << 8) | D_24A414[1];
            g = base + (u8)v;
        } else {
            base = (u16)(D_24A418[0] << 8) | D_24A418[1];
            g = base + (u8)(v - 10);
        }
        /* match: the casts mask the 16-bit sum again for each store, as the original does. */
        e[0xA] = (u16)g >> 8;
        e[0xB] = (u16)g;
    }
}

/* Ends a job: tells the actor it is done when the job's count is 0, clears the player flags it set and clears
   the job.
   File 2 only. */
void func_005719B0(Job *j, void *o) {
    if (j->count == 0) {
        Actor_QueueReaction(o, 0);
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* Runs the job's handler for its kind: from the second table offline for players other than the first.
   File 2 only. */
void func_006FD2F0(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_0074FDB0[j->kind](j);
    } else {
        D_0074FDA0[j->kind](j);
    }
}

/* Clears the NPC's counters and command bytes, puts it in action 0 and shows it.
   File 2 only. */
void func_00703650(Npc *n) {
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
    if (!(n->status & 0x8000000)) {
        if (n->way != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 0;
        n->visible = 1;
    }
}

/* Saves the NPC's position, facing, room and value unk1150 in its D_003614F0 record.
   File 2 only. */
void func_00703A60(Npc *n) {
    SavedRec *r = &D_003614F0[n->slot];

    r->pos = *(Vec3 *)n->pos;
    r->yaw = n->unk92;
    r->room = n->room;
    r->unk28 = n->phase;
}

/* Runs the job's handler for its kind: from the second table offline for players other than the first.
   File 2 only. */
void func_00710E20(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_00750B30[j->kind](j);
    } else {
        D_00750AF0[j->kind](j);
    }
}

/* Runs the job's handler for its kind: from the second table offline for players other than the first.
   File 2 only. */
void func_00714760(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_007510B0[j->kind](j);
    } else {
        D_00751090[j->kind](j);
    }
}
