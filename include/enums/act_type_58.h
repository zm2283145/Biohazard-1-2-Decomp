/* FILE 1 ONLY | include > enums > act_type_58.h */
/* Made by tools/enums.py from config/enums/act_type_58.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_TYPE_58_H
#define ENUMS_ACT_TYPE_58_H

/* The actions of the enemy in src/game/enemies/type_58: act[0], the row of its action table. Made by tools/enums.py
   --actions from the tables in its step_tables files: an action is named after the function in its row, so a better
   function name gives a better action name. Rows whose function has no proper name yet are not listed. */
enum Type58Action {
    TYPE_58_ACT_INIT = 0, /* File 1. step_tables_f1.c: entry 0 of the action table gEnemy58Actions is Enemy58_Init */
    /* File 1. step_tables_f1.c: entry 1 of the action table gEnemy58Actions is Enemy58_RunIntactAction */
    TYPE_58_ACT_RUN_INTACT_ACTION = 1,
    /* File 1. step_tables_f1.c: entry 2 of the action table gEnemy58Actions is Enemy58_RunDestroyAction */
    TYPE_58_ACT_RUN_DESTROY_ACTION = 2,
    /* File 1. step_tables_f1.c: entry 3 of the action table gEnemy58Actions is Enemy58_RunDestroyedAction */
    TYPE_58_ACT_RUN_DESTROYED_ACTION = 3
};

#endif
