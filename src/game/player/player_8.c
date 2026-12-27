/* BOTH GAMES | game > player > player_8.c */
/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool gNpcPool, placed
   from the 64 NPC records D_003614F0. */

#define D_0023AE88_IS_ARRAY
#define ROOM_ENTITY_ID_IS_INT
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"

typedef struct {
    u8 active;          /* 0x00 */
    u8 scenario;        /* 0x01 */
    u8 unk2[2];
    u16 model;          /* 0x04: its NPC model (gNpcModelTable) */
    u8 mark;            /* 0x06: put a map mark on it */
    u8 flags;           /* 0x07: 1 placed, 8 ..., 0x10 ... */
    f32 pos[3];         /* 0x08 */
    u16 heading;        /* 0x14 */
    u16 hp;             /* 0x16 */
    u8 unk18[0x1E - 0x18];
    u8 state;           /* 0x1E: 1, 2 ... */
    s8 only;            /* 0x1F: only in this random variant (+1; 0: always) */
    u8 unk20;
    u8 unk21;           /* 0x21 */
    u16 flags2;         /* 0x22: 0x10 ..., 0x20 ... */
    s8 unk24;           /* 0x24 */
    u8 unk25[3];
    s32 unk28;          /* 0x28 */
    u8 unk2C[4];
    s32 unk30;          /* 0x30 */
    s8 variant;         /* 0x34 */
    u8 unk35[3];
    s32 unk38[3];       /* 0x38 */
    u8 unk44[4];
    u8 unk48[4];        /* 0x48 */
    u8 unk4C[4];        /* 0x4C */
    u8 item;            /* 0x50: the item it holds */
    u8 unk51[0x78 - 0x51];
} NpcRecord;            /* 0x78 */

#ifdef VERSION_F2
typedef struct {
    u8 unk0[CHR(0x1180)];
} Obj1170;
#else
typedef struct {
    u8 unk0[NPC_SIZE];
} Obj1170;
#endif

typedef struct {
    u8 unk0[2];
    u8 shared;          /* 0x02: uses the shared motions */
    u8 unk3;            /* 0x03 */
    u8 unk4;            /* 0x04: D_006E2480 */
    u8 unk5;
    u16 hp;             /* 0x06 */
    f32 scale;          /* 0x08 */
    f32 unkC;           /* 0x0C */
    u8 unk10[4];
} NpcModelInfo;         /* 0x14 */

/* Placement fields, each through its own symbol (stride 0x78 like D_003614F0). */
typedef struct {
    s8 v;
    u8 pad[0x77];
} NpcPlaceS8;

typedef struct {
    f32 v[3];
    u8 pad[0x6C];
} NpcPlaceVec;
typedef struct {
    u16 v;
    u8 pad[0x76];
} NpcPlaceU16;
typedef struct {
    u8 v;
    u8 pad[0x77];
} NpcPlaceU8;
typedef struct {
    s32 v;
    u8 pad[0x74];
} NpcPlaceS32;

extern NpcRecord D_003614F0[0x40];
extern Obj1170 gNpcPool[10];
extern Npc *D_00386BA0[10];         /* the free ones */
extern Npc *D_0023BE00;             /* the list's last */
extern Npc *gNpcList;             /* the list */
extern NpcModelInfo gNpcModelTable[];
extern s32 D_006E2480[];
extern s32 D_006E7C30[];
extern f32 **D_006E7C50[];
extern u8 D_003F3090[][0x1468];     /* the NPC models */
extern u8 D_004948D0[];

/* Puts item slot in an NPC's hand. */
extern u8 D_003967D2[][0x3C];

extern u8 D_003967F8[][0x3C];
extern DrawObjFull gPlayers[];
extern NpcPlaceS8 D_003614F1[0x40];     /* .scenario */
extern NpcPlaceVec D_003614F8[0x40];    /* .pos */
extern NpcPlaceU16 D_00361504[0x40];    /* .heading */
extern NpcPlaceU8 D_0036150E[0x40];     /* .state */
extern NpcPlaceS32 D_00361518[0x40];    /* .unk28 */

