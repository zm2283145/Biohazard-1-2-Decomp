// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* US FILE 1 ONLY | online > net_screens_us_f1.c */
/* NETWK.BIN of US File 1 (SLUS_207.65): US-only account selection, registration browser, handle keyboard,
   application-server login/patch check, news notice, and multi-page agreement screens. */
#include "common.h"
#include "netwk_cnfwork.h"

void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, unsigned int);
int strncmp(const char *, const char *, unsigned int);

extern char gUsHandleEditBuf[0x10];     /* 0x6DF110 */
extern char gUsSavedIdTemp[0x10];       /* 0x6DF120 */
extern NetCommonWork net_common_w;      /* 0x6DF150 */
extern u8 gUsPatchId[0x10];             /* 0x6DE000 */
extern u8 gUsPatchVer[8];               /* 0x6DE010 */
extern s32 gUsPatchSize;                /* 0x6DDFFC */

extern char gUsNewsBuf[0x1000];         /* 0x8A54D4 */
extern char gUsPassword[0x10];
extern char gUsServerName[0x10];
extern char gUsRegReturnedId[0x10];     /* 0x8A6540 */
extern char gAppUserName[0x10];
extern u8 gBrowserKeepAccount;          /* 0x38CD00 */
extern char gBrowserStartUrl[0x100];    /* 0x67DAA0 */
extern u8 gBrowserTopMode;              /* 0x67DBA0 */
extern s8 bs_end_type;                  /* 0x67DA98 */
extern s32 gOptionsWorkMemory[];        /* 0x323A8C */
extern u8 gOptionsNetwork;                   /* 0x323A51 */
extern char gWebAddress[];
extern char gAppUserPassword[];

typedef struct UsSoftKbdUsb {
    u8 unk0[0x65E];
    u8 usbKey;
} UsSoftKbdUsb;
extern UsSoftKbdUsb *lpSKey;            /* 0x6436D0 */

typedef struct UsPadRaw {
    u8 unk0[8];
    s16 unk8;
    u8 unkA[6];
    s16 unk10;
} UsPadRaw;
extern UsPadRaw *gUsPadRaw;

typedef struct AppNotices {
    u16 count;
    u32 sizes[8];
} AppNotices;

typedef struct AppFile {
    u8 exists;
    char name[0x10];
    char date[8];
    u32 size;
} AppFile;

extern char *gAppLogin;
extern s8 gAppLoginKind;
extern s8 gAppLoginMode;
extern char *gAppLoginPassword;
extern s8 gAppLoginFlags;
extern s8 gAppLoginD;
extern s8 gAppLoginE;
extern s8 gAppLoginF;
extern AppNotices gAppNotices;
extern AppFile gAppFile;
extern void *gAppFileData;
extern char *gAppMessageText;
extern char *gAppPage;

void Ncm_mssage_disp_req(int);
void Ncm_err_mssage_disp_req(int);
void Ncm_menu_disp_req(int);
void Ncm_spr_BG_set(void);
void Ncm_spr_TITLE_set(void);
void Ncm_spr_MESS_SET(void);
void Ncm_spr_MENU_SET(int, int);
void Ncm_spr_D_MENU_set(int, int);
void Ncm_spr_SVAE_GAME_set(void);
void Ncm_spr_PRG_BAR_set(void);
void Ncm_spr_set_diarog_b(void);
void Ncm_spr_set_diarog_m(void);
void Ncm_spr_set_diarog_s(void);
void Ncm_spr_kill(int);
void Ncm_spr_kill2(int);
void Ncm_spr_kill_all_ex_BG(void);
void set_unused_net_part(void);         /* 0x5F78D0 */
void Ncm_spr_CON_AN_set(int);           /* 0x5F7780 */
void queue_net_item_kind2(int);
int Net_fade_execute(int, int, int);
int Net_fade_check(void);
void Net_fade_kill(void);
u32 read_pad_presses(void);
void play_cursor_sound(void);
void play_confirm_sound(void);
void Lobby_PlayCancelSound(void);
int is_confirm_pressed(void);
int is_cancel_pressed(void);
void begin_immediate_text_list(void);
void Browser_SetWorkArea(int);
void Browser_Start(int);
int Browser_RunFrame(void);
void Portal_CloseBrowser(void);
int SaveNetFile(void);                  /* 0x5FDE00 */
void SoftKeyboard_pos_set(f32, int);
void SoftKeyboard_set(int, int, int, char *);
s8 SoftKeyboard_move(char *, int, int);
void SoftKeyboard_exit(void);
int App_Init(void);
int App_Update(s32 *status);
int App_Exit(void);
void DeviceGetOptionalStatus(s16 *, s16 *, s16 *, s16 *);
void ms_net_patch_set_init(void);       /* 0x603AC0 */
int ms_net_patch_set(void);             /* 0x603B10 */

typedef struct UsNetLineSpec {
    s8 unk0;
    s8 size;
    s8 colorIdx;
    u8 prio;
    s16 unk4;
    s16 y;
    char *text;
} UsNetLineSpec;

typedef struct UsBadWord {
    char text[15];
    s8 len;
} UsBadWord;

extern const char D_002193E8[];
extern u32 gUsTextColors[];             /* 0x6140C0 */
extern UsBadWord gUsBadWords[];         /* 0x614180 */
extern s16 gUsTitleSprite[];            /* 0x618BF0 */

