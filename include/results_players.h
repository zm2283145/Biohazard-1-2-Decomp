#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > results_players.h */
#ifndef RESULTS_PLAYERS_H
#define RESULTS_PLAYERS_H

/* The results screen of an online game: the page with our result and the list of the other players. */

#include "common.h"
#include "ctrl.h"
#include "ver.h"
#include "object.h"
#include "result_work.h"
#include "src/game/game_flow/room_change/game_phases.h"

typedef struct {
    s16 x;
    s16 y;
} TextPos;

typedef struct {
    char v[7];
} RankLetters;

/* What the results show of a finished game. */
typedef struct {
    u8 pad0[4];
    s32 points;             /* 0x04 */
    u8 pad8[0x48 - 0x8];
    u32 events[2];          /* 0x48: a bit per event seen */
    u8 pad50[5];
    u8 bestPoints;          /* 0x55: the points are a new record */
    u8 bestTime;            /* 0x56: and the time */
    u8 rank;                /* 0x57: the time's row of the rank letters */
    u16 notes;              /* 0x58: (File 2) a bit per note to show */
} GameScore;

extern GameScore gScoreRecords;
extern ResultWork *gResultWork;
extern Character gPlayers[];
extern s32 D_003063F8[];

extern u32 gResultHeadingColor[];
extern u32 gResultTextColor[];
extern u32 gResultRecordColor[];
extern ScreenSprite gPlayersModePageRows[];
extern ScreenSprite gPlayersModePageBoxes[];
extern ScreenSprite gPlayersModePageTimeRecord[];
extern ScreenSprite gPlayersModePagePointsRecord[];
extern ScreenSprite gPlayersPageMarkOn[];
extern ScreenSprite gPlayersPageMarkOff[];
extern ScreenSprite gPlayersPageLabels[];
extern ScreenSprite gPlayersPageButton[];
extern ScreenSprite D_006D98F0[];
extern ScreenSprite gPlayersListHeading[];
extern ScreenSprite gPlayersListBoxes[];
extern TextPos D_0071BBF0[];
extern TextPos gPlayersListTextPos[];
extern RankLetters gPlayersModePageRanks;
extern s16 gPlayersListRoomX;
extern s16 gPlayersListRoomY;
extern char gPlayersPagePercentFmt[];
extern char gPlayersPageTimeFmt[];
extern char gPlayersPageNumberFmt[];
extern char gPlayersModePagePointsFmt[];
extern char gPlayersListRoomFmt[];
#ifdef VERSION_F2
extern char gPlayersPagePercentWideFmt[];
#else
extern ScreenSprite gPlayersPageRows[];
extern ScreenSprite gPlayersPageBoxes[];
extern ScreenSprite gPlayersPageTimeRecord[];
extern ScreenSprite gPlayersPagePointsRecord[];
extern TextPos gPlayersPageTextPos[];
extern RankLetters gPlayersPageRanks;
extern char *gPlayersPagePointsLabel;
extern char *gPlayersListNobody;
extern s32 gResultPageScenarios[];
extern char gPlayersPageStrFmt[];
extern char gPlayersPageBlank[];
extern char gPlayersPagePointsFmt[];
extern char gPlayersListFullText[];
extern char gPlayersListShownText[];
extern char gPlayersListHiddenText[];
extern char gPlayersListMarkedText[];
extern char gPlayersListState0Text[];
extern char gPlayersListState1Text[];
extern char gPlayersListState2Text[];
#endif

void ResultScreen_DrawFrame(void);
void ResultScreen_DrawPictureCursor(u16 n);
void ResultScreen_CountEntries(void);
u16 NpcRecord_FindIndex(u16 id);
char *get_alternate_character_name(s32 n);
char *get_scenario_name(s32 n);
char *get_mode_and_difficulty_label(s32 a);
char **get_results_heading_group(s32 n);
s32 can_show_player(DrawObjFull *o);
void MatchPlayer_SetFlag(s32 character);
s32 count_free_name_rows(void);
s32 lookup_session_name(char *id, char *handle);
void request_bank_twelve_sound_by_event(s32 n);
void configure_stream_channel_level_ramp(s32 channel, s32 level, s32 frames);
void stop_three_stream_channels(void);
void release_assets_by_key_range(s32 key, s32 n);
#ifdef VERSION_F2
char *strchr(const char *s, s32 c);
char *strcat(char *to, const char *from);
u8 Score_GetEventsFoundPercent(void);
s32 Score_FindResultPage(s32 scenario);
char **get_result_page_words(s32 n);
s32 MatchPlayer_GetNamesByCode(s32 character, s32 npcModel, void *id, void *handle);
s32 request_stream_or_prior_transition(s32 channel, s32 stream, s32 a);
void register_unique_render_callback_up(void (*fn)(void));
void unregister_render_callback(void (*fn)(void));
void ResultScreen_Update(void);
#else
s32 MatchPlayer_GetNames(s8 character, void *id, void *handle);
s32 start_ADXT_archive_member(s32 channel, s32 file, s32 a);
void ResultScreen_DrawPlayersPage(void);
void ResultScreen_DrawPlayersDifficulty(void);
void ResultScreen_DrawStatsPage(void);
void ResultScreen_DrawEventList(void);
#endif

