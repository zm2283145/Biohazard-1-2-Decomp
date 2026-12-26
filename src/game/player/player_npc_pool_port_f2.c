/* FILE 2 ONLY | game > player > player_npc_pool_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* The room's NPCs (survivors and other people the game moves): characters from the pool gNpcPool (0x1170 bytes each,
   0x1180 in File 2), placed from the 64 NPC records D_003614F0; their update once a frame, and the record changes the
   room scripts make. Frames are 30 a second.

   Games: Both games.
   Versions: Japanese. */

#define D_0023AE88_IS_ARRAY
#define ROOM_ACTOR_ID_IS_INT
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_motion_step.h"
#include "thing.h"
#include "collection_f2.h"
#include "hit_shapes.h"
#include "actor_step.h"
#include "caterpillar_init_f1.h"
#include "engine_sound_decls.h"
#include "game_game_flow_game_setup_decls.h"
#include "game_items_inventory_decls.h"
#include "other_characters_command_steps_decls.h"
#include "other_characters_scripted_jobs_decls.h"
#include "game_player_decls.h"
#include "player_npc_pool_decls.h"
#include "enums/scenario.h"
#include "enums/actor_type.h"
#ifdef VERSION_F2
#include "player_npc_pool_f2_names.h"
#endif

/* An NPC record (0x78 bytes): who appears where, with what (room data). */
typedef struct {
    u8 active;          /* 0x00 */
    u8 scenario;        /* 0x01: the room it is in */
    u8 unk2[2];
    u16 model;          /* 0x04: its NPC model (gNpcModelTable) */
    u8 mark;            /* 0x06: give it a room mark (Room_RegisterActor), so online one player's machine runs it */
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
    u8 unk0[0x1180];
} Actor1170;
#else
typedef struct {
    u8 unk0[0x1170];
} Actor1170;
#endif

extern NpcRecord D_003614F0[0x40];
extern Actor1170 gNpcPool[10];

void refresh_actor_b9b_class_from_flags_and_percentage_candidate(void *o);
Npc *construct_auxiliary_actor_from_owned_template_and_standard_callbacks(u16 model);
s32 Npc_PlaceFromScenario(void);
void Zone_CheckFloorSwitches(Npc *n);
void Char_UpdateHeldItem(Npc *n);
void VER_LABEL(Char_RemapStep, remap_actor_substate_after_surface_type_change_candidate)(Npc *n);
void Char_UpdateFace(Npc *n);
void Char_LinkFace(Person *n);
void Zone_Trigger(f32 r, f32 *pos, void *o, s32 a);
void Char_UpdateMatrix(void *o);
void Char_RotatedDisplacement(void *o);
void Char_StepCollSphere(void *o);
void Actor_QueueTagged(Actor *o);
s32 Grid_FindUnder(s8 *area, f32 *pos);
s32 Npc_FindRecord(s32 model, s32 hp, u32 flags);
s32 set_inactive_auxiliary_descriptor_room_position_and_heading(s32 model, s8 scenario, f32 *pos, u16 heading);

/* Takes a free character from the NPC pool (survivors and other people the game moves) and wipes it, keeping only its
   kind (its slot number, which also picks its model memory). The free ones are kept in a list (D_00386BA0, with
   D_0023BDFC counting them); the one taken goes into the room's chain of NPCs (each points to the one before and
   after it; gNpcList is the first, D_0023BE00 the last): at the front, or at the end when `back` is set.
   Out: the NPC, or nothing (NULL, an empty pointer) when the pool is full. construct_auxiliary_actor_from_owned_template_and_standard_callbacks and the helper characters
   (player_helper_actor.c) use it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
#if 0
Npc *Npc_Alloc(s32 back) {
    Npc *n;
    u8 kind;

    /* Take the last free one (D_0023BDFC counts them) and clear it. */
    if (D_0023BDFC == 0) {
        return NULL;
    }
    D_0023BDFC--;
    n = D_00386BA0[D_0023BDFC];
    kind = n->kind;
    memset(n, 0, sizeof(Actor1170));
    n->kind = kind;
    n->index = (u32)((u8 *)n - (u8 *)gNpcPool) / sizeof(Actor1170);
    /* Into the list: the only one, at the front, or at the end (D_0023BE00 is the last). */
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
#endif

