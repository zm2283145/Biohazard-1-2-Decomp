// cc: mwcps2-3.0b52-030722 -O3 -sdatathreshold 0 -str readonly
/* BOTH GAMES | game > player > player_helper_actor.c */
/* GAME.BIN: the auxiliary actor (a partner's helper) constructor. Its own unit: it matches only with these flags. */
#include "common.h"
#include "ver.h"

typedef struct { f32 x, y, z, w; } Vec4;
extern u16 gOptionsScenario[];        /* the scenario */

/* An auxiliary actor (a partner's helper) and the table of its kinds. */
typedef struct {
    s8 active;              /* 0x0 */
    u8 pad1[0x2 - 0x1];
    s8 unk2;                /* 0x2 */
    u8 slot;                /* 0x3 */
    u8 type;                /* 0x4 */
    u8 pad5[0x14 - 0x5];
    void * update;          /* 0x14 */
    void * draw;            /* 0x18 */
    u8 pad1C[0x34 - 0x1C];
    u8 * model;             /* 0x34 */
    f32 pos[3];             /* 0x38 */
    u8 pad44[0x90 - 0x44];
    s16 angle[3];           /* 0x90 */
    u8 pad96[0xB4 - 0x96];
    f32 scale[3];           /* 0xB4 */
    u8 padC0[0xD8 - 0xC0];
    s32 unkD8[3];           /* 0xD8 */
    s32 unkE4[3];           /* 0xE4 */
    f32 unkF0;              /* 0xF0 */
    s8 partShown[16];       /* 0xF4 */
    u8 pad104[0x1A8 - 0x104];
    s32 shadow;             /* 0x1A8 */
    Vec4 unk1AC;            /* 0x1AC */
    Vec4 unk1BC;            /* 0x1BC */
    u8 pad1CC[0x1D8 - 0x1CC];
    s32 unk1D8;             /* 0x1D8 */
    void * unk1DC;          /* 0x1DC */
    u8 pad1E0[0x1E2 - 0x1E0];
    u16 room;               /* 0x1E2 */
    u8 pad1E4[0x514 - 0x1E4];
    void * unk514;          /* 0x514 */
    void * unk518;          /* 0x518 */
    void * unk51C;          /* 0x51C */
#ifdef VERSION_F2
    u8 pad520[0x522 - 0x520];
    s8 unk524;              /* 0x522 */
    u8 pad523[0x540 - 0x523];
    s16 health;             /* 0x540 */
    s16 healthMax;          /* 0x542 */
    u8 pad544[0x549 - 0x544];
    u8 mode;                /* 0x549 */
    u8 pad54A[0xAA8 - 0x54A];
#else
    u8 pad520[0x524 - 0x520];
    s8 unk524;              /* 0x524 */
    u8 pad525[0x544 - 0x525];
    s16 health;             /* 0x544 */
    s16 healthMax;          /* 0x546 */
    u8 pad548[0x54D - 0x548];
    u8 mode;                /* 0x54D */
    u8 pad54E[0xAA8 - 0x54E];
#endif
    f32 unkAA8;             /* 0xAA8 */
    u8 padAAC[0xAB0 - 0xAAC];
    s32 unkAB0;             /* 0xAB0 */
    u8 padAB4[0xAEC - 0xAB4];
    u8 unkAEC[4];           /* 0xAEC */
#ifdef VERSION_F2
    u8 padAF0[0xBB0 - 0xAF0];
    s8 character;           /* 0xBB0 */
    u8 unkB99;              /* 0xBB1 */
    u8 padBB2[0xBBC - 0xBB2];
    u32 flagsBA4;           /* 0xBBC */
    u8 padBC0[0xBC8 - 0xBC0];
    s16 variant;            /* 0xBC8 */
    u8 padBCA[0xCC8 - 0xBCA];
    void * unkCB8;          /* 0xCC8 */
    u8 padCCC[0xFD0 - 0xCCC];
    u8 child;               /* 0xFD0 */
    u8 padFD1[0xFF5 - 0xFD1];
    s8 unkFD7;              /* 0xFF5 */
    u8 padFF6[0x1000 - 0xFF6];
#else
    u8 padAF0[CHR(0xB98) - CHR(0xAF0)];
    s8 character;           /* 0xB98 */
    u8 unkB99;              /* 0xB99 */
    u8 unkB9A;              /* 0xB9A */
    u8 padB9B[0xBA4 - 0xB9B];
    u32 flagsBA4;           /* 0xBA4 */
    u8 padBA8[0xBB4 - 0xBA8];
    s16 variant;            /* 0xBB4 */
    u8 padBB6[CHR(0xCB8) - CHR(0xBB6)];
    void * unkCB8;          /* 0xCB8 */
    u8 padCBC[0xFB4 - 0xCBC];
    u8 child;               /* 0xFB4 */
    u8 padFB5[0xFD7 - 0xFB5];
    s8 unkFD7;              /* 0xFD7 */
    u8 padFD8[0xFE0 - 0xFD8];
#endif
} AuxActor;