#endif

#else
/* BOTH GAMES | include > results_players.h */
#ifndef RESULTS_PLAYERS_H
#define RESULTS_PLAYERS_H

#include "ctrl.h"
extern Ctrl gMenuPad;

#ifdef VERSION_F2
/* BOTH GAMES | include > results_players.h */

/* The results screen of an online game: the page with our result and the list of the other players. */

#include "common.h"
#include "ctrl.h"
#include "ver.h"
#include "object.h"
#include "result_work.h"
#include "src/game/game_flow/room_change/game_phases.h"

typedef struct {
    s16 x;
    s16 y;
} TextPos;

typedef struct {
    char v[7];
} RankLetters;

/* What the results show of a finished game. */
typedef struct {
    u8 pad0[4];
    s32 points;             /* 0x04 */
    u8 pad8[0x48 - 0x8];
    u32 events[2];          /* 0x48: a bit per event seen */
    u8 pad50[5];
    u8 bestPoints;          /* 0x55: the points are a new record */
    u8 bestTime;            /* 0x56: and the time */
    u8 rank;                /* 0x57: the time's row of the rank letters */
    u16 notes;              /* 0x58: (File 2) a bit per note to show */
} GameScore;

extern GameScore gScoreRecords;
extern ResultWork *gResultWork;
extern Character gPlayers[];
extern s32 D_003063F8[];

extern u32 D_0071B674[];
extern u32 D_0071B670[];
extern u32 D_0071B678[];
extern ScreenSprite D_0071BAB0[];
extern ScreenSprite D_0071BAF8[];
extern ScreenSprite D_0071B890[];
extern ScreenSprite D_0071B89C[];
extern ScreenSprite D_0071B830[];
extern ScreenSprite D_0071B83C[];
extern ScreenSprite D_0071B848[];
extern ScreenSprite D_0071BA10[];
extern ScreenSprite D_006D98F0[];
extern ScreenSprite D_0071B8CC[];
extern ScreenSprite D_0071B920[];
extern TextPos D_0071BBF0[];
extern TextPos D_0071BA60[];
extern RankLetters D_00249AB8;
extern s16 D_00249AA8;
extern s16 D_00249AAA;
extern char D_007525B8[];
extern char D_007525C0[];
extern char D_007525D8[];
extern char D_007525E8[];
extern char D_007525E0[];
#ifdef VERSION_F2
extern char D_007525B0[];
#else
extern ScreenSprite gPlayersPageRows[];
extern ScreenSprite gPlayersPageBoxes[];
extern ScreenSprite gPlayersPageTimeRecord[];
extern ScreenSprite gPlayersPagePointsRecord[];
extern TextPos gPlayersPageTextPos[];
extern RankLetters gPlayersPageRanks;
extern char *gPlayersPagePointsLabel;
extern char *gPlayersListNobody;
extern s32 gResultPageScenarios[];
extern char gPlayersPageStrFmt[];
extern char gPlayersPageBlank[];
extern char gPlayersPagePointsFmt[];
extern char gPlayersListFullText[];
extern char gPlayersListShownText[];
extern char gPlayersListHiddenText[];
extern char gPlayersListMarkedText[];
extern char gPlayersListState0Text[];
extern char gPlayersListState1Text[];
extern char gPlayersListState2Text[];
#endif

void ResultScreen_DrawFrame(void);
void ResultScreen_DrawPictureCursor(u16 n);
void ResultScreen_CountEntries(void);
u16 NpcRecord_FindIndex(u16 id);
char *get_alternate_character_name(s32 n);
char *get_scenario_name(s32 n);
char *get_mode_and_difficulty_label(s32 a);
char **get_results_heading_group(s32 n);
s32 func_00350710(DrawObjFull *o);
void func_007D6E40(s32 character);
s32 func_007D6D60(void);
s32 func_007D6DA0(char *id, char *handle);
void request_bank_twelve_sound_by_event(s32 n);
void configure_stream_channel_level_ramp(s32 channel, s32 level, s32 frames);
void stop_three_stream_channels(void);
void release_assets_by_key_range(s32 key, s32 n);
#ifdef VERSION_F2
char *strchr(const char *s, s32 c);
char *strcat(char *to, const char *from);
u8 func_00350C40(void);
s32 func_0034E4B0(s32 scenario);
char **func_001C1AA0(s32 n);
s32 func_007D6A40(s32 character, s32 npcModel, void *id, void *handle);
s32 request_stream_or_prior_transition(s32 channel, s32 stream, s32 a);
void register_unique_render_callback_up(void (*fn)(void));
void unregister_render_callback(void (*fn)(void));
void ResultScreen_Update(void);
#else
s32 MatchPlayer_GetNames(s8 character, void *id, void *handle);
s32 func_001B98E0(s32 channel, s32 file, s32 a);
void ResultScreen_DrawPlayersPage(void);
void ResultScreen_DrawPlayersDifficulty(void);
void ResultScreen_DrawStatsPage(void);
void ResultScreen_DrawEventList(void);
#endif


