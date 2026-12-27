// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > not sorted yet > not_sorted_yet_11.c */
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
#define BIT_TEST(a, n) ((1 << ((n) & 0x1F)) & (a)[(u32)(n) >> 5])

/* Sets bit args[1] of entry args[0]'s flags. */

/* What room 1's jobs keep in their args. */
typedef struct {
    u8 unk0[8];
    u8 part;            /* 0x08: (args[2]) */
    u8 unk9[0x18 - 9];
    u8 *task;           /* 0x18 */
    u8 unk1C[0x28 - 0x1C];
    u8 n;               /* 0x28: tasks started */
    u8 n2;              /* 0x29 */
} JobRoom1;

/* The players' status words (gPlayers's unkBA0, File 2's 0xBB8) seen through their own symbol. */
typedef struct {
    s32 status;
    u8 pad[CHARACTER_SIZE - CHR(4)];
} PlayerStatusView;

/* Two hooks: a job and the per-frame function (register_unique_render_callback_up) it runs. */
typedef struct {
    s32 unk0;
    Job *j;
    void (*fn)(Job *j);
} JobHook;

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

/* The scene's bit arrays (inside D_0048AC10). */
extern u32 D_0048AC10[];
extern u32 gEventFlags[];        /* the event flags */
extern DrawObjFull gPlayers[];

extern void (*D_006D5CD0[])(Job *j);   /* room 1's jobs, by kind */
extern void (*D_006D5D30[])(Job *j);   /* the same, another player's online */
extern PlayerStatusView D_00477970[];
extern JobHook gJobHooks[];
extern s16 D_006D6800[];
extern PicRects D_006D6820;
void *memset(void *p, s32 c, u32 n);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void animate_z_rotation_child_using_split_curve_and_time_tables_candidate(void *t);
u8 resolve_resource_byte_id_table32(u8 model);
void Job_Clear(Job *j);
void clear_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n);
void Actor_QueueReaction(DrawObjFull *o, s32 a);
void render_registered_timer_digits_or_pulsing_status_glyph_candidate(Job *j);
void Job_Hook(s32 a, Job *j, void (*fn)(Job *j));
s32 Sprite2D_DrawTexRectScreen();
void register_unique_render_callback_up(void (*fn)(Job *j));
void unregister_render_callback(void (*fn)(Job *j));

#ifdef VERSION_F2
extern u8 Job_AskToSetFlag[];

extern u8 func_006E7BD0[];
#else
extern u8 InteractionJob_Run[];

extern u8 PoseJob_Run[];
#endif

#ifdef VERSION_F2
void (*D_006D5D30[60])(Job *j) = {
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_AskToSetFlag,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))func_006E7BD0,
    (void (*)(Job *j))Job_Clear, NULL, (void (*)(Job *j))0x43fa0000, (void (*)(Job *j))0x42480000,
    (void (*)(Job *j))0x44b86000, (void (*)(Job *j))0x44228000, (void (*)(Job *j))0x42480000,
    (void (*)(Job *j))0x44b86000, (void (*)(Job *j))0x44480000, (void (*)(Job *j))0x42480000,
    (void (*)(Job *j))0x44b86000, NULL, NULL, NULL, (void (*)(Job *j))0x454bf000, (void (*)(Job *j))0x42480000,
    (void (*)(Job *j))0x450b9000, (void (*)(Job *j))0x454bf000, (void (*)(Job *j))0x42480000,
    (void (*)(Job *j))0x451d8000, (void (*)(Job *j))0x454bf000, (void (*)(Job *j))0x42480000,
    (void (*)(Job *j))0x45305000, NULL, (void (*)(Job *j))0x43dd0000, (void (*)(Job *j))0x42a00000,
    (void (*)(Job *j))0x45230000, NULL, (void (*)(Job *j))0x45bd1000, (void (*)(Job *j))0xc4610000,
    (void (*)(Job *j))0x45548000, NULL, (void (*)(Job *j))0x458de000, NULL, (void (*)(Job *j))0x45a28000, NULL,
    (void (*)(Job *j))0x45bc4800, (void (*)(Job *j))0xc47a0000, (void (*)(Job *j))0x4552f000, NULL, NULL, NULL,
};
#else
void (*D_006D5D30[24])(Job *j) = {
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))InteractionJob_Run, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))PoseJob_Run, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear,
};

