/* BOTH GAMES | include > menus_collection_f1_decls.h */
#ifndef MENUS_COLLECTION_F1_DECLS_H
#define MENUS_COLLECTION_F1_DECLS_H

#include "common.h"
#include "demopages.h"
#include "menus_collection_types.h"

s32 flReloadTexture(s32 n, s32 *handles);
/* A menu's per-frame step: state gCollectionMenuState[0] 0 runs dispatch_collection_state on it, 1 advances c[1]. */
extern u8 gCollectionMenuState[];
void clear_message_queue(void);
extern u32 gSystemSaveSeen[][8]; /* gSystemSave.seen */
extern RecordLine gSoundRows[];
extern MenuPos gRecordsTextPlaces[];
extern MenuText gRecordsPageBoxes[];   /* the record page's boxes: 20, the five tabs lit, 10 more, the scroll bar's
piece */
extern u32 gMenuBoxColour; /* a box's colour, and the picked one's */
extern u32 gMenuBoxLitColour;
extern MenuPos gDiscSourceTextPlaces[]; /* where each line's text goes */
extern MenuText gDiscSourceBoxes[]; /* the boxes (6, one lit, the rest) */
extern MenuText gDiscSourceLitBox[];
extern MenuText gDiscSourceDvdBox[];
extern MenuText gDiscSourceHddBox[];
extern MenuText gDiscSourceOtherPieces[];
extern char *gDiscSourcePromptsSecondLine[][2]; /* ... and (second) */
extern DemoPages *gInstallPages;
extern char *gInstallTitle; /* the page's heading */
void clear_session_byte_3243CD(void);
extern u8 gUnsavedChanges[];
extern s16 gOptionsTextPlaces[][2];
extern s16 gOptionsTextPlacesHdd[][2];
void Frame_RunSystemFrames(s32 n);
extern char *gOptionsLines[];
extern u32 gPadLayoutColours[]; /* the layout diagram's colour, per layout */
s32 request_stream_or_prior_transition(s32 a, s32 b, s32 c);
void apply_stereo_mono_option(s32 sound);
void apply_bgm_volume(s32 vol);
void apply_se_volume(s32 vol);
void Brightness_DrawTint(void);
extern char *gPositionLines[]; /* the lines */
void set_screen_adjust(s32 x, s32 y);
extern MenuPos gSaveLoadTextPlaces[]; /* each line's place */
extern u8 gAutosaveOn[]; /* auto save is on */
extern f32 gInstallBarDotsPerPercent;
extern PagePos gInstallHelpPlaces[2];
extern char *gInstallProgressTitle;
extern char gRecordPageLines[][0x100]; /* the record page's lines */
extern char *gScenarioNamesJapanese[]; /* per scenario, two pieces of its name */
extern char *gScenarioNamesEnglishPadded[];
extern char *gScenarioNamesEnglish[];
extern u8 D_00306645[];
extern char kRecDistanceFormat[];
extern char kRecPercentFormat[];
extern char kRecTimesFormat[];
extern char kRecTextFormat[];
char *decode_description_name(s32 n); /* a description's name */
extern char kRecScenarioLineFormat[];
/* Bit `bit` of player who's (-1: the first) two 256-bit sets. */
extern u32 gCollectionOnSaleBits[][8];
extern s32 D_003063F8[]; /* buttons repeating */
extern u16 gCollectionListSizes[]; /* per list: its entries */
extern RecordPage gSoundRowPages[];
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
/* A white box at gWindowRects[k] that shrinks to its centre as f closes (a quarter of its width per hold
step, a third of its height per wait step, 2 high at last), drawn in f's alpha. */
extern MenuRect gWindowRects[];
extern char gNumberText[]; /* the count being formatted */
extern char *gCountColourTag[]; /* and what goes before it */
extern RecordPages gPicturePages[];
extern char **gCostumeCaptions[]; /* per record: its text's lines, NULL-ended */
extern char **gCostumeNotes[]; /* per record: its second text */
extern char *gColourTags[]; /* before a line and the cost: full width spaces */
extern char **gEntryDescriptions[]; /* per record bit: its text's lines, NULL ends */
void RecordsPage_Draw(DemoScreenWork *work);
extern char *gBoughtMark[];
extern char *gPointsUnit[]; /* the cost's unit */
void clear_voice_archive_slot_bytes(void);
extern RecordList gMovieGroupLists[];
extern RecordGroup gMovieGroups[];
extern u8 gCategoryTabs[2][5][2]; /* dim and lit tabs */

/* A record's place in the second list's groups (0xA bytes): its group and the lines it adds. */
typedef struct {
    s16 group;              /* 0x0 */
    s16 n;                  /* 0x2 */
    s16 line[3];            /* 0x4 */
} RecordPlace;
extern u16 gCollectionMovieCount[];
extern RecordEntry gCollectionMovies[59];      /* record_tables_f1.c */
extern RecordPlace gMovieGroupPlaces[59];

#endif
