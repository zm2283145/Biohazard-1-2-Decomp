/* FILE 1 ONLY | menus > in game > game_small_tables_f1.c */
/* GAME.BIN: small tables, points and strings of the gameplay program. */
#include "common.h"

void Cocoon_Hide();
void Crow_DiveLatchStep();
void Crow_DivePeckStep();
void Crow_PeckGrabbedPlayer();
void Effect_InitSpark();
void Effect_InitSpinningParticle();
void Effect_PlaceOnOwnerJoint();
void Effect_Release();
void Effect_ReleaseCopyB();
void Effect_ReleaseCopyC();
void Effect_UpdateDriftingFragment();
void Effect_UpdateParts();
void Effect_UpdateScatteredFragment();
void Enemy60_Move();
void Enemy60_RunStep();
void Enemy60_UnusedActionFour();
void Enemy60_UnusedActionThree();
void dispatch_linked_sequence_or_timed_fallback_by_secondary_byte();
void fade_linked_sequence_rgba();
void func_006CCBC0();
void func_006D0150();
void func_006D0360();
void func_006D1150();
void func_006D12F0();
void func_006D20F0();
void func_006D3320();
void func_006D3510();
void init_admitted_actor_state();
void initialize_linked_sequence_actor_flags_timers_and_saved_completion_state();
void tick_actor_6f18a0_primary_four();
void wait_for_actor_states_d7_d8_then_link_model_sequence_or_start_global_fallback();

extern char D_006DE7F0[];
extern char D_006DE830[];
extern char D_006DE870[];
extern char D_006DE8C0[];
extern char D_006DE910[];
extern char D_006DFC80[];
extern char D_006DFCD0[];
extern char D_006E02D0[];
extern char D_006E0310[];
extern char D_006E0350[];
extern char D_006E0390[];

/* Used by dispatch_five_linked_actor_visibility_sequence_states. */
void (*D_006D57B0[5])() = {
    initialize_linked_sequence_actor_flags_timers_and_saved_completion_state,
    wait_for_actor_states_d7_d8_then_link_model_sequence_or_start_global_fallback,
    dispatch_linked_sequence_or_timed_fallback_by_secondary_byte, fade_linked_sequence_rgba, Cocoon_Hide,
};

/* Used by func_0055F560. */
void (*jtbl_006D5BD8[3])() = {
    Effect_InitSpinningParticle, Effect_UpdateScatteredFragment, Effect_Release,
};

/* Used by Effect_RunSparkStep. */
void (*jtbl_006D5BE8[3])() = {
    Effect_InitSpark, Effect_UpdateDriftingFragment, Effect_ReleaseCopyB,
};

/* Used by integrate_slider_velocity, start_sliding. */
Vec3 D_006D5F38 = { 500.0f, 400.0f, 150.0f };

/* Used by Placement_CreateRoomEnemies. */
s32 D_006D6150[2] = {
    138412034, 2560,
};

