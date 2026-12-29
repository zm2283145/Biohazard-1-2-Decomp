// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY, PAL DISC | menus > records_pages_f1.c */
#include "common.h"
#include "syssave.h"
#include "options.h"

/* The records' pages as the PAL disc writes them: text of the chosen language, and one set of records (the Japanese and US
   discs keep one for network play and one for single play). */

/* The PAL save as far as the pages read it. */
typedef struct {
    u8 unk0[0x20];
    s32 unk20[3][10];           /* 0x0020: per D_00306645, a bit per description found */
    u8 unk98[0x4C8 - 0x98];
    s32 itemBits[5][2];         /* 0x04C8: per scenario, a bit per item found */
    u8 unk4F0[0x678 - 0x4F0];
    SaveBlock file[1];          /* 0x0678 */
    u32 found[8];               /* 0x235C */
    u32 seen[8];                /* 0x237C */
    u32 money;                  /* 0x239C */
} PalSave;
#define SAVE (*(PalSave *)&gSystemSave)

extern char gRecordPageLines[][0x100];    /* the page's lines */
extern u8 D_00306645[];
extern char D_0054F260[], D_0054F270[], D_0054F280[], D_0054F2C0[], D_0054F300[], D_0054F330[], D_0054F338[];
extern char D_0054F340[], D_0054F350[], D_0054F360[], D_0054F370[], D_0054F3A0[], D_0054F3D0[], D_0054F3F8[];
extern char D_0054F448[], D_0054F458[], D_0054F468[], D_0054F478[], D_0054F488[], D_0054F498[], D_0054F4A8[], D_0054F4B8[];
extern char D_0054F408[], D_0054F410[], D_0054F418[], D_0054F420[], D_0054F438[];

void *memset(void *p, s32 c, u32 n);
char *strcpy(char *d, const char *s);
s32 sprintf(char *d, const char *fmt, ...);
char **get_play_record_text(void);          /* 0x1B5C00 */
char **get_scenario_record_text(void);      /* 0x1B5C20 */
char **get_battle_record_text(void);        /* 0x1B5C40 */
char **get_special_record_text(void);       /* 0x1B5C60 */
char **get_special_item_text(void);         /* 0x1B5C80 */
char **get_difficulty_names(void);          /* 0x1B5B20 */
char *get_scenario_heading(s32 scenario);   /* 0x1B5CE0 */
char *get_scenario_short_name(s32 scenario);    /* 0x1B5D10 */
char *decode_event_list_text(s32 scenario, s32 item);
char *decode_description_name(s32 n);
void func_0034D2B0(s32 file, u8 *pct);
s8 func_0034D020(s32 file);
void func_0034D120(s32 file, u8 *pct);
void func_0034D3C0(s32 file, u8 *pct);
u8 func_0034D4C0(s32 file);

/* n, at most 9999. */
#define CAP9999(n) ((n) > 9999 ? 9999 : (n))

/* A count as a page shows it (at most 9999).
   PAL File 1 only. */
static inline s32 PageCount(s32 n) {
    /* match: written as a self-assigning ternary the branch keeps its delay slot empty. */
    n = n > 9999 ? 9999 : n;
    return n;
}

/* The play record: play time, money, the characters used, distance, survival and condition.
   PAL File 1 only. */
