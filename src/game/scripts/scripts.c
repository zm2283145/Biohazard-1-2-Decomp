// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scripts.c */
/* The room script's instructions (the table at D_006E3870, by opcode). Each gets the words after
   the opcode and returns 0 to go on to the next instruction, 1 when it set the pc itself, or 2
   when it jumped (the interpreter re-reads the instruction at the new pc). An if-instruction
   counts a level in unk78 and, when false, skips to the matching else/endif (Script_SkipFalseIf). */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"

#define CUR ((u8)D_0048BE70.cur)
#define BIT_SET(a, n) ((a)[(u32)(n) >> 5] |= 1 << ((n) & 0x1F))
#define BIT_CLR(a, n) ((a)[(u32)(n) >> 5] &= ~(1 << ((n) & 0x1F)))

/* (0x198 bytes each; the first also holds the globals) */
#ifdef VERSION_F2
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
#else
#ifdef VERSION_F2
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
#else
#ifdef VERSION_F2
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
#else
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x34 - 0x26];
    s8 unk34;           /* 0x34 */
    u8 unk35[0x198 - 0x35];
} Unk3AEF50;
#endif
#endif
#endif

typedef struct {
    s8 unk0;
    u8 unk1[0x24 - 1];
    s16 unk24;          /* 0x24 */
} Unk584500;

typedef struct {
    u8 unk0;
    u8 unk1[3];
    u16 unk4;           /* 0x04 */
    u8 unk6[0x4C - 6];
    u8 unk4C[4];        /* 0x4C */
    u8 unk50[0x78 - 0x50];
} Unk3614F0;

/* Room table entry [args[0]][args[1]] = the difficulty's value args[2] (< 100), or the script's
   own table's (100 and up). */
typedef struct {
    u16 v[0x10];
} DiffVals;

/* Adds (args[1], args[2]) to room args[0]'s 4 pairs (in the first free one). */
typedef struct {
    u16 a;
    u16 b;
} RoomPair;

/* The scene's bytes 0x294-0x295 (in D_0048AC10). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[0xE];
} Scene294;

typedef struct {
    u8 unk0[0x11F2];
    u16 ids[8];         /* 0x11F2: (of the zones script_op_random_filtered_type_five armed) */
} SceneArmed;           /* (D_0048AC10's view here) */

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

typedef struct {
    s8 u, v, w, h;
} PicRect;

typedef struct {
    PicRect r[12];
} PicRects;

/* Script op: if placed thing (D_003967B0[args[0]][3]) is in state args[1] and not moving. */
typedef struct {
    u8 unk0[2];
    u8 state;           /* 0x02 */
    u8 unk3[0x24 - 3];
    s32 flags;          /* 0x24: 2 moving */
    u8 unk28[0x3C - 0x28];
} PlacedView;

/* (part of D_0048AC10) */
typedef struct {
    u8 unk0[0x280];
    u8 e[4][3];         /* 0x280: four entries of 3 bytes (0xFF first: none) */
} SceneSlots;

/* The scene's bit arrays (inside D_0048AC10). */
extern u32 D_0048AC10[];

extern u32 D_0048ACD0[];
extern u32 D_0048AD90[];        /* the event flags */
extern u32 D_0048ADD0[];
extern Unk3AEF50 D_003AEF50[];
extern s8 D_0023BE14;                   /* characters in the game */
extern DrawObjFull D_00476DD0[];
extern Unk3614F0 D_003614F0[0x40];
extern u32 D_006E3510[];        /* the message when our character can't talk */
extern u8 D_00470090[];
extern DiffVals D_006E36D0[];
extern u16 D_00472F90[0x80][0x18];
extern void (*D_006D67A0[])(Job *j);      /* the jobs' functions by kind (us) */
extern void (*D_006D67D0[])(Job *j);      /* (the other players, offline) */

/* Script op: start job args[1] of kind args[0] for us (offline: for player 1 or 2 when they
   are "us") with args[2..6], unless it runs already. */
extern void (*D_006D66F0[])(Job *j); /* the room's job, by room */
extern u16 D_0048BF28[8];
extern s16 D_0048BF18[8];
extern RoomPair D_0048A010[][4];

/* NPCs by model id: ids from 200 are the room's (D_0048BE80[id] + 200). */
extern u8 D_0048BE80[];

extern s8 D_0048AF30[];
extern Scene294 D_0048AEA4;
extern u8 D_006E3860[][4];      /* by difficulty: which of four choices, by a random 0-3 */
extern s16 D_006E35F0[];
extern PicRects D_006E3610;
extern s8 D_003967B0[][4];
extern PlacedView D_00395720[32];

u32 *Script_SkipInstructions(u32 *pc, u32 n);
void EvFlag_PutAsOurs(s32 id, u8 arg);
void EvFlag_PutAsScene(s32 id, u8 arg);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 a, u16 b);
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(f32 scale, s16 a, u8 b, s16 c);
void RoomLightSet_Select(u8 a);
void RoomLightSet_LightOn(u8 a);
void RoomLightSet_LightOff(u8 a);
void ItemPlace_Restore(s16 a);
void ItemPlace_Take(s16 a);
void ItemPlace_Show(s16 a);
void enable_resource_alternate_create(s16 a);
s8 ItemPlace_IsTaken(s16 a);
void Item_TakeFromHolder(s16 a);
Unk584500 *ItemSlot_FindOwned(s16 id, s16 *out);
void ItemPlace_SetGlint(s16 a, s8 b);
ItemSlot *ItemSlot_NewOwned(u16 owner, u16 id, s16 arg);
void Script_SkipElse(void);
s32 Scr_IfFlagAB(u32 *args);
void *memset(void *p, s32 c, u32 n);
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);
u8 resolve_resource_byte_id_table32(u8 model);
void FlagWord_Clear(s32 row, s32 bit, s32 col);
void FlagWord_Set(s32 row, s32 bit, s32 col);
void Char_AddExtraItem(DrawObjFull *p, u8 slot);
s32 script_op_add_resource_to_type7_actor(u32 *args);
void func_00652820(u32 id);
void set_inactive_auxiliary_descriptor_room_position_and_heading(u16 id, s32 a, f32 *pos, u16 b);
void Npc_FindRecord(u16 id, s32 a, s32 flags);
void reset_collision_proxy_type_five_contact_status_fields_candidate(Zone *z);
s32 is_locally_controlled_actor(DrawObjFull *o);
#ifdef PLATFORM_PC
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
#else
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);   /* (returns u8, but this file saw s32: no masking) */
#endif
s32 Zone_Contains(Zone *z, f32 *p);
void create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(Zone *z);
void set_first_matching_record2e_and_emit(u8 a, u8 b, u8 c);
s32 get_first_room_owner(s32 room);
void func_001B2C70(void);
void func_001B2C80(void);
s32 request_stream_or_prior_transition(s32 n, s32 bgm, s32 c);
void emit_textured_sprite_from_desc(SpriteQuad *q);

