/* FILE 2 ONLY | online > game session > keeping players in step > enemy_action_message_f2.c */
/* Enemies online: the message that gives an enemy's action and health. */

#include "common.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "enemy.h"

/* The message: an enemy's action, its step and its health. */
typedef struct {
    u8 act[2];              /* 0x0 */
    s16 hp;                 /* 0x2 */
} ActMsg;

extern u8 D_0071A004[];     /* the message being written */

ActorF2 *func_006EFE00(EnemySet *set);  /* the set's enemy, if it is in the room */

/* Writes the enemy's action, step and health into the message; its set keeps the health as well. */
void func_006EF530(ActorF2 *a, EnemySet *set) {
    s16 hp;

    D_0071A004[0] = a->act[0];
    D_0071A005[0] = a->act[1];
    hp = a->unk540;
    set->hp = hp;
    D_0071A006[0] = hp;
}

/* Applies that message to a set's enemy, which begins the step anew. Returns it or NULL. */
ActorF2 *func_006EF560(EnemySet *set, ActMsg *msg) {
    ActorF2 *a;
    s16 hp;

    a = func_006EFE00(set);
    if (a == NULL) {
        return NULL;
    }
    a->act[0] = msg->act[0];
    a->act[1] = msg->act[1];
    a->act[2] = 0;
    a->act[3] = 0;
    hp = msg->hp;
    set->hp = hp;
    a->unk540 = hp;
    return a;
}
