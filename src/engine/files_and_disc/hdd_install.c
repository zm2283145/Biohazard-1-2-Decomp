/* BOTH GAMES | engine > files and disc > hdd_install.c */
/* Boot: the hard disk check, and the job that installs the game onto the HDD (the game can run from there):
   it creates the game's partition and copies the files in gHddInstallFiles. */
#include "task.h"
#include "options.h"

typedef struct HddFile {
    char *name;         /* 0x0 */
    s32 discSize;       /* 0x4 */
    s32 hddSize;        /* 0x8 */
} HddFile;

/* The install job: one step of gHddInstallSteps a frame, by step. */
typedef struct {
    s32 step;           /* 0x00 */
    s32 copyStep;       /* 0x04: step within the copy of one file: open, copy a block, close */
    s32 result;         /* 0x08: 1 busy, 0 done, else an error */
    u8 *buffer;         /* 0x0C: work buffer, right after the job */
    s32 clusterSize;    /* 0x10: the partition's cluster size in bytes */
    s32 blockSize;      /* 0x14: bytes copied a call */
    HddFile *files;     /* 0x18 */
    s32 count;          /* 0x1C: files */
    s32 sectors;        /* 0x20: sectors the files need */
    s32 file;           /* 0x24: the file being copied */
    s32 srcFd;          /* 0x28: the file read from, on the disc */
    s32 dstFd;          /* 0x2C: the file written to, on the HDD */
    s32 bytesDone;      /* 0x30: bytes done of this file; before the copy, hddrc.bin's size */
    s32 clusterBytes;   /* 0x34: bytes done in all, counted in whole clusters */
    f32 percent;        /* 0x38: percentage done */
    u8 *resData;        /* 0x3C: gcres.bin, loaded after hddrc.bin */
    s32 resSize;        /* 0x40: its size */
} HddJob;               /* 0x44 */

/* One partition size the HDD can hold. */
typedef struct {
    s32 have;           /* 0x00: partitions of this size on the HDD */
    s32 canAdd;         /* 0x04: one more fits in the free space */
    u32 total;          /* 0x08: both */
    u32 sectors;        /* 0x0C */
    char name[0x10];    /* 0x10: the size as hdd0: takes it, "128M" or "2G" */
} HddPartSize;

/* sceDread's entry (the fields used) */
typedef struct {
    u32 mode;           /* 0x00 */
    u32 attr;           /* 0x04 */
    u32 size;           /* 0x08 */
    u8 unkC[0x40 - 0xC];
    char name[0x100];   /* 0x40 */
    u32 unk140;
} IoDirent;

#define HDD_SMALLEST_PARTITION 262144  /* sectors of 512 bytes: 128 MB */

extern HddJob *gHddJob;
extern void (*gHddInstallSteps[])(HddJob *job);
extern HddFile gHddInstallFiles[];
extern HddPartSize gHddPartSizes[26];
extern u32 gHddSizesCounted;          /* sizes counted */
extern s8 *gHddLayoutPartitions[];        /* layouts: partitions needed per size, -1 ends each */
extern s8 *gHddLayoutExtents[];        /* layouts: sub-partitions to add per size */
extern char *gHddResFileNames[];      /* names of the files written from gcres.bin: "/res/info.sys" and two pictures */
extern char *gHddrcName, *gGcresName;   /* "hddrc.bin" and "gcres.bin" */
extern s32 gHddLargestPartition;          /* largest partition size of the chosen layout */
extern s32 gHddLayout;          /* chosen layout */
extern char gHddDevice[];       /* "hdd0:" */
extern char gPfsDevice[];       /* "pfs:" */
extern char gGigabytesFmt[], gMegabytesFmt[];     /* "%dG", "%dM" */
extern char gGamePartitionName[];       /* the game's partition */
extern char gPartitionArgsFmt[];       /* "%s,,%s,PFS" */
extern char gResFolderPath[];       /* "pfs0:/res" */

extern s32 gHddStatus;      /* the HDD's status: 0 ready, 1 not formatted, 2 unusable, 3 none */
extern s32 gHddPartitionState;      /* the game's partition: 0 none, 1 ready, 2 out of date (a file differs) */
extern u16 gCtrl[];    /* player 1's buttons pressed (Ctrl.pressed) */
extern u32 *gHddInstallMessages[];   /* messages */

s32 sceOpen(const char *name, s32 flag, ...);
s32 sceClose(s32 fd);
s32 sceLseek(s32 fd, s32 offset, s32 whence);
s32 sceRead(s32 fd, void *buf, s32 size);
s32 sceWrite(s32 fd, const void *buf, s32 size);
s32 sceMkdir(const char *name, s32 mode);
s32 sceFormat(const char *name, const char *blockdev, void *arg, s32 len);
s32 sceIoctl2(s32 fd, s32 cmd, void *arg, u32 arglen, void *buf, u32 buflen);
s32 sceDevctl(const char *name, s32 cmd, void *arg, u32 arglen, void *buf, u32 buflen);
s32 sceDopen(const char *name);
s32 sceDread(s32 fd, IoDirent *buf);
s32 sceDclose(s32 fd);
u32 strlen(const char *s);
char *strcpy(char *dst, const char *src);
void build_disc_path(char *dst, const char *name);
void build_hdd_file_path(char *dst, const char *name);
void build_partition_name(char *dst, const char *name, s32 key);
s32 delete_hdd_partition(void);
s32 delete_game_partition(void);
s32 mount_hdd_partition_pfs0(s32 mode);
s32 unmount_pfs0(void);
void set_active_font_draw_order(s32 z);
void set_font_square_size(s32 size);
void set_active_font_palette_index(s32 clut);
void switch_file_source_hdd_or_disc(s32 install);
void draw_message_line_list(u32 *msg, s32 x, s32 y);
void latch_hdd_install_error(HddJob *job, s32 err);
void abort_hdd_install(HddJob *job, s32 err);