/* Makes a new NPC of model (a row of gNpcModelTable): at the origin, facing ahead, with the model's size, health,
   weight and animation sets, shown in the room the game is in.
   When it runs: when a room's NPCs are placed (Npc_PlaceFromScenario).
   Out: the NPC, or nothing (NULL) when the pool is full.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the model's "shared" byte is tested for 0 when
   the two type numbers are picked, and read as a small whole number when it is stored.
   How the games differ: File 2 also sets the byte at 0x551 to 11 (the body part other characters aim at, as
   update_local_actor_resource_pose_pitch_candidate reads it) and lookBone to 21 (the bone the head looks from).

   Games: Both games.
   Versions: Japanese. */
#if 0
Npc *construct_auxiliary_actor_from_owned_template_and_standard_callbacks(u16 model) {
    Npc *n;
    NpcModelInfo *info;
    u8 i;

    if ((n = Npc_Alloc(1)) == NULL) {
        return NULL;
    }
    /* Who it is, how it is drawn, and its model. */
    info = &gNpcModelTable[model];
    n->active = 1;
    n->character = info->shared == 0 ? 3 : 5;
    n->npcModel = model;
    n->unk4[0] = info->shared == 0 ? 3 : 5;
    n->type = ACTOR_TYPE_NPC;
    n->update = Player_Step;
    /* the in-game draw routine; File 2 names it by its File 1 address */
    n->draw = (void *)VER_LABEL(D_00341EB0, func_00341EB0);
    n->model = (ObjModel *)D_003F3090[n->kind];
    n->form = 0;
    n->held = 0xFF;
    Npc_LoadModelSlot(n->kind, n->npcModel, n->form, n->held);
    n->motionGroup = info->shared;
#ifndef VERSION_F2 /* File 2 has no unkB9A */
    n->unkB9A = info->unk3;
#endif
    /* Health, weight, place and size from its model. */
    n->hp = info->hp;
    n->maxHp = n->hp;
    refresh_actor_b9b_class_from_flags_and_percentage_candidate(n); /* work out fine / caution / danger from its health */
    n->prevCondition = n->condition;
    n->gravity = info->unkC;
    n->damageScale = 1.0f;
    n->walkScale = 1.0f;
    n->weight = get_actor_weight(n);
    n->pos[2] = 0.0f;
    n->pos[1] = 0.0f;
    n->pos[0] = 0.0f;
    n->rot[2] = 0;
    n->rot[1] = 0;
    n->rot[0] = 0;
    n->scale[0] = n->scale[1] = n->scale[2] = info->scale;
    n->pushLocal[2] = 0;
    n->pushLocal[1] = 0;
    n->pushLocal[0] = 0;
    n->pushWorld[2] = 0;
    n->pushWorld[1] = 0;
    n->pushWorld[0] = 0;
    n->moveScale = 1.0f;
    /* its drawing set-up, as every NPC's: its shadow (D_006E7C30), its look (D_006E7C50), its lighting (D_0023AE88)
       and the animation table of its model (D_006E2480) */
    n->unk1A8 = D_006E7C30[0];
    *(Vec4f *)n->unk1AC = *(Vec4f *)*D_006E7C50[0];
    *(Vec4f *)n->unk1BC = *(Vec4f *)n->unk1AC;
    n->unkCB8 = (s32)*D_006E7C50[0];
    n->unkAB0 = D_0023AE88[0];
    n->unk1D8 = D_006E2480[info->unk4];
    n->unk1DC = n->unkAEC;
    n->flags |= 2;
    /* Its animation sets (two kinds, by the model's shared flag) and its parts shown. */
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
        n->partShown[1] = 0;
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
#endif

/* Puts the item of room item slot number `slot` in the character's hand: only an item whose slot has flag 1
   (ItemSlot_TestFlags; what flag 1 marks is not known yet). The item's owner becomes the character (players 1 to 4,
   NPCs their model plus 5; kept in the item slot's owner word, D_003967F8), it is shown in the hand and the held
   weapon kind is worked out again. Slot 0 (no item) does nothing.
   When it runs: when a room script hands an item to someone (script_op_select_resource.c), when an NPC is placed with
   one, and when a saved game puts items back (scores_stats_and_restore.c).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
#if 0
void select_actor_attached_resource_candidate(DrawObjFull *o, s32 slot) {
    s32 owner;

    /* No item, or one whose slot lacks flag 1: nothing. */
    if (slot == 0) {
        return;
    }
    if (ItemSlot_TestFlags(D_003967D2[(u8)slot][0], 1) == 0) {
        return;
    }
    /* In the hand; the owner number: players 1 to 4, NPCs model + 5. */
    o->handItem = slot;
    if (o->type == ACTOR_TYPE_PLAYER) {
        owner = o->kind + 1;
    } else {
        owner = o->npcModel + 5;
    }
    *(s16 *)D_003967F8[o->handItem] = owner;
    ItemSlot_ShowInHand(o->handItem);
    o->weaponKind = Char_GetHeldWeaponKind(o);
}
#endif

