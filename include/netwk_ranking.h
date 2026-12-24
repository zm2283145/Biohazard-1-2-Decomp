/* BOTH GAMES | include > netwk_ranking.h */
#ifndef NETWK_RANKING_H
#define NETWK_RANKING_H
/* NETWK.BIN, File 1: the front end work as the ranking list's lines see it (src/online/lobby/menus/ranking_line_f1.c).
   gNetFront is the whole work (NetFrontWork in netwk_front.h); this is its ranking view. */
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_ver.h"

#define RANK_MATES 3
#define RANK_RECORDS 48

/* The other players of one record (the full list prints each as "HN:" and "ID:"). */
typedef struct {
    u8 state[RANK_MATES];           /* 0x0: 0 for no player; else picks the word to print as the record's flag does */
    u8 character[RANK_MATES];       /* 0x3: the character played */
    char id[RANK_MATES][8];         /* 0x6: printed after "ID:" */
    char handle[RANK_MATES][17];    /* 0x1E: printed after "HN:" */
} NetRankMates;                     /* 81 bytes */

/* One record of the ranking list: the player's best points and best time, each with a rank and a character. */
typedef struct {
    u8 unk0[2];
    u8 flag;                        /* 0x2: picks one of two words (D_005DE2E8, D_005DE2EC) to print */
    u8 unk3[5];
    s32 pointsRank;                 /* 0x8: the rank in the points view, 0 for none */
    s32 timeRank;                   /* 0xC: the rank in the time view, 0 for none */
    s32 points;                     /* 0x10: the points; 0 means no record in the points view */
    s32 pointsChar;                 /* 0x14: the character played in the points view */
    s32 frames;                     /* 0x18: the time, in frames; 0 means no record in the time view */
    s32 timeChar;                   /* 0x1C: the character played in the time view */
    NetRankMates pointsMates;       /* 0x20: who the points were made with */
    NetRankMates timeMates;         /* 0x71: who the time was made with */
    u8 unkC2[2];
} NetRankRow;                       /* 196 bytes */

typedef struct {
    u8 unk0[0x45A];
    s8 name[0x8D4 - 0x45A + NETFRONT_US(8)]; /* 0x45A: each record's profile name id */
    s8 view;                        /* 0x8D4: 3: the points view of the full list; else time */
    s8 unk8D5;
    s8 choice;                      /* 0x8D6: the list's chosen record */
    s8 unk8D7;
    s8 total;                       /* 0x8D8: how many records */
    s8 shown;                       /* 0x8D9: how many lines are shown at once */
    u8 unk8DA[0x8E4 - 0x8DA];
    s16 scale;                      /* 0x8E4: a percentage; it moves the lines apart */
    u8 unk8E6[0x5BF8 - 0x8E6 + NETFRONT_US(BY_GAME(0x50, 0x70))];
    NetRankRow row[RANK_RECORDS];   /* 0x5BF8: one per record */
    NetRankRow fullRow[1];          /* 0x80B8: one per record of the full list (with the other players) */
} NetRankView;

extern NetRankView gNetFront[];
extern s16 D_23B818[2];             /* the widest a line's part gets (main's data) */
#ifndef VERSION_F2
extern s16 D_23B820[2];
extern s16 D_23B828[2];
extern s16 D_005E9FB0[][3];
extern char D_005FAB30[], D_005FAB38[], D_005FAB40[], D_005FAB48[];
#endif
extern s16 gRankLineY[][2];         /* where each slot's parts sit when the list is not scaled */
extern char gRankFormat1st[];
extern char gRankFormat2nd[];
extern char gRankFormat3rd[];
extern char gRankFormatOther[];
extern char gRankNone[];
extern char gPointsFormat[];
extern char gTimeFormat[];
extern char **D_005DE2E8[];
extern char **D_005DE2EC[];

void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
void func_005C0490(NetRankRow *, NetWidget *, s32, s8);
void func_005C0E70(void *row, NetWidget *w, s32 slot, s8 view);
char *get_alternate_character_name(s32);
char *get_scenario_name(s32);
s32 lookup_id_to_index(s32);
char *resolve_profile_record_name(s8);
s32 sprintf(char *, const char *, ...);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);

/* File 2's front end work as its ranking list's lines see it (src/online/lobby/menus/ranking_line_f2.c). */
#ifdef VERSION_F2
typedef struct {
    u8 unk0[0x45E];
    s8 name[0x8FC - 0x45E + NETFRONT_US(8)]; /* 0x45E: each record's profile name id */
    s8 view;                        /* 0x8FC: 0: points; 2: the records from the sixth on */
    s8 unk8FD[2];
    s8 choice;                      /* 0x8FF: the list's chosen record */
    s8 unk900;
    s8 total;                       /* 0x901: how many records */
    s8 shown;                       /* 0x902: how many lines are shown at once */
    u8 unk903[0x90C - 0x903];
    s16 scale;                      /* 0x90C: a percentage; it moves the lines apart */
    u8 unk90E[0x5E40 - 0x90E + NETFRONT_US(0x70)];
    NetRankRow row[1];              /* 0x5E40: one per record (with the other players) */
} NetRankViewF2;
#endif

#ifdef VERSION_F2
void Widget_DrawTitle(void *row, NetWidget *w, s32 slot, s8 view);
extern s16 D_24AA38[2];
extern s16 D_24AA40[2];
extern s16 D_005E8BC0[][3];
extern char f2_D_005F9430[], f2_D_005F9440[], f2_D_005F9450[], f2_D_005F9460[];
extern char f2_D_005F9468[], f2_D_005F9470[], f2_D_005F9478[], f2_D_005F9480[], f2_D_005F9498[], f2_D_005F94A0[];
extern char **D_005DCE88[];
extern char **D_005DCE8C[];
#endif

#endif
