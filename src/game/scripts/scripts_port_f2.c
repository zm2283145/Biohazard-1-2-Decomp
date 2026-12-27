/* FILE 2 ONLY | game > scripts > scripts_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's room script machine reset and many of its room script ops (instructions of the small program each room
   carries to run its events): lights, item places, items, zones, sounds, players and enemies. Each op gets the
   numbers that follow its code (args[0], args[1] ...) and answers 0 to go on, 1 when it set the next instruction
   itself, or 2 when it jumped. An "if" op that fails skips to its else or endif. A zone is an invisible area of the
   room; kind 5 zones are spots the player can check. The file ends with a few Thanatos and enemy steps placed here.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "script.h"
#include "options.h"
#include "enemy.h"
#include "item.h"
#include "vu0.h"
#include "effect.h"
#include "job.h"
#include "thing.h"
#include "actorm.h"
#include "game.h"
#include "talkcond.h"
#include "zone.h"
#include "sce.h"
#include "cri.h"
#include "alpha_hunter_actions.h"
#include "engine_not_sorted_yet_decls.h"
#include "game_items_inventory_decls.h"
#include "game_scripts_decls.h"
#include "shared_decls.h"
#include "enums/character.h"
#include "game_items_room_items_decls.h"
#include "game_enemies_thanatos_decls.h"

extern u8 D_0023AD18[];

typedef struct {
    u8 key; /* 0x00 */
    u8 pad1[3];
    u8 unk4; /* 0x04 */
    u8 pad5[3];
    u8 unk8; /* 0x08 */
} PlayerRowOp;

/* A room script, as far as its counters by difficulty. */
typedef struct {
    u8 unk0[0x30];
    s32 (*counts)[16];
} ScriptCounts;
extern s8 D_0023BE14;
extern u8 gPlayers[];
extern NpcRecord D_003614F0[];
extern u8 D_00491290[];
#define D_00491291 (*(u8 *)&D_0048BF51)
extern u16 D_004776E0[][32];    /* counters of the rooms */
extern u16 D_007253B0[][16];    /* counters by difficulty that all rooms use */
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);

/* The operands of the script ops func_0066C950 and func_0066CA50. */
typedef struct {
    u8 b; /* 0x00 */
    u8 pad1[3];
    s16 a; /* 0x04 */
    u8 pad6[2];
    s16 c; /* 0x08 */
    u8 pad0A[2];
    u32 hundredths; /* 0x0C */
} FxOp;
void func_00595390(f32 scale, s32 a, s32 b, s32 c, s32 mode);
ItemSlot *ItemPlace_Take(s16 place);

ItemSlot *ItemPlace_SetGlint();
ItemSlot *ItemPlace_SetNoGlint();
#define D_0048C026 (*(u8 *)&D_0048C026)

/* A thing (File 2's is 0xDB0 bytes) with the two bytes Scr_MoveEnemy looks for. */
typedef struct {
    s8 active; /* 0x000 */
    u8 pad001[0x38 - 0x1];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x92 - 0x44];
    s16 rotY; /* 0x092 */
    u8 pad094[0xBC1 - 0x94];
    u8 unkBC1; /* 0xBC1 */
    u8 unkBC2; /* 0xBC2 */
    u8 padBC3[0xDB0 - 0xBC3];
} ActorRowF2;

/* The operands of Script_SetItemCount: an item id and a count. */
typedef struct {
    u16 id; /* 0x00 */
    u8 pad2[2];
    s16 count; /* 0x04 */
} ItemCountOp;
extern ActorRowF2 gEnemyPool[0x32];
extern u8 D_003632F0[];
void reset_collision_proxy_type_five_contact_status_fields_candidate(Zone *z);
void create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(Zone *z);
ItemInfo *ItemSlot_GetInfo(u8 item);

extern u8 D_0048AFB2[];

/* Turns on mark number `bit` (0 to 15) of a set of 16 on/off marks kept in one number. Its only caller,
   Script_SetRoomBit (room script op 0x4E, below), uses it to mark the room the player is in.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
static inline void SetAreaFlag(u16 *flags, u32 bit) {
    *flags |= 1 << bit;
}
typedef struct {
    f32 v[4];
} Vec4F;
extern f32 **D_007350EC[];
extern s32 D_0074CAF0[];

typedef struct {
    s32 c[2];
} Pair;
extern Pair D_0048BF00[];
extern u8 D_0049135E[];

/* The type-5 zone fields File 2 keeps at other offsets than zone.h's. */
typedef struct {
    u8 pad0[0x68];
    s16 half; /* 0x68 */
    s16 unk6A; /* 0x6A */
    u8 value; /* 0x6C */
} ZoneF2Contact;

void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate(void *task);

void Effect_SpawnFromRequest(void);
s32 func_0066FC30(s32 unused);
s32 func_00674190(s32 unused);
s32 func_00674360(s32 unused);
s32 func_00674380(s32 unused);

typedef struct {
    s8 active;
    u8 unk1;
    u8 id;
    u8 unk3[0x1D];
    s32 flags;
    u8 unk24[0x1C];
} ExtraSlot;

extern ExtraSlot gRoomObjects[16];
void set_first_matching_record2e(s32 a, s32 b, s32 c);
void EnemySet_SetReleased(s32 a, s32 b, s32 c);
extern void (*jtbl_24A2A0)(Thing *t);
extern void (*jtbl_24A2A8)(Thing *t);
extern void (*jtbl_24A32C)(Thing *t);
extern void (*jtbl_24A338)(Thing *t);
extern void (*jtbl_0074C860[])(Thing *t);

