/* FILE 2 ONLY | online > lobby > network settings > settings_drawing_f2.c */
/* NETWK.BIN, File 2: the settings screens' drawing that differs from the shared settings_drawing.c: the two settings
   entries with their device, the line printer that puts the card slot's number in a line, and the copy that shortens
   long names for display. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_yn.h"
#include "capcom/yn.h"
#include "options.h"

extern char D_005FC5F8[], D_005FDD48[], f2_D_005FC610[], D_005FC628[];
int sprintf();
void yn_set_pal(u32 colour);
char *strcpy();
void yn_utf8_to_sjis(char *dst, char *src);
void yn_copy_shortened(u8 *dst, u8 *src, s32 max);
extern char D_005FC870[], f2_D_005FC890[], D_005FC8B0[], D_005FC8D0[], D_005FC8F0[], f2_D_005FC910[];
extern char f2_D_005FC930[], D_005FC950[], D_005FC970[], D_005FC990[], D_005FA330[], D_005FDDC8[];
extern char *D_005EBD50[]; /* the kinds of connection */
void Yn_CopyForPrint(char *dst, u8 *src, s32 len);
void sceNetcnfifConvAuthname(char *src, char *dst, s32 len);
extern u8 *D_0024B4D0;
extern char D_005FC9A8[], D_005FC9B0[], D_005FC9B8[], D_005FDDC0[];
char *strcat(char *, const char *);
char *strstr(const char *, const char *);
void Text_WidenToDoubleByte();
void draw_tagged_text_line(s32, s32, char *, s32);
s32 yn_mc_get_current(u8 *);

/* match: the name the card's setting n was read under, netcnf.data[n].attachIfc, added up in this order (the member
   access adds in another order) */
#define SETTING_NAME(n) ((char *)D_0023C224 + (n) * 0x1340 + 0xAF00)

/* match: the same way for three more members of netcnf.data[n], from at = the work plus n settings: the first
   telephone number's first letter, the interface type and the PPPoE byte */
#define HAS_PHONE(at) (*(s8 *)((at) + 0xB700))
#define IFC_TYPE(at) (*(s32 *)((at) + 0xC200))
#define PPPOE(at) (*(u8 *)((at) + 0xC225))

/* Draws the two settings entries shown (greyed when not usable) and, once there are two or more, the device chosen.
   File 2 only. */
void yn_connect_font_sub(void) {
    char name[0x100];
    char text[0x100];
    char *found;
    s32 i;
    s32 idx;
    u8 *dev;
    s32 off; /* match: the offset is its own local so that the sum reads it first (addu a0,v0,a0) */

    yn_set_pal(0x80808080);
    for (i = 0; i < 2; i++) {
        if (D_0023C224->unk1E + i >= D_0023C224->unk24) {
            break;
        }
        idx = D_0023C224->unk14 + i;
        if (D_0023C224->entries[idx].id == -1) {
            yn_set_pal(0x80000080);
        } else if (D_0023C224->entries[idx].state == 1 && HAS_PHONE((u8 *)D_0023C224 + idx * 0x1340) != 0 &&
                   IFC_TYPE((u8 *)D_0023C224 + idx * 0x1340) == 2 &&
                   PPPOE((u8 *)D_0023C224 + idx * 0x1340) == 0xFF) {
            yn_set_pal(0x80000080);
        } else if (D_0023C224->entries[idx].state == 2) {
            yn_set_pal(0x80404040);
        }
        found = yn_netcnf_search_usr_name((YnNetcnf *)D_0023C224->unk1180,
                                          SETTING_NAME(D_0023C224->unk14 + i));
        if (found == 0 || D_0023C224->entries[D_0023C224->unk14 + i].state == 2) {
            yn_set_pal(0x80000080);
            strcpy(name, D_005FC5F8);
        } else {
            yn_copy_shortened((u8 *)text, (u8 *)found, 0x2C);
            yn_utf8_to_sjis(name, text);
        }
        sprintf(text, D_005FDD48, (i + 1) + D_0023C224->unk14, name);
        yn_printf(0x2C, i * 0x1A + 0xCC, text);
        yn_set_pal(0x80808080);
    }
    if (D_0023C224->unk10 >= 2) {
        s32 n = D_0023C224->unk13;
        s32 st = D_0023C224->entries[n].state;

        if (st == 0 || (st == 1 && (off = n * 0x1340, dev = (u8 *)(off + (s32)D_0023C224), HAS_PHONE(dev) != 0) &&
                        IFC_TYPE(dev) == 2 && PPPOE(dev) == 0xFF)) {
            strcpy(name, f2_D_005FC610);
        } else {
            sprintf(name, D_005FC628, D_0023C224->entries[n].name, D_0023C224->entries[n].vendor);
        }
        yn_printf(0x2C, 0x109, name);
    }
}

/* The summary of the chosen connection settings: its name, kind, login or addresses.
   File 2 only. */
void yn_dialog_font_setting(void) {
    char raw[0x200];
    char text[0x200];
    YnEntry *e;
    NetcnfData *config;
    s32 kind;
    s32 y;
    u8 *dev;
    s32 off; /* match: the offset is its own local, so that the sum reads it first */

    y = 0x82;
    e = &D_0023C224->entries[D_0023C224->unk13];
    config = (NetcnfData *)e->config;
    if (e->state == 1 &&
        ((off = D_0023C224->unk13 * 0x1340, dev = (u8 *)(off + (s32)D_0023C224), HAS_PHONE(dev) == 0) ||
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
         (off = D_0023C224->unk13 * 0x1340, dev = (u8 *)(off + (s32)D_0023C224), HAS_PHONE(dev) == 0) ||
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
void yn_print_slot_line(s16 x, s16 y, char *msg) {
    char name[0x10];
    char mark[0x10];
    char out[0x80];
    char line[0x80];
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
void yn_copy_shortened(u8 *dst, u8 *src, s32 max) {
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
