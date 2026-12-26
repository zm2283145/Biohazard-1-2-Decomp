#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > face_bones.h */
#ifndef FACE_BONES_H
#define FACE_BONES_H

#include "common.h"

/* A bone link: bone's link kind (0 0xC8, 1 0xD0, 2 0xCC) to parent (0xFF none). */
typedef struct {
    u8 bone;
    u8 kind;
    u8 parent;
} BoneLink;

#endif

#else
#ifndef FACE_BONES_H
#define FACE_BONES_H

#include "common.h"

/* A bone link: bone's link kind (0 0xC8, 1 0xD0, 2 0xCC) to parent (0xFF none). */
typedef struct {
    u8 bone;
    u8 kind;
    u8 parent;
} BoneLink;

#endif

#endif
