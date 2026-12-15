#ifndef SCENARIOS_H
#define SCENARIOS_H

/* The scenarios, by the number the game loads them by: Options' unk1A (D_00306590), the number in the scenario's
   file names (r%03d.bin, r%03d.evb, and r%03d%02d%02d.rdt with the room and its variant after it).

   Proven from the game's own tables. D_00358EE8 (SUBMAIN.BIN) pairs each scenario's place in the scenario lists
   with this number; func_0034B080 looks a number up in it. File 1 names its five scenarios in that order in
   D_00216770 ("outbreak", "below freezing point", "the hive", "hellfire", "decisions, decisions"), and File 2 names
   its twelve in D_0021E480 (English; File 2's results screen reads them through func_001C1EF0). The same pair table
   gives File 2 one more pair, place 15 with number 0, which no name list covers. */
enum Scenario {
    /* File 1 */
    SCENARIO_OUTBREAK = 1,
    SCENARIO_HELLFIRE = 2,
    SCENARIO_THE_HIVE = 28,
    SCENARIO_BELOW_FREEZING_POINT = 35,
    SCENARIO_DECISIONS_DECISIONS = 41,

    /* File 2 */
    SCENARIO_END_OF_THE_ROAD = 6,
    SCENARIO_UNDERBELLY = 10,
    SCENARIO_DESPERATE_TIMES = 15,
    SCENARIO_TRAINING_GROUND = 20,
    SCENARIO_SHOWDOWN_1 = 21,
    SCENARIO_SHOWDOWN_2 = 22,
    SCENARIO_SHOWDOWN_3 = 23,
    SCENARIO_FLASHBACK = 26,
    SCENARIO_ELIMINATION_3 = 27,
    SCENARIO_ELIMINATION_1 = 29,
    SCENARIO_ELIMINATION_2 = 30,
    SCENARIO_WILD_THINGS = 40
};

#endif
