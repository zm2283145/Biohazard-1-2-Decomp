/* BOTH GAMES | engine > starting up > gamework.c */
/* The game's work memory: part buffers handed out per owner, the scenario's player motions and the room's enemy
   kinds. */
#include "common.h"
#include "options.h"
#include "model.h"
#include "enemy.h"
#include "game.h"

void init_model_caches(GameWork *w);

void push_front_arena_checkpoint(u32 *mark);
u32 alloc_front_arena_bytes(u32 size);
void pop_front_arena_checkpoint(u32 *mark);

void cScriptBase_sm_printf(const char *fmt, ...);     /* debug print, empty */
u8 *record_pool_reserve(s32 count, s32 owner);
#ifdef VERSION_F2   /* File 2's names */
#define D_0048B9B8 D_48B9B8
#define D_0048B9BA D_48B9BA
#define D_0048B5B0 D_490810
#endif
extern u16 D_0048B9B8[];    /* the player motion set loaded */
extern s16 D_0048B9BA[];
extern u16 D_0048B5B0[];    /* per scenario: its player motion set */
void release_motion_families_one_and_two(void);
void load_character_motion_banks(u16 id);
extern u16 D_0048B7B0[];
extern u16 D_0048B8B0[];
extern u16 D_0048B9B0[];
extern u16 D_0048B9B2[];
extern u16 D_0048B9BC[];
extern u16 D_0048B9BE[];
extern s8 D_0023BD84;
extern s8 D_0023BD85;
extern u16 gOptionsRoom[];
extern s32 D_006D6150[];
extern EnemySet gEnemySets[];
#define BIT(a, n) ((1 << ((n) & 0x1F)) & (a)[(u32)(n) >> 5])
void func_001B1E70(void);

char D_00231C80[32] = "NOT INITIALIZE MODEL_WORK";

char D_00231CA0[24] = "PULL MODEL_WORK FAIL";

/* Takes the game's work memory (again), with room for count entries.
   Both games. */
void initialize_model_part_record_arena(s32 count) {
    GameWork *w;
    u8 *p;
    s32 size;
    s32 n;

    w = &gModelPartPool;
    if (gOptions.unk10[3] != 0) {
        pop_front_arena_checkpoint(w->mark);
    }
    memset(w, 0, sizeof(GameWork));
    push_front_arena_checkpoint(w->mark);
    n = count * 0x98;
    size = n + 0x2B680;
    p = (u8 *)alloc_front_arena_bytes(size);
    memset(p, 0, size);
    w->unk10 = p;
    w->unk14 = (u32)(p + n);
    w->count = count;
    w->used = 0;
    w->nbufs = 0;
    init_model_caches(w);
    gOptions.unk10[3] = 1;
}

/* A free part buffer of count entries handed out before (to owner). */
u8 *reuse_inactive_model_part_span_by_length_candidate(count, owner)
s16 count;
u8 owner;
{
    GameWork *w = &gModelPartPool;
    s32 i;

    if (gModelPartPool.nbufs == 0) {
        return NULL;
    }
    for (i = 0; i < w->nbufs; i++) {
        if (w->owner[i] == 0 && w->counts[i] == count) {
            w->owner[i] = owner + 1;
            return w->bufs[i];
        }
    }
    return NULL;
}

u8 *record_pool_reserve(s32 count, s32 owner) {
    GameWork *w;
    u8 *p;
    s32 n;

    if (gOptions.unk10[3] == 0) {
        cScriptBase_sm_printf(D_00231C80);
    }
    if ((p = reuse_inactive_model_part_span_by_length_candidate(count, owner)) != NULL) {
        return p;
    }
    w = &gModelPartPool;
    if (gModelPartPool.nbufs == 100) {
        cScriptBase_sm_printf(D_00231CA0);
    }
    if (w->count - w->used < count) {
        cScriptBase_sm_printf(D_00231CA0);
    }
    n = w->used;
    p = w->unk10;
    p += n * 0x98;
    n = w->nbufs;
    w->bufs[n] = p;
    w->counts[n] = count;
    w->owner[n] = (u8)owner + 1;
    w->used += (s16)count;
    w->nbufs++;
    return p;
}

/* Resets the two shared motion bank cursors to zero.
   File 1 only. */
void clear_two_shared_motion_bank_cursors(void) {
    D_0048B9B8[0] = 0;
    D_0048B9BA[0] = 0;
}

/* (empty)
   Both games. */
void func_001B1D30(Slot1468 *m) {
}

/* The scenario's player motions, when they differ from the ones loaded.
   Both games. */
void reload_motion_banks_on_room_change(void) {
    u16 *p;
    u16 cur = D_0048B9B8[0];
    u16 n = D_0048B5B0[gOptions.room];
    if (n != cur) {
        if (cur) {
            release_motion_families_one_and_two();
        }
        p = &D_0048B5B0[gOptions.room];
        D_0048B9B8[0] = *p;
        load_character_motion_banks(*p);
    }
}

/* Gives back every part buffer after the last one still owned.
   Both games. */
void trim_model_part_arena_tail(void) {
    GameWork *w = &gModelPartPool;
    s32 i;
    s32 n;

    for (i = 99; i >= 0; i--) {
        if (w->owner[i] != 0) {
            break;
        }
    }
    if (i >= 0) {
        for (i++; i < 100; i++) {
            n = w->counts[i];
            if (n != 0) {
                w->bufs[i] = NULL;
                w->counts[i] = 0;
                w->used -= (s16)n;
                w->nbufs--;
            }
        }
    }
}

/* The enemy kinds (and their models) the room's enemy sets have now, for the two enemy groups:
   the lists before are kept in prev*, and D_0023BD84/5 say the group's table changed.
   File 1 only. */
