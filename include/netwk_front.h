#ifndef NETWK_FRONT_H
#define NETWK_FRONT_H
/* NETWK.BIN: the online front end's work area (gNetFront, 0xB8B4 bytes) and the lobby request result its
 * callbacks take. Members are named by their File 1 offset; File 2 has 4 bytes more before 0x449, 0x10 more before
 * 0x53C, 8 more before 0x546, 0xC more before 0x8D0 and 0x1E more after 0x97B. */
#include "netwk_ver.h"

typedef struct NetFrontWork {
    s8 unk0;                        /* 0x0: the screen; 6 ignores late request results */
    u8 unk1;
    u8 unk2[2];
    s16 unk4;                       /* 0x4: the list's chosen entry */
    s16 unk6;                       /* 0x6 */
    s8 unk8;                        /* 0x8 */
    s8 unk9;                        /* 0x9 */
    u8 unkA[2];
    s16 unkC;                       /* 0xC */
    s8 step;                        /* 0xE */
    s8 step2;                        /* 0xF */
    s8 step3;                       /* 0x10 */
    s8 step4;
    s8 unk12;                       /* 0x12: a sub-step */
    u8 unk13;
    u8 unk14;
    u8 unk15;                       /* 0x15: the dialog to show */
    s16 countdown;                      /* 0x16: a countdown */
    u8 unk18[0x420 - 0x18];
    s32 unk420;                     /* 0x420: frames */
    u8 unk424[4];
    u8 unk428;                      /* 0x428 */
    s8 unk429;                      /* 0x429: ConnectionEnded_RunLeaveSteps's step */
    u8 unk42A;                      /* 0x42A */
    u8 awaitedRequest;                      /* 0x42B: the request awaited */
    s8 unk42C;                      /* 0x42C */
    u8 unk42D;                      /* 0x42D */
    u8 unk42E;
    u8 unk42F;                      /* 0x42F: the popup menu's cursor (run_popup_menu_cursor) */
    s8 unk430;                      /* 0x430: msgbox_task_yesno's step */
    u8 unk431[3];
    s8 eatFrames;                   /* 0x434: while above 0 the system menu's button is ignored; counted down each
                                       frame (Lb_eat_to_eat sets 4 when the keyboard closes) */
    u8 unk435;                      /* 0x435: msgbox_task_yesno's cursor */
    s16 unk436;                     /* 0x436: msgbox_task_yesno's wait */
    u8 unk438;                      /* 0x438: the name list is chosen */
    u8 unk439;                      /* 0x439 */
    u8 unk43A[2];
    s8 unk43C;                      /* 0x43C: the yes/no cursor (func_00541B30) */
    s8 unk43D;                      /* 0x43D */
    u8 unk43E;
    u8 unk43F;                      /* 0x43F: the question is up */
    u8 unk440;                      /* 0x440 */
    u8 unk441[2];
    u8 unk443;                      /* 0x443 */
#ifdef VERSION_F2
    u8 unk444F2[4];                 /* File 2 only: its fields from unk444 sit 4 bytes later */
#endif
    s8 unk444;                      /* 0x444: the list's first row shown */
    s8 unk445;                      /* 0x445 */
    u8 unk446[2];
    s8 unk448;                      /* 0x448: the listed entry picked */
    s8 unk449;                      /* 0x449 */
    u8 unk44A[0x450 - 0x44A];
    s8 unk450;                      /* 0x450 */
    u8 unk451;
    u16 unk452;                     /* 0x452 */
    u16 unk454;                     /* 0x454 */
    u8 unk456;                      /* 0x456 */
    u8 unk457[0x498 - 0x457 + NETFRONT_US(8)];
    s8 unk498;                      /* 0x498: three bytes of cnLBS_Get_MatchInfomation's answer */
    s8 unk499;                      /* 0x499 */
    s8 unk49A;                      /* 0x49A */
    s8 unk49B;                      /* 0x49B */
    u8 unk49C;
    u8 unk49D;                      /* 0x49D: the room's scenario (check_room_scenario_matches) */
    u8 unk49E[0x53C - 0x49E + BY_GAME(0, 0x10)];
    s32 unk53C;                     /* 0x53C: a countdown (func_005429B0) */
    s32 unk540;                     /* 0x540: another (func_005429B0) */
#ifdef VERSION_F2
    s32 unk544;                     /* File 2 only (0x558 there): unk540 counts down while set (func_005429B0) */
    u8 unk548[6];
#else
    u8 unk544[2];
#endif
    s8 unk546;                      /* 0x546 */
    u8 unk547[0x5C8 - 0x547];
    u8 unk5C8[0x8D0 - 0x5C8 + BY_GAME(0, 0xC)]; /* 0x5C8 */
    u8 unk8D0[0x20];                /* 0x8D0 */
    u8 unk8F0[0x94B - 0x8F0];
    u8 unk94B;                      /* 0x94B: how the connection ended (func_005A9050, show_connection_ended_message) */
    s8 unk94C;                      /* 0x94C: the chosen entry (acknowledge_room_error) */
    u8 unk94D;
    s8 unk94E;                      /* 0x94E: the room holds a match (four menu entries) */
    s8 unk94F;                      /* 0x94F: the members changed */
    s32 unk950;                     /* 0x950 */
    s32 unk954;                     /* 0x954 */
    s32 unk958;                     /* 0x958 */
    s32 unk95C;                     /* 0x95C: the countdown to the match (func_005D22C0) */
    u8 unk960;                      /* 0x960: the rooms listed */
    u8 unk961;
    u8 unk962;                      /* 0x962 */
    s8 unk963;                      /* 0x963 */
    s16 unk964;                     /* 0x964 */
    s8 unk966;                      /* 0x966 */
    u8 unk967;                      /* 0x967 */
    u8 unk968[0x970 - 0x968];
    s32 unk970;                     /* 0x970: frames left for the quick entry (QuickEntry_PickRoom) */
    s32 unk974;                     /* 0x974: frames left for the room entry */
    u8 unk978;
    s8 unk979;                      /* 0x979 */
    u8 unk97A;                      /* 0x97A */
    u8 unk97B;                      /* 0x97B */
    u8 unk97C[BY_GAME(1, 0x1F)];
    u8 unk97D;                      /* 0x97D */
    u8 unk97E;                      /* 0x97E */
    u8 unk97F[0x981 - 0x97F];
    u8 unk981;                      /* 0x981: a message is waiting */
    s8 unk982;                      /* 0x982: frames it shows, counted up to 0 */
    u8 unk983[0xF0A - 0x983 + NETFRONT_US(BY_GAME(0x48, 0x70))];
    char unkF0A[0xF26 - 0xF0A + NETFRONT_US(BY_GAME(8, 0))]; /* 0xF0A: the member id looked up */
    char unkF26[0xFA7 - 0xF26];     /* 0xF26 */
    u8 unkFA7;                      /* 0xFA7 */
    u16 unkFA8;                     /* 0xFA8: the three levels of the lobby chosen (LobbyReq_EnterLevels) */
    u16 unkFAA;                     /* 0xFAA */
    u16 unkFAC;                     /* 0xFAC */
    u8 unkFAE;
    u8 unkFAF;                      /* 0xFAF */
} NetFrontWork;