#ifndef VERSION_F2
extern char D_00233EE0[];
extern unsigned char D_00232630[];
extern unsigned char D_00232B18[];
extern unsigned char D_00239FB8[];
extern unsigned char D_00239FBC[];
extern unsigned char D_00239FC4[];
extern unsigned char D_00239FC8[];
extern unsigned char D_00239FCC[];
extern unsigned char D_00239FD4[];
#endif
void complete_hdd_install(HddJob *job);
void copy_disc_files_to_hdd(HddJob *job);
void format_and_mount_hdd_partition(HddJob *job);
void install_create_game_partition(HddJob *job);
void install_delete_old_partition(HddJob *job);
void install_load_two_disc_files(HddJob *job);
void install_write_resource_files(HddJob *job);
void pick_hdd_install_layout(HddJob *job);
#ifdef VERSION_F2
extern char D_00240870[];
extern unsigned char D_0023EA40[];
extern unsigned char D_0023EB48[];
extern unsigned char D_00240C88[];
extern unsigned char D_00249448[];
extern unsigned char D_00249458[];
extern unsigned char D_00249468[];
extern unsigned char D_0024946C[];
extern unsigned char D_00249474[];
extern unsigned char D_00249478[];
extern unsigned char D_0024947C[];
extern unsigned char D_00249484[];
extern unsigned char D_00249488[];
extern unsigned char D_0024948C[];
extern unsigned char D_00249494[];
extern unsigned int D_00240C90[];
#endif

char D_00232080[16] = "netbio00.dat";

HddFile gHddInstallFiles[2] = {
    { (char *)D_00232080, 0, 0 },
    { NULL, 0, 0 },
};

#ifdef VERSION_F2
u32 D_00249450[4] = {
    0x01010000U, 0x000000FFU, 0x01000100U, 0x000000FFU,
};

u32 D_00249460[4] = {
    0x01000001U, 0x000000FFU, 0xFF030000U, 0xFF020100U,
};

u32 D_00249470[4] = {
    0xFF020001U, 0xFF010300U, 0xFF010201U, 0xFF010103U,
};

u32 D_00249480[4] = {
    0xFF010005U, 0x00FF0500U, 0x00FF0401U, 0x00FF0303U,
};

unsigned int D_00249490[2] = {
    0x00FF0205U, 0x00FF0107U,
};

s8 *gHddLayoutPartitions[20] = {
    (s8 *)D_00249448, (s8 *)D_00249450, (s8 *)D_00249458, (s8 *)D_00249460, (s8 *)D_00249468, (s8 *)D_0024946C,
    (s8 *)D_00249470, (s8 *)D_00249474, (s8 *)D_00249478, (s8 *)D_0024947C, (s8 *)D_00249480, (s8 *)D_00249484,
    (s8 *)D_00249488, (s8 *)D_0024948C, (s8 *)D_00249490, (s8 *)D_00249494, NULL, NULL, NULL, NULL,
};

s8 *gHddLayoutExtents[20] = {
    (s8 *)D_00249460, (s8 *)D_00249460, (s8 *)D_00249460, (s8 *)D_00249460, (s8 *)D_00249478, (s8 *)D_00249478,
    (s8 *)D_00249478, (s8 *)D_00249478, (s8 *)D_00249478, (s8 *)D_0024947C, (s8 *)D_00249480, (s8 *)D_00249494,
    (s8 *)D_00249494, (s8 *)D_00249494, (s8 *)D_00249494, (s8 *)D_00249494, NULL, NULL, NULL, NULL,
};
#else
u32 D_00239FB0[4] = {
    0x01000000U, 0x000000FFU, 0xFF020000U, 0xFF010200U,
};

u32 D_00239FC0[4] = {
    0xFF010102U, 0xFF010004U, 0x00FF0400U, 0x00FF0302U,
};

unsigned int D_00239FD0[2] = {
    0x00FF0204U, 0x00FF0106U,
};

s8 *gHddLayoutPartitions[12] = {
    (s8 *)D_00239FB0, (s8 *)D_00239FB8, (s8 *)D_00239FBC, (s8 *)D_00239FC0, (s8 *)D_00239FC4, (s8 *)D_00239FC8,
    (s8 *)D_00239FCC, (s8 *)D_00239FD0, (s8 *)D_00239FD4, NULL, NULL, NULL,
};

s8 *gHddLayoutExtents[10] = {
    (s8 *)D_00239FB0, (s8 *)D_00239FBC, (s8 *)D_00239FBC, (s8 *)D_00239FC0, (s8 *)D_00239FC4, (s8 *)D_00239FD4,
    (s8 *)D_00239FD4, (s8 *)D_00239FD4, (s8 *)D_00239FD4, NULL,
};
#endif

char D_002320B0[16] = "/res/info.sys";

char D_002320C0[32] = "/res/jkt_001.png";

char D_002320E0[16] = "/res/jkt_cp.png";

#ifdef VERSION_F2
char D_0023DEF0[24] = "/res/jkt_002.png";

char *gHddResFileNames[4] = {
    (char *)D_002320B0, (char *)D_002320C0, (char *)D_002320E0, (char *)D_0023DEF0,
};
#else
char *gHddResFileNames[3] = {
    (char *)D_002320B0, (char *)D_002320C0, (char *)D_002320E0,
};
#endif

void (*gHddInstallSteps[8])(HddJob *job) = {
    (void (*)(HddJob *job))install_delete_old_partition, (void (*)(HddJob *job))pick_hdd_install_layout,
    (void (*)(HddJob *job))install_load_two_disc_files, (void (*)(HddJob *job))install_create_game_partition,
    (void (*)(HddJob *job))format_and_mount_hdd_partition, (void (*)(HddJob *job))install_write_resource_files,
    (void (*)(HddJob *job))copy_disc_files_to_hdd, (void (*)(HddJob *job))complete_hdd_install,
};

#ifndef VERSION_F2
char *D_00217F80[4] = {
    "\203\121\201\133\203\200\203\146\201\133\203\136\202\315\203\156\201\133\203\150"
    "\203\146\203\102\203\130\203\116\203\150\203\211\203\103\203\165\202\311",
    "\202\267\202\305\202\311\203\103\203\223\203\130\203\147\201\133\203\213\202\263"
    "\202\352\202\304\202\242\202\334\202\267\201\102",
    "\217\343\217\221\202\253\203\103\203\223\203\130\203\147\201\133\203\213\202\360"
    "\215\163\202\242\202\334\202\267\202\251\201\110",
    NULL,
};

char D_00233DE0[48] = "\203Q\201[\203\200\203f\201[\203^\202\360\203n\201[\203h\203f\203B\203X\203N"
    "\203h\203\211\203C\203u\202\311";

char D_00233E10[48] = "\203C\203\223\203X\203g\201[\203\213\202\267\202\351\202\306\201A\203Q\201[\203"
    "\200\202\360\202\346\202\350\211\365\223K\202\311";

char D_00233E40[32] = "\227V\202\324\216\226\202\252\202\305\202\253\202\334\202\267\201B";

