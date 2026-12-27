// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 2 ONLY | engine > not sorted yet > archive_pictures_f2.c */
/* PAL File 2 has a copy of these pictures for each language. */
#ifdef VERSION_F2_PAL
char *localize_file_name(char *name);
#define IN_LANGUAGE(name) localize_file_name(name)
#else
#define IN_LANGUAGE(name) (name)
#endif

/* FILE 2 ONLY | engine > not sorted yet > archive_pictures_f2.c */
#include "common.h"
#include "options.h"

typedef struct F2BundleEntry {
    s32 offset;
    s32 size;
} F2BundleEntry;

extern u8 *gLabelFile[];
extern s32 D_00313868[];
extern u16 D_003137BA[];
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void *memcpy(void *dst, const void *src, u32 n);
s32 sprintf(char *buf, const char *fmt, ...);

char D_002474D0[48] = "data/rom/scene/item_msg/pit_comn.dat";

char D_00247500[40] = "data/rom/scene/item_msg/pit_s%03d.dat";

s32 load_archive_pictures_to_memory(u32 where) {
    char name[256];
    s32 dst;
    s32 total;
    u8 *buf;
    F2BundleEntry *e;
    s32 n;
    s32 i;
    s32 j;

    total = 0;
    buf = (u8 *)gOptions.workMemory;
    dst = where;

    gLabelFile[0] = (u8 *)dst;
    if (gfx_decode_image_dispatch(IN_LANGUAGE(D_002474D0), buf, 1, 0) != 0) {
        e = (F2BundleEntry *)(buf + 8);
        for (i = 0; i < *(s32 *)(buf + 4) - 1; i++) {
            e++;
        }
        n = e->size;
        total += n;
        memcpy((void *)dst, buf + e->offset, n);
        dst = (n + dst + 0x3F) & ~0x3F;
    }
    D_00313868[0] = dst;
    sprintf(name, D_00247500, D_003137BA[0]);
    if (gfx_decode_image_dispatch(IN_LANGUAGE(name), buf, 0x10001, 0) == 0) {
        return total;
    }
    e = (F2BundleEntry *)(buf + 8);
    j = 0;
    do {
        j++;
        e++;
    } while (j < 3);
    n = e->size;
    total += n;
    memcpy((void *)dst, buf + e->offset, n);
    return total;
}

#ifdef VERSION_F2_PAL
extern char *gLanguageSuffixes[];   /* per language: what goes between a file's name and its extension */
extern char gLocalizedName[0x40];
char *strrchr(const char *s, int c);

/* Puts the language's suffix in front of a file name's extension. The result stays in one shared buffer.
   PAL File 2 only. */
char *localize_file_name(char *name) {
    char base[0x40];
    char *extension;

    memset(base, 0, sizeof(base));
    extension = strrchr(name, '.');
    memcpy(base, name, extension - name);
    memset(gLocalizedName, 0, sizeof(gLocalizedName));
    sprintf(gLocalizedName, "%s%s%s", base, gLanguageSuffixes[gOptions.language], extension);
    return gLocalizedName;
}
#endif
