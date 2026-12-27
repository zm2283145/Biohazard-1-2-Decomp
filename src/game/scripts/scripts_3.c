/* BOTH GAMES | game > scripts > scripts_3.c */
/* GAME.BIN: the room script online. Thread 1 runs once for every player (as that player, so
   per-player instructions act for each), and what each run did to the event flags is merged;
   the opcode table D_00708490 says which instructions to skip for someone else. */

#include "common.h"
#include "script_args.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "zone.h"
#include "sgl.h"
#include "gamedecl.h"

typedef s32 (*ScriptOp)(u32 *args);

typedef struct {
    ScriptOp fn;
    u8 notOthers;       /* 0x04: skipped while running as another player */
    u8 notGuests;       /* 0x05: skipped for players 2 and up */
    u8 notMine;         /* 0x06: skipped while running as ourselves (gScriptOwner 2) */
    u8 unk7;
} NetOp;

typedef struct {
    u32 unk0[0x60];
    u32 ev[0x10];       /* 0x180: = gEventFlags */
    u32 ev2[0x10];      /* 0x1C0: = gGlobalFlags */
} SceneFlags;

/* (SINGLE.BIN) per room: its script's routine table */
typedef struct {
    u32 **tbl;
    u8 unk4[0xA4 - 4];
} RoomScriptRef;

extern NetOp D_00708490[];
extern s32 gScriptPlayerNo;          /* the player it runs as, 1-based (0: the scene) */
extern s32 gScriptRoom;          /* their id */
extern s32 gScriptOwner;          /* 0: ours, 1: another player's */
extern SceneFlags D_0048AC10;
extern u32 gEventFlags[0x10];
extern u32 gGlobalFlags[0x10];
extern u32 D_007246B0[0x20];    /* the flags before */
extern u32 D_007246F0[0x10];
extern u32 D_00724530[3][0x20]; /* what each player's run set */
extern u32 D_007243B0[3][0x20]; /* and cleared */
extern u8 D_00708478[][4];      /* by character kind: the thread its player runs */
extern DrawObjFull gPlayers[];

/* The per-player flags: run as the scene (gScriptPlayerNo 0) a flag is all three players' (rows 1-3
   of D_0048ABD0, 0x10 words each; the second set from D_0048AC90), else the player's own. */
extern u32 D_0048ABD0[][0x10];

extern u32 D_0048AC50[0x10];
extern u32 D_0048AC90[][0x10];
extern u32 D_0048ACD0[0x10];
extern u32 D_0048AD10[0x10];
extern u32 D_0048AD50[0x10];
extern u32 D_0023BE14;          /* players */
extern RoomScriptRef D_0084E344[];

s32 Script_IsIfInstruction(u32 insn);
void memcpy(void *dst, const void *src, s32 n);
void func_006CCEE0(s32 t);
s32 query_second_context_selected_script(u32 n);
void EvFlag_PutAsOurs(s32 id, s32 on);
void EvFlag_PutAsScenario(s32 id, s32 on);
void select_single_actor_weight_profile_candidate(DrawObjFull *p, s32 mode);   /* SINGLE.BIN */
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v);    /* SINGLE.BIN */
void set_single_actor_action_and_clear_substates(DrawObjFull *obj, u16 v);    /* SINGLE.BIN */
void Char_DropHeldItems(DrawObjFull *p, s32 a);
void copy_single_room_node_xyz(f32 *out, s32 id, s32 place);
s32 positions_not_strictly_within_radius(f32 r, f32 *pos, f32 *to);
s32 script_op_1ab_deactivate_selected_single(u32 *args);
void select_single_resource_variant(s32 a, s32 b, s32 c);        /* SINGLE.BIN */
Zone *Zone_FindDoorSub(u8 id, s32 which);
void set_indexed_upper_scene_render_mask_bit_candidate(s32 n);
void clear_indexed_upper_scene_render_mask_bit_candidate(s32 n);

/* match: the original builds the "nothing left to wait" test as a value before branching on it.
   Both games. */
static inline s32 WaitIsOver(s32 wait) {
    return !(wait != 0);
}

