/* BOTH GAMES | include > enums > actor_type.h */
/* Made by tools/enums.py from config/enums/actor_type.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACTOR_TYPE_H
#define ENUMS_ACTOR_TYPE_H

/* What an actor is: the type member every actor starts with (offset 2). The code that fills each pool writes its
   number, and include/actor_fields.h lists them. */
enum ActorType {
    /* player_model_slots.c sets obj->type = 0 when it sets up a player's character; include/actor_fields.h: 0
       player character */
    ACTOR_TYPE_PLAYER = 0,
    /* player_npc_pool.c sets n->type = 1 for an Npc from the NPC pool; include/actor_fields.h: 1 NPC */
    ACTOR_TYPE_NPC = 1,
    /* enemies/placement/placement.c and actor_alloc_f1.c set t->type = 2 for a placed enemy;
       include/actor_fields.h: 2 enemy */
    ACTOR_TYPE_ENEMY = 2
};

/* Not named yet: leads, to be proven before anyone uses them.
   6 ACTOR_TYPE_EFFECT_A? include/actor_fields.h says 6 and 7 are effects; which effect each is has not been checked
   7 ACTOR_TYPE_EFFECT_B? include/actor_fields.h says 6 and 7 are effects; which effect each is has not been checked
   9 ACTOR_TYPE_ITEM? include/actor_fields.h says 9 is the thing of an item, but actor_shots.c sets type 9 on a shot's
     work: the two disagree */

#endif
