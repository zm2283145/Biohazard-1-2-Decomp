/* BOTH GAMES | engine > files and disc > hdd_source.c */
/* Disc and hard disk files: building their paths, mounting and deleting the game's partition, and switching the
   files' source between the two. Start with switch_file_source_hdd_or_disc. */
#include "common.h"
#include "sce.h"
#include "options.h"

#ifdef VERSION_F2   /* File 2's names for these */
#endif

/* The switch of the files' source between the disc and the HDD (gFileSourceSwitch). */
typedef struct {
    u8 state;           /* 0x0: 0 idle, 2 stop the sound, 3 wait then switch, 4 done, 0x63 failed */
    u8 unk1[3];
    s32 wait;           /* 0x4: frames left */
} FileSourceSwitch;

extern char gGamePartitionName[];   /* "PP.SLPM-65428..NETBIO" (the HDD partition) */
extern char gHostPrefix2[];   /* "HST:" */
extern char gBackslashText[];   /* a backslash */
extern char gHostPfsPrefix[];   /* "HST:pfs0:" */
extern char gPfsMountPoint[];   /* "pfs0:" */
extern char gDiscPathFmt[];   /* "cdrom0:\\%s;1" */
extern char gPfsPathFmt[];   /* "pfs0:%s" */
extern char gHddPathFmt[];   /* "hdd0:%s," */
extern s32 gHddStatus;      /* the HDD's status: 0 ready, 1 not formatted, 2 unusable, 3 none */
extern s32 gHddPartitionState;      /* the game's partition: 0 none, 1 ready, 2 out of date (a file differs) */
extern s32 gFilesFromHdd;      /* files come from the HDD */
extern u8 gFilesFromHddOption[];     /* (gOptions + 0xB7, past the struct as the header has it) */
/* match: the original reaches the switch's first four bytes through four symbols of their own and the rest through
   a pointer; declared as one FileSourceSwitch the two functions come out shorter (tried) */
extern u8 gFileSourceSwitch[], D_00306671[], D_00306672[], D_00306673[];
extern s32 gFileSourceWanted[];    /* the source asked for (0 disc, 1 HDD) */

s32 sceUmount(const char *name);
s32 sceMount(const char *dev, const char *blockdev, s32 flag, void *arg, s32 len);
s32 sceRemove(const char *path);
void stop_three_stream_channels(void);
void Movie_Destroy(void);
void reset_host_file_system(const char *host, const char *prefix);
void load_netbio_partitions(void);
void switch_file_source_hdd_or_disc(s32 hdd);
s32 delete_game_partition(void);
s32 mount_hdd_partition_pfs0(s32 mode);
s32 unmount_pfs0(void);
void build_partition_name(char *dst, const char *name, s32 key);

char gDiscPathFmt[16] = "\143\144\162\157\155\060\072\134\045\163\073\061";

char gPfsPathFmt[32] = "pfs0:%s\0"
                       "hdd0:%s,";

/* Deletes the game's HDD partition and forgets it: 0 done, -4 for sceRemove's -2, -1 for -0x13, else -0x63.
   Both games. */
s32 delete_hdd_partition(void) {
    gHddPartitionState = 0;
    switch (delete_game_partition()) {
    case 0:
        break;
    case -2:
        return -4;
    case -0x13:
        return -1;
    default:
        return -0x63;
    }
    return 0;
}

/* Switches the files' source to the HDD (hdd 1) or back to the disc (0), when an HDD with the game's partition is
   there: mounts or unmounts it and sets the file system up again. It notes where the files come from in the options
   (0 no HDD, 1 no game partition, 2 the HDD, 3 the disc).
   Both games. */
