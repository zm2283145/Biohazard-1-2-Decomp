/* FILE 1 ONLY | game > player > interaction_marker_f1.c */
/* Standing positions for the interaction job and its pose shot. */

#include "actor_motion_step.h"
#include "interaction_marker_f1.h"

InteractionPositions gInteractionPositions = { {
    { 10035.0f, 1700.0f, 13540.0f },
    { 10220.0f, 1800.0f, 13525.0f },
} };

Vec3 gPoseShotPosition = { 11250.0f, 200.0f, 10000.0f };

/* Sets where the character stands and which way to face, then queues the reaction once.
   File 1 only. */
void InteractionJob_QueueMarker(Job *j, Character *o) {
    InteractionPositions markers = gInteractionPositions;
    MarkerPair heading = gInteractionHeadings;
    MarkerPair reaction = gInteractionReactions;
    s32 i;

    if (j->markerSet == 0) {
        i = j->args[0] != 10;
        j->markerSet = 1;
        *(Vec3 *)o->standPos = markers.pos[i];
        o->standHeading = heading.value[i];
        Actor_QueueReaction(o, reaction.value[i]);
    }
}
