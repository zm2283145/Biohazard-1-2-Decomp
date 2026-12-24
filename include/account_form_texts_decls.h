/* BOTH GAMES | include > account_form_texts_decls.h */
#ifndef ACCOUNT_FORM_TEXTS_DECLS_H
#define ACCOUNT_FORM_TEXTS_DECLS_H

#include "common.h"

typedef struct {
char unk0[0xF];
u8 padF[0x11 - 0xF];
char unk11[0xB];
char unk1C[0x101];
char unk11D[0x101];
char unk21E[0x11];
char unk22F[10][0x62];
char unk603[10][0x101];
char unk100D[10][0x101];
char unk1A17[10][0x101];
char unk2421[0x101];
char unk2522[10][0x21];
char unk266C[10][0x21];
char unk27B6[0xF];
u8 pad27C5[0x27C7 - 0x27C5];
char unk27C7[0x101];
char unk28C8[10][0x3];
char unk28E6[10][0x5];
char unk2918[10][0x101];
} NetBsForm;
extern NetBsForm *gBrowserAccount;

#endif