void switch_file_source_hdd_or_disc(s32 hdd) {
    if (gHddStatus == 0) {
        if (gHddPartitionState == 1) {
            if (gFilesFromHdd != hdd) {
                if (hdd == 0) {
                    if (unmount_pfs0() < 0) {
                        return;
                    }
                    reset_host_file_system(NULL, gHostPrefix2);
                } else {
                    if (mount_hdd_partition_pfs0(1) < 0) {
                        return;
                    }
                    reset_host_file_system(gBackslashText, gHostPfsPrefix);
                }
                load_netbio_partitions();
                gFilesFromHdd = hdd;
                gFilesFromHddOption[0] = hdd;
                if (hdd == 0) {
                    gOptions.unk10[1] = 3;
                } else {
                    gOptions.unk10[1] = 2;
                }
                return;
            }
        } else {
            gOptions.unk10[1] = 1;
            gFilesFromHddOption[0] = 0;
        }
    } else {
        gOptions.unk10[1] = 0;
        gFilesFromHddOption[0] = 0;
    }
}

/* Deletes the game's HDD partition.
   Both games. */
s32 delete_game_partition(void) {
    char path[256];

    build_partition_name(path, gGamePartitionName, 0x1234);
    return sceRemove(path);
}

/* Mounts the game's HDD partition as pfs0: (flag 4 added to mode).
   Both games. */
s32 mount_hdd_partition_pfs0(s32 mode) {
    char path[256];

    build_partition_name(path, gGamePartitionName, 0x1234);
    return sceMount(gPfsMountPoint, path, mode | 4, NULL, 0);
}

/* Unmounts the pfs0 file system.
   Both games. */
s32 unmount_pfs0(void) {
    return sceUmount(gPfsMountPoint);
}

/* "cdrom0:\NAME;1", with NAME upper-cased.
   Both games. */
void build_disc_path(char *dst, const char *name) {
    sprintf(dst, gDiscPathFmt, name);
    strupr(dst + 8);
}

/* "pfs0:NAME" (HDD install).
   Both games. */
void build_hdd_file_path(char *dst, const char *name) {
    sprintf(dst, gPfsPathFmt, name);
}

/* "hdd0:<name>," and an 8-character password made from key (digits and letters).
   Both games. */
void build_partition_name(char *dst, const char *name, s32 key) {
    s32 n;
    char *p;
    u16 k;
    u16 c;

    sprintf(dst, gHddPathFmt, name);
    p = dst + strlen(dst);
    k = key;
    for (n = 0; n < 8;) {
        if (k == 0) {
            k = 1;
        }
        k = k * 0xB0 % 0xFF53;
        c = k & 0x7F;
        if ((c >= 0x30 && c <= 0x39) || (c >= 0x41 && c <= 0x5A) || (c >= 0x61 && c <= 0x7A)) {
            *p++ = c;
            n++;
        }
    }
    *p = 0;
}

/* Asks for the files' source to change (hdd 0 disc, 1 HDD); service_resource_root_switch does it.
   Both games. */
void begin_resource_root_switch(s32 hdd) {
    gFileSourceWanted[0] = hdd;
    gFileSourceSwitch[0] = 0;
    D_00306671[0] = 0;
    D_00306672[0] = 0;
    D_00306673[0] = 0;
}

/* Switches the files' source to the one asked for: 0 when there's nothing to switch or it's done, 1 while switching,
   -1 when it failed.
   Both games. */
s32 service_resource_root_switch(void) {
    FileSourceSwitch *s = (FileSourceSwitch *)gFileSourceSwitch;

    switch (gFileSourceSwitch[0]) {
    case 0:
        if (gFileSourceWanted[0] == 1 && gOptions.unk10[1] == 2) {
            return 0;
        }
        if (gFileSourceWanted[0] == 0 && gOptions.unk10[1] == 3) {
            return 0;
        }
        s->state = 2;
        break;
    case 1:
        break;
    case 2:
        stop_three_stream_channels();
        Movie_Destroy();
        s->wait = 20;
        s->state++;
        break;
    case 3:
        if (--s->wait == 0) {
            switch_file_source_hdd_or_disc(gFileSourceWanted[0]);
            if (gFilesFromHdd != gFileSourceWanted[0]) {
                s->state = 0x63;
            } else {
                s->wait = 20;
                s->state++;
            }
        }
        break;
    case 4:
        return 0;
    case 0x63:
        return -1;
    }
    return 1;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char gHostPrefix2[8] = "HST:";

char gBackslashText[32] = "\\\0\0\0\0\0\0\0"
                          "HST:pfs0:\0\0\0\0\0\0\0"
                          "pfs0:";
