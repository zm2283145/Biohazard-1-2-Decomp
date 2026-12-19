/* BOTH GAMES | game > player > reaction_steps.c */
/* The reaction table: Char_StartReaction (player.c) runs the function that slot `o->reaction` of the table holds
   (File 1: D_006DDA80, 44 slots; File 2: the table at 0x71EC70, 48 slots; the slots below are the same in both) when
   something has queued a reaction for a character (Actor_QueueReaction). The functions here are the ones whose whole
   job is to put the character into one step of action 1 (or 3), save where it starts (Char_SaveStart) and, for most,
   send its new state to the other players (state message kind 3). A name gives the slot and the step, both in hex:
   Reaction18_EnterStep12 is slot 0x18, which enters step 0x12 of action 1. File 1's other slots are in
   player/commands/commands_2_f1.c and player/player_2.c. Doors queue reactions 0x12 and 0x27 (Door_EndInteraction);
   slot 0x12 holds set_actor_secondary8c_or8d, not a function of this file. */

#include "common.h"
#include "object.h"

/* Puts the character into step `step` of action `action`. */
#define ENTER_STEP(o, action, step) \
    (o)->act[0] = (action);         \
    (o)->act[1] = (step);           \
    (o)->act[2] = 0;                \
    (o)->act[3] = 0

void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 kind);

/* Puts the character into step 0x12 of action 1, saves where it starts and sends its state to the other players;
   slot 24 (0x18) of the reaction table.
   Both games. */
void Reaction18_EnterStep12(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x12);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the character into step 0x13 of action 3, saves where it starts and sends its state to the other players;
   slot 33 (0x21) of the reaction table.
   Both games. */
void Reaction21_EnterAction3Step13(DrawObjFull *o) {
    ENTER_STEP(o, 3, 0x13);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

#ifdef VERSION_F2

/* Puts the character into step 0x1D of action 1, saves where it starts and sends its state to the other players;
   slot 2 of the reaction table.
   File 2 only. */
void Reaction02_EnterStep1D(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x1D);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the character into step 0x1A of action 1, saves where it starts and sends its state to the other players;
   slot 3 of the reaction table.
   File 2 only. */
void Reaction03_EnterStep1A(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x1A);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the character into step 0x6B of action 1, saves where it starts and sends its state to the other players;
   slot 4 of the reaction table.
   File 2 only. */
void Reaction04_EnterStep6B(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x6B);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the character into step 0x70 of action 1, saves where it starts and does not send its state; slot 15 (0xF) of
   the reaction table.
   File 2 only. */
void Reaction0F_EnterStep70(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x70);
    Char_SaveStart(o);
}

/* Puts the character into step 0x6C of action 1, saves where it starts and does not send its state; slot 17 (0x11)
   of the reaction table.
   File 2 only. */
void Reaction11_EnterStep6C(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x6C);
    Char_SaveStart(o);
}

/* Puts the character into step 0xC2 of action 1, saves where it starts and sends its state to the other players;
   slot 20 (0x14) of the reaction table.
   File 2 only. */
void Reaction14_EnterStepC2(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0xC2);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the character into step 0xC3 of action 1, saves where it starts and sends its state to the other players;
   slot 21 (0x15) of the reaction table.
   File 2 only. */
void Reaction15_EnterStepC3(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0xC3);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the character into step 0xCE of action 1, saves where it starts and sends its state to the other players;
   slot 27 (0x1B) of the reaction table.
   File 2 only. */
void Reaction1B_EnterStepCE(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0xCE);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the character into step 0x61 of action 1, saves where it starts and sends its state to the other players;
   slot 29 (0x1D) of the reaction table.
   File 2 only. */
void Reaction1D_EnterStep61(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x61);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the character into step 0x39 of action 1, saves where it starts and sends its state to the other players;
   slot 30 (0x1E) of the reaction table.
   File 2 only. */
void Reaction1E_EnterStep39(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x39);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the character into step 0x7F of action 1, saves where it starts and sends its state to the other players;
   slot 31 (0x1F) of the reaction table.
   File 2 only. */
void Reaction1F_EnterStep7F(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x7F);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the character into step 0x80 of action 1, saves where it starts and does not send its state; slot 32 (0x20)
   of the reaction table.
   File 2 only. */
void Reaction20_EnterStep80(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x80);
    Char_SaveStart(o);
}

/* Puts the character into step 0x41 of action 1, saves where it starts and sends its state to the other players;
   slot 42 (0x2A) of the reaction table.
   File 2 only. */
void Reaction2A_EnterStep41(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x41);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the character into step 0xB6 of action 1, saves where it starts and sends its state (message kind 1); it is
   not in the table, func_0061FFC0 calls it directly.
   File 2 only. */
void Actor_EnterStepB6(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0xB6);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}

#endif

#ifndef VERSION_F2
/* File 1 only. Entry 0x12 of the step table gActionOneStepChecks, which holds the function each step of action 1
   runs: step 0x12 is the one Reaction18_EnterStep12 enters. It does nothing and returns 0.
   File 1 only. */
s32 Action1_RunStep12(void) {
    return 0;
}
#endif
