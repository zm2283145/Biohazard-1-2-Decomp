#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > enums > scenario.h */
/* Made by tools/enums.py from config/enums/scenario.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_SCENARIO_H
#define ENUMS_SCENARIO_H

/* The scenarios, by the number the game loads them by: Options.scenario (gOptions) and the number in the scenario's
   file names (r%03d.bin, r%03d.evb). Proven from the game's own tables: D_00358EE8 (SUBMAIN.BIN) pairs each
   scenario's place in the scenario lists with this number, File 1 names its five in gScenarioNamesEnglish and File 2
   its twelve in D_0021E480. caprado's File 2 format notes list the same twelve numbers. The numbering is one for both
   games: File 1's own code already switches on File 2's numbers (MotionEvents_00570310 has cases 6, 10, 15). */
enum Scenario {
    SCENARIO_OUTBREAK = 1, /* pair table D_00358EE8 and the name list; a File 1 scenario */
    SCENARIO_HELLFIRE = 2, /* pair table D_00358EE8 and the name list; a File 1 scenario */
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_END_OF_THE_ROAD = 6,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_UNDERBELLY = 10,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_DESPERATE_TIMES = 15,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_TRAINING_GROUND = 20,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_SHOWDOWN_1 = 21,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_SHOWDOWN_2 = 22,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_SHOWDOWN_3 = 23,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_FLASHBACK = 26,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_ELIMINATION_3 = 27,
    SCENARIO_THE_HIVE = 28, /* pair table D_00358EE8 and the name list; a File 1 scenario */
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_ELIMINATION_1 = 29,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_ELIMINATION_2 = 30,
    SCENARIO_BELOW_FREEZING_POINT = 35, /* pair table D_00358EE8 and the name list; a File 1 scenario */
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_WILD_THINGS = 40,
    SCENARIO_DECISIONS_DECISIONS = 41 /* pair table D_00358EE8 and the name list; a File 1 scenario */
};

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > enums > scenario.h */
/* Made by tools/enums.py from config/enums/scenario.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_SCENARIO_H
#define ENUMS_SCENARIO_H

/* The scenarios, by the number the game loads them by: Options.scenario (gOptions) and the number in the scenario's
   file names (r%03d.bin, r%03d.evb). Proven from the game's own tables: D_00358EE8 (SUBMAIN.BIN) pairs each
   scenario's place in the scenario lists with this number, File 1 names its five in gScenarioNamesEnglish and File 2
   its twelve in D_0021E480. caprado's File 2 format notes list the same twelve numbers. The numbering is one for both
   games: File 1's own code already switches on File 2's numbers (MotionEvents_00570310 has cases 6, 10, 15). */
enum Scenario {
    SCENARIO_OUTBREAK = 1, /* pair table D_00358EE8 and the name list; a File 1 scenario */
    SCENARIO_HELLFIRE = 2, /* pair table D_00358EE8 and the name list; a File 1 scenario */
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_END_OF_THE_ROAD = 6,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_UNDERBELLY = 10,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_DESPERATE_TIMES = 15,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_TRAINING_GROUND = 20,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_SHOWDOWN_1 = 21,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_SHOWDOWN_2 = 22,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_SHOWDOWN_3 = 23,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_FLASHBACK = 26,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_ELIMINATION_3 = 27,
    SCENARIO_THE_HIVE = 28, /* pair table D_00358EE8 and the name list; a File 1 scenario */
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_ELIMINATION_1 = 29,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_ELIMINATION_2 = 30,
    SCENARIO_BELOW_FREEZING_POINT = 35, /* pair table D_00358EE8 and the name list; a File 1 scenario */
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_WILD_THINGS = 40,
    SCENARIO_DECISIONS_DECISIONS = 41 /* pair table D_00358EE8 and the name list; a File 1 scenario */
};

#endif

#else
/* BOTH GAMES | include > enums > scenario.h */
/* Made by tools/enums.py from config/enums/scenario.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_SCENARIO_H
#define ENUMS_SCENARIO_H

/* The scenarios, by the number the game loads them by: Options.scenario (gOptions) and the number in the scenario's
   file names (r%03d.bin, r%03d.evb). Proven from the game's own tables: D_00358EE8 (SUBMAIN.BIN) pairs each
   scenario's place in the scenario lists with this number, File 1 names its five in D_00216770 and File 2 its
   twelve in D_0021E480. caprado's File 2 format notes list the same twelve numbers. The numbering is one for both
   games: File 1's own code already switches on File 2's numbers (MotionEvents_00570310 has cases 6, 10, 15). */
enum Scenario {
    SCENARIO_OUTBREAK = 1, /* pair table D_00358EE8 and the name list; a File 1 scenario */
    SCENARIO_HELLFIRE = 2, /* pair table D_00358EE8 and the name list; a File 1 scenario */
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_END_OF_THE_ROAD = 6,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_UNDERBELLY = 10,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_DESPERATE_TIMES = 15,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_TRAINING_GROUND = 20,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_SHOWDOWN_1 = 21,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_SHOWDOWN_2 = 22,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_SHOWDOWN_3 = 23,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_FLASHBACK = 26,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_ELIMINATION_3 = 27,
    SCENARIO_THE_HIVE = 28, /* pair table D_00358EE8 and the name list; a File 1 scenario */
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_ELIMINATION_1 = 29,
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_ELIMINATION_2 = 30,
    SCENARIO_BELOW_FREEZING_POINT = 35, /* pair table D_00358EE8 and the name list; a File 1 scenario */
    /* pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) */
    SCENARIO_WILD_THINGS = 40,
    SCENARIO_DECISIONS_DECISIONS = 41 /* pair table D_00358EE8 and the name list; a File 1 scenario */
};

#endif

#endif
