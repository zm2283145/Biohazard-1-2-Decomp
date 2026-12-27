/* PAL FILE 2 | engine > files and disc > localized_name_pal.c */
/* The name of a file in the language picked at the start. */
#include "common.h"
#include "options.h"

extern char *gLanguageSuffixes[];   /* per language: what goes between a file's name and its extension */
extern char gLocalizedName[0x40];
char *strrchr(const char *s, int c);

/* Puts the language's suffix in front of a file name's extension. The result stays in one shared buffer. */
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
