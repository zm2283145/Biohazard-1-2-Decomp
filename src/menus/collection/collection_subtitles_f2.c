// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > collection > collection_subtitles_f2.c */
/* DEMO.BIN, File 2 only: the movie subtitles of the Collection (loading their files and showing them frame by frame)
   and the card message box. */
#include "common.h"
#include "options.h"
#include "collection.h"
#include "demoui.h"
#include "object.h"
#include "collection_f2.h"

char D_0056C030[] = "%sdm%03d.bin";       /* a path format */
const char D_0056C040[] = "";
extern u16 gOptionsScenario[];
extern s32 gOptionsWorkMemory[];        /* File 2's gOptions (Options) at 0x5C; include/options.h lacks File 2's
                                           layout */
/* Japan's build reads it by a fixed address. */
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define WORK_MEMORY gOptionsWorkMemory[0]
#else
#define WORK_MEMORY (*(s32 *)0x3137FC)
#endif
void flMemcpy(void *dst, const void *src, s32 n);

/* A packed table being appended to (24-byte records, their offsets relative to its base). */
typedef struct {
    s32 base;               /* 0x00 */
    s32 n;                  /* 0x04 */
    s32 unk8;
    s32 unkC;
    u8 *rec;                /* 0x10 */
} PackTable;
/* A movie's subtitle record (24 bytes). */
typedef struct {
    u16 unk0;
    u16 time;               /* 0x2: the frame it shows on (0xFFFF ends) */
    u16 unk4;
    s16 line;               /* 0x6: its entry of the text file */
    s32 frames;             /* 0x8: how long */
    u8 unkC[0xC];
} SubtitleRec;

/* The subtitle files added to others. */
typedef struct {
    s32 b;
    s32 c;
    s32 d;                  /* -1: the movie's own */
} SubtitleAdd;

typedef struct {
    u8 unk0[0xC];
    u8 unkC;
} CardMsgWork;

SpriteBox D_00568AE0[15] = {
    { 68, 312, 32, 32, 0xFFFFFFFFU, 64, 192, 32, 32 },
    { 540, 312, 32, 32, 0xFFFFFFFFU, 96, 192, 32, 32 },
    { 68, 376, 32, 32, 0xFFFFFFFFU, 64, 256, 32, 32 },
    { 540, 376, 32, 32, 0xFFFFFFFFU, 96, 256, 32, 32 },
    { 76, 344, 488, 32, 0xFFFFFFFFU, 74, 224, 16, 32 },
    { 100, 312, 440, 32, 0xFFFFFFFFU, 88, 192, 16, 32 },
    { 100, 376, 440, 32, 0xFFFFFFFFU, 88, 256, 16, 32 },
    { 68, 312, 32, 32, 0xFFFFFFFFU, 0, 192, 32, 32 },
    { 540, 312, 32, 32, 0xFFFFFFFFU, 32, 192, 32, 32 },
    { 68, 376, 32, 32, 0xFFFFFFFFU, 0, 256, 32, 32 },
    { 540, 376, 32, 32, 0xFFFFFFFFU, 32, 256, 32, 32 },
    { 68, 344, 32, 32, 0xFFFFFFFFU, 0, 224, 32, 16 },
    { 540, 344, 32, 32, 0xFFFFFFFFU, 32, 224, 32, 16 },
    { 100, 312, 440, 32, 0xFFFFFFFFU, 24, 192, 16, 32 },
    { 100, 376, 440, 32, 0xFFFFFFFFU, 24, 256, 16, 32 },
};  /* the message box's 15 pieces */
char D_0056C050[] = "dm%02d%02d%c.bin";       /* the subtitle file's path format */
extern u8 gOptionsHalfRate[];         /* 1: 30 frames a second */
extern s32 *D_002496A0[2];
s32 SubtitlePack_ReadHeader(u8 *file, PackTable *t);
s32 SubtitlePack_Append(PackTable *src, PackTable *dst);
void start_timed_text(s32 a);
void func_001C2920(void);
void func_001C2930(void);
void advance_queued_text_lifetimes(void);
void clear_message_queue(void);
void draw_queued_messages(void);
void create_text_message_unless_suppressed(s32 a, s32 b, u8 *c, s32 d, s32 e, u8 *f);
char **func_001C1D40(void);
void MovieSubtitles_RunFrame(void);

/* Loads the picture file of the chosen scenario into the buffer; 0 when it fails.
   File 2 only. */
#ifdef VERSION_F2_PAL
#define SUB_ENTRY entry[-1]
char *localize_file_name(char *name);
#define LOCAL_NAME(name) localize_file_name(name)
#else
#define SUB_ENTRY *entry
#define LOCAL_NAME(name) (name)
#endif

SubtitleAdd D_00568950[1] = {
    { 23, 0, -1 },
};

void func_0054E9F0(s32 *out) {
    char path[0x100];

    sprintf(path, D_0056C030, D_0056C040, gOptionsScenario[0]);
    if (gfx_decode_image_dispatch(LOCAL_NAME(path), out, 0x10001, 0) <= 0) {
        *out = 0;
    }
}

