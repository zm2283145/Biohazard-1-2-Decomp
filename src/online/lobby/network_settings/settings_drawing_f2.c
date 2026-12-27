/* FILE 2 ONLY | online > lobby > network settings > settings_drawing_f2.c */
/* NETWK.BIN, File 2: the settings screens' drawing that differs from the shared settings_drawing.c: the two settings
   entries with their device, the line printer that puts the card slot's number in a line, and the copy that shortens
   long names for display. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_yn.h"
#include "capcom/yn.h"
#include "options.h"
#include "collection_f2.h"
#include "sce.h"
#include "netwk_ext_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "settings_drawing_f2_decls.h"

void Yn_CopyShortened(u8 *dst, u8 *src, s32 max);
s32 yn_mc_get_current(u8 *);

/* match: the name the card's setting n was read under, netcnf.data[n].attachIfc, added up in this order (the member
   access adds in another order) */
#define SETTING_NAME(n) ((char *)gNetSettingsWork + (n) * 0x1340 + 0xAF00)

char f2_D_005FC610[24] = "\220\332\221\261\213@\212\355:\216g\227p\202\305\202\253\202\334\202\271\202\361";

char D_005FC628[] = "\220\332\221\261\213@\212\355:%s/%s";

char D_005FC870[32] = "        \220\332\221\261\213@\212\355  %s/%s";

char f2_D_005FC890[32] = "        \216g\227p\202\305\202\253\202\334\202\271\202\361";

char D_005FC8B0[32] = "  \220\332\221\261\213@\212\355\202\314\217\332\215\327  %s";

char D_005FC8D0[32] = "    \203\206\201[\203U\201[\202h\202c  %s";

char D_005FC8F0[32] = "    \203z\203X\203g\203l\201[\203\200  %s";

char f2_D_005FC910[32] = "    \202h\202o\203A\203h\203\214\203X  %s";

char f2_D_005FC930[32] = "    \203l\203b\203g\203}\203X\203N  %s";

char D_005FC950[32] = "\203f\203t\203H\203\213\203g\203\213\201[\203^  %s";

char D_005FC970[32] = "\203v\203\211\203C\203}\203\212\202c\202m\202r  %s";

char D_005FC990[24] = "\203Z\203J\203\223\203_\203\212\202c\202m\202r  %s";

#include "netwk_connection_text.h"

char D_005FC5F8[] = NET_TEXT_NOT_AVAILABLE;

/* Draws the two settings entries shown (greyed when not usable) and, once there are two or more, the device chosen.
   File 2 only. */
void yn_connect_font_sub(void) {
    char name[256];
    char text[256];
    char *found;
    s32 i;
    s32 idx;
    u8 *dev;
    s32 off; /* match: the offset is its own local so that the sum reads it first (addu a0,v0,a0) */

    yn_set_pal(0x80808080);
    for (i = 0; i < 2; i++) {
        if (gNetSettingsWork->unk1E + i >= gNetSettingsWork->entryCount) {
            break;
        }
        idx = gNetSettingsWork->listTop + i;
        if (gNetSettingsWork->entries[idx].id == -1) {
            yn_set_pal(0x80000080);
        } else if (gNetSettingsWork->entries[idx].state == 1 && HAS_PHONE((u8 *)gNetSettingsWork + idx * 0x1340) != 0 &&
                   IFC_TYPE((u8 *)gNetSettingsWork + idx * 0x1340) == 2 &&
                   PPPOE((u8 *)gNetSettingsWork + idx * 0x1340) == 0xFF) {
            yn_set_pal(0x80000080);
        } else if (gNetSettingsWork->entries[idx].state == 2) {
            yn_set_pal(0x80404040);
        }
        found = yn_netcnf_search_usr_name((YnNetcnf *)gNetSettingsWork->unk1180,
                                          SETTING_NAME(gNetSettingsWork->listTop + i));
        if (found == 0 || gNetSettingsWork->entries[gNetSettingsWork->listTop + i].state == 2) {
            yn_set_pal(0x80000080);
            strcpy(name, D_005FC5F8);
        } else {
            Yn_CopyShortened((u8 *)text, (u8 *)found, 0x2C);
            yn_utf8_to_sjis(name, text);
        }
        sprintf(text, D_005FDD48, (i + 1) + gNetSettingsWork->listTop, name);
        yn_printf(0x2C, i * 0x1A + 0xCC, text);
        yn_set_pal(0x80808080);
    }
    if (gNetSettingsWork->listDetail >= 2) {
        s32 n = gNetSettingsWork->cursor;
        s32 st = gNetSettingsWork->entries[n].state;

        if (st == 0 || (st == 1 && (off = n * 0x1340, dev = (u8 *)(off + (s32)gNetSettingsWork), HAS_PHONE(dev) != 0) &&
                        IFC_TYPE(dev) == 2 && PPPOE(dev) == 0xFF)) {
            strcpy(name, f2_D_005FC610);
        } else {
            sprintf(name, D_005FC628, gNetSettingsWork->entries[n].name, gNetSettingsWork->entries[n].vendor);
        }
        yn_printf(0x2C, 0x109, name);
    }
}

/* The summary of the chosen connection settings: its name, kind, login or addresses.
   File 2 only. */
