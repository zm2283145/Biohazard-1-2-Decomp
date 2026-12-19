/* BOTH GAMES | game > enemies > placement > placement_save_room.c */
/* Keeping the room's enemies in their enemy sets when the player leaves the room (Enemy_SaveRoomToSets). */

#include "common.h"
#include "thing.h"

extern EnemySet gEnemySets[];
extern Thing *gEnemyList;       /* the enemies in use */

s32 is_session_submode_1_or_2(void);

/* Leaving a room (not as a guest online): each enemy's place, health and target go back into its enemy set, for
   when the room is entered again.
   Both games. */
void Enemy_SaveRoomToSets(void) {
    Thing *t;
    EnemySet *e;

    if (is_session_submode_1_or_2() == 1) {
        return;
    }
    for (t = gEnemyList; t != NULL; t = t->next) {
        if ((u8)t->unkBA6 != 0) {
            continue;
        }
        e = &gEnemySets[gEnemySets[t->set].unk27[0]];
        e->pos[0] = t->pos[0];
        e->pos[1] = t->pos[1];
        e->pos[2] = t->pos[2];
        e->rot[0] = t->rot[0];
        e->rot[1] = t->rot[1];
        e->hp = t->hp;
        e->posture = t->posture;
        e->unk21 = t->unkB9E;
        e->target = t->targetIndex;
        if ((u8)t->unkC25 == 1) {
            e->target |= 0x80;
        }
    }
}
