/* BOTH GAMES | include > enums > act_zombie.h */
/* Made by tools/enums.py from config/enums/act_zombie.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_ZOMBIE_H
#define ENUMS_ACT_ZOMBIE_H

/* The actions of the enemy in src/game/enemies/zombie: act[0], the row of its action table. Made by tools/enums.py
   --actions from the tables in its step_tables files: an action is named after the function in its row, so a better
   function name gives a better action name. Rows whose function has no proper name yet are not listed. */
enum ZombieAction {
    ZOMBIE_ACT_INIT = 0, /* File 1. step_tables_f1.c: entry 0 of the action table gZombieActions is Zombie_Init */
    /* step_tables_f1.c: entry 1 of the action table gZombieActions is Zombie_Move; File 2: step_tables_f2.c: entry 1 of
       the action table gZombieActions is Zombie_Move */
    ZOMBIE_ACT_MOVE = 1,
    /* step_tables_f1.c: entry 2 of the action table gZombieActions is Zombie_RunGrab; File 2: step_tables_f2.c: entry 2
       of the action table gZombieActions is Zombie_RunGrab */
    ZOMBIE_ACT_RUN_GRAB = 2,
    /* step_tables_f1.c: entry 4 of the action table gZombieActions is Zombie_Downed; File 2: step_tables_f2.c: entry 4
       of the action table gZombieActions is Zombie_Downed */
    ZOMBIE_ACT_DOWNED = 4,
    /* step_tables_f1.c: entry 7 of the action table gZombieActions is Zombie_UseDoor; File 2: step_tables_f2.c: entry 7
       of the action table gZombieActions is Zombie_UseDoor */
    ZOMBIE_ACT_USE_DOOR = 7,
#ifdef VERSION_F1
    /* File 1. step_tables_f1.c: entry 5 of the action table gZombieActions is Zombie_RunSpecialStep */
    ZOMBIE_ACT_RUN_SPECIAL_STEP = 5,
    /* File 1. step_tables_f1.c: entry 10 of the action table gZombieActions is Zombie_ReenterRoom */
    ZOMBIE_ACT_REENTER_ROOM = 10
#else
    /* File 2. step_tables_f2.c: entry 5 of the action table gZombieActions is Zombie_WaitToAppear */
    ZOMBIE_ACT_WAIT_TO_APPEAR = 5,
    /* File 2. step_tables_f2.c: entry 10 of the action table gZombieActions is Zombie_ReturnToRoom */
    ZOMBIE_ACT_RETURN_TO_ROOM = 10
#endif
};

/* Not named yet: leads, to be proven before anyone uses them.
   3 ZOMBIE_ACT_MARK_SET_AND_RUN_STEP? step_tables_f1.c: entry 3 of the action table gZombieActions is
     Zombie_MarkSetAndRunStep (a name marked guess)
   3 ZOMBIE_ACT_MARK_SET_AND_RUN_STEP? step_tables_f2.c: entry 3 of the action table gZombieActions is
     Zombie_MarkSetAndRunStep (a name marked guess) */

#endif