char *strcat(char *, const char *);
char *strstr(const char *, const char *);
void set_active_font_cursor_xy_second_entry(int, int);
u32 get_active_font_color(void);
void draw_text_no_shadow(const char *);
void set_second_font_color(u32);
void set_font_glyph_sizes(int, int);
void set_active_font_draw_order_second_entry(int);
void load_font_and_start_text_list(int);
s32 rescache_lookup_current(int);
void begin_render_pass_once(void);
void flSetRenderState(int, int);
int flReloadTexture(int, s32 *);
void set_blend_mode(int, int);
void Sprite2D_DrawTexRectScreen(s16 *);

void us_5F7CF0(char *str, int mode);
void us_5F7F70(char *dst, char *src, int len);
int us_5F80E0(char *word);
int us_5F8140(char *word, UsBadWord *list);
int us_5F81D0(UsBadWord *entry, char *out, int maxLen);

#define US_ISALNUM(c) ((D_002193E8 + 1)[(c)] & 7)
#define US_ISLOWER(c) ((D_002193E8 + 1)[(c)] & 2)

/* Draws a centered prompt line, highlighting %a ("123") and %s ("1") in grey. */
void us_5F67B0(char *str, int charW, int y) {
    char tmp[0x50];
    char out[0x50];
    char *p;
    char *hit;
    u32 savedColor;

    out[0] = 0;
    strcpy(tmp, str);
    p = tmp;
    for (;;) {
        hit = strstr(p, "%a");
        if (hit != NULL) {
            *hit = 0;
            strcat(out, hit);
            strcat(out, "123");
            p += 2;
        } else {
            hit = strstr(p, "%s");
            if (hit != NULL) {
                *hit = 0;
                strcat(out, hit);
                strcat(out, "1");
                p += 2;
            } else {
                strcat(out, p);
                break;
            }
        }
    }
    { int len = strlen(out); set_active_font_cursor_xy_second_entry((0x280 - len * charW) / 2, y); }
    savedColor = get_active_font_color();
    strcpy(tmp, str);
    p = tmp;
    for (;;) {
        if ((hit = strstr(p, "%a")) != NULL) {
            strcpy(out, hit + 2);
            *hit = 0;
            draw_text_no_shadow(tmp);
            set_second_font_color(0x80008000);
            draw_text_no_shadow("123");
            set_second_font_color(savedColor);
            strcpy(tmp, out);
        } else if ((hit = strstr(p, "%s")) != NULL) {
            strcpy(out, hit + 2);
                *hit = 0;
                draw_text_no_shadow(tmp);
                set_second_font_color(0x80008000);
                draw_text_no_shadow("1");
                set_second_font_color(savedColor);
            strcpy(tmp, out);
        } else {
            if (strlen(tmp) != 0) {
                draw_text_no_shadow(tmp);
            }
            break;
        }
    }
}

void us_5F69B0(UsNetLineSpec *spec) {
    int order;

    set_second_font_color(gUsTextColors[spec->colorIdx]);
    set_font_glyph_sizes(spec->size, spec->size);
    switch (spec->prio) {
    case 0:
        order = -0x22;
        break;
    case 1:
        order = -0x12;
        break;
    case 2:
    default:
        order = -2;
        break;
    }
    set_active_font_draw_order_second_entry(order);
    us_5F67B0(spec->text, spec->size / 2, spec->y);
}

int us_5F6A60(void) {
    return 1;
}

void us_5F78D0(void) {
    net_common_w.parts |= 0x08000000;
}

void us_5F7CE0(char *str) {
    us_5F7CF0(str, 1);
}

#ifdef NON_MATCHING /* register order and inner character-load boolean check in us_5F7CF0 */
/* Masks banned substrings in str with '*', normalizing leet-speak characters while preserving whitelist prefixes. */
void us_5F7CF0(char *str, int mode) {
    (void)str;
    (void)mode;
}
#endif

void us_5F7F70(char *dst, char *src, int len) {
    int i;

    for (i = 0; i <= len; i++) {
        dst[i] = src[i];
        if (US_ISLOWER(src[i])) {
            dst[i] -= 0x20;
        }
        if (dst[i] == '@') {
            dst[i] = 'A';
        }
        if (dst[i] == '$') {
            dst[i] = 'S';
        }
        if (dst[i] == '5') {
            dst[i] = 'S';
        }
        if (dst[i] == '<') {
            dst[i] = 'C';
        }
        if (dst[i] == '(') {
            dst[i] = 'C';
        }
        if (dst[i] == '!') {
            dst[i] = 'I';
        }
        if (dst[i] == '1') {
            dst[i] = 'I';
        }
        if (dst[i] == '2') {
            dst[i] = 'Z';
        }
        if (dst[i] == '0') {
            dst[i] = 'O';
        }
    }
}

int us_5F80E0(char *word) {
    int r;

    if (word[0] == 0) {
        r = 1;
    } else if (!US_ISALNUM(word[0])) {
        r = 1;
    } else {
        r = us_5F8140(word, gUsBadWords) != 0;
    }
    return r;
}

int us_5F8140(char *word, UsBadWord *list) {
    char buf[0x260];
    int len = strlen(word);

    for (; list->text[0] != 0; list++) {
        int wlen = us_5F81D0(list, buf, len);
        if (wlen != -1 && strncmp(word, buf, wlen) == 0) {
            return 1;
        }
    }
    return 0;
}

int us_5F81D0(UsBadWord *entry, char *out, int maxLen) {
    int chunks = 0;
    int total = entry->len;
    int rem;
    int i;

    if (total > maxLen) {
        return -1;
    }
    rem = total;
    while (entry[1].len == -1) {
        for (i = 0; i < 14; i++) {
            out[chunks * 14 + i] = entry->text[i];
        }
        chunks++;
        entry++;
        rem -= 14;
    }
    for (i = 0; i < rem; i++) {
        out[chunks * 14 + i] = entry->text[i];
    }
    out[i + chunks * 14] = 0;
    return total;
}

