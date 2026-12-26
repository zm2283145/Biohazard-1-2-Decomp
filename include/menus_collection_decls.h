#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > menus_collection_decls.h */
#ifndef MENUS_COLLECTION_DECLS_H
#define MENUS_COLLECTION_DECLS_H

#include "common.h"
#include "collection.h"
#include "demopages.h"
#include "demoui.h"
#include "menus_collection_types.h"
#include "menus_title_screen_types.h"
#include "object.h"

void CollectionChoice_Draw(void);
void CollectionChoice_RunTask(s8 *w);
void CollectionEntry_MarkUnlockedFiles(u32 i);
s32 CollectionFlagsA_IsSet(s32 row, s32 n);
s8 CollectionFlagsA_IsSetByte(s32 row, s32 n);
s8 CollectionFlagsB_IsSetByte(s32 row, s32 n);
void CollectionPictures_Enter(s32 sel);
void CollectionPreview_Enter(s32 sel);
void Collection_ClearFlag(s32 row, s32 n);
void Collection_FreeModels(s32 keep);
void Collection_LoadPictures(void);
void Collection_RequestExit(void);
void Collection_ResetView(void);
void Collection_RunTask(s8 *w);
void Collection_SetFlagBit(s32 row, s32 n);
s32 Collection_SwitchScreen(void *w);
void MovieSubtitles_Start(s32 a, s32 b, s32 c, s32 d);
void MovieSubtitles_Tick(void);
void Shop_DrawScreen(void);
void Shop_ReadPickedEntry(ShopWork *w);
void UnlockList_Build(ShopWork *l);
void clear_collection_menu_context(void);
s32 finish_scene_when_movie_ends(void);
void CollectionChoice_DrawText(void);
void func_0054D140(u8 *w, u32 i);
void fill_wheel_pictures(WheelState *s, WheelListWork *w);
void Collection_UnlockCostume(u32 i);
void func_0054D8C0(s32 n);
void func_0054D8F0(s32 bits);
void Unlock_SetFlag(s32 n);
void func_0054DC70(u8 *w, u32 i);
void func_00551840(void *task);
void func_00554870(void);
void func_0055BC70(u8 *task);
void Records_RunScreenF2(void *p, u16 pad, u16 hold);
extern MenuText2 gCollectionLayout[];
extern ShopWork *gShopWork;
void run_collection_menu_task(s8 *c);
void Options_SetFrameWait(s32 a);
s32 start_recorded_scene(s8 *rec);
s32 wait_scene_stream_ready(void);

#ifdef VERSION_F2
void Frame_RunSystemFrames(s32 n);
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
void apply_bgm_volume(s32 vol);
void apply_se_volume(s32 vol);
void func_001A83F0(void);
void func_001DAC70(void);
void func_001DAC90(void);
s32 func_0034E4B0(u16 stage);
u8 func_00350CE0(u8 id);
u32 *CollectionPicture_AddDrawPacket(u32 *p, u32 color);
s32 Viewer_SetUpCharacter(DrawObjFull *o);
void Viewer_ResetCharacter(DrawObjFull *o);
void Viewer_PoseSkeleton(DrawObjFull *o);
void draw_character_stepF2(TitleWork *w, SelectWork *s);
void draw_select_step_15F2(TitleWork *w, SelectWork *s);
void build_extra_item_lists(SelectWork *s);
void run_character_stepF2(TitleWork *w, SelectWork *s);
void Choice_HideGroup(SelectWork *w);
void Choice_HideElem84(SelectWork *w);
void Choice_ShowElem84(SelectWork *w);
void flush_dma_and_frames(void);
void CharWheel_FadeArrowF2(UiElem *e, s32 n);
s32 Scenario_IsSpecial(s32 n);
void draw_pad_settings_screen(void);
s32 fill_play_summary_menu(s32 player);
void func_00562A20(void *p, u16 pad, u16 hold, s32 how);
void func_005638A0(void);
void func_00563450(RecordWork *w);
extern MenuText D_0056B1E0[50];  /* the record lists' boxes and pictures */
extern MenuText D_0056B440[29];  /* the boxes of the records list's last page */
char *get_message_string_second(s32 id);
char **get_character_log_tab_text(void);
char *get_plain_yes_no_label_unchecked(s32 n);
void set_current_asset_registry_key(s32 id);
extern u8 *D_0023BE34;
extern f32 D_00249198;
extern f32 kWheelTwoPi;          /* a turn of 0x10000 in radians */
extern f32 D_00249210;          /* the zoom's step */
extern f32 D_00249224;
extern s32 *D_002496A0[2];
extern u32 D_002496B0;
extern u32 D_002496B4;
extern s16 D_002496B8[2][2];
extern s16 D_002496C8[2][2];      /* the two prompts' places on the records list's last page */
extern char *D_002496D0;
extern s32 D_0024AC78;              /* the interrupt handler to remove */
extern s32 D_0024B088;
extern DemoPages *D_0024B090;
extern s32 D_0028FCB8[];
/* The left stick's x and y (File 1's addresses) in the four pads' 0x30-byte records that start at gCtrl (pads 1 to 3
   at D_00306500, D_00306530, D_00306560): [p][0] is pad p's. Sized: Collection_ReadStick reads them again after
   each store, as the original does, only with their size known. */
