/* The lobby's web browser (the web_pages folders): the blocks of its work that most of its files reach. They are
   bytes here; adding_page_items.c and File 2's pointer_and_keys_f2.c see them through their own structs. */
#ifndef WEB_PAGES_H
#define WEB_PAGES_H

#include "common.h"

extern u8 *D_0023C090;              /* the browser's state, in its work */
extern u8 *D_0023C094;              /* the dialogs' state, in its work; +2: the menu's chosen line; +0x20: the page's
                                       chosen item */
extern u8 *gPersonalDataEdit;

#endif