s16 D_006D6800[16] = {
    512, 524, 536, 544, 556, 568, 576, 588, 532, 0, 0, 0,
    0, 0, 0, 0,
};

PicRects D_006D6820 = {
    {
        { 0, 0, 12, 20 },
        { 12, 0, 12, 20 },
        { 24, 0, 12, 20 },
        { 36, 0, 12, 20 },
        { 48, 0, 12, 20 },
        { 0, 20, 12, 20 },
        { 12, 20, 12, 20 },
        { 24, 20, 12, 20 },
        { 36, 20, 12, 20 },
        { 48, 20, 12, 20 },
        { 0, 40, 8, 20 },
        { 8, 40, 56, 20 },
    },
};
#endif

#ifdef VERSION_F2
extern u8 EffectJob_EndAtOnce[];

extern u8 Job_RollThreeDigitCode[];

extern u8 EffectJob_SpawnDelayedEffectsAtList[];

extern u8 Job_RunThreeDigitLock[];

extern u8 Job_ShowFiveModelPairs[];

extern u8 Job_UseItemAtSpot[];

extern u8 Job_ShowDoorDamage[];

extern u8 EffectJob_StartListedEffects[];

extern u8 func_006E71D0[];

extern u8 EffectJob_SpawnEffectsAtList[];

extern u8 Job_AskAndClaim[];

extern u8 EffectJob_SpawnTwoDelayedEffects[];

extern u8 func_006E75A0[];

extern u8 Job_FlagActionInZone[];

extern u8 Job_FlagPlayersLowInRooms[];

extern u8 tick_record_selected_transition_channel[];
#else
void Job_DropRoomModelByChance();

void Job_FadeRoomModelsByEvent();

void Job_FollowRoomCounterWithTwoTasks();

void Job_RandomizeEightFlags();

void Job_RunDialLock();

void Job_RunLightPuzzleB();

void Job_SpawnListedEffects();

void Job_SpawnPoseShot();

void Job_WatchRoomCounterWithBurstsA();

void Job_WatchRoomCounterWithBurstsB();

void Task_MoveFourRoomParts();

void Task_MoveFourRoomPartsWithGridBit();

void Task_RunCodeEntry();

void Task_ShakeRoomPartByCounter();

void Task_TurnRoomPartByCounter();

void activate_first_linked_entity_kind6a_then_recycle_task_candidate();

void consume_position_trigger_task_after_fifty_entity_scan_candidate();

void consume_session_flag_with_one_in_sixteen_audio_response_candidate();

void periodically_signal_callback605100_child(Job *j);

void refresh_session_flag(Job *j);

void sequence_audio35_36_after_flag2000_with_twenty_tick_gap_candidate();
#endif

