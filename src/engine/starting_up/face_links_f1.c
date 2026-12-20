/* FILE 1 ONLY | engine > starting up > face_links_f1.c */
/* The face and hanging bones selected by each character in File 1. */
#include "face_bones.h"

/* Human and zombie face models by character. */
u8 D_0023ABA0[8] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 };
u8 D_0023ABA8[8] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 };

/* Decay factors for Face_UpdateEyes. */
f32 D_0023ABB0[2] = { 0.8f, 0.9f };

/* Face_LinkBones reads triples until it reaches the single 0xFF end byte.
   D_006DB880 in GAME selects one of these lists for each face. */
typedef struct {
    BoneLink link;
    u8 end;
} OneBoneLink;

typedef struct {
    BoneLink links[2];
    u8 end;
} TwoBoneLinks;

TwoBoneLinks D_0023ABB8 = { { { 21, 1, 22 }, { 36, 2, 0xFF } }, 0xFF };
OneBoneLink D_0023ABC0 = { { 62, 2, 0xFF }, 0xFF };
OneBoneLink D_0023ABC4 = { { 64, 2, 0xFF }, 0xFF };
OneBoneLink D_0023ABC8 = { { 62, 2, 0xFF }, 0xFF };

TwoBoneLinks D_0023ABD0 = { { { 21, 1, 36 }, { 36, 2, 22 } }, 0xFF };
OneBoneLink D_0023ABD8 = { { 62, 2, 73 }, 0xFF };
OneBoneLink D_0023ABDC = { { 64, 2, 75 }, 0xFF };
OneBoneLink D_0023ABE0 = { { 62, 2, 73 }, 0xFF };

/* Cindy's four attachment bones and the four bones that hang from them. */
s8 D_0023ABE8[8] = { 4, 5, 7, 8, 39, 40, 41, 42 };
s8 D_0023ABF0[8] = { 4, 5, 7, 8, 76, 77, 78, 79 };

/* Char_UpdateHeadLook adds up to 119 frames to the fixed wait. */
u32 D_0023ACC0 = 120;
u32 D_0023ACC4 = 30;
