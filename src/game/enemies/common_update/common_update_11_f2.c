/* FILE 2 ONLY | game > enemies > common update > common_update_11_f2.c */
/* GAME.BIN, File 2 only: small functions of File 2's own code (no File 1 twin): room objects, the NPCs' per-frame
   updates, messages that carry the state of an enemy set's actor, and actions an actor is put into. */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "job.h"
#include "object.h"
#include "options.h"

/* A message with an actor's two timers, its byte 0xC43 and its action. */
typedef struct {
    s16 unkC;           /* 0x00 */
    s16 unk12;          /* 0x02 */
    u8 unkC43;          /* 0x04 */
    u8 pad5;
    u8 act[4];          /* 0x06 */
} ActionMsg;

extern u8 D_00386310[];             /* per enemy set: a counter */
extern u8 D_0071A000[];             /* the message being written; its data starts at 4 */
extern s16 D_0071A004[];
extern u8 D_0071A008[];
ActorF2 *func_006EFE00(EnemySet *set);   /* the set's actor, if it is in the room */

/* Writes the actor's health into its message; the set keeps it as well. */
void func_006EA2C0(ActorF2 *a, EnemySet *set) {
    set->hp = a->unk540;
    D_0071A004[0] = a->unk540;
}

/* Writes the actor's x position into its message. */
void func_006EAFC0(ActorF2 *a) {
    D_0071A004[0] = a->pos[0];
}

/* Writes the actor's timers, byte 0xC43 and action into its message; the set keeps the actor's health. */
void func_006ED870(ActorF2 *a, EnemySet *set) {
    u16 i;

    set->hp = a->unk540;
    for (i = 0; i < 4; i++) {
        D_0071A000[i + 0xA] = a->act[i];
    }
    D_0071A004[0] = a->unkC;
    D_0071A006[0] = a->unk12;
    D_0071A008[0] = a->unkC43;
}

/* Applies that message to a set's actor. Returns it or NULL. */
ActorF2 *func_006ED8D0(EnemySet *set, ActionMsg *msg) {
    ActorF2 *a = func_006EFE00(set);
    u16 i;

    if (a == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = msg->act[i];
    }
    a->unkC = msg->unkC;
    a->unk12 = msg->unk12;
    a->unkC43 = msg->unkC43;
    return a;
}

/* Applies a message with a set's counter. */
s32 func_006EF5D0(EnemySet *set, u8 *msg) {
    D_00386310[set->index] = *msg;
    return 0;
}