char D_00233E60[48] = "\203C\203\223\203X\203g\201[\203\213\202\267\202\351\202\311\202\315\203n\201["
    "\203h\203f\203B\203X\203N\203h\203\211\203C\203u\202\311";

char D_00233E90[48] = "%a\202l\202a\210\310\217\343\202\314\213\363\202\253\227e\227\312\202\252\225K"
    "\227v\202\305\202\267\201B";

char D_00233EC0[32] = "\203C\203\223\203X\203g\201[\203\213\202\360\215s\202\242\202\334\202\267\202"
    "\251\201H";

unsigned int D_00217F90[8] = {
    (unsigned int)D_00233DE0, (unsigned int)D_00233E10, (unsigned int)D_00233E40, (unsigned int)D_00233E60,
    (unsigned int)D_00233E90, (unsigned int)D_00232630, (unsigned int)D_00233EC0, 0x00000000U,
};

char D_00233F00[16] = "\201@\202\315\202\242";

unsigned int D_00217FB0[4] = {
    (unsigned int)D_00233F00, (unsigned int)D_00232B18, 0x00000000U, 0x00000000U,
};

char *D_00217FC0[5] = {
    "\203\121\201\133\203\200\203\146\201\133\203\136\202\360\203\103\203\223\203\130"
    "\203\147\201\133\203\213\202\265\202\304\202\242\202\334\202\267\201\102",
    "\042\120\154\141\171\123\164\141\164\151\157\156\040\062\042\226\173\221\314\202"
    "\314\223\144\214\271\202\360\220\330\202\301\202\275\202\350\201\101\203\212\203"
    "\132\203\142\203\147",
    "\202\265\202\275\202\350\203\156\201\133\203\150\203\146\203\102\203\130\203\116"
    "\203\150\203\211\203\103\203\165\202\360\042\120\154\141\171\123\164\141\164\151"
    "\157\156\040\062\042\226\173\221\314",
    "\202\251\202\347\212\117\202\265\202\275\202\350\202\265\202\310\202\242\202\305"
    "\202\255\202\276\202\263\202\242\201\102",
    NULL,
};

char D_00233FD0[32] = "\203C\203\223\203X\203g\201[\203\213\202\252\212\256\227\271\202\265\202\334"
    "\202\265\202\275\201B";

char D_00233FF0[32] = "\203C\203\223\203X\203g\201[\203\213\202\311\216\270\224s\202\265\202\334\202"
    "\265\202\275\201B";

char D_00234010[32] = "\203C\203\223\203X\203g\201[\203\213\202\360\222\206\216~\202\265\202\334\202"
    "\267\202\251\201H";

char D_00234030[32] = "\203C\203\223\203X\203g\201[\203\213\202\360\222\206\216~\202\265\202\334\202"
    "\265\202\275\201B";

/* One of the messages in gHddInstallMessages. */
char *D_00217FE0[8] = {
    D_00233FD0, D_00233FF0, D_00234010, D_00234030, D_00233EE0,
};

char *D_00218000[4] = {
    "\203\121\201\133\203\200\203\146\201\133\203\136\202\252\203\156\201\133\203\150"
    "\203\146\203\102\203\130\203\116\203\150\203\211\203\103\203\165\202\311",
    "\220\263\202\265\202\255\203\103\203\223\203\130\203\147\201\133\203\213\202\263"
    "\202\352\202\304\202\242\202\334\202\271\202\361\201\102",
    "\215\304\203\103\203\223\203\130\203\147\201\133\203\213\202\360\215\163\202\301"
    "\202\304\202\255\202\276\202\263\202\242\201\102",
    NULL,
};

char *D_00218010[4] = {
    "\203\156\201\133\203\150\203\146\203\102\203\130\203\116\203\150\203\211\203\103"
    "\203\165\202\252\217\211\212\372\211\273\202\263\202\352\202\304\202\242\202\334"
    "\202\271\202\361\201\102",
    "\203\156\201\133\203\150\203\146\203\102\203\130\203\116\203\150\203\211\203\103"
    "\203\165\202\311\225\164\221\256\202\314\216\346\210\265\220\340\226\276\217\221"
    "\202\314",
    "\216\167\216\246\202\311\217\135\202\301\202\304\217\211\212\372\211\273\202\360"
    "\215\163\202\301\202\304\211\272\202\263\202\242\201\102",
    NULL,
};

char *D_00218020[4] = {
    "\203\121\201\133\203\200\203\146\201\133\203\136\202\252\203\156\201\133\203\150"
    "\203\146\203\102\203\130\203\116\203\150\203\211\203\103\203\165\202\311",
    "\220\263\202\265\202\255\203\103\203\223\203\130\203\147\201\133\203\213\202\263"
    "\202\352\202\304\202\242\202\334\202\271\202\361\201\102",
    "\215\304\203\103\203\223\203\130\203\147\201\133\203\213\202\360\215\163\202\242"
    "\202\334\202\267\202\251\201\110",
    NULL,
};

char *D_00218030[3] = {
    "\203\103\203\223\203\130\203\147\201\133\203\213\222\206\216\176",
    "\203\160\203\154\203\213\210\332\223\256",
    NULL,
};

char *D_00218040[4] = {
    "\203\103\203\223\203\130\203\147\201\133\203\213\222\206\202\311\203\107\203\211"
    "\201\133\202\252\224\255\220\266\202\265\202\334\202\265\202\275\201\102",
    "\203\156\201\133\203\150\203\146\203\102\203\130\203\116\203\150\203\211\203\103"
    "\203\165\202\314\220\332\221\261\202\360\212\155\224\106\202\265\202\304",
    "\215\304\223\170\203\103\203\223\203\130\203\147\201\133\203\213\202\360\202\265"
    "\202\304\202\255\202\276\202\263\202\242\201\102",
    NULL,
};

char *D_00218070[3] = {
    "\074\143\061\076\203\156\201\133\203\150\203\146\203\102\203\130\203\116\203\150"
    "\203\211\203\103\203\165\220\352\227\160\225\224\211\256",
    "\074\143\060\076\202\314\202\275\202\337\223\374\216\272\202\305\202\253\202\334"
    "\202\271\202\361\202\305\202\265\202\275\201\102",
    NULL,
};

char *D_00218080[3] = {
    "\074\143\061\076\203\146\203\102\203\130\203\116\220\352\227\160\225\224\211\256",
    "\074\143\060\076\202\314\202\275\202\337\223\374\216\272\202\305\202\253\202\334"
    "\202\271\202\361\202\305\202\265\202\275\201\102",
    NULL,
};

