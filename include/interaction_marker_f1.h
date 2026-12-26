#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > interaction_marker_f1.h */
#ifndef INTERACTION_MARKER_F1_H
#define INTERACTION_MARKER_F1_H

#include "common.h"

/* Job argument 10 uses the first entry. Other values use the second. */
typedef struct {
    Vec3 pos[2];
} InteractionPositions;

typedef struct {
    s16 value[2];
} MarkerPair;

/* The pairs live in MAIN's small data. */
extern MarkerPair gInteractionHeadings;
extern MarkerPair gInteractionReactions;

#endif

#else
#ifndef INTERACTION_MARKER_F1_H
#define INTERACTION_MARKER_F1_H

#include "common.h"

/* Job argument 10 uses the first entry. Other values use the second. */
typedef struct {
    Vec3 pos[2];
} InteractionPositions;

typedef struct {
    s16 value[2];
} MarkerPair;

/* The pairs live in MAIN's small data. */
extern MarkerPair gInteractionHeadings;
extern MarkerPair gInteractionReactions;

#endif

#endif