#pragma push
#pragma optimization_level 4
s32 func_0054D8D0(void) {
    char **text;
    u8 pct[9];
    u32 t;
    s32 h;
    s32 m;
    u32 money;
    f32 dist;

    text = get_play_record_text();
    memset(gRecordPageLines, 0, 0x40000);
    strcpy(gRecordPageLines[0], text[0]);
    strcpy(gRecordPageLines[1], text[1]);
    t = SAVE.file[0].unk0;
    t = t > 0x405F7DFFU ? 0x405F7DFF : t;
    h = (s32)t / 108000;
    m = (s32)(t - h * 108000) / 1800;
    sprintf(gRecordPageLines[2], D_0054F260, h, text[2], m, text[3]);
    strcpy(gRecordPageLines[4], text[4]);
    money = SAVE.money;
    money = money > 9999999U ? 9999999 : money;
    sprintf(gRecordPageLines[5], D_0054F270, money, text[5]);
    strcpy(gRecordPageLines[7], text[6]);
    func_0034D2B0(0, pct);
    sprintf(gRecordPageLines[8], D_0054F280, pct[0], pct[1], pct[2]);
    sprintf(gRecordPageLines[9], D_0054F2C0, pct[3], pct[4], pct[5]);
    sprintf(gRecordPageLines[10], D_0054F300, pct[6], pct[7], text[7], pct[8]);
    strcpy(gRecordPageLines[12], text[8]);
    dist = (f32)SAVE.file[0].unk4 / (f32)100000;
    if (dist > 9999.999f) {
        dist = 9999.999f;
    }
    sprintf(gRecordPageLines[13], D_0054F330, dist, text[9]);
    strcpy(gRecordPageLines[15], text[10]);
    sprintf(gRecordPageLines[16], D_0054F338, func_0034D020(0));
    strcpy(gRecordPageLines[18], text[11]);
    func_0034D120(0, pct);
    sprintf(gRecordPageLines[19], D_0054F340, text[12], pct[0]);
    sprintf(gRecordPageLines[20], D_0054F340, text[13], pct[1]);
    sprintf(gRecordPageLines[21], D_0054F340, text[14], pct[2]);
    sprintf(gRecordPageLines[22], D_0054F340, text[15], pct[3]);
    sprintf(gRecordPageLines[23], D_0054F340, text[16], pct[4]);
    strcpy(gRecordPageLines[25], text[17]);
    sprintf(gRecordPageLines[26], D_0054F338, func_0034D4C0(0));
    return 27;
}

#pragma pop

/* A scenario the file lists. */
#define LISTED(f, i) (SAVE.file[f].unk1CC8[(i) >> 5] & (1 << ((i) % 32)))

/* Each of the five scenarios' two counts, its records' nine counts per difficulty, and its items.
   PAL File 1 only. */
s32 format_single_play_scenario_clear(void) {
#ifdef VERSION_F1_PAL   /* match: this build's registers need this order of the locals */
    s32 j;
    char **difficulty;
    s32 v[9];
    s32 line;
    s32 i;
    char **text;
    s32 k;
#else
    char **text;
    char **difficulty;
    s32 v[9];
    s32 line;
    s32 i;
    s32 j;
    s32 k;
#endif

    text = get_scenario_record_text();
    difficulty = get_difficulty_names();
    memset(gRecordPageLines, 0, 0x40000);
    line = 0;
    strcpy(gRecordPageLines[0], text[0]);
    line++;
    strcpy(gRecordPageLines[line], text[1]);
    for (i = 0; i <= 4; i++) {
        if (LISTED(0, i)) {
            s32 a;
            s32 b;

            line++;
            a = CAP9999(SAVE.file[0].record[i].unk2);
            b = CAP9999(SAVE.file[0].record[i].unk0);
            sprintf(gRecordPageLines[line], D_0054F350, get_scenario_short_name(i), a, text[2], b, text[2]);
        }
    }
    line += 2;
    strcpy(gRecordPageLines[line], text[3]);
    for (i = 0; i <= 4; i++) {
        if (LISTED(0, i)) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 9; k++) {
                    v[k] = CAP9999(SAVE.file[0].record[i].count[k][j]);
                }
                line++;
                sprintf(gRecordPageLines[line], D_0054F360, get_scenario_heading(i), difficulty[j]);
                line++;
                sprintf(gRecordPageLines[line], D_0054F370, v[0], text[2], v[1], text[2], v[2], text[2]);
                line++;
                sprintf(gRecordPageLines[line], D_0054F3A0, v[3], text[2], v[4], text[2], v[5], text[2]);
                line++;
                sprintf(gRecordPageLines[line], D_0054F3D0, v[6], text[2], v[7], text[2], text[4], v[8], text[2]);
            }
            line++;
        }
    }
    strcpy(gRecordPageLines[line + 2], text[5]);
    line += 3;
    for (i = 0; i <= 4; i++) {
        if (LISTED(0, i)) {
            sprintf(gRecordPageLines[line], D_0054F3F8, get_scenario_heading(i));
            line++;
            for (j = 0; j < 64; j++) {
                if (SAVE.itemBits[i][j >> 5] & (1 << (j & 0x1F))) {
                    sprintf(gRecordPageLines[line], D_0054F408, decode_event_list_text(i, j));
                    line++;
                }
            }
        }
        line++;
    }
    return line;
}


/* The use of items (func_0034D3C0's shares) and the file's six counts.
   PAL File 1 only. */