/* One entry of PlazaInfo: what a lobby level's list shows (0x15C bytes). */
typedef struct NetPlazaInfo {
    u16 unk0;
    u16 unk2;                       /* 0x2: Lobby_ReadRoomJoinedUsers */
    u16 unk4;                       /* 0x4: cnLBS_Get_RoomJoinInfo's five counts */
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 unkE;                        /* 0xE: cnLBS_Read_PlazaName */
    u8 unkF;                        /* 0xF: cnLBS_Get_LobbyStatus */
    u8 unk10[4];
    s32 unk14;                      /* 0x14: cnLBS_Get_RoomProperty */
    u8 unk18[0x15C - 0x18];         /* 0x18: Lobby_ReadRoomName */
} NetPlazaInfo;

/* One room listed by a lobby screen (0x3A8 bytes; 0x3B0 in US File 1). */
typedef struct NetRoomRec {
    u8 unk0[0x280];
    char name[US_F1(0x10, 8)];      /* 0x280: an id, 0x10 bytes in US File 1 (0x3B0-byte records) */
    char unk288[0x14];              /* 0x288 */
    u8 info[0xF0];                  /* 0x29C: its first 0xD0 are copied to D_003065F4 + 0xDD6C0 for the match */
    u8 unk38C;                      /* 0x38C */
    u8 unk38D[0x3A4 - 0x38D];
    s32 unk3A4;                     /* 0x3A4 */
} NetRoomRec;

