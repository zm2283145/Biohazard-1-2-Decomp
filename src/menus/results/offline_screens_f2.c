/* FILE 2 ONLY | menus > results > offline_screens_f2.c */
/* SINGLE.BIN, File 2 only: the results screen after a game (stats page, item pages, notes), seen from the side of its
   work and its pictures. How it runs:
   - the work is an SglText (the one File 1 uses, include/sgltext.h) in the memory D_00313814 points to;
   - ResultsScreen_Init runs when the screen opens: it clears the work, loads the chapters' lines (evelist.dat) and the
     notes (newfact.dat) behind it, then the textures (ResultsScreen_LoadTextures) from result.tex;
   - run_results_screen_f2 (results_f2.c) steps the screen's states and registers ResultsScreen_Draw as a render
     callback, which only draws: by the work's state, state 1 draws the stats page (step 0) or the results screen
     (later steps), state 2 draws the note;
   - has_single_script, last in this file, is a one-line test that single.c asks in File 2. */
#include "partner_ai_file2.h"
#include "sgltext.h"

void draw_single_stats_page_f2(void);
void draw_single_item_list_page_f2(void);
void draw_results_note(void);

typedef struct {
    s32 off;    /* from the start of the pack */
    s32 size;
} PackPair;

/* The head of a texture pack: a word, the number of textures, then one PackPair each. */
typedef struct {
    s32 unk0;
    s32 count;
    PackPair entry[1];
} PackHeader;

extern s32 gOptionsWorkMemory[];
char gResultTexturePath[] = "data\\rom\\scene\\pit_tex\\result.tex";
char *strcpy(char *d, const char *s);
s32 gfx_decode_image_dispatch(char *name, void *buf, s32 flags, s32 unused);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *data);
s32 rescache_lookup_current(s32 id);
void set_current_asset_registry_key(s32 id);
void func_006BA8C0(void);
void load_item_message_files(s32 a);
extern s32 D_00313814[];
extern s32 D_0031381C[];
char gChapterTextPath[] = "data\\rom\\scene\\item_msg\\evelist.dat";
char gNotesPath[] = "data\\rom\\scene\\item_msg\\newfact.dat";
void func_001DAC80(void);
s32 get_first_screen_pack(void);
void func_0034F0B0(s32 a);


#define RESULTS_SHOW_PAGES 1           /* the work's state: the stats page or the results screen */
#define RESULTS_SHOW_NOTE 2            /* the work's state: a note */
#define RESULTS_STATS_PAGE_STEP 0       /* in the pages state: the stats page; later steps are the results screen */
#define LOAD_BUFFERED 1                 /* the flags every gfx_decode_image_dispatch call here passes */
#define TEXTURE_UNPACK_OFFSET 1048576   /* a texture is unpacked 1 MiB into the options work memory */
#define TEXTURE_FIRST_ID 0x2600         /* the textures are the rescache entries from here on */

/* PAL File 2 has these files in each language. */
#ifdef VERSION_F2_PAL
char *localize_file_name(char *name);
#define LOCAL_NAME(name) localize_file_name(name)
#else
#define LOCAL_NAME(name) (name)
#endif

/* Loads the results screen's textures from result.tex (gResultTexturePath): each one is unpacked and put in the
   rescache from TEXTURE_FIRST_ID on, and its handle is kept in the work's tex list.
   File 2 only. */
void ResultsScreen_LoadTextures(void) {
    u32 *tex;
    s32 i;
    u8 *file;
    u8 *out;
    char path[256];
    PackPair *entry;
    s32 n;

    set_current_asset_registry_key(TEXTURE_FIRST_ID);
    file = (u8 *)gOptionsWorkMemory[0];
    out = (u8 *)(gOptionsWorkMemory[0] + TEXTURE_UNPACK_OFFSET);
    strcpy(path, LOCAL_NAME(gResultTexturePath));
    if (gfx_decode_image_dispatch(path, file, LOAD_BUFFERED, 0) != 0) {
        n = ((PackHeader *)file)->count;
        entry = ((PackHeader *)file)->entry;
        for (tex = gSglText->tex, i = 0; i < n; i++, tex++) {
            lz_decompress_halfwords(file + (entry++)->off, out);
            rescache_alloc_load_variantA(i + TEXTURE_FIRST_ID, out);
            *tex = rescache_lookup_current(i + TEXTURE_FIRST_ID);
        }
        func_006BA8C0();
        load_item_message_files(-1);
    }
}

/* Opens the results screen: clears its work, loads the chapters' lines and the notes (two message files, the notes
   straight after the lines) and the textures, and sets what the loaders need.
   File 2 only. */
void ResultsScreen_Init(void) {
    s32 n;

    gSglText = (SglText *)D_00313814[0];
    memset(gSglText, 0, sizeof(SglText));
    gSglText->text = (void *)D_0031381C[0];
    n = gfx_decode_image_dispatch(LOCAL_NAME(gChapterTextPath), gSglText->text, LOAD_BUFFERED, 0);
    gSglText->notes = (void *)((s32)gSglText->text + n);
    gfx_decode_image_dispatch(LOCAL_NAME(gNotesPath), gSglText->notes, LOAD_BUFFERED, 0);
    func_001DAC80();
    ResultsScreen_LoadTextures();
    gSglText->unk90 = (void *)get_first_screen_pack();
    func_0034F0B0(1);
}

/* The render callback of the results screen: draws what the work's state asks for. State 1 is the stats page (step 0)
   or the results screen, state 2 is the note. Draws nothing before the work exists.
   File 2 only. */
void ResultsScreen_Draw(void) {
    if (gSglText != NULL) {
        if (gSglText->state == RESULTS_SHOW_PAGES) {
            if (gSglText->step == RESULTS_STATS_PAGE_STEP) {
                draw_single_stats_page_f2();
            } else {
                draw_single_item_list_page_f2();
            }
            return;
        }
        if (gSglText->state == RESULTS_SHOW_NOTE) {
            draw_results_note();
        }
    }
}

/* Whether the first word of D_008534C0 is not 0. Weak guess: that is the scenario script buffer scenario.c fills, but
   the partner AI also writes 0 to it. Only single.c asks, in File 2.
   File 2 only. */
s32 has_single_script(void) {
    return D_008534C0[0] != 0;
}
