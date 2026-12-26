#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > enums > condition.h */
/* Made by tools/enums.py from config/enums/condition.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_CONDITION_H
#define ENUMS_CONDITION_H

/* A person's condition, as the status screen shows it: the condition member (0xB9B / 0xBB2). Player_SetHealthClass
   sets it from health: the two thresholds of D_006E6EE0 give 0 and 1, below both gives 2. */
enum Condition {
    /* Player_SetHealthClass: health at or above the first threshold; the screens' texts run FINE, CAUTION, DANGER
       in this order (collection_f1.c kRecFineFormat...) */
    CONDITION_FINE = 0,
    /* Player_SetHealthClass: health at or above the second threshold; the second of FINE, CAUTION, DANGER */
    CONDITION_CAUTION = 1,
    /* Player_SetHealthClass: health below both thresholds, or status bit 2; the third of FINE, CAUTION, DANGER */
    CONDITION_DANGER = 2
};

/* Not named yet: leads, to be proven before anyone uses them.
   3 CONDITION_ZERO? Player_SetHealthClass sets 3 while status bit 8 is set; include/person_fields.h calls it zero;
     what status bit 8 means is not proven */

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > enums > condition.h */
/* Made by tools/enums.py from config/enums/condition.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_CONDITION_H
#define ENUMS_CONDITION_H

/* A person's condition, as the status screen shows it: the condition member (0xB9B / 0xBB2). refresh_actor_b9b_class_from_flags_and_percentage_candidate
   sets it from health: the two thresholds of D_006E6EE0 give 0 and 1, below both gives 2. */
enum Condition {
    /* refresh_actor_b9b_class_from_flags_and_percentage_candidate: health at or above the first threshold; the screens' texts run FINE, CAUTION, DANGER
       in this order (collection_f1.c kRecFineFormat...) */
    CONDITION_FINE = 0,
    /* refresh_actor_b9b_class_from_flags_and_percentage_candidate: health at or above the second threshold; the second of FINE, CAUTION, DANGER */
    CONDITION_CAUTION = 1,
    /* refresh_actor_b9b_class_from_flags_and_percentage_candidate: health below both thresholds, or status bit 2; the third of FINE, CAUTION, DANGER */
    CONDITION_DANGER = 2
};

/* Not named yet: leads, to be proven before anyone uses them.
   3 CONDITION_ZERO? refresh_actor_b9b_class_from_flags_and_percentage_candidate sets 3 while status bit 8 is set; include/person_fields.h calls it zero;
     what status bit 8 means is not proven */

#endif

#else
/* BOTH GAMES | include > enums > condition.h */
/* Made by tools/enums.py from config/enums/condition.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_CONDITION_H
#define ENUMS_CONDITION_H

/* A person's condition, as the status screen shows it: the condition member (0xB9B / 0xBB2). refresh_actor_b9b_class_from_flags_and_percentage_candidate
   sets it from health: the two thresholds of D_006E6EE0 give 0 and 1, below both gives 2. */
enum Condition {
    /* refresh_actor_b9b_class_from_flags_and_percentage_candidate: health at or above the first threshold; the screens' texts run FINE, CAUTION, DANGER
       in this order (collection_f1.c D_00561158...) */
    CONDITION_FINE = 0,
    /* refresh_actor_b9b_class_from_flags_and_percentage_candidate: health at or above the second threshold; the second of FINE, CAUTION, DANGER */
    CONDITION_CAUTION = 1,
    /* refresh_actor_b9b_class_from_flags_and_percentage_candidate: health below both thresholds, or status bit 2; the third of FINE, CAUTION, DANGER */
    CONDITION_DANGER = 2
};

/* Not named yet: leads, to be proven before anyone uses them.
   3 CONDITION_ZERO? refresh_actor_b9b_class_from_flags_and_percentage_candidate sets 3 while status bit 8 is set; include/person_fields.h calls it zero;
     what status bit 8 means is not proven */

#endif

#endif