/* Starts a movie's subtitles: loads its subtitle files (and the extra ones some movies add) and, unless the movie
   is of the first kind, the text file for them.
   File 2 only. */
#pragma push
#pragma optimization_level 4
void MovieSubtitles_Start(s32 a, s32 b, s32 c, s32 d) {
    char path[0x100];
    PackTable t;
    PackTable pack;
    u8 *file;
    u8 *copy;
    s32 n;
    s32 i;
    char *p;

    if (a == 1) {
        if (b == 1) {
            return;
        }
        start_timed_text(d);
        gCollectionWork->unk22D4 = 1;
    } else {
        gCollectionWork->unk22D4 = 0;
        pack.base = 0;
        pack.n = 0;
        pack.unk8 = 0;
        pack.unkC = 0;
        pack.rec = (u8 *)gOptionsWorkMemory[0];
        memset(pack.rec, 0, 0x3000);
        gOptionsScenario[0] = a;
        n = 0;
        if (a == 6) {
            if (b == 1) {
                if (c == 0) {
                    gCollectionWork->unk22E0 = 0x28;
                }
            }
            if ((b == 9 && c == 2) || (b == 10 && c == 1)) {
                n = 1;
            }
        }
        if (a == 2) {
            if (b == 0) {
                gOptionsScenario[0] = 0x28;
            }
            if (b == 1) {
                b = 1;
                gOptionsScenario[0] = 6;
                c = 3;
                d = 0;
            }
        }
        file = (u8 *)(gOptionsWorkMemory[0] + 0x10000);
        sprintf(path, D_0056C050, b, c, d + 0x61);
        p = path;
        if (gfx_decode_image_dispatch(p, file, 0x10001, 0) == 0) {
            return;
        }
        if (SubtitlePack_ReadHeader(file, &t) == 0) {
            SubtitlePack_Append(&t, &pack);
        }
        for (i = 0; i < n; i++) {
            /* match: the loop reads gOptionsWorkMemory by its address, and the entry's fields are read in order */
            file = (u8 *)(WORK_MEMORY + 0x10000);
            {
                SubtitleAdd *f = &D_00568950[i];
                s32 mb = f->b;
                s32 mc = f->c;
                s32 md = f->d;

                if (md == -1) {
                    md = d;
                }
                sprintf(path, D_0056C050, mb, mc, md + 0x61);
            }
            if (gfx_decode_image_dispatch(p, file, 0x10001, 0) == 0) {
                return;
            }
            if (SubtitlePack_ReadHeader(file, &t) == 0) {
                SubtitlePack_Append(&t, &pack);
            }
        }
        copy = gCollectionWork->unk22D8;
        memset(copy, 0, 0x8000);
        memcpy(copy, pack.rec, pack.n * 0x18);
        if (pack.n != 0) {
            gCollectionWork->unk22D4 = (s32)copy;
            func_0054E9F0(gCollectionWork->unk22DC);
        }
    }
    load_font_and_start_text_list(6);
    start_message_queue();
}

#ifdef NON_MATCHING   /* the order of the added files' loads in the loop */
#pragma pop
#endif

/* Appends the source's records to the destination, moving their offsets (65535 means none) to the destination's
   base; an empty last record of the destination is dropped first.
   File 2 only. */
s32 SubtitlePack_Append(PackTable *src, PackTable *dst) {
    s32 base;
    s32 i;
    u8 *r;

    base = dst->base;
    dst->base = base + src->base;
    r = dst->rec + dst->n * 0x18;
    if (dst->n != 0 && *(u16 *)(r - 0x16) == 0xFFFF) {
        r -= 0x18;
        dst->n--;
    }
    for (i = 0; i < src->n; i++, r += 0x18) {
        flMemcpy(r, src->rec + i * 0x18, 0x18);
        if (*(u16 *)(r + 2) != 0xFFFF) {
            *(u16 *)(r + 2) += base;
        }
    }
    dst->n += src->n;
    return 0;
}

/* Reads a packed file's header into a table: its base, then past the blocks of chunk lists to the record count and
   the records.
   File 2 only. */
s32 SubtitlePack_ReadHeader(u8 *file, PackTable *t) {
    s32 n;
    s32 i;
    s32 j;
    s32 v;

    file += 0x20;
    t->base = *((s32 *)file)++;
    n = *((s32 *)file)++;
    file += (n << 4) & ~3;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < 2; j++) {
            v = *(s32 *)file;
            file += 4;
            file += (v * 0x38) & ~3;
        }
    }
    t->n = *(s32 *)file;
    t->rec = file + 4;
    return 0;
}

/* Once a frame while a movie plays: shows the next subtitle on its frame and ends the box.
   File 2 only. */
