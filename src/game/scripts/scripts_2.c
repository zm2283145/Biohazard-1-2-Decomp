/* BOTH GAMES | game > scripts > scripts_2.c */
/* Scripts. */

#include "common.h"
#include "script_args.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"
#include "script.h"
#include "zonerec.h"
#include "object.h"
#include "enemy.h"
#include "options.h"
#include "game.h"
#include "item.h"

extern s16 D_0048B5B0[][0x80];

void request_or_release_timed_claim_slot_using_local_session_owner(u32 i, u8 take, u32 value);
void TimedText_ShowMode0WithPriority(u16 msg, s32 a, s32 b);
void *ItemPlace_PutBack(s32 place, s32 a);

extern u16 D_0048BDE0[];

s32 classify_timed_claim_slot_against_local(s32 n);

/* A sound source of D_003941A0 (0x68 bytes): in use, and its flags. */
typedef struct {
    u8 used;
    u8 flags;
    u8 unk2[0x66];
} SoundSrcRec;

extern SoundSrcRec D_003941A0[];

extern u32 D_0048BFA0[];
void set_control_gate_4bae8d(void);
void reset_screen_load_flags_and_reload(void);

extern s32 D_00470924[];
extern u8 D_0048AEA7[];

void stop_stream_channel(s32 stream);
void store_shared_control_byte_by_low8_index_candidate(s32 index, u8 value);

extern u8 D_0048C019[];

void request_positional_sound_and_smooth_gain_pan_changes_over_four_updates_candidate(void);

typedef struct {
    u8 pad0[0xC];
    s16 id;
    u8 pad0E[0x70 - 0xE];
    f32 x;
    f32 y;
    f32 z;
} CallbackTask;
extern u8 gRoomNpcIds[];
void Task_StepColorFade(void);

/* An entry of D_003614F0 (0x78 bytes), the NPCs' records. */
typedef struct {
    u8 unk0[4];
    u16 model; /* 0x04 */
    u8 unk6[0x78 - 6];
} NpcRecord;

/* The linked task record the script ops fill (0x2C bytes at least). */
typedef struct {
    u8 used;
    u8 unk1;
    u8 type;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[0xE];
    void *callback;
    s32 unk18;
    u8 unk1C[0xC];
    s32 unk28;
} LinkedTask;
extern NpcRecord D_003614F0[];

s32 Npc_UnplaceModel(u32 model);
void unregister_first_room_entity_matching(u8 type, s32 id);
void *resolve_scenario_callback_pointer(u8 id);
LinkedTask *func_00543600(s32 last);

extern u16 D_0048AEAA[];
extern f32 D_0048BE14[4];

void construct_type17_effect_for_each_fixed_actor_candidate(void);

extern s32 D_0048BF00[][2];
ZoneRec *Zone_FindDoorSub(u8 id, s32 which);

typedef struct {
    s8 index;           /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02 */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    f32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C */
    s16 hpMax;          /* 0x1E */
    u8 unk20;
    u8 unk21;
    u8 room;            /* 0x22 */
    u8 unk23[3];
    u8 unk26;           /* 0x26 */
    s8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F[10];       /* 0x2F */
    s8 unk39;
    s8 unk3A;
    u8 unk3B;
    s16 unk3C;          /* 0x3C */
    u8 unk3E[2];
    s8 unk40;           /* 0x40 */
    u8 unk41;
    s8 unk42;           /* 0x42 */
    u8 unk43;
    u8 unk44;
    s8 unk45;
    u8 unk46;
    u8 unk47;
    u8 unk48[6];        /* 0x48 */
    u8 unk4E[6];        /* 0x4E */
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57[3];        /* 0x57 */
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E[2];
} EnemySlot;            /* 0x60 */
extern EnemySlot gEnemySets[0x100];
void func_00825E30(s32 a);
extern u8 D_0023C02C;

extern void (*D_00709230[])(Thing *);

void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 a);
s32 func_00346C50(const f32 *a, const f32 *b);
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern u8 gFrameStep;