void yn_dialog_font_setting(void) {
    char raw[512];
    char text[512];
    YnEntry *e;
    NetcnfData *config;
    s32 kind;
    s32 y;
    u8 *dev;
    s32 off; /* match: the offset is its own local, so that the sum reads it first */

    y = 0x82;
    e = &gNetSettingsWork->entries[gNetSettingsWork->cursor];
    config = (NetcnfData *)e->config;
    if (e->state == 1 &&
        ((off = gNetSettingsWork->cursor * 0x1340, dev = (u8 *)(off + (s32)gNetSettingsWork), HAS_PHONE(dev) == 0) ||
         IFC_TYPE(dev) != 2 || PPPOE(dev) != 0xFF)) {
        sprintf(raw, D_005FC870, e->name, e->vendor);
        Yn_CopyForPrint(text, (u8 *)raw, 0x2E);
    } else {
        yn_set_pal(0x80000080);
        strcpy(text, f2_D_005FC890);
    }
    yn_set_pal(0x80808080);
    yn_printf(0x44, y, text);
    y += 0x19;
    if (config != 0 && e->state == 1 &&
        (e->state != 1 ||
         (off = gNetSettingsWork->cursor * 0x1340, dev = (u8 *)(off + (s32)gNetSettingsWork), HAS_PHONE(dev) == 0) ||
         IFC_TYPE(dev) != 2 || PPPOE(dev) != 0xFF)) {
        switch (config->phyConfig) {
        case 1:
            kind = 0;
            break;
        case 2:
            kind = 1;
            break;
        case 3:
            kind = 2;
            break;
        case 5:
            kind = 3;
            break;
        case 6:
            kind = 4;
            break;
        }
        sprintf(raw, D_005FC8B0, D_005EBD50[kind]);
        Yn_CopyForPrint(text, (u8 *)raw, 0x2C);
        yn_printf(0x44, y, text);
        y += 0x19;
        if (config->pppoe == 1) {
            Yn_CopyForPrint(raw, (u8 *)config->authName, 0x1C);
            sceNetcnfifConvAuthname(raw, text, 0x100);
            sprintf(raw, D_005FC8D0, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
        } else if (config->dhcp == 1) {
            if (config->dhcpHostname[0] == 0) {
                strcpy(raw, D_005FA330);
            } else {
                Yn_CopyForPrint(raw, (u8 *)config->dhcpHostname, 0x1C);
            }
            sprintf(text, D_005FC8F0, raw);
            yn_printf(0x44, y, text);
            y += 0x19;
        } else if (config->address[0] != 0) {
            yn_dialog_font_ip_sub((u8 *)text, (u8 *)config->address);
            sprintf(raw, f2_D_005FC910, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
            yn_dialog_font_ip_sub((u8 *)text, (u8 *)config->netmask);
            sprintf(raw, f2_D_005FC930, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
            yn_dialog_font_ip_sub((u8 *)text, (u8 *)config->gateway);
            sprintf(raw, D_005FC950, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
        }
        if (config->dns1Address[0] == 0) {
            strcpy(raw, D_005FA330);
        } else {
            yn_dialog_font_ip_sub((u8 *)raw, (u8 *)config->dns1Address);
        }
        sprintf(text, D_005FC970, raw);
        yn_printf(0x44, y, text);
        if (config->dns2Address[0] == 0) {
            if (config->dns1Address[0] == 0) {
                strcpy(raw, D_005FA330);
            } else {
                strcpy(raw, D_005FDDC8);
            }
        } else {
            yn_dialog_font_ip_sub((u8 *)raw, (u8 *)config->dns2Address);
        }
        sprintf(text, D_005FC990, raw);
        yn_printf(0x44, y + 0x19, text);
    }
}

/* Draws a message line; a D_005FC9A8 mark in it is replaced by the card slot's number (converted unless
   gOptions.unk3D is set) between two wrappers.
   File 2 only. */
void Yn_PrintSlotLine(s16 x, s16 y, char *msg) {
    char name[16];
    char mark[16];
    char out[128];
    char line[128];
    char *p;
    char *rest;

    out[0] = 0;
    rest = line;
    strcpy(rest, msg);
    if ((p = strstr(rest, D_005FC9A8)) != NULL) {
        *p = 0;
        strcat(out, rest);
        strcat(out, D_005FC9B0);
        rest = p + 2;
        sprintf(mark, D_005FDDC0, yn_mc_get_current(D_0024B4D0 + 0x10D8) + 1);
        if (gOptions.unk3D == 0) {
            Text_WidenToDoubleByte(mark, name);
        } else {
            strcpy(name, mark);
        }
        strcat(out, name);
        strcat(out, D_005FC9B8);
    }
    strcat(out, rest);
    draw_tagged_text_line(x, y, out, 0);
}

/* Copies src to dst for display, doubling %, and ends it with ".." once it passes max - 3 characters.
   File 2 only. */
void Yn_CopyShortened(u8 *dst, u8 *src, s32 max) {
    s32 i;
    s32 n;
    u8 *last;

    if (src != NULL) {
        n = 0;
        while (*src != 0) {
            last = dst;
            if (*src >= 0x80) {
                *dst = *src;
                n += 2;
                dst[1] = src[1];
                dst[2] = src[2];
                src += 3;
                dst += 3;
            } else {
                if (*src == '%') {
                    *dst++ = '%';
                }
                n++;
                *dst++ = *src++;
            }
            if (n > max - 3) {
                dst = last;
                for (i = 0; i < 2; i++) {
                    *dst++ = '.';
                }
                break;
            }
        }
    }
    *dst = 0;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char D_005FC9A8[] = "%s";

char D_005FC9B0[16] = "<C3>\0\0\0\0"
                      "<C7>";
