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

extern RoomPairSeed D_006D5240[0x22];
extern u32 D_48AC10[][0x10]; /* the player flag blocks */
extern u32 D_0048ACD8[], D_0048AD18[], D_0048AD58[];
u16 random_number(s32 n);
s32 is_session_offline(void);
void PlayerFlag_Put(u32 n, s32 on, u8 player);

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
