#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > online_game_session_f2_decls.h */
#ifndef ONLINE_GAME_SESSION_F2_DECLS_H
#define ONLINE_GAME_SESSION_F2_DECLS_H

#include "common.h"
#include "online_game_session_decls.h"

extern u8 D_00825410[][4];
extern u8 D_00476FB2[][0x1100];
extern s32 D_0024B528;
extern s32 D_0024B538;
extern s32 D_0024B53C;
extern s8 D_0024B540;
extern s8 D_0024B541;
extern s32 D_008B4C40[];
void Result_FormatRecordLinesFromTexts(AQRESULT *r, char *line1, char *line2, char *line3);
char *MatchPlayer_GetCharacterName(s32 flags);
s32 MatchPlayer_HasCode(u16 code);
char *func_5947C0(u16 id);  /* netwk's lookup_item_label */
char *func_1C1F40(s32 n);   /* main's func_001C1F40: string n of the current language's text table */
extern char D_007D7558[];   /* "%2d:%02d %s%s" */
extern char D_007D7568[];   /* six spaces and the label in full-width brackets */
extern char D_007D7578[];   /* "" */
extern char D_007D7580[];   /* "%2d:%02d %s%s%s" */
extern char D_007D7590[];   /* "      %s" */
extern char D_007D75A0[];   /* "      %s%s" */

#endif

#else
/* BOTH GAMES | include > online_game_session_f2_decls.h */
#ifndef ONLINE_GAME_SESSION_F2_DECLS_H
#define ONLINE_GAME_SESSION_F2_DECLS_H

#include "common.h"
#include "online_game_session_decls.h"
#include "netwk_ext_decls.h"

extern u8 D_00825410[][4];
extern u8 D_00476FB2[][0x1100];
extern s32 D_0024B528;
extern s32 D_0024B538;
extern s32 D_0024B53C;
extern s8 D_0024B540;
extern s8 D_0024B541;
extern s32 D_008B4C40[];
void Result_FormatRecordLinesFromTexts(AQRESULT *r, char *line1, char *line2, char *line3);
char *func_007D66D0(s32 flags);
s32 MatchPlayer_HasCode(u16 code);
char *func_5947C0(u16 id);  /* netwk's lookup_item_label */
char *func_1C1F40(s32 n);   /* main's func_001C1F40: string n of the current language's text table */
extern char D_007D7558[];   /* "%2d:%02d %s%s" */
extern char D_007D7568[];   /* six spaces and the label in full-width brackets */
extern char D_007D7578[];   /* "" */
extern char D_007D7580[];   /* "%2d:%02d %s%s%s" */
extern char D_007D7590[];   /* "      %s" */
extern char D_007D75A0[];   /* "      %s%s" */

int sprintf(char *, const char *, ...);
#endif

#endif
