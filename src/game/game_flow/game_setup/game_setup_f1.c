/* FILE 1 ONLY | game > game flow > game setup > game_setup_f1.c */
/* Starting a game, loading and releasing models, messages. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

extern u8 D_0035FFFF[];
extern u8 D_00360000[];
extern u8 D_00360001[];
extern u32 D_00360004[];
extern u32 D_0023BE14;
extern u8 D_0048BF9E[];
s32 is_idle(void);

typedef struct {
    u8 pad0[2];
    u16 id;
    u8 pad4[2];
    s16 value;
    s32 extra;
    u8 padC[0x18];
} ListEntry;

typedef struct {
    u8 pad0[0x140];
    s32 count;
    s32 value[16];
    s32 extra[16];
} ListOut;

extern struct { ListEntry *list; u8 pad[0x1C]; } D_360E8C[];
extern u8 D_35FFD0[];
extern u8 D_360110[];

/* Copies the entries of a slot's list into its output arrays until the 0xFFFF terminator or 15 entries, counting them. */
void func_005BFE90(s32 slot);

/* A scene actor's record: its slot in the roster table and the actor behind it. */
typedef struct {
    s8 active;
    s8 index;
    s8 reused;
    s8 owner;
    DrawObjFull *obj;
} SceneActorSlot;

/* The members of a scene actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0xB38];
    s8 unkB38;
    u8 padB39[0xB3C - 0xB39];
    u8 work[0x50];
} SceneActorView;
extern u8 D_00476DD0[];
extern u8 D_0035FFD0[];
extern u8 D_003600C0[];
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void release_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj);

#ifdef NON_MATCHING   /* 20 of 42 words differ, registers and address order only: the original keeps the entry pointer in $t2 and reuses the slot offset for the output base */

void func_005BFE90(s32 slot) {
    s32 i;
    s32 *cnt;
    ListOut *out;
    ListEntry *e;

    e = D_360E8C[slot].list;
    *(s32 *)(D_360110 + slot * 0x8C) = 0;
    if (e->id != 0xFFFF) {
        out = (ListOut *)(D_35FFD0 + slot * 0x8C);
        cnt = &out->count;
        for (i = 0; i < 15; i++, e++) {
            if (e->id == 0xFFFF) {
                break;
            }
            *cnt = *cnt + 1;
            out->value[i] = e->value;
            out->extra[i] = e->extra;
        }
    }
}
#endif
#ifdef NON_MATCHING   /* 9 words differ (registers in the item-owner branch) */

/* Fills a scene actor from the roster entry whose character matches (copying the whole actor but keeping its kind), or sets it up fresh when none does, and starts it in action 6; an entry taken over from a roster slot of owner 1 frees that slot's model. */
#pragma push
#pragma opt_loop_invariants off
void configure_scene_actor(DrawObjFull *o, SceneActorSlot *slot, s8 owner) {
    SceneActorView *v = (SceneActorView *)o;
    s32 i;
    u8 kind;
    s32 found;
    u8 savedKind;
    s16 index;

    found = -1;
    kind = o->unkB98;
    for (i = 0; i < 8; i++) {
        if (D_0035FFD0[i + 0xF0] == kind) {
            slot->reused = 0;
            savedKind = o->kind;
            memcpy(o, D_00476DD0 + i * 0x10E0, 0x10E0);
            o->kind = savedKind;
            found = (s8)i;
            goto placed;
        }
    }
    slot->reused = 1;
placed:
    o->active = 1;
    o->visible = 0;
    o->act[0] = 6;
    o->act[3] = 0;
    o->act[2] = 0;
    o->act[1] = 0;
    v->unkB38 = 0;
    o->unkBB4 = 0;
    o->unkB98 = kind;
    o->unk1E2 = D_00306590.unk1C;
    memset(v->work, 0, 0x50);
    slot->active = 0;
    slot->obj = o;
    slot->owner = owner;
    o->unk54D = owner;
    slot->index = found;
    index = (s8)found;
    if (index != -1 && slot->owner == 1) {
        slot->reused = 1;
        release_actor_model_resource_slot_candidate(index, (DrawObjFull *)(D_00476DD0 + index * 0x10E0));
        D_003600C0[index] = 0xFF;
    }
}
#pragma pop
#endif

/* Marks a player slot as acknowledged: slot 0 for the local player, otherwise the first free bit; does nothing unless the acknowledgement matches the current room code. */
void mark_player_has_item(u8 slot, u16 *ack) {
    u32 i;

    if (is_idle() == 1) {
        D_0048BF9E[0] = 1;
        return;
    }
    if (D_0035FFFF[0] == ack[0] && D_00360000[0] == ack[1] && D_00360001[0] == ack[2] && D_00360004[0] == ack[4]) {
        if (slot == D_0048BF60.unk1D) {
            D_0048BF9E[0] |= 1;
            return;
        }
        for (i = 1; i < D_0023BE14; i++) {
            if (!(D_0048BF9E[0] & (1 << i))) {
                D_0048BF9E[0] |= (1 << i);
                return;
            }
        }
    }
}
