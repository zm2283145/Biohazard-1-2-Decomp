// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B6808_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6808.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_004AC1B0 D_00229F60
#define D_004AC1B8 D_00229F68
#define D_00513490 D_00277AD0
#define _make_path func_00182670
#define _strtok func_00182508
extern char *strrchr(const char *, int);
extern unsigned int strlen(const char *);
extern int strcmp(const char *, const char *);
extern char *strcpy(char *, const char *);
extern void Libc_Strcpy(char *, char *) __asm__("strcpy");
extern char *_strtok(char *, char *);
extern char *Libc_Strcat(char *, char *) __asm__("strcat");
extern char D_004AC1B0[];
extern char D_004AC1B8[];
typedef struct { char cwd[0x898]; } MC2Port;
extern MC2Port D_00513490[];

/* Builds the full path of path from the card's current directory, resolving "." and ".."; returns 0 when path is
   too long or goes above the root. */
// src: SYPHON src/lib/func_002B6808.c _make_path
int _make_path(int idx, char *path, char *out) {
    char *tok;
    if (strlen(path) >= 0x80) {
        return 0;
    }
    Libc_Strcpy(out, D_00513490[idx].cwd);
    if (*path == '/') {
        strcpy(out, "/");
        tok = _strtok(path + 1, "/");
    } else {
        tok = _strtok(path, "/");
    }
    while (tok) {
        if (strcmp(tok, D_004AC1B0) == 0) {
            tok = _strtok(0, "/");
        } else if (strcmp(tok, D_004AC1B8) == 0) {
            char *p;
            out[strlen(out) - 1] = 0;
            p = strrchr(out, '/');
            if (!p) {
                return 0;
            }
            p[1] = 0;
            tok = _strtok(0, "/");
        } else {
            Libc_Strcat(out, tok);
            Libc_Strcat(out, "/");
            tok = _strtok(0, "/");
        }
    }
    if (strcmp(out, "/") != 0) {
        *strrchr(out, '/') = 0;
    }
    return 1;
}