/* The chat window's lines, in the match work at 0xD7640 (File 2: 0xC2100): 50 entries used as a ring. */
typedef struct {
    char from[50][0x10];            /* 0x0 */
    char name[50][0x11];            /* 0x320 */
    char line[50][0x29];            /* 0x672 */
    s32 next;                       /* 0xE74: the entry being filled (advance_chat_window_line moves it on) */
    s32 unkE78;
    s32 unkE7C;
    s8 unkE80[50];                  /* 0xE80 */
    s8 unkEB2[50];                  /* 0xEB2 */
    s8 unkEE4[50];                  /* 0xEE4 */
    s8 unkF16[50];                  /* 0xF16 */
} NetChatLog;

/* a player's character record in the match data (0x820 bytes each; 0x830 in US File 1, whose names are 0x20) */
typedef struct {
    s8 state;                       /* 0x00 */
    u8 unk1;
    u8 unk2;
    u8 unk3;
    char name[US_F1(0x20, 0x10)];   /* 0x04 */
    s32 sent;                       /* 0x14: bytes of unk20 sent (send_match_data_to_members) */
    u8 unk18[4];
    s32 unk1C;                      /* 0x1C */
    u8 unk20[0x800];                /* 0x20: filled by netaq's func_00822DC0 */
} NetPlayerRec;

/* The front end work as the room list screens see it: the four listed rooms and the one picked. */
typedef struct NetListedView {
    u8 unk0[0x448 + BY_GAME(0, 4)];
    s8 unk448;                      /* 0x448: the listed room picked */
    u8 unk449[0x496 - 0x449 + NETFRONT_US(BY_GAME(8, 0))]; /* US File 1's 8 more start at 0x45D (NFU) */
    s8 unk496;                      /* 0x496 */
    s8 unk497;                      /* 0x497: the member being sent our data */
    u8 unk498[0x8D6 - 0x498 + BY_GAME(0, 0x25) + NETFRONT_US(BY_GAME(0, 8))];
    s8 choice;                      /* 0x8D6: the menu entry (func_005B2380) */
    s8 cur;                         /* 0x8D7: the room shown */
    s8 unk8D8;                      /* 0x8D8 */
    u8 unk8D9[0x19DC - 0x8D9 + BY_GAME(0, 0x21F) + NETFRONT_US(BY_GAME(0x1F0, 0x70))]; /* own: SLUS_207.65 0x1BD4 */
    char own[0x10];                 /* 0x19DC: compared with the rooms' names to find ours (func_005B2C10) */
    u8 unk19EC[0x1AC0 - 0x19EC - US_F1(8, 0)]; /* US File 1: unk1AC0 at 0x1CB0, match at 0x1CF4 */
    s16 unk1AC0;                    /* 0x1AC0: copied to the front work's unkC (take_match_characters) */
    s16 unk1AC2;                    /* 0x1AC2: to unk9 */
    s16 unk1AC4;                    /* 0x1AC4: to unk8 */
    u8 unk1AC6[0x1B04 - 0x1AC6];
    NetRoomRec match[4];            /* 0x1B04: the rooms of cnLBS_Get_MatchInfomation's answer (reread_match_info) */
    NetRoomRec rec[4];              /* 0x29A4 */
    NetRoomRec picked;              /* 0x3844 */
} NetListedView;