/* Resets File 2's room script machine (the part that reads a room's script and runs its ops) before a room's script
   starts, so nothing from the last room carries over. Steps:
   - threads 0 and 4 (scripts that run side by side) start at an empty script (D_0023AD18) with no wait;
   - the three pairs of numbers at 0x90 of the machine are cleared (what they hold is not known yet);
   - the room script is allowed to run (gOptions.unk28 1; nothing runs while it is 0);
   - the eight script variables are cleared, and the eight delayed flags (flags the script sets after a wait) are
     emptied (-1) and numbered 0 to 7.
   The player sees nothing; the next room's events start from a clean state. No caller has been found yet, in C or
   in the disassembly (File 1's copy, Script_ResetRunner, runs when a room with no script loads).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Script_ResetThreads(void) {
    s32 i;
    s32 j;

    gScript.wait[0] = 0;
    gScript.wait[4] = 0;
    gScript.pc[0] = (u32 *)D_0023AD18;
    gScript.pc[4] = (u32 *)D_0023AD18;
    for (i = 0; i < 3; i++) {
        gScript.unk90[i][0] = 0;
        gScript.unk90[i][1] = 0;
    }
    gOptions.unk28 = 1;
    for (j = 0; j < 8; j++) {
        (&gScript.unkC8)[j] = 0;
        gScript.unkA8[j] = -1;
        *(u8 *)((u8 *)&gScript + j + 0xE8) = j;
    }
}
#endif

#pragma push
#pragma optimization_level 4 /* match: at the file's level the counters take other registers */
/* Copies the lists of a room script into D_0048AC10: the area each room is in, then for three groups of enemies the
   type, the kind and the areas, and the models by area. All enemies of the areas are marked as not made yet.
   Runs when Script_StartRoomScript calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Script_LoadSceneTables(u32 *script) {
    s32 k;
    u16 *p;
    u16 *q;
    s32 j;

    p = (u16 *)script[8];
    for (j = 0; *p != 0xFF; j++) {
        D_0048AC10.area[0][j] = *p;
        p++;
    }
    for (k = 0; k < 3; k++) {
        p = (u16 *)script[k + 9];
        D_0048AC10.type[k] = p[0];
        j = 0;
        D_0048AC10.sub[k] = p[1];
        p += 2;
        for (; *p != 0xFF; j++) {
            D_0048AC10.area[k + 1][j] = *p;
            p++;
        }
    }
    for (k = 0; k < 3; k++) {
        q = (u16 *)script[k + 13];
        for (j = 0; *q != 0xFFFF; j++) {
            D_0048AC10.model[k][j] = *q;
            q++;
        }
    }
    memset(&D_0048A010, 0xFF, 0x800);
}
#pragma pop

/* Starts a room's script: threads 0 and 4 begin at its routines 0 and 4, the sound slots are cleared, the offsets in
   its head become addresses, and its tables are loaded.
   No caller found yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Script_StartRoomScript(void) {
    s32 i;
    s32 j;
    s32 *script;

    gScript.wait[0] = 0;
    gScript.entry[0] = 0;
    gOptions.unk28 = 1;
    gScript.entry[4] = 4;
    gScript.wait[4] = 0;
    for (i = 0; i < 3; i++) {
        gScript.unk90[i][0] = 0;
        gScript.unk90[i][1] = 0;
    }
    for (j = 0; j < 8; j++) {
        (&gScript.unkC8)[j] = 0;
        gScript.unkA8[j] = -1;
        *(u8 *)((u8 *)&gScript + j + 0xE8) = j;
    }
    script = (s32 *)gOptions.script;
    for (i = 0; i < 32; i++) {
        if (script[i] != 0) {
            script[i] += (s32)script;
        }
    }
    gScript.pc[0] = (u32 *)script[gScript.entry[0]];
    gScript.pc[4] = (u32 *)script[gScript.entry[4]];
    gScript.base[0] = (u32 **)script;
    gScript.base[4] = (u32 **)script;
    Room_FillCellsByDifficulty();
    Script_LoadSceneTables((u32 *)script);
}

/* Room script op 0x00, and every unused op code: does nothing, as Scr_Nop does in File 1. Returns 0 (the script goes
   on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_NopF2(void) {
    return 0;
}
#endif

/* Room script op 0x16: starts a camera move (func_00595390, File 2's form of Camera_AskForKind5View: the task behind
   the camera shakes and scripted camera steps) with the op's three numbers and a strength given in hundredths (100
   is 1.0), in mode 0. What each number does to the camera has not been checked. File 1's op 0x16 is Scr_CameraView.
   Returns 0 (the script goes on).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_0066C950(FxOp *op) {
    func_00595390((f32)op->hundredths / 100.0f, op->a, op->b, op->c, 0);
    return 0;
}
#endif

/* Room script op 0x18: the same camera move as op 0x16 (func_0066C950, above), in mode 1. How mode 1 looks different
   on screen has not been checked. Returns 0 (the script goes on).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_0066CA50(FxOp *op) {
    func_00595390((f32)op->hundredths / 100.0f, op->a, op->b, op->c, 1);
    return 0;
}
#endif

/* Room script op 0x20: switches the room to light set args[0]. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_SelectLightSetF2(u8 *arg) {
    RoomLightSet_Select(*arg);
    return 0;
}
#endif

/* Room script op 0x23: turns on light args[0] of the room's light set. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_LightOnF2(u8 *arg) {
    RoomLightSet_LightOn(*arg);
    return 0;
}
#endif

/* Room script op 0x24: turns off light args[0] of the room's light set. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_LightOffF2(u8 *arg) {
    RoomLightSet_LightOff(*arg);
    return 0;
}
#endif

/* Room script op 0x30: puts the item back at item place args[0]. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_RestoreItemF2(s16 *arg) {
    ItemPlace_Restore(*arg);
    return 0;
}
#endif

/* Room script op 0x31: takes away the item at item place args[0], as if picked up. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_TakeItemF2(s16 *arg) {
    ItemPlace_Take(*arg);
    return 0;
}
#endif

/* Room script op 0x32: makes the item at item place args[0] show. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_ShowItemF2(s16 *arg) {
    ItemPlace_Show(*arg);
    return 0;
}
#endif

/* Room script op 0x37: turns the glint (the sparkle on an item you can pick up) of item place args[0] on or off
   (args[1]). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Script_SetItemGlint(u8 *p) {
    ItemPlace_SetGlint(*(s16 *)p, *(s8 *)(p + 4));
    return 0;
}
#endif

/* Room script op 0x38: gives player args[0] item args[1] (count args[2]): you see it appear in their items. The item
   is made first (ItemSlot_NewOwned), then put in the player's first empty place: ids 0x190 to 0x1A1 (400 to 417) go
   in their list of 32 extra items, other ids in their four item places. Nothing happens for a negative player or
   id, or when no item could be made. For a player number past the players, or a player not in play, the item is
   still made but put in no place.
   @bug: the item is made before the test for a player in play, so such a call leaves an owned item nobody carries.
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_GiveItemToPlayer(s16 *op) {
    ItemSlot *slot;
    ActorAltF2 *player;
    s32 j;
    s16 who;
    s16 count;
    s16 item;

    who = op[0];
    item = op[2];
    count = op[4];
    if (who < 0 || item < 0) {
        return 0;
    }
    slot = ItemSlot_NewOwned(who, item, count);
    if (slot == NULL) {
        return 0;
    }
    if (who < D_0023BE14) {
        player = (ActorAltF2 *)(gPlayers + who * 0x1100);
        if (*(s8 *)player == 0) {
            return 0;
        }
        /* Extra items go in the extra list; the rest in the four item places. */
        if (item >= 0x190 && item < 0x1A2) {
            for (j = 0; j < 32; j++) {
                if (player->unkC98[j] == 0) {
                    player->unkC98[j] = slot->index;
                    break;
                }
            }
        } else {
            for (j = 0; j < 4; j++) {
                if (player->unkC94[j] == 0) {
                    player->unkC94[j] = slot->index;
                    break;
                }
            }
        }
    }
    return 0;
}
#endif

