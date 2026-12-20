/* FILE 1 ONLY | game > rooms > objects > place_shapes_f1.c */
/* FILE 1 | game > rooms > objects > place_shapes_f1.c */
/* Footprints of room objects in cells, one rectangle for each quarter turn.
   The origin stays in the same cell as the object turns. */
#include "roomslot.h"

#define SHAPE(w, h, d) \
    { {{0, 0, w, d}, {0, 1 - w, d, 1}, {1 - w, 1 - d, 1, 1}, {1 - d, 0, 1, w}}, w, h, d }

PlaceShape D_006EF480[] = {
    SHAPE(1, 1, 1),
    SHAPE(2, 2, 2),
    SHAPE(3, 2, 2),
    SHAPE(4, 2, 2),
    SHAPE(10, 3, 4),
    SHAPE(4, 4, 4),
    SHAPE(1, 2, 1),
    SHAPE(1, 1, 3),
    SHAPE(1, 3, 1),
    SHAPE(2, 5, 1),
};

#undef SHAPE