void *memset(void *p, s32 c, u32 n);
void Player_Step(Npc *n);
#ifdef VERSION_F2
void Player_Step(Npc *n);
extern u8 func_00341EB0[];
#endif
void Npc_LoadModelSlot(u8 slot, u8 model, u8 a, u8 b);
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(void *o);
u8 get_actor_weight(void *actor);
Npc *construct_auxiliary_actor_from_owned_template_and_standard_callbacks(u16 model);
s32 ItemSlot_TestFlags(s16 id, s32 a);
void *ItemSlot_ShowInHand(u8 slot);
s16 Char_GetHeldWeaponKind(void *o);
void flMemcpy(void *dst, const void *src, s32 n);
void load_s01_npc00_sound_bank_slot13(s32 a);
s32 Character_LoadDataBlock();
void dispatch_6c45d0_eight_command_states_and_common_post_steps_candidate(Npc *n);
void dispatch_actor_eight_command_states_and_run_common_post_steps_candidate(Npc *n);
void dispatch_actor_6bda50_eight_command_states_and_common_post_steps_candidate(Npc *n);
void Npc65_Update(Npc *n);
void Npc67_Update(Npc *n);
void dispatch_6c52a0_eight_command_states_and_common_post_steps_candidate(Npc *n);
void dispatch_6c2bb0_eight_command_states_and_common_post_steps_candidate(Npc *n);
void dispatch_6c20b0_eight_command_states_and_common_post_steps_candidate(Npc *n);
s32 instantiate_enabled_auxiliary_actor_descriptors_for_room_policy(void);
void Zone_CheckFloorSwitches(Npc *n);
void Char_UpdateHeldItem(Npc *n);
void remap_actor_substate_after_surface_type_change_candidate(Npc *n);
void Char_UpdateFace(Npc *n);
void Char_LinkFace(Npc *n);
void Character_TurnSphereCentre();
void Npc_DispatchCommandStep(Npc *n);
void Zone_Trigger(f32 r, f32 *pos, void *o, s32 a);
void Char_UpdateMatrix(void *o);
void Char_RotatedDisplacement(void *o);
void Char_StepCollSphere(void *o);
void Actor_QueueTagged(void *o);
s32 RoomObj_FindUnder(s8 *area, f32 *pos);
s32 Npc_FindRecord(s32 model, s32 hp, u32 flags);
s32 set_inactive_auxiliary_descriptor_room_position_and_heading(s32 model, s8 scenario, f32 *pos, u16 heading);

/* A free NPC (keeping its kind), put first in the list (last with back).
   Both games. */
Npc *Npc_Alloc(s32 back) {
    Npc *n;
    u8 kind;

    if (D_0023BDFC == 0) {
        return NULL;
    }
    D_0023BDFC--;
    n = D_00386BA0[D_0023BDFC];
    kind = n->kind;
    memset(n, 0, sizeof(Obj1170));
    n->kind = kind;
    n->index = (u32)((u8 *)n - (u8 *)gNpcPool) / sizeof(Obj1170);
    if (gNpcList == NULL) {
        D_0023BE00 = n;
        gNpcList = n;
        n->prev = NULL;
        n->next = NULL;
    } else if (back == 0) {
        n->next = gNpcList;
        n->prev = NULL;
        gNpcList->prev = n;
        gNpcList = n;
    } else {
        n->next = NULL;
        n->prev = D_0023BE00;
        D_0023BE00->next = n;
        D_0023BE00 = n;
    }
    return n;
}

/* A new NPC of model, at the origin with its model type's size, health and motions.
   File 2 also sets bytes 0x551 (11) and lookBone (21).
   match: the shared flag is tested as 0 for the class pair, and read as u8.
   Both games. */