extern s16 D_003064FC[4][0x18];
extern s16 D_003064FE[4][0x18];
extern u8 D_00308071[];
extern u8 D_00308072[];
extern u8 D_00308078[];
extern s16 D_00308080[];
extern u8 D_00308088[];
extern s16 D_0030808C[];
extern s16 D_0030808E[];
extern u8 D_00308092[];
extern u8 D_0030809A[];
extern u8 D_00311D38[];
extern u32 D_00311D40[];
extern u32 D_00311D58[];
extern u32 D_00311D80[][2];
extern u8 D_00311E18[];
extern u8 D_00311E28[];
extern u8 D_00311E38[];
extern u8 D_00311E98[];
extern u8 D_00311EA0[];
extern u32 gCollectionFlags[][5];
extern u8 D_003137B1[];
/* The unlockable list of the second screen. */
extern UnlockItem D_00565450[];
extern u8 D_00567250[];
extern char *D_005684D0[];      /* the lines under them, NULL-ended */
extern char *D_005684F0[];
extern u8 D_00568530[];
extern u8 D_00568570[], D_005685B6[], D_005685C4[];
extern SpriteBox D_00568AE0[];  /* the message box's 15 pieces */
/* A line of a character's profile on File 2's character step: where it starts and its letter size. */
typedef struct {
    s16 x, y, size;
} ProfileLine;
extern ProfileLine D_00568C20[5];
extern u8 D_0056941C[];
extern UiDef D_00569B60;        /* element 151's picture on the character step */
extern UiDef D_00569B74;        /* and on the partner step */
extern UiDef D_00569354[];         /* wheel elements 9 to 18 (select_layout_f2.c) */
extern UiDef D_00568C70[13];    /* the twelve scenarios' pictures (lists_f2.c) */
extern UiDef D_00568D74[];      /* the select screen's elements from 35 on (title_tables_f2.c) */
extern UiDef D_005692A0[9];     /* wheel elements 0 to 8 (lists_f2.c); the set-up runs on into D_00569354 */
extern const UiDef D_00569A98[];    /* element 234's picture (select_layout_f2.c) */
extern UiDef D_00569B90[];      /* elements 256 on (demo_table_data_f2.c) */
extern UiDef D_00569E00[];
extern s16 D_00569FA0[5];       /* where elements 154 to 158 sit (0: hidden): with one costume each, */
extern s16 D_00569FAA[5];       /* with a choice of costumes or picks, */
extern s16 D_00569FB4[5];       /* and when gBootInfo[6] is 0 */
extern s16 D_002496A8[2];       /* where the costume's name is written */
char **get_character_profile_text(void);
char **get_costume_names(void);
char *get_alternate_character_name(s32 n);
extern s16 D_00569F70[][2];   /* the wheel's places: position, and another value */
extern s16 D_00569F72[][2];     /* D_00569F70's second column, addressed on its own */
extern u8 D_0056A4C0[];
extern u8 D_0056A508[];          /* a choice's box, as three pairs */
extern s16 D_0056A560[];        /* each line's y */
extern s16 D_0056A5B0[];
extern u8 D_0056AB10[];         /* the sound screen's boxes (0xC apart) */
extern s16 D_0056AC20[][2];     /* each line's place */
extern u8 D_0056AC50[], D_0056ACD4[], D_0056ACE0[];
extern u8 D_0056AC98[];         /* the two answers' boxes (0xC apart) */
extern s16 D_0056ADA0[][2];     /* each line's place */
extern s16 D_0056ADA2[];        /* the first line's y */
extern s16 D_0056B010[][2];     /* the four prompts' places */
extern u8 D_0056B020[];
extern u8 D_0056B068[];
extern u8 D_0056B080[];
extern u8 D_0056B08C[];
extern s16 D_0056B108[][2];
extern s16 D_0056B120[][2];
extern s16 D_0056B130[][2];     /* its lines' places */
extern s16 D_0056B148[];
extern s16 D_0056B14A[];
extern s32 *D_0056B870[];           /* per character, the items listed under it (-1 ends) */
extern char D_0056BC80[];       /* a file name made from an entry's */
extern char D_0056C030[];       /* a path format */
extern char D_0056C040[];
extern char D_0056C050[];       /* the subtitle file's path format */
extern char D_0056C520[], D_0056C538[];
extern char D_0056C608[], D_0056C610[], D_0056C618[], D_0056C620[], D_0056C628[], D_0056C630[];
extern char D_0056C6C0[];       /* a format with two answers */
extern char D_0056C8C8[];           /* formats */
extern char D_0056C8D0[];
extern char D_0056CA10[];
extern char D_0056CA18[];
extern char D_0056CA20[];
extern char D_0056CA90[][0x100];    /* the menu's text lines */
extern char D_0056CB90[];           /* line 1 */
extern u8 gAutosaveOn[];         /* (File 2's options, +0xC6) */
extern u8 gOptionsUnsaved[];
extern u8 gSaveJustLoaded[];
#endif