/* Room script op 0x39: as op 0x38, for every active player whose character is args[0]; each gets one. When one item
   cannot be made it stops there, and the players after it get none. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_GiveItemToCharacter(s16 *op) {
    s32 i;
    s16 count;
    ItemSlot *slot;
    s32 j;
    s8 who;
    ActorF2 *player;
    s16 item;

    who = op[0];
    item = op[2];
    count = op[4];
    if (who < 0 || item < 0) {
        return 0;
    }
    player = (ActorF2 *)gPlayers;
    for (i = 0; i < D_0023BE14; i++, player = (ActorF2 *)((u8 *)player + 0x1100)) {
        if (player->active != 0 && player->set == who) {
            slot = ItemSlot_NewOwned(i, item, count);
            if (slot == NULL) {
                return 0;
            }
            if (item >= 0x190 && item < 0x1A2) {
                for (j = 0; j < 32; j++) {
                    if (((ActorAltF2 *)player)->unkC98[j] == 0) {
                        ((ActorAltF2 *)player)->unkC98[j] = slot->index;
                        break;
                    }
                }
            } else {
                for (j = 0; j < 4; j++) {
                    if (((ActorAltF2 *)player)->unkC94[j] == 0) {
                        ((ActorAltF2 *)player)->unkC94[j] = slot->index;
                        break;
                    }
                }
            }
        }
    }
    return 0;
}
#endif

/* Room script op 0x3A: gives an NPC (a computer-run person who is not a player) item args[1] (count args[2]). It
   makes the item once, then puts it in the first empty of the four item places of each NPC record (the game's list
   of the 64 NPCs it knows) with number args[0] and kind args[3] (both as the room data numbers them). Returns 0 (the
   script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_GiveItemToNpc(s16 *op) {
    s16 id;
    ItemSlot *slot;
    s32 i;
    s32 j;
    NpcRecord *rec;
    s16 kind;
    s16 count;
    s16 item;

    id = op[0];
    item = op[2];
    count = op[4];
    kind = op[6];
    if (id < 0 || item < 0) {
        return 0;
    }
    slot = ItemSlot_NewOwned(id + 4, item, count);
    if (slot == NULL) {
        return 0;
    }
    rec = D_003614F0;
    for (i = 0; i < 64; i++, rec++) {
        if (rec->used != 0 && rec->unk4 == id && rec->unk3 == kind) {
            for (j = 0; j < 4; j++) {
                if (rec->unk4C[j] == 0) {
                    rec->unk4C[j] = slot->index;
                    break;
                }
            }
        }
    }
    return 0;
}
#endif

/* Room script op 0x4E: turns on mark args[0] (0 to 15) of the room the player is in: the second of the six words the
   room-state table keeps for each room (gRoomState; D_0048AFB2 is that word of room 0, and gOptions.room picks the
   room). What this word's marks show in the game is not known yet. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Script_SetRoomBit(s32 *args) {
    SetAreaFlag((u16 *)(D_0048AFB2 + *(u16 *)&gOptionsRoom * 12), args[0]);
    return 0;
}
#endif

/* Room script op 0x57: resets and switches on every message spot (a kind 5 zone: a spot the player can check to get
   a message) with id args[0]. It gives it the message args[1], the room camera to switch to args[2] (File 2 keeps it
   at 0x6C), and a number the camera switch also gets, args[3]. You then see that message when you check the spot.
   Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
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
                ((ZoneF2Contact *)z)->value = b;
                FIELD(z, u16, 0x56) = w;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}
#endif

/* Room script op 0x61: kills our own player (kill_player_actor; the first player offline): you see them fall dead.
   args[0] is not a player number: with 1, their health and state are put back right after. Returns 0 (the script
   goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 f2_func_0066E500(u32 *args) {
    kill_player_actor(args[0]);
    return 0;
}
#endif
/* Room script op 0x68: for each player playing character args[0], sets their entry (row) in the world state's
   player list, which says where they go next: room args[1], entry point args[2], not placed there yet. When that
   player is us, it also raises the mark that we move room (D_00491290). As File 1's
   script_op_queue_actor_type_control. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Script_SetPlayerRow(PlayerRowOp *op) {
    s32 i;
    u8 first;
    u8 key;
    u8 zone;
    u8 second;

    key = op->key;
    first = op->unk4;
    second = op->unk8;
    zone = gGamePlayerNo[0];
    for (i = 0; i < 4; i++) {
        if (key == ((ActorF2 *)(gPlayers + i * 0x1100))->set) {
            D_0048AC10.players[i].placed = 0;
            D_0048AC10.players[i].room = first;
            D_0048AC10.players[i].point = second;
            if (zone == ((ActorF2 *)(gPlayers + i * 0x1100))->kind) {
                D_00491290[0] = 1;
            }
        }
    }
    return 0;
}

/* Room script op 0x73: plays sound args[0]. args[1] says where from: 0 nowhere in particular, 1 at player args[2] (4 is
   ours), 2 at the point args[2], args[3], args[4] (game units). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_PlaySound(s32 *op) {
    f32 pos[3];
    s32 who;
    s32 sound;

    sound = op[0];
    /* Where the sound comes from. */
    switch (op[1]) {
    case 0:
        request_bank2_sound_remapped(NULL, sound);
        break;
    case 1:
        who = op[2];
        if (who == 4) {
            who = gGamePlayerNo[0];
        }
        request_bank2_sound_remapped(((ActorF2 *)(gPlayers + who * 0x1100))->pos, sound);
        break;
    case 2:
        pos[0] = op[2];
        pos[1] = op[3];
        pos[2] = op[4];
        request_bank2_sound_remapped(pos, sound);
        break;
    }
    return 0;
}
#endif
#ifdef NON_MATCHING