char *D_00218090[4] = {
    "\074\143\061\076\203\156\201\133\203\150\203\146\203\102\203\130\203\116\220\352"
    "\227\160\225\224\211\256\074\143\060\076\202\305\202\267\201\102",
    "\203\156\201\133\203\150\203\146\203\102\203\130\203\116\203\150\203\211\203\103"
    "\203\165\202\311\203\103\203\223\203\130\203\147\201\133\203\213",
    "\202\263\202\352\202\304\202\242\202\351\203\146\201\133\203\136\202\360\216\147"
    "\227\160\202\265\202\334\202\267\202\251\201\110",
    NULL,
};

char *D_002180A0[3] = {
    "\074\143\061\076\203\146\203\102\203\130\203\116\220\352\227\160\225\224\211\256"
    "\074\143\060\076\202\305\202\267\201\102",
    "\203\146\203\102\203\130\203\116\202\314\203\146\201\133\203\136\202\360\216\147"
    "\227\160\202\265\202\334\202\267\202\251\201\110",
    NULL,
};

char *D_0023A070[2] = {
    "\211\275\202\251\203\173\203\136\203\223\202\360\211\237\202\265\202\304\202\255"
    "\202\276\202\263\202\242\201\102",
    NULL,
};

u32 *gHddInstallMessages[16] = {
    (u32 *)D_00217F90, (u32 *)D_00217F80, (u32 *)D_0023A070, (u32 *)D_00217FB0, (u32 *)D_00217FC0, (u32 *)D_00217FE0,
    (u32 *)D_00218000, (u32 *)D_00218010, (u32 *)D_00218020, (u32 *)D_00218030, (u32 *)D_00218040, (u32 *)D_00218040,
    (u32 *)D_00218070, (u32 *)D_00218080, (u32 *)D_00218090, (u32 *)D_002180A0,
};

char D_00232090[16] = "hddrc.bin";

char D_002320A0[16] = "gcres.bin";
#endif

char gGigabytesFmt[16] =
    "%dG\0\0\0\0\0"
    "%dM";

char gPartitionArgsFmt[] = "%s,,%s,PFS";

char gResFolderPath[] = "pfs0:/res";

#ifdef VERSION_F2
char *D_0021DB30[4] = {
    "\203\121\201\133\203\200\203\146\201\133\203\136\202\315\203\156\201\133\203\150"
    "\203\146\203\102\203\130\203\116\203\150\203\211\203\103\203\165\202\311",
    "\202\267\202\305\202\311\203\103\203\223\203\130\203\147\201\133\203\213\202\263"
    "\202\352\202\304\202\242\202\334\202\267\201\102",
    "\217\343\217\221\202\253\203\103\203\223\203\130\203\147\201\133\203\213\202\360"
    "\215\163\202\242\202\334\202\267\202\251\201\110",
    NULL,
};

extern char D_0023E440[];   /* "" */

char *D_0021DB40[8] = {
    "\203\121\201\133\203\200\203\146\201\133\203\136\202\360\203\156\201\133\203\150"
    "\203\146\203\102\203\130\203\116\203\150\203\211\203\103\203\165\202\311",
    "\203\103\203\223\203\130\203\147\201\133\203\213\202\267\202\351\202\306\201\101"
    "\203\121\201\133\203\200\202\360\202\346\202\350\211\365\223\113\202\311",
    "\227\126\202\324\216\226\202\252\202\305\202\253\202\334\202\267\201\102",
    "\203\103\203\223\203\130\203\147\201\133\203\213\202\267\202\351\202\311\202\315"
    "\203\156\201\133\203\150\203\146\203\102\203\130\203\116\203\150\203\211\203\103"
    "\203\165\202\311",
    "\045\141\202\154\202\141\210\310\217\343\202\314\213\363\202\253\227\145\227\312"
    "\202\252\225\113\227\166\202\305\202\267\201\102",
    D_0023E440,
    "\203\103\203\223\203\130\203\147\201\133\203\213\202\360\215\163\202\242\202\334"
    "\202\267\202\251\201\110",
    NULL,
};

char D_00240890[16] = "\201@\202\315\202\242";

unsigned int f2_D_0021DB60[4] = {
    (unsigned int)D_00240890, (unsigned int)D_0023EA40, 0x00000000U, 0x00000000U,
};

char *D_0021DB70[5] = {
    "\203\121\201\133\203\200\203\146\201\133\203\136\202\360\203\103\203\223\203\130"
    "\203\147\201\133\203\213\202\265\202\304\202\242\202\334\202\267\201\102",
    "\042\120\154\141\171\123\164\141\164\151\157\156\040\062\042\226\173\221\314\202"
    "\314\223\144\214\271\202\360\220\330\202\301\202\275\202\350\201\101\203\212\203"
    "\132\203\142\203\147",
    "\202\265\202\275\202\350\203\156\201\133\203\150\203\146\203\102\203\130\203\116"
    "\203\150\203\211\203\103\203\165\202\360\042\120\154\141\171\123\164\141\164\151"
    "\157\156\040\062\042\226\173\221\314",
    "\202\251\202\347\212\117\202\265\202\275\202\350\202\265\202\310\202\242\202\305"
    "\202\255\202\276\202\263\202\242\201\102",
    NULL,
};

char D_00240960[32] = "\203C\203\223\203X\203g\201[\203\213\202\252\212\256\227\271\202\265\202\334"
    "\202\265\202\275\201B";

char D_00240980[32] = "\203C\203\223\203X\203g\201[\203\213\202\311\216\270\224s\202\265\202\334\202"
    "\265\202\275\201B";

char D_002409A0[32] = "\203C\203\223\203X\203g\201[\203\213\202\360\222\206\216~\202\265\202\334\202"
    "\267\202\251\201H";

char D_002409C0[32] = "\203C\203\223\203X\203g\201[\203\213\202\360\222\206\216~\202\265\202\334\202"
    "\265\202\275\201B";

/* File 2's copy of the same message box. */
char *D_0021DB90[8] = {
    D_00240960, D_00240980, D_002409A0, D_002409C0, D_00240870,
};

