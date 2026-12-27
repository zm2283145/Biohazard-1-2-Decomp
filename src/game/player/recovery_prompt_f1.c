/* FILE 1 ONLY | game > player > recovery_prompt_f1.c */
/* The room script can offer to cure the lead player's poison. */

#include "actor_motion_step.h"
#include "batch_gameplay_step.h"
#include "game_setup.h"
#include "prompt_wait_step.h"

/* The room pair table (see Room_StartPairCurveOnce); the fourth byte says how a new game seeds the pair's flag:
   0 not at all, 1 as a player flag, 2 in player flag blocks 6 and 7, 3 rolled to 0 or 1 first. */
typedef struct {
    s8 room;
    s8 other;
    s8 model;
    s8 mode;
} RoomPairSeed;

extern u32 D_48AC10[][0x10]; /* the player flag blocks */
extern u32 D_0048ACD8[], D_0048AD18[], D_0048AD58[];
u16 random_number(s32 n);
s32 is_session_offline(void);
void PlayerFlag_Put(u32 n, s32 on, u8 player);

extern u32 D_006D5020[];
extern u32 D_006D50F0[];

u8 D_006D4F40[8][4] = {
    { 3, 5, 5, 5 },
    { 5, 3, 1, 5 },
    { 8, 2, 1, 1 },
    { 0, 9, 3, 0 },
    { 0, 9, 3, 0 },
    { 0, 9, 3, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

u32 D_006D4F60[16] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000013U, 0x3E6856A3U, 0x00000016U, 0x00000000U, 0x0000001AU,
    0xBE4497FAU, 0x0000001CU, 0xBE4497FAU, 0x00000028U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
};

u32 D_006D4FA0[32] = {
    0x00000000U, 0x00000000U, 0xBDD67770U, 0x00000002U, 0x00000000U, 0x00000004U, 0x00000000U, 0x00000009U,
    0x00000000U, 0x0000000AU, 0x3ED6774FU, 0x00000013U, 0xBE7A35D6U, 0x00000017U, 0xBEFA35D6U, 0x0000001AU,
    0x3E7A35D6U, 0x0000001CU, 0x3EB2B8C7U, 0x0000001DU, 0x3E7A35D6U, 0x0000001EU, 0xBE0EFA1EU, 0x0000001FU,
    0x3D567770U, 0x00000022U, 0x00000000U, 0x00000023U, 0x00000000U, 0x00000028U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006D5020[52] = {
    0x00000000U, 0x00000000U, 0xC0000000U, 0x00000002U, 0x00000000U, 0x00000004U, 0x00000000U, 0x0000000CU,
    0xC2780000U, 0x0000000FU, 0xC3070000U, 0x00000011U, 0xC3820000U, 0x00000013U, 0xC33B0000U, 0x00000017U,
    0xC35D0000U, 0x0000001BU, 0xC3740000U, 0x0000001DU, 0xC3816666U, 0x0000001EU, 0xC3730000U, 0x0000001FU,
    0xC3816666U, 0x00000022U, 0xC3816666U, 0x00000028U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000001U, (u32)D_006D4F60, 0x00000001U, (u32)D_006D4FA0, 0x00000001U, 0x00000000U,
    0x00000001U, (u32)D_006D5020, 0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U,
    0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U,
};

u32 D_006D50F0[84] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000006U, 0xBC8EF998U, 0x00000007U, 0x00000000U, 0x00000008U,
    0x00000000U, 0x0000000AU, 0xBD8EFA1EU, 0x0000000BU, 0xBD567770U, 0x0000000CU, 0x00000000U, 0x0000000EU,
    0x00000000U, 0x00000026U, 0xBDB2B884U, 0x00000027U, 0xBF6CCE70U, 0x0000002CU, 0xBFE1A2E0U, 0x0000002EU,
    0xBFF1463DU, 0x00000030U, 0xBFCFC393U, 0x00000034U, 0xBFB07CD9U, 0x00000036U, 0xBFA9C91DU, 0x00000038U,
    0xBFAC050CU, 0x0000003AU, 0xBFB4F4AEU, 0x0000003CU, 0xBFCD87ADU, 0x0000003EU, 0xBFD8B335U, 0x00000040U,
    0xBFD8B335U, 0x00000042U, 0xBFC90FD8U, 0x00000046U, 0xBFBDE450U, 0x00000048U, 0xBFBBA869U, 0x0000004AU,
    0xBFC02036U, 0x0000004CU, 0xBFC90FD8U, 0x0000004FU, 0xBFCD87ADU, 0x00000052U, 0xBFCD87ADU, 0x00000056U,
    0xBFC90FD8U, 0x0000005DU, 0xBFC90FD8U, 0x00000078U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U, (u32)D_006D50F0, 0x00000001U, 0x00000000U,
    0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U,
    0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U,
};

RoomPairSeed D_006D5240[34] = {
    { 2, 0, 1, 1 },
    { 4, 0, 2, 0 },
    { 4, 1, 3, 0 },
    { 5, 0, 2, 1 },
    { 6, 0, 0, 3 },
    { 7, 0, 0, 3 },
    { 8, 0, 0, 0 },
    { 9, 0, 5, 0 },
    { 9, 1, 1, 0 },
    { 9, 2, 0, 0 },
    { 10, 0, 0, 0 },
    { 11, 0, 0, 3 },
    { 11, 1, 2, 0 },
    { 12, 0, 0, 1 },
    { 12, 1, 1, 3 },
    { 14, 0, 0, 0 },
    { 14, 1, 5, 1 },
    { 16, 0, 0, 0 },
    { 22, 0, 4, 3 },
    { 22, 1, 3, 2 },
    { 22, 2, 2, 0 },
    { 24, 0, 1, 0 },
    { 25, 0, 0, 3 },
    { 25, 1, 1, 0 },
    { 26, 0, 1, 2 },
    { 26, 1, 0, 0 },
    { 27, 0, 0, 3 },
    { 28, 0, 1, 2 },
    { 28, 1, 2, 0 },
    { 28, 2, 0, 0 },
    { 30, 0, 0, 0 },
    { 30, 1, 1, 0 },
    { 31, 0, 1, 0 },
    { 32, 0, 2, 0 },
};

/* Job: rolls this game's random flags. Player flags args[1] and args[2] are each set at random, then one of
   0x40 to 0x42 (or none). Each of the 34 room pairs then seeds flag 0x60 + its index as its table byte says; the
   loop is written with goto because that is the shape that matches. Bit 14 is set in one player flag word
   (D_0048ACD8), and offline in two more.
   File 1 only. */
void Job_RollRoomPairFlags(Job *j) {
    s32 k;
    u32 i;

    i = (u16)((random_number(0) & 6) >> 1);
    if (i & 1) {
        PlayerFlag_Put(j->args[1], 1, j->player);
    }
    if (i & 2) {
        PlayerFlag_Put(j->args[2], 1, j->player);
    }
    k = (random_number(2) & 3) - 1;
    if (k >= 0) {
        PlayerFlag_Put(k + 0x40, 1, j->player);
    }
    i = 0;
    goto test;
loop: {
        s8 *m = &D_006D5240[i].mode;
        if (*m == 3) {
            *m = random_number(1) & 1;
        }
        switch (*m) {
        case 1:
            PlayerFlag_Put(i + 0x60, 1, j->player);
            break;
        case 2:
            D_48AC10[6][((s32)i + 0x60) / 32] |= 1 << ((s32)(i + 0x60) % 32);
            D_48AC10[7][((s32)i + 0x60) / 32] |= 1 << ((s32)(i + 0x60) % 32);
            break;
        case 0:
            break;
        }
    }
    i++;
test:
    if (i < 0x22) goto loop;
    D_0048ACD8[0] |= 0x4000;
    if (is_session_offline() == 1) {
        D_0048AD18[0] |= 0x4000;
        D_0048AD58[0] |= 0x4000;
    }
    Job_Clear(j);
}

extern u32 gGlobalFlags[];
extern void *D_0023A7A0[2];     /* per kind: the curve channels */
void *create_callback_task(void *arg, void *fn);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void tick_delayed_ten_channel_matrix_curve_task_and_conditional_commit_candidate(void *t);
void request_bank1_sound_no_owner(f32 *pos, s32 id);

/* The first time room pair (room, other) is entered in the current room, raises the pair's event flag (0x60 + its
   index in D_006D5240), starts its model's curve task (curve 0 or 1, by player flag 0x60 + index) and plays sound
   0x29 + that kind. Returns the kind, or 2 when the flag was already set or the room is not ours. When the pair is
   not in the table the kind is never set and the original returns whatever was in the register.
   @bug: when no task can be made the sound call still reads the task's pose through a NULL pointer.
   File 1 only. */
/* match: the flag word is read into a local first. */
s8 Room_StartPairCurveOnce(s8 room, s8 other) {
    s8 kind;
    u32 i;
    s8 model = -1;
    u8 *task;
    u32 bit;
    u32 w;
    RoomPairSeed *p = D_006D5240;

    for (i = 0; i < 0x22; p++, i++) {
        if (room == p->room && other == p->other) {
            model = p->model;
            kind = (D_48AC10[0][(s32)(i + 0x60) >> 5] & (1 << ((i + 0x60) & 0x1F))) != 0;
            break;
        }
    }
    if (model != -1) {
    bit = 1 << ((i + 0x60) & 0x1F);
    w = gGlobalFlags[(s32)(i + 0x60) >> 5];
    if (!(w & bit) && room == gOptions.room) {
        EvFlag_PutAsOurs(i + 0x60, 1);
        gGlobalFlags[((s32)i + 0x60) / 32] |= bit;
        if (kind > 1) {
            kind = 0;
        }
        if ((task = create_callback_task(0, tick_delayed_ten_channel_matrix_curve_task_and_conditional_commit_candidate)) != NULL) {
            task[6] = (*(u8 **)(gOptions.script + 0x8004))[model];
            task[4] = 0;
            bind_model_slot_to_external_pose_and_copy_current_pose(task[6], task + 0x30);
            *(void **)(task + 0x24) = D_0023A7A0[kind];
            *(s16 *)(task + 0x10) = 0;
        }
        request_bank1_sound_no_owner((f32 *)(task + 0x60), kind + 0x29);
        return kind;
    }
    kind = 2;
    }
    return kind;
}

/* args[1] is the question. Show args[2] after curing poison or args[3] if
   the player is already clear of it when the job runs.
   File 1 only. */
void Job_AskThenRecoverPlayer(Job *j) {
    Character *o = &gPlayers[gGame.playerNo];

    set_callback_cancel_phase((u8 *)j, 3, 0);
    if (!(o->status & 2)) {
        TimedText_ShowMode0((u16)j->args[3], 0x3C);
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        initialize_confirmation_selection_and_register_draw_callback_candidate((SideJob *)j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[1], 1);
        Actor_QueueReaction(o, 5);
        o->reactionPending = 2;
        j->step++;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate((SideJob *)j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[1], 1);
        break;
    case 2:
        Char_Recover(o, 3);
        TimedText_ShowMode0((u16)j->args[2], 0x3C);
        /* fall through */
    case 3:
        Job_Clear(j);
        Actor_QueueReaction(o, 0);
        break;
    }
}

/* The job of a code menu with two event flags: one set by the code its player flags pick, one by a shared code.
   Phase (j->step): 0 start, 1 confirm, 2 edit the digits, 3 compare, 4 and 5 clean up, 6 wait before cleaning up.
   args[0] is the first of the two event flags, args[1] the notification id, args[2] the first message, args[3] and
   args[4] the player flags that pick the codes. */
typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[0xC - 5];
    s16 time;           /* 0x0C */
    u8 unkE[0x12 - 0xE];
    s16 cursor;         /* 0x12 */
    s16 digit[4];       /* 0x14 */
    u8 unk1C[0x60 - 0x1C];
    s32 args[5];        /* 0x60 */
} FlagCodeJob;

