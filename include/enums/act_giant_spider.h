/* BOTH GAMES | include > enums > act_giant_spider.h */
/* Made by tools/enums.py from config/enums/act_giant_spider.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_GIANT_SPIDER_H
#define ENUMS_ACT_GIANT_SPIDER_H

/* The actions of the enemy in src/game/enemies/giant_spider: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum GiantSpiderAction {
    /* step_tables_f1.c: entry 1 of the action table D_006FD0C0 is GiantSpider_Move; File 2: step_tables_f2.c: entry
       1 of the action table D_0073E030 is GiantSpider_Move */
    GIANT_SPIDER_ACT_MOVE = 1,
    /* step_tables_f1.c: entry 2 of the action table D_006FD0C0 is GiantSpider_Attack; File 2: step_tables_f2.c:
       entry 2 of the action table D_0073E030 is GiantSpider_Attack */
    GIANT_SPIDER_ACT_ATTACK = 2,
    /* step_tables_f1.c: entry 3 of the action table D_006FD0C0 is GiantSpider_Hurt; File 2: step_tables_f2.c: entry
       3 of the action table D_0073E030 is GiantSpider_Hurt */
    GIANT_SPIDER_ACT_HURT = 3,
    /* step_tables_f1.c: entry 4 of the action table D_006FD0C0 is GiantSpider_Down; File 2: step_tables_f2.c: entry
       4 of the action table D_0073E030 is GiantSpider_Down */
    GIANT_SPIDER_ACT_DOWN = 4
};

#endif