#ifdef VERSION_F2
extern PlayCounts D_0031274C[];
extern MenuBox D_00567320[];
extern MenuBox D_0056734A[];
extern MenuBox D_00567360[];
extern MenuBox D_0056736E[];
extern MenuBox D_00567380[];
extern MenuBox D_0056738E[];
extern SubtitleAdd D_00568950[];
#endif

#ifdef VERSION_F2
extern UnlockFile D_0035A080[];
#endif
u32 *append_gs_image_upload_dma_packet();

#endif
#else
/* BOTH GAMES | include > menus_collection_decls.h */
#ifndef MENUS_COLLECTION_DECLS_H
#define MENUS_COLLECTION_DECLS_H

#include "common.h"
#include "collection.h"
#include "demopages.h"
#include "demoui.h"
#include "menus_collection_types.h"
#include "menus_title_screen_types.h"
#include "object.h"

void CollectionChoice_Draw(void);
void CollectionChoice_RunTask(s8 *w);
void CollectionEntry_MarkUnlockedFiles(u32 i);
s32 CollectionFlagsA_IsSet(s32 row, s32 n);
s8 CollectionFlagsA_IsSetByte(s32 row, s32 n);
s8 CollectionFlagsB_IsSetByte(s32 row, s32 n);
void CollectionPictures_Enter(s32 sel);
void CollectionPreview_Enter(s32 sel);
void Collection_ClearFlag(s32 row, s32 n);
void Collection_FreeModels(s32 keep);
void Collection_LoadPictures(void);
void Collection_RequestExit(void);
void Collection_ResetView(void);
void Collection_RunTask(s8 *w);
void Collection_SetFlagBit(s32 row, s32 n);
s32 Collection_SwitchScreen(void *w);
void MovieSubtitles_Start(s32 a, s32 b, s32 c, s32 d);
void MovieSubtitles_Tick(void);
void Shop_DrawScreen(void);
void Shop_ReadPickedEntry(ShopWork *w);
void UnlockList_Build(ShopWork *l);
void clear_collection_menu_context(void);
s32 finish_scene_when_movie_ends(void);
void CollectionChoice_DrawText(void);
void func_0054D140(u8 *w, u32 i);
void fill_wheel_pictures(WheelState *s, WheelListWork *w);
void Collection_UnlockCostume(u32 i);
void func_0054D8C0(s32 n);
void func_0054D8F0(s32 bits);
void Unlock_SetFlag(s32 n);
void func_0054DC70(u8 *w, u32 i);
void func_00551840(void *task);
void func_00554870(void);
void func_0055BC70(u8 *task);
void Records_RunScreenF2(void *p, u16 pad, u16 hold);
extern MenuText2 gCollectionLayout[];
extern ShopWork *gShopWork;
void run_collection_menu_task(s8 *c);
void func_001AEFE0(s32 a);
s32 start_recorded_scene(s8 *rec);
s32 wait_scene_stream_ready(void);