/* Clears 24 numbers of a character (four groups of two sets of three, at unkE58; what they hold is not known yet), so
   nothing left from before carries over. Char_ActAppear runs it when a character appears in a room, and
   Npc_PlaceFromScenario when an NPC is placed.

   Games: Both games.
   Versions: Japanese. */
#if 0
void func_005E91A0(Npc *n) {
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            n->unkE58[i][j][0] = 0;
            n->unkE58[i][j][1] = 0;
            n->unkE58[i][j][2] = 0;
        }
    }
}
#endif

/* Answers whether NPC record i's model is one of the four NPC models the room loads (the table D_0048A010 of four
   models per room). Its second input is named `scenario` but holds a room number: its caller passes gOptions.room.
   Out: 1 when it is, else -1.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Places the room's NPCs from their 64 records (D_003614F0): each placed record (flag 1) whose model the room loads
   becomes an NPC with the record's place, heading, health, items and settings. A record with its mark byte set gets a
   room mark (register_unique_room_entity_kind_and_id_in_first_free_slot: the list in player_4.c that says which player's machine runs each person online),
   except model 0x64 in the scenario Outbreak. Each model gets its own update (Npc64_Update and the like; others none,
   so Npc_DispatchCommandStep runs them). A living record in state 1 or 2 starts hidden (state 2: in NPC state 5); a
   dead one (no health) starts in state 4 (flags2 bit 0x20) or 2.
   When it runs: when a room starts (game_setup.c, player_4.c).
   Out: 0.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the "no update" case comes last, and the record
   number is passed to register_unique_room_entity_kind_and_id_in_first_free_slot as it is, without widening it first.

   Games: Both games.
   Versions: Japanese.
   File 2 only. */
