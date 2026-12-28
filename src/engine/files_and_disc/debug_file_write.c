/* BOTH GAMES | engine > files and disc > debug_file_write.c */
/* Writing a file to the disc path (debug output).
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/screen_tex.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define File_Write flFileWrite
#define gCdromPrefix gFlDiscDevice
#define gCdromSuffix gFlDiscFileVersion

#include "capcom/common_9.h"
#include "capcom/dma.h"
#include "capcom/texture.h"
#include "capcom/render_state.h"
#include "capcom/hw_regs.h"
#include "capcom/prim.h"
#include "capcom/padio.h"
#include "capcom/packet_tim2.h"

char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
u32 strlen(const char *s);
char *strupr(char *s);
void adxm_lock_counted(void);
void adxm_unlock_counted(void);
s32 sceOpen(const char *path, s32 flags);
s32 sceClose(s32 fd);
s32 sceWrite(s32 fd, const void *buf, s32 size);

#define IO_WRITE 2
#define IO_CREATE 0x200
#define IO_TRUNCATE 0x400

extern char gCdromPrefix[];     /* "cdrom0:" */
extern char gCdromSuffix[];     /* ";1" */

/*
 * Creates or truncates cdrom0:NAME;1 (NAME upper-cased) and writes size
 * bytes of buf to it. Returns 1, or 0 when the file cannot be opened.
 * flLogOut uses it to start the debug log.
 * Both games.
 */
// src: MH2 0x0017FBA0
// src: MH1 0x0016F370
s32 File_Write(const char *name, const void *buf, s32 size) {
    char path[2048];
    char *nameStart;
    s32 fileDesc;

    strcpy(path, gCdromPrefix);
    nameStart = path + strlen(path);
    strcat(path, name);
    strupr(nameStart);
    strcat(path, gCdromSuffix);
    adxm_lock_counted();
    if ((fileDesc = sceOpen(path, IO_WRITE | IO_CREATE | IO_TRUNCATE)) < 0) {
        adxm_unlock_counted();
        return 0;
    }
    sceWrite(fileDesc, buf, size);
    sceClose(fileDesc);
    adxm_unlock_counted();
    return 1;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char gFlDiscDevice[8] = "cdrom0:";

char gFlDiscFileVersion[16] = ";1";