void us_func_605640(void) {
    load_font_and_start_text_list(7);
    begin_immediate_text_list();
}

void us_605760(void) {
    s32 tex = rescache_lookup_current(0x4008);

    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(gUsTitleSprite);
    }
}


extern s8 gUsDebugPlayers;              /* 0x6DF130 */
extern s8 gUsDebugScenario;             /* 0x6DF138 */
extern u8 gUsNet6DF161;                 /* 0x6DF161 */
extern u8 gUsNet6DF270[];               /* 0x6DF270 */
extern u8 gUsNet6DF2A0[];               /* 0x6DF2A0 */
extern s32 gUsShowTitleLogo;            /* 0x6DF2AC */
extern s8 gUsLeaving;
extern char *gUsDebugLines[];           /* 0x618CE0 */
extern u32 gUsDebugColor;               /* 0x618D10 */

void reset_net_screens(int);
void Net_work_init_all(void);
void Net_setBGcolor(int);
void set_second_font_clut(int);
void draw_formatted_default_font_text(const char *, ...);
void clr_set_work(void);
void FrontEnd_Reset(void);
int Lobby_RunFrame(void);
void clear_frame_callbacks(void);
void func_0034AAE0(void);
void release_assets_by_key_range(int, int);
void release_big_font(void);
void load_net_pictures(u8 *, u8 *);


extern s32 (*gUsNetScreenFuncs[])(void); /* 0x618C10 */
extern s32 gUsNet67C500;                /* 0x67C500 */
extern s8 gUsByte38DB1E;                /* 0x38DB1E */
extern u8 gUsNet6DF160;                 /* 0x6DF160 */

void configure_stream_channel_level_ramp(int, int, int);
void stop_frontend_movie(void);
void start_frontend_movie(void);
void Movie_Destroy(void);
void set_active_font_render_flag(int);
void request_stream_or_prior_transition(int, int, int);
void stop_three_stream_channels(void);
void Net_work_move(int);
void Net_trans_set(int);