typedef struct {
    u8 unk0[2];
    u8 unk2;            /* 0x02: its B99 */
    u8 unk3;            /* 0x03: its B9A */
    u8 tableIndex;      /* 0x04: its entry in D_006E2480 and gCharacterMotionSets */
    u8 unk5;
    u16 health;         /* 0x06 */
    f32 scale;          /* 0x08 */
    f32 unkC;           /* 0x0C */
    u8 unk10[4];
} AuxKind;

extern AuxKind gNpcModelTable[];
extern s32 D_006E2480[];
extern s32 D_006E7C30[];
extern Vec4 **D_006E7C50[];
#ifdef VERSION_F2
#define D_00341EB0 func_00341EB0
#endif
extern u8 D_00341EB0[];
extern u8 D_003F3090[][0x1468];
extern u8 D_0048D990[];
extern u8 gCharacterMotionSets[][VER(0x1F44, 0x1F48)];
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern s32 D_0023AE88;
AuxActor *Npc_Alloc(s32 back);
u8 claim_first_of_four_auxiliary_actor_attachment_slots(void);
void reset_player_frame_and_step(void *o);
void Npc_LoadModelSlot(u8 slot, u8 model, u8 a, u8 b);

/* Creates an auxiliary actor of kind `kind` (health, size and look from gNpcModelTable); mode 1 also claims one of the
   four attachment slots. Returns NULL when no actor is free.
   File 1 only. */
AuxActor *construct_auxiliary_actor_with_alternate_behavior_and_optional_child_slot(s16 kind, u8 mode) {
    AuxActor *o;
    AuxKind *k;
    Vec4 **look;
    u8 i;

    if ((o = Npc_Alloc(1)) == NULL) {
        return NULL;
    }
    k = &gNpcModelTable[(u16)kind];
    o->active = 1;
    o->character = k->unk2 == 0 ? 3 : 5;
    o->variant = kind;
    o->type = k->unk2 == 0 ? 3 : 5;
    o->unk2 = 1;
    o->update = reset_player_frame_and_step;
    o->draw = D_00341EB0;
    o->model = D_003F3090[o->slot];
    o->mode = mode;
    o->child = mode == 1 ? claim_first_of_four_auxiliary_actor_attachment_slots() : 0xFF;
    Npc_LoadModelSlot(o->slot, (u8)o->variant, o->mode, o->child);
    o->unkB99 = k->unk2;
#ifndef VERSION_F2
    o->unkB9A = k->unk3;
#endif
    o->health = k->health;
    o->healthMax = o->health;
    o->unkAA8 = k->unkC;
    for (i = 0; i < *(u16 *)(o->model + 0x812); i++) {
        o->partShown[i] = 1;
    }
    if (o->mode != 1) {
        o->partShown[1] = 0;
    }
    o->pos[2] = 0;
    o->pos[1] = 0;
    o->pos[0] = 0;
    o->angle[2] = 0;
    o->angle[1] = 0;
    o->angle[0] = 0;
    o->scale[0] = o->scale[1] = o->scale[2] = k->scale;
    o->unkD8[2] = 0;
    o->unkD8[1] = 0;
    o->unkD8[0] = 0;
    o->unkE4[2] = 0;
    o->unkE4[1] = 0;
    o->unkE4[0] = 0;
    o->unkF0 = 1.0f;
    o->shadow = D_006E7C30[0];
    look = D_006E7C50[0];
    o->unk1AC = **look;
    o->unk1BC = o->unk1AC;
    o->unkCB8 = *look;
    o->unkAB0 = D_0023AE88;
    o->unk1D8 = D_006E2480[k->tableIndex];
    o->unk1DC = o->unkAEC;
    o->flagsBA4 |= 2;
    o->unk514 = D_0048D990;
    o->unk518 = o->unkB99 != 0 ? D_004B7BA0 : D_004B9AF0;
    o->unk524 = 1;
    o->unk51C = gCharacterMotionSets[o->type];
    o->room = gOptionsScenario[1];
    o->unkFD7 = 1;
    return o;
}