s32 Npc_PlaceFromScenario(void) {
    Npc *n;
    NpcRecord *r;
    s32 i;
    s32 k;

    for (r = D_003614F0, i = 0, k = 0; i < 64; i++, r++) {
        /* Only placed records whose model the room loads. */
        if (r->active == 0 || !(r->flags & 1) || func_00652AC0(i, gOptions.room) < 0) {
            continue;
        }
        n = construct_auxiliary_actor_from_owned_template_and_standard_callbacks(r->model);
        /* A room mark when the record says so (not model 0x64 in Outbreak). */
        if (r->model == 0x64) {
            if (gOptions.scenario != SCENARIO_OUTBREAK && r->mark != 0) {
                register_unique_room_entity_kind_and_id_in_first_free_slot(1, i);
            }
        } else if (r->mark != 0) {
            register_unique_room_entity_kind_and_id_in_first_free_slot(1, i);
        }
        /* The record's place, heading, health, items and settings. */
        n->slot = i;
        *(Vec3 *)n->pos = *(Vec3 *)r->pos;
        n->rot[1] = r->heading;
        n->hp = r->hp;
        *(s8 *)&n->variant = r->variant;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(n); /* work out fine / caution / danger from its health */
        n->prevCondition = n->condition;
        n->way = 0x10;
        flMemcpy(n->items, r->unk4C, 4);
        select_actor_attached_resource_candidate((DrawObjFull *)n, r->item);
        VER_LABEL(n->unk1162, n->unk_115D[4]) = 0;
        if (r->flags2 & 0x10) {
            r->flags |= 0x10;
        }
        if (r->flags & 8) {
            n->status |= VER(0x1000000, 0x4000);
        }
        if (r->unk30 < 0) {
            n->state = 0;
        } else {
            n->state = r->unk30;
        }
        n->phase = r->unk28;
        n->room = r->scenario;
        /* settings kept in the record for this NPC's own code (what each number does is not known yet) */
        n->unk102C = 0;
        VER_LABEL(n->unkFD6, n->f2_unkFF4Byte) = 0xFF;
        n->unk1040[0] = r->unk38[0];
        n->unk1040[1] = r->unk38[1];
        n->unk1040[2] = r->unk38[2];
        n->unk1134[0] = r->unk48[0];
        n->unk1134[1] = r->unk48[1];
        n->unk1134[2] = r->unk48[2];
        n->unk1134[3] = r->unk48[3];
        VER_LABEL(n->unk1020, n->unk1022) = r->unk24;
        VER_LABEL(n->unk1154, n->f2_doorTarget) = r->unk21;
        if (n->room == gOptions.room) {
            n->visible = 1; /* drawn */
        } else {
            n->visible = 0; /* not drawn */
        }
        /* Its update, by model (model 0x64's phase from its record). */
#ifdef VERSION_F2
        n->update = NULL;
        switch (n->npcModel) {
        case 0x11:
            if (r->unk2[1] == 1) {
                n->update = func_00703560;
            }
            break;
        case 0x2F:
            n->update = func_00712D10;
            break;
        case 0x37:
            if (r->unk2[1] == 0 || r->unk2[1] == 4) {
                n->update = func_006F80B0;
            }
            break;
        case 0x12:
        case 0x66:
            if (r->unk2[1] == 0) {
                n->update = func_006A07D0;
            }
            break;
        case 0x6A:
            n->update = func_006A07D0;
            break;
        case 0x67:
            n->update = Npc67_Update;
            break;
        case 0x79:
        case 0x7C:
        case 0x84:
            n->update = func_006A54C0;
            break;
        case 0x81:
            n->update = func_00713AC0;
            break;
        case 0xCC:
            n->update = func_006A44C0;
            break;
        case 0xCD:
            if (r->unk2[1] == 1) {
                n->update = func_006A4A10;
            }
            break;
        case 0x49:
            n->unk5 = 0;
            n->update = Npc65_Update;
            break;
        case 0x50:
            n->unk5 = 3;
            n->update = Npc65_Update;
            break;
        case 0x51:
            n->unk5 = 2;
            n->update = Npc65_Update;
            break;
        case 0x53:
            n->unk5 = 3;
            n->update = Npc65_Update;
            break;
        case 0x56:
            n->unk5 = 2;
            n->update = Npc65_Update;
            break;
        case 0x64:
        case 0x65:
            n->unk5 = 1;
            n->update = Npc65_Update;
            break;
        default:
            n->update = NULL;
            break;
        }
#else
        switch (n->npcModel) {
        case 0xC:
            n->update = VER_LABEL(Npc0C_Update, func_00703560);
            break;
        case 0x1D:
            n->update = VER_LABEL(ScriptedNpc_Update, func_00712D10);
            break;
        case 0x64:
            n->update = VER_LABEL(Npc64_Update, func_006A07D0);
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
            n->update = VER_LABEL(Npc64_Update, func_006A07D0);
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
            n->update = VER_LABEL(Npc26_Update, func_006A54C0);
            break;
        case 0xCB:
            n->update = VER_LABEL(NpcCB_Update, func_00713AC0);
            break;
        case 0xCE:
            n->update = VER_LABEL(NpcCE_Update, func_006A44C0);
            break;
        default:
            n->update = NULL;
            break;
        }
#endif
        n->scriptStep[0] = 0;
        n->scriptStep[1] = 0;
        n->scriptStep[2] = 0;
        n->scriptStep[3] = 0;
        /* Its first state: hidden for records in state 1 or 2; the dead start in state 4 or 2. */
        if (n->hp > 0) {
            if (r->state == 2) {
                VER_LABEL(n->unk1154, n->f2_doorTarget) = r->unk21;
                n->visible = 0; /* not drawn */
                n->state = 5;
            } else if (r->state == 1) {
                n->visible = 0; /* not drawn */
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
        /* Clear its records, tell the others, load its data. */
        func_005E91A0(n);
        publish_zero_actor_transition_payload_candidate(n->slot);
        Character_LoadDataBlock(n, 0, k);
        k++;
    }
    VER_LABEL(load_s01_npc00_sound_bank_slot13, load_scenario_sound_bank)(0); /* the NPCs' sounds */
    return 0;
}

/* Once a frame, for each NPC in our player's room: the floor switches it stands on (Zone_CheckFloorSwitches), its
   held item (only when status bit 0x80000000 is set; what sets it is not known yet), which animation its step uses
   (Char_RemapStep) and its face. It first clears its flag 0x80 (not
   known yet) for this frame.
   When it runs: once a frame while you play (game_phase_playing.c, game_setup.c).
   Name: worked out from what it does.
   How the games differ: File 2's own is in player_36_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
#if 0
void func_00651660(void) {
    Npc *n = gNpcList;

    while (n != NULL) {
        /* @bug: the list does not advance here, so an inactive NPC in it would hang the game. */
        if (n->active == 0) {
            continue;
        }
        if (n->room != gPlayers[gGame.playerNo].room) {
            n = n->next;
            continue;
        }
        /* In our room: floor switches, held item, animation remap, face. */
        Zone_CheckFloorSwitches(n);
        n->flags &= ~0x80;
        if (n->status & 0x80000000) {
            Char_UpdateHeldItem(n);
        }
        VER_LABEL(Char_RemapStep, remap_actor_substate_after_surface_type_change_candidate)(n);
        Char_UpdateFace(n);
        n = n->next;
    }
}
#endif