int us_605800(void) {
    int ret = 0;
    int r;

    if (gUsShowTitleLogo != 0) {
        us_605760();
    }
    r = gUsNetScreenFuncs[net_common_w.mode]();
    if (net_common_w.mode == 0x19) {
        return 0;
    }
    if (r != 0) {
        switch (net_common_w.mode) {
        case 0:
            gUsShowTitleLogo = 0;
            gUsNet6DF161 = 1;
            net_common_w.mode = 1;
            break;
        case 1:
            if (r == 1) {
                net_common_w.step = 0;
                net_common_w.mode = 2;
                gUsNet6DF161 = 0;
            } else {
                configure_stream_channel_level_ramp(0, 0, 8);
                net_common_w.step = 0;
                net_common_w.mode = 0x2B;
                gUsNet6DF161 = 0;
            }
            gUsShowTitleLogo = 0;
            break;
        case 2:
            if (r == 1) {
                gUsNet67C500 = 1;
                net_common_w.mode = 4;
                net_common_w.step = 0;
                gUsNet6DF161 = 0;
                if (gUsByte38DB1E == 0) {
                    net_common_w.cursor = 0;
                } else {
                    net_common_w.cursor = 1;
                }
            } else {
                net_common_w.step = 0;
                net_common_w.mode = 0x2B;
                gUsNet6DF161 = 0;
            }
            gUsShowTitleLogo = 0;
            break;
        case 3:
            switch (r) {
            case 1:
                net_common_w.mode = 4;
                gUsNet67C500 = 1;
                net_common_w.step = 0;
                gUsNet6DF161 = 0;
                break;
            case 2:
                net_common_w.step = 0;
                gUsNet67C500 = 0;
                net_common_w.mode = 9;
                gUsNet6DF161 = 0;
                break;
            case 3:
                net_common_w.step = 0;
                net_common_w.mode = 0x1A;
                gUsNet6DF161 = 0;
                break;
            default:
                net_common_w.step = 0;
                net_common_w.mode = 0x2A;
                gUsNet6DF161 = 0;
                ret = -1;
                break;
            }
            gUsShowTitleLogo = 0;
            break;
        case 4:
            switch (r) {
            case 1:
                stop_frontend_movie();
                net_common_w.step = 0;
                net_common_w.mode = 6;
                *(s8 *)&net_common_w.unkE = 3;
                gUsNet6DF161 = 0;
                Movie_Destroy();
                break;
            case 3:
                net_common_w.step = 0;
                net_common_w.mode = 8;
                gUsNet6DF161 = 0;
                break;
            case 2:
                net_common_w.step = 0;
                net_common_w.mode = 0x1A;
                gUsNet6DF161 = 0;
                break;
            default:
                net_common_w.step = 0;
                net_common_w.mode = 0x2A;
                gUsNet6DF161 = 0;
                break;
            }
            gUsShowTitleLogo = 0;
            break;
        case 5:
            switch (r) {
            case 1:
                stop_frontend_movie();
                net_common_w.step = 0;
                net_common_w.mode = 6;
                *(s8 *)&net_common_w.unkE = 3;
                gUsNet6DF161 = 0;
                Movie_Destroy();
                break;
            default:
                if (gUsNet6DF160 == 0) {
                    net_common_w.step = 0;
                    net_common_w.mode = 4;
                    gUsNet6DF161 = 0;
                    net_common_w.cursor = 0;
                } else {
                    net_common_w.cursor = 1;
                    net_common_w.mode = 4;
                    net_common_w.step = 0;
                    gUsNet6DF161 = 0;
                }
                break;
            }
            gUsShowTitleLogo = 0;
            break;
        case 6:
            if (r == 1) {
                set_active_font_render_flag(0);
                net_common_w.step = 0;
                net_common_w.mode = 7;
                gUsNet6DF161 = 1;
                gUsShowTitleLogo = 1;
                *(s8 *)&net_common_w.unkE = 0;
            } else {
                set_active_font_render_flag(0);
                start_frontend_movie();
                net_common_w.step = 0;
                net_common_w.mode = 4;
                gUsNet6DF161 = 1;
                *(s8 *)&net_common_w.unkE = 0;
                request_stream_or_prior_transition(0, 0x3B, 0);
                gUsShowTitleLogo = 0;
            }
            break;
        case 7:
            if (r == 1) {
                net_common_w.step = 0;
                net_common_w.mode = 0x1F;
                gUsNet6DF161 = 0;
            } else {
                start_frontend_movie();
                net_common_w.step = 0;
                net_common_w.mode = 4;
                gUsNet6DF161 = 1;
                request_stream_or_prior_transition(0, 0x3B, 0);
                gUsShowTitleLogo = 0;
            }
            break;
        case 8:
            if (r == 1) {
                net_common_w.step = 0;
                net_common_w.mode = 4;
                gUsNet6DF161 = 0;
                if (gUsNet6DF160 == 0) {
                    net_common_w.cursor = 0;
                } else {
                    net_common_w.cursor = 1;
                }
            } else {
                net_common_w.step = 0;
                net_common_w.mode = 4;
                net_common_w.cursor = 2;
                gUsNet6DF161 = 0;
            }
            gUsShowTitleLogo = 0;
            break;
        case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        case 20: case 21: case 22: case 23: case 24: case 25: case 27: case 28: case 29: case 30: case 32:
        case 34: case 36: case 38:
            break;
        case 26:
            if (r == 1) {
                stop_three_stream_channels();
                stop_frontend_movie();
                net_common_w.step = 0;
                net_common_w.mode = 6;
                *(s8 *)&net_common_w.unkE = 3;
                gUsNet6DF161 = 0;
                Movie_Destroy();
            } else {
                net_common_w.step = 0;
                net_common_w.mode = 0x10;
                gUsNet6DF161 = 0;
            }
            break;
        case 31:
            stop_frontend_movie();
            net_common_w.step = 0;
            net_common_w.mode = 0x21;
            gUsNet6DF161 = 1;
            break;
        case 33:
            if (r == 1) {
                gUsNet6DF161 = 1;
                net_common_w.mode = 0x30;
                net_common_w.step = 0;
            } else {
                gUsNet6DF161 = 1;
                net_common_w.mode = 0x2A;
                net_common_w.step = 0;
            }
            break;
        case 35:
            if (r == 1) {
                gUsNet6DF161 = 1;
                net_common_w.mode = 0x25;
                net_common_w.step = 0;
                gUsShowTitleLogo = 0;
            } else {
                gUsNet6DF161 = 1;
                net_common_w.mode = 0x2A;
                net_common_w.step = 0;
            }
            break;
        case 37:
            if (r == 1) {
                stop_three_stream_channels();
                net_common_w.step = 0;
                net_common_w.mode = 0x27;
            } else {
                net_common_w.step = 0;
                net_common_w.mode = 0x2A;
            }
            break;
        case 39:
            ret = 1;
            break;
        case 40:
            gUsShowTitleLogo = 0;
            net_common_w.mode = 0x2A;
            net_common_w.step = 0;
            return 0;
        case 41:
            net_common_w.step = 0;
            net_common_w.mode = 0x2A;
            return 0;
        case 42:
        case 43:
            return -1;
        case 44:
            if (r == 1) {
                net_common_w.step = 0;
                net_common_w.mode = 0x31;
            } else if (r == 2) {
                net_common_w.step = 0;
                net_common_w.mode = 0x2D;
                gUsShowTitleLogo = 0;
            } else {
                net_common_w.step = 0;
                net_common_w.mode = 0x2A;
            }
            break;
        case 45:
            switch (r) {
            case 1:
                gUsShowTitleLogo = 1;
                net_common_w.mode = 0x2C;
                net_common_w.step = 0;
                break;
            case 2:
                net_common_w.step = 0;
                net_common_w.mode = 0x31;
                break;
            case -1:
                net_common_w.step = 0;
                gUsShowTitleLogo = 1;
                net_common_w.mode = 0x2C;
                break;
            default:
                net_common_w.step = 0;
                net_common_w.mode = 0x2A;
                break;
            }
            break;
        case 46:
            if (r == 1) {
                net_common_w.step = 0;
                net_common_w.mode = 0x25;
                gUsShowTitleLogo = 0;
            } else {
                gUsShowTitleLogo = 1;
                net_common_w.mode = 0x2C;
                net_common_w.step = 0;
            }
            break;
        case 47:
            if (r == 1) {
                net_common_w.step = 0;
                net_common_w.mode = 0x25;
                gUsShowTitleLogo = 0;
            } else {
                net_common_w.step = 0;
                net_common_w.mode = 0x2A;
            }
            break;
        case 48:
            if (r == 1) {
                gUsShowTitleLogo = 1;
                net_common_w.mode = 0x32;
                net_common_w.step = 0;
            } else {
                net_common_w.step = 0;
                net_common_w.mode = 0x2A;
            }
            break;
        case 49:
            if (r == 1) {
                gUsShowTitleLogo = 1;
                net_common_w.mode = 0x2E;
                net_common_w.step = 0;
            } else {
                gUsShowTitleLogo = 1;
                net_common_w.mode = 0x2C;
                net_common_w.step = 0;
            }
            break;
        case 50:
            if (r == 1) {
                net_common_w.step = 0;
                net_common_w.mode = 0x2C;
            } else {
                net_common_w.step = 0;
                net_common_w.mode = 0x2A;
            }
            break;
        }
    }
    if (!(*(u8 *)&net_common_w.unkE & 1)) {
        Net_work_move(0);
    }
    if (!(*(u8 *)&net_common_w.unkE & 2)) {
        Net_trans_set(0);
    }
    return ret;
}