/* Turns the actor towards its route point: picks the left or right turn motion, then spins until the point is in view. */
void func_006D0A80(Thing *t);
extern void (*D_00709250[])(Thing *t);

/* A wait of the actor's. */
typedef struct {
    u8 pad[VER(0xD56, 0xD6E)];
    s16 timer; /* 0xD56 */
} TimerView;

extern DrawObjFull *D_0023C028;   /* the target */

extern s16 D_0070951C[];
extern s16 D_0070958E[];
s32 Enemy_PlayVariedSoundAtFrame(s32 frame, Thing *t, s32 sound, s32 vary,
    f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);

#ifndef VERSION_F2
void func_006D0C00();
#endif
void Scr_MotionStepSpawningFloorEffects();
void Thanatos_ScriptedJumpAtTarget();
void Thanatos_ScriptedLeapAlongRoute();
void Thanatos_ScriptedPatrolWalkStep();
void Thanatos_ScriptedRouteAheadStep();
void func_006D1360();
#ifdef VERSION_F2
void func_006DAF40();
#endif

void (*D_00709230[4])(Enemy *) = {
    (void (*)(Enemy *))Thanatos_ScriptedPatrolWalkStep,
#ifdef VERSION_F2
    (void (*)(Enemy *))func_006DAF40,
#else
    (void (*)(Enemy *))func_006D0C00,
#endif
    (void (*)(Enemy *))func_006D0A80, (void (*)(Enemy *))Thanatos_ScriptedRouteAheadStep,
};

void (*D_00709250[8])(Enemy *t) = {
    (void (*)(Enemy *t))func_006D1360, (void (*)(Enemy *t))func_006D1360,
    (void (*)(Enemy *t))Scr_MotionStepSpawningFloorEffects, (void (*)(Enemy *t))Thanatos_ScriptedJumpAtTarget,
    (void (*)(Enemy *t))Thanatos_ScriptedLeapAlongRoute, NULL, NULL, NULL,
};

#ifndef VERSION_F2
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;
} ThingMotion6;
#endif

#ifndef VERSION_F2
ThingMotion6 D_00709500[36] = {
    { 0, 0, 110 }, { 0, 0, 101 }, { 0, 0, 100 }, { 0, 0, 210 },
    { 0, 0, 211 }, { 0, 0, 202 }, { 0, 0, 112 }, { 0, 0, 120 },
    { 0, 0, 121 }, { 0, 0, 122 }, { 0, 0, 204 }, { 0, 0, 402 },
    { 0, 0, 400 }, { 0, 0, 401 }, { 0, 0, 404 }, { 0, 0, 403 },
    { 0, 0, 405 }, { 0, 0, 310 }, { 0, 0, 311 }, { 0, 0, 102 },
    { 0, 0, 312 }, { 0, 0, 205 }, { 0, 0, 409 }, { 0, 0, 321 },
    { 0, 0, 330 }, { 1, 0, 320 }, { 2, 0, 203 }, { 0, 0, 407 },
    { 0, 0, 408 },
};
#endif

/* script_op_three_argument_message_adapter: room script command, three argument message adapter.
   Script command: requests or releases a timed claim slot for the local session owner.
   Both games. */
/* match: without the cast of the last argument the three load in another order. */
s32 script_op_three_argument_message_adapter(u32 *args) {
    request_or_release_timed_claim_slot_using_local_session_owner(args[0], *(u8 *)&args[1], (s32)args[2]);
    return 0;
}

/* script_op_condition_predicate_nonzero: room script command, condition predicate nonzero.
   Script condition: skips the following block unless we hold a timed claim slot (or when we do, with args[1] 0);
   returns 2 when it skips.
   Both games. */
