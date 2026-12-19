/* FILE 2 ONLY | engine > not sorted yet > stubs_f2.c */
/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. */
#include "common.h"
#include "options.h"

extern char **gCostumeNames[];
extern char **gCharacterProfileTexts[];
extern s32 gOptionsMenuTexts[];
extern char **gButtonActionNames[];
extern char **gButtonLayoutLists[];
extern s32 gBrightnessScreenTexts[];
extern s32 gScreenAdjustTexts[];
extern s32 gHddSettingsTexts[];
extern char **gDifficultyNames[];     /* per language: the difficulty names */
extern char **gExtraRuleNames[];     /* per language: the extra rule names */
extern s32 gQuitConfirmTexts[];
extern char **gButtonHintTexts[];
extern char **gInGameOptionsTexts[];
extern s32 gSaveConfirmTexts[];
extern char **gAchievementListTexts[];
extern char **gCharacterLogBasicTexts[];
extern s32 gCharacterLogScenarioTexts[];
extern s32 gCharacterLogAchievementTexts[];
extern s32 gCharacterLogSpItemTexts[];
extern s32 gCharacterLogMenuTexts[];
extern char **gCharacterLogTabTexts[];
extern char **gViolenceWarningTexts[];
extern s32 gClays;
extern s32 D_00281E08[];
extern s32 gSoundSettingsTexts[];
extern s32 gSaveLoadSettingsTexts[];
extern s32 gCharacterLogBattleTexts[];
extern u8 D_00307FD0[];
s32 f2_func_001AD420();
s32 SdrSendReq();
s32 func_001AD1B0();
s32 boot_sequence_step();
void reset_data_check_state();

/* Stores how many vertical blanks each frame waits for.
   File 2 only. */
void set_frame_wait(s32 x) {
    D_00281E08[0] = x;
}

/* Stores a value in a graphics state word.
   File 2 only. */
void func_001A0990(s32 x) {
    gClays = x;
}

/* Returns 1.
   File 2 only. */
s32 func_001A8A90(void) {
    return 1;
}

/* Returns 0.
   File 2 only. */
s32 func_001AC0A0(void) {
    return 0;
}

/* Empty function.
   File 2 only. */
void func_001AC0B0(void) {
}

/* Empty function.
   File 2 only. */
void func_001AC0C0(void) {
}

/* Empty function.
   File 2 only. */
void func_001AC0D0(void) {
}

/* Empty function.
   File 2 only. */
void func_001AC0E0(void) {
}

/* Empty function.
   File 2 only. */
void func_001AC0F0(void) {
}

/* Sends the queued sound commands to the driver (calls SdrSendReq).
   File 2 only. */
s32 func_001AC140(s32 arg0) {
    return SdrSendReq(arg0);
}

/* Calls func_001AD1B0 and returns its result.
   File 2 only. */
s32 func_001AC9C0(void) {
    return func_001AD1B0();
}

/* Clears byte 0xD of the options.
   File 2 only. */
void func_001AEDF0(void) {
    gOptions.unkD = 0;
}

/* Empty function.
   File 2 only. */
void func_001AF180(void) {
}

/* Returns byte 0xB of the options.
   File 2 only. */
u8 func_001B0420(void) {
    return gOptions.unkB;
}

/* Empty function.
   File 2 only. */
void func_001B3450(void) {
}

/* Empty function.
   File 2 only. */
void func_001B3800(void) {
}

/* Empty function.
   File 2 only. */
void func_001B3810(void) {
}

/* Returns 0.
   File 2 only. */
s32 func_001B3820(void) {
    return 0;
}

/* Empty function.
   File 2 only. */
void func_001B7A80(void) {
}

/* Calls File 2's stop_stream_channel with the same arguments.
   File 2 only. */
s32 func_001B98E0(s32 arg0, s32 arg1, s32 arg2) {
    return f2_func_001AD420(arg0, arg1, arg2);
}

/* Empty function.
   File 2 only. */
void func_001BA950(void) {
}

/* Returns a boot state byte.
   File 2 only. */
u8 func_001BBD90(void) {
    return D_00307FD0[0];
}

/* Calls reset_data_check_state.
   File 2 only. */
void func_001BC1A0(void) {
    reset_data_check_state();
}

/* Runs one step of the boot sequence.
   File 2 only. */
s32 func_001BC6C0(s32 arg0) {
    return boot_sequence_step(arg0);
}

/* Empty function.
   File 2 only. */
void func_001BFBE0(void) {
}

/* Returns the current language's entry of gOptionsMenuTexts.
   File 2 only. */
s32 get_options_menu_text(void) {
    return gOptionsMenuTexts[gOptions.unk3D];
}