typedef struct {
    s16 v[4];
} Angles;

#ifdef VERSION_F2
#define Grid_FindUnder Grid_FindOccupantUnder
#define Grid_GetLift func_0068B270
#define NPC_MOVE_FLOOR(n, now, prev) func_0068AF40(now, prev, (n)->kind)
#else
#define NPC_MOVE_FLOOR(n, now, prev) Grid_MoveChar(now, prev)
#endif

/* Runs every NPC in our player's room for a frame; the others are hidden.
   When it runs: once a frame while you play (game_phase_playing.c, game_setup.c).
   Steps, for each NPC in the room:
     1. Clear this frame's flags, then set them from its record: unless flags2 bit 1, walls do not stop it; unless bit
        2, nothing can hit it; bit 8, it cannot be hurt (status bit 0x400000 in File 1, 0x10000000 in File 2, the bits
        that stop adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate); bit 0x10, its no-hit time never runs out.
     2. Its update (by model), or the default command steps (Npc_DispatchCommandStep).
     3. The room's zones near it (50 game units), its movement (pushed, or its own), its collision sphere and drawing.
     4. Standing on a box: its height, and the box list follows who stands on it.
   @bug: an entry that is not active is skipped without moving to the next one, so the loop would never end.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the box number it stood on is compared and
   passed on read straight from the NPC, not kept in a variable.
   How the games differ: File 2 also checks zone kind 8, and uses its own room-object calls and status bits.

   Games: Both games.
   Versions: Japanese. */