#else
/* BOTH GAMES | include > results_players.h */

/* The results screen of an online game: the page with our result and the list of the other players. */

#include "common.h"
#include "ctrl.h"
#include "ver.h"
#include "object.h"
#include "result_work.h"
#include "src/game/game_flow/room_change/game_phases.h"

typedef struct {
    s16 x;
    s16 y;
} TextPos;

typedef struct {
    char v[7];
} RankLetters;

/* What the results show of a finished game. */
typedef struct {
    u8 pad0[4];
    s32 points;             /* 0x04 */
    u8 pad8[0x48 - 0x8];
    u32 events[2];          /* 0x48: a bit per event seen */
    u8 pad50[5];
    u8 bestPoints;          /* 0x55: the points are a new record */
    u8 bestTime;            /* 0x56: and the time */
    u8 rank;                /* 0x57: the time's row of the rank letters */
    u16 notes;              /* 0x58: (File 2) a bit per note to show */
} GameScore;

extern GameScore gScoreRecords;
extern ResultWork *gResultWork;
extern Character gPlayers[];
extern s32 D_003063F8[];

extern u32 D_006D9524[];
extern u32 D_006D9520[];
extern u32 D_006D9528[];
extern ScreenSprite D_006D9AE0[];
extern ScreenSprite D_006D9B28[];
extern ScreenSprite D_006D9890[];
extern ScreenSprite D_006D989C[];
extern ScreenSprite D_006D9830[];
extern ScreenSprite D_006D983C[];
extern ScreenSprite D_006D9848[];
extern ScreenSprite D_006D9A40[];
extern ScreenSprite D_006D98F0[];
extern ScreenSprite D_006D98FC[];
extern ScreenSprite D_006D9950[];
extern TextPos D_006D9C20[];
extern TextPos D_006D9A90[];
extern RankLetters D_0023AAC0;
extern s16 D_0023AAB0;
extern s16 D_0023AAB2;
extern char D_0070AAC8[];
extern char D_0070AAD0[];
extern char D_0070AAE8[];
extern char D_0070AB68[];
extern char D_0070AB20[];
#ifdef VERSION_F2
extern char gPlayersPagePercentWideFmt[];
#else
extern ScreenSprite D_006D9720[];
extern ScreenSprite D_006D975C[];
extern ScreenSprite D_006D986C[];
extern ScreenSprite D_006D9878[];
extern TextPos D_006D98C0[];
extern RankLetters D_0023AAB8;
extern char *D_0023AAA8;
extern char *D_0023AAAC;
extern s32 D_006DA310[];
extern char D_0070AAB8[];
extern char D_0070AAC0[];
extern char D_0070AAF0[];
extern char D_0070AB00[];
extern char D_0070AB38[];
extern char D_0070AB40[];
extern char D_0070AB48[];
extern char D_0070AB50[];
extern char D_0070AB58[];
extern char D_0070AB60[];
#endif

void ResultScreen_DrawFrame(void);
void ResultScreen_DrawPictureCursor(u16 n);
void ResultScreen_CountEntries(void);
u16 NpcRecord_FindIndex(u16 id);
char *get_alternate_character_name(s32 n);
char *get_scenario_name(s32 n);
char *get_mode_and_difficulty_label(s32 a);
char **get_results_heading_group(s32 n);
s32 func_0034D0C0(DrawObjFull *o);
void func_00824490(s32 character);
s32 func_008243B0(void);
s32 func_008243F0(char *id, char *handle);
void request_bank_twelve_sound_by_event(s32 n);
void configure_stream_channel_level_ramp(s32 channel, s32 level, s32 frames);
void stop_three_stream_channels(void);
void release_assets_by_key_range(s32 key, s32 n);
#ifdef VERSION_F2
char *strchr(const char *s, s32 c);
char *strcat(char *to, const char *from);
u8 func_0034D570(void);
s32 Score_FindResultPage(s32 scenario);
char **get_result_page_words(s32 n);
s32 MatchPlayer_GetNamesByCode(s32 character, s32 npcModel, void *id, void *handle);
s32 request_stream_or_prior_transition(s32 channel, s32 stream, s32 a);
void register_unique_render_callback_up(void (*fn)(void));
void unregister_render_callback(void (*fn)(void));
void ResultScreen_Update(void);
#else
s32 func_008241F0(s8 character, void *id, void *handle);
s32 start_ADXT_archive_member(s32 channel, s32 file, s32 a);
void ResultScreen_DrawPlayersPage(void);
void ResultScreen_DrawPlayersDifficulty(void);
void ResultScreen_DrawStatsPage(void);
void ResultScreen_DrawEventList(void);
#endif


#endif

#endif

#endif