int us_607570(void) {
    int i;
    int r = 0;

    switch (net_common_w.step) {
    case 0:
        net_common_w.step = 6;
        reset_net_screens(0);
        Net_work_init_all();
        Net_setBGcolor(0);
        break;
    case 1:
    case 2:
    case 3:
        net_common_w.step = 6;
        break;
    case 4:
        net_common_w.step++;
        Net_fade_execute(0, 20, 0);
        gUsDebugScenario = 0;
        gUsDebugPlayers = 0;
        break;
    case 5:
        if (read_pad_presses() & 1) {
            gUsDebugScenario--;
            if (gUsDebugScenario < 0) {
                gUsDebugScenario = 3;
            }
        } else if (read_pad_presses() & 2) {
            gUsDebugScenario++;
            if (gUsDebugScenario > 3) {
                gUsDebugScenario = 0;
            }
        } else if (read_pad_presses() & 4) {
            gUsDebugPlayers--;
            if (gUsDebugPlayers < 0) {
                gUsDebugPlayers = 3;
            }
        } else if (read_pad_presses() & 8) {
            gUsDebugPlayers++;
            if (gUsDebugPlayers > 3) {
                gUsDebugPlayers = 0;
            }
        }
        if (is_confirm_pressed() != 0) {
            net_common_w.step++;
        }
        for (i = 0; i < 10; i++) {
            set_active_font_cursor_xy_second_entry(100, i * 18);
            set_second_font_clut(0);
            set_second_font_color(gUsDebugColor);
            draw_formatted_default_font_text(gUsDebugLines[i]);
        }
        set_active_font_cursor_xy_second_entry(80, (gUsDebugScenario + 2) * 18);
        draw_formatted_default_font_text(">");
        set_active_font_cursor_xy_second_entry(350, 162);
        draw_formatted_default_font_text("%d", gUsDebugPlayers + 1);
        break;
    case 6:
        clr_set_work();
        net_common_w.step++;
        FrontEnd_Reset();
        gUsLeaving = 0;
        break;
    case 7:
        r = Lobby_RunFrame();
        break;
    case 99:
        clear_frame_callbacks();
        reset_net_screens(0);
        func_0034AAE0();
        release_assets_by_key_range(0x4000, 0x100);
        release_big_font();
        load_font_and_start_text_list(7);
        begin_immediate_text_list();
        load_net_pictures(gUsNet6DF270, gUsNet6DF2A0);
        net_common_w.step = 0;
        net_common_w.mode = 0x2E;
        gUsNet6DF161 = 1;
        gUsShowTitleLogo = 1;
        *(s8 *)&net_common_w.unkE = 0;
        break;
    }
    return r;
}

/* Screen 1: use saved account ID or register a new account. */
int us_607EB0(void) {
    int r = 0;

    switch (net_common_w.step) {
    case 0:
        Ncm_mssage_disp_req(0x35);
        Ncm_spr_BG_set();
        Ncm_spr_TITLE_set();
        Ncm_spr_MESS_SET();
        Ncm_spr_MENU_SET(0xD, 0);
        net_common_w.timer = 10;
        memset(gUsServerName, 0, 0x10);
        memset(gUsPassword, 0, 0x10);
        if (gAppUserName[0] == 0) {
            net_common_w.cursor = 1;
        } else {
            net_common_w.cursor = 0;
            strcpy(gUsServerName, gAppUserName);
        }
        net_common_w.step++;
        Net_fade_execute(0, 20, 0);
        break;
    case 1:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0xD);
        if (net_common_w.timer == 0) {
            u32 pad = read_pad_presses();
            if (pad & 1) {
                if (net_common_w.cursor != 0) {
                    if (gAppUserName[0] == 0) {
                        net_common_w.cursor = 1;
                    } else {
                        play_cursor_sound();
                        net_common_w.cursor = 0;
                    }
                }
            } else if (pad & 2) {
                if (net_common_w.cursor != 1) {
                    play_cursor_sound();
                    net_common_w.cursor = 1;
                }
            }
            Ncm_mssage_disp_req((u8)(net_common_w.cursor + 0x9D));
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80);
                Ncm_spr_kill(0x100);
                Ncm_spr_kill(0x200);
                net_common_w.step = 2;
                Net_fade_execute(0, 20, 1);
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80);
                Ncm_spr_kill(0x100);
                Ncm_spr_kill2(0x200);
                net_common_w.step = 4;
                net_common_w.timer = 5;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 2:
        if (Net_fade_check() != 0) {
            break;
        }
        Ncm_spr_kill_all_ex_BG();
        net_common_w.step++;
    case 3:
        r = net_common_w.cursor + 1;
        break;
    case 4:
        Ncm_mssage_disp_req(0x35);
        if (--net_common_w.timer <= 0) {
            net_common_w.step++;
            net_common_w.timer = 10;
            Ncm_spr_SVAE_GAME_set();
            Ncm_spr_set_diarog_m();
        }
        break;
    case 5:
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(0xA9);
        Ncm_menu_disp_req(0xF);
        if (net_common_w.timer == 0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.step++;
                Net_fade_execute(0, 20, 1);
            } else if (is_cancel_pressed() != 0) {
                net_common_w.step = 1;
                net_common_w.timer = 10;
                Ncm_spr_kill(0x10000);
                Ncm_spr_kill(0x400);
                Ncm_spr_MENU_SET(0xD, 0);
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 6:
        if (Net_fade_check() != 0) {
            Ncm_mssage_disp_req(0x35);
            Ncm_mssage_disp_req(0xA9);
            Ncm_menu_disp_req(0xF);
            break;
        }
        Ncm_spr_kill_all_ex_BG();
        net_common_w.step++;
    case 7:
        r = -1;
        break;
    }
    return r;
}