char *f2_D_0021DBB0[4] = {
    "\203\121\201\133\203\200\203\146\201\133\203\136\202\252\203\156\201\133\203\150"
    "\203\146\203\102\203\130\203\116\203\150\203\211\203\103\203\165\202\311",
    "\220\263\202\265\202\255\203\103\203\223\203\130\203\147\201\133\203\213\202\263"
    "\202\352\202\304\202\242\202\334\202\271\202\361\201\102",
    "\215\304\203\103\203\223\203\130\203\147\201\133\203\213\202\360\215\163\202\301"
    "\202\304\202\255\202\276\202\263\202\242\201\102",
    NULL,
};

char *D_0021DBC0[4] = {
    "\203\156\201\133\203\150\203\146\203\102\203\130\203\116\203\150\203\211\203\103"
    "\203\165\202\252\217\211\212\372\211\273\202\263\202\352\202\304\202\242\202\334"
    "\202\271\202\361\201\102",
    "\203\156\201\133\203\150\203\146\203\102\203\130\203\116\203\150\203\211\203\103"
    "\203\165\202\311\225\164\221\256\202\314\216\346\210\265\220\340\226\276\217\221"
    "\202\314",
    "\216\167\216\246\202\311\217\135\202\301\202\304\217\211\212\372\211\273\202\360"
    "\215\163\202\301\202\304\211\272\202\263\202\242\201\102",
    NULL,
};

char *f2_D_0021DBD0[4] = {
    "\203\121\201\133\203\200\203\146\201\133\203\136\202\252\203\156\201\133\203\150"
    "\203\146\203\102\203\130\203\116\203\150\203\211\203\103\203\165\202\311",
    "\220\263\202\265\202\255\203\103\203\223\203\130\203\147\201\133\203\213\202\263"
    "\202\352\202\304\202\242\202\334\202\271\202\361\201\102",
    "\215\304\203\103\203\223\203\130\203\147\201\133\203\213\202\360\215\163\202\242"
    "\202\334\202\267\202\251\201\110",
    NULL,
};

char *D_0021DBE0[3] = {
    "\203\103\203\223\203\130\203\147\201\133\203\213\222\206\216\176",
    "\203\160\203\154\203\213\210\332\223\256",
    NULL,
};

char *f2_D_0021DBF0[4] = {
    "\203\103\203\223\203\130\203\147\201\133\203\213\222\206\202\311\203\107\203\211"
    "\201\133\202\252\224\255\220\266\202\265\202\334\202\265\202\275\201\102",
    "\203\156\201\133\203\150\203\146\203\102\203\130\203\116\203\150\203\211\203\103"
    "\203\165\202\314\220\332\221\261\202\360\212\155\224\106\202\265\202\304",
    "\215\304\223\170\203\103\203\223\203\130\203\147\201\133\203\213\202\360\202\265"
    "\202\304\202\255\202\276\202\263\202\242\201\102",
    NULL,
};

char *D_0021DC20[3] = {
    "\074\143\061\076\203\156\201\133\203\150\203\146\203\102\203\130\203\116\203\150"
    "\203\211\203\103\203\165\220\352\227\160\225\224\211\256",
    "\074\143\060\076\202\314\202\275\202\337\223\374\216\272\202\305\202\253\202\334"
    "\202\271\202\361\202\305\202\265\202\275\201\102",
    NULL,
};

char *D_0021DC30[3] = {
    "\074\143\061\076\203\146\203\102\203\130\203\116\220\352\227\160\225\224\211\256",
    "\074\143\060\076\202\314\202\275\202\337\223\374\216\272\202\305\202\253\202\334"
    "\202\271\202\361\202\305\202\265\202\275\201\102",
    NULL,
};

char *f2_D_0021DC40[4] = {
    "\074\143\061\076\203\156\201\133\203\150\203\146\203\102\203\130\203\116\220\352"
    "\227\160\225\224\211\256\074\143\060\076\202\305\202\267\201\102",
    "\203\156\201\133\203\150\203\146\203\102\203\130\203\116\203\150\203\211\203\103"
    "\203\165\202\311\203\103\203\223\203\130\203\147\201\133\203\213",
    "\202\263\202\352\202\304\202\242\202\351\203\146\201\133\203\136\202\360\216\147"
    "\227\160\202\265\202\334\202\267\202\251\201\110",
    NULL,
};

char *D_0021DC50[3] = {
    "\074\143\061\076\203\146\203\102\203\130\203\116\220\352\227\160\225\224\211\256"
    "\074\143\060\076\202\305\202\267\201\102",
    "\203\146\203\102\203\130\203\116\202\314\203\146\201\133\203\136\202\360\216\147"
    "\227\160\202\265\202\334\202\267\202\251\201\110",
    NULL,
};

char D_00240C78[8] = "\216c\202\350\201@";

u32 D_00240C80[4] = {
    0xDD8DBB8CU, 0x00004081U, 0x0000AA95U, 0x00000000U,
};

unsigned int D_0021DC60[8] = {
    (unsigned int)D_0023EB48, (unsigned int)D_00240C78, (unsigned int)D_00240C80, (unsigned int)D_00240C88,
    (unsigned int)D_00240C90, 0x00000000U, 0x00000000U, 0x00000000U,
};

char *D_00249538[2] = {
    "\211\275\202\251\203\173\203\136\203\223\202\360\211\237\202\265\202\304\202\255"
    "\202\276\202\263\202\242\201\102",
    NULL,
};