s16 D_006D6510[24] = {
    500, 0, 0, 1000, 1700, 2000, 500, 1000, 2200, 3000, 500, 0, 0, 0, 0, 2000, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Used by Zone_StartReactionOnTouch. */
Vec3 D_006D77B8 = { 0.0f, 0.0f, -50.0f };

f32 D_006D77C8[2] = {
    0.0f, 50.0f,
};

/* Used by Effect_SpawnContactStyle. */
Vec3 D_006D7B18 = { 0.0f, 0.0f, -106.362f };

/* Used by Effect_SpawnThreeAtSpot. */
Vec3 D_006D7D98 = { 0.0f, 0.0f, 100.0f };

/* Used by Crow_Attack. */
void (*jtbl_006D7FE8[3])() = {
    Crow_DivePeckStep, Crow_DiveLatchStep, Crow_PeckGrabbedPlayer,
};

/* Used by Effect_RunOwnerEffectStep. */
void (*jtbl_006D81B8[3])() = {
    Effect_PlaceOnOwnerJoint, Effect_UpdateParts, Effect_ReleaseCopyC,
};

/* Used by Effect_PlaceOnOwnerJoint. */
Vec3 D_006D81C8 = { 0.0f, 0.0f, 15.0f };

f32 D_006DA9C0[4] = {
    0.0f, 0.0f, 0.0f, 50.0f,
};

/* Used by func_005DDFB0. */
s32 D_006DAE00[4] = {
    8, 5, 9, 6,
};

/* Used by AlphaHunter_RiseAndDropIn. */
Vec3 D_006DAF18 = { 0.0f, 0.0f, 10.0f };

f32 D_006DCFB0[4] = {
    0.0f, 0.0f, 0.0f, 200.0f,
};

/* Used by Char_HeldByZombie. */
s8 D_006DD1A0[24] = {
    6, 0, 1, 0, 1, 0, 1, -1, 6, 0, 1, 0, 1, 0, 1, -1, 6, 0, 1, 0, 1, 0, 1, -1,
};

/* Used by Char_BittenByPattern. */
s8 D_006DD1C0[24] = {
    6, 0, 1, 0, 1, 0, 1, -1, 6, 0, 1, 0, 1, 0, 1, -1, 6, 0, 1, 0, 1, 0, 1, -1,
};

/* Used by Scissortail_Init. */
void *D_006DE8A8[2] = {
    D_006DE7F0, D_006DE830,
};

/* Used by Scissortail_Init. */
void *D_006DE8B0[1] = {
    D_006DE870,
};

/* Used by Scissortail_Init. */
void *D_006DE960[2] = {
    D_006DE8C0, D_006DE8C0,
};

/* Used by Scissortail_Init. */
void *D_006DE968[1] = {
    D_006DE910,
};

/* Used by Zombie_Init. */
void *D_006DFD48[2] = {
    D_006DFC80, D_006DFCD0,
};

/* Used by Zombie_Init. */
void *D_006E0450[2] = {
    D_006E02D0, D_006E0310,
};

/* Used by Zombie_Init. */
void *D_006E0458[1] = {
    D_006E0350,
};

/* Used by Zombie_Init. */
void *D_006E045C[1] = {
    D_006E0390,
};

s16 D_006E5640[8] = {
    0, 1, 2, 3, 4, 3, 2, 1,
};

/* Used by Enemy_SetScenarioEventFlag. */
s8 D_006E57D0[16] = {
    -1, 0, -1, -1, -1, 1, -1, -1, -1, -1, -1, 2, -1, -1, -1, -1,
};

/* Used by Enemy_SetScenarioEventFlag. */
s8 D_006E57E0[12] = {
    64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75,
};

f32 D_006E7820[5] = {
    0.0f, 0.0f, 0.0f, 40.0f, 150.0f,
};

f32 D_006F4D90[10] = {
    145.0f, 30.0f, -8.0f, 0.3f, 0.0f, -8.0f, 0.3f, 0.0f, -8.0f, 0.3f,
};

/* Used by Enemy_SetUpFromSet. */
u8 D_006F7AE0[64] = {
    0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 8, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

f32 D_006FC0D0[4] = {
    0.0f, 0.0f, 0.0f, 18.0f,
};

/* Used by GiantBee_HoverNearPointStep, GiantBee_TurnTowardTarget. */
f32 D_006FC1E8[3] = {
    4504.0f, -3200.0f, 3526.0f,
};

u8 D_006FD4F8[11] = {
    80, 78, 80, 81, 82, 81, 80, 83, 84, 85, 255,
};

u8 D_006FD508[15] = {
    80, 81, 82, 81, 83, 84, 85, 86, 91, 89, 88, 87, 88, 89, 255,
};

u8 D_006FD518[9] = {
    80, 81, 82, 81, 80, 83, 84, 85, 255,
};

f32 D_00707B80 = 325.0f;

/* Used by tick_actor_6ffca0_saved_pose_primary. */
void (*D_00708460[6])() = {
    init_admitted_actor_state, Enemy60_Move, Enemy60_RunStep, Enemy60_UnusedActionThree,
    Enemy60_UnusedActionFour, func_006CCBC0,
};

/* Used by func_006CCD20, func_006CCDA0, func_006CCDE0 and others. */
u8 D_00708478[9] = {
    1, 0, 0, 0, 2, 0, 0, 0, 3,
};

/* Used by Thanatos_UpdateScripted. */
void (*D_00709210[8])() = {
    func_006D0150, func_006D0360, func_006D12F0, func_006D3320, func_006D3510, func_006D1150, func_006D20F0,
    tick_actor_6f18a0_primary_four,
};

char D_0070A8B8[] = "RESULTPOINT";

char D_0070A8C8[] = "EMPTY";

/* Used by ResultScreen_DrawPlayersDifficulty, ResultScreen_DrawPlayersPage. */
char D_0070AAE8[] = "%d";

/* Used by ResultScreen_DrawPlayersDifficulty, ResultScreen_DrawPlayersPage. */
char D_0070AB38[] = "ALIVE";

/* Used by ResultScreen_DrawStatsPage. */
char D_0070AB88[] = "%3d";

/* Used by RoomObj_LoadPlacements. */
char D_0070BE88[] = "r%03d.sto";

/* Used by RoomObj_LoadTypes. */
char D_0070BEC8[] = "obj%03d.dat";

/* Used by Talk_StartSpeech. */
char D_0070BF08[] = "\201i";

char D_0070D8B8[] = "SOUND SETTINGS";

char D_0070D8E8[] = "SCREEN ADJUST";

char D_0070D958[] = ":\214\210\222\350/\215U\214\202";

/* Used by format_selected_item_text. */
char D_0070DDE8[] = "\216g\227p\202\265\202\334\202\265\202\275";

/* Used by draw_file_text_page. */
char D_0070DDF8[] = "\201u%s\201v";

char D_0070DFA0[] = "\214\273\215\335\202\314\203Q\201[\203\200\217\363\213\265\202\360\203Z\201[\203u\202\265\202\304";

char D_0070DFC0[] = "\203^\203C\203g\203\213\211\346\226\312\202\311\226\337\202\350\202\334\202\267\202\251\201H\201@";
