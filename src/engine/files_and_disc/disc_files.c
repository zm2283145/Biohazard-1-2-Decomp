/* BOTH GAMES | engine > files and disc > disc_files.c */
/* The Capcom library's plain disc file functions: read a whole file ("cdrom0:\\NAME;1"), append to one, and file sizes.
   Start with flFileRead. */
#include "capcom/g_alias.h"
#include "capcom/types_4.h"

extern char gFlDiscDevice[];

extern char gFlDiscFileVersion[];

char *strcpy(char *, const char *);

char *strcat(char *, const char *);

u32 strlen(const char *);

char *strupr(char *);

void ADXM_Lock(void);

void ADXM_Unlock(void);

int sceOpen();

int sceWrite();

int sceLseek();

int sceClose();

int sceRead();

/* The disc lock, under the names the symbol lists give its two functions (flFileWrite's too). */
void adxm_lock_counted(void);

void adxm_unlock_counted(void);

extern char gDiscPrefix[];   /* "cdrom0:\\" */
extern char gDiscFileVersion[];   /* ";1" */
extern s32 gDiscLockOn;      /* non-zero: hold the disc lock around file access */
/* The file functions of the Capcom library (the same order and sizes as in Monster Hunter's symbol list). */

/* Does nothing with the path (the file calls below make it before opening a file).
   Both games. */
void empty_hook_before_file_open(char *path) {
}

/* flFileRead: Capcom's low-level library, file read.
   Reads size bytes of a disc file into buf: 1, or 0 when it can't be opened.
   Both games. */
int flFileRead(char *name, void *buf, int size) {
    char path[2048];
    char *p;
    int fd;

    strcpy(path, gFlDiscDevice);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, gFlDiscFileVersion);
    empty_hook_before_file_open(path);
    adxm_lock_counted();
    fd = sceOpen(path, 1);
    if (fd < 0) {
        adxm_unlock_counted();
        return 0;
    }
    sceRead(fd, buf, size);
    sceClose(fd);
    adxm_unlock_counted();
    return 1;
}

/* flFileAppend: Capcom's low-level library, file append.
   Appends a buffer to the end of a named file under the game's folder.
   Both games. */
// src: MH1 0x0016F440
int flFileAppend(char *name, void *buf, int size) {
    char path[2048];
    char *p;
    int fd;

    strcpy(path, gFlDiscDevice);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, gFlDiscFileVersion);
    ADXM_Lock();
    if ((fd = sceOpen(path, 2)) < 0) {
        ADXM_Unlock();
        return 0;
    }
    sceLseek(fd, 0, 2);
    sceWrite(fd, buf, size);
    sceClose(fd);
    ADXM_Unlock();
    return 1;
}

/* flFileLength: Capcom's low-level library, file length.
   The size of a disc file (0 when it can't be opened).
   Both games. */
int flFileLength(char *name) {
    char path[2048];
    char *p;
    int fd;
    int size;

    strcpy(path, gFlDiscDevice);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, gFlDiscFileVersion);
    empty_hook_before_file_open(path);
    ADXM_Lock();
    if ((fd = sceOpen(path, 1)) < 0) {
        ADXM_Unlock();
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    sceClose(fd);
    ADXM_Unlock();
    return size;
}

/* Size in bytes of a file on the disc, 0 if it doesn't exist.
   Both games. */
s32 get_file_length(const char *name) {
    char path[2048];
    char *p;
    s32 fd, size;

    strcpy(path, gDiscPrefix);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, gDiscFileVersion);
    if (gDiscLockOn != 0) {
        ADXM_Lock();
    }
    if ((fd = sceOpen(path, 1)) < 0) {
        if (gDiscLockOn != 0) {
            ADXM_Unlock();
        }
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    sceClose(fd);
    if (gDiscLockOn != 0) {
        ADXM_Unlock();
    }
    return size;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char gDiscPrefix[8] = "cdrom0:";

#ifdef VERSION_F2
char gDiscFileVersion[] = ";1";
#else
char gDiscFileVersion[16] = ";1";
#endif
