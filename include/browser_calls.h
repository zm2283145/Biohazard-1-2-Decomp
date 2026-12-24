/* BOTH GAMES | include > browser_calls.h */
#ifndef BROWSER_CALLS_H
#define BROWSER_CALLS_H

#include "common.h"

/* Calls into the web browser's code that the files of web_pages/ share. Declared once, here; capcom/browser.h
   includes this header too. */
int BsSetRenderState(s32 state, u32 value); /* passes on only render states 1 and RS_BG_COLOR */
void MoveAndTransSet(void);                 /* queues the browser's draw layers for this frame */
void To_QuitMain_Init(u8 mode);

#endif