Npc *construct_auxiliary_actor_from_owned_template_and_standard_callbacks(u16 model) {
    Npc *n;
    NpcModelInfo *info;
    u8 i;

    if ((n = Npc_Alloc(1)) == NULL) {
        return NULL;
    }
    info = &gNpcModelTable[model];
    n->active = 1;
    n->character = info->shared == 0 ? 3 : 5;
    n->npcModel = model;
    n->unk4[0] = info->shared == 0 ? 3 : 5;
    n->type = 1;
#ifdef VERSION_F2
    n->update = Player_Step;   /* File 2 steps its NPCs with its own routine */
#else
    n->update = Player_Step;
#endif
    n->draw = (void *)VER(D_00341EB0, func_00341EB0);   /* the in-game draw routine; File 2 names it by its File 1 address */
    n->model = (ObjModel *)D_003F3090[n->kind];
    n->form = 0;
    n->held = 0xFF;
    Npc_LoadModelSlot(n->kind, n->npcModel, n->form, n->held);
    n->motionGroup = info->shared;
#ifndef VERSION_F2 /* File 2 has no unkB9A */
    n->unkB9A = info->unk3;
#endif
    n->hp = info->hp;
    n->maxHp = n->hp;
    refresh_actor_b9b_class_from_flags_and_percentage_candidate(n);
    n->prevCondition = n->condition;
    n->gravity = info->unkC;
    n->damageScale = 1.0f;
    n->walkScale = 1.0f;
    n->weight = get_actor_weight(n);
    n->pos[2] = 0.0f;
    n->pos[1] = 0.0f;
    n->pos[0] = 0.0f;
    n->unk94 = 0;
    n->unk92 = 0;
    n->unk90 = 0;
    n->scale[0] = n->scale[1] = n->scale[2] = info->scale;
    n->pushLocal[2] = 0;
    n->pushLocal[1] = 0;
    n->pushLocal[0] = 0;
    n->pushWorld[2] = 0;
    n->pushWorld[1] = 0;
    n->pushWorld[0] = 0;
    n->moveScale = 1.0f;
    n->unk1A8 = D_006E7C30[0];
    *(Vec4f *)n->unk1AC = *(Vec4f *)*D_006E7C50[0];
    *(Vec4f *)n->unk1BC = *(Vec4f *)n->unk1AC;
#ifdef VERSION_F1_PAL
    FIELD(n, s32, CHR(0xCB8)) = (s32)*D_006E7C50[0];
#else
    n->unkCB8 = (s32)*D_006E7C50[0];
#endif
    n->unkAB0 = D_0023AE88[0];
    n->unk1D8 = D_006E2480[info->unk4];
    n->unk1DC = n->unkAEC;
    n->flags |= 2;
    n->motions[0] = D_004BBA40;
    n->motions[1] = (u8)n->motionGroup != 0 ? D_004B7BA0 : D_004B9AF0;
    n->motions[2] = D_004948D0;
    n->motions2[0] = D_004948D0;
    n->motions2[1] = (u8)n->motionGroup != 0 ? D_004B7BA0 : D_004B9AF0;
    n->motions2[2] = n->motions2[1];
    n->layerCount = 5;
    for (i = 0; i < ((Slot1468 *)n->model)->nparts; i++) {
        n->unkF4[i] = 1;
    }
    if (n->form != 1) {
        n->unkF4[1] = 0;
    }
    n->room = gOptions.room;
#ifdef VERSION_F2
    ((u8 *)n)[0xFF5] = 0;   /* File 2 clears the byte at 0xFF5, not unkFD7 (0xFF3): its layout here is not mapped yet */
    n->unk551 = 11;
    n->lookBone = 21;
#else
    n->unkFD7 = 0;
#endif
    n->critChance = 0;
    n->virus = 0;
    n->virusHold1 = 0;
    n->virusHold2 = 0;
    n->fadeColor = -1;
    return n;
}

/* Both games. */
void select_actor_attached_resource_candidate(DrawObjFull *o, s32 slot) {
    s32 owner;

    if (slot == 0) {
        return;
    }
    if (ItemSlot_TestFlags(D_003967D2[(u8)slot][0], 1) == 0) {
        return;
    }
    o->handItem = slot;
    if (o->type == 0) {
        owner = o->kind + 1;
    } else {
        owner = o->npcModel + 5;
    }
    *(s16 *)D_003967F8[o->handItem] = owner;
    ItemSlot_ShowInHand(o->handItem);
    o->weaponKind = Char_GetHeldWeaponKind(o);
}