#ifdef VERSION_F2
void (*D_006D5CD0[20])(Job *j) = {
    (void (*)(Job *j))Job_RollThreeDigitCode, (void (*)(Job *j))EffectJob_SpawnDelayedEffectsAtList, (void (*)(Job *j))Job_AskToSetFlag,
    (void (*)(Job *j))Job_RunThreeDigitLock, (void (*)(Job *j))tick_record_selected_transition_channel,
    (void (*)(Job *j))Job_ShowFiveModelPairs, (void (*)(Job *j))Job_UseItemAtSpot, (void (*)(Job *j))EffectJob_EndAtOnce,
    (void (*)(Job *j))Job_ShowDoorDamage, (void (*)(Job *j))EffectJob_StartListedEffects, (void (*)(Job *j))func_006E71D0,
    (void (*)(Job *j))EffectJob_SpawnEffectsAtList, (void (*)(Job *j))Job_AskAndClaim, (void (*)(Job *j))EffectJob_SpawnTwoDelayedEffects,
    (void (*)(Job *j))func_006E75A0, (void (*)(Job *j))Job_FlagActionInZone, (void (*)(Job *j))Job_FlagPlayersLowInRooms,
    (void (*)(Job *j))Job_Clear, (void (*)(Job *j))Job_Clear, NULL,
};
#else
void (*D_006D5CD0[24])(Job *j) = {
    (void (*)(Job *j))consume_position_trigger_task_after_fifty_entity_scan_candidate,
    (void (*)(Job *j))Task_MoveFourRoomPartsWithGridBit, (void (*)(Job *j))Task_MoveFourRoomPartsWithGridBit,
    (void (*)(Job *j))Task_ShakeRoomPartByCounter, (void (*)(Job *j))Task_TurnRoomPartByCounter,
    (void (*)(Job *j))Job_WatchRoomCounterWithBurstsA, (void (*)(Job *j))InteractionJob_Run,
    (void (*)(Job *j))refresh_session_flag, (void (*)(Job *j))Job_SpawnPoseShot,
    (void (*)(Job *j))Job_SpawnListedEffects,
    (void (*)(Job *j))activate_first_linked_entity_kind6a_then_recycle_task_candidate,
    (void (*)(Job *j))Job_WatchRoomCounterWithBurstsB, (void (*)(Job *j))PoseJob_Run,
    (void (*)(Job *j))Task_MoveFourRoomParts, (void (*)(Job *j))Task_RunCodeEntry,
    (void (*)(Job *j))Job_RandomizeEightFlags, (void (*)(Job *j))Job_FollowRoomCounterWithTwoTasks,
    (void (*)(Job *j))Job_RunLightPuzzleB, (void (*)(Job *j))periodically_signal_callback605100_child,
    (void (*)(Job *j))consume_session_flag_with_one_in_sixteen_audio_response_candidate,
    (void (*)(Job *j))Job_DropRoomModelByChance, (void (*)(Job *j))Job_RunDialLock,
    (void (*)(Job *j))sequence_audio35_36_after_flag2000_with_twenty_tick_gap_candidate,
    (void (*)(Job *j))Job_FadeRoomModelsByEvent,
};
#endif

/* Room 1's job kind 7: clears our player's flag args[1], set again while Kevin (0xB98 1) is in
   action 0x16 with object 0x1D (of type 1).
   File 1 only. */
void refresh_session_flag(Job *j) {
    s32 *args = j->args;
    DrawObjFull *h;
    s16 i;
    DrawObjFull *o;

    for (i = 0; i < 8; i++) {
        o = &gPlayers[i];
        h = Char_GetLinked(o);
        if (o->active == 0 || o->kind != gGame.playerNo) {
            continue;
        }
        PlayerFlag_Put(args[1], 0, j->player);
        if (o->character == 1 && o->motionKind == 0x16 && h->type == 1 && h->npcModel == 0x1D) {
            PlayerFlag_Put(args[1], 1, j->player);
        }
    }
}

/* Room 1's job kind 0x12: starts animate_z_rotation_child_using_split_curve_and_time_tables_candidate for room part args[2], then every 90 frames
   pokes it (0x10) and plays sound 0x73 or 0x74; step 2 ends the job.
   File 1 only. */
void periodically_signal_callback605100_child(Job *j) {
    JobRoom1 *d = (JobRoom1 *)j->args;
    u8 *t;

    switch (j->step) {
    case 0:
        j->step++;
        d->n = 0;
        d->n2 = 0;
        if ((t = create_callback_task(j, animate_z_rotation_child_using_split_curve_and_time_tables_candidate)) != NULL) {
            t[6] = resolve_resource_byte_id_table32(d->part);
            t[4] = 0;
            d->task = t;
            d->n++;
        }
        break;
    case 1:
        if ((gEventFlags[0] & 2) == 1) {
            j->step++;
            break;
        }
        if (++j->count == 0x5A) {
            j->count = 0;
            *(u16 *)(d->task + 0x10) = 1;
            request_bank2_sound_remapped(NULL, (random_number(1) & 0xFFFF & 1) + 0x73);
        }
        break;
    case 2:
        Job_Clear(j);
        break;
    }
}