s32 script_op_condition_predicate_nonzero(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (classify_timed_claim_slot_against_local(n) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (classify_timed_claim_slot_against_local(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* script_op_condition_predicate_equals_one: room script command, condition predicate equals one.
   Script condition: skips the following block unless a timed claim slot's state is 1, neither ours (0) nor marked in
   gClaimTimes (2), or when it is, with args[1] 0; returns 2 when it skips.
   Both games. */
s32 script_op_condition_predicate_equals_one(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (classify_timed_claim_slot_against_local(n) != 1) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (classify_timed_claim_slot_against_local(n) == 1) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* script_op_set_type_one_packed_parameter: room script command, set type one packed parameter.
   Script command: sets a packed parameter on every kind 1 zone record with the given id; returns 0.
   Both games. */
s32 script_op_set_type_one_packed_parameter(u32 *args) {
    ZoneRec *a;
    u32 id = SCR_NEXT(args, 0);
    u32 hi = SCR_NEXT(args, 1);
    u32 lo = SCR_NEXT(args, 2);

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL; a = a->prev) {
        if (a->kind == 1 && a->id == id) {
            a->unk88 = 1;
            a->unk84 = (hi << 12) | lo;
        }
    }
    return 0;
}

/* script_op_condition_halfword_mask: room script command, condition halfword mask.
   Script condition: skips the following block unless a bit of a halfword mask is set (or clear, if negated);
   returns 2 when it skips.
   Both games. */
s32 script_op_condition_halfword_mask(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if ((D_0048BDE0[0] & (1 << n)) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((D_0048BDE0[0] & (1 << n)) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script command: sets a word on every kind 0 zone record (and the kind 2 ones with the given sub-id) with the
   given id; returns 0.
   Both games. */
s32 script_op_set_type_zero_two_word6c(u32 *args) {
    ZoneRec *a;
    s32 v;
    s32 id;
    s32 sub;

    id = SCR_NEXT(args, 0);
    v = SCR_NEXT(args, 1);
    sub = SCR_NEXT(args, 2);
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 0) {
            if (a->id == id) {
                a->unk6C = v;
                a->unk72 = 0;
            }
            a = a->prev;
        } else if (a->kind == 2) {
            if (a->id == id && a->unk50 == sub) {
                a->unk6C = v;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* script_op_set_type_one_halfword86: room script command, set type one halfword 86.
   Script command: sets a halfword on every kind 1 zone record with the given id; returns 0.
   Both games. */
s32 script_op_set_type_one_halfword86(s32 *args) {
    ZoneRec *a;
    s32 id = args[0];
    s32 v = args[1];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL; a = a->prev) {
        if (a->kind == 1 && a->id == id) {
            a->unk86 = v;
        }
    }
    return 0;
}

/* Script command: the same for second ids 0 and 2, and a word at 0x64 of 0; returns 0.
   Both games. */
s32 func_0065C830(s32 *args) {
    ZoneRec *a;
    s32 id;
    u16 v;
    s32 mode;

    id = args[0];
    v = args[1];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    a = gZoneList;
    while (a != NULL) {
        if (a->kind == 3 && ((mode = a->at44.id2) == 0 || mode == 2)) {
            if (a->id == id) {
                a->enabled = 1;
                if (a->at44.id2 == 2) {
                    FIELD(a, u16, 0x58) = v;
                }
            }
            a = a->prev;
        } else if (a->kind == 4 && FIELD(a, s32, 0x64) == 0) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Script command: disables the kind 3 zones with the given id and second id 0 or 2, and the kind 4 ones whose word at
   0x64 is 0; returns 0.
   Both games. */
s32 func_0065C8F0(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 3 && (a->at44.id2 == 0 || a->at44.id2 == 2)) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else if (a->kind == 4 && FIELD(a, s32, 0x64) == 0) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Script command: sets a value and a byte on every kind 0 zone record with the given id; returns 0.
   Both games. */
s32 func_0065C9A0(u32 *args) {
    ZoneRec *a;
    s32 id = SCR_NEXT(args, 0);
    s32 v = SCR_NEXT(args, 1);
    u8 b = SCR_NEXT(args, 2);

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 0) {
            if (a->id == id) {
                a->unk6C = v;
                a->unk72 = b;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* script_op_enable_type_three_four_odd: room script command, enable type three four odd.
   Script command: enables the kind 3 zones with the given id and second id 1 or 3 (3 also gets the halfword at 0x58),
   and the kind 4 ones whose word at 0x64 is 1; returns 0.
   Both games. */
s32 script_op_enable_type_three_four_odd(s32 *args) {
    ZoneRec *a;
    s32 id;
    u16 v;
    s32 mode;

    id = args[0];
    v = args[1];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    a = gZoneList;
    while (a != NULL) {
        if (a->kind == 3 && ((mode = a->at44.id2) == 1 || mode == 3)) {
            if (a->id == id) {
                a->enabled = 1;
                if (a->at44.id2 == 3) {
                    FIELD(a, u16, 0x58) = v;
                }
            }
            a = a->prev;
        } else if (a->kind == 4 && FIELD(a, s32, 0x64) == 1) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* script_op_disable_type_three_four_odd: room script command, disable type three four odd.
   Script command: the same for second ids 1 and 3, and a word at 0x64 of 1; returns 0.
   Both games. */
s32 script_op_disable_type_three_four_odd(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 3 && (a->at44.id2 == 1 || a->at44.id2 == 3)) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else if (a->kind == 4 && FIELD(a, s32, 0x64) == 1) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Script command: enables every kind 1 zone record with the given id; returns 0.
   Both games. */
s32 func_0065CD90(s32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 1) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Script command: disables every kind 1 zone record with the given id; returns 0.
   Both games. */
s32 func_0065CDF0(s32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 1) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Script command: enables every kind 0 and kind 2 zone record with the given id; returns 0.
   Both games. */
s32 func_0065CE50(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 0) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else if (a->kind == 2) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Script command: disables every kind 0 and kind 2 zone record with the given id; returns 0.
   Both games. */
s32 func_0065CED0(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 0) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else if (a->kind == 2) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* script_op_select_paired_control_action: room script command, select paired control action.
   Script command: sets the control gate, or clears the gates when the argument is 0; returns 0.
   Both games. */
s32 script_op_select_paired_control_action(s32 *args) {
    if (args[0] != 0) {
        set_control_gate_4bae8d();
    } else {
        reset_screen_load_flags_and_reload();
    }
    return 0;
}

/* Script command: stores the byte at 0x48AEA7; returns 0.
   Both games. */
s32 script_op_store_global_byte_4b9d17(u32 *args) {
    D_0048AEA7[0] = args[0];
    return 0;
}

/* Script command: stops stream channel 0; returns 0.
   Both games. */
s32 script_op_call_1ae190_zero(u32 *args) {
    stop_stream_channel(0);
    return 0;
}

/* Script command: enables every kind 9 zone record with the given id and sets its second id; returns 0.
   Both games. */
s32 func_0065D640(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];
    s32 v = args[1];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 9) {
            if (a->id == id) {
                a->enabled = 1;
                a->at44.id2 = v;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Script command: starts a positional sound task at the given position; returns 0.
   Both games. */
s32 script_op_create_callback_task_5d93f0(u32 *args) {
    CallbackTask *task;

    task = create_callback_task(NULL, request_positional_sound_and_smooth_gain_pan_changes_over_four_updates_candidate);
    if (task != NULL) {
        task->id = SCR_NEXT(args, 0);
        task->x = (f32)SCR_NEXT(args, 1);
        task->y = (f32)SCR_NEXT(args, 2);
        task->z = (f32)SCR_NEXT(args, 3);
    }
    return 0;
}

/* script_op_set_record32_flag1: room script command, set record 32 flag 1.
   Script command: sets flag 1 on the numbered record of a table of 32, if it is in use; returns 0.
   Both games. */
s32 script_op_set_record32_flag1(u32 *args) {
    u32 n = args[0];

    if (n >= 0x20) {
        return 0;
    }
    if (D_003941A0[n].used == 0) {
        return 0;
    }
    D_003941A0[n].flags |= 1;
    return 0;
}

/* script_op_clear_record32_flag1: room script command, clear record 32 flag 1.
   Script command: clears flag 1 on the numbered record of a table of 32, if it is in use; returns 0.
   Both games. */
s32 script_op_clear_record32_flag1(u32 *args) {
    u32 n = args[0];

    if (n >= 0x20) {
        return 0;
    }
    if (D_003941A0[n].used == 0) {
        return 0;
    }
    D_003941A0[n].flags &= ~1;
    return 0;
}

/* script_op_object_create_default_adapter: room script command, object create default adapter.
   Script command: places an NPC model at (0, 0, 0) (200 and up name one through gRoomNpcIds); returns 0.
   Both games. */
s32 script_op_object_create_default_adapter(u32 *args) {
    u32 model = args[0];

    if (model >= 0xC8) {
        model = gRoomNpcIds[model] + 0xC8;
    }
    Npc_PlaceModel(model, 0, 0, 0);
    return 0;
}

/* script_op_object_release_and_notify: room script command, object release and notify.
   Script command: takes an NPC model out of the room (200 and up name one through gRoomNpcIds) and removes its entity;
   returns 0.
   Both games. */
s32 script_op_object_release_and_notify(u32 *args) {
    u32 model = args[0];
    NpcRecord *e;
    s32 i;

    if (model >= 0xC8) {
        model = gRoomNpcIds[model] + 0xC8;
    }
    Npc_UnplaceModel(model);
    for (i = 0, e = D_003614F0; i < 64; i++, e++) {
        if (e->model == model) {
            unregister_first_room_entity_matching(1, i);
            break;
        }
    }
    return 0;
}

/* script_op_remove_object_pairs_all_rows: room script command, remove object pairs all rows.
   Script command: takes a model out of every scenario's list of NPC models; returns 0.
   Both games. */
s32 script_op_remove_object_pairs_all_rows(u32 *args) {
    u16 id = args[0];
    s32 i;
    s32 j;

    for (i = 0; i < 128; i++) {
        for (j = 0; j < 4; j++) {
            if (D_0048A010[i][j].model == id) {
                D_0048A010[i][j].model = 0xFFFF;
                D_0048A010[i][j].unk2 = 0xFFFF;
            }
        }
    }
    return 0;
}

/* script_op_remove_object_pairs_row: room script command, remove object pairs row.
   Script command: takes a model out of one scenario's list of NPC models; returns 0.
   Both games. */
s32 script_op_remove_object_pairs_row(u32 *args) {
    s32 row = args[0];
    u16 id = args[1];
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == D_0048A010[row][i].model) {
            D_0048A010[row][i].model = 0xFFFF;
            D_0048A010[row][i].unk2 = 0xFFFF;
        }
    }
    return 0;
}

/* Script command: creates a callback task and gives it the first argument.
   Both games. */
s32 script_op_create_callback_task_5d8850(u32 *args) {
    u8 *task = create_callback_task(NULL, Task_StepColorFade);

    if (task != NULL) {
        task[3] = args[0];
    }
    return 0;
}

/* Script command: stores the word at 0x470924; returns 0.
   Both games. */
s32 script_op_store_global_word_49f784(u32 *args) {
    D_00470924[0] = args[0];
    return 0;
}

/* script_op_create_linked_task_type_five: room script command, create linked task type five.
   Script command: creates a type 5 linked task with the scenario's callback for the given id; returns 0.
   Both games. */
s32 script_op_create_linked_task_type_five(u32 *args) {
    void *cb;
    u8 id = SCR_NEXT(args, 0);
    LinkedTask *t;

    if ((cb = resolve_scenario_callback_pointer(id)) == NULL) {
        return 0;
    }
    t = func_00543600(1);
    if (t == NULL) {
        return 0;
    }
    t->used = 1;
    t->type = 5;
    t->unk18 = 0;
    t->unk3 = id;
    t->unk28 = 0;
    t->unk4 = SCR_NEXT(args, 1);
    t->unk5 = SCR_NEXT(args, 2);
    t->callback = cb;
    return 0;
}

/* Script command: sets one bit of the global mask.
   Both games. */
s32 script_op_set_global_mask_bit_4b9d0c(u32 *args) {
    gScriptGlobalMask[0] |= 1 << args[0];
    return 0;
}

/* Script command: clears one bit of the global mask.
   Both games. */
s32 script_op_clear_global_mask_bit_4b9d0c(u32 *args) {
    gScriptGlobalMask[0] &= ~(1 << args[0]);
    return 0;
}

/* script_op_clear_global_mask_all: room script command, clear global mask all.
   Script command: clears the mask at 0x48AE9C; returns 0.
   Both games. */
s32 script_op_clear_global_mask_all(u32 *args) {
    gScriptGlobalMask[0] = 0;
    return 0;
}

/* script_op_clear_extended_flag_bit: room script command, clear extended flag bit.
   Script command: clears one bit of the flag words at 0x48BFA0; returns 0.
   Both games. */
s32 script_op_clear_extended_flag_bit(u32 *args) {
    u32 n = args[0];

    D_0048BFA0[n >> 5] &= ~(1 << (n & 0x1F));
    return 0;
}

/* script_op_set_scaled_parameters: room script command, set scaled parameters.
   Script command: sets four scene parameters from thousandths and starts the effect for each fixed actor; returns
   0.
   Both games. */
s32 script_op_set_scaled_parameters(u32 *args) {
    switch (args[0]) {
    case 1:
        D_0048AEAA[0] |= 1;
        D_0048BE14[0] = (f32)args[1] / 1000.0f;
        D_0048BE14[1] = (f32)args[2] / 1000.0f;
        D_0048BE14[2] = (f32)args[3] / 1000.0f;
        D_0048BE14[3] = (f32)args[4] / 1000.0f;
        construct_type17_effect_for_each_fixed_actor_candidate();
        break;
    default:
        break;
    }
    return 0;
}

/* script_op_store_session_counter: room script command, store session counter.
   Script command: stores a value in counter n of our player (offline) or of player 0 (online); returns 0.
   Both games. */
s32 script_op_store_session_counter(u32 *args) {
    s32 n = args[0];
    s32 v = args[1];
    s32 p;

    if (is_session_offline() == 1) {
        p = gGamePlayerNo[0];
    } else {
        p = 0;
    }
    D_0048BF00[p][n] = v;
    return 0;
}

/* script_op_set_linked_actor_halfword66: room script command, set linked actor halfword 66.
   Script command: sets the halfword at 0x66 of a door zone (kind 0), or of both zones of a kind 2 door; returns 0.
   Both games. */
s32 script_op_set_linked_actor_halfword66(u32 *args) {
    ZoneRec *z;
    u32 id = args[0];
    u16 v = args[1];

    z = Zone_FindDoorSub(id, 0);
    if (z == NULL) {
        return 0;
    }
    if (z->kind == 0) {
        z->unk66 = v;
    } else if (z->kind == 2) {
        z->unk66 = v;
        z = Zone_FindDoorSub(id, 1);
        z->unk66 = v;
    }
    return 0;
}

/* Script command: enables every kind 13 zone with the given second id and sets its halfword at 0x62; returns 0.
   Both games. */
s32 func_0065FF50(u32 *args) {
    s32 id = args[0];
    s16 v = args[1];
    ZoneRec *a;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->kind == 0xD) {
            if (a->at44.id2 == id) {
                a->enabled = 1;
                a->unk62 = v;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* script_op_enable_records_matching_words: room script command, enable records matching words.
   Script command: enables every zone record with the given id and second id; returns 0.
   Both games. */
s32 script_op_enable_records_matching_words(s32 *args) {
    ZoneRec *a;
    s32 id = args[0];
    s32 id2 = args[1];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (a = gZoneList; a != NULL;) {
        if (a->id == id) {
            if (a->at44.id2 == id2) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

/* Script command: stores a byte in the shared control byte table at its own number; returns 0.
   Both games. */
s32 script_op_duplicate_byte_adapter_63f370(u8 *args) {
    store_shared_control_byte_by_low8_index_candidate(args[0], args[0]);
    return 0;
}

/* script_op_set_type_four_word68: room script command, set type four word 68.
   Script command: sets a word on every kind 4 zone record with the given second id; returns 0.
   Both games. */
s32 script_op_set_type_four_word68(s32 *args) {
    s32 id = args[0];
    s32 v = args[1];
    ZoneRec *a;

    for (a = gZoneList; a != NULL; a = a->prev) {
        if (a->kind == 4 && a->at44.id2 == id) {
            a->unk68 = v;
        }
    }
    return 0;
}

/* Script command: sets bit 0 of the byte at 0x48C019; returns 0.
   Both games. */
s32 script_op_set_global_byte_4bae89_bit1(u32 *args) {
    D_0048C019[0] |= 1;
    return 0;
}

/* script_op_halfword_adapter_570120: room script command, halfword adapter 570120.
   Script command: shows a text message for 60 frames.
   Both games. */
s32 script_op_halfword_adapter_570120(u16 *args) {
    TimedText_ShowMode0WithPriority(args[0], 0x3C, 1);
    return 0;
}

/* Script command: stores a halfword in the banked table.
   Both games. */
#ifdef VERSION_F2_PAL
/* The PAL build reads the list into locals through a stepping copy of its pointer. */
s32 script_op_store_banked_halfword_4ba420(u32 *args) {
    u32 *q = args;
    u32 a0;
    u32 a1;
    u32 a2;

    a0 = args[0];
    a1 = args[1];
    q++;
    q++;
    a2 = q[0];

    D_0048B5B0[a0][a1] = a2;
    return 0;
}
#else
s32 script_op_store_banked_halfword_4ba420(u32 *args) {
    D_0048B5B0[args[0]][args[1]] = args[2];
    return 0;
}
#endif

/* script_op_clear_flag: room script command, clear flag.
   Script op: enemy group args[0] back (its bit in D_0048BBC0 cleared; the marks of its enemies
   gone).
   Both games. */
s32 script_op_clear_flag(u32 *args) {
    EnemySlot *s = gEnemySets;
    u32 n = args[0];
    s32 i;

    D_0048BBC0[n >> 5] &= ~(1 << (n & 0x1F));
    for (i = 0; i < 256; i++, s++) {
        if (s->unk26 != 0 && s->unk4 == n) {
            unregister_first_room_entity_matching(2, i);
        }
    }
    return 0;
}

/* script_op_resource_two_halfword_adapter: room script command, resource two halfword adapter.
   Script command: puts an item back in its place.
   Both games. */
s32 script_op_resource_two_halfword_adapter(s16 *args) {
    ItemPlace_PutBack(args[0], args[2]);
    return 0;
}

/* Script command: sets a room's variant and runs func_00825E30(2); returns 0.
   Both games. */
s32 func_006CE2C0(s32 *args) {
    gRoomVariant[args[0]] = args[1];
    func_00825E30(2);
    return 0;
}

/* Sends the actor's one-time event for the scenario and runs the handler for its current substate.
   Both games. */
void func_006D0360(Thing *t) {
    send_once_actor_event_from_four_scenario_tables_candidate(t, 0);
    D_00709230[t->act[1]](t);
}

/* Both games. */
void func_006D0A80(Thing *t) {
    u32 diff;
    u32 rot;

    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0:
    case 0xFF:
        t->act[2] = 1;
        diff = (u16)func_00346C50(t->pos, (f32 *)t->unkC44);
        rot = (u16)t->rot[1];
        if (diff < rot) {
            diff += 0x10000;
        }
        diff -= rot;
        if (diff > 0x8000) {
            t->unk9A = -(gFrameStep * 0xB6);
            func_006D36F0(t, 7, 0, 0.0f, 10.0f);
        } else {
            t->unk9A = gFrameStep * 0xB6;
            func_006D36F0(t, 8, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->rot[1] += t->unk9A;
        /* match: a switch on the view check keeps the original's empty delay slot */
        switch (Thing_IsInView(t, (f32 *)t->unkC44, 0x71C)) {
        case 0:
            break;
        default:
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 1;
            t->act[3] = 0;
            if ((u16)t->layers[0].motion != 0xC8) {
                func_006D36F0(t, 3, 0, 0.0f, 10.0f);
            }
            break;
        }
        break;
    }
}

/* Runs the handler for the actor's current substate and counts down the timer at 0xD56; byte 0x32 stays 0xFF until it
   runs out.
   Both games. */
void func_006D12F0(Thing *t) {
    TimerView *v = (TimerView *)t;
    s16 n;

    D_00709250[t->act[1]](t);
    if (v->timer != 0) {
        n = v->timer - 1;
        v->timer = n;
        if (n > 0) {
            t->noHitTimer = 0xFF;
            return;
        }
        v->timer = 0;
    }
}

/* Tells whether the target is close enough: within 200 units when its condition is 2 or 3 or the actor's byte 0xD6B is
   set, otherwise within 150.
   Both games. */
s32 func_006D2C20(Thing *t) {
    if ((((u32)(D_0023C028->condition - 2) <= 1U) || FIELD(t, u8, VER(0xD6B, 0xD87)) != 0) && t->targetDist <= 200.0f) {
        return 1;
    }
    if (t->targetDist <= 150.0f) {
        return 1;
    }
    return 0;
}

/* Picks a random value for a session variable and puts the actor in action 2, substate 3.
   Both games. */
void func_006D4330(Thing *t) {
    D_0023C02C = random_number(1) & 0xF;
    t->act[0] = 2;
    t->act[1] = 3;
    t->act[2] = 0xFF;
}

/* Returns 2 while the actor plays the second of two motions between frames 110 and 240, 1 in the rest of it or in the
   first motion, else 0.
   Both games. */
s32 func_006D4410(Thing *t) {
    u16 motion = (u16)t->layers[0].motion;
    f32 frame;

    if (D_0070951C[0] == motion) {
        return 1;
    }
    if (D_0070958E[0] == motion) {
        frame = t->layers[0].frame;
        if (frame >= 110.0f && frame <= 240.0f) {
            return 2;
        }
        return 1;
    }
    return 0;
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds and applies the collision and descriptor changes of the 703300 actor's motions as their listed
   frames pass.
   File 1 only. */
void dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0xD2:
        Enemy_PlayVariedSoundAtFrame(0x38, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x60, t, 0, 1, speed);
        break;
    case 0xD3:
        Enemy_PlayVariedSoundAtFrame(0x18, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x6E, speed);
        Enemy_PlayVariedSoundAtFrame(0x16, t, 7, 0, speed);
        break;
    case 0x136:
        Enemy_PlayVariedSoundAtFrame(0x24, t, 3, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x3C, t, 0, 0x83, speed);
        break;
    case 0x137:
        Enemy_PlayVariedSoundAtFrame(0, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 2, 0, speed);
        break;
    case 0x140:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x33, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x7A, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x7E, speed);
        Enemy_PlayVariedSoundAtFrame(0x38, t, 8, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x46, t, 0, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x48, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x7A, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x7E, speed);
        Enemy_PlayVariedSoundAtFrame(0x6C, t, 8, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x70, t, 0, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x7C, t, 2, 0, speed);
        break;
    case 0x141:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x33, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x2E, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x7C, speed);
        Enemy_PlayVariedSoundAtFrame(0x6C, t, 0xC, 0, speed);
        break;
    case 0x190:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x30, 1, speed);
        break;
    case 0x191:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x192:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x193:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x30, 1, speed);
        break;
    case 0x194:
        Enemy_PlayVariedSoundAtFrame(8, t, 0x30, 1, speed);
        break;
    case 0x195:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        break;
    case 0x196:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x199:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x32, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x4A, t, 5, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0xFE, t, 4, 0, speed);
        break;
    }
}
#endif