/* Both games. */
void func_005E91A0(Npc *n) {
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
#ifdef VERSION_F1_PAL
            /* SLES_515.89 keeps these 0x10 further on, as File 2 does. */
            typedef struct {
                u8 pad[CHR(0xE58)];
                s32 drift[4][2][9];
            } PalNpcEyes;

            ((PalNpcEyes *)n)->drift[i][j][0] = 0;
            ((PalNpcEyes *)n)->drift[i][j][1] = 0;
            ((PalNpcEyes *)n)->drift[i][j][2] = 0;
#else
            n->unkE58[i][j][0] = 0;
            n->unkE58[i][j][1] = 0;
            n->unkE58[i][j][2] = 0;
#endif
        }
    }
}
void publish_zero_actor_transition_payload_candidate(u8 slot);

/* Whether NPC record i's model is one the scenario loads (1) or not (-1).
   Both games. */
s32 func_00652AC0(s32 i, s32 scenario) {
    NpcRecord *r = &D_003614F0[i];
    s32 k;

    for (k = 0; k < 4; k++) {
        if (r->model == D_0048A010[scenario][k].model) {
            return 1;
        }
    }
    return -1;
}

/* Places the scenario's NPCs from their records: each enabled one is built, registered when marked, set up and
   given the step routine of its model.
   match: the default step routine is the last case, and the registry takes the record index unextended.
   File 1 only. */