/* Returns the current language's list of the controller settings' action names (appeal shift, reload, move/select
   ...) (read from the disc).
   File 2 only. */
char **get_button_action_names(void) {
    return gButtonActionNames[gOptions.unk3D];
}

/* Returns the current language's list of six lists of three button actions in different orders (read from the disc).
   File 2 only. */
char **get_button_layout_lists(void) {
    return gButtonLayoutLists[gOptions.unk3D];
}

/* Returns the current language's entry of gBrightnessScreenTexts.
   File 2 only. */
s32 get_brightness_screen_text(void) {
    return gBrightnessScreenTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gScreenAdjustTexts.
   File 2 only. */
s32 get_screen_adjust_text(void) {
    return gScreenAdjustTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gSoundSettingsTexts.
   File 2 only. */
s32 get_sound_settings_text(void) {
    return gSoundSettingsTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gSaveLoadSettingsTexts.
   File 2 only. */
s32 get_save_load_settings_text(void) {
    return gSaveLoadSettingsTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gHddSettingsTexts.
   File 2 only. */
s32 get_hdd_settings_text(void) {
    return gHddSettingsTexts[gOptions.unk3D];
}

/* Returns the current language's list of NORMAL, TYPE-B ... TYPE-F (read from the disc).
   File 2 only. */
char **get_costume_names(void) {
    return gCostumeNames[gOptions.unk3D];
}

/* Returns the current language's list of a character's profile (name, job, age, height and weight) (read from the
   disc).
   File 2 only. */
char **get_character_profile_text(void) {
    return gCharacterProfileTexts[gOptions.unk3D];
}

/* Returns the difficulty names in the current language (the save summary shows the saved one).
   File 2 only. */
char **get_difficulty_names(void) {
    return gDifficultyNames[gOptions.unk3D];
}

/* Returns the extra rule names (default, no partner, infinity, nightmare) in the current language.
   File 2 only. */
char **get_extra_rule_names(void) {
    return gExtraRuleNames[gOptions.unk3D];
}

/* Returns the current language's entry of gQuitConfirmTexts.
   File 2 only. */
s32 func_001C1D40(void) {
    return gQuitConfirmTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gButtonHintTexts.
   File 2 only. */
char **get_button_hint_text(void) {
    return gButtonHintTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gInGameOptionsTexts.
   File 2 only. */
char **get_in_game_options_text(void) {
    return gInGameOptionsTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gSaveConfirmTexts.
   File 2 only. */
s32 func_001C1DA0(void) {
    return gSaveConfirmTexts[gOptions.unk3D];
}

/* Returns the current language's list of achieved items and obtained SP items, CHARACTER, DIFFICULTY, PLAY TIME
   (read from the disc).
   File 2 only. */
char **get_achievement_list_text(void) {
    return gAchievementListTexts[gOptions.unk3D];
}

/* Returns the current language's list of basic data: play time, result points, moved distance, survival rate (read
   from the disc).
   File 2 only. */
char **get_character_log_basic_text(void) {
    return gCharacterLogBasicTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gCharacterLogScenarioTexts.
   File 2 only. */
s32 get_character_log_scenario_text(void) {
    return gCharacterLogScenarioTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gCharacterLogBattleTexts.
   File 2 only. */
s32 get_character_log_battle_text(void) {
    return gCharacterLogBattleTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gCharacterLogAchievementTexts.
   File 2 only. */
s32 get_character_log_achievement_text(void) {
    return gCharacterLogAchievementTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gCharacterLogSpItemTexts.
   File 2 only. */
s32 get_character_log_sp_item_text(void) {
    return gCharacterLogSpItemTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gCharacterLogMenuTexts.
   File 2 only. */
s32 get_character_log_menu_text(void) {
    return gCharacterLogMenuTexts[gOptions.unk3D];
}

/* Returns the current language's list of tab names: basic, battle and cooperation, scenario (read from the disc).
   File 2 only. */
char **get_character_log_tab_text(void) {
    return gCharacterLogTabTexts[gOptions.unk3D];
}

/* Returns the current language's list of 'this game contains violent scenes and grotesque expressions' (read from
   the disc).
   File 2 only. */
char **get_violence_warning_text(void) {
    return gViolenceWarningTexts[gOptions.unk3D];
}

/* Returns 0.
   File 2 only. */
s32 func_001C50A0(void) {
    return 0;
}

/* Empty function.
   File 2 only. */
void func_001CCB60(void) {
}

/* Empty function.
   File 2 only. */
void func_001CCB70(void) {
}

/* CngExitSession: in-game network library, exit session.
   Empty function.
   File 2 only. */
void CngExitSession(void) {
}

/* Empty function.
   File 2 only. */
void func_001D30E0(void) {
}
