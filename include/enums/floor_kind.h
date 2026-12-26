/* BOTH GAMES | include > enums > floor_kind.h */
/* Made by tools/enums.py from config/enums/floor_kind.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_FLOOR_KIND_H
#define ENUMS_FLOOR_KIND_H

/* The kind of the floor under an actor: the floorKind member (0x174), which Coll_GetFloorHeight fills from the
   room's collision data. Only two values are proven; the others the code compares (1, 2, 3) are leads. */
enum FloorKind {
    /* GammaHunter_UpdateWaterFloor probes with 0x81 and, when the kind found is 0x81, sets inWater and floats the
       hunter at waterY; include/actor_fields.h: 0x81 water */
    FLOOR_KIND_WATER = 0x81,
    /* GammaHunter_UpdateWaterFloor sets noFloor when floorKind is 0xFF; include/actor_fields.h: 0xFF none */
    FLOOR_KIND_NONE = 0xFF
};

/* Not named yet: leads, to be proven before anyone uses them.
   0x1 FLOOR_KIND_STAIRS? the zombie slope code tests floorKind 1 (enemy_floor_slope_and_attacker.c); enemy-names.md
     says stairs is not verified
   0x3 FLOOR_KIND_UNDER_WATER? GammaHunter_UpdateWaterFloor: floorKind 3 together with a water surface above puts the
     hunter in water; the meaning of 3 alone is not proven */

#endif
