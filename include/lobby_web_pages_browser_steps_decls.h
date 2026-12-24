/* BOTH GAMES | include > lobby_web_pages_browser_steps_decls.h */
#ifndef LOBBY_WEB_PAGES_BROWSER_STEPS_DECLS_H
#define LOBBY_WEB_PAGES_BROWSER_STEPS_DECLS_H

#include "common.h"

void Browser_CheckConnection(void);
void Browser_LeaveWithResult(s8 result);
void Browser_ResetToModeOne(void);
s32 Browser_RunFrame(void);
void Browser_Start(u8 mode);
void Browser_StartLeaving(void);
s32 Net_LoadOverlay(s32 mode);
s32 Net_ScreensStartStop(s32 mode); /* File 2's own start and stop of the network screens */
extern s8 bs_end_type;
void close_browser_and_restore_font(void);
void empty_network_screen_step(void);
extern s8 gOptionsFontLoaded[];
void ImgCache_Clear(void);
extern s32 gBrowserResult;
extern u8 gPathKanjiDictionary[];
extern s32 gDictionaryBuffer[];
void historyBack(void);

#endif