/* Room script op 0x8E: takes NPC args[0] (200 and up: one of the room's own) out of the room. First it switches off
   the NPC's record of kind args[1] (func_00663960); only when there is such a record does the NPC leave. Returns 0
   (the script goes on).
   Code note: a draft (written but not yet rebuilding the original exactly); the normal build uses the original code.
   It differs only in which working slots of the processor hold the numbers.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Script_RemoveNpc(u32 *op) {
    u32 id;
    s32 i;

    id = op[0];
    if (id >= 0xC8) {
        id = gRoomNpcIds[id] + 0xC8;
    }
    if (func_00663960(id, op[1]) != 0) {
        for (i = 0; i < 64; i++) {
            if (D_003614F0[i].unk4 == id) {
                unregister_first_room_entity_matching(1, i);
                break;
            }
        }
    }
    return 0;
}
#endif
#endif

/* Room script op 0x93: starts a task (a small job the game runs every frame until it ends) that moves one of the
   room's models along a set path (tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate): you see a door, lift or other room part move. args[0]
   picks the model from the script file's model list, args[2] picks the path from its path list, and args[3] is how
   many frames (30 a second) the task waits before it starts. args[1] is stored in the task too (byte 4), but the
   path code does not read it. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 script_op_create_resource_callback_task_6b7000(u8 *args) {
    u8 *e;
    u8 *w;

    if ((e = create_callback_task(0,
        tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate)) != NULL) {
        w = gOptions.script + 0x8000;
        e[6] = (*(u8 **)(w + 4))[args[0]];
        bind_model_slot_to_external_pose_and_copy_current_pose(e[6], e + 0x30);
        e[4] = *(s32 *)(args + 4);
        *(u8 **)(e + 0x24) = w + (*(s32 **)(w + 0x10))[args[8]];
        *(s16 *)(e + 0x10) = *(s32 *)(args + 0xC);
    }
    return 0;
}
#endif

/* Room script op 0xA9: starts an effect named by the op's own five numbers (Effect_SpawnFromRequest reads them):
   args[0] the kind (0 an effect group that lasts args[4] frames; 1 two effects, the second 3 frames later; 2 one
   effect after 26 frames, about 0.9 seconds) and args[1] to args[3] the point (game units). Returns 0 (the script goes
   on).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_0066FC30(s32 unused) {
    Effect_SpawnFromRequest();
    return 0;
}
#endif

/* Room script op 0xC6: unlocks the room object (a box, shelf or other movable thing) with id args[0] (0 to 15): it
   clears the value 0x10 in its flags, which stops pushes (Grid_IsSideFree), so you can push it again. Returns 0 (the
   script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 f2_func_00670410(u32 *args) {
    s16 i;
    ExtraSlot *s;
    s32 id = (u8)args[0];

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags &= ~0x10;
            break;
        }
    }
    return 0;
}
#endif

/* Room script op 0xC9: frees the room object with id args[0] (0 to 15): it clears the value 0x40 in its flags, which
   holds it still so no one can climb onto it (Grid_CanStepOn). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Script_ClearGridFlag40(u32 *args) {
    s16 i;
    ExtraSlot *s;
    s32 id = (u8)args[0];

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags &= ~0x40;
            break;
        }
    }
    return 0;
}
#endif

/* Room script op 0xE9, an if on a use counter (D_0048BF00: numbers the scenario's scripts count down, such as
   how many more times something may be used; what each counts depends on the scenario's script). Offline each player
   has their own; online all share player 0's. With args[1] not 0 it passes while counter args[0] is above 0 and takes
   one off; with args[1] 0 it passes when the counter is 0, and a counter above 0 loses one and fails. When the test
   fails it skips to the matching else or endif and returns 2 (the script reads on from there); when it passes it
   returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 script_op_condition_consume_session_counter(u32 *args) {
    s32 idx;
    s32 flag;
    s32 p;
    s32 *c;

    idx = args[0];
    flag = args[1];
    gScriptIfDepth[D_0048BF51[0]]++;
    /* Offline, each player has their own counters; online, player 0's are used. */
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
#endif

