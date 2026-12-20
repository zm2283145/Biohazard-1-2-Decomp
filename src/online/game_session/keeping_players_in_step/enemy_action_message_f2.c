/* FILE 2 ONLY | online > game session > keeping players in step > enemy_action_message_f2.c */
/* Enemies online, File 2: message 72, which gives an enemy's action, step and health. */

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

ActorF2 *Enemy_FindActiveOfSet(EnemySet *set);  /* the set's enemy, if it is in the room */

/* Message 72, write: puts the enemy's action, step and health in the message; its set keeps the health too.
   File 2 only. */
void Enemy_WriteStepHealthMsg72(ActorF2 *a, EnemySet *set) {
    s16 hp;

    D_0071A004[0] = a->act[0];
    D_0071A005[0] = a->act[1];
    hp = a->hp;
    set->hp = hp;
    D_0071A006[0] = hp;
}

/* Message 72, apply: puts a set's enemy in the action and step of the message with its health, and the step starts
   anew. Returns it or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplyStepHealthMsg72(EnemySet *set, ActMsg *msg) {
    ActorF2 *a;
    s16 hp;

    a = Enemy_FindActiveOfSet(set);
    if (a == NULL) {
        return NULL;
    }
    a->act[0] = msg->act[0];
    a->act[1] = msg->act[1];
    a->act[2] = 0;
    a->act[3] = 0;
    hp = msg->hp;
    set->hp = hp;
    a->hp = hp;
    return a;
}