s32 format_single_play_battle(void) {
    char **text;
    u8 pct[4];

    text = get_battle_record_text();
    memset(gRecordPageLines, 0, 0x40000);
    strcpy(gRecordPageLines[0], text[0]);
    strcpy(gRecordPageLines[1], text[1]);
    sprintf(gRecordPageLines[2], D_0054F410, PageCount(SAVE.file[0].unk1CBC[0]), text[2]);
    strcpy(gRecordPageLines[4], text[3]);
    func_0034D3C0(0, pct);
    sprintf(gRecordPageLines[5], D_0054F340, text[4], pct[0]);
    sprintf(gRecordPageLines[6], D_0054F340, text[5], pct[1]);
    sprintf(gRecordPageLines[7], D_0054F340, text[6], pct[2]);
    sprintf(gRecordPageLines[8], D_0054F340, text[7], pct[3]);
    strcpy(gRecordPageLines[10], text[8]);
    sprintf(gRecordPageLines[11], D_0054F410, PageCount(SAVE.file[0].unk1CBC[1]), text[9]);
    strcpy(gRecordPageLines[13], text[10]);
    sprintf(gRecordPageLines[14], D_0054F410, PageCount(SAVE.file[0].unk1CBC[2]), text[11]);
    strcpy(gRecordPageLines[16], text[12]);
    sprintf(gRecordPageLines[17], D_0054F418, text[14], PageCount(SAVE.file[0].unk1CBC[3]), text[13]);
    sprintf(gRecordPageLines[18], D_0054F418, text[15], PageCount(SAVE.file[0].unk1CBC[4]), text[13]);
    strcpy(gRecordPageLines[20], text[16]);
    sprintf(gRecordPageLines[21], D_0054F410, PageCount(SAVE.file[0].unk1CBC[5]), text[17]);
    return 22;
}


/* A line per listed scenario whose records have any of mask's flags. */
#define FLAG_LINES(f, mask)                                                         \
    for (i = 0; i <= 4; i++) {                                                      \
        if (LISTED(f, i)) {                                                         \
            if (SAVE.file[f].record[i].unk94 & (mask)) {                            \
                line++;                                                             \
                sprintf(gRecordPageLines[line], D_0054F408, get_scenario_heading(i)); \
            }                                                                       \
        }                                                                           \
    }

/* A heading, then each listed scenario's time k as hours, minutes and seconds (at most 99 hours). */
#define TIME_LINES(f, heading, k, c)                                                \
    line += 2;                                                                      \
    strcpy(gRecordPageLines[line], heading);                                        \
    for (i = 0; i <= 4; i++) {                                                      \
        if (LISTED(f, i)) {                                                         \
            t = SAVE.file[f].record[i].unk4[k][c];                                  \
            t = t > 100 * 108000 - 1U ? 100 * 108000 - 1 : t;                       \
            h = (s32)t / 108000;                                                    \
            t -= h * 108000;                                                        \
            m = (s32)t / 1800;                                                      \
            t -= m * 1800;                                                          \
            line++;                                                                 \
            sprintf(gRecordPageLines[line], D_0054F420, get_scenario_short_name(i), h, text[4], m, text[5], \
                    (s32)t / 30, text[6]);                                          \
        }                                                                           \
    }

/* A heading, then each listed scenario's amount k (at most 9999999). */
#define AMOUNT_LINES(f, heading, k, c)                                              \
    line += 2;                                                                      \
    strcpy(gRecordPageLines[line], heading);                                        \
    for (i = 0; i <= 4; i++) {                                                      \
        if (LISTED(f, i)) {                                                         \
            t = SAVE.file[f].record[i].unk24[k][c];                                 \
            t = t > 9999999U ? 9999999 : t;                                         \
            line++;                                                                 \
            sprintf(gRecordPageLines[line], D_0054F438, get_scenario_short_name(i), t, text[11]); \
        }                                                                           \
    }

/* Writes the special achievement page: the scenarios with either set of flags, their four times and four amounts; the number
   of its lines.
   PAL File 1 only. */
