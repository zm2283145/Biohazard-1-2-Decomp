/* BOTH GAMES | game > enemies > tentacle tip > attach_nodes.c */
/* The first six nodes follow one bone. The last four follow the midpoint of two limb bones. */
#include "tentacle_tip.h"

#ifndef VERSION_F2
extern TentacleAttachNode gTentacleAttachNodes[];
#endif

#ifdef VERSION_F2
TentacleAttachNode gTentacleAttachNodes[10] = {
    { 11, { -15.0f,   0.0f,  20.0f } },
    { 11, {  15.0f,   0.0f,  20.0f } },
    { 10, {   0.0f,   0.0f,  25.0f } },
    { 11, { -15.0f,   0.0f, -20.0f } },
    { 11, {  15.0f,   0.0f, -20.0f } },
    { 10, {   0.0f,   0.0f, -25.0f } },
    {  7, {  -5.0f, -10.0f, -20.0f } },
    {  4, {   5.0f, -10.0f, -20.0f } },
    {  8, {   0.0f,   0.0f, -20.0f } },
    {  5, {   0.0f,   0.0f, -20.0f } },
};
#endif
