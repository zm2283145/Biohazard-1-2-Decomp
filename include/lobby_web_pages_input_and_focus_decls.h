/* BOTH GAMES | include > lobby_web_pages_input_and_focus_decls.h */
#ifndef LOBBY_WEB_PAGES_INPUT_AND_FOCUS_DECLS_H
#define LOBBY_WEB_PAGES_INPUT_AND_FOCUS_DECLS_H

#include "common.h"
#include "capcom/kbd.h"
#include "netwk_browser.h"

/* The right stick's 16 directions as a step across (D_005E1A60) and down (D_005E1A70) the page (Page_ScrollInput) */
extern StickSteps D_005E1A60;
extern StickSteps D_005E1A70;
/* The pointer's speed for each tilt of the left stick (copied to the stack whole): Page_Navigate (MH2's
   gPageStickSpeeds) */
typedef struct StickSpeeds {
    f32 v[4];
} StickSpeeds;
extern StickSpeeds D_005E1A50;
/* main's copy of the USB keyboard's state (usbkb.c; File 2's is at 0x0032FE00); Page_ScrollInput reads its first key */
extern UsbKbData D_003226C0;

void List_MoveCursor(u8 arg0);
void close_open_select_list(void);
void Select_Down(void);
void Select_Up(void);
void Page_ReloadOrShow(void);
s32 Page_ScrollToItem(u16 index, s8 scrollToIt);
void historyForward(void);

#endif
