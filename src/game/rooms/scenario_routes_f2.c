/* FILE 2 ONLY | game > rooms > scenario_routes_f2.c */
/* File 2 room graphs. Each scenario selects a NULL-terminated list of rooms. */
#include "enemy_set_routes_f2.h"

/* In scenario 40, rooms 1 and 3 each have one door to the other. */
s8 *D_0071AFE8[] = { D_00249A90, D_00249A98, NULL };

/* The route search receives each list as a byte pointer. Only scenarios
   6, 10, 15, 26 and 40 replace the default graph in MAIN. */
#define DEFAULT_GRAPH ((s8 *)gDefaultRoomGraph)

s8 *D_006D8EB0[42] = {
    /*  0 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH,
    /*  4 */ DEFAULT_GRAPH, DEFAULT_GRAPH, (s8 *)D_0071ADA0, DEFAULT_GRAPH,
    /*  8 */ DEFAULT_GRAPH, DEFAULT_GRAPH, (s8 *)D_0071AE60, DEFAULT_GRAPH,
    /* 12 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, (s8 *)D_0071AEB0,
    /* 16 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH,
    /* 20 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH,
    /* 24 */ DEFAULT_GRAPH, DEFAULT_GRAPH, (s8 *)D_0071AF70, DEFAULT_GRAPH,
    /* 28 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH,
    /* 32 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH,
    /* 36 */ DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH, DEFAULT_GRAPH,
    /* 40 */ (s8 *)D_0071AFE8, DEFAULT_GRAPH,
};

#undef DEFAULT_GRAPH
