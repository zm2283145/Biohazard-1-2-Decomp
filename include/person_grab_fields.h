/* BOTH GAMES | include > person_grab_fields.h */
/* The part of person_fields.h an enemy's hold on the character uses (grabbed.h). Included inside that one only. */
    u8 grabHeld;                     /* 0xB1C / 0xB34: 1 while an enemy holds it */
    u8 grabPartner;                  /* 0xB1D / 0xB35: the enemy's row of gEnemySets */
    u8 grabSignal;                   /* 0xB1E / 0xB36: what the enemy last said: a GRAB_ value */
    u8 unkB1F;                       /* 0xB1F / 0xB37 */
    u8 grabKind;                     /* 0xB20 / 0xB38: which hold it is */
    u8 unkB21;                       /* 0xB21 / 0xB39 */
    s16 grabTimer;                   /* 0xB22 / 0xB3A: frames of a part of the hold */
