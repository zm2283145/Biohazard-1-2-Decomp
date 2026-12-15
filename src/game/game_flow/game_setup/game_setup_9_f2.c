/* FILE 2 ONLY | game > game flow > game setup > game_setup_9_f2.c */
/* Starting a game, loading and releasing models, messages. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "enemy.h"

#ifdef NON_MATCHING /* registers: the record pointer, the counter and the slot take other temporaries; 29 words off (the row-count pointer is right; all 24 declaration orders tried) */
typedef struct Rec24 {
    u8 unk0[2];
    u16 id;
    u8 unk4[2];
    s16 unk6;
    s32 unk8;
    u8 unkC[0x24 - 0xC];
} Rec24;

typedef struct Slot8C {
    u8 pad[0x140];
    s32 count;
    s32 a[16];
    s32 b[16];
} Slot8C;

extern u8 D_00360E8C[];
extern s32 D_00360110[];
extern u8 D_0035FFD0[];
#endif
#ifdef NON_MATCHING

/* A slot of the actor table (0x1100 bytes each). */
typedef struct ActorSlot {
    u8 pad000[0x1E2];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0x1100 - 0x1E4];
} ActorSlot;
extern ActorSlot D_00476DD0[];
#endif
#ifdef NON_MATCHING

/* A scene slot record (File 2 layout): what is placed in it and by which actor. */
typedef struct SceneSlot {
    s8 unk0; /* 0x00 */
    s8 index; /* 0x01: the table entry copied, or -1 */
    s8 unk2; /* 0x02 */
    s8 unk3; /* 0x03 */
    ActorScene *actor; /* 0x04 */
} SceneSlot;
extern u8 D_3618D0[];
void release_actor_model_resource_slot_candidate(s32 slot, void *obj);
#endif
extern char D_00751F90[];
extern s8 D_00755BA0[];
extern s32 D_24AFCC;
s32 func_006B4BC0(u16 id, char *name);

#ifdef NON_MATCHING /* registers: the record pointer, the counter and the slot take other temporaries; 29 words off (the row-count pointer is right; all 24 declaration orders tried) */

/* Copies up to 15 entries of the actor slot's record list into the slot's two arrays and counts them. */
void func_005BFE90(s32 n) {
    Rec24 *rec = *(Rec24 **)(D_00360E8C + n * 0x20);
    Slot8C *slot = (Slot8C *)(D_0035FFD0 + n * 0x8C);
    s32 *count = &slot->count;
    s32 i;

    D_00360110[n * 35] = 0;
    if (rec->id != 0xFFFF) {
        for (i = 0; i < 15; ) {
            if (rec->id == 0xFFFF) {
                break;
            }
            *count += 1;
            slot->a[i] = rec->unk6;
            slot->b[i] = rec->unk8;
            i++;
            rec++;
        }
    }
}
#endif
#ifdef NON_MATCHING

/* REWRITE | 27 words off (97 vs 98) | confidence high | next: the original keeps the found index as an s8 in s4 and tests it again after the stores (dsll32/dsra32 pairs).
   Fills a scene slot's actor: copies the table actor whose id matches the actor's id (or marks the slot as new), resets its action and state,
   and ties the slot to it; when the slot is of kind 1 and a table actor was copied, releases that table actor's resource slot. */
void configure_scene_actor(ActorScene *actor, SceneSlot *slot, s8 kind) {
    u8 wanted = actor->unkBB0;
    s8 found = -1;
    u8 keepKind;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_0035FFD0[0xF0 + i] == wanted) {
            slot->unk2 = 0;
            keepKind = actor->kind;
            memcpy(actor, &D_00476DD0[i], 0x1100);
            actor->kind = keepKind;
            found = i;
            break;
        }
    }
    if (i >= 8) {
        slot->unk2 = 1;
    }
    actor->active = 1;
    actor->visible = 0;
    actor->act[0] = 6;
    actor->act[3] = 0;
    actor->act[2] = 0;
    actor->act[1] = 0;
    actor->unkB50 = 0;
    actor->unkBC8 = 0;
    actor->unkBB0 = wanted;
    actor->unk1E2 = *(u16 *)0x3137BC;
    memset(actor->unkB54, 0, 0x50);
    slot->unk0 = 0;
    slot->actor = actor;
    slot->unk3 = kind;
    actor->unk549 = kind;
    slot->index = found;
    if (found != -1 && slot->unk3 == 1) {
        slot->unk2 = 1;
        release_actor_model_resource_slot_candidate(found, &D_00476DD0[found]);
        D_3618D0[found] = 0xFF;
    }
}
#endif

/* Marks that a player has the record's item: looks up its slot by name and sets bit 0 of the slot's byte for our own
   player, or the first free bit above it for any other. Offline it only raises the flag at 0x4912DE. */
void mark_player_has_item(s32 player, u16 *rec) {
    char name[0x80];
    s32 slot;
    s32 bit;

    if (is_idle() == 1) {
        *(s8 *)0x4912DE = 1;
        return;
    }
    sprintf(name, D_00751F90, rec[1], rec[2]);
    slot = func_006B4BC0(rec[0], name);
    if (slot >= 0) {
        if ((player & 0xFF) == D_0048BF7D[0]) {
            D_00755BA0[slot] |= 1;
            return;
        }
        for (bit = 1; bit < D_24AFCC; bit++) {
            if (!(D_00755BA0[slot] & (1 << bit))) {
                D_00755BA0[slot] |= 1 << bit;
                return;
            }
        }
    }
}
