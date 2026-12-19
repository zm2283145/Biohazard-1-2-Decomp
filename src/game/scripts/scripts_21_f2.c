// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > scripts > scripts_21_f2.c */
/* GAME.BIN, File 2: item use, two target-following steps and the room object grid lookup. */
#include "common.h"
#include "game.h"
#include "item.h"
#include "options.h"
#include "actor_f2.h"
#include "gamedecl.h"
extern void *volatile D_24B264;
extern void (*D_24A288[1])(ActorF2 *a);
void func_006C4410(void);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

/* Keeps an actor on its target: copies the target's position to the actor's vector at 0xC60 while the byte at
   0xD84 is clear, runs the handler for the current step, and sets player flag 0x50 outside rooms 0x15 to 0x17.
   File 2 only. */
void tick_actor_follow_target(ActorF2 *a) {
    void *target = a->target;

    D_24B264 = target;   /* match: volatile, so the target is read back from the global */
    if (target == NULL) {
        func_006C4410();
        return;
    }
    if (a->unkD84 == 0) {
        *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorF2 *)D_24B264)->pos;
    }
    D_24A288[a->act[1]](a);
    if (gOptions.scenario < 0x15 || gOptions.scenario > 0x17) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}