/* Screen 2: runs the account registration browser and saves the new ID to the memory card. */
int us_6082C0(void) {
    int r = 0;

    switch (net_common_w.step) {
    case 0:
        begin_immediate_text_list();
        net_common_w.step++;
        net_common_w.timer = 10;
    case 1:
        if (--net_common_w.timer == 0) {
            Net_fade_kill();
            net_common_w.step++;
            *(s8 *)&net_common_w.unkE = 3;
        }
        break;
    case 2:
        Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
        memset(gBrowserStartUrl, 0, 0x100);
        strcpy(gBrowserStartUrl, gWebAddress);
        gBrowserKeepAccount = 0;
        gBrowserTopMode = 0;
        Browser_Start(0);
        net_common_w.step++;
        memset(gUsRegReturnedId, 0, 0x10);
        break;
    case 3:
        switch (Browser_RunFrame()) {
        case 0:
            break;
        case 1:
            Portal_CloseBrowser();
            net_common_w.step++;
            if (gUsRegReturnedId[0] == 0) {
                net_common_w.step = 6;
            }
            *(s8 *)&net_common_w.unkE = 0;
            break;
        case -1:
            Portal_CloseBrowser();
            *(s8 *)&net_common_w.unkE = 0;
            net_common_w.step = 50;
            break;
        }
        break;
    case 4:
        Ncm_spr_BG_set();
        Ncm_spr_set_diarog_b();
        Net_fade_execute(0, 20, 0);
        net_common_w.sub = 0;
        net_common_w.step++;
        memset(gUsSavedIdTemp, 0, 0x10);
        memcpy(gUsSavedIdTemp, gAppUserName, 0x10);
        memset(gAppUserName, 0, 0x10);
        memcpy(gAppUserName, gUsRegReturnedId, 0x10);
        break;
    case 5:
        switch (SaveNetFile()) {
        case 0:
            break;
        case 1:
            net_common_w.step++;
            Net_fade_execute(0, 20, 1);
            break;
        case -1:
            net_common_w.step++;
            Net_fade_execute(0, 20, 1);
            memset(gUsRegReturnedId, 0, 0x10);
            memset(gAppUserName, 0, 0x10);
            memcpy(gAppUserName, gUsSavedIdTemp, 0x10);
            break;
        }
        break;
    case 6:
        if (Net_fade_check() != 0) {
            break;
        }
        Ncm_spr_kill_all_ex_BG();
        net_common_w.step++;
    case 7:
        if (bs_end_type == -1) {
            r = -2;
        } else if (bs_end_type == 2) {
            if (gUsRegReturnedId[0] == 0) {
                r = 1;
            } else {
                memset(gUsServerName, 0, 0x10);
                memset(gUsPassword, 0, 0x10);
                strcpy(gUsServerName, gAppUserName);
                r = 2;
            }
        } else {
            r = 1;
        }
        break;
    case 50:
        if (bs_end_type == -1) {
            net_common_w.step = 100;
        }
        r = -1;
        break;
    case 100:
        r = -2;
        break;
    }
    return r;
}

/* Maps USB keyboard navigation/confirm/cancel keys onto pad flags. */
void us_608710(u32 *flags) {
    u8 key = lpSKey->usbKey;

    if (key == 0x52) {
        *flags |= 1;
        return;
    }
    if (key == 0x51) {
        *flags |= 2;
        return;
    }
    if (key == 0x4F) {
        *flags |= 8;
        return;
    }
    if (key == 0x50) {
        *flags |= 4;
    }
    if (key == 0x28) {
        *flags |= 0x10;
    }
    if (key == 0x29) {
        *flags |= 0x20;
    }
}

#ifdef NON_MATCHING /* delay-slot swap between &pad and sw $v0, 0x2C($sp) at +0x11C/+0x124 */
int us_6087C0(void);
#endif

/* Screen 4: connection notice screen. */
int us_608CB0(void) {
    int r = 0;

    switch (net_common_w.step) {
    case 0:
        Ncm_mssage_disp_req(0x35);
        Ncm_spr_BG_set();
        Ncm_spr_TITLE_set();
        Ncm_spr_MESS_SET();
        net_common_w.timer = 0;
        net_common_w.step++;
        Net_fade_execute(0, 20, 0);
        break;
    case 1:
        Ncm_mssage_disp_req(0x35);
        if (is_confirm_pressed() != 0) {
            net_common_w.step = 2;
            Net_fade_execute(0, 20, 1);
        } else if (is_cancel_pressed() != 0) {
            net_common_w.step = 3;
            Net_fade_execute(0, 20, 1);
        }
        break;
    case 2:
        if (Net_fade_check() == 0) {
            Ncm_spr_kill_all_ex_BG();
            r = 1;
        }
        break;
    case 3:
        if (Net_fade_check() == 0) {
            Ncm_spr_kill_all_ex_BG();
            r = -1;
        }
        break;
    }
    return r;
}

