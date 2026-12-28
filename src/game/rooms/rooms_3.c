// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > rooms_3.c */
/* Rooms. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "model.h"

/* Where an actor is going along a route. */
typedef struct RouteCursor {
    u8 unk0[0x10];
    s16 unk10;          /* 0x10: the route point nearest to its position */
    s16 unk12;          /* 0x12: frames to wait */
    u8 unk14[2];
    s16 unk16;          /* 0x16 */
    u8 unk18;           /* 0x18 */
} RouteCursor;
s8 Route_FindNearestLinkPoint(f32 *pos, s8 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 to, s8 a, s8 b, s32 c);
void write_record2a_and_optionally_send(EnemySet *rec, u8 value);
extern s8 D_006D71B0[];
extern s8 D_006D71C0[];
void write_record_position_flag(EnemySet *rec, f32 *pos, u8 value);

/* An enemy set's work on its way between rooms. */
typedef struct {
    u8 unk0[0x10];
    s16 unk10;          /* 0x10: the route point it starts from */
    s16 unk12;          /* 0x12: frames to the next try */
    u8 unk14[2];
    s16 unk16;          /* 0x16: the route point it goes to */
    u8 unk18;           /* 0x18 */
} RouteEdgeWork;
extern u32 D_0048AD94[];
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, s8 *next);
s32 test_route_edge_bit_in_node_halfword_offset_six_candidate(u16 row, u8 bit);
s32 test_route_edge_bit_in_node_halfword_offset_zero_candidate(u16 row, u8 bit);
s16 read_record_type_route_wait_parameter_candidate(void *e);
s32 Enemy_SetScenarioEventFlag(s32 a, s32 b);
s8 Enemy_PickRoutePoint(f32 *pos, s8 to, s8 from);
void Npc_SendRouteArrivePacket(void *e, s32 to, s32 edge, s32 r);
s32 get_enemy_type_route_value(EnemySet *e);
void Switch_HoldCounter(u8 id, u8 edge, s32 value);
s32 choose_record_interaction_substate_or_prepare_route_relocation(void *a, void *b);
s32 func_005A1250(void);
s32 publish_fixed_scenario_spawn_xyz_when_record_gate_is_set(void *a, void *b);
s32 initialize_record_route_work_phase_from_flags_candidate(void *a, void *b);
s32 service_record_route_substates_waits_point_progress_and_pose_transitions(void *a, void *b);
s32 Record_AdvanceWorkTimer(void *a, void *b);
s32 publish_fixed_scenario_spawn_xyz_once_when_work_substate_zero(void *a, void *b);
s32 advance_record_route_work_phase_and_select_next_segment_candidate(void *a, void *b);
extern u8 *D_006D71F0[];
extern u32 gEventFlags[];
void EvFlag_PutAsOurs(s32 id, s32 on);

/* The room's switches (16 of 0x60 bytes at D_00470090 + 0x4730), each worked by a zone of
   kind 0 or 2 with its number. */
typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x01: (D_006ED780) */
    u8 unk2;
    u8 state;           /* 0x03: 2 running */
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06: its room model */
    u8 anim;            /* 0x07: D_006ED840 entry */
    u8 step;            /* 0x08: in the anim */
    u8 unk9;            /* 0x09 */
    u8 unkA;            /* 0x0A */
    u8 unkB;            /* 0x0B */
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E: in D_006ED8D0[unk9] */
    s16 ev;             /* 0x10: in D_006EDD70[unk9] (-1 done) */
    u8 unk12[0x20 - 0x12];
    Mat44 mtx;          /* 0x20 */
} RoomSwitch;

/* The zones' fields for switches (kinds 0 and 2). */
typedef struct {
    u8 unk0[0x30];
    u8 kind;            /* 0x30 */
    u8 unk31[0x40 - 0x31];
    s32 id;             /* 0x40 */
    u8 model2;          /* 0x44: (kind 2) */
    u8 unk45[3];
    s32 base2;          /* 0x48: (kind 2) D_0023A8F0 entry */
    u8 model0;          /* 0x4C: (kind 0) */
    u8 unk4D[0x54 - 0x4D];
    s32 base0;          /* 0x54: (kind 0) */
    u8 type2;           /* 0x58: (kind 2) */
    u8 unk59[0x60 - 0x59];
    u8 type0;           /* 0x60: (kind 0) */
    u8 unk61[0x71 - 0x61];
    u8 dir;             /* 0x71: (script op Scr_SetActorState) */
} SwitchZone;

#ifdef VERSION_F2
#define SWITCH(i) ((RoomSwitch *)(D_00470090 + (i) * 0x60 + 0x4F40))
#else
#ifdef VERSION_F2
#define SWITCH(i) ((RoomSwitch *)(D_00470090 + (i) * 0x60 + 0x4F40))
#else
#define SWITCH(i) ((RoomSwitch *)(D_00470090 + (i) * 0x60 + 0x4730))
#endif
#endif

/* The switches' keyframes (a value at a frame) and timed events. */
typedef struct {
    f32 v;
    s32 t;
} SwitchKey;

typedef struct {
    u16 a;
    s32 t;
} SwitchEv;

#define RPART(k) ((Mat44 *)(r + (k) * 0x40 + 0xB20))

/* The room's animated textures and such (D_00470090). */
extern u8 D_00470090[0x6D40];
extern u16 D_0048AFB4[][6];      /* (gRoomState column 2: the room's switches) */
extern u8 *D_006ED840[];        /* the switch animations */
extern u8 D_006ED780[][2];
extern SwitchKey *D_006ED8D0[];
extern SwitchEv *D_006EDD70[];
void *Zone_FindDoor(u8 id);
void set_door_slot_pose_from_first_key(RoomSwitch *e, u8 *anim);
void tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate(u8 i);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void request_position_sound_with_scenario_slot_byte_or_event_half_candidate(f32 *pos, u8 a, u16 b);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);

#ifdef VERSION_F2
typedef struct {
    f32 v;
    s32 t;
} RoomSwitchKeyF2;

typedef struct {
    u16 a;
    s32 t;
} RoomSwitchEvF2;
#else
typedef struct {
    f32 v;
    s32 t;
} RoomSwitchKeyF1;

typedef struct {
    u16 a;
    s32 t;
} RoomSwitchEvF1;
#endif