#if 0
void func_00651340(void) {
    NpcRecord *r;
    Npc *n = gNpcList;
    s8 area;

    while (n != NULL) {
        if (n->active == 0) {
            continue;
        }
        if (n->room != gPlayers[gGame.playerNo].room) {
            n->visible = 0; /* not drawn */
            n = n->next;
            continue;
        }
        /* 1. This frame's flags start clear. */
        Char_LinkFace(&n->person);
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
        n->actionFlags &= ~2;
#endif
        n->status &= VER(0xDDBDFFFF, 0xEBFF77FF);
        n->flags &= ~0x40;
        n->castsShadow = 1;
#ifdef VERSION_F2
        n->loadShown = 0;
#endif
        if (n->noHitTimer == 0xFF) {
            n->noHitTimer = 0;
        }
        /* ...then from its record. */
        r = &D_003614F0[n->slot];
        if (!(r->flags2 & 1)) {
            n->moveFlags |= 1; /* for this frame: walls do not stop it */
        }
        if (!(r->flags2 & 2)) {
            n->moveFlags |= 4; /* for this frame: nothing can hit it */
        }
        if (r->flags2 & 8) {
            n->status |= VER(0x400000, 0x10000000);
        }
        if (r->flags2 & 0x10) {
            n->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        }
        *(Vec3 *)n->prevPos = *(Vec3 *)n->pos;
        *(Angles *)n->prevRot = *(Angles *)&n->rot[0];
        Character_TurnSphereCentre(n);
        /* 2. Its update. 3. Zones, movement, collision, drawing. */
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
            n->moveFlags |= 4; /* for this frame: nothing can hit it */
        } else {
            Char_RotatedDisplacement(n);
            Char_UpdateMatrix(n);
        }
        Char_StepCollSphere(n);
        Actor_QueueTagged(&n->actor);
        if (n->flags & 0x08000000) {
            n->flags &= ~0x08000000;
            Character_TurnSphereCentre(n);
        }
        /* 4. On a box: its height, and the box list follows it. */
        if (Grid_FindUnder(&area, n->pos) != 0) {
            n->status |= VER(0x4000, 0x1000000);
            if (n->unkCB0 != area) {
                NPC_MOVE_FLOOR(n, area, n->unkCB0);
                n->unkCB0 = area;
            }
            n->floorY += Grid_GetLift(n->unkCB0);
            n->moveFlags |= 1; /* for this frame: walls do not stop it */
        } else {
            if ((n->status & VER(0x4000, 0x1000000)) && !(n->moveFlags & 2)) {
                NPC_MOVE_FLOOR(n, -1, n->unkCB0);
                n->unkCB0 = 0;
            }
            n->status &= VER(~0x4000, ~0x1000000);
        }
        /* four of its per-frame numbers cleared for the next frame, among them whether it has a target */
        n->unk1028[2] = 0;
        *(u8 *)&n->unk104C[0xC6] = 0;
        n->unk104C[0xC7] = 0;
        n->hasTarget = 0;
        n = n->next;
    }
}
#endif

#pragma push

#pragma optimization_level 4

/* Finds the first NPC record of `model` that is not placed yet and changes it: its health (when hp is 0 or more) and
   its flags. The top three bits of `flags` say how: 0x80000000 clears the flags named in the rest, 0x40000000 sets
   them, 0x20000000 sets the flags to the whole value. Then flags2 bit 0x10 follows flag 0x10 and bit 0x20 follows
   flag 0x40 (what those two stand for is not known yet; func_00651340 reads bit 0x10 as "never hittable" and
   Npc_PlaceFromScenario bit 0x20 as "starts dead"), and its state and phase start again.
   When it runs: from room script ops 0x8A, 0x8B and 0x8C.
   Out: 0.
   Name: worked out from what it does. The name says "find", but it also changes the record; it is listed for a
   rename.
   Code note: match: (kept this way to rebuild the original exactly) built at optimization level 4 (the pragma
   lines), as the original.

   Games: Both games.
   Versions: Japanese. */