/* Room script op 0xED, an if on two on/off flags with the same number args[0]. The world state keeps eight banks of
   512 flags (banks 0 to 2: each of the first three characters' first set of room script flags; 3 to 5 their second
   set). The first flag counts on through the banks from bank 0 (a number under 512 is the first character's first
   set); the second is the same number in bank 3, the first character's second set. With args[1] not 0 it
   passes only when the first is set and the second clear; with args[1] 0 it is the opposite: it fails only when the
   first is set and the second clear.
   When the test fails it skips to the matching else or endif and returns 2 (the script reads on from there); when it
   passes it returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 script_op_condition_alternate_flag_transition_pair(u32 *args) {
    u32 n;
    s32 v;
    u32 w;

    n = args[0];
    v = args[1];
    gScriptIfDepth[D_0048BF51[0]]++;
    if (v != 0) {
        if ((1 << (n & 0x1F)) & D_0048AC10.flags[n >> 5]) {
            w = D_0048AC10.flagBanks[3][n >> 5];
            if (w & (1 << (n & 0x1F))) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((1 << (n & 0x1F)) & D_0048AC10.flags[n >> 5]) {
            w = D_0048AC10.flagBanks[3][n >> 5];
            if ((w & (1 << (n & 0x1F))) == 0) {
                Script_SkipFalseIf();
                return 2;
            }
        }
    }
    return 0;
}
#endif

/* Room script op 0xF1: turns on room switch args[0] of the four kept in the room word D_003938E8 (switches 28 to 31
   of its 32; the jobs that slide pairs of doors use the same ones; set_indexed_upper_scene_render_mask_bit_candidate). What each changes on
   screen has not been checked. Returns 0 (the script goes on).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 f2_func_00671430(u32 *args) {
    set_indexed_upper_scene_render_mask_bit_candidate(args[0]);
    return 0;
}
#endif

/* Room script op 0xF2: sets one of the room counters (D_004776E0: 32-number rows; row args[0], number args[1]) to a
   value that depends on the difficulty: args[2] under 100 picks one of 16 from the game's own table (D_007253B0),
   100 and up one of 16 from the scenario's table. The room's scripts and jobs count these down, for example a wait
   before something happens, so harder games can get other times. File 2's copy of script_op_set_room_timer.
   Returns 0 (the script goes on).
   Runs as entry 242 of the table that Script_RunThread reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 script_op_set_room_timer(s32 *op) {
    s32 table = op[0];
    s32 index = op[1];
    s32 source = op[2];

    if (source < 100) {
        D_004776E0[table][index] = D_007253B0[gGame.difficulty][source & 0xF];
    } else {
        D_004776E0[table][index] = ((ScriptCounts *)gOptions.script)->counts[gGame.difficulty][(source - 100) & 0xF];
    }
    return 0;
}
#endif

/* Room script op 0x106: sets where player args[0] (4 is ours) stands to go through a door, the point args[1], args[2],
   args[3] (game units), and the way they face, args[4] (0x1000 is a full turn). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_SetDoorStandPoint(u32 *op) {
    s32 who;
    ActorF2 *player;

    who = op[0];
    if (who == 4) {
        who = gGamePlayerNo[0];
    }
    player = (ActorF2 *)(gPlayers + who * 0x1100);
    player->standPos[0] = (f32)op[1];
    player->standPos[1] = (f32)op[2];
    player->standPos[2] = (f32)op[3];
    player->standHeading = (s16)op[4];
    return 0;
}
#endif

/* Room script op 0x123, an if on mark args[0] of the 512 marks that trigger zones turn on and off when someone walks
   into them (D_00719628; the names say timer, but the zones are what set them). It passes when the mark is
   on and args[1] is not 0, or off and args[1] is 0. Timer numbers from 0x200 (512) always fail. When the test fails it
   skips to the matching else or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_IfTimerRunning(u32 *op) {
    u32 id;
    s32 expected;
    u32 *p;

    id = op[0];
    expected = op[1];
    gScriptIfDepth[D_00491291]++;
    if (id >= 0x200) {
        Script_SkipFalseIf();
        return 2;
    }
    if (expected != 0) {
        p = &D_00719628[id >> 5];
        if (!(*p & (1 << (id & 0x1F)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        p = &D_00719628[id >> 5];
        if (*p & (1 << (id & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}
#endif

/* Room script op 0x131: switches on every message spot (kind 5 zone, see op 0x57) with id args[0]. For each:
   1. when it was off, starts its sparkle (the repeating glint that shows a spot to check);
   2. resets it (reset_collision_proxy_type_five_contact_status_fields_candidate) and switches it on;
   3. takes 1 off its priority number (the lowest number wins when spots overlap);
   4. gives it the message args[1], the flag that ends it, and the message args[3] shown once that flag is set. The
      flag is a random pick: the low 16 bits of args[2], plus a random number cut down by the top 8 bits of args[2]
      (only the bits set there are kept).
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Script_StartRandomContactZone(u32 *args) {
    Zone *z;
    s32 id;
    u16 a;
    u16 c;
    s32 packed;
    s32 b;

    id = args[0];
    a = args[1];
    packed = args[2];
    c = args[3];
    b = (packed & 0xFFFF) + ((((u32)packed & 0xFF000000) >> 24) & random_number(0));
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                if (z->on == 0) {
                    create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(z);
                }
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk32--;
                z->unk50 = a;
                z->unk52 = b;
                z->unk54 = c;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}
#endif

/* Room script op 0x134: resets and switches on every message spot (kind 5 zone, see op 0x57) with id args[0], and
   fills five of its fields: args[1] at 0x74 (in File 1's layout: what checking the spot sets, -1 nothing, 0 an event
   flag, 1 a player flag), args[2] at 0x70 (in File 1's layout: which flag), args[3] at 0x50 (the message), args[4]
   at 0x68 (not known yet), and 0 at 0x6A (in File 1's layout: how many messages follow). It fills other fields than
   op 0x57, which sets the camera instead. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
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
                ((ZoneF2Contact *)z)->half = h;
                ((ZoneF2Contact *)z)->unk6A = 0;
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
#endif

/* Room script op 0x153, an if on how many players carry the mark args[0] (a number each player keeps, at 0x1E2; what
   sets it in the game is not known yet). Any args[2] other than 0 or 1 always passes. With args[0] -1 the count is all
   the players, which must be args[1]. Otherwise args[1] is the number wanted: 1 to 4 counts the marked players in the
   game, 6 all of them; 7 to 10 (6 added) counts the marked players out of the game instead; 5 is "at least one". The if
   passes when the count is right and args[2] is 1, or wrong and args[2] is 0. When the test fails it skips to the
   matching else or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_IfPlayerCount(s32 *op) {
    s32 id;
    s32 mode;
    u32 want;
    s32 count;
    u32 i;
    s32 miss;
    s32 hit;
    ActorF2 *player;
    s32 res;

    count = 0;
    hit = 1;
    miss = 0;
    id = op[0];
    want = op[1];
    mode = op[2];
    gScriptIfDepth[D_00491291]++;
    if (id == -1) {
        if (want == *(u32 *)&D_0023BE14) {
            count = 1;
        }
    } else {
        /* Numbers past 6 count the players out of the game. */
        if (want > 6) {
            want -= 6;
            hit = 0;
            miss = 1;
        }
        if (want == 6) {
            want = *(u32 *)&D_0023BE14;
        }
        for (i = 0; i < *(u32 *)&D_0023BE14; i++) {
            player = (ActorF2 *)(gPlayers + i * 0x1100);
            if (id == ((ActorFlagsF2 *)player)->unk1E2) {
                if (!(Char_IsOutOfGame(player, 0) & 0xFF)) {
                    count += hit;
                } else {
                    count += miss;
                }
            }
        }
        /* Turn the count into right (1) or wrong (0); 5 keeps the count, so any marked player is right. */
        if (want != 5) {
            if (want != count) {
                count = 0;
            } else {
                count = 1;
            }
        }
    }
    res = 0;
    if ((mode == 1 && count == 0) || (mode == 0 && count != 0)) {
        Script_SkipFalseIf();
        res = 2;
    }
    return res;
}
#endif