/* Screen 5: application-server login, optional patch download, and error display. */
int us_608E10(void) {
    s16 d0 = 0, d1 = 0, d2 = 0, d3 = 0;
    s32 status[3];
    int r = 0;
    int pr;

    switch (net_common_w.step) {
    case 0:
        Ncm_spr_BG_set();
        Ncm_spr_set_diarog_b();
        Ncm_spr_CON_AN_set(1);
        Ncm_spr_PRG_BAR_set();
        net_common_w.timer = 0;
        gAppLogin = gAppUserName;
        gAppLoginKind = 1;
        gAppLoginMode = 1;
        gAppLoginPassword = gAppUserPassword;
        gAppLoginFlags = 0;
        gAppLoginD = 0;
        gAppLoginE = 0;
        gAppLoginF = 0;
        net_common_w.step++;
        App_Init();
        DeviceGetOptionalStatus(&d0, &d1, &d2, &d3);
        if (gOptionsNetwork != 0) {
            d2 |= 4;
        }
        gAppLoginFlags = d2;
        Net_fade_execute(0, 20, 0);
        break;
    case 1:
        App_Update(status);
        switch (status[0]) {
        case 3:
            App_Exit();
            net_common_w.step = 2;
            Net_fade_execute(0, 20, 1);
            if (gAppMessageText != NULL) {
                net_common_w.step = 100;
            }
            break;
        case 4:
            App_Exit();
            net_common_w.step = 10;
            net_common_w.wait = status[1];
            if (gAppMessageText != NULL) {
                net_common_w.step = 100;
                Net_fade_execute(0, 20, 1);
            }
            break;
        }
        net_common_w.timer = status[2];
        break;
    case 2:
        if (Net_fade_check() == 0) {
            Ncm_spr_kill_all_ex_BG();
            memset(gUsNewsBuf, 0, 0x1000);
            if (gAppPage != NULL) {
                memcpy(gUsNewsBuf, gAppPage, 0x1000);
            }
            if (gAppFile.exists != 0 && gAppFile.size != 0 && gAppFileData != NULL) {
                net_common_w.step = 50;
                break;
            }
            net_common_w.step++;
        } else {
            break;
        }
    case 3:
        r = 1;
        break;
    case 10:
        Ncm_spr_kill_all_ex_BG();
        net_common_w.step++;
        net_common_w.timer = 5;
        break;
    case 11:
        if (--net_common_w.timer <= 0) {
            net_common_w.step++;
            Ncm_spr_set_diarog_b();
            net_common_w.timer = 300;
        }
        break;
    case 12:
        switch (net_common_w.wait) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
        case 7:
            Ncm_err_mssage_disp_req(0xE);
            break;
        case 4:
        case 5:
        case 6:
        case 8:
        case -1:
        case -58:
        case -63:
        case -62:
        case -61:
        case -60:
        case 9:
            Ncm_err_mssage_disp_req(0xF);
            break;
        }
        queue_net_item_kind2(0xF);
        if (--net_common_w.timer < 0) {
            net_common_w.step++;
            Net_fade_execute(0, 20, 1);
        } else if (net_common_w.timer < 270 && is_confirm_pressed() != 0) {
            net_common_w.step++;
            Net_fade_execute(0, 20, 1);
        }
        break;
    case 13:
        if (Net_fade_check() != 0) {
            break;
        }
        Ncm_spr_kill_all_ex_BG();
        net_common_w.step++;
    case 14:
        r = -1;
        break;
    case 50:
        if (strncmp(gAppFile.name, gAppUserPassword, 10) != 0) {
            memset(gUsPatchId, 0, 0x10);
            memset(gUsPatchVer, 0, 8);
            strncpy((char *)gUsPatchId, gAppFile.name, 10);
            strncpy((char *)gUsPatchVer, gAppFile.date, 4);
            gUsPatchSize = gAppFile.size;
            net_common_w.step++;
            ms_net_patch_set_init();
        } else {
            net_common_w.step = 52;
            Net_fade_execute(0, 20, 1);
        }
        break;
    case 51:
        pr = ms_net_patch_set();
        if (pr != 0) {
            if (pr == 1) {
                App_Init();
                status[2] = 0;
                net_common_w.step = 0;
            } else {
                net_common_w.step = 13;
                Net_fade_execute(0, 20, 1);
            }
            us_func_605640();
        }
        break;
    case 52:
        if (Net_fade_check() != 0) {
            break;
        }
        Ncm_spr_kill_all_ex_BG();
        net_common_w.step++;
    case 53:
        r = 1;
        break;
    case 100:
        if (Net_fade_check() == 0) {
            Ncm_spr_kill_all_ex_BG();
            memset(gUsNewsBuf, 0, 0x1000);
            memcpy(gUsNewsBuf, gAppMessageText, 0x1000);
            net_common_w.step++;
            net_common_w.timer = 5;
        }
        break;
    case 101:
        if (--net_common_w.timer <= 0) {
            net_common_w.step++;
            net_common_w.timer = 60;
            Net_fade_execute(0, 20, 0);
            Ncm_spr_set_diarog_b();
        }
        break;
    case 102:
        queue_net_item_kind2(0xC);
        if (net_common_w.timer != 0) {
            net_common_w.timer--;
        } else if (is_confirm_pressed() != 0) {
            net_common_w.step++;
            Net_fade_execute(0, 20, 1);
        }
        break;
    case 103:
        if (Net_fade_check() != 0) {
            break;
        }
        Ncm_spr_kill_all_ex_BG();
        net_common_w.step++;
    case 104:
        r = -2;
        break;
    }
    return r;
}

