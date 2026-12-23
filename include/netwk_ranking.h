#ifndef NETWK_RANKING_H
#define NETWK_RANKING_H
/* NETWK.BIN, File 1: the front end work as the ranking list's lines see it (src/online/lobby/menus/ranking_line_f1.c).
   gNetFront is the whole work (NetFrontWork in netwk_front.h); this is its ranking view. */
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_ver.h"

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
    u8 unk20[0xC4 - 0x20];
} NetRankRow;                       /* 196 bytes */

typedef struct {
    u8 unk0[0x45A];
    s8 name[0x8D4 - 0x45A + NETFRONT_US(8)]; /* 0x45A: each record's profile name id */
    s8 view;                        /* 0x8D4: the team list's view, 3 for points */
    s8 unk8D5;
    s8 choice;                      /* 0x8D6: the list's chosen record */
    s8 unk8D7;
    s8 total;                       /* 0x8D8: how many records */
    s8 shown;                       /* 0x8D9: how many lines are shown at once */
    u8 unk8DA[0x8E4 - 0x8DA];
    s16 scale;                      /* 0x8E4: a percentage; it moves the lines apart */
    u8 unk8E6[0x5BF8 - 0x8E6 + NETFRONT_US(BY_GAME(0x50, 0x70))];
    NetRankRow row[1];              /* 0x5BF8: one per record */
} NetRankView;

extern NetRankView gNetFront[];
extern s16 D_23B818[2];             /* the widest a line's part gets (main's data) */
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
char *get_alternate_character_name(s32);
char *get_scenario_name(s32);
s32 lookup_id_to_index(s32);
char *resolve_profile_record_name(s8);
s32 sprintf(char *, const char *, ...);
void ui_draw_set_color(s32);
void ui_draw_set_size(s32);

#endif