/* 0x00, and the unused opcodes */
s32 Scr_Nop(u32 *args) {
    return 0;
}

/* Op 0x01: marks the loop start (the next instruction) */
s32 Scr_LoopStart(u32 *args) {
    D_0048BE70.loop[CUR] = D_0048BE70.pc[CUR] + SCRIPT_LEN(*D_0048BE70.pc[CUR]);
    return 0;
}

/* Op 0x02: back to the loop start */
s32 Scr_LoopBack(u32 *args) {
    D_0048BE70.pc[CUR] = D_0048BE70.loop[CUR];
    return 1;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Op 0x03: goes forward args[0] instructions */
s32 Scr_Skip(u32 *args) {
    D_0048BE70.pc[CUR] = Script_SkipInstructions(D_0048BE70.pc[CUR], args[0]);
    return 1;
}

/* Op 0x04: sleeps args[0] frames */
s32 Scr_Sleep(u32 *args) {
    D_0048BE70.wait[CUR] = args[0];
    return 0;
}

/* Op 0x05: starts our timer args[0] (args[1] frames, args[2] what for) unless it runs */
s32 Scr_StartTimer(u32 *args) {
    u32 i = args[0];
    s32 c = args[1];
    u8 a = args[2];

    if (D_0048BE24[D_0048BF60.unk1D].on[i] != 0) {
        return 0;
    }
    D_0048BE24[D_0048BF60.unk1D].on[i] = 1;
    D_0048BE24[D_0048BF60.unk1D].arg[i] = a;
    D_0048BE24[D_0048BF60.unk1D].count[i] = c;
    return 0;
}

/* Op 0x06: stops our timer args[0] */
s32 Scr_StopTimer(u32 *args) {
    D_0048BE24[D_0048BF60.unk1D].on[args[0]] = 0;
    return 0;
}

/* Op 0x07: on to the next routine */
s32 Scr_NextRoutine(u32 *args) {
    D_0048BE70.entry[CUR]++;
    D_0048BE70.pc[CUR] = D_0048BE70.base[CUR][D_0048BE70.entry[CUR]];
    return 1;
}

/* Op 0x08: if event flag args[0] is (byte) args[1] */
s32 Scr_IfEventFlag(u32 *args) {
    u32 n = args[0];
    s8 v = args[1];
    u32 *w;

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        w = &D_0048AD90[n >> 5];
        if (!(*w & (1 << (n & 0x1F)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        w = &D_0048AD90[n >> 5];
        if (*w & (1 << (n & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Op 0x0A: back to the loop start */
s32 Scr_LoopBackAndYield(u32 *args) {
    D_0048BE70.pc[CUR] = D_0048BE70.loop[CUR];
    return 1;
}

/* Op 0x0B: args[0] 0: EvFlag_PutAsOurs, 1: sets/clears a scene bit, 2: EvFlag_PutAsScene */
s32 Scr_FlagOp(u32 *args) {
    u32 n = args[1];
    u8 v = args[2];

    switch (args[0]) {
    case 0:
        EvFlag_PutAsOurs(n, v);
        break;
    case 1:
        if (v == 0) {
            BIT_CLR(D_0048AC10, n);
        } else {
            BIT_SET(D_0048AC10, n);
        }
        break;
    case 2:
        EvFlag_PutAsScene(n, v);
        break;
    }
    return 0;
}

/* Op 0x0C: sets/clears (args[2]) bit args[1] of D_0048ADD0 (args[0] 0) or D_0048ACD0 */
s32 Scr_SetFlag(u32 *args) {
    u32 n = args[1];
    s32 v = args[2];

    if (args[0] == 0) {
        if (v == 0) {
            D_0048ADD0[n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            D_0048ADD0[n >> 5] |= 1 << (n & 0x1F);
        }
    } else if (v == 0) {
        D_0048ACD0[n >> 5] &= ~(1 << (n & 0x1F));
    } else {
        D_0048ACD0[n >> 5] |= 1 << (n & 0x1F);
    }
    return 0;
}

/* Op 0x0D. */
s32 Scr_NextRoutineAndYield(u32 *args) {
    D_0048BE70.entry[CUR]++;
    D_0048BE70.pc[CUR] = D_0048BE70.base[CUR][D_0048BE70.entry[CUR]];
    return 1;
}

/* Op 0x10. */
s32 Scr_CameraOn(u32 *args) {
    D_003AEF50[args[0]].unk34 = 1;
    return 0;
}

/* Op 0x11. */
s32 Scr_CameraOff(u32 *args) {
    D_003AEF50[args[0]].unk34 = 0;
    return 0;
}

/* Op 0x12. */
s32 Scr_AllCamerasOn(u32 *args) {
    Unk3AEF50 *p = D_003AEF50;
    s32 i;

    for (i = 0; i < p->count; i++) {
        p[i].unk34 = 1;
    }
    return 0;
}

/* Op 0x13. */
s32 script_op_sequence_parameter_adapter(u32 *args) {
    publish_selected_notification_ID_duration_and_active_record_candidate(args[0], args[1]);
    return 0;
}

/* Op 0x15. */
s32 Scr_ReleaseCamera(u32 *args) {
    u8 cur = D_003AEF50[0].cur;

    if (cur == *(u8 *)args) {
        D_003AEF50[0].unk6 = 0;
        D_003AEF50[cur].unk34 = 0;
    }
    return 0;
}

/* Op 0x14: if (D_003AEF50.unk25 != 4) is args[0] */
s32 script_op_condition_sequence_state_four(u32 *args) {
    s32 v = args[0];

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if (D_003AEF50[0].unk25 == 4) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (D_003AEF50[0].unk25 != 4) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Op 0x16: args[3] is a percentage */
s32 script_op_sequence_percent_parameter(u32 *args) {
    queue_camera_mode_five_task_parameters_and_clear_phase_candidate((f32)args[3] / 100.0f, (s16)args[1], (u8)args[0], (s16)args[2]);
    return 0;
}

/* Op 0x17: if (D_003AEF50.unk3 == args[0]) is args[1] */
s32 Scr_IfCamera(u32 *args) {
    s32 a = args[0];
    s32 b = args[1];

    D_0048BE70.unk78[CUR]++;
    if ((D_003AEF50[0].unk3 == a && b == 1) || (D_003AEF50[0].unk3 != a && b == 0)) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}

/* Op 0x20. */
s32 Scr_SelectLightSet(u32 *args) {
    RoomLightSet_Select(*(u8 *)args);
    return 0;
}

/* Op 0x23. */
s32 Scr_LightOn(u32 *args) {
    RoomLightSet_LightOn(*(u8 *)args);
    return 0;
}

/* Op 0x24. */
s32 Scr_LightOff(u32 *args) {
    RoomLightSet_LightOff(*(u8 *)args);
    return 0;
}

/* Op 0x25. */
s32 Scr_AllLightsOn(u32 *args) {
    s32 i;

    for (i = 0; i < 32; i++) {
        RoomLightSet_LightOn(i);
    }
    return 0;
}

/* Op 0x30. */
s32 Scr_RestoreItem(u32 *args) {
    ItemPlace_Restore(*(s16 *)args);
    return 0;
}

/* Op 0x31. */
s32 Scr_TakeItem(u32 *args) {
    ItemPlace_Take(*(s16 *)args);
    return 0;
}

/* Op 0x32. */
s32 Scr_ShowItem(u32 *args) {
    ItemPlace_Show(*(s16 *)args);
    return 0;
}

/* Op 0x33. */
s32 Scr_MakeItemArea(u32 *args) {
    enable_resource_alternate_create(*(s16 *)args);
    return 0;
}

/* Op 0x34: if ItemPlace_IsTaken(args[0]) */
s32 Scr_IfItemTaken(u32 *args) {
    s16 a = *(s16 *)args;

    D_0048BE70.unk78[CUR]++;
    if (ItemPlace_IsTaken(a) == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Op 0x35. */
s32 script_op_entity_parameter_adapter(u32 *args) {
    Item_TakeFromHolder(*(s16 *)args);
    return 0;
}

/* Op 0x36: compares ItemSlot_FindOwned(args[0])->unk24 with args[1] (args[2]: ==, !=, >=, <=, <, >) */
s32 Scr_IfItemCount(u32 *args) {
    s16 v = *(s16 *)&args[1];
    s16 mode = *(s16 *)&args[2];
    s16 tmp;
    Unk584500 *e;

    e = ItemSlot_FindOwned(*(s16 *)&args[0], &tmp);
    if (e == NULL || e->unk0 == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    switch (mode) {
    case 0:
        if (e->unk24 != v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 1:
        if (e->unk24 == v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 2:
        if (e->unk24 < v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 3:
        if (e->unk24 > v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 4:
        if (e->unk24 <= v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 5:
        if (e->unk24 >= v) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    }
    return 0;
}

/* Op 0x37. */
s32 script_op_entity_signed_byte_parameter(u32 *args) {
    ItemPlace_SetGlint((s16)args[0], (s8)args[1]);
    return 0;
}

/* Op 0x38: makes item args[1] for character args[0] and adds it to the character's extra items (unkC84, or unkC88 for
   items 400-420) */
s32 Scr_GiveCharExtraItem(u32 *args) {
    s16 n = *(s16 *)&args[0];
    s16 id = *(s16 *)&args[1];
    s16 c = *(s16 *)&args[2];
    ItemSlot *e;
    DrawObjFull *obj;
    s32 i;

    if (n < 0 || id < 0) {
        return 0;
    }
    e = ItemSlot_NewOwned(n, id, c);
    if (e == NULL) {
        return 0;
    }
    if (n < D_0023BE14) {
        obj = &D_00476DD0[n];
        if (obj->active == 0) {
            return 0;
        }
        if (id >= 400 && id < 421) {
            for (i = 0; i < 32; i++) {
                if (obj->unkC88[i] == 0) {
                    obj->unkC88[i] = e->index;
                    return 0;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (obj->unkC84[i] == 0) {
                    obj->unkC84[i] = e->index;
                    return 0;
                }
            }
        }
    }
    return 0;
}

/* Op 0x39: as op 0x38, for every active character of kind args[0] */
s32 Scr_GiveKindExtraItem(u32 *args) {
    s32 i;
    s16 id = *(s16 *)&args[1];
    s32 n;
    s16 arg = *(s16 *)&args[2];
    s8 kind = *(s8 *)&args[0];
    ItemSlot *e;
    DrawObjFull *obj;

    if (kind < 0 || id < 0) {
        return 0;
    }
    obj = D_00476DD0;
    for (n = 0; n < D_0023BE14; n++, obj++) {
        if (obj->active == 0 || obj->unkB98 != kind) {
            continue;
        }
        e = ItemSlot_NewOwned(n, id, arg);
        if (e == NULL) {
            return 0;
        }
        if (id >= 400 && id < 421) {
            for (i = 0; i < 32; i++) {
                if (obj->unkC88[i] == 0) {
                    obj->unkC88[i] = e->index;
                    return 0;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (obj->unkC84[i] == 0) {
                    obj->unkC84[i] = e->index;
                    return 0;
                }
            }
        }
    }
    return 0;
}

/* Op 0x3A: makes item args[1] for enemy args[0] and adds it to the enemy's extra items (unk4C) */
s32 Scr_GiveEnemyExtraItem(u32 *args) {
    s32 k;
    ItemSlot *e;
    s32 i;
    s16 n = *(s16 *)&args[0];
    s16 id = *(s16 *)&args[1];
    s16 arg = *(s16 *)&args[2];
    Unk3614F0 *q;

    if (n < 0 || id < 0) {
        return 0;
    }
    e = ItemSlot_NewOwned(n + 4, id, arg);
    if (e == NULL) {
        return 0;
    }
    q = D_003614F0;
    for (k = 0; k < 64; k++, q++) {
        if (q->unk0 != 0 && q->unk4 == n) {
            for (i = 0; i < 4; i++) {
                if (q->unk4C[i] == 0) {
                    q->unk4C[i] = e->index;
                    return 0;
                }
            }
        }
    }
    return 0;
}

/* Op 0x62: a message (args[0..4]); a stock one when our character is in no state to (status 0x80) */
s32 Scr_Message(u32 *args) {
    EventMsg m;

    if (D_00476DD0[D_0048BF60.unk1D].unkBA0 & 0x80) {
        if (D_0048BF60.unk28 == 0) {
            args = D_006E3510;
            D_0048BF60.unkA7 = 1;
        } else {
            return 0;
        }
    }
    D_0048BF60.unk28 = 1;
    if (D_00476DD0[D_0048BF60.unk1D].unkBA0 & 0x120) {
        D_0048BF60.unkA7 = 1;
    } else {
        D_0048BF60.unk28 = 1;
        m.v[0] = args[0];
        m.v[1] = args[1];
        m.v[2] = args[2];
        m.v[3] = args[3];
        m.v[4] = args[4];
        m.v[7] = 0;
        m.v[6] = 0;
        m.v[5] = 0;
        Msg_Queue(&m);
    }
    if (D_0048BF60.unkA7 != 0) {
        force_player_terminal_state(0);
    }
    D_0048BF50[0] = 0;
    return 0;
}

/* Op 0xE7: sets event flag args[0] once the kind 3 zone with that id holds every player (args[1] 0: players out of the
   game count as inside) or no player (args[1] 1). */
s32 Scr_SetFlagByZone(u32 *args) {
    s32 id = args[0];
    s32 found;
    u32 i;
    Zone *z;
    s32 n;
    DrawObjFull *p;

    switch (args[1]) {
    case 0:
        if (D_0023BD88 == 0x80) {
            return 0;
        }
        z = D_0023BD90;
        found = 0;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2)) {
                if (z->u.id == id) {
                    found = 1;
                    break;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
        n = 0;
        if (found != 0) {
            for (i = 0; i < *(u32 *)&D_0023BE14; i++) {
                p = &D_00476DD0[i];
                if (Char_IsOutOfGame(p, 0) != 0) {
                    n++;
                } else if (Zone_Contains(z, p->unk38) != 0) {
                    n++;
                }
            }
            if (*(u32 *)&D_0023BE14 == n) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        break;
    case 1:
        if (D_0023BD88 == 0x80) {
            return 0;
        }
        z = D_0023BD90;
        found = 0;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2)) {
                if (z->u.id == id) {
                    found = 1;
                    break;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
        n = 0;
        if (found != 0) {
            for (i = 0; i < *(u32 *)&D_0023BE14; i++) {
                p = &D_00476DD0[i];
                if (Char_IsOutOfGame(p, 0) == 0 && Zone_Contains(z, p->unk38) != 0) {
                    n++;
                }
            }
            if (n == 0) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        break;
    }
    return 0;
}

/* Op 0x157: arms the kind 12 zone args[0] and, when the player picked by slot (args[3] 0, 4: ours) or by character
   args[4] stands in it, raises the flag args[2] (as our event flag when args[1] is 0, else in the scene's flags). */
s32 Scr_SetFlagWhenInZone(u32 *args) {
    u32 flag;
    s32 scene;
    u8 who;
    s32 id;
    s32 bySlot;
    Zone *z;
    DrawObjFull *p;

    id = args[0];
    scene = args[1];
    flag = args[2];
    bySlot = args[3];
    who = args[4];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 0xC && z->u.id == 0 && z->unk44 == id) {
            break;
        }
        z = z->next;
    }
    if (z != NULL) {
        z->on = 1;
        if (bySlot == 0) {
            if (who == 4) {
                who = D_0048BF60.unk1D;
            }
            p = &D_00476DD0[who];
        } else {
            for (p = D_00476DD0; p < &D_00476DD0[4]; p++) {
                if (p->unkB98 == who) {
                    break;
                }
            }
        }
        if (p > &D_00476DD0[3] || (u8)Char_IsOutOfGame(p, 0) != 0) {
            return 0;
        }
        if (Zone_Contains(z, p->unk38) == 1) {
            if (scene == 0) {
                EvFlag_PutAsOurs(flag, 1);
            } else {
                D_0048AC10[flag >> 5] |= 1 << (flag & 0x1F);
            }
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_12_f2.c. */
/* Op 0xEA: if character kind args[0] is (args[1] 1) or isn't (0) one of the players */
s32 Scr_IfKindInGame(u32 *args) {
    u8 kind = *(u8 *)&args[0];
    u32 i;
    u8 v = *(u8 *)&args[1];
    u8 found = 0;

    D_0048BE70.unk78[CUR]++;
    for (i = 0; i < *(u32 *)&D_0023BE14; i++) {
        if (kind == D_00476DD0[i].unkB98) {
            found = 1;
            break;
        }
    }
    if ((v == 1 && found == 0) || (v == 0 && found == 1)) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Op 0xE4: else (reached from the true branch: skip to the endif) */
s32 Scr_Else(u32 *args) {
    Script_SkipElse();
    return 2;
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_12_f2.c. */
/* Op 0x155: if our character is (args[1] != 0) or isn't kind args[0] */
s32 Scr_IfOurKind(u32 *args) {
    u8 kind = *(u8 *)&args[0];
    s32 v = args[1];

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if (kind != D_00476DD0[D_0048BF60.unk1D].unkB98) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (kind == D_00476DD0[D_0048BF60.unk1D].unkB98) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Op 0x156: if the player picked by slot (args[0] 0, 4: ours) or by character (args[0] 1) passes test args[2] with
   the value args[3] is (args[4] 1) or isn't (0) true; test 0 is the character's number, 1 its kind, 2 a state byte,
   3 out of the game, 4 in room args[3], 5 who set event flag args[3], 6 a status bit, 7 a computer-controlled partner */
s32 Scr_IfPlayerTest(u32 *args) {
    u32 by = args[0];
    u32 key = args[1];
    u32 test = args[2];
    s32 val = args[3];
    s32 want = args[4];
    u32 i;
    u32 idx = 0xFF;
    DrawObjFull *p;
    s32 hit;

    D_0048BE70.unk78[CUR]++;
    if (by == 0) {
        idx = key;
        if (key == 4) {
            idx = D_0048BF60.unk1D;
        }
    } else if (by == 1) {
        for (i = 0; i < *(u32 *)&D_0023BE14; i++) {
            if (key == D_00476DD0[i].unkB98) {
                idx = i;
                break;
            }
        }
    }
    hit = 0;
    if (idx < *(u32 *)&D_0023BE14) {
        p = &D_00476DD0[idx];
        switch (test) {
        case 0:
            if (val & 0x80000000) {
                if ((val & 0xF) & (1 << p->kind)) {
                    hit = 1;
                }
            } else if (p->kind == val) {
                hit = 1;
            }
            break;
        case 1:
            if (val & 0x80000000) {
                if ((val & 0xFF) & (1 << p->unkB98)) {
                    hit = 1;
                }
            } else if (p->unkB98 == val) {
                hit = 1;
            }
            break;
        case 2:
            if ((u8)p->unkB99 == val) {
                hit = 1;
            }
            break;
        case 6:
            if (is_idle() == 1) {
                if (p->unkBA0 & 0x20) {
                    hit = 1;
                }
            } else if (p->unkBA0 & 0x100) {
                hit = 1;
            }
            break;
        case 4:
            if ((u8)Char_IsOutOfGame(p, 0) == 0 && p->unk1E2 == val) {
                hit = 1;
            }
            break;
        case 5:
            if (p->kind + 1 == D_0048BBE0[val]) {
                hit = 1;
            }
            break;
        case 3:
            if (Char_IsOutOfGame(p, 0) != 0) {
                hit = 1;
            }
            if (val == 1 && hit == 0 && (p->unkBA0 & 8)) {
                hit = 1;
            }
            break;
        case 7:
            if (is_idle() == 1 && p->isNpc != 0) {
                hit = 1;
            }
            break;
        }
    } else {
        hit = want ^ 1;
    }
    if (hit == want) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}

/* Op 0x150: if character args[0] (4: ours) is (args[2] != 0) or isn't player args[1], and alive */
s32 Scr_IfPlayerInRoom(u32 *args) {
    s32 n = args[0];
    u16 id = args[1];
    s32 v = args[2];

    if (n == 4) {
        n = D_0048BF60.unk1D;
    }
    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if ((u8)Char_IsOutOfGame(&D_00476DD0[n], 0) == 0 && id == D_00476DD0[n].unk1E2) {
            return 0;
        }
    } else {
        if ((u8)Char_IsOutOfGame(&D_00476DD0[n], 0) != 0 || id != D_00476DD0[n].unk1E2) {
            return 0;
        }
    }
    Script_SkipFalseIf();
    return 2;
}

/* Op 0xE5: endif. It counts the depth up, not down; the skips only compare depths, so it does no
   harm. */
s32 Scr_EndIf(u32 *args) {
    D_0048BE70.unk78[CUR]++;
    return 0;
}

/* Op 0xE6: if bit args[0] of D_0048ADD0 is args[1] */
s32 Scr_IfFlagB(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];
    u32 *w;

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        w = &D_0048ADD0[n >> 5];
        if (!(*w & (1 << (n & 0x1F)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        w = &D_0048ADD0[n >> 5];
        if (*w & (1 << (n & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Is event flag n set in flags? (The word is read into a local first: that is the original's
   operand order.) */
static inline u32 FlagTest(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}

/* Op 0xEC: if event flag args[0] is set and its D_0048ADD0 bit clear, is args[1] */
s32 Scr_IfFlagAB(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if (FlagTest(D_0048AD90, n)) {
            if (FlagTest(D_0048ADD0, n)) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (FlagTest(D_0048AD90, n) && !FlagTest(D_0048ADD0, n)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Op 0xEE: if D_0048BF60.unkBA compares with (byte) args[0] by (byte) args[1]: ==, !=, >=, <=, >, < */
s32 Scr_IfDifficulty(u32 *args) {
    u8 v = *(u8 *)&args[0];
    u8 op = *(u8 *)&args[1];

    D_0048BE70.unk78[CUR]++;
    switch (op) {
    case 0:
        if (D_0048BF60.unkBA == v) {
            return 0;
        }
        break;
    case 1:
        if (D_0048BF60.unkBA != v) {
            return 0;
        }
        break;
    case 2:
        if (D_0048BF60.unkBA >= v) {
            return 0;
        }
        break;
    case 3:
        if (D_0048BF60.unkBA <= v) {
            return 0;
        }
        break;
    case 4:
        if (D_0048BF60.unkBA > v) {
            return 0;
        }
        break;
    case 5:
        if (D_0048BF60.unkBA < v) {
            return 0;
        }
        break;
    }
    Script_SkipFalseIf();
    return 2;
}

/* Op 0xF2. */
s32 script_op_set_room_timer(s32 *args) {
    s32 a = args[0];
    s32 b = args[1];
    s32 v = args[2];

    if (v < 100) {
        D_00472F90[a][b] = D_006E36D0[D_0048BF60.unkBA].v[v & 0xF];
    } else {
        D_00472F90[a][b] = ((s32 *)(*(s32 *)(D_00306590.script + 0x34) + (D_0048BF60.unkBA << 6)))[(v - 100) & 0xF];
    }
    return 0;
}

/* Op 0xD0: start job args[1] (kind args[0]) running the room's function with args[2..6],
   unless it runs. */
s32 Scr_StartEvent(u32 *args) {
    s32 p = 0;
    u8 slot;
    u8 kind;
    Job *j;
    s32 me;

    if (is_idle() == 1) {
        me = D_0048BF60.unk1D;
        if (me != 0) {
            if (me > 2) {
                return 0;
            }
            p = me;
        }
    }
    slot = *(u8 *)&args[1];
    j = &D_00387670[p][slot];
    kind = *(u8 *)&args[0];
    if (j->active != 0) {
        return 0;
    }
    memset(j, 0, sizeof(Job));
    install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, kind, D_006D66F0[D_00306590.scenario], D_0048BF60.unk1D);
    j->args[0] = args[2];
    j->args[1] = args[3];
    j->args[2] = args[4];
    j->args[3] = args[5];
    j->args[4] = args[6];
    return 0;
}

/* Op 0xD1. */
s32 Scr_SetupEvent(u32 *args) {
    u8 slot;
    u8 kind;
    Job *j;
    u32 p = 0;
    u32 me;

    if (is_idle() == 1) {
        me = D_0048BF60.unk1D;
        if (me != 0) {
            if (me > 2) {
                return 0;
            }
            p = me;
        }
    }
    slot = *(u8 *)&args[1];
    j = &D_00387670[p][slot];
    kind = *(u8 *)&args[0];
    if (j->active != 0) {
        return 0;
    }
    memset(j, 0, sizeof(Job));
    if (p == 0) {
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, kind, D_006D67A0[kind], D_0048BF60.unk1D);
    } else {
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, kind, D_006D67D0[kind], D_0048BF60.unk1D);
    }
    j->args[0] = args[2];
    j->args[1] = args[3];
    j->args[2] = args[4];
    j->args[3] = args[5];
    j->args[4] = args[6];
    return 0;
}

/* Op 0xF4. */
s32 script_op_set_strided_halfword_bank(s32 *args) {
    u32 b = args[1];

    D_0048AFB0[args[0]][5] |= 1 << b;
    return 0;
}

/* Op 0x40: Flag word bits (D_0048AFB0, column 0): set, clear, and set/clear telling the others. */
s32 Scr_FlagWordSet(s32 *args) {
    FlagWord_Set(args[0], *(s32 *)((s32)args + 4), 0);
    return 0;
}

/* Op 0x41. */
s32 Scr_FlagWordClear(s32 *args) {
    FlagWord_Clear(args[0], *(s32 *)((s32)args + 4), 0);
    return 0;
}

/* Op 0x42. */
s32 Scr_FlagWordSetTold(s32 *args) {
    FlagWord_SetTold(args[0], *(s32 *)((s32)args + 4), 0);
    return 0;
}

/* Op 0x43. */
s32 Scr_FlagWordClearTold(s32 *args) {
    FlagWord_ClearTold(args[0], *(s32 *)((s32)args + 4), 0);
    return 0;
}

#ifdef VERSION_F2
extern u16 D_0048AFB4[][6];
#endif
/* Op 0xB8: if flag word args[0]'s bit args[1] (column 0) is args[2] */
s32 script_op_condition_strided_halfword(u32 *args) {
    s32 row = args[0];
    s32 bit = args[1];
    s32 v = args[2];
    u16 *w;

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
#ifdef VERSION_F2
        w = &D_0048AFB4[row][0];
#else
        w = &D_0048AFB0[row][0];
#endif
        if (!(*w & (1 << bit))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
#ifdef VERSION_F2
        w = &D_0048AFB4[row][0];
#else
        w = &D_0048AFB0[row][0];
#endif
        if (*w & (1 << bit)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Op 0x45: entry args[2] (of 8) of a table: args[1] (| 0x8000 with args[0]) and args[3]. */
s32 Scr_SetOption(s32 *args) {
    s32 f = args[0];
    s32 a = args[1];
    u32 i = args[2];
    s32 w = args[3];
    u16 v;

    if (i >= 8) {
        return 0;
    }
    v = a;
    if (f != 0) {
        v |= 0x8000;
    }
    D_0048BF28[i] = v;
    D_0048BF18[i] = w;
    return 0;
}

/* Op 0x68: For the players playing character args[0]: their 3-byte state in the scene (0x280) = {0,
   args[1], args[2]}; when that's us, a flag for the script. */
s32 script_op_queue_actor_type_control(u32 *args) {
    u8 kind;
    u8 me;
    s32 i;
    u8 b;
    u8 c;
    DrawObjFull *p;
    u8 *s;

    kind = args[0];
    b = args[1];
    c = args[2];
    me = D_0048BF60.unk1D;

    for (i = 0; i < 4; i++) {
        p = &D_00476DD0[i];
        if (kind == p->unkB98) {
            s = (u8 *)D_0048AC10 + i * 3;
            s[0x280] = 0;
            s[0x281] = b;
            s[0x282] = c;
            if (me == p->kind) {
                D_0048BE70.unkE0 = 1;
            }
        }
    }
    return 0;
}

/* Gives the player playing character 7 (if she has item 0x19D) args[1] of item args[0]
   (0x12C-0x12E), up to 3 in all (op 0x173). */
s32 script_op_add_resource_to_type7_actor(u32 *args) {
    s32 n = 0;
    u8 has = 0;
    s32 count = args[1];
    s32 who = -1;
    u16 id = args[0];
    DrawObjFull *p;
    s32 i;
    s32 k;
    ItemSlot *e;
    u16 it;
    u8 slot;

    if (count == 0) {
        return 0;
    }
    if (!(id >= 0x12C && id <= 0x12E)) {
        return 0;
    }
    for (p = D_00476DD0, i = 0; i < *(s32 *)&D_0023BE14; i++, p++) {
        if (p->active != 0 && p->unkB98 == 7) {
            who = i;
            for (k = 0; k < 32; k++) {
                if ((slot = p->unkC88[k]) != 0) {
                    it = D_003967D0[slot].unk6;
                    if (it == 0x19D) {
                        has = 1;
                    } else if (id == it) {
                        n++;
                    }
                }
            }
            break;
        }
    }
    if (who < 0 || has == 0 || n >= 3) {
        return 0;
    }
    /* match: the conditional expression keeps the loop start out of the branch delay slot. */
    count = count + n > 3 ? 3 - n : count;
    for (k = 0; k < count; k++) {
        e = ItemSlot_NewOwned(who, id, 1);
        if (e == NULL) {
            return 0;
        }
        Char_AddExtraItem(p, e->index);
    }
    return 0;
}

/* Op 0x85. */
s32 script_op_insert_object_halfword_pair(u32 *args) {
    s32 room = args[0];
    s32 i;
    u16 a = args[1];
    u16 b = args[2];

    for (i = 0; i < 4; i++) {
        if (D_0048A010[room][i].a == 0xFFFF && D_0048A010[room][i].b == 0xFFFF) {
            D_0048A010[room][i].a = a;
            D_0048A010[room][i].b = b;
            break;
        }
    }
    return 0;
}

/* Op 0x6B. */
s32 script_op_raise_global_request_4bae30(u32 *args) {
    D_0048BF60.unk60 = 1;
    return 0;
}

/* Op 0x82. */
s32 script_op_object_action_adapter_6844c0(u32 *args) {
    u32 id = args[0];

    if (id >= 200) {
        id = D_0048BE80[id] + 200;
    }
    func_00652820(id);
    return 0;
}

/* Op 0x89: A sound at (args[2..4]). */
s32 script_op_object_position_adapter(u32 *args) {
    s32 id = *(u16 *)args;
    f32 pos[3];
    s32 a;

    if (id >= 200) {
        id = (u16)(D_0048BE80[id] + 200);
    }
    a = args[1];
    pos[0] = (s32)args[2];
    pos[1] = (s32)args[3];
    pos[2] = (s32)args[4];
    set_inactive_auxiliary_descriptor_room_position_and_heading(id, a, pos, args[5]);
    return 0;
}

/* Op 0x8A. */
s32 script_op_object_flags_40000000(u16 *args) {
    s32 id = args[0];

    if (id >= 200) {
        id = (u16)(D_0048BE80[id] + 200);
    }
    Npc_FindRecord(id, *(s32 *)((s32)args + 4), 0x40000000);
    return 0;
}

/* Op 0x8B. */
s32 script_op_object_flags_40000008(u32 *args) {
    s32 id = *(u16 *)args;

    if (id >= 200) {
        id = (u16)(D_0048BE80[id] + 200);
    }
    Npc_FindRecord(id, -1, 0x40000008);
    return 0;
}

/* Op 0x8C. */
s32 script_op_object_flags_select_high_bit(u32 *args) {
    s32 id = *(u16 *)args;

    if (id >= 200) {
        id = (u16)(D_0048BE80[id] + 200);
    }
    Npc_FindRecord(id, -1, (args[1] != 0 ? 0x80000000 : 0x40000000) | 0x10);
    return 0;
}

/* Op 0x83. */
s32 script_op_store_indexed_byte_4b9da0(u32 *args) {
    D_0048AF30[args[0]] = args[1];
    return 0;
}

/* Op 0x110: Script variable args[0] (0-3, at 0xC8) = args[1] */
s32 Scr_SetVar(u32 *args) {
    s32 i = args[0];

    if ((u32)i > VER(3, 7)) {
        return 0;
    }
    (&D_0048BE70.unkC8)[i] = args[1];
    return 0;
}

/* Op 0x114. */
s32 Scr_ClearVars(u32 *args) {
    s32 i;

    for (i = VER(3, 7); i >= 0; i--) {
        (&D_0048BE70.unkC8)[i] = 0;
    }
    return 0;
}

/* Op 0x120. */
s32 Scr_TimerOn(u32 *args) {
    set_or_clear_auxiliary_spk_bit(args[0], 1);
    return 0;
}

/* Op 0x121. */
s32 Scr_TimerOff(u32 *args) {
    set_or_clear_auxiliary_spk_bit(args[0], 0);
    return 0;
}

/* Op 0x122: Byte 0x295 = args[0]; when it changes, byte 0x294 = 0xFF. */
s32 script_op_change_global_byte(u32 *args) {
    if (D_0048AEA4.unk1 != args[0]) {
        D_0048AEA4.unk1 = args[0];
        D_0048AEA4.unk0 = 0xFF;
    }
    return 0;
}

/* Op 0x4A: The zones of kind 0 and 2 with id args[0]: flag 0x73 (kind 0) or 0x72 (kind 2) set and
   0x74 = args[1] << 12 | args[2]. */
s32 func_0065C570(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 a = args[1];
    s32 b = args[2];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (z = D_0023BD90; z != NULL; z = z->next) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk73 = 1;
#ifdef VERSION_F2
                FIELD(z, u16, 0x6A) = (a << 12) | b;
#else
                *(u16 *)&z->unk74 = (a << 12) | b;
#endif
            }
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk72 = 1;
#ifdef VERSION_F2
                FIELD(z, u16, 0x6A) = (a << 12) | b;
#else
                *(u16 *)&z->unk74 = (a << 12) | b;
#endif
            }
        }
    }
    return 0;
}

/* Op 0x5F: The zones of kind 0 and 2 with id args[0]: 0x68 (unk5A[7]) = args[1]. */
s32 Scr_SetDoorLock(u32 *args) {
    Zone *z;
    s32 id = args[0];
    u16 v = args[1];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk5A[7] = v;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk5A[7] = v;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Op 0xB5: The zones of kind 0 with id args[0], and of kind 2 (when unk50 is set): unk71 = args[1],
   and commit_admitted_scene_program_terminal_first_segment_matrix_candidate on their id. */
s32 Scr_SetActorState(u32 *args) {
    Zone *z;
    s32 id;
    u8 v;

    id = args[0];
    v = *(u8 *)&args[1];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk71 = v;
                commit_admitted_scene_program_terminal_first_segment_matrix_candidate(*(u8 *)&z->u.id);
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk71 = v;
                if (*(s32 *)&z->unk50 != 0) {
                    commit_admitted_scene_program_terminal_first_segment_matrix_candidate(*(u8 *)&z->u.id);
                }
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_14_f2.c. */
/* Op 0x135: The kind-5 zone with id args[0] armed with one of args[1..4] (picked at random by the
   difficulty's table): none when it's -1, already among the scene's (up to 8) or meant for
   another character (high half: 8 any). */
s32 script_op_random_filtered_type_five(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 c[4];
    s32 *e;
    s32 i;
    u32 k;

    c[0] = args[1];
    c[1] = args[2];
    c[2] = args[3];
    c[3] = args[4];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    if (is_locally_controlled_actor(&D_00476DD0[D_0048BF60.unk1D]) == 0) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id != id) {
                z = z->next;
            } else {
                if (D_0048AEA9[0] >= 8) {
                    return 0;
                }
                e = &c[D_006E3860[D_0048C01A[0]][random_number(2) & 3]];
                if (*e == -1) {
                    return 0;
                }
                for (i = 0; i < D_0048AEA9[0]; i++) {
                    if (((SceneArmed *)D_0048AC10)->ids[i] == *(u16 *)e) {
                        return 0;
                    }
                }
                k = (*e & 0xFFFF0000) >> 16;
                if (k != 8 && k != D_00476DD0[D_0048BF60.unk1D].unkB98) {
                    return 0;
                }
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk32--;
                z->unk52 = *(u16 *)e | 0x4000;
                return 0;
            }
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Op 0x131: The kind-5 zones with id args[0]: armed (unk3C) with args[1..3]. */
s32 script_op_restart_type_five_three(u32 *args) {
    Zone *z;
    s32 id;
    u16 b;
    u16 a;
    u16 c;

    id = args[0];
    a = args[1];
    b = args[2];
    c = args[3];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk32--;
                z->unk50 = a;
                z->unk52 = b;
                z->unk54 = c;
                create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(z);
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Op 0x136: The kind-5 zones with id args[0]: armed (unk3C) with args[1], byte 0x6E set. */
s32 script_op_restart_type_five_with_byte6e(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;

    id = args[0];
    v = args[1];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk50 = v;
                ((u8 *)&z->unk6C)[2] = 1;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Op 0x55: The kind-5 zones with id args[0]: armed (unk3C) afresh, with args[1] and args[2]. */
s32 Scr_SetExamine(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;
    s16 w;

    id = args[0];
    v = args[1];
    w = args[2];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk50 = v;
#ifdef VERSION_F2
                FIELD(z, s16, 0x68) = w;
                z->unk6A = 0;
#else
                z->unk6A = w;
                *(s16 *)&z->unk6C = 0;
#endif
                z->unk74 = -1;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Op 0x130: The kind-5 zones with id args[0]: armed (unk3C), with args[1] for its slot args[2] & 7. */
s32 script_op_set_type_five_indexed_halfword(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;
    s32 slot;

    id = args[0];
    v = args[1];
    slot = args[2];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                slot &= 7;
                z->on = 1;
                z->unk50 = v;
#ifdef VERSION_F2
                FIELD(z, u8, 0x6D) |= 1 << slot;
                *(u16 *)((u8 *)z + slot * 2 + 0x58) = v;
#else
                z->unk59 |= 1 << slot;
                z->unk5A[slot] = v;
#endif
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Op 0x88: The NPC of model args[0] placed at (args[1..3]). */
s32 Scr_PlaceNpc(u32 *args) {
    u32 id = args[0];

    if (id >= 200) {
        id = D_0048BE80[id] + 200;
    }
    Npc_PlaceModel(id, args[1], args[2], args[3]);
    return 0;
}

#ifdef VERSION_F2
extern u32 D_0048BFA0[];
#endif
/* Op 0x164: Enemy group args[0] gone (its bit in D_0048BBC0). */
s32 Scr_SetEnemyGroupGone(u32 *args) {
    u32 n = args[0];

#ifdef VERSION_F2
    D_0048BFA0[n >> 5] |= 1 << (n & 0x1F);
#else
    D_0048BBC0[n >> 5] |= 1 << (n & 0x1F);
#endif
    return 0;
}

/* Op 0x166. */
s32 script_op_three_byte_adapter_5a8f40(u32 *args) {
    set_first_matching_record2e_and_emit(args[0], args[1], args[2]);
    return 0;
}

/* Op 0x151: if every player still in the game is in room args[0] (args[1] 1) / none is (args[1] 0);
   false when nobody is left */
s32 Scr_IfAllPlayersInRoom(u32 *args) {
    s32 n = 0;
    u16 room = args[0];
    s32 v = args[1];
    s32 i;
    DrawObjFull *p;

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        for (i = 0; i < *(s32 *)&D_0023BE14; i++) {
            p = &D_00476DD0[i];
            if (Char_IsOutOfGame(p, 0) == 0) {
                if (room != p->unk1E2) {
                    Script_SkipFalseIf();
                    return 2;
                }
                n++;
            }
        }
    } else {
        for (i = 0; i < *(s32 *)&D_0023BE14; i++) {
            p = &D_00476DD0[i];
            if (Char_IsOutOfGame(p, 0) == 0) {
                if (room == p->unk1E2) {
                    Script_SkipFalseIf();
                    return 2;
                }
                n++;
            }
        }
    }
    if (n == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Op 0x158: if we are the player in this room is args[0] */
s32 script_op_condition_selected_actor_room(u32 *args) {
    s32 v = args[0];

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if (D_0048BF60.unk1D != get_first_room_owner(D_00306590.unk1C)) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (D_0048BF60.unk1D == get_first_room_owner(D_00306590.unk1C)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Op 0x180: if is_idle (the talk state) is 1 (args[0] 0) or 0 (args[0] 1) */
s32 script_op_condition_session_mode_zero(u32 *args) {
    s32 r;

    D_0048BE70.unk78[CUR]++;
    r = 2;
    switch (args[0]) {
    case 0:
        if (is_idle() == 1) {
            r = 0;
        }
        break;
    case 1:
        if (is_idle() == 0) {
            r = 0;
        }
        break;
    }
    if (r != 0) {
        Script_SkipFalseIf();
    }
    return r;
}

/* Op 0x190: 0x190 (does nothing in the release) */
s32 script_op_file1_return_only(u32 *args) {
    func_001B2C70();
    return 0;
}

/* Op 0x191: (does nothing in the release either) */
s32 script_op_call_1b3c40(u32 *args) {
    func_001B2C80();
    return 0;
}

/* Op 0xA2: resets D_0048AE9C to -1 (as lights.c does on some frames) */
/* likely: rsSofdecStop (low; automodellista exact match of a single store) */
s32 script_op_set_global_mask_all(u32 *args) {
    D_0048AE9C[0] = -1;
    return 0;
}

/* Op 0x70: plays music args[0] */
s32 Scr_PlayMusic(u32 *args) {
    request_stream_or_prior_transition(0, args[0], 0);
    return 0;
}

/* Op 0xB1: hides the room part of model args[0] */
s32 Scr_HideRoomPart(u32 *args) {
    D_00470090[0x8A0 + resolve_resource_byte_id_table32(*(u8 *)args)] |= 0x80;
    return 0;
}

/* Draws picture pic of D_006E3610 at column col (D_006E35F0), opaque white. */
void emit_table_selected_timer_digit(s8 col, s8 pic) {
    PicRects t;
    SpriteQuad q;

    t = D_006E3610;
    q.x = D_006E35F0[col];
    q.y = 0x18;
    q.w = t.r[pic].w;
    q.h = t.r[pic].h;
    q.color = -1;
    q.u0 = t.r[pic].u;
    q.v0 = t.r[pic].v;
    q.u1 = q.u0 + q.w;
    q.v1 = q.v0 + q.h;
    emit_textured_sprite_from_desc(&q);
}

/* Op 0xC2. */
s32 script_op_condition_mapped_resource_type(u32 *args) {
    s32 i = (s8)args[0];
    s8 a = args[1];
    s8 k;

    D_0048BE70.unk78[CUR]++;
    k = D_003967B0[i][3];
    if (k < 0) {
        Script_SkipFalseIf();
        return 2;
    }
    if (a != D_00395720[k].state || (D_00395720[k].flags & 2)) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Op 0x56: the doors' zones (kind 5) of switch args[0] are set off (reset_collision_proxy_type_five_contact_status_fields_candidate). */
s32 Scr_ResetExamine(u32 *args) {
    s32 id = args[0];
    Zone *z;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Op 0x6A: clears the four entries at D_0048AC10 + 0x280. */
s32 Scr_ClearSceneSlots(u32 *args) {
    u32 i;

    for (i = 0; i < 4; i++) {
        ((SceneSlots *)D_0048AC10)->e[i][0] = 0xFF;
    }
    return 0;
}
