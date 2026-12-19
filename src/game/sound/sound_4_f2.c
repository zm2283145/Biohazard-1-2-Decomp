/* FILE 2 ONLY | game > sound > sound_4_f2.c */
/* GAME.BIN, File 2: small actor, script op and target functions. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
extern u32 gEventFlags[];
extern u32 D_0048AC10[];
void request_bank1_sound_no_owner(void *p, s32 a);
void TimedText_ShowMode0WithPriority(u16 msg, s32 a, s32 b);

/* Once event flag 0x22F is up, plays sound 0x29, shows text 0x21 if it was not shown before, and ends the task with
   Task_Free.
   File 2 only. */
void func_00713A40(void *task) {
    if (gEventFlags[17] & 0x8000) {
        request_bank1_sound_no_owner(0, 0x29);
        if (!(D_0048AC10[3] & 0x800)) {
            D_0048AC10[3] |= 0x800;
            TimedText_ShowMode0WithPriority(0x21, 0x3C, 1);
        }
        Task_Free(task);
    }
}