#ifdef VERSION_F2
void Frame_RunSystemFrames(s32 n);
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
void apply_bgm_volume(s32 vol);
void apply_se_volume(s32 vol);
void func_001A83F0(void);
void func_001DAC70(void);
void func_001DAC90(void);
s32 func_0034E4B0(u16 stage);
u8 func_00350CE0(u8 id);
u32 *CollectionPicture_AddDrawPacket(u32 *p, u32 color);
s32 Viewer_SetUpCharacter(DrawObjFull *o);
void Viewer_ResetCharacter(DrawObjFull *o);
void Viewer_PoseSkeleton(DrawObjFull *o);
void draw_character_stepF2(TitleWork *w, SelectWork *s);
void draw_select_step_15F2(TitleWork *w, SelectWork *s);
void build_extra_item_lists(SelectWork *s);
void run_character_stepF2(TitleWork *w, SelectWork *s);
void Choice_HideGroup(SelectWork *w);
void Choice_HideElem84(SelectWork *w);
void Choice_ShowElem84(SelectWork *w);
void flush_dma_and_frames(void);
void CharWheel_FadeArrowF2(UiElem *e, s32 n);
s32 func_0034E530(s32 n);
void draw_pad_settings_screen(void);
s32 fill_play_summary_menu(s32 player);
void func_00562A20(void *p, u16 pad, u16 hold, s32 how);
void func_005638A0(void);
void func_00563450(RecordWork *w);
extern MenuText D_0056B1E0[50];  /* the record lists' boxes and pictures */
extern MenuText D_0056B440[29];  /* the boxes of the records list's last page */
char *get_message_string_second(s32 id);
char **get_character_log_tab_text(void);
char *get_plain_yes_no_label_unchecked(s32 n);
void set_current_asset_registry_key(s32 id);
extern u8 *D_0023BE34;
extern f32 D_00249198;
extern f32 kWheelTwoPi;          /* a turn of 0x10000 in radians */
extern f32 D_00249210;          /* the zoom's step */
extern f32 D_00249224;
extern s32 *D_002496A0[2];
extern u32 D_002496B0;
extern u32 D_002496B4;
extern s16 D_002496B8[2][2];
extern s16 D_002496C8[2][2];      /* the two prompts' places on the records list's last page */
extern char *D_002496D0;
extern s32 D_0024AC78;              /* the interrupt handler to remove */
extern s32 D_0024B088;
extern DemoPages *D_0024B090;
extern s32 D_0028FCB8[];
/* The left stick's x and y (File 1's addresses) in the four pads' 0x30-byte records that start at gCtrl (pads 1 to 3
   at D_00306500, D_00306530, D_00306560): [p][0] is pad p's. Sized: Collection_ReadStick reads them again after
   each store, as the original does, only with their size known. */
