/* BOTH GAMES | include > menus_collection_f2_decls.h */
#ifndef MENUS_COLLECTION_F2_DECLS_H
#define MENUS_COLLECTION_F2_DECLS_H

#include "common.h"
#include "boot_info.h"
#include "collection.h"
#include "menus_collection_types.h"

void draw_transition_panel_10(void);
void set_active_font_draw_order(s32 a);
void draw_scrolling_menu_background(void);
void Viewer_DrawCharacters(void);
/* match: Collection_SwitchScreen passes its screen to these, as the original does, so they have no prototypes here. */
void CollectionScreen4_Leave();
void CollectionScreen5_Leave();
void CollectionScreen6_Leave();
void Collection_BuffersReadyHook(void);
void Viewer_Start(s32 a);
void return_to_main_menu();
void func_001DAC60(void);
void Shop_DrawTitle();
void Viewer_UpdateCamera(void);
void start_timed_text(s32 a);
void func_001C2920(void);
void TimedText_Update(void);
void advance_queued_text_lifetimes(void);
extern u32 D_003130BC[];
extern u32 D_003130D8[][5]; /* 0xA0 flags per row */
extern s32 gCollectionFonts[];
s32 Movie_IsRunning(void);
void stop_stream_channel_after_backend_noop(s32 n);
extern u8 *D_0031381C[];
s32 restore_channel_level_and_unpause(s32 a);
s32 query_stream_channel_start_ready(s32 a);
void conditionally_release_stream_start_wait(s32 a);
void register_unique_render_callback_up(void (*fn)(void));
void func_001AEDF0(void);
void start_voice_member_5_stream(s32 a, s32 b);
void reset_data_check_state(void);
void reset_update_patch_pointers(void);
char **get_sound_settings_text(void);
s32 sceGsSyncPath(s32 mode, u16 timeout);
void flPADDestroy(void);
void DisableDmac(s32 ch);
s32 DisableIntc(s32 ch);
void end_movie_playback(void);
s32 sceCdInit(s32 mode);
void LoadExecPS2(const char *name, s32 argc, char **argv);
void prepare_stream_channel_afs_start(s32 stream, s32 a, s32 name, s32 b);
void Movie_StartOpeningOnce(void);
void Ending_Start(s32 n);
void Movie_PlayOpening(s32 english);
void restart_stream_backend(s32 n);
void load_scenario_env_archive(s32 scenario);
void Movie_PlayMessageMoviesF2(void);
void set_text_no_shadow(s32 a);
char **get_character_log_sp_item_text(void);
char *func_001C1EC0(s32 id);
char *func_001C1EF0(s32 id);
char *decode_event_list_text(s32 id, s32 i);
void Save_GetTallyPercents(u8 player, u8 *out);
void Movie_Destroy(void);
extern ShopWork *gShopWork;
extern f32 D_00568730[3];
extern char *kShopPrompts[]; /* three prompts */
extern s32 D_00565FA4[];
extern char D_0056BC40[]; /* the screen's picture file */
void Collection_SetFlag(s32 a, s32 b, s32 c);
extern MenuText2 gCollectionLayout[];
extern u8 D_00565F18[];
extern char *D_00568488[]; /* the yes/no prompt's three lines */
extern char *kShopObtained[];
extern char *kShopListPtsUnit[];
extern u8 D_00568870[2][5][2]; /* dim and lit tabs */
extern char D_0056BF10[];
void CollectionPictures_Enter(s32 sel);
void CollectionPreview_Enter(s32 sel);
s8 CollectionFlagsA_IsSetByte(s32 kind, s32 id);
s8 CollectionFlagsB_IsSetByte(s32 kind, s32 id);
void Shop_DrawList(ShopWork *w);
void Shop_DrawPoints();
void func_0054DC70(u8 *w, u32 i);
extern u16 D_0056493C[]; /* gShopMovies's count */
extern ShopShow D_00249698; /* shown after entry 0x89 */
extern UiBox D_00568890[];
extern s32 D_0024B07C; /* the gShopMovieScenes entry being shown (-1) */
void Options_SetFrameWait(s32 a);
void initialize_model_part_record_arena(s32 a);
void draw_queued_messages(void);
s32 play_sound_table_entry(s32 a, s32 b);
void Collection_RequestExit(void);
void Shop_BackToState2(ShopWork *w);
void CollectionChoice_DrawText(void);
void Collection_UnlockCostume(u32 i);
void CollectionEntry_MarkUnlockedFiles(u32 i);
void Collection_UnlockEntry(u32 n);
void UnlockList_Build(ShopWork *w);
void MovieSubtitles_Start(s32 a, s32 b, s32 c, s32 d);
void MovieSubtitles_Tick(void);
s32 start_recorded_scene();
s32 finish_scene_when_movie_ends(void);
s32 wait_scene_stream_ready(void);
void Lists_StopMusicAndMovie(void);
void draw_shaded_boxes();
extern char D_0056BFD8[]; /* a setting's format */
extern char *kShopPlayKey[];
extern char *kShopStopKey[];
extern char *kShopBgmPlaying[];
extern char *kShopNotEnoughPoints[];
extern char *kShopYesNo[];
extern char *kShopBuyQuestion[];
extern char *kShopBuyPtsUnit[];
extern char *kShopPlaying[];
extern char *kShopOkKey[];
extern char D_0056BF60[]; /* the cost's format */
extern s16 D_00569FBE[];  /* the scenario step's four header pieces' x (0: hidden) for file 0 */
extern u32 D_00569FC8[];  /* description colours */
extern char D_0056C360[]; /* " " */
extern char D_0056C368[]; /* the item count's format */
extern UiDef D_00568DB0[];
char **get_button_action_names(void);
char ***get_button_layout_lists(void);
extern MenuText D_0056A650[]; /* the controller settings screen's boxes */
extern TextSpan D_0056A5D0[]; /* its texts' places */
extern u32 D_0056A8C0[];      /* the button layout's colour, per layout */
char **get_achievement_list_text(void);
char *get_message_table_entry_text(s32 id);
char **func_001C1A40(s32 n);
extern char *D_00568C40[];  /* debug: scenario names */
extern UiDef D_00569CBC[];      /* the difficulty step's two fading pictures */
extern UiDef D_00569DAC[];      /* the partner step's, in select state 0xC */
extern UiDef D_00569DD4[];      /* the partner step's, otherwise */
extern f32 D_002491B0;          /* how far a select row opens or closes each frame */
char *func_001C17A0(s32 n);
char **get_difficulty_names(void);

/* The play summary page (fill_play_summary_menu): its texts, the two shares it asks SUBMAIN for, its formats and
   the system save's columns it reads. */
char **get_character_log_basic_text(void);
void get_count_percents(u8 player, u8 *out);
void get_shot_tally_percents(u8 player, u8 *out);
extern char D_0056C730[];
extern char D_0056C740[];
extern char D_0056C750[];
extern char D_0056C790[];
extern char D_0056C7D0[];
extern char D_0056C800[];
extern char D_0056C840[];
extern char D_0056C880[];
extern char D_0056C8B0[];
extern char D_0056C8B8[];
extern char D_0056C8C0[];
extern u8 D_00311E10[];             /* per player (0x964 apart): the play time, in frames */
extern u8 D_00311E14[];             /* per player: the distance */

extern u16 D_00564938[];        /* per shop list, how many entries it has */
extern u8 D_00565FE0[];         /* the unlocked items' pictures (record_tables_f2.c) */
extern MenuText2 D_00567240;    /* the unlocked item's picture as it starts */

#endif