static inline u32 FlagCode_Test(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}

static inline u32 FlagCode_TestBit(u32 *flags, u32 n) {
    return (1 << (n & 0x1F)) & flags[n >> 5];
}

extern u32 gEventFlags[];
extern u8 D_006D4F40[][4];      /* the codes: three picked by player flags (neither, args[3], args[4]), then the shared one */
extern u8 *D_0070E2A4[];
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(u8 **lines, u16 color, u8 n, s32 x, s32 y);
void CodeInput_EditDigits(FlagCodeJob *j, s32 a, s32 b, s32 msg);
void CodeEntry_WriteCellsWithLetters(FlagCodeJob *j);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void RoomCamera_ReleaseForced(void);

/* Runs the code menu while the room offers it (bit 22 of the second event flag word): confirm, edit, then compare
   the digits with the code picked by player flags args[3]/args[4] (setting event flag args[0]) or with the shared
   code (setting args[0] + 1). Each flag is set only once; the message after says which. Our player being busy ends it.
   File 1 only. */
void Job_RunCodeMenuForTwoFlags(FlagCodeJob *j) {
    s32 had;
    s32 kind;
    s16 t;
    s32 n;

    if (gPlayers[gGame.playerNo].status & 0x20000) {
        j->step = 5;
        RoomCamera_ReleaseForced();
    }
    gGame.unkB9 = 3;
    had = 0;
    if (FlagCode_Test(gEventFlags, j->args[0])) {
        had = 1;
    } else if (FlagCode_Test(gEventFlags, j->args[0] + 1)) {
        had = 2;
    }
    switch (j->step) {
    case 0:
        j->step++;
        publish_selected_notification_ID_duration_and_active_record_candidate(j->args[1], 0xFFFF);
        if (!(gEventFlags[1] & 0x400000)) {
            j->step = 6;
            j->time = 0x3C;
            TimedText_ShowMode0((u16)(j->args[2] + 9), 0x3C);
            return;
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate((SideJob *)j, 1);
        j->cursor = j->digit[0] = j->digit[1] = j->digit[2] = j->digit[3] = 0;
        CodeEntry_WriteCellsWithLetters(j);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[2] + had, 1);
        break;
    case 1:
        if (tick_confirmation_input_and_route_parent_task_phase_candidate((SideJob *)j, 2, 5) == 2) {
            display_indexed_task_message_without_extra_parameter_candidate(j->args[2] + 4, 1);
            display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
        } else {
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[2] + had, 1);
        }
        break;
    case 2:
        CodeInput_EditDigits(j, 9, 5, j->args[2] + 4);
        break;
    case 3:
        kind = 0;
        if (FlagCode_TestBit((u32 *)D_48AC10, j->args[3])) {
            kind = 1;
        } else if (FlagCode_TestBit((u32 *)D_48AC10, j->args[4])) {
            kind = 2;
        }
        if (j->digit[0] == D_006D4F40[kind][0] && j->digit[1] == D_006D4F40[kind][1] &&
            j->digit[2] == D_006D4F40[kind][2] && j->digit[3] == D_006D4F40[kind][3]) {
            j->step = 5;
            if (had != 1) {
                EvFlag_PutAsOurs(j->args[0], 1);
                had = 7;
                request_bank2_sound_remapped(NULL, 0x4F);
            } else {
                had = 6;
            }
        } else if (j->digit[0] == D_006D4F40[3][0] && j->digit[1] == D_006D4F40[3][1] &&
                   j->digit[2] == D_006D4F40[3][2] && j->digit[3] == D_006D4F40[3][3]) {
            j->step = 5;
            if (had != 2) {
                EvFlag_PutAsOurs(j->args[0] + 1, 1);
                had = 8;
                request_bank2_sound_remapped(NULL, 0x4F);
            } else {
                had = 6;
            }
        } else {
            had = 5;
            j->step = 4;
        }
        TimedText_ShowMode0((u16)(j->args[2] + had), 0x3C);
        break;
    case 6:
        if (--j->time > 0) {
            break;
        }
    case 4:
    case 5:
        n = j->args[1];
        if (n != 0xFF && gRoomCamerasCurrent[0] == n) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].used = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear((Job *)j);
        break;
    }
}