s32 format_single_play_special_achievement(void) {
#ifdef VERSION_F1_PAL   /* match: this build's registers need this order of the locals */
    s32 line;
    char **text;
    s32 i;
    u32 t;
    s32 h;
    s32 m;
#else
    char **text;
    s32 line;
    s32 i;
    u32 t;
    s32 h;
    s32 m;
#endif

    text = get_special_record_text();
    memset(gRecordPageLines, 0, 0x40000);
    line = 0;
    strcpy(gRecordPageLines[line], text[0]);
    line++;
    strcpy(gRecordPageLines[line], text[1]);
    FLAG_LINES(0, 0xF);
    line += 2;
    strcpy(gRecordPageLines[line], text[2]);
    FLAG_LINES(0, 0xF0);
    TIME_LINES(0, text[3], 0, 0);
    TIME_LINES(0, text[7], 1, 0);
    TIME_LINES(0, text[8], 2, 0);
    TIME_LINES(0, text[9], 3, 0);
    AMOUNT_LINES(0, text[10], 0, 0);
    AMOUNT_LINES(0, text[12], 1, 0);
    AMOUNT_LINES(0, text[13], 2, 0);
    AMOUNT_LINES(0, text[14], 3, 0);
    return line + 1;
}

/* A description found, for D_00306645. */
#define FOUND(n) (SAVE.unk20[D_00306645[0]][(n) / 32] & (1 << ((n) % 32)))

/* A group of 20 descriptions: its heading, then the ones found. */
#define FOUND_GROUP(heading, first)                                                 \
    strcpy(gRecordPageLines[line], heading);                                        \
    for (j = (first); j < (first) + 20; j++) {                                      \
        if (FOUND(j)) {                                                             \
            line++;                                                                 \
            sprintf(gRecordPageLines[line], D_0054F408, decode_description_name(j)); \
        }                                                                           \
    }

/* The descriptions found: each scenario's 20 (from 160), then the first 160 in eight groups.
   PAL File 1 only. */
s32 format_single_play_special_item(void) {
#ifdef VERSION_F1_PAL   /* match: this build's registers need this order of the locals */
    s32 i;
    s32 j;
    s32 line;
    s32 first;
    char **text;
#else
    char **text;
    s32 line;
    s32 i;
    s32 j;
    s32 first;
#endif

    text = get_special_item_text();
    memset(gRecordPageLines, 0, 0x40000);
    line = 0;
    strcpy(gRecordPageLines[0], text[0]);
    strcpy(gRecordPageLines[1], text[1]);
    line += 2;
    for (i = 0; i <= 4; i++) {
        if (LISTED(0, i)) {
            sprintf(gRecordPageLines[line], D_0054F3F8, get_scenario_heading(i));
            line++;
            first = i * 20 + 160;
            for (j = first; j < first + 20; j++) {
                if (FOUND(j)) {
                    sprintf(gRecordPageLines[line], D_0054F408, decode_description_name(j));
                    line++;
                }
            }
            line++;
        }
    }
    strcpy(gRecordPageLines[line], text[2]);
    line++;
    FOUND_GROUP(D_0054F448, 0);
    line += 2;
    FOUND_GROUP(D_0054F458, 20);
    line += 2;
    FOUND_GROUP(D_0054F468, 40);
    line += 2;
    FOUND_GROUP(D_0054F478, 60);
    line += 2;
    FOUND_GROUP(D_0054F488, 80);
    line += 2;
    FOUND_GROUP(D_0054F498, 100);
    line += 2;
    FOUND_GROUP(D_0054F4A8, 120);
    line += 2;
    FOUND_GROUP(D_0054F4B8, 140);
    return line + 1;
}

typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} CollectionPromptSprite;

extern char ***D_0054D560[], ***D_0054D580[], ***D_0054D5A0[];
extern char **D_0054D5C0[], **D_0054D5E0[], **D_0054D600[], **D_0054D620[], **D_0054D640[], **D_0054D660[];
extern CollectionPromptSprite *D_0054D680[];

char **get_record_description(s32 n) {
    return D_0054D560[gOptions.language][n];
}

char **get_costume_description(s32 n) {
    return D_0054D580[gOptions.language][n];
}

char **get_costume_condition(s32 n) {
    return D_0054D5A0[gOptions.language][n];
}

char **get_costume_note(void) {
    return D_0054D5C0[gOptions.language];
}

char **get_movie_group_names(void) {
    return D_0054D5E0[gOptions.language];
}

char **get_movie_names(void) {
    return D_0054D600[gOptions.language];
}

char **get_sound_track_names(void) {
    return D_0054D620[gOptions.language];
}

char **get_collection_text(void) {
    return D_0054D640[gOptions.language];
}

char **get_prize_picture_files(void) {
    return D_0054D660[gOptions.language];
}

CollectionPromptSprite *get_collection_prompt_sprites(s32 n) {
    return D_0054D680[gOptions.language] + n;
}
