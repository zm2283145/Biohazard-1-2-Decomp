/* FILE 2 ONLY | menus > in game > game_small_tables_f2.c */
/* GAME.BIN: small tables, points and strings of the gameplay program. */
#include "common.h"

/* A value and the frame it is reached on; frame -1 ends the list. */
typedef struct {
    f32 value;
    s32 frame;
} BoneKey;

s16 D_00718640[24] = {
    500, 0, 0, 1000, 1700, 2000, 500, 1000, 2200, 9000, 800, 0, 0, 0, 0, 2000, 0, 0, 0, 0, 0, 0, 0, 0,
};

f32 D_007196E8[2] = {
    0.0f, 50.0f,
};

/* Used by Job_RunClimb, Zone_StartInteractionForCharacter. */
Vec3 gZoneKind14Offset[2] = {
    { -45.0f, 0.0f, -50.0f },
    { -45.0f, 0.0f, -50.0f },
};

/* Used by Zone_StartInteractionForCharacter. */
Vec3 gZoneKind13Offset[2] = {
    { 0.0f, 0.0f, -50.0f },
    { 0.0f, 0.0f, -50.0f },
};

s16 D_007197F0[34] = {
    0, 0, 0, 0, 3, 160, 160, 160, 5, 0, 0, 0, 3, 160, 160, 160, 5, 0, 0, 0, 60, 60, 60, 60, 15, 60, 60, 60, 5,
    255, 255, 255, -1, 0,
};

BoneKey D_00719850[16] = {
    { 0.0f, 0 },
    { 0.0f, 98 },
    { -10.91987f, 182 },
    { 0.0f, -1 },
    { -2.000000e-06f, 0 },
    { -2.000000e-06f, 98 },
    { 27.26001f, 102 },
    { 75.97108f, 114 },
    { 93.83131f, 122 },
    { 101.4488f, 130 },
    { 99.45893f, 138 },
    { 94.75023f, 145 },
    { 77.96645f, 156 },
    { 45.56431f, 168 },
    { -21.16259f, 182 },
    { 0.0f, -1 },
};

/* Used by func_005B99B0. */
u8 D_0023A940[12] = {
    0, 6, 6, 8, 14, 11, 25, 11, 36, 8, 0, 0,
};

f32 D_0071C720 = -1.0f;

/* Used by func_005DDFB0. */
s32 D_0071CC40[4] = {
    8, 5, 9, 6,
};

f32 D_0071E140[4] = {
    0.0f, 0.0f, 0.0f, 30.0f,
};

s16 D_00726D70[8] = {
    0, 1, 2, 3, 4, 3, 2, 1,
};

f32 D_00735160[10] = {
    145.0f, 30.0f, -8.0f, 0.3f, 0.0f, -8.0f, 0.3f, 0.0f, -8.0f, 0.3f,
};

/* Used by Enemy_FollowPendingTargetF2, Enemy_SwitchTargetToAttacker. */
u8 D_00737A90[64] = {
    0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 5, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Used by GiantBee_HoverNearPointStep, GiantBee_TurnTowardTarget. */
f32 D_006FC1E8[3] = {
    4504.0f, -3200.0f, 3526.0f,
};

f32 D_0074C900[1] = {
    325.0f,
};

/* Used by func_006CCD20, func_006CCDA0, func_006CCDE0 and others. */
u8 D_00708478[9] = {
    1, 0, 0, 0, 2, 0, 0, 0, 3,
};

/* Used by Char_CheckPushAnswer, Char_CheckPushTogether, Char_CheckPushWhileHolding and others. */
char D_00752B58[] = " ";

/* Used by show_item_notice_lines, show_local_player_obtained_item_text. */
char D_00755088[] = "<I>";
