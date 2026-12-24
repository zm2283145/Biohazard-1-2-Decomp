/* BOTH GAMES | online > lobby > web pages > input and focus > account_form_texts.c */
/* NETWK.BIN: the store for the texts of the browser's account pages.
   AccountForm_SetText files each text a page hands over under its kind and number. */
#include "common.h"
#include "collection_f2.h"
#include "account_form_texts_decls.h"

/* The texts the browser's account pages hand back, one field per kind (gBrowserAccount). */

u32 strlen(const char *);

/* Stores one text of the account form; a text longer than a short field is cut to it. */
//! @bug The length is kept in a byte, so a text of 256 characters or more counts as its length modulo 256: the copy
//! stops short of the closing zero, and the long fields' test `len > 0x100` can never be true.
// File 1 JP/US + File 2 only.
void AccountForm_SetText(s8 kind, u8 index, const char *text) {
    u8 len = strlen(text);

    if (index > 9) {
        index = 9;
    }
    switch (kind) {
    case 1:
        if (len > 14) {
            len = 14;
        }
        memcpy(gBrowserAccount->unk0, text, len + 1);
        break;
    case 2:
        if (len > 10) {
            len = 10;
        }
        memcpy(gBrowserAccount->unk11, text, len + 1);
        break;
    case 4:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk1C, text, len + 1);
        break;
    case 5:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk11D, text, len + 1);
        break;
    case 6:
        if (len > 16) {
            len = 16;
        }
        memcpy(gBrowserAccount->unk21E, text, len + 1);
        break;
    case 7:
        if (len > 97) {
            len = 97;
        }
        memcpy(gBrowserAccount->unk22F[index], text, len + 1);
        break;
    case 8:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk603[index], text, len + 1);
        break;
    case 9:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk100D[index], text, len + 1);
        break;
    case 10:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk1A17[index], text, len + 1);
        break;
    case 11:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk2421, text, len + 1);
        break;
    case 12:
        if (len > 32) {
            len = 32;
        }
        memcpy(gBrowserAccount->unk2522[index], text, len + 1);
        break;
    case 13:
        if (len > 32) {
            len = 32;
        }
        memcpy(gBrowserAccount->unk266C[index], text, len + 1);
        break;
    case 14:
        if (len > 14) {
            len = 14;
        }
        memcpy(gBrowserAccount->unk27B6, text, len + 1);
        break;
    case 15:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk27C7, text, len + 1);
        break;
    case 16:
        if (len > 2) {
            len = 2;
        }
        memcpy(gBrowserAccount->unk28C8[index], text, len + 1);
        break;
    case 17:
        if (len > 4) {
            len = 4;
        }
        memcpy(gBrowserAccount->unk28E6[index], text, len + 1);
        break;
    case 18:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk2918[index], text, len + 1);
        break;
    case 19:
        break;
    }
}