s32 instantiate_enabled_auxiliary_actor_descriptors_for_room_policy(void) {
    Npc *n;
    NpcRecord *r;
    s32 i;
    s32 k;

    for (r = D_003614F0, i = 0, k = 0; i < 64; i++, r++) {
        if (r->active == 0 || !(r->flags & 1) || func_00652AC0(i, gOptions.room) < 0) {
            continue;
        }
        n = construct_auxiliary_actor_from_owned_template_and_standard_callbacks(r->model);
        if (r->model == 0x64) {
            if (gOptions.scenario != 1 && r->mark != 0) {
                register_unique_room_entity_kind_and_id_in_first_free_slot(1, i);
            }
        } else if (r->mark != 0) {
            register_unique_room_entity_kind_and_id_in_first_free_slot(1, i);
        }
        n->slot = i;
        *(Vec3 *)n->pos = *(Vec3 *)r->pos;
        n->unk92 = r->heading;
        n->hp = r->hp;
        *(s8 *)&n->unk31[2] = r->variant;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(n);
        n->prevCondition = n->condition;
        n->way = 0x10;
        flMemcpy(n->items, r->unk4C, 4);
        select_actor_attached_resource_candidate((DrawObjFull *)n, r->item);
        n->unk1162 = 0;
        if (r->flags2 & 0x10) {
            r->flags |= 0x10;
        }
        if (r->flags & 8) {
            n->status |= 0x1000000;
        }
        if (r->unk30 < 0) {
            n->state = 0;
        } else {
            n->state = r->unk30;
        }
        n->phase = r->unk28;
        n->room = r->scenario;
        n->unk102C = 0;
        n->unkFD6 = 0xFF;
        n->unk1040[0] = r->unk38[0];
        n->unk1040[1] = r->unk38[1];
        n->unk1040[2] = r->unk38[2];
        n->unk1134[0] = r->unk48[0];
        n->unk1134[1] = r->unk48[1];
        n->unk1134[2] = r->unk48[2];
        n->unk1134[3] = r->unk48[3];
        n->unk1020 = r->unk24;
        n->unk1154 = r->unk21;
        if (n->room == gOptions.room) {
            n->visible = 1;
        } else {
            n->visible = 0;
        }
        switch (n->npcModel) {
        case 0xC:
            n->update = dispatch_6c45d0_eight_command_states_and_common_post_steps_candidate;
            break;
        case 0x1D:
            n->update = dispatch_actor_eight_command_states_and_run_common_post_steps_candidate;
            break;
        case 0x64:
            n->update = dispatch_actor_6bda50_eight_command_states_and_common_post_steps_candidate;
            switch (r->unk38[0]) {
            default:
            case 3:
                n->phase = 0;
                break;
            case 6:
                n->phase = 0x14;
                break;
            case 9:
                n->phase = 0x28;
                break;
            }
            break;
        case 0x6A:
            n->update = dispatch_actor_6bda50_eight_command_states_and_common_post_steps_candidate;
            break;
        case 0x65:
            n->update = Npc65_Update;
            break;
        case 0x67:
            n->update = Npc67_Update;
            break;
        case 0x26:
        case 0x79:
        case 0x7C:
        case 0x84:
            n->update = dispatch_6c52a0_eight_command_states_and_common_post_steps_candidate;
            break;
        case 0xCB:
            n->update = dispatch_6c2bb0_eight_command_states_and_common_post_steps_candidate;
            break;
        case 0xCE:
            n->update = dispatch_6c20b0_eight_command_states_and_common_post_steps_candidate;
            break;
        default:
            n->update = NULL;
            break;
        }
        n->scriptStep[0] = 0;
        n->scriptStep[1] = 0;
        n->scriptStep[2] = 0;
        n->scriptStep[3] = 0;
        if (n->hp > 0) {
            if (r->state == 2) {
                n->unk1154 = r->unk21;
                n->visible = 0;
                n->state = 5;
            } else if (r->state == 1) {
                n->visible = 0;
                n->scriptStep[0] = 0xA;
            }
        } else if (r->flags2 & 0x20) {
            r->unk30 = 4;
            n->state = 4;
        } else {
            n->state = 2;
        }
        n->wayStep[0] = 0;
        n->wayStep[1] = 0;
        n->wayStep[2] = 0;
        n->wayStep[3] = 0;
        func_005E91A0(n);
        publish_zero_actor_transition_payload_candidate(n->slot);
        Character_LoadDataBlock(n, 0, k);
        k++;
    }
    load_s01_npc00_sound_bank_slot13(0);
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* The NPCs in our scenario when the room starts.
   File 1 only. */
void func_00651660(void) {
    Npc *n = gNpcList;

    while (n != NULL) {
        if (n->active == 0) {
            continue;
        }
        if (n->room != gPlayers[gGame.playerNo].room) {
            n = n->next;
            continue;
        }
        Zone_CheckFloorSwitches(n);
        n->flags &= ~0x80;
        if (n->status & 0x80000000) {
            Char_UpdateHeldItem(n);
        }
        remap_actor_substate_after_surface_type_change_candidate(n);
        Char_UpdateFace(n);
        n = n->next;
    }
}
s32 apply_nonlocal_class_one_actor_position_correction_until_D90_expires_candidate(Npc *n);

typedef struct {
    s16 v[4];
} Angles;

#ifdef VERSION_F2
/* File 2 keeps a room number per object, takes a second kind of floor trigger and a third floor argument */
extern s16 D_0023BF0C;
void func_0068AF40(s8 now, s8 prev, u8 unk3);
/* File 2's twins of these keep their address names */
s32 f2_func_0068B150(s8 *area, f32 *pos);
f32 func_0068B270(u8 floor);
void func_005AE270(f32 radius, f32 *pos, Npc *n, s32 kind);
#define RoomObj_FindUnder f2_func_0068B150
#define RoomObj_GetLift func_0068B270
#define Zone_Trigger func_005AE270
#define NPC_MOVE_FLOOR(n, now, prev) func_0068AF40(now, prev, (n)->kind)
#else
#define NPC_MOVE_FLOOR(n, now, prev) RoomObj_MoveChar(now, prev)
#endif

/* Runs every NPC in our scenario for a frame: flags from its record, its step routine, floor triggers, movement,
   collision and the floor it stands on. The others are only hidden.
   @bug: an entry that is not active is skipped without moving to the next one, so the loop would never end.
   match: the floor byte is compared and passed on straight from the member.
   Both games. */
void func_00651340(void) {
    NpcRecord *r;
    Npc *n = gNpcList;
    s8 area;

    while (n != NULL) {
        if (n->active == 0) {
            continue;
        }
        if (n->room != gPlayers[gGame.playerNo].room) {
            n->visible = 0;
            n = n->next;
            continue;
        }
        Char_LinkFace(n);
#ifdef VERSION_F2
        D_0023BF0C = 0;
#endif
        n->collMask = 0x1FFFF;
        *(s32 *)n->unk194 = 0;
        n->usedSlot = 0;
        n->itemEvents = 0;
#ifdef VERSION_F2
        n->unkBB5[1] = 0;
#else
        n->unkB9D[1] = 0;
#endif
        n->moveFlags = 0;
        n->headAngleSet[0] = 0;
        n->headAngleSet[1] = 0;
#ifdef VERSION_F2
        n->unk548 &= ~2;
#endif
        n->status &= VER(0xDDBDFFFF, 0xEBFF77FF);
        n->flags &= ~0x40;
        n->castsShadow = 1;
#ifdef VERSION_F2
        n->unkCAA[3] = 0;
#endif
        if (n->unk31[1] == 0xFF) {
            n->unk31[1] = 0;
        }
        r = &D_003614F0[n->slot];
        if (!(r->flags2 & 1)) {
            n->moveFlags |= 1;
        }
        if (!(r->flags2 & 2)) {
            n->moveFlags |= 4;
        }
        if (r->flags2 & 8) {
            n->status |= VER(0x400000, 0x10000000);
        }
        if (r->flags2 & 0x10) {
            n->unk31[1] = 0xFF;
        }
        *(Vec3 *)n->prevPos = *(Vec3 *)n->pos;
        *(Angles *)n->prevRot = *(Angles *)&n->unk90;
        Character_TurnSphereCentre(n);
        if (n->update != NULL) {
            ((void (*)(Npc *))n->update)(n);
        } else {
            Npc_DispatchCommandStep(n);
        }
        Zone_Trigger(50.0f, n->pos, n, 1);
#ifdef VERSION_F2
        Zone_Trigger(50.0f, n->pos, n, 8);
#endif
        if (apply_nonlocal_class_one_actor_position_correction_until_D90_expires_candidate(n) != 0) {
            Char_UpdateMatrix(n);
            n->moveFlags |= 4;
        } else {
            Char_RotatedDisplacement(n);
            Char_UpdateMatrix(n);
        }
        Char_StepCollSphere(n);
        Actor_QueueTagged(n);
        if (n->flags & 0x08000000) {
            n->flags &= ~0x08000000;
            Character_TurnSphereCentre(n);
        }
        if (RoomObj_FindUnder(&area, n->pos) != 0) {
            n->status |= VER(0x4000, 0x1000000);
            if (n->unkCB0 != area) {
                NPC_MOVE_FLOOR(n, area, n->unkCB0);
                n->unkCB0 = area;
            }
            n->floorY += RoomObj_GetLift(n->unkCB0);
            n->moveFlags |= 1;
        } else {
            if ((n->status & VER(0x4000, 0x1000000)) && !(n->moveFlags & 2)) {
                NPC_MOVE_FLOOR(n, -1, n->unkCB0);
                n->unkCB0 = 0;
            }
            n->status &= VER(~0x4000, ~0x1000000);
        }
        n->unk1028[2] = 0;
#ifdef VERSION_F1_PAL
        FIELD(n, u8, CHR(0x1112)) = 0;
        FIELD(n, u8, CHR(0x1113)) = 0;
#else
        *(u8 *)&n->unk104C[0xC6] = 0;
        n->unk104C[0xC7] = 0;
#endif
        n->hasTarget = 0;
        n = n->next;
    }
}

#pragma push

#pragma optimization_level 4

/* The (first unplaced) NPC record of a model: its hp (if >= 0) and its flags (top bits: 0x80000000
   clear, 0x40000000 set, 0x20000000 assign the low byte); flags2 follows flags 0x10 and 0x40.
   Both games. */
s32 Npc_FindRecord(s32 model, s32 hp, u32 flags) {
    u8 i;
    NpcRecord *r;

    for (i = 0; i < 64; i++) {
        r = &D_003614F0[i];
        if (model == r->model && !(r->flags & 1)) {
            if (hp >= 0) {
                D_003614F0[i].hp = hp;
            }
            if (flags & 0x80000000) {
                D_003614F0[i].flags &= ~(flags & 0xFFFFFFF);
            } else if (flags & 0x40000000) {
                D_003614F0[i].flags |= flags & 0xFFFFFFF;
            } else if (flags & 0x20000000) {
                D_003614F0[i].flags = flags;
            }
            if (D_003614F0[i].flags & 0x10) {
                D_003614F0[i].flags2 |= 0x10;
            } else {
                D_003614F0[i].flags2 &= ~0x10;
            }
            D_003614F0[i].state = 0;
            D_003614F0[i].unk28 = 0;
            if (D_003614F0[i].flags & 0x40) {
                D_003614F0[i].flags2 |= 0x20;
            } else {
                D_003614F0[i].flags2 &= ~0x20;
            }
            break;
        }
    }
    return 0;
}

#pragma pop

/* Both games. */
void func_00652360(void) {
}

#pragma push

#pragma optimization_level 4

/* The NPC of a model (in this variant) is placed at (x, y, z); its map mark shown.
   Both games. */
s32 Npc_PlaceModel(s32 model, s32 x, s32 y, s32 z) {
    u8 i;
    s32 ok;
    NpcRecord *r;

    for (i = 0; i < 64; i++) {
        r = &D_003614F0[i];
        ok = 1;
        if (r->only != 0 && (s8)(s32)r->only - 1 != (random_number(2) & 3)) {
            ok = 0;
        }
        if (model == r->model && ok) {
            D_003614F0[i].flags |= 1;
            D_003614F0[i].unk38[0] = x;
            D_003614F0[i].unk38[1] = y;
            D_003614F0[i].unk38[2] = z;
            D_003614F0[i].state = 0;
            D_003614F0[i].unk28 = 0;
            if (D_003614F0[i].model == 100) {
                if (gOptions.scenario != 1 && D_003614F0[i].mark != 0) {
                    register_unique_room_entity_kind_and_id_in_first_free_slot(1, i);
                }
            } else if (D_003614F0[i].mark != 0) {
                register_unique_room_entity_kind_and_id_in_first_free_slot(1, i);
            }
            break;
        }
    }
    return 0;
}

#pragma pop

#pragma push

#pragma optimization_level 4

/* Where an unplaced NPC of a model will be: its scenario, position and heading.
   Both games. */
s32 set_inactive_auxiliary_descriptor_room_position_and_heading(s32 model, s8 scenario, f32 *pos, u16 heading) {
    u8 i;

    for (i = 0; i < 64; i++) {
        if (model == D_003614F0[i].model && !(D_003614F0[i].flags & 1)) {
            D_003614F1[i].v = scenario;
            *(Vec3 *)D_003614F8[i].v = *(Vec3 *)pos;
            D_00361504[i].v = heading;
            D_0036150E[i].v = 0;
            D_00361518[i].v = 0;
            break;
        }
    }
    return 0;
}

#pragma pop

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* The NPC of a model is no longer placed.
   File 1 only. */
s32 Npc_UnplaceModel(u32 model) {
    u8 i;

    for (i = 0; i < 64; i++) {
        if (model == D_003614F0[i].model) {
            D_003614F0[i].flags &= ~1;
            break;
        }
    }
    return 0;
}

/* The NPC with model id (0xBB4), or NULL.
   Both games. */
Npc *Npc_FindByModel(s32 id) {
    Npc *n;

    for (n = gNpcList; n != NULL; n = n->next) {
        if (n->active && n->npcModel == id) {
            return n;
        }
    }
    return NULL;
}
