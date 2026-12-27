/* FILE 2 ONLY | online > lobby > accounts and records > account_page_f2.c */
/* NETWK.BIN, File 2: the account page of the lobby entry picked (File 1's AccountPage_Draw in
   mail_account_screens.c draws a page of the mail folders). */
#include "common.h"
#include "capcom/types_4.h"

/* match: the choosing state (NetF2Choice) as a struct of its own; as bytes or NetF2Choice mwcc gives other code */
typedef struct { u8 unk0[0x18]; s32 unk18; } NetLobbySel2;
extern NetLobbySel2 gLobbySelection[];
extern char gAccountTexts[];
extern char gAccountList[];
extern char **D_005DCE80[], **D_005DCE84[], **D_005DCD7C[];
extern char f2_D_005F9290[], f2_D_005F9298[];
extern u8 gAccountCount;
void draw_tagged_text_default_font(f32, f32, f32, u8 *);
int sprintf(char *, const char *, ...);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void draw_lobby_text(s32, s32, s8, void *);
u32 strlen(const char *);

char **D_005DCE80[4] = {
    (char **)0x24a760, (char **)0x24a764, (char **)0x24a768, (char **)0x24a76c,
};

char f2_D_005F9290[16] =
    "%s%s\0\0\0\0"
    "%2d/%2d";

/* Draws the account page of the account chosen in the menu: its text, the account's name centred at the top and its two
   amounts with their labels.
   File 2 only. */
void AccountPage_Draw(void) {
    char buf[0x20];
    char *rec;
    s32 n;
    s32 len;
    s8 *sel;
    char *name;

    sel = (s8 *)gLobbySelection;
    n = sel[7];
    draw_tagged_text_default_font(120.0f, 312.0f, 0.0f, (u8 *)gAccountTexts + n * 0x101 + 0x100D);
    draw_tagged_text_default_font(120.0f, 334.0f, 0.0f, (u8 *)gAccountTexts + n * 0x101 + 0x1A17);
    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    name = gAccountList + n * 0x104 + 0xD;
    draw_lobby_text(0x140 - (s32)(strlen(name) >> 1) * 0x14 / 2, 0x48, 0, name);
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    draw_lobby_text(0x158, 0xE8, 0, D_005DCE80[0][0]);
    rec = gAccountTexts + n * 0x21;
    sprintf(buf, f2_D_005F9290, rec + 0x2522, D_005DCD7C[0][0]);
    draw_lobby_text(0x198, 0xF8, 0, buf);
    draw_lobby_text(0x168, 0xC0, 0, D_005DCE84[0][0]);
    sprintf(buf, f2_D_005F9290, rec + 0x266C, D_005DCD7C[0][0]);
    draw_lobby_text(0x198, 0xD0, 0, buf);
    ui_draw_set_size(0x10);
    ui_draw_set_color(0);
    sprintf(buf, f2_D_005F9298, sel[7] + 1, gAccountCount);
    len = (strlen(buf) >> 1) * 0x14;
    draw_lobby_text(0x140 - len / 2, 0x120, 0, buf);
}
