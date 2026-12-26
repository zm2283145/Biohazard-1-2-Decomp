#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > uiscreen.h */
#ifndef UISCREEN_H
#define UISCREEN_H

#include "common.h"

/* InvCell and UiScreen live in inventory_ui_screen.h (the menu folder's header). */
#include "inventory_ui_screen.h"

extern UiScreen *gUiScreen;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > uiscreen.h */
#ifndef UISCREEN_H
#define UISCREEN_H

#include "common.h"

/* InvCell and UiScreen live in inventory_ui_screen.h (the menu folder's header). */
#include "inventory_ui_screen.h"

extern UiScreen *D_0023BFBC;

#endif

#else
/* BOTH GAMES | include > uiscreen.h */
#ifndef UISCREEN_H
#define UISCREEN_H

#include "common.h"
#include "inventory_ui_screen.h"

#endif

#endif
