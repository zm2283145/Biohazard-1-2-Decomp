/* BOTH GAMES | online > lobby > web pages > input and focus > choosing_an_item.c */
/* NETWK.BIN: choosing an item of the browser's page.
   PageObj_Activate decides by the item's type whether it can take the focus. */
#include "common.h"
#include "netwk_browser.h"
#include "online_lobby_network_settings_decls.h"

/* The members of a page item this file reads. */
typedef struct {
    u8 kind;                        /* 0x00 */
    u8 unk1;
    u8 type;                        /* 0x02 */
    u8 unk3[0x60 - 3];
    u8 *target;                     /* 0x60 */
} NetBsLink;

s32 Page_ScrollToItem(u16 item, s32 scrollToIt);
int strcmp(const u8 *, const u8 *);

/* Gives the item the focus, and returns 1 from the caller when Page_ScrollToItem took it. */
#define FOLLOW_ITEM(item, scrollToIt) \
    gBrowserWork->cursorOnLink = 1; \
    if (scrollToIt) { \
        play_cursor_sound(); \
    } \
    if (Page_ScrollToItem(item, scrollToIt) != 0) { \
        return 1; \
    }

/* Gives page item number item the focus when it can be chosen: 1 when it did. With scrollToIt set it plays the
   moved-cursor sound and scrolls the item into view; with 0 an item below or right of the unscrolled view is
   refused.
   File 1 JP/US + File 2 only.
   Both games. */
s32 PageObj_Activate(u16 item, s32 scrollToIt) {
    NetBsLink *link = (NetBsLink *)gBrowserWork->pageObj[item];
    NetBsLink *prev;

    switch (link->type) {
    case 13:
        switch (link->kind) {
        case 3:
        case 5:
            FOLLOW_ITEM(item, scrollToIt);
        }
        return 0;
    case 17:
    case 18:
        if (*link->target != 0) {
            FOLLOW_ITEM(item, scrollToIt);
        }
        return 0;
    case 8:
        if (link->kind != 11) {
            return 0;
        }
        /* fallthrough */
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        FOLLOW_ITEM(item, scrollToIt);
        return 0;
    case 2:
        prev = (NetBsLink *)gBrowserWork->pageObj[item - 1];
        if (prev != NULL && prev->kind != 0 && strcmp(prev->target, link->target) == 0) {
            return 0;
        }
        FOLLOW_ITEM(item, scrollToIt);
        return 0;
    }
    return 0;
}