#ifdef VERSION_F2_US
/* The US build has an empty function here. */
void MovieSubtitles_RunFrame(void) {
}
#else
void MovieSubtitles_RunFrame(void) {
    SubtitleRec *r = (SubtitleRec *)gCollectionWork->unk22D4;
    u16 time;
    u16 now;
    s32 count;
    s32 i;
    s32 *tab;
    u8 *file;
    s32 **entry;

    if ((s32)r == 1) {
        func_001C2920();
        gCollectionWork->unk22D4 = 2;
        return;
    }
    if ((s32)r == 2) {
        advance_queued_text_lifetimes();
        func_001C2930();
        return;
    }
    if (r != NULL) {
        now = gCollectionWork->unk22E0;
        time = r->time;
        if (gOptionsHalfRate[0] != 0) {
            time >>= 1;
            now >>= 1;
        }
        if (time == now) {
            file = (u8 *)gCollectionWork->unk22DC;
            tab = (s32 *)(file + 4);
            memset(gCollectionWork->unk22C0, 0, 0x14);
            if (*tab != 0) {
                if (gOptionsHalfRate[0] != 0) {
                    gCollectionWork->unk22C8 = r->frames / 2;
                } else {
                    gCollectionWork->unk22C8 = r->frames;
                }
                gCollectionWork->unk22C4 = r->line;
                gCollectionWork->unk22D0 = (s32)(file + tab[gCollectionWork->unk22C4 * 2]);
                count = tab[gCollectionWork->unk22C4 * 2 + 1];
#ifdef VERSION_F2_PAL
                entry = &D_002496A0[count];
#else
                entry = &D_002496A0[count] - 1;
#endif
                for (i = 0; i < count; i++) {
                    create_text_message_unless_suppressed(0, 0, (u8 *)SUB_ENTRY + i * 0x16, gCollectionWork->unk22C8, 0x18,
                                  file + ((s32 *)gCollectionWork->unk22D0)[i]);
                }
            }
            r++;
            if (r->time == 0xFFFF) {
                if (gCollectionWork->unk22C8 != 0) {
                    gCollectionWork->unk22C8 *= 2;
                }
                r = NULL;
            }
        }
        gCollectionWork->unk22D4 = (s32)r;
    }
    if (r == NULL) {
        if (gCollectionWork->unk22C8 != 0) {
            gCollectionWork->unk22C8--;
        }
        if (gCollectionWork->unk22C8 == 0) {
            clear_message_queue();
            unregister_render_callback(draw_queued_messages);
        }
    } else {
        advance_queued_text_lifetimes();
    }
}
#endif

#ifdef VERSION_F2_PAL
extern u8 gOptionsPictureRate[], D_0034363F[];

/* Once a frame: counts frames (two at 30 fps) and runs the notice's timer, a second time when PAL plays at
   60 Hz.
   PAL File 2 only. */
void MovieSubtitles_Tick(void) {
    u8 *note;

    note = gCollectionWork->unk22C0;
    gCollectionWork->unk22E0 += 1 << gOptions.halfRate;
    MovieSubtitles_RunFrame();
    if (*(s16 *)(note + 8) != 0) {
        --*(s16 *)(note + 8);
        if (*(s16 *)(note + 8) <= 0) {
            *(s16 *)(note + 8) = 0;
            *(s32 *)(note + 0x10) = 0;
        }
    }
    if (gOptionsPictureRate[0] == 1 && D_0034363F[0] == 4) {
        gCollectionWork->unk22E0 += 1 << gOptions.halfRate;
        MovieSubtitles_RunFrame();
        if (*(s16 *)(note + 8) != 0) {
            --*(s16 *)(note + 8);
            if (*(s16 *)(note + 8) <= 0) {
                *(s16 *)(note + 8) = 0;
                *(s32 *)(note + 0x10) = 0;
            }
        }
    }
}
#else
/* Once a frame: counts frames (two at 30 fps) and runs the notice's timer.
   File 2 only. */
void MovieSubtitles_Tick(void) {
    u8 *note;

    if (gOptions.halfRate != 0) {
        gCollectionWork->unk22E0 += 2;
    } else {
        gCollectionWork->unk22E0 += 1;
    }
    MovieSubtitles_RunFrame();
    note = gCollectionWork->unk22C0;
    if (*(s16 *)(note + 8) != 0) {
        if (--*(s16 *)(note + 8) <= 0) {
            *(s16 *)(note + 8) = 0;
            *(s32 *)(note + 0x10) = 0;
        }
    }
}
#endif

/* The message box (its 15 pieces) and its three lines, one of two sets of lines by the box's kind.
   File 2 only. */
void CardMessageBox_Draw(CardMsgWork *w) {
    s32 tex;
    SpriteBox s;
    char **msg;
    s32 i;
    SpriteBox *p;

    tex = rescache_lookup_current(0xC);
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
        for (p = D_00568AE0, i = 0; i < 15; i++) {
            s = *p;
            p++;
            s.u1 += s.u0;
            s.v1 += s.v0;
            Sprite2D_DrawTexRectScreen(&s);
        }
    }
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x64, 0x14A);
    msg = func_001C1D40();
    if (w->unkC == 0) {
        draw_text_at_cursor(msg[7]);
        draw_text_at_cursor(msg[8]);
        draw_text_at_cursor(msg[9]);
    } else {
        draw_text_at_cursor(msg[10]);
        draw_text_at_cursor(msg[11]);
        draw_text_at_cursor(msg[12]);
    }
}