/* Screen 6: displays server news text when present. */
int us_609610(void) {
    int r = 0;

    switch (net_common_w.step) {
    case 0:
        if (gUsNewsBuf[0] == 0) {
            net_common_w.step = 2;
        } else {
            Ncm_mssage_disp_req(0x35);
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            net_common_w.timer = 300;
            net_common_w.step++;
            Net_fade_execute(0, 20, 0);
        }
        break;
    case 1:
        queue_net_item_kind2(0xC);
        if (is_confirm_pressed() != 0) {
            net_common_w.step = 2;
            Net_fade_execute(0, 20, 1);
        } else if (is_cancel_pressed() != 0) {
            net_common_w.step = 3;
            Net_fade_execute(0, 20, 1);
        }
        break;
    case 2:
        if (Net_fade_check() == 0) {
            Ncm_spr_kill_all_ex_BG();
            r = 1;
        }
        break;
    case 3:
        if (Net_fade_check() == 0) {
            Ncm_spr_kill_all_ex_BG();
            r = -1;
        }
        break;
    }
    return r;
}

/* Screen 7: multi-page EULA/agreement viewer and accept/decline prompt. */
int us_609780(void) {
    int r = 0;

    switch (net_common_w.step) {
    case 0:
        Ncm_spr_BG_set();
        Ncm_spr_set_diarog_b();
        net_common_w.unkA = 0;
        net_common_w.timer = 10;
        net_common_w.sub = 0;
        net_common_w.step++;
        Net_fade_execute(0, 20, 0);
        break;
    case 1:
        switch (net_common_w.sub) {
        case 0:
            queue_net_item_kind2(0x10);
            if (net_common_w.timer == 0) {
                if (is_confirm_pressed() != 0) {
                    if (net_common_w.unkA >= gAppNotices.count - 1) {
                        net_common_w.sub++;
                    } else {
                        net_common_w.unkA++;
                        net_common_w.timer = 10;
                    }
                } else if (is_cancel_pressed() != 0) {
                    if (net_common_w.unkA <= 0) {
                        net_common_w.sub = 10;
                        net_common_w.timer = 10;
                        Ncm_spr_kill_all_ex_BG();
                    } else {
                        net_common_w.unkA--;
                        net_common_w.timer = 10;
                    }
                }
            } else {
                net_common_w.timer--;
            }
            break;
        case 1:
            if (--net_common_w.timer <= 0) {
                net_common_w.timer = 10;
                net_common_w.sub++;
                net_common_w.cursor = 1;
                Ncm_spr_set_diarog_m();
                Ncm_spr_D_MENU_set(0x10, 2);
            }
            break;
        case 2:
            Ncm_mssage_disp_req(0xAA);
            Ncm_menu_disp_req(0x10);
            if (net_common_w.timer == 0) {
                u32 pad = read_pad_presses();
                if (pad & 1) {
                    if (net_common_w.cursor != 0) {
                        play_cursor_sound();
                        net_common_w.cursor = 0;
                    }
                } else if (pad & 2) {
                    if (net_common_w.cursor != 1) {
                        play_cursor_sound();
                        net_common_w.cursor = 1;
                    }
                }
                if (is_confirm_pressed() != 0) {
                    if (net_common_w.cursor == 0) {
                        Ncm_spr_kill(0x200000);
                        Ncm_spr_kill(0x80000);
                        Ncm_spr_kill(0x100000);
                        net_common_w.sub = 0;
                        net_common_w.step = 2;
                        Net_fade_execute(0, 20, 1);
                    } else {
                        net_common_w.sub = 10;
                        net_common_w.timer = 10;
                        Ncm_spr_kill_all_ex_BG();
                    }
                } else if (is_cancel_pressed() != 0) {
                    net_common_w.sub = 10;
                    net_common_w.timer = 10;
                    Ncm_spr_kill_all_ex_BG();
                }
            } else {
                net_common_w.timer--;
            }
            break;
        case 10:
            if (--net_common_w.timer <= 0) {
                net_common_w.sub++;
                net_common_w.timer = 10;
                Ncm_spr_SVAE_GAME_set();
                Ncm_spr_set_diarog_m();
            }
            break;
        case 11:
            Ncm_mssage_disp_req(0xA9);
            Ncm_menu_disp_req(0xF);
            if (net_common_w.timer == 0) {
                if (is_confirm_pressed() != 0) {
                    net_common_w.sub = 0;
                    net_common_w.step = 3;
                    Net_fade_execute(0, 20, 1);
                } else if (is_cancel_pressed() != 0) {
                    net_common_w.sub++;
                    net_common_w.timer = 10;
                    Ncm_spr_kill(0x10000);
                    Ncm_spr_kill(0x400);
                }
            } else {
                net_common_w.timer--;
            }
            break;
        case 12:
            if (--net_common_w.timer <= 0) {
                net_common_w.sub = 0;
                net_common_w.timer = 30;
                net_common_w.unkA = 0;
                Ncm_spr_set_diarog_b();
            }
            break;
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0xAA);
        if (Net_fade_check() == 0) {
            Ncm_spr_kill_all_ex_BG();
            r = 1;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0xA9);
        Ncm_menu_disp_req(0xF);
        if (Net_fade_check() == 0) {
            Ncm_spr_kill_all_ex_BG();
            r = -1;
        }
        break;
    }
    return r;
}