/* Runs script thread t until it sleeps or ends, skipping the instructions that are not for the player the script is
   running as; an if-block that is skipped is treated as false.
   Both games. */
void interpret_context_filtered_room_script(s32 t) {
    u32 insn;
    s32 r;
    s32 skip;
    NetOp *e;
    u32 *pc;
    u32 **next;
    s32 *wait;

    gScript.cur = t;
    if (gOptions.unk28 == 0) {
        return;
    }
    gScript.ifDepth[(u8)t] = 0;
    next = &gScript.pc[(u8)t];
    wait = &gScript.wait[(u8)t];
    for (;;) {
        pc = *next;
        insn = *pc;
        if (!WaitIsOver(*wait)) {
            gScript.wait[(u8)t]--;
            return;
        }
        e = &D_00708490[insn & 0xFFFFFF];
        r = 0;
        skip = 0;
        if (e->notGuests != 0 && gScriptPlayerNo > 1) {
            skip = 1;
        } else if (gScriptOwner == 1 && e->notOthers != 0) {
            skip = 1;
        } else if (gScriptOwner == 2 && e->notMine != 0) {
            skip = 1;
        } else {
            r = e->fn(pc + 1);
        }
        if (skip != 0 && Script_IsIfInstruction(insn) != 0) {
            gScript.ifDepth[(u8)gScript.cur]++;
            Script_SkipFalseIf();
            r = 2;
        }
        if (r == 2) {
            insn = **next;
        } else {
            if ((insn & 0xFFFFFF) == 0xA) {
                return;
            }
            if ((insn & 0xFFFFFF) == 0xD) {
                return;
            }
        }
        if (r == 0) {
            *next += SCRIPT_LEN(insn);
        }
    }
}

/* match: inline helper preserves operand evaluation order for the second cleared-flag mask.
   Both games. */
static inline u32 AndU32(u32 a, u32 b) {
    return a & b;
}
/* Both games. */
void func_006CCEE0(s32 t) {
    s32 p;
    s32 i;
    DrawObjFull *o;

    switch ((u8)t) {
    /* match: explicit case 0 orders the switch compare chain as 1, 5, 4 */
    case 0:
    case 4:
    case 5:
        goto one;
    case 1:
        goto all;
    }
one:
    gScriptOwner = 0;
    gScriptRoom = 0;
    gScriptPlayerNo = 0;
    interpret_context_filtered_room_script(t);
    return;
all:
    memcpy(D_007246B0, gEventFlags, 0x40);
    memcpy(D_007246F0, gGlobalFlags, 0x40);
    for (p = 0; p < 3; p++) {
        gGame.playerNo = p;
        o = &gPlayers[p];
        if (o->active == 0) {
            continue;
        }
        if (o->room == gOptions.room) {
            gScriptOwner = 0;
        } else {
            gScriptOwner = 1;
        }
        gScriptRoom = o->room;
        gScriptPlayerNo = o->kind + 1;
        memcpy(gEventFlags, D_007246B0, 0x40);
        memcpy(gGlobalFlags, D_007246F0, 0x40);
        interpret_context_filtered_room_script(D_00708478[o->kind][0]);
        for (i = 0; i < 16; i++) {
            D_00724530[p][i] = D_0048AC10.ev[i] & ~D_007246B0[i];
            D_00724530[p][i + 0x10] = D_0048AC10.ev2[i] & ~D_007246B0[i + 0x10];
            D_007243B0[p][i] = ~D_0048AC10.ev[i] & D_007246B0[i];
            D_007243B0[p][i + 0x10] = AndU32(D_007246B0[i + 0x10], ~D_0048AC10.ev2[i]);
        }
    }
    for (p = 0; p < 3; p++) {
        for (i = 0; i < 16; i++) {
            D_007246B0[i] |= D_00724530[p][i];
            D_007246B0[i + 0x10] |= D_00724530[p][i + 0x10];
            D_007246B0[i] &= ~D_007243B0[p][i];
            D_007246B0[i + 0x10] &= ~D_007243B0[p][i + 0x10];
        }
    }
    memcpy(gEventFlags, D_007246B0, 0x40);
    memcpy(gGlobalFlags, D_007246F0, 0x40);
    gGame.playerNo = 0;
}

