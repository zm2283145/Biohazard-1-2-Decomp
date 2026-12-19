/* FILE 2 ONLY | engine > starting up > bootinit_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   src/engine/starting_up/bootinit.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "task.h"
#include "tim2.h"
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
extern u32 D_00306650[];    /* (Options) the event list */
extern u32 D_00306654[];
extern char D_00247470[];
extern char D_002474A0[];
/* Texture file names, by texture id range (see build_texture_file_name); kind 0 is a texture (DATA\ROM\TEX\
   ... .TEX), 1 a model (DATA\ROM\MODEL\...). */
extern char *gAssetNamePrefixes[2];
extern char gAssetFileName[];   /* the name */
extern char kTexSuffix[];   /* ".TEX" */
extern char D_002472C0[];
extern char D_002472D0[];

/* Builds the file name of asset n of the given kind, in File 2's format, in a shared text buffer and returns it.
   File 2 only. */
char *func_001D4060(s32 n, s32 kind) {
    sprintf(gAssetFileName, D_002472C0, gAssetNamePrefixes[kind], n);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Builds the file name of asset n of the given kind, in File 2's second format, in a shared text buffer and
   returns it.
   File 2 only. */
char *func_001D40D0(s32 n, s32 kind) {
    sprintf(gAssetFileName, D_002472D0, gAssetNamePrefixes[kind], n);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Loads the event list to addr.
   File 2 only. */
s32 load_event_list_to_addr(u32 addr) {
    D_00306650[0] = addr;
    return gfx_decode_image_dispatch(D_00247470, (void *)addr, 1, 0);
}

/* Loads the event list to addr.
   File 2 only. */
s32 load_event_list(u32 addr) {
    D_00306654[0] = addr;
    return gfx_decode_image_dispatch(D_002474A0, (void *)addr, 1, 0);
}