extern s16 D_003064FC[4][0x18];
extern s16 D_003064FE[4][0x18];
extern u8 D_00308071[];
extern u8 D_00308072[];
extern u8 D_00308078[];
extern s16 D_00308080[];
extern u8 D_00308088[];
extern s16 D_0030808C[];
extern s16 D_0030808E[];
extern u8 D_00308092[];
extern u8 D_0030809A[];
extern u8 D_00311D38[];
extern u32 D_00311D40[];
extern u32 D_00311D58[];
extern u32 D_00311D80[][2];
extern u8 D_00311E18[];
extern u8 D_00311E28[];
extern u8 D_00311E38[];
extern u8 D_00311E98[];
extern u8 D_00311EA0[];
extern u32 gCollectionFlags[][5];
extern u8 D_003137B1[];
/* The unlockable list of the second screen. */
extern UnlockItem D_00565450[];
extern u8 D_00567250[];
extern char *D_005684D0[];      /* the lines under them, NULL-ended */
extern char *D_005684F0[];
extern u8 D_00568530[];
extern u8 D_00568570[], D_005685B6[], D_005685C4[];
extern SpriteBox D_00568AE0[];  /* the message box's 15 pieces */
/* A line of a character's profile on File 2's character step: where it starts and its letter size. */
typedef struct {
    s16 x, y, size;
} ProfileLine;
extern ProfileLine D_00568C20[5];
extern u8 D_0056941C[];
extern UiDef D_00569B60;        /* element 151's picture on the character step */
extern UiDef D_00569B74;        /* and on the partner step */
extern UiDef D_00569354[];         /* wheel elements 9 to 18 (select_layout_f2.c) */
extern UiDef D_00568C70[13];    /* the twelve scenarios' pictures (lists_f2.c) */
extern UiDef D_00568D74[];      /* the select screen's elements from 35 on (title_tables_f2.c) */
extern UiDef D_005692A0[9];     /* wheel elements 0 to 8 (lists_f2.c); the set-up runs on into D_00569354 */
extern const UiDef D_00569A98[];    /* element 234's picture (select_layout_f2.c) */
extern UiDef D_00569B90[];      /* elements 256 on (demo_table_data_f2.c) */
extern UiDef D_00569E00[];
extern s16 D_00569FA0[5];       /* where elements 154 to 158 sit (0: hidden): with one costume each, */
extern s16 D_00569FAA[5];       /* with a choice of costumes or picks, */
extern s16 D_00569FB4[5];       /* and when gBootInfo[6] is 0 */
extern s16 D_002496A8[2];       /* where the costume's name is written */
char **get_character_profile_text(void);
char **get_costume_names(void);
char *get_alternate_character_name(s32 n);
extern s16 D_00569F70[][2];   /* the wheel's places: position, and another value */
extern s16 D_00569F72[][2];     /* D_00569F70's second column, addressed on its own */
extern u8 D_0056A4C0[];
extern u8 D_0056A508[];          /* a choice's box, as three pairs */
extern s16 D_0056A560[];        /* each line's y */
extern s16 D_0056A5B0[];
extern u8 D_0056AB10[];         /* the sound screen's boxes (0xC apart) */
extern s16 D_0056AC20[][2];     /* each line's place */
extern u8 D_0056AC50[], D_0056ACD4[], D_0056ACE0[];
extern u8 D_0056AC98[];         /* the two answers' boxes (0xC apart) */
extern s16 D_0056ADA0[][2];     /* each line's place */
extern s16 D_0056ADA2[];        /* the first line's y */
extern s16 D_0056B010[][2];     /* the four prompts' places */
extern u8 D_0056B020[];
extern u8 D_0056B068[];
extern u8 D_0056B080[];
extern u8 D_0056B08C[];
extern s16 D_0056B108[][2];
extern s16 D_0056B120[][2];
extern s16 D_0056B130[][2];     /* its lines' places */
extern s16 D_0056B148[];
extern s16 D_0056B14A[];
extern s32 *D_0056B870[];           /* per character, the items listed under it (-1 ends) */
extern char D_0056BC80[];       /* a file name made from an entry's */
extern char D_0056C030[];       /* a path format */
extern char D_0056C040[];
extern char D_0056C050[];       /* the subtitle file's path format */
extern char D_0056C520[], D_0056C538[];
extern char D_0056C608[], D_0056C610[], D_0056C618[], D_0056C620[], D_0056C628[], D_0056C630[];
extern char D_0056C6C0[];       /* a format with two answers */
extern char D_0056C8C8[];           /* formats */
extern char D_0056C8D0[];
extern char D_0056CA10[];
extern char D_0056CA18[];
extern char D_0056CA20[];
extern char D_0056CA90[][0x100];    /* the menu's text lines */
extern char D_0056CB90[];           /* line 1 */
extern u8 gAutosaveOn[];         /* (File 2's options, +0xC6) */
extern u8 gOptionsUnsaved[];
extern u8 gSaveJustLoaded[];
#endif

#ifdef VERSION_F2
extern PlayCounts D_0031274C[];
extern MenuBox D_00567320[];
extern MenuBox D_0056734A[];
extern MenuBox D_00567360[];
extern MenuBox D_0056736E[];
extern MenuBox D_00567380[];
extern MenuBox D_0056738E[];
extern SubtitleAdd D_00568950[];
#endif

#ifdef VERSION_F2
extern UnlockFile D_0035A080[];
#endif
u32 *append_gs_image_upload_dma_packet();

#endif
#endif