/* Tests script flag n in the current script context.
   Both games. */
static s32 query_first_context_selected_script_flag(u32 n) {
    s32 p = gScriptPlayerNo;

    if (p == 0) {
        return (1 << (n & 0x1F)) & D_0048AC10.unk0[n >> 5];
    }
    return (1 << (n & 0x1F)) & D_0048ABD0[p][n >> 5];
}

/* Op 0xE3 online: if this player's event flag args[0] is args[1]
   Both games. */
s32 script_op_e3_condition_first_context(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (query_first_context_selected_script_flag(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (query_first_context_selected_script_flag(n) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Op 0xED online: if this player's event flag args[0] is set and its second-set flag clear, is args[1]
   Both games. */
s32 script_op_ed_condition_first_flag(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (query_first_context_selected_script_flag(n) != 0) {
            if (query_second_context_selected_script(n) != 0) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (query_first_context_selected_script_flag(n) != 0 && query_second_context_selected_script(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Op 0xEF online: if this player's second-set event flag args[0] is args[1]
   Both games. */
s32 script_op_ef_condition_second_context(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (query_second_context_selected_script(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (query_second_context_selected_script(n) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Tests script flag n in the current second flag set.
   Both games. */
s32 query_second_context_selected_script(u32 n) {
    s32 p = gScriptPlayerNo;
    u32 *w;

    if (p == 0) {
        w = &D_0048ACD0[n >> 5];
        return *w & (1 << (n & 0x1F));
    }
    w = &D_0048AC90[p][n >> 5];
    return *w & (1 << (n & 0x1F));
}

/* Sets script flag n in the current first flag set (and in its mirror sets in the main context).
   Both games. */
void set_first_script_flag_in_selected(u32 n) {
    s32 p = gScriptPlayerNo;

    if (p == 0) {
        D_0048AC10.unk0[n >> 5] |= 1 << (n & 0x1F);
        D_0048AC50[n >> 5] |= 1 << (n & 0x1F);
        D_0048AC90[0][n >> 5] |= 1 << (n & 0x1F);
    } else {
        D_0048ABD0[p][n >> 5] |= 1 << (n & 0x1F);
    }
}

/* Sets script flag n in the current second flag set (and in its mirror sets in the main context).
   Both games. */
void set_second_script_flag_in_selected(u32 n) {
    s32 p = gScriptPlayerNo;

    if (p == 0) {
        D_0048ACD0[n >> 5] |= 1 << (n & 0x1F);
        D_0048AD10[n >> 5] |= 1 << (n & 0x1F);
        D_0048AD50[n >> 5] |= 1 << (n & 0x1F);
    } else {
        D_0048AC90[p][n >> 5] |= 1 << (n & 0x1F);
    }
}

/* Clears script flag n in the current first flag set (and in its mirror sets in the main context).
   Both games. */
void clear_first_script_flag_in_selected(u32 n) {
    s32 p = gScriptPlayerNo;
    u32 mask;

    if (p == 0) {
        mask = ~(1 << (n & 0x1F));
        D_0048AC10.unk0[n >> 5] &= mask;
        D_0048AC50[n >> 5] &= mask;
        D_0048AC90[0][n >> 5] &= mask;
    } else {
        D_0048ABD0[p][n >> 5] &= ~(1 << (n & 0x1F));
    }
}

/* Clears script flag n in the current second flag set (and in its mirror sets in the main context).
   Both games. */
void clear_second_script_flag_in_selected(u32 n) {
    s32 p = gScriptPlayerNo;
    u32 mask;

    if (p == 0) {
        mask = ~(1 << (n & 0x1F));
        D_0048ACD0[n >> 5] &= mask;
        D_0048AD10[n >> 5] &= mask;
        D_0048AD50[n >> 5] &= mask;
    } else {
        D_0048AC90[p][n >> 5] &= ~(1 << (n & 0x1F));
    }
}

/* script_op_route_global: room script command, route global.
   Op 0x0B online: flag args[1] set (args[2]) as args[0] says: 0 an event flag (told as ours),
   1 a per-player flag, 2 an event flag (told as the scene's).
   Both games. */
#ifdef VERSION_F2_PAL
/* script_op_route_global: room script command, route global.
   The PAL build reads the list into locals through a stepping copy of its pointer. */
s32 script_op_route_global(u32 *args) {
    u32 *q = args;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u8 a2 = *q++;

    s32 kind = a0;
    s32 n = a1;
    s32 on = a2;

    switch (kind) {
    case 0:
        EvFlag_PutAsOurs(n, on);
        break;
    case 1:
        if ((u8)on == 0) {
            clear_first_script_flag_in_selected(n);
        } else {
            set_first_script_flag_in_selected(n);
        }
        break;
    case 2:
        EvFlag_PutAsScenario(n, on);
        break;
    }
    return 0;
}
#else
s32 script_op_route_global(u32 *args) {
    s32 kind = args[0];
    s32 n = args[1];
    s32 on = (u8)args[2];

    switch (kind) {
    case 0:
        EvFlag_PutAsOurs(n, on);
        break;
    case 1:
        if ((u8)on == 0) {
            clear_first_script_flag_in_selected(n);
        } else {
            set_first_script_flag_in_selected(n);
        }
        break;
    case 2:
        EvFlag_PutAsScenario(n, on);
        break;
    }
    return 0;
}
#endif

/* script_op_route_second_context: room script command, route second context.
   Op 0x0C online: flag args[1] of the second event set on or off (args[2]), locally (args[0] 0) or
   told to the others too.
   Both games. */
#ifdef VERSION_F2_PAL
/* script_op_route_second_context: room script command, route second context.
   The PAL build reads the list into locals through a stepping copy of its pointer. */
s32 script_op_route_second_context(u32 *args) {
    u32 *q = args;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u32 a2 = *q++;

    s32 shared = a0;
    u32 n = a1;
    s32 on = a2;

    if (shared == 0) {
        if (on == 0) {
            gGlobalFlags[n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            gGlobalFlags[n >> 5] |= 1 << (n & 0x1F);
        }
    } else if (on == 0) {
        clear_second_script_flag_in_selected(n);
    } else {
        set_second_script_flag_in_selected(n);
    }
    return 0;
}
#else
s32 script_op_route_second_context(u32 *args) {
    s32 shared = args[0];
    u32 n = args[1];
    s32 on = args[2];

    if (shared == 0) {
        if (on == 0) {
            gGlobalFlags[n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            gGlobalFlags[n >> 5] |= 1 << (n & 0x1F);
        }
    } else if (on == 0) {
        clear_second_script_flag_in_selected(n);
    } else {
        set_second_script_flag_in_selected(n);
    }
    return 0;
}
#endif

/* Op 0x1A1 online: the partner AI mode args[2] for player args[1] (args[0] 0), or for the partners
   playing character args[1].
   File 1 only. */
s32 script_op_1a1_set_single_actor_weight(u32 *args) {
    s32 who = args[1];
    s32 mode = args[2];
    DrawObjFull *p;
    u32 i;

    if (args[0] == 0) {
        p = &gPlayers[who];
        if (p->active != 0 && p->isNpc != 0) {
            select_single_actor_weight_profile_candidate(p, mode);
        }
    } else {
        for (p = gPlayers, i = 0; i < D_0023BE14; i++, p++) {
            if (p->active != 0 && p->isNpc != 0 && p->character == who) {
                select_single_actor_weight_profile_candidate(p, (u32)mode);
            }
        }
    }
    return 0;
}

/* Op 0x1A4 online: The partner script ops (offline): on player args[0] when it is a partner.
   Both games. */
s32 script_op_1a4_set_active_single_actor(u32 *args) {
    s32 v = args[1];
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    switch (v) {
    case 0:
        p->unkFF1 = 0;
        break;
    case 1:
        p->unkFF1 = 1;
        break;
    }
    return 0;
}

/* Op 0x1A5 online: Every partner: unk1034 = (args[0] == 1).
   File 1 only. */
s32 script_op_1a5_set_eight_active_single(u32 *args) {
    DrawObjFull *p;
    s32 i;
    s32 v = args[0];

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active != 0 && p->isNpc != 0) {
            if (v != 1) {
                p->unk1034 = 0;
            } else {
                p->unk1034 = 1;
            }
        }
    }
    return 0;
}

/* Op 0x1A6 online: for a partner in play, stores args[1] and a goal kind picked from args[2], then restarts its
   goal and action. File 2 keeps the two one word further on. */
#ifdef VERSION_F2
#define SINGLE_ACTOR_KIND unk10A0
#define SINGLE_ACTOR_ARG f2_unk_10C8
#else
#define SINGLE_ACTOR_KIND unk109C
#define SINGLE_ACTOR_ARG unk10A0
#endif
/* Both games. */
#ifdef VERSION_F2_PAL
/* The PAL build reads the list into locals through a stepping copy of its pointer. */
s32 script_op_1a6_set_single_actor(u32 *args) {
    u32 *q = args;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u32 a2 = *q++;

    s32 a = a1;
    s32 k = a2;
    DrawObjFull *p = &gPlayers[a0];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->SINGLE_ACTOR_ARG = a;
    switch (k) {
    default:
        p->SINGLE_ACTOR_KIND = -1;
        break;
    case 0:
        p->SINGLE_ACTOR_KIND = 4;
        break;
    case 1:
        p->SINGLE_ACTOR_KIND = 2;
        break;
    case 2:
        p->SINGLE_ACTOR_KIND = 0;
        break;
    case 3:
        p->SINGLE_ACTOR_KIND = 1;
        break;
    }
    set_single_actor_goal_and_clear_nested_state_candidate(p, 0);
    set_single_actor_action_and_clear_substates(p, 0);
    return 0;
}
#else
s32 script_op_1a6_set_single_actor(u32 *args) {
    s32 a = args[1];
    s32 k = args[2];
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->SINGLE_ACTOR_ARG = a;
    switch (k) {
    default:
        p->SINGLE_ACTOR_KIND = -1;
        break;
    case 0:
        p->SINGLE_ACTOR_KIND = 4;
        break;
    case 1:
        p->SINGLE_ACTOR_KIND = 2;
        break;
    case 2:
        p->SINGLE_ACTOR_KIND = 0;
        break;
    case 3:
        p->SINGLE_ACTOR_KIND = 1;
        break;
    }
    set_single_actor_goal_and_clear_nested_state_candidate(p, 0);
    set_single_actor_action_and_clear_substates(p, 0);
    return 0;
}
#endif
#undef SINGLE_ACTOR_KIND
#undef SINGLE_ACTOR_ARG

/* Op 0x1A7 online.
   File 1 only. */
s32 script_op_1a7_clear_single_actor(u32 *args) {
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->unk10A0 = 0;
    p->unk109C = -1;
    set_single_actor_goal_and_clear_nested_state_candidate(p, 0);
    set_single_actor_action_and_clear_substates(p, 0);
    return 0;
}

/* Op 0x1A8 online: Every partner: unk10A8 = args[0] (0-2).
   File 1 only. */
s32 script_op_1a8_set_eight_active_single(u32 *args) {
    DrawObjFull *p;
    s32 i;
    s32 v = args[0];

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active != 0 && p->isNpc != 0) {
            switch (v) {
            default:
                p->unk10A8 = 0;
                break;
            case 1:
                p->unk10A8 = 1;
                break;
            case 2:
                p->unk10A8 = 2;
                break;
            }
        }
    }
    return 0;
}

/* Op 0x1A9 online: Partner args[0] leaves.
   File 1 only. */
s32 script_op_1a9_deactivate_single_actor(u32 *args) {
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->status |= 0x5E0;
    Char_DropHeldItems(p, 0);
    p->active = 0;
    p->visible = 0;
    return 0;
}

#ifdef VERSION_F2
void func_7D7050(f32 *out, s32 id, s32 place);
s32 func_7D6FE0(f32 r, f32 *pos, f32 *to);
#endif
/* Op 0x1AA online: if partner args[0] is player args[1] at place args[2] and within 30 of it
   Both games. */
s32 script_op_1aa_condition_single_actor(u32 *args) {
    s32 id = args[1];
    s32 place = args[2];
    DrawObjFull *p = &gPlayers[args[0]];
    s32 r = 2;
    f32 pos[4];

    if (p->active == 0 || p->isNpc == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    if (p->room == id && p->waitPlace == place) {
#ifdef VERSION_F2
        func_7D7050(pos, p->room, p->waitPlace);
        if (func_7D6FE0(30.0f, p->pos, pos) == 0) {
#else
        copy_single_room_node_xyz(pos, p->room, p->waitPlace);
        if (positions_not_strictly_within_radius(30.0f, p->pos, pos) == 0) {
#endif
            r = 0;
        }
    }
    if (r != 0) {
        Script_SkipFalseIf();
    }
    return r;
}

/* Bit n of a flag array (the word is read before the mask is made).
   Both games. */
static inline s32 BitTest(u32 *a, u32 n) {
    u32 w = a[n >> 5];

    return w & (1 << (n & 0x1F));
}

/* Op 0x1AB online: Our partner leaves when event flag args[1] (args[0] 0: the shared one, else this player's)
   is args[2].
   Both games. */
s32 script_op_1ab_deactivate_selected_single(u32 *args) {
    s32 which = SCR_NEXT(args, 0);
    u32 n = SCR_NEXT(args, 1);
    s32 v = SCR_NEXT(args, 2);
    DrawObjFull *p = &gPlayers[gGame.playerNo];
    s32 hit = 0;

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    if (which == 0) {
        if (v != 0 && BitTest(gEventFlags, n)) {
            hit = 1;
        } else if (v == 0 && !BitTest(gEventFlags, n)) {
            hit = 1;
        }
    } else {
        if (v != 0 && query_first_context_selected_script_flag(n) != 0) {
            hit = 1;
        } else if (v == 0 && query_first_context_selected_script_flag(n) == 0) {
            hit = 1;
        }
    }
    if (hit != 0) {
        Char_DropHeldItems(p, 0);
        p->active = 0;
        p->visible = 0;
    }
    return 0;
}

/* Op 0x1A0 online.
   Both games. */
#ifdef VERSION_F2_PAL
/* The PAL build reads the list into locals through a stepping copy of its pointer. */
s32 script_op_1a0_select_single_resource(u32 *args) {
    u32 *q = args;
    u32 a0;
    u32 a1;
    u32 a2;

    a0 = args[0];
    a1 = args[1];
    q++;
    q++;
    a2 = q[0];

    select_single_resource_variant(a0, a1, a2);
    return 0;
}
#else
s32 script_op_1a0_select_single_resource(u32 *args) {
    select_single_resource_variant(args[0], args[1], args[2]);
    return 0;
}
#endif

/* Op 0x50 online: Sets the value of the zones (and, for the player, the offline switches) of kind 0 with id
   args[0] or kind 2 with ids args[0], args[2] to args[1].
   Both games. */
s32 func_006CDA90(u32 *args) {
    s32 v;
    s32 id;
    s32 id2;
    Zone *z;
    SglSwitch *e;
    s32 i;

    id = SCR_NEXT(args, 0);
    v = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);

    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 0) {
                if (z->u.id == id) {
                    z->unk6C = v;
                    z->unk72 = 0;
                }
                z = z->next;
            } else if (z->kind == 2) {
                if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                    z->unk6C = v;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->on != 0) {
            if (e->kind == 0 && e->id == id) {
                e->val = v;
            }
            if (e->kind == 2 && e->id == id && e->id2 == id2) {
                e->val = v;
            }
        }
    }
    return 0;
}

/* Op 0xF3 online: Sets the value (0x66) of the zone with id args[0] (kind 2: both of its halves) to args[1].
   Both games. */
s32 script_op_f3_set_scene_half_66(u32 *args) {
    s32 id = args[0];
    s32 v = (u16)args[1];
    Zone *z;

    if (gScriptOwner == 0) {
        z = Zone_FindDoorSub(id, 0);
        if (z == NULL) {
            return 0;
        }
        if (z->kind == 0) {
            FIELD(z, s16, 0x66) = v;
        } else if (z->kind == 2) {
            v = FIELD(z, s16, 0x66) = v;
            z = Zone_FindDoorSub(id, 1);
            FIELD(z, s16, 0x66) = v;
        }
    }
    return 0;
}

/* Op 0xF0 online: Clears what script_op_f1_set_room_mask_byte marks.
   Both games. */
s32 script_op_f0_clear_room_mask_byte(u32 *args) {
    s32 n = args[0];

    if (gScriptOwner == 0) {
        clear_indexed_upper_scene_render_mask_bit_candidate(n);
    }
    gPartnerRooms[gScriptRoom].ids[n] = 0;
    return 0;
}

/* Op 0xF1 online: Marks id args[0] (in the scene: set_indexed_upper_scene_render_mask_bit_candidate's flag too) as done for this player.
   Both games. */
s32 script_op_f1_set_room_mask_byte(u32 *args) {
    s32 n = args[0];

    if (gScriptOwner == 0) {
        set_indexed_upper_scene_render_mask_bit_candidate(n);
    }
    gPartnerRooms[gScriptRoom].ids[n] = 1;
    return 0;
}

/* Op 0xF6 online: Arms the kind-13 zones with id args[0], with args[1] (at 0x62).
   Both games. */
s32 script_op_f6_activate_category_d_scene(u32 *args) {
    s32 id;
    s16 v;
    Zone *z;

    id = args[0];
    v = args[1];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 13) {
                if (z->unk44 == id) {
                    z->on = 1;
                    FIELD(z, s16, 0x62) = v;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    return 0;
}

/* Op 0x104 online: Arms the zones of kind args[0] with id args[1] (and second id args[2] for kinds 2 and 3;
   where a kind keeps its id differs) and the matching offline switches.
   Both games. */
s32 func_006CEB20(u32 *args) {
    s32 kind;
    s32 id;
    s32 id2;
    Zone *z;
    SglSwitch *e;
    s32 i;

    kind = SCR_NEXT(args, 0);
    id = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (kind != z->kind) {
                z = z->next;
            } else {
                switch (z->kind) {
                case 0:
                    if (z->u.id == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 1:
                    if (z->u.id == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 2:
                    if (z->kind == 2) {
                        if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                            z->on = 1;
                        }
                        z = z->next;
                        break;
                    }
                    z = z->next;
                    break;
                case 3:
                    if (z->u.id == id && (z->unk44 & 1) == id2) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 4:
                    if (z->unk44 == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 6:
                    if (FIELD(z, s32, 0x54) == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 7:
                    if (FIELD(z, s32, 0x70) == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 11:
                    if (z->u.id == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 13:
                    if (z->unk44 == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                default:
                    z = z->next;
                    break;
                }
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == kind && e->id == id && (e->kind != 2 || e->id2 == id2) &&
            (e->kind != 3 || (e->id2 & 1) == id2)) {
            e->on = 1;
        }
    }
    return 0;
}

/* Op 0x105 online: Disarms the zones of kind args[0] with id args[1] (and second id args[2] for kinds 2 and 3;
   where a kind keeps its id differs) and the matching offline switches.
   Both games. */
s32 func_006CEDB0(u32 *args) {
    s32 kind;
    s32 id;
    s32 id2;
    Zone *z;
    SglSwitch *e;
    s32 i;

    kind = SCR_NEXT(args, 0);
    id = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (kind != z->kind) {
                z = z->next;
            } else {
                switch (z->kind) {
                case 0:
                    if (z->u.id == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 1:
                    if (z->u.id == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 2:     /* (the original re-tests the kind, falling into case 3) */
                    if (z->kind == 2) {
                        if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                            z->on = 0;
                        }
                        z = z->next;
                        break;
                    }
                    z = z->next;
                case 3:
                    if (z->u.id == id && (z->unk44 & 1) == id2) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 4:
                    if (z->unk44 == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 6:
                    if (FIELD(z, s32, 0x54) == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 7:
                    if (FIELD(z, s32, 0x70) == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 11:
                    if (z->u.id == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 13:
                    if (z->unk44 == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                default:
                    z = z->next;
                    break;
                }
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == kind && e->id == id && (e->kind != 2 || e->id2 == id2) &&
            (e->kind != 3 || (e->id2 & 1) == id2)) {
            e->on = 0;
        }
    }
    return 0;
}

/* Op 0x53 online: Disarms the kind-3 zones (sub-kinds 0 and 2) and the kind-4 zones (0x64 0) with id args[0],
   and the matching offline switches.
   Both games. */
s32 func_006CDD80(u32 *args) {
    s32 id;
    Zone *z;
    SglSwitch *e;
    s32 i;

    id = args[0];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2)) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else if (z->kind == 4 && FIELD(z, s32, 0x64) == 0) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 3 && e->id == id && (e->id2 == 0 || e->id2 == 2)) {
            e->on = 0;
        }
    }
    return 0;
}

/* Op 0x52 online: Arms the kind-3 zones (sub-kinds 0 and 2; 2 also takes args[1] at 0x58) and the kind-4 zones
   (0x64 0) with id args[0], and the matching offline switches.
   Both games. */
s32 func_006CDC00(u32 *args) {
    s32 id;
    Zone *z;
    u16 v;
    SglSwitch *e;
    s32 i;

    id = args[0];
    v = args[1];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2)) {
                if (z->u.id == id) {
                    z->on = 1;
                    if (z->unk44 == 2) {
                        FIELD(z, u16, 0x58) = v;
                    }
                }
                z = z->next;
            } else if (z->kind == 4 && FIELD(z, s32, 0x64) == 0) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 3 && e->id == id && (e->id2 == 0 || e->id2 == 2)) {
            e->on = 1;
        }
    }
    return 0;
}

/* Op 0x58 online: Arms the kind-3 zones (sub-kinds 1 and 3; 3 also takes args[1] at 0x58) and the kind-4 zones
   (0x64 1) with id args[0], and the matching offline switches.
   Both games. */
s32 func_006CDFF0(u32 *args) {
    s32 id;
    Zone *z;
    u16 v;
    SglSwitch *e;
    s32 i;

    id = args[0];
    v = args[1];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 1 || z->unk44 == 3)) {
                if (z->u.id == id) {
                    z->on = 1;
                    if (z->unk44 == 3) {
                        FIELD(z, u16, 0x58) = v;
                    }
                }
                z = z->next;
            } else if (z->kind == 4 && FIELD(z, s32, 0x64) == 1) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 3 && e->id == id && (e->id2 == 1 || e->id2 == 3)) {
            e->on = 1;
        }
    }
    return 0;
}

/* Starts thread t on routine 8 of room's script (and thread 5 on routine 12).
   Both games. */
void func_006CCE30(s32 t, s32 room) {
    u32 **tbl;

    gOptions.unk29 = 1;
    tbl = D_0084E344[room].tbl;
    gScript.entry[t] = 8;
    gScript.wait[t] = 0;
    gScript.pc[t] = tbl[8];
    gScript.base[t] = tbl;
    gScript.entry[5] = 0xC;
    gScript.wait[5] = 0;
    gScript.pc[5] = tbl[0xC];
    gScript.base[5] = tbl;
}

/* Starts each of the first three characters' threads on their rooms' scripts.
   Both games. */
void func_006CCD20(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gPlayers[i].active != 0) {
            func_006CCE30(*(s32 *)D_00708478[i], gPlayers[i].room);
        }
    }
}

/* Offline, for a partner: starts its character's thread on its room's script.
   Both games. */
void func_006CCDA0(DrawObjFull *o) {
    if (o->kind < 3) {
        func_006CCE30(*(s32 *)D_00708478[o->kind], o->room);
    }
}

/* Runs the first character's thread on room's script, as our own player.
   Both games. */
void func_006CCDE0(s32 room) {
    func_006CCE30(*(s32 *)D_00708478[0], room);
    gScriptOwner = 2;
    gScriptRoom = room;
    gScriptPlayerNo = 1;
    interpret_context_filtered_room_script(D_00708478[0][0]);
}