#ifdef VERSION_F2
u8 D_006ED780[64][2] = {
    { 1, 2 },
    { 1, 2 },
    { 0, 0 },
    { 0, 0 },
    { 1, 0 },
    { 1, 0 },
    { 1, 2 },
    { 1, 0 },
    { 1, 2 },
    { 1, 0 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 1, 2 },
    { 1, 2 },
    { 2, 2 },
    { 2, 2 },
    { 0, 0 },
    { 2, 2 },
    { 0, 0 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 1, 2 },
    { 1, 0 },
    { 2, 2 },
    { 2, 2 },
    { 0, 0 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 1, 0 },
    { 1, 0 },
    { 2, 2 },
    { 2, 2 },
    { 1, 2 },
    { 1, 1 },
    { 2, 2 },
    { 1, 1 },
    { 2, 2 },
    { 1, 1 },
    { 2, 2 },
    { 1, 1 },
    { 2, 2 },
    { 2, 2 },
    { 1, 0 },
    { 2, 2 },
    { 1, 0 },
    { 2, 2 },
    { 1, 0 },
    { 2, 2 },
    { 1, 0 },
    { 2, 2 },
    { 1, 0 },
    { 2, 2 },
    { 1, 0 },
    { 1, 2 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

u8 D_006ED800[64] = {
    17, 17, 17, 17, 10, 11, 17, 12, 17, 12, 10, 11,
    12, 17, 17, 10, 11, 17, 12, 17, 20, 21, 22, 23,
    24, 17, 27, 27, 27, 17, 21, 22, 23, 24, 12, 27,
    12, 27, 17, 17, 21, 17, 22, 17, 23, 17, 24, 21,
    17, 22, 17, 23, 17, 24, 17, 10, 17, 11, 17, 17,
    0, 0, 0, 0,
};

u8 *D_006ED840[40] = {
    (u8 *)0x249e58, (u8 *)0x249e60, (u8 *)0x249e68, (u8 *)0x249e6c, (u8 *)0x249e70, (u8 *)0x249e78, (u8 *)0x249e7c,
    (u8 *)0x249e80, (u8 *)0x249e88, (u8 *)0x249e90, (u8 *)0x249e98, (u8 *)0x249ea0, (u8 *)0x249ea8, (u8 *)0x249eb0,
    (u8 *)0x249eb8, (u8 *)0x249ec0, (u8 *)0x249ec8, (u8 *)0x249ecc, (u8 *)0x249ed0, (u8 *)0x249ed4, (u8 *)0x249ed8,
    (u8 *)0x249edc, (u8 *)0x249ee0, (u8 *)0x249ee8, (u8 *)0x249eec, (u8 *)0x249ef0, (u8 *)0x249ef4, (u8 *)0x249ef8,
    (u8 *)0x249efc, (u8 *)0x249f00, (u8 *)0x249f08, (u8 *)0x249f10, (u8 *)0x249f18, (u8 *)0x249f20, (u8 *)0x249f28,
    (u8 *)0x249f30, (u8 *)0x249f38, NULL, NULL, NULL,
};

RoomSwitchKeyF2 D_0072DB30[18] = {
    { 0.0f, 0 },
    { 0.00200399989f, 1 },
    { 0.0157570001f, 3 },
    { 0.0407610014f, 5 },
    { 0.0749230012f, 7 },
    { 0.138759002f, 10 },
    { 0.38518399f, 20 },
    { 0.881901979f, 37 },
    { 0.986126006f, 41 },
    { 1.05365503f, 44 },
    { 1.10939395f, 47 },
    { 1.22482204f, 55 },
    { 1.34275901f, 66 },
    { 1.54230201f, 93 },
    { 1.565207f, 99 },
    { 1.57079601f, 130 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072DBC0[10] = {
    { 9.2000002e-05f, 0 },
    { 0.418150008f, 15 },
    { 1.156371f, 47 },
    { 1.43790197f, 61 },
    { 1.45492399f, 62 },
    { 1.47850704f, 64 },
    { 1.492625f, 66 },
    { 1.56207001f, 101 },
    { 1.57079601f, 120 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072DC10[12] = {
    { -2.20000002e-05f, 0 },
    { 0.166099995f, 7 },
    { 1.06207597f, 39 },
    { 1.23509204f, 46 },
    { 1.34251404f, 51 },
    { 1.43289196f, 56 },
    { 1.49080098f, 60 },
    { 1.53416502f, 64 },
    { 1.55617201f, 67 },
    { 1.56840599f, 70 },
    { 1.57079601f, 160 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072DC70[12] = {
    { 0.0f, 0 },
    { 0.178394005f, 8 },
    { 1.04461598f, 41 },
    { 1.23090899f, 49 },
    { 1.35097599f, 55 },
    { 1.43456805f, 60 },
    { 1.50044096f, 65 },
    { 1.53864598f, 69 },
    { 1.56253898f, 73 },
    { 1.57079601f, 77 },
    { 1.57079601f, 100 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072DCD0[14] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { 0.00291600008f, 25 },
    { 0.0f, 38 },
    { 0.000711000001f, 51 },
    { 0.0087799998f, 60 },
    { 0.00823699962f, 62 },
    { -0.00216099992f, 70 },
    { -0.00181599997f, 72 },
    { 0.00865999982f, 81 },
    { 0.00827999972f, 83 },
    { 0.0f, 101 },
    { 0.0f, 102 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072DD40[14] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { -0.00291600008f, 25 },
    { 0.0f, 38 },
    { -0.000711000001f, 51 },
    { -0.0087799998f, 60 },
    { -0.00823699962f, 62 },
    { 0.00216099992f, 70 },
    { 0.00181599997f, 72 },
    { -0.00865999982f, 81 },
    { -0.00827999972f, 83 },
    { 0.0f, 101 },
    { 0.0f, 102 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072DDB0[18] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { -0.00899199955f, 25 },
    { 0.0f, 37 },
    { 0.0f, 42 },
    { 0.00787299965f, 47 },
    { 0.0156360008f, 51 },
    { 0.00738500012f, 55 },
    { 0.00844699983f, 61 },
    { 0.00935100019f, 64 },
    { 0.00329999998f, 67 },
    { 0.00329899997f, 71 },
    { 0.00929700024f, 76 },
    { 0.0126130003f, 81 },
    { 0.00723600015f, 85 },
    { 0.0f, 89 },
    { 0.0f, 90 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072DE40[22] = {
    { 0.0f, 0 },
    { 0.0f, 14 },
    { -0.00765000004f, 18 },
    { 0.00414399989f, 22 },
    { 0.00729800016f, 26 },
    { 0.00267699989f, 30 },
    { 0.00284199999f, 34 },
    { -0.000218999994f, 38 },
    { -0.000630000024f, 43 },
    { -0.00787299965f, 48 },
    { -0.0156360008f, 52 },
    { -0.00738500012f, 56 },
    { -0.00844699983f, 62 },
    { -0.00935100019f, 65 },
    { -0.00329999998f, 68 },
    { -0.00329899997f, 72 },
    { -0.00929700024f, 77 },
    { -0.0126130003f, 82 },
    { -0.00723600015f, 86 },
    { 0.0f, 90 },
    { 0.0f, 92 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072DEF0[18] = {
    { 1.57079601f, 0 },
    { 1.56353796f, 2 },
    { 1.54420197f, 4 },
    { 1.51335204f, 6 },
    { 1.47155201f, 8 },
    { 1.41936398f, 10 },
    { 1.35735297f, 12 },
    { 1.28608203f, 14 },
    { 1.20611501f, 16 },
    { 1.11801696f, 18 },
    { 1.022349f, 20 },
    { 0.919677019f, 22 },
    { 0.753767014f, 25 },
    { 0.575266004f, 28 },
    { 0.320968002f, 32 },
    { -0.0167549998f, 37 },
    { 0.0f, 40 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072DF80[28] = {
    { 1.57079601f, 0 },
    { 1.56442499f, 7 },
    { 1.54793894f, 11 },
    { 1.52511895f, 14 },
    { 1.49068606f, 17 },
    { 1.46010303f, 19 },
    { 1.42259395f, 21 },
    { 1.37745094f, 23 },
    { 1.32396901f, 25 },
    { 1.26144099f, 27 },
    { 1.18916094f, 29 },
    { 1.10642195f, 31 },
    { 1.012519f, 33 },
    { 0.906744003f, 35 },
    { 0.84918499f, 36 },
    { 0.788392007f, 37 },
    { 0.724278986f, 38 },
    { 0.656755984f, 39 },
    { 0.585735977f, 40 },
    { 0.511129975f, 41 },
    { 0.43284899f, 42 },
    { 0.350807011f, 43 },
    { 0.264912993f, 44 },
    { 0.175080001f, 45 },
    { 0.081220001f, 46 },
    { -0.0167549998f, 47 },
    { 0.0f, 50 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072E060[12] = {
    { 1.57079601f, 0 },
    { 1.56353796f, 2 },
    { 1.54420197f, 4 },
    { 1.51335204f, 6 },
    { 1.47155201f, 8 },
    { 1.41936398f, 10 },
    { 1.35735297f, 12 },
    { 1.28608203f, 14 },
    { 1.20611501f, 16 },
    { 1.11801696f, 18 },
    { 1.022349f, 20 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072E0C0[8] = {
    { 0.97101301f, 0 },
    { 0.919677019f, 1 },
    { 0.753767014f, 4 },
    { 0.575266004f, 7 },
    { 0.320968002f, 11 },
    { -0.0167549998f, 16 },
    { 0.0f, 19 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072E100[14] = {
    { 1.57079601f, 0 },
    { 1.56442499f, 7 },
    { 1.54793894f, 11 },
    { 1.52511895f, 14 },
    { 1.49068606f, 17 },
    { 1.46010303f, 19 },
    { 1.42259395f, 21 },
    { 1.37745094f, 23 },
    { 1.32396901f, 25 },
    { 1.26144099f, 27 },
    { 1.18916094f, 29 },
    { 1.10642195f, 31 },
    { 1.012519f, 33 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072E170[16] = {
    { 0.959631503f, 0 },
    { 0.906744003f, 1 },
    { 0.84918499f, 2 },
    { 0.788392007f, 3 },
    { 0.724278986f, 4 },
    { 0.656755984f, 5 },
    { 0.585735977f, 6 },
    { 0.511129975f, 7 },
    { 0.43284899f, 8 },
    { 0.350807011f, 9 },
    { 0.264912993f, 10 },
    { 0.175080001f, 11 },
    { 0.081220001f, 12 },
    { -0.0167549998f, 13 },
    { 0.0f, 16 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072E1F0[4] = {
    { 1.57079601f, 0 },
    { 1.57079601f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E210[4] = {
    { 1.57079601f, 0 },
    { 1.57079601f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E230[4] = {
    { 1.57079601f, 0 },
    { 1.57079601f, 180 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E250[4] = {
    { 1.57079601f, 0 },
    { 1.57079601f, 180 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E270[4] = {
    { 0.0f, 0 },
    { 0.0f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E290[20] = {
    { 0.0f, 0 },
    { 0.00421300018f, 2 },
    { 0.0164899994f, 4 },
    { 0.036293f, 6 },
    { 0.0630789995f, 8 },
    { 0.115170002f, 11 },
    { 0.179932997f, 14 },
    { 0.25554499f, 17 },
    { 0.370081007f, 21 },
    { 1.03201795f, 41 },
    { 1.151981f, 45 },
    { 1.23285103f, 48 },
    { 1.30388999f, 51 },
    { 1.36327302f, 54 },
    { 1.42616796f, 58 },
    { 1.47486901f, 62 },
    { 1.51854801f, 67 },
    { 1.57079601f, 74 },
    { 1.57079601f, 180 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072E330[8] = {
    { 0.00167599996f, 0 },
    { 1.01854098f, 34 },
    { 1.32250094f, 49 },
    { 1.55471206f, 76 },
    { 1.57079601f, 82 },
    { 1.57079601f, 136 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E370[14] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { 0.00291600008f, 25 },
    { 0.0f, 38 },
    { 0.000711000001f, 51 },
    { 0.0087799998f, 60 },
    { 0.00823699962f, 62 },
    { -0.00216099992f, 70 },
    { -0.00181599997f, 72 },
    { 0.00865999982f, 81 },
    { 0.00827999972f, 83 },
    { 0.0f, 101 },
    { 0.0f, 102 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072E3E0[14] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { -0.00291600008f, 25 },
    { 0.0f, 38 },
    { -0.000711000001f, 51 },
    { -0.0087799998f, 60 },
    { -0.00823699962f, 62 },
    { 0.00216099992f, 70 },
    { 0.00181599997f, 72 },
    { -0.00865999982f, 81 },
    { -0.00827999972f, 83 },
    { 0.0f, 101 },
    { 0.0f, 102 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072E450[18] = {
    { 0.0f, 0 },
    { 0.00679200003f, 3 },
    { 0.0264539998f, 6 },
    { 0.0579130016f, 9 },
    { 0.100096002f, 12 },
    { 0.171169996f, 16 },
    { 0.256861001f, 20 },
    { 0.407243997f, 26 },
    { 1.10887098f, 50 },
    { 1.26640296f, 56 },
    { 1.35844898f, 60 },
    { 1.43714905f, 64 },
    { 1.48588705f, 67 },
    { 1.52461398f, 70 },
    { 1.55226004f, 73 },
    { 1.56775105f, 76 },
    { 1.57079601f, 178 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072E4E0[12] = {
    { 0.0f, 0 },
    { 0.203982994f, 10 },
    { 1.06115603f, 46 },
    { 1.24851596f, 55 },
    { 1.37189603f, 62 },
    { 1.45769894f, 68 },
    { 1.51260197f, 73 },
    { 1.550367f, 78 },
    { 1.56695199f, 82 },
    { 1.57079601f, 134 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E540[18] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { -0.00899199955f, 25 },
    { 0.0f, 37 },
    { 0.0f, 42 },
    { 0.00787299965f, 47 },
    { 0.0156360008f, 51 },
    { 0.00738500012f, 55 },
    { 0.00844699983f, 61 },
    { 0.00935100019f, 64 },
    { 0.00329999998f, 67 },
    { 0.00329899997f, 71 },
    { 0.00929700024f, 76 },
    { 0.0126130003f, 81 },
    { 0.00723600015f, 85 },
    { 0.0f, 89 },
    { 0.0f, 90 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072E5D0[22] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { -0.00765000004f, 17 },
    { 0.00414399989f, 21 },
    { 0.00729800016f, 25 },
    { 0.00267699989f, 29 },
    { 0.00284199999f, 33 },
    { -0.000218999994f, 37 },
    { -0.000630000024f, 42 },
    { -0.00787299965f, 47 },
    { -0.0156360008f, 51 },
    { -0.00738500012f, 55 },
    { -0.00844699983f, 61 },
    { -0.00935100019f, 64 },
    { -0.00329999998f, 67 },
    { -0.00329899997f, 71 },
    { -0.00929700024f, 76 },
    { -0.0126130003f, 81 },
    { -0.00723600015f, 85 },
    { 0.0f, 89 },
    { 0.0f, 90 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072E680[10] = {
    { 0.0f, 0 },
    { 0.0349069983f, 10 },
    { 0.174532995f, 35 },
    { 0.401425987f, 48 },
    { 0.64577198f, 56 },
    { 0.977383971f, 65 },
    { 1.22172999f, 89 },
    { 1.396263f, 115 },
    { 1.57079601f, 154 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072E6D0[16] = {
    { 0.0f, 0 },
    { 0.0f, 2 },
    { 0.0f, 4 },
    { 0.0698129982f, 10 },
    { 0.0872659981f, 13 },
    { 0.174532995f, 21 },
    { 0.366519004f, 29 },
    { 0.453785986f, 36 },
    { 0.593411982f, 43 },
    { 0.907571018f, 51 },
    { 1.22172999f, 60 },
    { 1.396263f, 78 },
    { 1.57079601f, 100 },
    { 1.57079601f, 120 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E750[4] = {
    { 0.0f, 0 },
    { 200.0f, 60 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E770[4] = {
    { 200.0f, 0 },
    { 0.0f, 60 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E790[4] = {
    { 200.0f, 0 },
    { 200.0f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E7B0[4] = {
    { 200.0f, 0 },
    { 200.0f, 210 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E7D0[4] = {
    { 200.0f, 0 },
    { 0.0f, 70 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E7F0[4] = {
    { 200.0f, 0 },
    { 200.0f, 360 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E810[4] = {
    { 0.0f, 0 },
    { -100.0f, 60 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E830[4] = {
    { -100.0f, 0 },
    { 0.0f, 60 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E850[4] = {
    { -100.0f, 0 },
    { -100.0f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E870[4] = {
    { -100.0f, 0 },
    { -100.0f, 180 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E890[4] = {
    { -100.0f, 0 },
    { 0.0f, 70 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E8B0[4] = {
    { -100.0f, 0 },
    { -100.0f, 360 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E8D0[28] = {
    { 0.0f, 0 },
    { 0.0f, 75 },
    { 0.418000013f, 84 },
    { 1.67217398f, 108 },
    { 10.4527302f, 118 },
    { 19.6008492f, 125 },
    { 29.9687309f, 131 },
    { 37.3390388f, 140 },
    { 38.3221512f, 150 },
    { 39.966259f, 159 },
    { 41.5448608f, 167 },
    { 44.1337013f, 174 },
    { 55.3086205f, 183 },
    { 85.9288635f, 195 },
    { 108.7397f, 203 },
    { 124.742104f, 210 },
    { 131.797104f, 217 },
    { 140.581802f, 224 },
    { 155.039902f, 231 },
    { 173.772003f, 238 },
    { 187.4991f, 245 },
    { 203.0f, 262 },
    { 200.0f, 270 },
    { 201.5f, 277 },
    { 200.0f, 283 },
    { 200.0f, 320 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072E9B0[20] = {
    { 200.0f, 0 },
    { 200.0f, 78 },
    { 195.116699f, 89 },
    { 163.547699f, 104 },
    { 137.490601f, 111 },
    { 122.544601f, 118 },
    { 106.4095f, 137 },
    { 105.225899f, 150 },
    { 86.9410629f, 162 },
    { 68.5763321f, 168 },
    { 47.5930405f, 174 },
    { 0.0f, 195 },
    { 2.57334495f, 202 },
    { 0.0f, 209 },
    { 0.690007985f, 216 },
    { 0.0f, 223 },
    { 0.181648001f, 231 },
    { 0.0f, 239 },
    { 0.0f, 270 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072EA50[4] = {
    { 200.0f, 0 },
    { 200.0f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072EA70[6] = {
    { 0.0f, 0 },
    { 0.139625996f, 2 },
    { -0.139625996f, 4 },
    { 0.0f, 6 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072EAA0[6] = {
    { 0.0f, 0 },
    { 5.04363298f, 2 },
    { -5.04363298f, 4 },
    { 0.0f, 6 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072EAD0[6] = {
    { 0.0f, 0 },
    { 0.0698129982f, 2 },
    { -0.0698129982f, 4 },
    { 0.0f, 6 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072EB00[6] = {
    { 0.0f, 0 },
    { 2.52181649f, 2 },
    { -2.52181649f, 4 },
    { 0.0f, 6 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072EB30[10] = {
    { 0.0f, 0 },
    { 0.139625996f, 4 },
    { 0.0f, 8 },
    { 0.069581002f, 31 },
    { 0.230720997f, 52 },
    { 0.338885009f, 61 },
    { 0.412856013f, 65 },
    { 0.512826025f, 69 },
    { 0.668659985f, 74 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072EB80[12] = {
    { 0.706193268f, 0 },
    { 0.931393027f, 6 },
    { 1.96652997f, 30 },
    { 2.19307399f, 36 },
    { 2.35329509f, 41 },
    { 2.45752501f, 45 },
    { 2.6238451f, 54 },
    { 2.73562193f, 63 },
    { 2.78602409f, 71 },
    { 2.79252696f, 75 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072EBE0[12] = {
    { 0.0f, 0 },
    { 0.139625996f, 4 },
    { 0.0f, 8 },
    { 0.0263960008f, 23 },
    { 0.107290998f, 40 },
    { 0.235507995f, 56 },
    { 0.354532987f, 67 },
    { 0.413886994f, 71 },
    { 0.5079f, 76 },
    { 0.666710019f, 83 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072EC40[10] = {
    { 0.691934645f, 0 },
    { 1.14597797f, 18 },
    { 1.27695f, 24 },
    { 1.38346696f, 30 },
    { 1.46814203f, 36 },
    { 1.52086997f, 41 },
    { 1.55552399f, 46 },
    { 1.56906199f, 50 },
    { 1.57079601f, 52 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072EC90[4] = {
    { 2.76704502f, 0 },
    { 2.76704502f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072ECB0[4] = {
    { 1.57079601f, 0 },
    { 1.57079601f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072ECD0[12] = {
    { 2.79252696f, 0 },
    { 2.77617598f, 5 },
    { 2.72777009f, 10 },
    { 2.64827991f, 15 },
    { 2.53867698f, 20 },
    { 2.39993095f, 25 },
    { 2.19633508f, 31 },
    { 1.95385003f, 37 },
    { 1.67415297f, 43 },
    { 1.358922f, 49 },
    { 0.948478997f, 56 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072ED30[4] = {
    { 1.01331639f, 0 },
    { 0.494616985f, 6 },
    { 0.0f, 13 },
    { 0.0f, -1 },
};

RoomSwitchKeyF2 D_0072ED50[18] = {
    { 1.57079601f, 0 },
    { 1.56096399f, 9 },
    { 1.53514898f, 15 },
    { 1.50468397f, 19 },
    { 1.46085f, 23 },
    { 1.41777396f, 26 },
    { 1.36484301f, 29 },
    { 1.30105698f, 32 },
    { 1.22541499f, 35 },
    { 1.136917f, 38 },
    { 1.07028198f, 40 },
    { 0.997192025f, 42 },
    { 0.917349994f, 44 },
    { 0.830461025f, 46 },
    { 0.736227989f, 48 },
    { 0.634353995f, 50 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072EDE0[8] = {
    { 0.579448462f, 0 },
    { 0.524542987f, 1 },
    { 0.406497985f, 3 },
    { 0.279924005f, 5 },
    { 0.144522995f, 7 },
    { 0.0f, 9 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072EE20[4] = {
    { 2.76704502f, 0 },
    { 2.76704502f, 360 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF2 D_0072EE40[4] = {
    { 1.57079601f, 0 },
    { 1.57079601f, 360 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

SwitchKey *D_006ED8D0[240] = {
    (SwitchKey *)D_0072DB30, (SwitchKey *)D_0072DC10, (SwitchKey *)D_0072E290, (SwitchKey *)D_0072E450,
    (SwitchKey *)D_0072DBC0, (SwitchKey *)D_0072DC70, (SwitchKey *)D_0072E330, (SwitchKey *)D_0072E4E0,
    (SwitchKey *)D_0072DCD0, (SwitchKey *)D_0072DDB0, (SwitchKey *)D_0072E370, (SwitchKey *)D_0072E540,
    (SwitchKey *)D_0072DD40, (SwitchKey *)D_0072DE40, (SwitchKey *)D_0072E3E0, (SwitchKey *)D_0072E5D0,
    (SwitchKey *)D_0072DEF0, (SwitchKey *)D_0072DEF0, (SwitchKey *)D_0072DEF0, (SwitchKey *)D_0072DEF0,
    (SwitchKey *)D_0072DF80, (SwitchKey *)D_0072DF80, (SwitchKey *)D_0072DF80, (SwitchKey *)D_0072DF80,
    (SwitchKey *)D_0072E750, (SwitchKey *)D_0072E750, (SwitchKey *)D_0072E750, (SwitchKey *)D_0072E750,
    (SwitchKey *)D_0072E770, (SwitchKey *)D_0072E770, (SwitchKey *)D_0072E770, (SwitchKey *)D_0072E770,
    (SwitchKey *)D_0072E8D0, (SwitchKey *)D_0072E8D0, (SwitchKey *)D_0072E8D0, (SwitchKey *)D_0072E8D0,
    (SwitchKey *)D_0072E9B0, (SwitchKey *)D_0072E9B0, (SwitchKey *)D_0072E9B0, (SwitchKey *)D_0072E9B0,
    (SwitchKey *)D_0072E1F0, (SwitchKey *)D_0072E1F0, (SwitchKey *)D_0072E1F0, (SwitchKey *)D_0072E1F0,
    (SwitchKey *)D_0072E210, (SwitchKey *)D_0072E210, (SwitchKey *)D_0072E210, (SwitchKey *)D_0072E210,
    (SwitchKey *)D_0072E790, (SwitchKey *)D_0072E790, (SwitchKey *)D_0072E790, (SwitchKey *)D_0072E790,
    (SwitchKey *)D_0072E680, (SwitchKey *)D_0072E680, (SwitchKey *)D_0072E680, (SwitchKey *)D_0072E680,
    (SwitchKey *)D_0072E6D0, (SwitchKey *)D_0072E6D0, (SwitchKey *)D_0072E6D0, (SwitchKey *)D_0072E6D0,
    (SwitchKey *)D_0072E230, (SwitchKey *)D_0072E230, (SwitchKey *)D_0072E230, (SwitchKey *)D_0072E230,
    (SwitchKey *)D_0072E250, (SwitchKey *)D_0072E250, (SwitchKey *)D_0072E250, (SwitchKey *)D_0072E250,
    (SwitchKey *)D_0072E270, (SwitchKey *)D_0072E270, (SwitchKey *)D_0072E270, (SwitchKey *)D_0072E270,
    (SwitchKey *)D_0072E7B0, (SwitchKey *)D_0072E7B0, (SwitchKey *)D_0072E7B0, (SwitchKey *)D_0072E7B0,
    (SwitchKey *)D_0072EA70, (SwitchKey *)D_0072EA70, (SwitchKey *)D_0072EAD0, (SwitchKey *)D_0072EAD0,
    (SwitchKey *)D_0072EA50, (SwitchKey *)D_0072EA50, (SwitchKey *)D_0072EA50, (SwitchKey *)D_0072EA50,
    (SwitchKey *)D_0072EC90, (SwitchKey *)D_0072EC90, (SwitchKey *)D_0072EC90, (SwitchKey *)D_0072EC90,
    (SwitchKey *)D_0072EC90, (SwitchKey *)D_0072EC90, (SwitchKey *)D_0072EC90, (SwitchKey *)D_0072EC90,
    (SwitchKey *)D_0072ECB0, (SwitchKey *)D_0072ECB0, (SwitchKey *)D_0072ECB0, (SwitchKey *)D_0072ECB0,
    (SwitchKey *)D_0072ECB0, (SwitchKey *)D_0072ECB0, (SwitchKey *)D_0072ECB0, (SwitchKey *)D_0072ECB0,
    (SwitchKey *)D_0072E810, (SwitchKey *)D_0072E810, (SwitchKey *)D_0072E810, (SwitchKey *)D_0072E810,
    (SwitchKey *)D_0072E830, (SwitchKey *)D_0072E830, (SwitchKey *)D_0072E830, (SwitchKey *)D_0072E830,
    (SwitchKey *)D_0072E850, (SwitchKey *)D_0072E850, (SwitchKey *)D_0072E850, (SwitchKey *)D_0072E850,
    (SwitchKey *)D_0072E870, (SwitchKey *)D_0072E870, (SwitchKey *)D_0072E870, (SwitchKey *)D_0072E870,
    (SwitchKey *)D_0072EAA0, (SwitchKey *)D_0072EAA0, (SwitchKey *)D_0072EB00, (SwitchKey *)D_0072EB00,
    (SwitchKey *)D_0072EE20, (SwitchKey *)D_0072EE20, (SwitchKey *)D_0072EE20, (SwitchKey *)D_0072EE20,
    (SwitchKey *)D_0072EE20, (SwitchKey *)D_0072EE20, (SwitchKey *)D_0072EE20, (SwitchKey *)D_0072EE20,
    (SwitchKey *)D_0072EE40, (SwitchKey *)D_0072EE40, (SwitchKey *)D_0072EE40, (SwitchKey *)D_0072EE40,
    (SwitchKey *)D_0072EE40, (SwitchKey *)D_0072EE40, (SwitchKey *)D_0072EE40, (SwitchKey *)D_0072EE40,
    (SwitchKey *)D_0072E7D0, (SwitchKey *)D_0072E7D0, (SwitchKey *)D_0072E7D0, (SwitchKey *)D_0072E7D0,
    (SwitchKey *)D_0072E890, (SwitchKey *)D_0072E890, (SwitchKey *)D_0072E890, (SwitchKey *)D_0072E890,
    (SwitchKey *)D_0072E7F0, (SwitchKey *)D_0072E7F0, (SwitchKey *)D_0072E7F0, (SwitchKey *)D_0072E7F0,
    (SwitchKey *)D_0072E8B0, (SwitchKey *)D_0072E8B0, (SwitchKey *)D_0072E8B0, (SwitchKey *)D_0072E8B0,
    (SwitchKey *)D_0072DB30, (SwitchKey *)D_0072DC10, (SwitchKey *)D_0072E290, (SwitchKey *)D_0072E450,
    (SwitchKey *)D_0072EB30, (SwitchKey *)D_0072EB30, (SwitchKey *)D_0072EB30, (SwitchKey *)D_0072EB30,
    (SwitchKey *)D_0072EB80, (SwitchKey *)D_0072EB80, (SwitchKey *)D_0072EB80, (SwitchKey *)D_0072EB80,
    (SwitchKey *)D_0072EB30, (SwitchKey *)D_0072EB30, (SwitchKey *)D_0072EB30, (SwitchKey *)D_0072EB30,
    (SwitchKey *)D_0072EB80, (SwitchKey *)D_0072EB80, (SwitchKey *)D_0072EB80, (SwitchKey *)D_0072EB80,
    (SwitchKey *)D_0072EBE0, (SwitchKey *)D_0072EBE0, (SwitchKey *)D_0072EBE0, (SwitchKey *)D_0072EBE0,
    (SwitchKey *)D_0072EC40, (SwitchKey *)D_0072EC40, (SwitchKey *)D_0072EC40, (SwitchKey *)D_0072EC40,
    (SwitchKey *)D_0072EBE0, (SwitchKey *)D_0072EBE0, (SwitchKey *)D_0072EBE0, (SwitchKey *)D_0072EBE0,
    (SwitchKey *)D_0072EC40, (SwitchKey *)D_0072EC40, (SwitchKey *)D_0072EC40, (SwitchKey *)D_0072EC40,
    (SwitchKey *)D_0072ECD0, (SwitchKey *)D_0072ECD0, (SwitchKey *)D_0072ECD0, (SwitchKey *)D_0072ECD0,
    (SwitchKey *)D_0072ED30, (SwitchKey *)D_0072ED30, (SwitchKey *)D_0072ED30, (SwitchKey *)D_0072ED30,
    (SwitchKey *)D_0072ECD0, (SwitchKey *)D_0072ECD0, (SwitchKey *)D_0072ECD0, (SwitchKey *)D_0072ECD0,
    (SwitchKey *)D_0072ED30, (SwitchKey *)D_0072ED30, (SwitchKey *)D_0072ED30, (SwitchKey *)D_0072ED30,
    (SwitchKey *)D_0072ED50, (SwitchKey *)D_0072ED50, (SwitchKey *)D_0072ED50, (SwitchKey *)D_0072ED50,
    (SwitchKey *)D_0072EDE0, (SwitchKey *)D_0072EDE0, (SwitchKey *)D_0072EDE0, (SwitchKey *)D_0072EDE0,
    (SwitchKey *)D_0072ED50, (SwitchKey *)D_0072ED50, (SwitchKey *)D_0072ED50, (SwitchKey *)D_0072ED50,
    (SwitchKey *)D_0072EDE0, (SwitchKey *)D_0072EDE0, (SwitchKey *)D_0072EDE0, (SwitchKey *)D_0072EDE0,
    (SwitchKey *)D_0072E060, (SwitchKey *)D_0072E060, (SwitchKey *)D_0072E060, (SwitchKey *)D_0072E060,
    (SwitchKey *)D_0072E0C0, (SwitchKey *)D_0072E0C0, (SwitchKey *)D_0072E0C0, (SwitchKey *)D_0072E0C0,
    (SwitchKey *)D_0072E100, (SwitchKey *)D_0072E100, (SwitchKey *)D_0072E100, (SwitchKey *)D_0072E100,
    (SwitchKey *)D_0072E170, (SwitchKey *)D_0072E170, (SwitchKey *)D_0072E170, (SwitchKey *)D_0072E170,
    (SwitchKey *)D_0072DBC0, (SwitchKey *)D_0072DC70, (SwitchKey *)D_0072E330, (SwitchKey *)D_0072E4E0,
};

RoomSwitchEvF2 D_0072F380[2] = {
    { 0, 2 },
    { 0, -1 },
};

RoomSwitchEvF2 D_0072F390[2] = {
    { 2, 0 },
    { 0, -1 },
};

RoomSwitchEvF2 D_0072F3A0[3] = {
    { 7, 0 },
    { 1, 40 },
    { 0, -1 },
};

RoomSwitchEvF2 D_0072F3C0[3] = {
    { 7, 0 },
    { 1, 50 },
    { 0, -1 },
};

RoomSwitchEvF2 D_0072F3E0[2] = {
    { 4, 0 },
    { 0, -1 },
};

RoomSwitchEvF2 D_0072F3F0[2] = {
    { 6, 0 },
    { 0, -1 },
};

RoomSwitchEvF2 D_0072F400[2] = {
    { 1, 0 },
    { 0, -1 },
};

RoomSwitchEvF2 D_0072F410[2] = {
    { 7, 0 },
    { 0, -1 },
};

RoomSwitchEvF2 D_0072F420[2] = {
    { 1, 19 },
    { 0, -1 },
};

RoomSwitchEvF2 D_0072F430[2] = {
    { 7, 0 },
    { 0, -1 },
};

RoomSwitchEvF2 D_0072F440[2] = {
    { 1, 16 },
    { 0, -1 },
};

RoomSwitchEvF2 D_0072F450[2] = {
    { 1, 13 },
    { 0, -1 },
};

RoomSwitchEvF2 D_0072F460[2] = {
    { 1, 9 },
    { 0, -1 },
};

SwitchEv *D_006EDD70[240] = {
    (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380,
    (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380,
    (SwitchEv *)D_0072F390, (SwitchEv *)D_0072F390, (SwitchEv *)D_0072F390, (SwitchEv *)D_0072F390,
    (SwitchEv *)D_0072F390, (SwitchEv *)D_0072F390, (SwitchEv *)D_0072F390, (SwitchEv *)D_0072F390,
    (SwitchEv *)D_0072F3A0, (SwitchEv *)D_0072F3A0, (SwitchEv *)D_0072F3A0, (SwitchEv *)D_0072F3A0,
    (SwitchEv *)D_0072F3C0, (SwitchEv *)D_0072F3C0, (SwitchEv *)D_0072F3C0, (SwitchEv *)D_0072F3C0,
    (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380,
    (SwitchEv *)D_0072F400, (SwitchEv *)D_0072F400, (SwitchEv *)D_0072F400, (SwitchEv *)D_0072F400, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380,
    (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, (SwitchEv *)D_0072F3E0,
    (SwitchEv *)D_0072F3E0, (SwitchEv *)D_0072F3E0, (SwitchEv *)D_0072F3E0, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, (SwitchEv *)D_0072F380,
    (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F400,
    (SwitchEv *)D_0072F400, (SwitchEv *)D_0072F400, (SwitchEv *)D_0072F400, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, (SwitchEv *)D_0072F3E0, (SwitchEv *)D_0072F3E0, (SwitchEv *)D_0072F3E0, (SwitchEv *)D_0072F3E0, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, (SwitchEv *)D_0072F400,
    (SwitchEv *)D_0072F400, (SwitchEv *)D_0072F400, (SwitchEv *)D_0072F400, (SwitchEv *)D_0072F400,
    (SwitchEv *)D_0072F400, (SwitchEv *)D_0072F400, (SwitchEv *)D_0072F400, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380,
    (SwitchEv *)D_0072F3F0, (SwitchEv *)D_0072F3F0, (SwitchEv *)D_0072F3F0, (SwitchEv *)D_0072F3F0, NULL, NULL, NULL,
    NULL, (SwitchEv *)D_0072F3F0, (SwitchEv *)D_0072F3F0, (SwitchEv *)D_0072F3F0, (SwitchEv *)D_0072F3F0, NULL, NULL,
    NULL, NULL, (SwitchEv *)D_0072F3F0, (SwitchEv *)D_0072F3F0, (SwitchEv *)D_0072F3F0, (SwitchEv *)D_0072F3F0, NULL,
    NULL, NULL, NULL, (SwitchEv *)D_0072F3F0, (SwitchEv *)D_0072F3F0, (SwitchEv *)D_0072F3F0, (SwitchEv *)D_0072F3F0,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, (SwitchEv *)D_0072F450, (SwitchEv *)D_0072F450,
    (SwitchEv *)D_0072F450, (SwitchEv *)D_0072F450, NULL, NULL, NULL, NULL, (SwitchEv *)D_0072F450,
    (SwitchEv *)D_0072F450, (SwitchEv *)D_0072F450, (SwitchEv *)D_0072F450, NULL, NULL, NULL, NULL,
    (SwitchEv *)D_0072F460, (SwitchEv *)D_0072F460, (SwitchEv *)D_0072F460, (SwitchEv *)D_0072F460, NULL, NULL, NULL,
    NULL, (SwitchEv *)D_0072F460, (SwitchEv *)D_0072F460, (SwitchEv *)D_0072F460, (SwitchEv *)D_0072F460,
    (SwitchEv *)D_0072F410, (SwitchEv *)D_0072F410, (SwitchEv *)D_0072F410, (SwitchEv *)D_0072F410,
    (SwitchEv *)D_0072F420, (SwitchEv *)D_0072F420, (SwitchEv *)D_0072F420, (SwitchEv *)D_0072F420,
    (SwitchEv *)D_0072F430, (SwitchEv *)D_0072F430, (SwitchEv *)D_0072F430, (SwitchEv *)D_0072F430,
    (SwitchEv *)D_0072F440, (SwitchEv *)D_0072F440, (SwitchEv *)D_0072F440, (SwitchEv *)D_0072F440,
    (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380, (SwitchEv *)D_0072F380,
};
#else
s8 D_006D71B0[16] = {
    -1, 2, 5, -1, -1, 11, -1, -1, -1, -1, -1, 13,
    -1, 14, -1, -1,
};

s8 D_006D71C0[16] = {
    -1, -1, 1, -1, -1, 2, -1, -1, -1, -1, -1, 5,
    -1, 11, 13, -1,
};

u32 D_006D71D0[4] = {
    0x02010009U, 0x06050403U, 0x00000706U, 0x00000000U,
};

u32 D_006D71E0[4] = {
    0x02010008U, 0x03030302U, 0x00000004U, 0x00000000U,
};

u8 *D_006D71F0[16] = {
    NULL, (u8 *)0x23a8b0, (u8 *)0x23a8b8, NULL, NULL, (u8 *)D_006D71D0, NULL, NULL, NULL, NULL, NULL,
    (u8 *)D_006D71E0, NULL, (u8 *)0x23a8c0, NULL, NULL,
};

RoomSwitchKeyF1 D_006EC230[18] = {
    { 0.0f, 0 },
    { 0.00200399989f, 1 },
    { 0.0157570001f, 3 },
    { 0.0407610014f, 5 },
    { 0.0749230012f, 7 },
    { 0.138759002f, 10 },
    { 0.38518399f, 20 },
    { 0.881901979f, 37 },
    { 0.986126006f, 41 },
    { 1.05365503f, 44 },
    { 1.10939395f, 47 },
    { 1.22482204f, 55 },
    { 1.34275901f, 66 },
    { 1.54230201f, 93 },
    { 1.565207f, 99 },
    { 1.57079601f, 130 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006EC2C0[10] = {
    { 9.2000002e-05f, 0 },
    { 0.418150008f, 15 },
    { 1.156371f, 47 },
    { 1.43790197f, 61 },
    { 1.45492399f, 62 },
    { 1.47850704f, 64 },
    { 1.492625f, 66 },
    { 1.56207001f, 101 },
    { 1.57079601f, 120 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC310[12] = {
    { -2.20000002e-05f, 0 },
    { 0.166099995f, 7 },
    { 1.06207597f, 39 },
    { 1.23509204f, 46 },
    { 1.34251404f, 51 },
    { 1.43289196f, 56 },
    { 1.49080098f, 60 },
    { 1.53416502f, 64 },
    { 1.55617201f, 67 },
    { 1.56840599f, 70 },
    { 1.57079601f, 160 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC370[12] = {
    { 0.0f, 0 },
    { 0.178394005f, 8 },
    { 1.04461598f, 41 },
    { 1.23090899f, 49 },
    { 1.35097599f, 55 },
    { 1.43456805f, 60 },
    { 1.50044096f, 65 },
    { 1.53864598f, 69 },
    { 1.56253898f, 73 },
    { 1.57079601f, 77 },
    { 1.57079601f, 100 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC3D0[14] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { 0.00291600008f, 25 },
    { 0.0f, 38 },
    { 0.000711000001f, 51 },
    { 0.0087799998f, 60 },
    { 0.00823699962f, 62 },
    { -0.00216099992f, 70 },
    { -0.00181599997f, 72 },
    { 0.00865999982f, 81 },
    { 0.00827999972f, 83 },
    { 0.0f, 101 },
    { 0.0f, 102 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC440[14] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { -0.00291600008f, 25 },
    { 0.0f, 38 },
    { -0.000711000001f, 51 },
    { -0.0087799998f, 60 },
    { -0.00823699962f, 62 },
    { 0.00216099992f, 70 },
    { 0.00181599997f, 72 },
    { -0.00865999982f, 81 },
    { -0.00827999972f, 83 },
    { 0.0f, 101 },
    { 0.0f, 102 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC4B0[18] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { -0.00899199955f, 25 },
    { 0.0f, 37 },
    { 0.0f, 42 },
    { 0.00787299965f, 47 },
    { 0.0156360008f, 51 },
    { 0.00738500012f, 55 },
    { 0.00844699983f, 61 },
    { 0.00935100019f, 64 },
    { 0.00329999998f, 67 },
    { 0.00329899997f, 71 },
    { 0.00929700024f, 76 },
    { 0.0126130003f, 81 },
    { 0.00723600015f, 85 },
    { 0.0f, 89 },
    { 0.0f, 90 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC540[22] = {
    { 0.0f, 0 },
    { 0.0f, 14 },
    { -0.00765000004f, 18 },
    { 0.00414399989f, 22 },
    { 0.00729800016f, 26 },
    { 0.00267699989f, 30 },
    { 0.00284199999f, 34 },
    { -0.000218999994f, 38 },
    { -0.000630000024f, 43 },
    { -0.00787299965f, 48 },
    { -0.0156360008f, 52 },
    { -0.00738500012f, 56 },
    { -0.00844699983f, 62 },
    { -0.00935100019f, 65 },
    { -0.00329999998f, 68 },
    { -0.00329899997f, 72 },
    { -0.00929700024f, 77 },
    { -0.0126130003f, 82 },
    { -0.00723600015f, 86 },
    { 0.0f, 90 },
    { 0.0f, 92 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC5F0[18] = {
    { 1.57079601f, 0 },
    { 1.56353796f, 2 },
    { 1.54420197f, 4 },
    { 1.51335204f, 6 },
    { 1.47155201f, 8 },
    { 1.41936398f, 10 },
    { 1.35735297f, 12 },
    { 1.28608203f, 14 },
    { 1.20611501f, 16 },
    { 1.11801696f, 18 },
    { 1.022349f, 20 },
    { 0.919677019f, 22 },
    { 0.753767014f, 25 },
    { 0.575266004f, 28 },
    { 0.320968002f, 32 },
    { -0.0167549998f, 37 },
    { 0.0f, 40 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC680[28] = {
    { 1.57079601f, 0 },
    { 1.56442499f, 7 },
    { 1.54793894f, 11 },
    { 1.52511895f, 14 },
    { 1.49068606f, 17 },
    { 1.46010303f, 19 },
    { 1.42259395f, 21 },
    { 1.37745094f, 23 },
    { 1.32396901f, 25 },
    { 1.26144099f, 27 },
    { 1.18916094f, 29 },
    { 1.10642195f, 31 },
    { 1.012519f, 33 },
    { 0.906744003f, 35 },
    { 0.84918499f, 36 },
    { 0.788392007f, 37 },
    { 0.724278986f, 38 },
    { 0.656755984f, 39 },
    { 0.585735977f, 40 },
    { 0.511129975f, 41 },
    { 0.43284899f, 42 },
    { 0.350807011f, 43 },
    { 0.264912993f, 44 },
    { 0.175080001f, 45 },
    { 0.081220001f, 46 },
    { -0.0167549998f, 47 },
    { 0.0f, 50 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC760[12] = {
    { 1.57079601f, 0 },
    { 1.56353796f, 2 },
    { 1.54420197f, 4 },
    { 1.51335204f, 6 },
    { 1.47155201f, 8 },
    { 1.41936398f, 10 },
    { 1.35735297f, 12 },
    { 1.28608203f, 14 },
    { 1.20611501f, 16 },
    { 1.11801696f, 18 },
    { 1.022349f, 20 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC7C0[8] = {
    { 0.97101301f, 0 },
    { 0.919677019f, 1 },
    { 0.753767014f, 4 },
    { 0.575266004f, 7 },
    { 0.320968002f, 11 },
    { -0.0167549998f, 16 },
    { 0.0f, 19 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC800[14] = {
    { 1.57079601f, 0 },
    { 1.56442499f, 7 },
    { 1.54793894f, 11 },
    { 1.52511895f, 14 },
    { 1.49068606f, 17 },
    { 1.46010303f, 19 },
    { 1.42259395f, 21 },
    { 1.37745094f, 23 },
    { 1.32396901f, 25 },
    { 1.26144099f, 27 },
    { 1.18916094f, 29 },
    { 1.10642195f, 31 },
    { 1.012519f, 33 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC870[16] = {
    { 0.959631503f, 0 },
    { 0.906744003f, 1 },
    { 0.84918499f, 2 },
    { 0.788392007f, 3 },
    { 0.724278986f, 4 },
    { 0.656755984f, 5 },
    { 0.585735977f, 6 },
    { 0.511129975f, 7 },
    { 0.43284899f, 8 },
    { 0.350807011f, 9 },
    { 0.264912993f, 10 },
    { 0.175080001f, 11 },
    { 0.081220001f, 12 },
    { -0.0167549998f, 13 },
    { 0.0f, 16 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006EC8F0[4] = {
    { 1.57079601f, 0 },
    { 1.57079601f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006EC910[4] = {
    { 1.57079601f, 0 },
    { 1.57079601f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006EC930[4] = {
    { 1.57079601f, 0 },
    { 1.57079601f, 180 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006EC950[4] = {
    { 1.57079601f, 0 },
    { 1.57079601f, 180 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006EC970[4] = {
    { 0.0f, 0 },
    { 0.0f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006EC990[18] = {
    { 0.0f, 0 },
    { 0.00200399989f, 1 },
    { 0.0157570001f, 3 },
    { 0.0407610014f, 5 },
    { 0.0749230012f, 7 },
    { 0.138759002f, 10 },
    { 0.38518399f, 20 },
    { 0.881901979f, 37 },
    { 0.986126006f, 41 },
    { 1.05365503f, 44 },
    { 1.10939395f, 47 },
    { 1.22482204f, 55 },
    { 1.34275901f, 66 },
    { 1.54230201f, 93 },
    { 1.565207f, 99 },
    { 1.57079601f, 130 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ECA20[12] = {
    { -2.20000002e-05f, 0 },
    { 0.166099995f, 7 },
    { 1.06207597f, 39 },
    { 1.23509204f, 46 },
    { 1.34251404f, 51 },
    { 1.43289196f, 56 },
    { 1.49080098f, 60 },
    { 1.53416502f, 64 },
    { 1.55617201f, 67 },
    { 1.56840599f, 70 },
    { 1.57079601f, 160 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ECA80[20] = {
    { 0.0f, 0 },
    { 0.00421300018f, 2 },
    { 0.0164899994f, 4 },
    { 0.036293f, 6 },
    { 0.0630789995f, 8 },
    { 0.115170002f, 11 },
    { 0.179932997f, 14 },
    { 0.25554499f, 17 },
    { 0.370081007f, 21 },
    { 1.03201795f, 41 },
    { 1.151981f, 45 },
    { 1.23285103f, 48 },
    { 1.30388999f, 51 },
    { 1.36327302f, 54 },
    { 1.42616796f, 58 },
    { 1.47486901f, 62 },
    { 1.51854801f, 67 },
    { 1.57079601f, 74 },
    { 1.57079601f, 180 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ECB20[8] = {
    { 0.00167599996f, 0 },
    { 1.01854098f, 34 },
    { 1.32250094f, 49 },
    { 1.55471206f, 76 },
    { 1.57079601f, 82 },
    { 1.57079601f, 136 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ECB60[14] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { 0.00291600008f, 25 },
    { 0.0f, 38 },
    { 0.000711000001f, 51 },
    { 0.0087799998f, 60 },
    { 0.00823699962f, 62 },
    { -0.00216099992f, 70 },
    { -0.00181599997f, 72 },
    { 0.00865999982f, 81 },
    { 0.00827999972f, 83 },
    { 0.0f, 101 },
    { 0.0f, 102 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ECBD0[14] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { -0.00291600008f, 25 },
    { 0.0f, 38 },
    { -0.000711000001f, 51 },
    { -0.0087799998f, 60 },
    { -0.00823699962f, 62 },
    { 0.00216099992f, 70 },
    { 0.00181599997f, 72 },
    { -0.00865999982f, 81 },
    { -0.00827999972f, 83 },
    { 0.0f, 101 },
    { 0.0f, 102 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ECC40[18] = {
    { 0.0f, 0 },
    { 0.00679200003f, 3 },
    { 0.0264539998f, 6 },
    { 0.0579130016f, 9 },
    { 0.100096002f, 12 },
    { 0.171169996f, 16 },
    { 0.256861001f, 20 },
    { 0.407243997f, 26 },
    { 1.10887098f, 50 },
    { 1.26640296f, 56 },
    { 1.35844898f, 60 },
    { 1.43714905f, 64 },
    { 1.48588705f, 67 },
    { 1.52461398f, 70 },
    { 1.55226004f, 73 },
    { 1.56775105f, 76 },
    { 1.57079601f, 178 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ECCD0[12] = {
    { 0.0f, 0 },
    { 0.203982994f, 10 },
    { 1.06115603f, 46 },
    { 1.24851596f, 55 },
    { 1.37189603f, 62 },
    { 1.45769894f, 68 },
    { 1.51260197f, 73 },
    { 1.550367f, 78 },
    { 1.56695199f, 82 },
    { 1.57079601f, 134 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ECD30[18] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { -0.00899199955f, 25 },
    { 0.0f, 37 },
    { 0.0f, 42 },
    { 0.00787299965f, 47 },
    { 0.0156360008f, 51 },
    { 0.00738500012f, 55 },
    { 0.00844699983f, 61 },
    { 0.00935100019f, 64 },
    { 0.00329999998f, 67 },
    { 0.00329899997f, 71 },
    { 0.00929700024f, 76 },
    { 0.0126130003f, 81 },
    { 0.00723600015f, 85 },
    { 0.0f, 89 },
    { 0.0f, 90 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ECDC0[22] = {
    { 0.0f, 0 },
    { 0.0f, 13 },
    { -0.00765000004f, 17 },
    { 0.00414399989f, 21 },
    { 0.00729800016f, 25 },
    { 0.00267699989f, 29 },
    { 0.00284199999f, 33 },
    { -0.000218999994f, 37 },
    { -0.000630000024f, 42 },
    { -0.00787299965f, 47 },
    { -0.0156360008f, 51 },
    { -0.00738500012f, 55 },
    { -0.00844699983f, 61 },
    { -0.00935100019f, 64 },
    { -0.00329999998f, 67 },
    { -0.00329899997f, 71 },
    { -0.00929700024f, 76 },
    { -0.0126130003f, 81 },
    { -0.00723600015f, 85 },
    { 0.0f, 89 },
    { 0.0f, 90 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ECE70[20] = {
    { 0.0f, 0 },
    { 0.00421300018f, 2 },
    { 0.0164899994f, 4 },
    { 0.036293f, 6 },
    { 0.0630789995f, 8 },
    { 0.115170002f, 11 },
    { 0.179932997f, 14 },
    { 0.25554499f, 17 },
    { 0.370081007f, 21 },
    { 1.03201795f, 41 },
    { 1.151981f, 45 },
    { 1.23285103f, 48 },
    { 1.30388999f, 51 },
    { 1.36327302f, 54 },
    { 1.42616796f, 58 },
    { 1.47486901f, 62 },
    { 1.51854801f, 67 },
    { 1.57079601f, 74 },
    { 1.57079601f, 180 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ECF10[18] = {
    { 0.0f, 0 },
    { 0.00679200003f, 3 },
    { 0.0264539998f, 6 },
    { 0.0579130016f, 9 },
    { 0.100096002f, 12 },
    { 0.171169996f, 16 },
    { 0.256861001f, 20 },
    { 0.407243997f, 26 },
    { 1.10887098f, 50 },
    { 1.26640296f, 56 },
    { 1.35844898f, 60 },
    { 1.43714905f, 64 },
    { 1.48588705f, 67 },
    { 1.52461398f, 70 },
    { 1.55226004f, 73 },
    { 1.56775105f, 76 },
    { 1.57079601f, 178 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ECFA0[10] = {
    { 0.0f, 0 },
    { 0.0349069983f, 10 },
    { 0.174532995f, 35 },
    { 0.401425987f, 48 },
    { 0.64577198f, 56 },
    { 0.977383971f, 65 },
    { 1.22172999f, 89 },
    { 1.396263f, 115 },
    { 1.57079601f, 154 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ECFF0[16] = {
    { 0.0f, 0 },
    { 0.0f, 2 },
    { 0.0f, 4 },
    { 0.0698129982f, 10 },
    { 0.0872659981f, 13 },
    { 0.174532995f, 21 },
    { 0.366519004f, 29 },
    { 0.453785986f, 36 },
    { 0.593411982f, 43 },
    { 0.907571018f, 51 },
    { 1.22172999f, 60 },
    { 1.396263f, 78 },
    { 1.57079601f, 100 },
    { 1.57079601f, 120 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED070[4] = {
    { 0.0f, 0 },
    { 200.0f, 60 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED090[4] = {
    { 200.0f, 0 },
    { 0.0f, 60 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED0B0[4] = {
    { 200.0f, 0 },
    { 200.0f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED0D0[4] = {
    { 200.0f, 0 },
    { 200.0f, 210 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED0F0[4] = {
    { 200.0f, 0 },
    { 0.0f, 70 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED110[4] = {
    { 200.0f, 0 },
    { 200.0f, 360 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED130[4] = {
    { 0.0f, 0 },
    { -100.0f, 60 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED150[4] = {
    { -100.0f, 0 },
    { 0.0f, 60 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED170[4] = {
    { -100.0f, 0 },
    { -100.0f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED190[4] = {
    { -100.0f, 0 },
    { -100.0f, 180 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED1B0[4] = {
    { -100.0f, 0 },
    { 0.0f, 70 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED1D0[4] = {
    { -100.0f, 0 },
    { -100.0f, 360 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED1F0[28] = {
    { 0.0f, 0 },
    { 0.0f, 75 },
    { 0.418000013f, 84 },
    { 1.67217398f, 108 },
    { 10.4527302f, 118 },
    { 19.6008492f, 125 },
    { 29.9687309f, 131 },
    { 37.3390388f, 140 },
    { 38.3221512f, 150 },
    { 39.966259f, 159 },
    { 41.5448608f, 167 },
    { 44.1337013f, 174 },
    { 55.3086205f, 183 },
    { 85.9288635f, 195 },
    { 108.7397f, 203 },
    { 124.742104f, 210 },
    { 131.797104f, 217 },
    { 140.581802f, 224 },
    { 155.039902f, 231 },
    { 173.772003f, 238 },
    { 187.4991f, 245 },
    { 203.0f, 262 },
    { 200.0f, 270 },
    { 201.5f, 277 },
    { 200.0f, 283 },
    { 200.0f, 320 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED2D0[20] = {
    { 200.0f, 0 },
    { 200.0f, 78 },
    { 195.116699f, 89 },
    { 163.547699f, 104 },
    { 137.490601f, 111 },
    { 122.544601f, 118 },
    { 106.4095f, 137 },
    { 105.225899f, 150 },
    { 86.9410629f, 162 },
    { 68.5763321f, 168 },
    { 47.5930405f, 174 },
    { 0.0f, 195 },
    { 2.57334495f, 202 },
    { 0.0f, 209 },
    { 0.690007985f, 216 },
    { 0.0f, 223 },
    { 0.181648001f, 231 },
    { 0.0f, 239 },
    { 0.0f, 270 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ED370[4] = {
    { 200.0f, 0 },
    { 200.0f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED390[6] = {
    { 0.0f, 0 },
    { 0.139625996f, 2 },
    { -0.139625996f, 4 },
    { 0.0f, 6 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED3C0[6] = {
    { 0.0f, 0 },
    { 5.04363298f, 2 },
    { -5.04363298f, 4 },
    { 0.0f, 6 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED3F0[6] = {
    { 0.0f, 0 },
    { 0.0698129982f, 2 },
    { -0.0698129982f, 4 },
    { 0.0f, 6 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED420[6] = {
    { 0.0f, 0 },
    { 2.52181649f, 2 },
    { -2.52181649f, 4 },
    { 0.0f, 6 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED450[10] = {
    { 0.0f, 0 },
    { 0.139625996f, 4 },
    { 0.0f, 8 },
    { 0.069581002f, 31 },
    { 0.230720997f, 52 },
    { 0.338885009f, 61 },
    { 0.412856013f, 65 },
    { 0.512826025f, 69 },
    { 0.668659985f, 74 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ED4A0[12] = {
    { 0.706193268f, 0 },
    { 0.931393027f, 6 },
    { 1.96652997f, 30 },
    { 2.19307399f, 36 },
    { 2.35329509f, 41 },
    { 2.45752501f, 45 },
    { 2.6238451f, 54 },
    { 2.73562193f, 63 },
    { 2.78602409f, 71 },
    { 2.79252696f, 75 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED500[12] = {
    { 0.0f, 0 },
    { 0.139625996f, 4 },
    { 0.0f, 8 },
    { 0.0263960008f, 23 },
    { 0.107290998f, 40 },
    { 0.235507995f, 56 },
    { 0.354532987f, 67 },
    { 0.413886994f, 71 },
    { 0.5079f, 76 },
    { 0.666710019f, 83 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED560[10] = {
    { 0.691934645f, 0 },
    { 1.14597797f, 18 },
    { 1.27695f, 24 },
    { 1.38346696f, 30 },
    { 1.46814203f, 36 },
    { 1.52086997f, 41 },
    { 1.55552399f, 46 },
    { 1.56906199f, 50 },
    { 1.57079601f, 52 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ED5B0[4] = {
    { 2.76704502f, 0 },
    { 2.76704502f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED5D0[4] = {
    { 1.57079601f, 0 },
    { 1.57079601f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED5F0[12] = {
    { 2.79252696f, 0 },
    { 2.77617598f, 5 },
    { 2.72777009f, 10 },
    { 2.64827991f, 15 },
    { 2.53867698f, 20 },
    { 2.39993095f, 25 },
    { 2.19633508f, 31 },
    { 1.95385003f, 37 },
    { 1.67415297f, 43 },
    { 1.358922f, 49 },
    { 0.948478997f, 56 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ED650[4] = {
    { 1.01331639f, 0 },
    { 0.494616985f, 6 },
    { 0.0f, 13 },
    { 0.0f, -1 },
};

RoomSwitchKeyF1 D_006ED670[18] = {
    { 1.57079601f, 0 },
    { 1.56096399f, 9 },
    { 1.53514898f, 15 },
    { 1.50468397f, 19 },
    { 1.46085f, 23 },
    { 1.41777396f, 26 },
    { 1.36484301f, 29 },
    { 1.30105698f, 32 },
    { 1.22541499f, 35 },
    { 1.136917f, 38 },
    { 1.07028198f, 40 },
    { 0.997192025f, 42 },
    { 0.917349994f, 44 },
    { 0.830461025f, 46 },
    { 0.736227989f, 48 },
    { 0.634353995f, 50 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED700[8] = {
    { 0.579448462f, 0 },
    { 0.524542987f, 1 },
    { 0.406497985f, 3 },
    { 0.279924005f, 5 },
    { 0.144522995f, 7 },
    { 0.0f, 9 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED740[4] = {
    { 2.76704502f, 0 },
    { 2.76704502f, 360 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

RoomSwitchKeyF1 D_006ED760[4] = {
    { 1.57079601f, 0 },
    { 1.57079601f, 360 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

u8 D_006ED780[64][2] = {
    { 1, 2 },
    { 1, 2 },
    { 0, 0 },
    { 0, 0 },
    { 1, 0 },
    { 1, 0 },
    { 1, 2 },
    { 1, 0 },
    { 1, 2 },
    { 1, 0 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 1, 2 },
    { 1, 2 },
    { 2, 2 },
    { 2, 2 },
    { 0, 0 },
    { 2, 2 },
    { 0, 0 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 1, 2 },
    { 1, 0 },
    { 2, 2 },
    { 2, 2 },
    { 0, 0 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 1, 0 },
    { 1, 0 },
    { 2, 2 },
    { 2, 2 },
    { 1, 2 },
    { 1, 1 },
    { 2, 2 },
    { 1, 1 },
    { 2, 2 },
    { 1, 1 },
    { 2, 2 },
    { 1, 1 },
    { 2, 2 },
    { 2, 2 },
    { 1, 0 },
    { 2, 2 },
    { 1, 0 },
    { 2, 2 },
    { 1, 0 },
    { 2, 2 },
    { 1, 0 },
    { 2, 2 },
    { 1, 0 },
    { 2, 2 },
    { 1, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

u8 D_006ED800[64] = {
    17, 17, 17, 17, 10, 11, 17, 12, 17, 12, 10, 11,
    12, 17, 17, 10, 11, 17, 12, 17, 20, 21, 22, 23,
    24, 17, 27, 27, 27, 17, 21, 22, 23, 24, 12, 27,
    12, 27, 17, 17, 21, 17, 22, 17, 23, 17, 24, 21,
    17, 22, 17, 23, 17, 24, 17, 10, 17, 11, 17, 0,
    0, 0, 0, 0,
};

u8 *D_006ED840[36] = {
    (u8 *)0x23ae90, (u8 *)0x23ae98, (u8 *)0x23aea0, (u8 *)0x23aea4, (u8 *)0x23aea8, (u8 *)0x23aeb0, (u8 *)0x23aeb4,
    (u8 *)0x23aeb8, (u8 *)0x23aec0, (u8 *)0x23aec8, (u8 *)0x23aed0, (u8 *)0x23aed8, (u8 *)0x23aee0, (u8 *)0x23aee8,
    (u8 *)0x23aef0, (u8 *)0x23aef8, (u8 *)0x23af00, (u8 *)0x23af04, (u8 *)0x23af08, (u8 *)0x23af0c, (u8 *)0x23af10,
    (u8 *)0x23af14, (u8 *)0x23af18, (u8 *)0x23af20, (u8 *)0x23af24, (u8 *)0x23af28, (u8 *)0x23af2c, (u8 *)0x23af30,
    (u8 *)0x23af34, (u8 *)0x23af38, (u8 *)0x23af40, (u8 *)0x23af48, (u8 *)0x23af50, (u8 *)0x23af58, (u8 *)0x23af60,
    (u8 *)0x23af68,
};

SwitchKey *D_006ED8D0[236] = {
    (SwitchKey *)D_006EC230, (SwitchKey *)D_006EC310, (SwitchKey *)D_006ECA80, (SwitchKey *)D_006ECC40,
    (SwitchKey *)D_006EC2C0, (SwitchKey *)D_006EC370, (SwitchKey *)D_006ECB20, (SwitchKey *)D_006ECCD0,
    (SwitchKey *)D_006EC3D0, (SwitchKey *)D_006EC4B0, (SwitchKey *)D_006ECB60, (SwitchKey *)D_006ECD30,
    (SwitchKey *)D_006EC440, (SwitchKey *)D_006EC540, (SwitchKey *)D_006ECBD0, (SwitchKey *)D_006ECDC0,
    (SwitchKey *)D_006EC5F0, (SwitchKey *)D_006EC5F0, (SwitchKey *)D_006EC5F0, (SwitchKey *)D_006EC5F0,
    (SwitchKey *)D_006EC680, (SwitchKey *)D_006EC680, (SwitchKey *)D_006EC680, (SwitchKey *)D_006EC680,
    (SwitchKey *)D_006ED070, (SwitchKey *)D_006ED070, (SwitchKey *)D_006ED070, (SwitchKey *)D_006ED070,
    (SwitchKey *)D_006ED090, (SwitchKey *)D_006ED090, (SwitchKey *)D_006ED090, (SwitchKey *)D_006ED090,
    (SwitchKey *)D_006ED1F0, (SwitchKey *)D_006ED1F0, (SwitchKey *)D_006ED1F0, (SwitchKey *)D_006ED1F0,
    (SwitchKey *)D_006ED2D0, (SwitchKey *)D_006ED2D0, (SwitchKey *)D_006ED2D0, (SwitchKey *)D_006ED2D0,
    (SwitchKey *)D_006EC8F0, (SwitchKey *)D_006EC8F0, (SwitchKey *)D_006EC8F0, (SwitchKey *)D_006EC8F0,
    (SwitchKey *)D_006EC910, (SwitchKey *)D_006EC910, (SwitchKey *)D_006EC910, (SwitchKey *)D_006EC910,
    (SwitchKey *)D_006ED0B0, (SwitchKey *)D_006ED0B0, (SwitchKey *)D_006ED0B0, (SwitchKey *)D_006ED0B0,
    (SwitchKey *)D_006ECFA0, (SwitchKey *)D_006ECFA0, (SwitchKey *)D_006ECFA0, (SwitchKey *)D_006ECFA0,
    (SwitchKey *)D_006ECFF0, (SwitchKey *)D_006ECFF0, (SwitchKey *)D_006ECFF0, (SwitchKey *)D_006ECFF0,
    (SwitchKey *)D_006EC930, (SwitchKey *)D_006EC930, (SwitchKey *)D_006EC930, (SwitchKey *)D_006EC930,
    (SwitchKey *)D_006EC950, (SwitchKey *)D_006EC950, (SwitchKey *)D_006EC950, (SwitchKey *)D_006EC950,
    (SwitchKey *)D_006EC970, (SwitchKey *)D_006EC970, (SwitchKey *)D_006EC970, (SwitchKey *)D_006EC970,
    (SwitchKey *)D_006ED0D0, (SwitchKey *)D_006ED0D0, (SwitchKey *)D_006ED0D0, (SwitchKey *)D_006ED0D0,
    (SwitchKey *)D_006ED390, (SwitchKey *)D_006ED390, (SwitchKey *)D_006ED3F0, (SwitchKey *)D_006ED3F0,
    (SwitchKey *)D_006ED370, (SwitchKey *)D_006ED370, (SwitchKey *)D_006ED370, (SwitchKey *)D_006ED370,
    (SwitchKey *)D_006ED5B0, (SwitchKey *)D_006ED5B0, (SwitchKey *)D_006ED5B0, (SwitchKey *)D_006ED5B0,
    (SwitchKey *)D_006ED5B0, (SwitchKey *)D_006ED5B0, (SwitchKey *)D_006ED5B0, (SwitchKey *)D_006ED5B0,
    (SwitchKey *)D_006ED5D0, (SwitchKey *)D_006ED5D0, (SwitchKey *)D_006ED5D0, (SwitchKey *)D_006ED5D0,
    (SwitchKey *)D_006ED5D0, (SwitchKey *)D_006ED5D0, (SwitchKey *)D_006ED5D0, (SwitchKey *)D_006ED5D0,
    (SwitchKey *)D_006ED130, (SwitchKey *)D_006ED130, (SwitchKey *)D_006ED130, (SwitchKey *)D_006ED130,
    (SwitchKey *)D_006ED150, (SwitchKey *)D_006ED150, (SwitchKey *)D_006ED150, (SwitchKey *)D_006ED150,
    (SwitchKey *)D_006ED170, (SwitchKey *)D_006ED170, (SwitchKey *)D_006ED170, (SwitchKey *)D_006ED170,
    (SwitchKey *)D_006ED190, (SwitchKey *)D_006ED190, (SwitchKey *)D_006ED190, (SwitchKey *)D_006ED190,
    (SwitchKey *)D_006ED3C0, (SwitchKey *)D_006ED3C0, (SwitchKey *)D_006ED420, (SwitchKey *)D_006ED420,
    (SwitchKey *)D_006ED740, (SwitchKey *)D_006ED740, (SwitchKey *)D_006ED740, (SwitchKey *)D_006ED740,
    (SwitchKey *)D_006ED740, (SwitchKey *)D_006ED740, (SwitchKey *)D_006ED740, (SwitchKey *)D_006ED740,
    (SwitchKey *)D_006ED760, (SwitchKey *)D_006ED760, (SwitchKey *)D_006ED760, (SwitchKey *)D_006ED760,
    (SwitchKey *)D_006ED760, (SwitchKey *)D_006ED760, (SwitchKey *)D_006ED760, (SwitchKey *)D_006ED760,
    (SwitchKey *)D_006ED0F0, (SwitchKey *)D_006ED0F0, (SwitchKey *)D_006ED0F0, (SwitchKey *)D_006ED0F0,
    (SwitchKey *)D_006ED1B0, (SwitchKey *)D_006ED1B0, (SwitchKey *)D_006ED1B0, (SwitchKey *)D_006ED1B0,
    (SwitchKey *)D_006ED110, (SwitchKey *)D_006ED110, (SwitchKey *)D_006ED110, (SwitchKey *)D_006ED110,
    (SwitchKey *)D_006ED1D0, (SwitchKey *)D_006ED1D0, (SwitchKey *)D_006ED1D0, (SwitchKey *)D_006ED1D0,
    (SwitchKey *)D_006EC990, (SwitchKey *)D_006ECA20, (SwitchKey *)D_006ECE70, (SwitchKey *)D_006ECF10,
    (SwitchKey *)D_006ED450, (SwitchKey *)D_006ED450, (SwitchKey *)D_006ED450, (SwitchKey *)D_006ED450,
    (SwitchKey *)D_006ED4A0, (SwitchKey *)D_006ED4A0, (SwitchKey *)D_006ED4A0, (SwitchKey *)D_006ED4A0,
    (SwitchKey *)D_006ED450, (SwitchKey *)D_006ED450, (SwitchKey *)D_006ED450, (SwitchKey *)D_006ED450,
    (SwitchKey *)D_006ED4A0, (SwitchKey *)D_006ED4A0, (SwitchKey *)D_006ED4A0, (SwitchKey *)D_006ED4A0,
    (SwitchKey *)D_006ED500, (SwitchKey *)D_006ED500, (SwitchKey *)D_006ED500, (SwitchKey *)D_006ED500,
    (SwitchKey *)D_006ED560, (SwitchKey *)D_006ED560, (SwitchKey *)D_006ED560, (SwitchKey *)D_006ED560,
    (SwitchKey *)D_006ED500, (SwitchKey *)D_006ED500, (SwitchKey *)D_006ED500, (SwitchKey *)D_006ED500,
    (SwitchKey *)D_006ED560, (SwitchKey *)D_006ED560, (SwitchKey *)D_006ED560, (SwitchKey *)D_006ED560,
    (SwitchKey *)D_006ED5F0, (SwitchKey *)D_006ED5F0, (SwitchKey *)D_006ED5F0, (SwitchKey *)D_006ED5F0,
    (SwitchKey *)D_006ED650, (SwitchKey *)D_006ED650, (SwitchKey *)D_006ED650, (SwitchKey *)D_006ED650,
    (SwitchKey *)D_006ED5F0, (SwitchKey *)D_006ED5F0, (SwitchKey *)D_006ED5F0, (SwitchKey *)D_006ED5F0,
    (SwitchKey *)D_006ED650, (SwitchKey *)D_006ED650, (SwitchKey *)D_006ED650, (SwitchKey *)D_006ED650,
    (SwitchKey *)D_006ED670, (SwitchKey *)D_006ED670, (SwitchKey *)D_006ED670, (SwitchKey *)D_006ED670,
    (SwitchKey *)D_006ED700, (SwitchKey *)D_006ED700, (SwitchKey *)D_006ED700, (SwitchKey *)D_006ED700,
    (SwitchKey *)D_006ED670, (SwitchKey *)D_006ED670, (SwitchKey *)D_006ED670, (SwitchKey *)D_006ED670,
    (SwitchKey *)D_006ED700, (SwitchKey *)D_006ED700, (SwitchKey *)D_006ED700, (SwitchKey *)D_006ED700,
    (SwitchKey *)D_006EC760, (SwitchKey *)D_006EC760, (SwitchKey *)D_006EC760, (SwitchKey *)D_006EC760,
    (SwitchKey *)D_006EC7C0, (SwitchKey *)D_006EC7C0, (SwitchKey *)D_006EC7C0, (SwitchKey *)D_006EC7C0,
    (SwitchKey *)D_006EC800, (SwitchKey *)D_006EC800, (SwitchKey *)D_006EC800, (SwitchKey *)D_006EC800,
    (SwitchKey *)D_006EC870, (SwitchKey *)D_006EC870, (SwitchKey *)D_006EC870, (SwitchKey *)D_006EC870,
};

RoomSwitchEvF1 D_006EDC80[2] = {
    { 0, 2 },
    { 0, -1 },
};

RoomSwitchEvF1 D_006EDC90[2] = {
    { 2, 0 },
    { 0, -1 },
};

RoomSwitchEvF1 D_006EDCA0[3] = {
    { 7, 0 },
    { 1, 40 },
    { 0, -1 },
};

RoomSwitchEvF1 D_006EDCC0[3] = {
    { 7, 0 },
    { 1, 50 },
    { 0, -1 },
};

RoomSwitchEvF1 D_006EDCE0[2] = {
    { 4, 0 },
    { 0, -1 },
};

RoomSwitchEvF1 D_006EDCF0[2] = {
    { 6, 0 },
    { 0, -1 },
};

RoomSwitchEvF1 D_006EDD00[2] = {
    { 1, 0 },
    { 0, -1 },
};

RoomSwitchEvF1 D_006EDD10[2] = {
    { 7, 0 },
    { 0, -1 },
};

RoomSwitchEvF1 D_006EDD20[2] = {
    { 1, 19 },
    { 0, -1 },
};

RoomSwitchEvF1 D_006EDD30[2] = {
    { 7, 0 },
    { 0, -1 },
};

RoomSwitchEvF1 D_006EDD40[2] = {
    { 1, 16 },
    { 0, -1 },
};

RoomSwitchEvF1 D_006EDD50[2] = {
    { 1, 13 },
    { 0, -1 },
};

RoomSwitchEvF1 D_006EDD60[2] = {
    { 1, 9 },
    { 0, -1 },
};

SwitchEv *D_006EDD70[236] = {
    (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80,
    (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80,
    (SwitchEv *)D_006EDC90, (SwitchEv *)D_006EDC90, (SwitchEv *)D_006EDC90, (SwitchEv *)D_006EDC90,
    (SwitchEv *)D_006EDC90, (SwitchEv *)D_006EDC90, (SwitchEv *)D_006EDC90, (SwitchEv *)D_006EDC90,
    (SwitchEv *)D_006EDCA0, (SwitchEv *)D_006EDCA0, (SwitchEv *)D_006EDCA0, (SwitchEv *)D_006EDCA0,
    (SwitchEv *)D_006EDCC0, (SwitchEv *)D_006EDCC0, (SwitchEv *)D_006EDCC0, (SwitchEv *)D_006EDCC0,
    (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80,
    (SwitchEv *)D_006EDD00, (SwitchEv *)D_006EDD00, (SwitchEv *)D_006EDD00, (SwitchEv *)D_006EDD00, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80,
    (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, (SwitchEv *)D_006EDCE0,
    (SwitchEv *)D_006EDCE0, (SwitchEv *)D_006EDCE0, (SwitchEv *)D_006EDCE0, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, (SwitchEv *)D_006EDC80,
    (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDC80, (SwitchEv *)D_006EDD00,
    (SwitchEv *)D_006EDD00, (SwitchEv *)D_006EDD00, (SwitchEv *)D_006EDD00, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, (SwitchEv *)D_006EDCE0, (SwitchEv *)D_006EDCE0, (SwitchEv *)D_006EDCE0, (SwitchEv *)D_006EDCE0, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, (SwitchEv *)D_006EDD00,
    (SwitchEv *)D_006EDD00, (SwitchEv *)D_006EDD00, (SwitchEv *)D_006EDD00, (SwitchEv *)D_006EDD00,
    (SwitchEv *)D_006EDD00, (SwitchEv *)D_006EDD00, (SwitchEv *)D_006EDD00, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, (SwitchEv *)D_006EDCF0, (SwitchEv *)D_006EDCF0, (SwitchEv *)D_006EDCF0,
    (SwitchEv *)D_006EDCF0, NULL, NULL, NULL, NULL, (SwitchEv *)D_006EDCF0, (SwitchEv *)D_006EDCF0,
    (SwitchEv *)D_006EDCF0, (SwitchEv *)D_006EDCF0, NULL, NULL, NULL, NULL, (SwitchEv *)D_006EDCF0,
    (SwitchEv *)D_006EDCF0, (SwitchEv *)D_006EDCF0, (SwitchEv *)D_006EDCF0, NULL, NULL, NULL, NULL,
    (SwitchEv *)D_006EDCF0, (SwitchEv *)D_006EDCF0, (SwitchEv *)D_006EDCF0, (SwitchEv *)D_006EDCF0, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, (SwitchEv *)D_006EDD50, (SwitchEv *)D_006EDD50, (SwitchEv *)D_006EDD50,
    (SwitchEv *)D_006EDD50, NULL, NULL, NULL, NULL, (SwitchEv *)D_006EDD50, (SwitchEv *)D_006EDD50,
    (SwitchEv *)D_006EDD50, (SwitchEv *)D_006EDD50, NULL, NULL, NULL, NULL, (SwitchEv *)D_006EDD60,
    (SwitchEv *)D_006EDD60, (SwitchEv *)D_006EDD60, (SwitchEv *)D_006EDD60, NULL, NULL, NULL, NULL,
    (SwitchEv *)D_006EDD60, (SwitchEv *)D_006EDD60, (SwitchEv *)D_006EDD60, (SwitchEv *)D_006EDD60,
    (SwitchEv *)D_006EDD10, (SwitchEv *)D_006EDD10, (SwitchEv *)D_006EDD10, (SwitchEv *)D_006EDD10,
    (SwitchEv *)D_006EDD20, (SwitchEv *)D_006EDD20, (SwitchEv *)D_006EDD20, (SwitchEv *)D_006EDD20,
    (SwitchEv *)D_006EDD30, (SwitchEv *)D_006EDD30, (SwitchEv *)D_006EDD30, (SwitchEv *)D_006EDD30,
    (SwitchEv *)D_006EDD40, (SwitchEv *)D_006EDD40, (SwitchEv *)D_006EDD40, (SwitchEv *)D_006EDD40,
};
#endif

/* Sets an entry's route cursor: the route point of its room nearest to its position, an end point sampled near it,
   and the wait (the halfword at 0x3C, in seconds). The position is then written with byte 0x2A cleared, or only that
   byte when publish is 0.
   File 1 only. */
void prepare_route_cursor(EnemySet *rec, RouteCursor *w, s32 publish) {
    f32 pos[3];
    s8 count;
    s8 from;

    count = D_006D71B0[rec->room];
    if (count > 0) {
        from = D_006D71C0[rec->room];
        if (from <= 0) {
            from = rec->room;
        }
        pos[0] = rec->pos[0];
        pos[1] = rec->pos[1];
        pos[2] = rec->pos[2];
        w->unk10 = Route_FindNearestLinkPoint(pos, rec->room, count, from);
        w->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, rec->room, count, from,
                                                                                          (s8)w->unk10);
        w->unk12 = FIELD(rec, s16, 0x3C) * 30;
        if (publish) {
            write_record_position_flag(rec, pos, 0);
        } else {
            write_record2a_and_optionally_send(rec, 0);
        }
    }
    w->unk18 = 0;
}

/* Whether an enemy's way past node n is open: node 2 always, nodes 1, 5, 0xB and 0xD by an event flag each.
   File 1 only. */
s8 admit_route_node_progress_from_numeric_node_and_scenario_flag_mask(s8 n) {
    s8 r = 0;

    switch (n) {
    case 1:
        if (D_0048AD94[0] & 0x4000) {
            r = 1;
        }
        break;
    case 5:
        if (D_0048AD94[0] & 0x8000) {
            r = 1;
        }
        break;
    case 0xB:
        if (D_0048AD94[0] & 0x10000) {
            r = 1;
        }
        break;
    case 0xD:
        if (D_0048AD94[0] & 0x400000) {
            r = 1;
        }
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

/* Returns the byte a route table gives for the actor's current point (0 past its end), and in one case sets three
   event flags.
   File 1 only. */
/* match: `goto done` for the out-of-range return: the original returns the register that holds r (a plain `return r`
   folds to the constant 0). */
u8 lookup_route_point_progress_byte(DrawObjFull *o, s8 node) {
    u8 *tbl;
    u16 idx;
    u8 r;
    u32 f;

    tbl = D_006D71F0[node];
    if (tbl != NULL) {
        idx = (u16)o->timer2;
        if (idx >= tbl[0]) {
            r = 0;
            goto done;
        }
        r = tbl[idx + 1];
        if (node == 5 && idx == 3) {
            f = gEventFlags[0];
            if ((f & 8) && !(f & 0x10) && !(f & 0x10000) && !(f & 0x20000)) {
                EvFlag_PutAsOurs(4, 1);
                EvFlag_PutAsOurs(0x10, 1);
                EvFlag_PutAsOurs(0x11, 1);
            }
        }
    } else {
        r = 0;
    }
done:
    return r;
}

/* Sends an enemy set into room to: finds the door, picks the points to enter by and tells the others. Returns 0 when
   there is no way.
   File 1 only. */
s32 publish_next_route_node_transition_after_edge_lookup_and_optional_resampling(EnemySet *e, RouteEdgeWork *w, s8 to) {
    f32 pos[3];
    s8 edge;
    s8 from;
    s8 a;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(e->room, to, &edge) < 0) {
        return 0;
    }
    w->unk18 = 0;
    Enemy_SetScenarioEventFlag(e->index, 1);
    from = e->room;
    a = D_006D71B0[to];
    w->unk16 = Enemy_PickRoutePoint(pos, to, from);
    if (a >= 0 && w->unk16 >= 0) {
        w->unk10 = Route_FindNearestLinkPoint(pos, to, a, from);
        w->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(
            pos, to, a, from, (s8)w->unk10);
    }
    Npc_SendRouteArrivePacket(e, (u8)to, (u8)edge, (s16)(random_number(1) & 7));
    return 1;
}

/* When its wait is over, sends an enemy set into room to and returns 1, or waits again and returns -1 while the
   door's bit in word 0 or 3 of the room's flags is set.
   File 1 only. */
s32 wait_for_route_edge_then_transition_or_return_blocked_with_type_wait(EnemySet *e, RouteEdgeWork *w, s8 to) {
    s8 from = e->room;
    s32 r = 0;
    u8 edge;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(from, to, (s8 *)&edge) < 0) {
        return 0;
    }
    if (--w->unk12 <= 0) {
        if (test_route_edge_bit_in_node_halfword_offset_six_candidate((u16)from, edge) != 0 ||
            test_route_edge_bit_in_node_halfword_offset_zero_candidate((u16)from, edge) != 0) {
            w->unk12 = read_record_type_route_wait_parameter_candidate(e);
            r = -1;
        } else if (publish_next_route_node_transition_after_edge_lookup_and_optional_resampling(e, w, to) != 0) {
            r = 1;
        }
    }
    return r;
}

/* An enemy set held up by a door: each time its wait is over it applies its type's value to both sides of the door,
   and it goes through once the door's bits in words 0 and 3 are clear.
   File 1 only. */
s32 service_bidirectional_route_edge_auxiliary_updates_before_node_transition(EnemySet *e, RouteEdgeWork *w, s8 to) {
    s8 from = e->room;
    s32 r = 0;
    u8 edgeA;
    u8 edgeB;
    s32 aux;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(from, to, (s8 *)&edgeA) < 0) {
        return 0;
    }
    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(to, from, (s8 *)&edgeB) < 0) {
        return 0;
    }
    if (--w->unk12 <= 0) {
        aux = (s16)get_enemy_type_route_value(e);
        w->unk12 = read_record_type_route_wait_parameter_candidate(e);
        Switch_HoldCounter(from, edgeA, aux);
        Switch_HoldCounter(to, edgeB, aux);
    }
    if (test_route_edge_bit_in_node_halfword_offset_six_candidate((u16)to, edgeA) == 0 &&
        test_route_edge_bit_in_node_halfword_offset_zero_candidate((u16)to, edgeA) == 0) {
        if (publish_next_route_node_transition_after_edge_lookup_and_optional_resampling(e, w, to) != 0) {
            r = 1;
        }
    }
    return r;
}

/* Runs the route work of an enemy set by its kind: mode 0 starts it, mode 1 moves it on.
   File 1 only. */
s32 dispatch_actor_resource_operation_by_family_and_mode_candidate(void *a, void *b, u8 kind, u8 mode) {
    s32 r = 0;

    if (mode == 0) {
        switch (kind) {
        case 0:
            r = choose_record_interaction_substate_or_prepare_route_relocation(a, b);
            break;
        case 1:
            r = func_005A1250();
            break;
        case 2:
            r = publish_fixed_scenario_spawn_xyz_when_record_gate_is_set(a, b);
            break;
        case 3:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (mode == 1) {
        switch (kind) {
        case 0:
            r = service_record_route_substates_waits_point_progress_and_pose_transitions(a, b);
            break;
        case 1:
            r = Record_AdvanceWorkTimer(a, b);
            break;
        case 2:
            r = publish_fixed_scenario_spawn_xyz_once_when_work_substate_zero(a, b);
            break;
        case 3:
            r = advance_record_route_work_phase_and_select_next_segment_candidate(a, b);
            break;
        }
    }
    return r;
}

/* Both games. */
void func_00602160(void) {
}

/* Runs switch i's animation: its matrix is its model's, turned or moved by the keyframed
   value as its kind (unkA) says, once or twice a frame (gOptions.unkC).
   Both games. */
static inline f32 Offset(f32 base, f32 by) { return base + by; }
void tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate(u8 i) {
    SwitchKey *k;
    SwitchEv *ev;
    SwitchEv *evs;
    u8 *r = D_00470090;
    RoomSwitch *e = (RoomSwitch *)(r + i * 0x60 + VER(0x4730, 0x4F40));
    s32 j;
    s32 n;
    f32 f;
    f32 *vz;
    f32 *vy;
    f32 *oz;
    f32 v[3];
    f32 out[4];
    Mat44 m;

    switch (e->unk4) {
    case 0:
        break;
    case 1:
        e->frame = 0;
        e->key = 0;
        e->ev = 0;
        e->unk4++;
        e->mtx = *((Mat44 *)(r + 0xB20) + e->model);
    case 2:
        n = gOptions.halfRate != 0 ? 2 : 1;
        for (j = 0, vz = &v[2], vy = &v[1], oz = &out[2]; j < n; j++) {
            k = D_006ED8D0[e->unk9] + e->key;
            f = (k[1].v - k[0].v) * (f32)(e->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            switch (e->unkA) {
            case 0:
                func_00340310(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
                flmatInit((f32 *)&e->mtx);
                flmatMul33((f32 *)&e->mtx, (f32 *)&m, (f32 *)RPART(e->model));
                e->mtx.m[3][0] = RPART(e->model)->m[3][0];
                e->mtx.m[3][1] = RPART(e->model)->m[3][1];
                e->mtx.m[3][2] = RPART(e->model)->m[3][2];
                e->mtx.m[3][3] = RPART(e->model)->m[3][3];
                break;
            case 1:
                e->mtx = *RPART(e->model);
                v[0] = f;
                *vz = 0.0f;
                *vy = 0.0f;
                flvecApplyMat33(out, v, (f32 *)&e->mtx);
                e->mtx.m[3][0] = Offset(RPART(e->model)->m[3][0], out[0]);
                e->mtx.m[3][2] = Offset(RPART(e->model)->m[3][2], *oz);
                break;
            case 2:
                e->mtx = *RPART(e->model);
                e->mtx.m[3][1] = Offset(RPART(e->model)->m[3][1], f);
                break;
            case 3:
                e->mtx = *RPART(e->model);
                *vz = f;
                *vy = 0.0f;
                v[0] = 0.0f;
                flvecApplyMat33(out, v, (f32 *)&e->mtx);
                e->mtx.m[3][0] = Offset(RPART(e->model)->m[3][0], out[0]);
                e->mtx.m[3][2] = Offset(RPART(e->model)->m[3][2], *oz);
                break;
            }
            e->frame++;
            evs = D_006EDD70[e->unk9];
            if (evs != NULL && e->ev != -1) {
                ev = &evs[e->ev];
                if (ev->t < e->frame) {
                    request_position_sound_with_scenario_slot_byte_or_event_half_candidate(e->mtx.m[3], r[e->model + 0x2E80], ev->a);
                    if (ev[1].t == -1) {
                        e->ev = -1;
                    } else {
                        e->ev++;
                    }
                }
            }
            if (k[1].t < e->frame) {
                e->key++;
                if (k[2].t == -1) {
                    e->unk4 = 0;
                    e->state = 2;
                    return;
                }
            }
        }
        break;
    }
}

/* Sets switch n up as its zone (kind 0 or 2) says, in state 1: its animation by type, its model
   and first key.
   Both games. */
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(s32 unused, u8 n) {
    RoomSwitch *e;
    SwitchZone *z;
    u8 model;
    u8 type;
    u8 base;
    u8 *a;

    e = (RoomSwitch *)(D_00470090 + n * 0x60 + VER(0x4730, 0x4F40));
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        model = z->model0;
        base = D_0023A8F0[z->base0];
        type = z->type0;
        break;
    case 2:
        model = z->model2;
        base = D_0023A8F0[z->base2];
        type = z->type2;
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + 7;
        break;
    case 1:
        e->anim = 9;
        break;
    case 3:
        e->anim = 0x17;
        break;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, &e->mtx);
    e->model = model;
    e->state = 1;
    e->unk4 = 1;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->unkA = a[e->step];
    e->step++;
    e->unk1 = D_006ED780[a[e->step]][0];
    e->unk9 = a[e->step] << 2;
}

/* Starts switch n (when the room has it) as its zone says.
   Both games. */
void commit_admitted_scene_program_terminal_first_segment_matrix_candidate(u8 n) {
    RoomSwitch *e;
    SwitchZone *z;
    u8 model;
    u8 base;
    u8 type;
    u8 dir;
    u8 *a;

    {
        u16 mask = D_0048AFB4[gOptions.room][0];
        if ((mask & (1 << (s32)n)) == 0) {
            return;
        }
    }
    e = SWITCH(n);
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        base = D_0023A8F0[z->base0];
        model = z->model0;
        type = z->type0;
        dir = z->dir;
        break;
    case 2:
        model = z->model2;
        type = z->type2;
        dir = z->dir;
        base = D_0023A8F0[z->base2];
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + (dir * 2 + 0x12);
        break;
    case 1:
        e->anim = 0x1A;
        break;
    case 2:
        e->anim = 0x11;
        break;
    case 3:
        e->anim = 0x1B;
        break;
    default:
        return;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, &e->mtx);
    e->model = model;
    e->state = 2;
    e->unk4 = 0;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->unkA = a[e->step];
    e->step++;
    e->unk1 = D_006ED780[a[e->step]][0];
    e->unk9 = a[e->step] << 2;
    set_door_slot_pose_from_first_key(e, a);
}

/* Both games. */
void restart_current_scene_program_curve_group_at_existing_cursor_candidate(u8 i) {
    RoomSwitch *e = SWITCH(i);

    e->unk4 = 1;
    e->unk9 = D_006ED840[e->anim][e->step] << 2;
}

/* Both games. */
void restart_scene_slot_curve_from_direct_remap_selector_candidate(u8 v, u8 i) {
    RoomSwitch *e = SWITCH(i);

    e->unk4 = 1;
    e->unk9 = D_006ED800[v] << 2;
}