#ifndef VERSION_F2
/* Whether enemy type `type` shares its models (its bit in D_006D6150), as 0 or 1.
   File 1 only. */
inline s8 EnemyType_SharesModels(s32 type) {
    return BIT(D_006D6150, type) != 0;
}

/* The enemy kinds (and their models) the room's enemy sets have now, for the two enemy groups:
   the lists before are kept in prev*, and D_0023BD84/5 say the group's table changed.
   File 1 only. */
void func_001B1E70(void) {
    s32 j;
    s32 nk;
    s32 nm;
    s32 found;
    s32 type1;
    EnemySet *e;
    u16 *area1;
    u16 room;
    s32 count;
    s32 i;
    s32 type0;
    u16 *area0;
    u16 cur;
    u16 id;

    id = gOptions.room;
    cur = D_0048AC10.areaA[id];
    if (cur != D_0048AC10.prevType[0]) {
        D_0023BD84 = 1;
    }
    for (i = 31; i >= 0; i--) {
        D_0048A810.prevKinds[0][i] = D_0048A810.kinds[0][i];
        D_0048A810.prevModels[0][i] = D_0048A810.models[0][i];
        D_0048A810.kinds[0][i] = -1;
        D_0048A810.models[0][i] = -1;
    }
    type0 = D_0048AC10.type[0];
    nk = 0;
    nm = 0;
    for (e = gEnemySets, i = 0, area0 = &D_0048AC10.areaA[id], room = gOptionsRoom[0],
         count = gGame.enemySetCount;
         i < count; i++, e++) {
        if (EnemyType_SharesModels(e->type) == 0 || e->type != type0) {
            continue;
        }
        if (D_0048AC10.areaA[e->room] != *area0) {
            continue;
        }
        if (e->always == 0 && e->room != room) {
            continue;
        }
        if (!(D_0048AC10.flags[(u32)e->flag >> 5] & (1 << (e->flag & 0x1F)))) {
            continue;
        }
        if (nk == 0) {
            D_0048A810.kinds[0][nk++] = e->variant;
        } else {
            found = 0;
            for (j = 0; j < nk; j++) {
                if (D_0048A810.kinds[0][j] == e->variant) {
                    found = 1;
                }
            }
            if (found == 0) {
                D_0048A810.kinds[0][nk++] = e->variant;
            }
        }
        if (nm == 0) {
            D_0048A810.models[0][nm++] = D_0048AC10.modelA[*area0];
        } else {
            found = 0;
            for (j = 0; j < nm; j++) {
                if (D_0048A810.models[0][j] == D_0048AC10.modelA[*area0]) {
                    found = 1;
                }
            }
            if (found == 0) {
                D_0048A810.models[0][nm++] = D_0048AC10.modelA[*area0];
            }
        }
    }
    D_0048AC10.prevType[0] = cur;
    cur = D_0048AC10.areaB[room];
    if (cur != D_0048AC10.prevType[1]) {
        D_0023BD85 = 1;
    }
    for (i = 31; i >= 0; i--) {
        D_0048A810.prevKinds[1][i] = D_0048A810.kinds[1][i];
        D_0048A810.prevModels[1][i] = D_0048A810.models[1][i];
        D_0048A810.kinds[1][i] = -1;
        D_0048A810.models[1][i] = -1;
    }
    type1 = D_0048AC10.type[1];
    nk = 0;
    nm = 0;
    for (e = gEnemySets, i = 0, area1 = &D_0048AC10.areaB[id]; i < count; i++, e++) {
        if (EnemyType_SharesModels(e->type) == 0 || e->type != type1) {
            continue;
        }
        if (D_0048AC10.areaB[e->room] != *area1) {
            continue;
        }
        if (e->always == 0 && e->room != room) {
            continue;
        }
        if (!(D_0048AC10.flags[(u32)e->flag >> 5] & (1 << (e->flag & 0x1F)))) {
            continue;
        }
        if (nk == 0) {
            D_0048A810.kinds[1][nk++] = e->variant;
        } else {
            found = 0;
            for (j = 0; j < nk; j++) {
                if (D_0048A810.kinds[1][j] == e->variant) {
                    found = 1;
                }
            }
            if (found == 0) {
                D_0048A810.kinds[1][nk++] = e->variant;
            }
        }
        if (nm == 0) {
            D_0048A810.models[1][nm++] = D_0048AC10.modelB[*area1];
        } else {
            found = 0;
            for (j = 0; j < nm; j++) {
                if (D_0048A810.models[1][j] == D_0048AC10.modelB[*area1]) {
                    found = 1;
                }
            }
            if (found == 0) {
                D_0048A810.models[1][nm++] = D_0048AC10.modelB[*area1];
            }
        }
    }
    D_0048AC10.prevType[1] = cur;
}
#endif

/* Whether an enemy set of a group's type is in the same area (by the group's table) as us.
   File 1 only. */
s32 test_scene_record_in_active_group(EnemySet *e) {
    if (e->type == D_0048AC10.type[0] && D_0048AC10.areaA[gOptions.room] == D_0048AC10.areaA[e->room]) {
        return 1;
    }
    if (e->type == D_0048AC10.type[1] && D_0048AC10.areaB[gOptions.room] == D_0048AC10.areaB[e->room]) {
        return 1;
    }
    return 0;
}

/* Gives the game's work memory back, when it is taken.
   Both games. */
void clear_model_part_arena(void) {
    if (gOptions.unk10[3] != 0) {
        pop_front_arena_checkpoint(gModelPartPool.mark);
        memset(&gModelPartPool, 0, sizeof(GameWork));
        gOptions.unk10[3] = 0;
    }
}