/* Room 1's (and 2's) job: by its kind, the online version for another player's.
   Both games. */
void dispatch_scenario_task_by_session_owner(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_006D5D30[j->kind](j);
        return;
    }
    D_006D5CD0[j->kind](j);
}

/* Runs the script routines of the kind-11 zones that ask for it.
   Both games. */
void clear_auxiliary_work_bits(void) {
    Zone *z;

    if (gFreeZoneCount != 0x80) {
        for (z = gZoneList; z != NULL; z = z->next) {
            if (z->kind == 11 && z->unk4C == 1) {
                clear_scene_auxiliary_work_bit_by_signed_index_candidate(z->unk48);
            }
        }
    }
}

/* The zone of kind 0 or 2 with id `id` (the last one first), or NULL.
   Both games. */
void *Zone_FindDoor(u8 id) {
    Zone *z;

    if (gFreeZoneCount == 0x80) {
        return NULL;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                return z;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                return z;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return NULL;
}

/* The zone of kind 0 with id `id`, or of kind 2 with id `id` and sub-id `sub` (the last one
   first), or NULL.
   Both games. */
Zone *Zone_FindDoorSub(u8 id, u8 sub) {
    Zone *z;

    if (gFreeZoneCount == 0x80) {
        return NULL;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                return z;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id && *(s32 *)&z->unk50 == sub) {
                return z;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return NULL;
}

/* Whether our player is busy: D_0048BF7E is set or its status has bit 0x80000 (0x8000000 in File 2).
   Both games. */
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void) {
    if (D_0048BF7E[0] != 0 || (D_00477970[gGame.playerNo].status & VER(0x80000, 0x8000000))) {
        return 1;
    }
    return 0;
}

/* Whether our player is busy, or its status has bit 0x20000 (0x4000000 in File 2).
   Both games. */
s32 test_selected_player_BA0_mask20000(void) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];

    if ((p->status & VER(0x20000, 0x4000000)) || test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        return 1;
    }
    return 0;
}

/* When our player is busy (test_selected_player_BA0_mask20000's test), stores v in j[4] and with mode 1
   Actor_QueueReaction; returns whether it was.
   Both games. */
s32 set_callback_cancel_phase(u8 *j, u8 v, s32 mode) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];

    if ((p->status & VER(0x20000, 0x4000000)) || test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        j[4] = v;
        if (mode == 1) {
            Actor_QueueReaction(p, 0);
        }
        return 1;
    }
    return 0;
}

/* Room job: once scene bit args[2] is set (and no menu is up), hands over to render_registered_timer_digits_or_pulsing_status_glyph_candidate.
   Both games. */
void admit_flag68_timer_callback(Job *j) {
    if (!BIT_TEST(D_0048AC10, j->args[2])) {
        Job_Clear(j);
        return;
    }
    switch (j->step) {
    case 0:
        j->unk3 = 2;
        j->step = 1;
    case 1:
        if (D_0048BF7E[0] != 0) {
            break;
        }
        gJobHooks[1].unk0 = 1;
        Job_Hook(1, j, render_registered_timer_digits_or_pulsing_status_glyph_candidate);
    case 2:
        j->step = 1;
        break;
    }
}

/* Draws picture pic of D_006D6820 at column col (D_006D6800) in color.
   File 1 only. */
void emit_timer_sprite(s8 col, s8 pic, u32 color) {
    PicRects t;
    SpriteQuad q;

    t = D_006D6820;
    q.x = D_006D6800[col];
    q.y = 0x18;
    q.w = t.r[pic].w;
    q.h = t.r[pic].h;
    q.color = color;
    q.u0 = t.r[pic].u;
    q.v0 = t.r[pic].v;
    q.u1 = q.u0 + q.w;
    q.v1 = q.v0 + q.h;
    Sprite2D_DrawTexRectScreen(&q);
}