#if 0
s32 Npc_FindRecord(s32 model, s32 hp, u32 flags) {
    u8 i;
    NpcRecord *r;

    for (i = 0; i < 64; i++) {
        r = &D_003614F0[i];
        if (model == r->model && !(r->flags & 1)) {
            /* Health, then the flags by the top bits of flags. */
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
            /* flags2 follows, and the state starts again. */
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
#endif

#pragma pop

/* An empty function: it does nothing in either game. The room set-up calls it (game_setup.c).

   Games: Both games.
   Versions: Japanese. */
#if 0
void func_00652360(void) {
}
#endif

#pragma push

#pragma optimization_level 4

/* Marks the first NPC record of `model` as placed, keeps the point x, y, z in its record, starts its state again, and
   gives it a room mark (register_unique_room_entity_kind_and_id_in_first_free_slot, the list that says which player's machine runs it online) when its mark
   byte is set, except model 0x64 (written 100 here) in the scenario Outbreak. A record tied to one of four variants
   (its `only` byte) counts only when a random draw (0 to 3) matches it.
   When it runs: from room script op 0x88 (one instruction of a room's script) and other scripts (scripts_2.c,
   player_4.c).
   Out: 0.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) built at optimization level 4 (the pragma
   lines), as the original.

   Games: Both games.
   Versions: Japanese. */
#if 0
s32 Npc_PlaceModel(s32 model, s32 x, s32 y, s32 z) {
    u8 i;
    s32 ok;
    NpcRecord *r;

    for (i = 0; i < 64; i++) {
        r = &D_003614F0[i];
        /* A record tied to a variant counts only when the random draw matches it. */
        ok = 1;
        if (r->only != 0 && (s8)(s32)r->only - 1 != (random_number(2) & 3)) {
            ok = 0;
        }
        /* Placed, at the point, state from the start; a room mark when the record says so. */
        if (model == r->model && ok) {
            D_003614F0[i].flags |= 1;
            D_003614F0[i].unk38[0] = x;
            D_003614F0[i].unk38[1] = y;
            D_003614F0[i].unk38[2] = z;
            D_003614F0[i].state = 0;
            D_003614F0[i].unk28 = 0;
            if (D_003614F0[i].model == 100) {
                if (gOptions.scenario != SCENARIO_OUTBREAK && D_003614F0[i].mark != 0) {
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
#endif

#ifdef VERSION_F2
/* Places the NPC whose record has this model and variant, with nothing asked of it; one that only comes at times is
   left out by chance. Returns 0.
   Runs when func_0066EF40 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Npc_PlaceModelVariant(s32 model, s32 variant) {
    u8 i;
    s32 ok;
    NpcRecord *r;

    for (i = 0; i < 64; i++) {
        r = &D_003614F0[i];
        ok = 1;
        if (r->only != 0 && (s8)(s32)r->only - 1 != (random_number(2) & 3)) {
            ok = 0;
        }
        if (variant == r->unk2[1] && model == r->model && ok) {
            D_003614F0[i].flags |= 1;
            D_003614F0[i].unk38[0] = 0;
            D_003614F0[i].unk38[1] = 0;
            D_003614F0[i].unk38[2] = 0;
            D_003614F0[i].state = 0;
            D_003614F0[i].unk28 = 0;
            if (D_003614F0[i].model == 100) {
                if (gOptions.scenario != SCENARIO_OUTBREAK && D_003614F0[i].mark != 0) {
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
#endif

#pragma pop

#pragma push

#pragma optimization_level 4

/* Sets where the first unplaced NPC record of `model` will appear: its room (the record's byte called scenario,
   D_003614F1), its place (D_003614F8) and its heading (D_00361504), and clears two more of its numbers (D_0036150E and
   D_00361518: its state and its phase, by the record's layout). These are the fields of the same records,
   D_003614F0, reached by name one by one.
   When it runs: from room script op 0x89.
   Out: 0.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) built at optimization level 4, and each field is
   written through its own name, as the original.

   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

#pragma pop

/* Takes the first NPC record of model off the placed list (clears flag 1). A room script uses it (scripts_2.c).
   Out: 0.
   Name: worked out from what it does.
   How the games differ: File 2's own is in player_36_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
#endif

/* Answers the active NPC of model id, or NULL. The talk conditions and the room items use it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
#if 0
Npc *Npc_FindByModel(s32 id) {
    Npc *n;

    for (n = gNpcList; n != NULL; n = n->next) {
        if (n->active && n->npcModel == id) {
            return n;
        }
    }
    return NULL;
}
#endif

/* The default update of an NPC (its command states, state): 0 resets its steps and shows it, 1 starts it talking
   (tick_actor_related_record_retry_sequence_candidate), 2 keeps talking while it lives and tells the others when it is hurt (state 3) or dead
   (state 4), 3 waits for that to settle, 5 goes back to its saved pose, 7 talks; 4 and 6 do nothing. Then, unless its
   byte unkFF7 (File 2: the byte 4 further on) is set, the short form of a character's step (service_actor_resource_and_pose_helpers_without_action_dispatch_candidate), its
   regular messages to the other machines (schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate), and an update that does nothing in the
   original (actor_command_post_update_original_noop). When it runs: once a frame for each NPC without its own update
   (func_00651340), and from the NPC commands. @bug: case 0 lacks a break and falls into case 1, and case 2's hurt/dead
   branch falls into case 3.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
#if 0
void Npc_DispatchCommandStep(Npc *n) {
    s32 life;

    switch (n->state) {
    case 0:
        /* Reset its steps and show it. */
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
        if (!(n->status & VER(0x80000, 0x8000000))) {
            if (n->way != 0) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->wayStep[0] = 0;
            }
            n->way = 0;
            n->visible = 1; /* drawn */
        }
        /* fall through */
    case 1:
        /* Start talking. */
        n->scriptStep[3] = 0;
        n->scriptStep[2] = 0;
        n->scriptStep[1] = 0;
        n->scriptStep[0] = 0;
        n->act[3] = 0;
        n->act[2] = 0;
        n->act[1] = 0;
        n->act[0] = 0;
        n->state = 2;
        n->visible = 1; /* drawn */
        tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)&n->unk_104C[0x58]);
        break;
    case 2:
        /* Talk while it lives; hurt: state 3, dead: state 4, and the others are told. */
        life = Npc_GetLifeState(n);
        if (life == 0) {
            Command_RouteResult(n);
            tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)&n->unk_104C[0x58]);
            break;
        }
        if (life == 1) {
            n->state = 3;
        } else {
            n->state = 4;
            n->hp = 0; /* no health left */
            publish_zero_actor_transition_payload_candidate(n->slot);
        }
        Npc_SendActionToOthers(n, 0);
        /* fall through */
    case 3:
        poll_actor_command_transition_and_route_primary_state_candidate(n);
        break;
    case 5:
        tick_actor_saved_transform_restore_sequence_candidate(n);
        break;
    case 6:
        break;
    case 7:
        tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)&n->unk_104C[0x58]);
        break;
    case 4:
        break;
    }
    /* Then the short form of its step (unless unkFF7 is set), its messages to the other machines, and the empty
       update. */
    if (n->unkFF7[0] == 0) {
        service_actor_resource_and_pose_helpers_without_action_dispatch_candidate((DrawObjFull *)n);
    }
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}
#endif
