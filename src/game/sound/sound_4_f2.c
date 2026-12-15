/* FILE 2 ONLY | game > sound > sound_4_f2.c */
/* GAME.BIN, File 2: small actor, script op and target functions. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
extern u32 D_0048AD90[];
extern u32 D_0048AC10[];
void request_bank1_sound_no_owner(void *p, s32 a);
void request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(u16 msg, s32 a, s32 b);

/* Once event flag 0x22F is up, plays sound 0x29, shows text 0x21 if it was not shown before, and ends the task with
   func_005436F0. */
void func_00713A40(void *task) {
    if (D_0048AD90[17] & 0x8000) {
        request_bank1_sound_no_owner(0, 0x29);
        if (!(D_0048AC10[3] & 0x800)) {
            D_0048AC10[3] |= 0x800;
            request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(0x21, 0x3C, 1);
        }
        func_005436F0(task);
    }
}