unsigned int D_0021DC80[20] = {
    (unsigned int)D_0021DB40, (unsigned int)D_0021DB30, (unsigned int)D_00249538,
    (unsigned int)f2_D_0021DB60, (unsigned int)D_0021DB70, (unsigned int)D_0021DB90,
    (unsigned int)f2_D_0021DBB0, (unsigned int)D_0021DBC0, (unsigned int)f2_D_0021DBD0,
    (unsigned int)D_0021DBE0, (unsigned int)f2_D_0021DBF0, (unsigned int)f2_D_0021DBF0,
    (unsigned int)D_0021DC20, (unsigned int)D_0021DC30, (unsigned int)f2_D_0021DC40,
    (unsigned int)D_0021DC50, (unsigned int)D_0021DC60, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 **gHddMessagesByLanguage[8] = { (u32 **)D_0021DC80 };

char D_0023DE90[16] = "hddrc.bin";

char D_0023DEA0[16] = "gcres.bin";
#endif

#ifdef VERSION_F2
char gGamePartitionName[24] = "PP.SLPM-65692..OB2";

unsigned int D_00240C90[2] = {
    0x00006295U, 0x00000000U,
};
#else
char gGamePartitionName[24] = "PP.SLPM-65428..NETBIO";
#endif

#ifdef VERSION_F2
unsigned char D_00249448[8] = {
    0, 0, 0, 2, 0xFF, 0, 0, 0,
};
#endif

#ifdef VERSION_F2
char gPfsDevice[16] =
    "pfs:\0\0\0\0"
    "cdrom0:";
#endif

s32 gHddStatus = 3;

/* Notes the size of each of the game's files on the disc and, when the HDD partition mounts, on it:
   gHddPartitionState becomes 2 when one differs.
   Both games. */
void check_game_file_sizes(void) {
    char path[256];
    HddFile *f = gHddInstallFiles;
    s32 fd;

    if (mount_hdd_partition_pfs0(1) >= 0) {
        gHddPartitionState = 1;
    }
    for (; f->name != NULL; f++) {
        build_disc_path(path, f->name);
        while ((fd = sceOpen(path, 1, 0)) < 0) {
        }
        f->discSize = sceLseek(fd, 0, 2);
        sceClose(fd);
        if (gHddPartitionState == 1) {
            build_hdd_file_path(path, f->name);
            if ((fd = sceOpen(path, 1, 0)) >= 0) {
                f->hddSize = sceLseek(fd, 0, 2);
                sceClose(fd);
            }
            if (f->hddSize != f->discSize) {
                gHddPartitionState = 2;
            }
        }
    }
    if (gHddPartitionState != 0) {
        unmount_pfs0();
    }
}

void play_bank_sound_default(s32 id, s32 bank);

/* Counts the HDD's partitions by size (from 128 MB up to the largest allowed) and how many more of each
   would fit in the free space.
   Both games. */
s32 count_hdd_partitions_by_size(void) {
#ifdef VERSION_F2_US
    s32 dir;
    s32 total;
    s32 r;
    IoDirent ent;
    u32 limit;
    u32 used;
    u32 *entSize;
    u32 count;
    s32 max;
    HddPartSize *p;
    u32 sectors;
    HddPartSize *q;
    u32 i;
    u32 size;
    u32 k;
    u32 last;
    u32 n;
#else
    IoDirent ent;
    s32 dir;
    s32 total;
    u32 max;
    u32 used;
    u32 *entSize;
    u32 count;
    HddPartSize *p;
    u32 i;
    u32 size;
    u32 last;
    u32 n;
#endif

    gHddSizesCounted = 0;
    memset(gHddPartSizes, 0, sizeof(gHddPartSizes));
    if ((total = sceDevctl(gHddDevice, 0x4802, NULL, 0, NULL, 0)) < 0) {
        return total;
    }
#ifdef VERSION_F2_US
    /* 32 times the largest partition the drive takes: the sizes above it are folded into it below */
    if ((r = sceDevctl(gHddDevice, 0x4801, NULL, 0, NULL, 0)) < 0) {
        return r;
    }
    max = r << 5;
#else
    if ((s32)(max = sceDevctl(gHddDevice, 0x4801, NULL, 0, NULL, 0)) < 0) {
        return max;
    }
#endif
    for (size = HDD_SMALLEST_PARTITION; size <= max; size <<= 1) {
        gHddPartSizes[gHddSizesCounted].sectors = size;
        if (size >= 0x200000) {
            sprintf(gHddPartSizes[gHddSizesCounted].name, gGigabytesFmt, size >> 21);
        } else {
            sprintf(gHddPartSizes[gHddSizesCounted].name, gMegabytesFmt, size >> 11);
        }
        gHddSizesCounted++;
    }
    if ((dir = sceDopen(gHddDevice)) < 0) {
        return dir;
    }
    used = 0;
    /* match: through a pointer, so its address stays in a register across the loop */
    entSize = &ent.size;
    while (sceDread(dir, &ent) > 0) {
        used += *entSize;
        if (ent.mode == 0) {
            count = gHddSizesCounted;
            for (i = 0; i < count; i++) {
                p = &gHddPartSizes[i];
                if (*entSize == p->sectors) {
                    p->have++;
                    p->total++;
                }
            }
        }
    }
    sceDclose(dir);
#ifdef VERSION_F2_US
    count = gHddSizesCounted;
    last = count - 1;
#else
    last = gHddSizesCounted - 1;
#endif
    do {
        for (n = last, size = max; size >= HDD_SMALLEST_PARTITION; n--, size >>= 1) {
            if (used % size == 0 && used + size < total) {
                used += size;
                gHddPartSizes[n].canAdd++;
                gHddPartSizes[n].total++;
                break;
            }
        }
    } while (size >= HDD_SMALLEST_PARTITION);
#ifdef VERSION_F2_US
    last = 0;   /* the largest size within the limit */
    for (k = 0, limit = max / 32; k < count; k++) {
        q = &gHddPartSizes[k];
        sectors = q->sectors;
        if (sectors < limit) {
            last++;
        } else if (sectors > limit) {
            gHddPartSizes[last].total += q->total * sectors / limit;
            q->total = 0;
        }
    }
#endif
    return 0;
}

/* Turns the install check's state into a result code: -2 when the HDD is not formatted, -1 when it is unusable or
   missing, -6 when the game's partition is out of date, -4 when there is no game partition, else 0.
   Both games. */
s32 get_install_check_result(void) {
    switch (gHddStatus) {
    case 1:
        return -2;
    case 2:
    case 3:
        return -1;
    }
    switch (gHddPartitionState) {
    case 2:
        return -6;
    case 0:
        return -4;
    }
    return 0;
}

/* Sets up the HDD install job in job: counts the files and the sectors they need, in whole clusters, plus room
   for four more clusters.
   Both games. */
void init_hdd_install_job(HddJob *job) {
    HddFile *f;

    gHddJob = job;
    memset(job, 0, sizeof(HddJob));
    job->result = 1;
    job->buffer = (u8 *)job + 0x100;
    job->files = gHddInstallFiles;
    job->clusterSize = 131072;
    job->blockSize = 131072;
    for (f = job->files; f->name != NULL; f++) {
        job->count++;
        job->sectors += job->clusterSize / 512;
        job->sectors += (f->discSize + job->clusterSize - 1) / job->clusterSize * job->clusterSize / 512;
    }
    job->sectors += job->clusterSize / 512;
    job->sectors += job->clusterSize / 512;
    job->sectors += job->clusterSize / 512;
    job->sectors += job->clusterSize / 512;
}

#ifdef VERSION_F2
extern u32 **gHddMessagesByLanguage[];      /* per language */

/* Returns the group of install messages with this number, in the game's language.
   File 2 only. */
u32 *get_hdd_install_msg_group(s32 id) {
    return gHddMessagesByLanguage[gOptions.unk3D][id];
}
#else
/* Returns the group of install messages with this number.
   File 1 only. */
u32 *get_hdd_install_msg_group(s32 id) {
    return gHddInstallMessages[id];
}
#endif

#define HDD_SCREEN_NOT_FORMATTED    0x5A    /* the HDD is not formatted: shows install message 7 */
#define HDD_SCREEN_OUT_OF_DATE      0x5B    /* the installed files differ from the disc's: shows message 6 */

/* The boot task's hard disk screen: notes in the options whether the game can run from the HDD, and shows a message
   until a button is pressed when the HDD or the installed files are no good. Returns 1 while it is up, 0 when done.
   Both games. */
s32 run_hdd_check_screen(Task *t) {
    u16 pressed = gCtrl[0];

    set_active_font_draw_order(-2);
    set_font_square_size(20);
    set_active_font_palette_index(0);
    switch (t->count) {
    case 0:
        switch (get_install_check_result()) {
        case 0:
            t->count++;
            t->unkB[0] = 0;
            break;
        case -1:
            gOptions.unk10[1] = 0;
            return 0;
        case -4:
            gOptions.unk10[1] = 1;
            return 0;
        case -2:
            gOptions.unk10[1] = 0;
            t->count = HDD_SCREEN_NOT_FORMATTED;
            t->unkB[0] = 0x20;
            break;
        case -6:
            gOptions.unk10[1] = 1;
            t->count = HDD_SCREEN_OUT_OF_DATE;
            t->unkB[0] = 0x20;
            break;
        }
        break;
    case 1:
        switch_file_source_hdd_or_disc(1);
        gOptions.unk10[1] = 2;
        return 0;
    case HDD_SCREEN_NOT_FORMATTED:
        if (t->unkB[0] != 0) {
            t->unkB[0]--;
        } else {
            if (pressed & 0xFFF0) {
#ifdef VERSION_F1_US
                play_bank_sound_default(0, 0);
#endif
                return 0;
            }
            draw_message_line_list(get_hdd_install_msg_group(2), 0x30, 0x188);
        }
        draw_message_line_list(get_hdd_install_msg_group(7), 0x30, 0x138);
        break;
    case HDD_SCREEN_OUT_OF_DATE:
        if (t->unkB[0] != 0) {
            t->unkB[0]--;
        } else {
            if (pressed & 0xFFF0) {
#ifdef VERSION_F1_US
                play_bank_sound_default(0, 0);
#endif
                return 0;
            }
            draw_message_line_list(get_hdd_install_msg_group(2), 0x30, 0x188);
        }
        draw_message_line_list(get_hdd_install_msg_group(6), 0x30, 0x138);
        break;
    }
    return 1;
}

/* Runs the install job's current step; gives the percentage done in out and returns the job's result (-1: no job).
   Both games. */
s32 run_hdd_install_step(f32 *out) {
    HddJob *job = gHddJob;

    if (job == NULL) {
        return -1;
    }
    gHddInstallSteps[job->step](job);
    *out = job->percent;
    return job->result;
}

/* Records the install error in the job (-5 is kept, any other error becomes -99), then aborts the install.
   Both games. */
void latch_hdd_install_error(HddJob *job, s32 err) {
    if (err == -5) {
        job->result = -5;
    } else {
        job->result = -99;
    }
    abort_hdd_install(job, err);
}

/* Install step: deletes the partition of an earlier install; -2 (there was none) is no error.
   Both games. */
void install_delete_old_partition(HddJob *job) {
    s32 r;

    switch (r = delete_game_partition()) {
    case 0:
    case -2:
        break;
    default:
        latch_hdd_install_error(job, r);
        return;
    }
    job->step++;
}

/* Install step: counts the HDD's partitions, then picks the first layout in gHddLayoutPartitions whose counts of each
   size (-1 ends the list) fit them; -3 when none does.
   Both games. */
void pick_hdd_install_layout(HddJob *job) {
    s32 r;
    s8 **list;
    s8 *p;
    s32 i;
    s32 n;

    if ((r = count_hdd_partitions_by_size()) != 0) {
        latch_hdd_install_error(job, r);
        return;
    }
    gHddLayout = 0;
    for (list = gHddLayoutPartitions;; gHddLayout++) {
        if ((p = *list++) == NULL) {
            job->result = -3;
            return;
        }
        for (i = 0;; i++) {
            if ((n = *p++) < 0) {
                break;
            }
            if (n > gHddPartSizes[i].total) {
                break;
            }
        }
#ifndef VERSION_F2_US
        gHddLargestPartition = i - 1;
#endif
        if (n < 0) {
            break;
        }
    }
    job->step++;
}

/* Install step: loads hddrc.bin and gcres.bin off the disc into the job's buffer, the second on the next 64
   bytes.
   @bug: when hddrc.bin cannot be opened the step neither fails nor moves on (gcres.bin's failure ends the install
   with an error), so the install tries again every frame and its screen waits for ever. A real disc always has the
   file, so players never see it.
   Both games. */
void install_load_two_disc_files(HddJob *job) {
    char path[256];
    s32 fd;
    s32 size;
    s32 size2;
    s32 fd2;
    s32 r;

    build_disc_path(path, gHddrcName);
    if ((fd = sceOpen(path, 1, 0)) >= 0) {
        size = sceLseek(fd, 0, 2);
        sceLseek(fd, 0, 0);
        sceRead(fd, job->buffer, size);
        sceClose(fd);
        job->bytesDone = size;
        job->resData = job->buffer + (size + 0x3F) / 64 * 64;
        build_disc_path(path, gGcresName);
        /* match: the first uses read the call's result, later ones the saved descriptor */
        if ((r = fd2 = sceOpen(path, 1, 0)) < 0) {
            latch_hdd_install_error(job, r);
            return;
        }
        size2 = sceLseek(r, 0, 2);
        sceLseek(fd2, 0, 0);
        sceRead(fd2, job->resData, size2);
        sceClose(fd2);
        job->resSize = size2;
        job->step++;
    }
}

/* Install step: creates the game's partition from the largest size chosen, adds the others as sub-partitions
   and writes hddrc.bin into it.
   Both games. */
void install_create_game_partition(HddJob *job) {
    char arg[128];
    char name[128];
#ifdef VERSION_F1_US
    s8 *counts;
    s32 i;
#elif defined(VERSION_F2_US)
    s8 *counts = gHddLayoutExtents[gHddLayout];
    s32 i = 0;
#else
    s8 *counts = gHddLayoutExtents[gHddLayout];
    s32 i = gHddLargestPartition;
#endif
    s32 fd;
    s32 n;
    char *sub;
    s32 r;

#ifdef VERSION_F2_US
    /* the last partition size the layout lists */
    while (counts[i + 1] >= 0) {
        i++;
    }
#endif
#ifdef VERSION_F1_US
    i = gHddLargestPartition;
    counts = gHddLayoutExtents[gHddLayout];
#endif
    build_partition_name(name, gGamePartitionName, 0x1234);
    sprintf(arg, gPartitionArgsFmt, name, gHddPartSizes[i].name);
    if ((r = sceOpen(arg, 0x203)) < 0) {
    /* match: one copy of the failure, reached by goto as in the original (an early return in each place grows it) */
    fail:
        latch_hdd_install_error(job, r);
        return;
    }
    fd = r;
    while (--i >= 0) {
        n = counts[i];
        sub = gHddPartSizes[i].name;
        for (; n > 0; n--) {
            if ((r = sceIoctl2(fd, 0x6801, sub, strlen(sub) + 1, NULL, 0)) < 0) {
                sceClose(fd);
                goto fail;
            }
        }
    }
    sceWrite(fd, job->buffer, job->bytesDone);
    sceClose(fd);
    job->step++;
}

/* Install step: formats the partition and mounts it, then starts the file copy.
   Both games. */
void format_and_mount_hdd_partition(HddJob *job) {
    char path[256];
    s32 r;

    build_partition_name(path, gGamePartitionName, 0x1234);
    if ((r = sceFormat(gPfsDevice, path, &job->clusterSize, 4)) < 0) {
    /* match: one copy of the failure, reached by goto as in the original (an early return in each place grows it) */
    fail:
        latch_hdd_install_error(job, r);
        return;
    }
    if (mount_hdd_partition_pfs0(0) < 0) {
        goto fail;
    }
    job->step++;
    job->copyStep = 0;
    job->file = 0;
    job->srcFd = 0;
    job->dstFd = 0;
    job->clusterBytes = 0;
    job->percent = 0.0f;
}

/* Install step: makes the directory pfs0:/res and writes into it each file packed in gcres.bin.
   Both games. */
void install_write_resource_files(HddJob *job) {
    char path[128];
    s32 i;
    s32 count;
    s32 offset;
    s32 size;
    s32 *e;
    s32 r;

    strcpy(path, gResFolderPath);
    r = sceMkdir(path, 0x1FF);
    if (r < 0) {
    /* match: one copy of the failure, reached by goto as in the original (an early return in each place grows it) */
    fail:
        latch_hdd_install_error(job, r);
        return;
    }
    e = (s32 *)job->resData;
    i = 0;
    count = e[1];
#ifdef VERSION_F2_US
    for (e += 2; i < count - 1; i++) {
#else
    for (e += 2; i < count; i++) {
#endif
        offset = *e++;
        size = *e++;
        build_hdd_file_path(path, gHddResFileNames[i]);
        if ((r = sceOpen(path, 0x602, 0x1B6)) < 0) {
            goto fail;
        }
        job->dstFd = r;
        sceWrite(job->dstFd, job->resData + offset, size);
        sceClose(job->dstFd);
    }
    job->step++;
}

/* Install step: copies the game's files from the disc, one block a call, keeping the percentage done.
   Both games. */
void copy_disc_files_to_hdd(HddJob *job) {
    char path[256];
    HddFile *f;
    s32 r;
    s32 n;

    /* match: one copy of the failure, reached by goto as in the original
       (an early return in each place grows it) */
    switch (job->copyStep) {
    case 0:
        f = &job->files[job->file];
        build_disc_path(path, f->name);
        if ((r = sceOpen(path, 1, 0)) < 0) {
        fail:
            latch_hdd_install_error(job, r);
            break;
        }
        job->srcFd = r;
        build_hdd_file_path(path, f->name);
        if ((r = sceOpen(path, 0x602, 0x1B6)) < 0) {
            goto fail;
        }
        job->dstFd = r;
        job->copyStep++;
        job->bytesDone = 0;
        break;
    case 1:
        f = &job->files[job->file];
        if ((r = sceRead(job->srcFd, job->buffer, job->blockSize)) < 0) {
            goto fail;
        }
        n = r;
        if ((r = sceWrite(job->dstFd, job->buffer, n)) < 0) {
            goto fail;
        }
        job->bytesDone += n;
        job->clusterBytes += n;
        job->percent = 100.0f * ((f32)job->clusterBytes / (f32)(job->sectors << 9));
        if (job->bytesDone >= f->discSize) {
            f->hddSize = f->discSize;
            job->clusterBytes = (job->clusterBytes + job->clusterSize - 1) / job->clusterSize * job->clusterSize;
            job->copyStep++;
        }
        break;
    case 2:
        sceClose(job->srcFd);
        sceClose(job->dstFd);
        job->srcFd = 0;
        job->dstFd = 0;
        if (++job->file < job->count) {
            job->copyStep = 0;
        } else {
            if ((r = unmount_pfs0()) < 0) {
                goto fail;
            }
            job->step++;
        }
        break;
    }
}

/* Install step: done.
   Both games. */
void complete_hdd_install(HddJob *job) {
    gHddPartitionState = 1;
    job->result = 0;
    job->percent = 100.0f;
}

/* Marks the install as failed, closes the job's two open files, unmounts the partition and deletes it. Both
   arguments are unused: it works on gHddJob.
   Both games. */
void abort_hdd_install(HddJob *arg, s32 err) {
#if defined(VERSION_F1_US) || defined(VERSION_F2_US)
    HddJob *job = gHddJob;

    gHddPartitionState = 2;
#else
    HddJob *job;

    gHddPartitionState = 2;
    job = gHddJob;
#endif
    if (job != NULL) {
        if (job->srcFd != 0) {
            sceClose(job->srcFd);
        }
        if (job->dstFd != 0) {
            sceClose(job->dstFd);
        }
        unmount_pfs0();
        delete_hdd_partition();
    }
}

#ifdef VERSION_F2
extern char D_0023DE90[], D_0023DEA0[];
char *gHddrcName = D_0023DE90;
char *gGcresName = D_0023DEA0;
#else
extern char D_00232090[], D_002320A0[];
char *gHddrcName = D_00232090;
char *gGcresName = D_002320A0;
#endif