/* Room script op 0x15A, an if on the NPC record (the game's list of the 64 computer-run people) with number args[0]
   and kind args[1], as the room data numbers them. Question args[2] 4 asks whether the NPC is switched on (the value
   1 in its byte 7) and in room args[3]; any other question answers no. The if passes when the answer is args[4] (1
   yes, 0 no). No such record gives the answer that fails. When the test fails it skips to the matching else or endif
   and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_IfNpcAnswer(s32 *op) {
    s32 want;
    s32 id;
    s32 found;
    s32 kind;
    s32 type;
    s32 room;
    u32 i;
    NpcRecord *rec;

    id = op[0];
    kind = op[1];
    type = op[2];
    room = op[3];
    want = op[4];
    gScriptIfDepth[D_00491291]++;
    rec = D_003614F0;
    for (i = 0; i < 64; rec++, i++) {
        if (rec->unk4 == id && rec->unk3 == kind) {
            break;
        }
    }
    found = 0;
    if ((u32)rec < (u32)D_003632F0) {
        switch (type) {
        case 4:
            if ((rec->unk7 & 1) && rec->unk1 == room) {
                found = 1;
            }
            break;
        }
    } else {
        found = want ^ 1;
    }
    if (found == want) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}
#endif

/* Room script op 0x160: moves an enemy already in the room: the first active one whose two numbers from the room's
   enemy list (the set it was placed from, and its number in that set) are args[0] and args[1]. It goes to the point
   args[2], args[3], args[4] (game units) and turns to face args[5] (0x1000 is a full turn); you see it jump there.
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Scr_MoveEnemy(u32 *op) {
    f32 x;
    f32 y;
    f32 z;
    s16 heading;
    u8 first;
    u8 second;
    s32 i;
    ActorRowF2 *t;

    x = (f32)op[2];
    y = (f32)op[3];
    z = (f32)op[4];
    heading = ((s16 *)op)[10];
    first = ((u8 *)op)[0];
    second = ((u8 *)op)[4];
    t = gEnemyPool;
    for (i = 0; i < 50; i++, t++) {
        if (t->active != 0 && t->unkBC1 == first && t->unkBC2 == second) {
            t->pos[0] = x;
            t->pos[1] = y;
            t->pos[2] = z;
            t->rotY = heading;
            break;
        }
    }
    return 0;
}
#endif

/* Room script op 0x164: turns on mark args[0] of the world state's set flags (D_0048AC10.setFlags: on/off marks kept
   32 to a number; what each marks depends on the scenario's scripts). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Script_SetBit(u32 *args) {
    u32 n = args[0];

    D_0048AC10.setFlags[n >> 5] |= 1 << (n & 0x1F);
    return 0;
}
#endif

/* Room script op 0x166: changes a setting of an enemy group the room places. It finds the first entry of the room's
   enemy list with group args[0] and number args[1], sets its setting at 0x2E to args[2] (what that setting does to
   the enemies is not known yet), and tells the other players' machines (set_first_matching_record2e). Returns 0 (the
   script goes on).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_00673B40(u32 *args) {
    set_first_matching_record2e((u8)args[0], (u8)args[1], (u8)args[2]);
    return 0;
}
#endif

/* Room script op 0x16A: lets waiting enemies start: for the first enemy group with scene flag args[0] and group
   number args[1], sets its "released" mark to args[2] (1: its enemies may start moving; EnemySet_SetReleased).
   Returns 0 (the script goes on).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_00673B70(u32 *args) {
    EnemySet_SetReleased((u8)args[0], (u8)args[1], (u8)args[2]);
    return 0;
}
#endif

/* Room script op 0x168: moves the first enemy set (a group of enemies placed together) whose flag is args[0] and group
   number args[1] to the point args[2], args[3], args[4] (game units), facing args[5] (0x1000 is a full turn). The
   flag is the scene flag that group waits on. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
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
    for (i = 0; i < D_0049135E[0]; i++, r++) {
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
#endif

/* Room script op 0x170: sets how many are left of the carried item args[0] (such as bullets) to args[1], at most the
   item's full count. An item that gets used up (the value 0x40000 in its item flags) set to 0 is taken away instead.
   Item 0x1F (31) is left alone when the value 1 is set in D_0048C026 (a rule of the game being played; which rule is
   not known yet). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 f2_func_00673DB0(ItemCountOp *op) {
    ItemSlot *slot;
    s16 id;
    s16 count;
    s16 holder;
    u16 raw;

    raw = op->id;
    count = op->count;
    if (D_0048C026 & 1) {
        if (raw == 0x1F) {
            return 0;
        }
    }
    id = raw;
    slot = ItemSlot_FindOwned(id, &holder);
    if (slot != NULL && slot->active != 0) {
        if (ItemSlot_GetInfo(slot->index)->max < count) {
            count = ItemSlot_GetInfo(slot->index)->max;
        }
        if (ItemSlot_TestFlags(slot->index, 0x40000) != 0 && count == 0) {
            Item_TakeFromHolder(id);
        } else {
            slot->count = count;
        }
    }
    return 0;
}
#endif

/* Room script op 0x171: stops (args[1] 1) or lets (args[1] 0) the item at place args[0] sparkle (ItemPlace_SetNoGlint;
   the sparkle shows an item you can pick up). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Script_SetItemNoGlint(u8 *p) {
    ItemPlace_SetNoGlint(*(s16 *)p, *(s8 *)(p + 4));
    return 0;
}
#endif

/* Room script op 0x177: does nothing in this release. It calls func_00566D90, an empty function. Returns 0
   (the script goes on).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_00674190(s32 unused) {
    func_00566D90();
    return 0;
}
#endif

/* Room script op 0x190: does nothing in this release: it calls an empty function in the main program
   (func_001B3800). Returns 0 (the script goes on).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_00674360(s32 unused) {
    func_001B3800();
    return 0;
}
#endif

/* Room script op 0x191: does nothing in this release either: it calls another empty function in the main program
   (func_001B3810). Returns 0 (the script goes on).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_00674380(s32 unused) {
    func_001B3810();
    return 0;
}
#endif

/* Action 0 (setting up) of Thanatos (the large monster, type 43) in File 2: it runs every frame while Thanatos is in
   action 0 (entry 0 of its action table D_0074C830), and runs the function of the step it is on (act[1]) from the
   step list jtbl_24A2A0.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006CECE0(Thing *t) {
    (&jtbl_24A2A0)[t->act[1]](t);
}
#endif

/* The Thanatos (the large monster) while hidden: not drawn, cannot move (move flags 0xF) and nothing can hit it. Runs
   every frame while it waits out of sight.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Thanatos_Hidden(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->moveFlags = 0xF;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
}
#endif

/* Action 1 (roaming) of Thanatos in File 2: it runs every frame while Thanatos is in action 1 (entry 1 of its action
   table D_0074C830), and runs the function of the step it is on (act[1]) from the step list jtbl_0074C860.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006CF640(Thing *t) {
    jtbl_0074C860[t->act[1]](t);
}
#endif

/* Action 8 (going to the next room) of Thanatos in File 2: it runs every frame while Thanatos is in action 8 (entry 8
   of its action table D_0074C830), and runs the function of the step it is on (act[1]) from the step list
   jtbl_24A2A8.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006D2F00(Thing *t) {
    (&jtbl_24A2A8)[t->act[1]](t);
}
#endif

/* Gets Thanatos ready for its next action after a hit, a door break or a spotted action ends (tick_actor_6f18a0_alternate_directional,
   Thanatos_Flinch, Thanatos_StepDoorBreakthrough and others call it). You see it calm down and carry on. It clears
   three of its numbers (at 0xD81, 0xD84 and 0xC4C; what they count is not known yet), picks a calm action
   (Thanatos_PickCalmAction), and puts back its normal shadow, its hit shape and its hit spheres (the balls that hits
   are tested against). Last it still calls func_006D4B20 and drops the answer.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006C4410(ActorF2 *a) {
    a->unkD81 = 0;
    a->unkD84 = 0;
    a->unkC4C = 0;
    Thanatos_PickCalmAction((Thing *)a);
    a->shadowDef = D_0074CAF0[0];
    a->hitShape = *(s32 *)&D_0023B318;
    *(Vec4F *)a->unkC8C = *(Vec4F *)D_007350EC[0][0];
    *(Vec4F *)a->sphere = *(Vec4F *)a->unkC8C;
    *(Vec4F *)a->prevSphere = *(Vec4F *)a->sphere;
    /* match: (kept this way to rebuild the original exactly) the empty test keeps one step of the original's code;
       the call still runs and its answer is not used. */
    if ((u8)func_006D4B20(a) != 0) {
        return;
    }
}
#endif