/* Our own short record for a room's other members (build_play_statistics and the entry's settings) */
typedef struct {
    u8 unk0[4];                     /* filled by netaq's build_play_statistics */
    s32 unk4;                       /* 0x4 */
    u8 unk8[0xC0];
    s16 id;                         /* 0xC8: the chosen entry's id */
    s16 kind;                       /* 0xCA */
    s16 sub;                        /* 0xCC */
    s16 scenario;                   /* 0xCE */
#ifdef VERSION_F1_US
    s16 unkD0;                      /* 0xD0: US File 1 only, cleared by func_005AE130 */
    s16 unkD2;                      /* 0xD2 */
#endif
} NetMiniData;

/* A view of the room list's attribute words at their address (D_00629614, one every 0x15C). */
typedef struct { s32 attr; u8 pad[0x158]; } NetRoomAttr;

/* The front end work as the scenario list screens see it: one entry per listed room. */
typedef struct { u8 kind; u8 sub; u8 id; u8 unk3; } NetListEntry;
typedef struct { u8 unk0[0xA]; s16 count; u8 unkC[0x1A - 0xC]; NetListEntry e[1]; } NetListView;

/* A room as snapshot_area_data_block lists it (0x14A5 bytes, from the list's start) */
typedef struct {
    u8 unk0[4];                     /* the first one's holds the list's header */
    char name[0x41];                /* 0x04 */
    u8 unk45;
    u8 count;                       /* 0x46 */
    u8 unk47;
    u8 unk48[0x20];
    char member[0x4F][0x41];        /* 0x68 */
    u8 unk1477[0x14A5 - 0x1477];
} NetSnapRoom;
typedef struct {
    NetSnapRoom room[0x20];
    u8 tail[0x10];
} NetSnapList;
/* The found rooms at gNetAreaList: one every 0x14A8 bytes, from 0x56 */
typedef struct {
    u8 unk0[0x56];
    char name[0x41];                /* 0x56 */
    u8 count;                       /* 0x97 */
    u8 unk98;                       /* 0x98: this row's value can be moved (RoomSearch_StepChoice) */
    u8 unk99;
    u8 unk9A;                       /* 0x9A: the value picked, from unk9B to unk9C */
    u8 unk9B[0xBD - 0x9B];
    char member[0x4F][0x41];        /* 0xBD */
} NetFoundRoom;

/* A view of a per-room byte of the room list at its address (one every 0x15C). */
typedef struct { u8 unk0; u8 unk1[0x15C - 1]; } NetRowFlag;

/* A lobby request's result as its callback takes it, by value (Monster Hunter's CNET_RES). US File 1's is 0xC
   bytes and its callbacks take it by address and copy it (SLUS_207.65 0x5F0600): write a callback as
   f(NET_RES(res)) { NET_RES_TAKE(res) ... }, and its type in a prototype as NET_RES_T. */
typedef struct NetResult {
    s8 val;
    u8 unk1[5];
    u16 unk6;           /* 0x6: some callbacks use it as scratch for a room number */
#ifdef VERSION_F1_US
    s32 us8;
#endif
} NetResult;
#ifdef VERSION_F1_US
#define NET_RES_T NetResult *
#define NET_RES(res) NetResult *res##_at
#define NET_RES_TAKE(res) NetResult res = *res##_at;
#else
#define NET_RES_T NetResult
#define NET_RES(res) NetResult res
#define NET_RES_TAKE(res)
#endif

#ifdef VERSION_F1_US
void func_us_00580420(NetFrontWork *w);
/* US File 1 runs func_us_00580420 on the front work before such requests; the other builds do not. */
#define NET_ROOMS_STEP(w) func_us_00580420((NetFrontWork *)(w))
#else
#define NET_ROOMS_STEP(w)
#endif

#endif