/* Clears a job, unhooking it first.
   Both games. */
void Job_Clear(Job *j) {
    if (gJobHooks[0].j == j) {
        Job_Unhook(0);
    } else if (gJobHooks[1].j == j) {
        Job_Unhook(1);
    }
    memset(j, 0, sizeof(Job));
}

/* Registers a job's draw callback in its hook slot.
   Both games. */
void Job_Hook(s32 a, Job *j, void (*fn)(Job *j)) {
    JobHook *h = &gJobHooks[a];

    h->j = j;
    h->fn = fn;
    register_unique_render_callback_up(fn);
}

/* Removes a hook slot's draw callback and clears the slot.
   Both games. */
void Job_Unhook(s32 a) {
    JobHook *h = &gJobHooks[a];

    if (h->fn != NULL) {
        unregister_render_callback(h->fn);
    }
    memset(h, 0, sizeof(JobHook));
}

#ifdef VERSION_F1
extern s16 D_0048BF18[];
void emit_timer_sprite(s8 col, s8 pic, u32 color);
void flSetRenderState(s32 state, s32 val);
void SetFilterMode(s32 mode);

void render_registered_timer_digits_or_pulsing_status_glyph_candidate(Job *unused) {
    Job *j = gJobHooks[1].j;
    u32 tex;
    s32 v;
    s32 min;
    s32 sec;
    s32 cs;

    if (j != NULL && gJobHooks[1].unk0 != 0) {
        tex = rescache_lookup_current(0x2500);
        flSetRenderState(0x6C, 1);
        set_blend_mode(4, 5);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        SetFilterMode(0);
        if (!BIT_TEST(D_0048AC10, j->args[4])) {
            v = (BIT_TEST(D_0048AC10, j->args[3]) == 0) ? j->args[0] : j->args[1];
            if (v >= 8) {
                return;
            }
            min = D_0048BF18[v] / 1800;
            sec = (D_0048BF18[v] % 1800) / 30;
            cs = ((D_0048BF18[v] % 30) * 100) / 30;
            if (min > 99) {
                min = 99;
            }
            if (min < 0) {
                min = 0;
            }
            if (sec > 59) {
                sec = 59;
            }
            if (sec < 0) {
                sec = 0;
            }
            if (cs > 99) {
                cs = 99;
            }
            if (cs < 0) {
                cs = 0;
            }
            emit_timer_sprite(0, min / 10, 0xC0FFFFFF);
            emit_timer_sprite(1, min % 10, 0xC0FFFFFF);
            emit_timer_sprite(2, 10, 0xC0FFFFFF);
            emit_timer_sprite(3, sec / 10, 0xC0FFFFFF);
            emit_timer_sprite(4, sec % 10, 0xC0FFFFFF);
            emit_timer_sprite(5, 10, 0xC0FFFFFF);
            emit_timer_sprite(6, cs / 10, 0xC0FFFFFF);
            emit_timer_sprite(7, cs % 10, 0xC0FFFFFF);
        } else {
            u32 color;

            if ((s8)j->unk5 == 0) {
                j->unkC += 0x10;
                if (j->unkC > 0xFF) {
                    j->unk5 = 1;
                    j->unkC = 0xFF;
                }
            } else {
                j->unkC -= 0x10;
                if (j->unkC < 0) {
                    j->unk5 = 0;
                    j->unkC = 0;
                }
            }
            color = (j->unkC << 24) | 0x00E01010;
            j->unkC += *(s16 *)j->unkE;
            if (j->unkC & 0x100) {
                *(s16 *)j->unkE = -*(s16 *)j->unkE;
                j->unkC += *(s16 *)j->unkE;
            }
            emit_timer_sprite(0, 11, color);
        }
        flSetRenderState(0x6C, 0);
    }
    gJobHooks[1].unk0 = 0;
}
#endif