/* Answers 1 when this game runs the enemy (online, one player's game runs each room's enemies), else 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Enemy_IsRunHere(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}
#endif

/* Answers 1 when the enemy's hit flags (set by the hit it takes) hold the value 0x40, else 0. What the value marks
   about the hit is not known yet. Thanatos_TakeHit asks it each time Thanatos is hit.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_006C4DA0(ActorF2 *a) {
    return (a->hitFlags & 0x40) != 0;
}
#endif

/* Action 2 of enemy type 60 (not identified yet; see docs/VALUES.md): it runs every frame while the enemy is in
   action 2 (entry 2 of D_00708460), and runs the function of the step it is on (act[1]) from the step list
   jtbl_24A32C.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006D6AD0(Thing *t) {
    (&jtbl_24A32C)[t->act[1]](t);
}
#endif

/* Action 3 of enemy type 60 (entry 3 of D_00708460): does nothing, so an enemy in this action stands still.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006D6CB0(void) {
}
#endif

/* Action 4 of enemy type 60 (entry 4 of D_00708460): does nothing, so an enemy in this action stands still.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006D6CC0(void) {
}
#endif

/* For enemy type 60 (not identified yet): looks at its step when it has a target, and does nothing with it. It has
   no effect in the game. Enemy60_SetStepTimers (below) calls it last.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy60_UnusedStepRead(ActorF2 *a);

/* Sets the timers of enemy type 60 (not identified yet) when it starts an action (init_admitted_actor_state and
   Enemy60_StartAction call it). It clears its two timers; in action 1, step 0 (waiting), it sets how long it waits:
   its delay number from the room data (at 0xBC4) times 10 frames (30 a second, so each 1 is a third of a second),
   or 4 seconds (240 sixtieths divided by gFrameStep) when that is 0. Then Enemy60_UnusedStepRead.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Enemy60_SetStepTimers(ActorF2 *a) {
    s32 delay;
    u8 action;

    a->timer1 = 0;
    a->timer0 = 0;
    action = a->act[0];
    switch (action) {
    case 1:
        switch (a->act[1]) {
        case 0:
            delay = a->unkBC4;
            if (delay != 0) {
                a->timer1 = (u8)delay * 10;
            } else {
                a->timer1 = 240 / gFrameStep;
            }
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    Enemy60_UnusedStepRead(a);
}
#endif

/* Action 0 (setting up) of Thanatos while the room script runs it, in File 2 (entry 0 of its scripted action table
   D_0074DA60): it runs every frame in that action, and runs the function of the step it is on (act[1]) from the step
   list jtbl_24A338.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006DA2B0(Thing *t) {
    (&jtbl_24A338)[t->act[1]](t);
}
#endif

/* Answers 1 when this game runs the enemy, as Enemy_IsRunHere does, else 0.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_006DE5A0(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}
#endif

/* The check for a character's action 1, step 0xE1 (row 225 of the step-check table gActionOneStepChecks, run every
   frame a character is in that step): it has nothing to check and answers 0.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_006DEF60(void) {
    return 0;
}
#endif

/* Script op: gives the character who plays Cindy (character 7) as many of item args[0] (300 to 302) as args[1], up to
   three in all, if she carries item 0x19D. Always returns 0.
   Runs as entry 371 of the table that Script_RunThread reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Scr_GiveCindyExtraItems(u32 *args) {
    u8 has = 0;
    u16 id = args[0];
    s32 i;
    s32 k;
    s32 m;
    s32 count = args[1];
    s32 n = 0;
    DrawObjFull *p = (DrawObjFull *)gPlayers;
    ItemSlot *e;
    u16 it;
    u8 slot;

    if (count == 0) {
        return 0;
    }
    if (!(id >= 0x12C && id <= 0x12E)) {
        return 0;
    }
    for (i = 0; i < *(s32 *)&D_0023BE14; i++, p++) {
        if (p->active != 0 && p->character == CHARACTER_CINDY) {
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
            if (has != 0 && n < 3) {
                count = count + n > 3 ? 3 - n : count;
                for (m = 0; m < count; m++) {
                    e = ItemSlot_NewOwned(p->kind, id, 1);
                    if (e == NULL) {
                        return 0;
                    }
                    Char_AddExtraItem(p, e->index);
                }
            }
        }
    }
    return 0;
}
