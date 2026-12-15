/* BOTH GAMES | engine > files and disc > archives.c */
/* Opening the AFS archives the game reads from: ROMDATA.AFS, the room archive, the sound archives (BGM, voices, ADXSND)
   and the movie archive, and the NETBIO archives that hold them in the online release. Start with
   load_netbio_partitions, which set_up_files_and_sound calls at boot. */
#include "cri.h"
#include "sce.h"
#include "fs.h"
#include "options.h"
#include "object.h"
#include "model.h"

extern char gSoundPrefix[0x10];    /* device prefix for the sound/movie archives */
extern char gRoomPrefix[0x10];    /* device prefix for the room archive */
#ifdef VERSION_F2   /* File 2's names for the loader's strings and buffers */
#define ADXF_LoadPartitionNw func_001283D0
#endif

extern char gNetbio00PathFmt[];   /* "%snetbio00.dat" */
extern char gNetbio01PathFmt[];   /* "%snetbio01.dat" */
extern char gNetbio02PathFmt[];   /* "%snetbio02.dat" */

extern u8 gNetbio00Partition[];          /* partition 10: NETBIO00.DAT */
extern u8 gNetbio01Partition[];          /* partition 13: NETBIO01.DAT */
extern u8 gNetbio02Partition[];          /* partition 14: NETBIO02.DAT */
extern RoomPart gRoomParts[2];
void start_default_room_archive(void);
extern const char *gNetbio00Names[];  /* NETBIO00.DAT: ROMDATA_AFS, R001_AFS, R001_H_BIN, ... */
extern const char *gNetbio01Names[];  /* NETBIO01.DAT: ADXSND_AFS, BGM_AFS, ... */
extern const char *gNetbio02Names[];  /* NETBIO02.DAT: MOVIE001_AFS, ... */
extern void *D_00306618[];       /* ROMDATA.AFS partition info buffer */
extern const char *gRoomPartNames[];
extern char gRomdataAfsName[];        /* "romdata.afs" */
void init_bgm_and_voice_archives(void);
void initialize_adxsnd_archive_descriptor(void);
extern const char *gSoundArchiveNames[2]; /* "bgm.afs", "pl00_vo.afs" */
extern s32 gSoundArchiveCounts[2];        /* number of files in each */
extern u8 gSoundPartitions[];          /* their partition info */
extern char gAdxsndAfsName[];   /* "adxsnd.afs" */
extern u8 gAdxsndPartition[];

s32 sprintf(char *dst, const char *fmt, ...);
s32 strlen(const char *s);
char *strupr(char *s);
s32 find_data_archive_member(const char *path);
void load_room_part_partition(const char *name, RoomPart *part, s32 unused);



char *strcpy(char *dst, const char *src);
char *strrchr(const char *s, s32 c);

/* Loads the file partitions 10, 13 and 14 (File 2: 10 and 13) through the audio library, waiting for each, then
   sets up the two partition records (ids 11 and 12). */
void load_netbio_partitions(void) {
    char path[256];

    sprintf(path, gNetbio00PathFmt, gRoomPrefix);
    ADXF_LoadPartitionNw(10, path, NULL, gNetbio00Partition);
    do {
    } while (ADXF_GetPtStat(10) != 3);
    sprintf(path, gNetbio01PathFmt, gSoundPrefix);
    ADXF_LoadPartitionNw(13, path, NULL, gNetbio01Partition);
    do {
    } while (ADXF_GetPtStat(13) != 3);
#ifndef VERSION_F2
    sprintf(path, gNetbio02PathFmt, gSoundPrefix);
    ADXF_LoadPartitionNw(14, path, NULL, gNetbio02Partition);
    do {
    } while (ADXF_GetPtStat(14) != 3);
#endif
    memset(gRoomParts, 0, sizeof(gRoomParts));
    gRoomPartition = &gRoomParts[0];
    gRoomArchive = &gRoomParts[1];
    gRoomPartition->kind = 0;
    gRoomPartition->ptid = 11;
    gRoomArchive->kind = 1;
    gRoomArchive->ptid = 12;
    start_default_room_archive();
}

/* Index of an archive in one of the name tables ("R001.AFS" -> "R001_AFS"), -1 if not there. */
s32 find_data_archive_member(const char *path) {
    char name[32];
    char *p;
    s32 i;

    p = strrchr(path, '/');
    if (p == NULL) {
        p = strrchr(path, '\\');
    }
    if (p != NULL) {
        p++;
    } else {
        p = (char *)path;
    }
    strcpy(name, p);
    if (strlen(name) == 0) {
        return -1;
    }
    strupr(name);
    p = strrchr(name, '.');
    if (p != NULL) {
        *p = '_';
    }
    for (i = 0; gNetbio00Names[i] != NULL; i++) {
        if (strcmp(name, gNetbio00Names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

/* Make partition `ptid` out of the archive `name` inside NETBIO0x.DAT (`afs` 0, 1 or 2) and wait
   for it. */
void load_nested_archive_partition(const char *name, void *ptinfo, s32 ptid, s32 afs) {
    s32 fid;

    switch (afs) {
    case 0:
        fid = find_data_archive_member(name);
        if (fid < 0) {
            return;
        }
        ADXF_LoadPtFromAfsNw(ptid, 10, fid, ptinfo);
        break;
    case 1:
        fid = find_audio_archive_member(name);
        if (fid < 0) {
            return;
        }
        ADXF_LoadPtFromAfsNw(ptid, 13, fid, ptinfo);
        break;
    case 2:
        fid = find_movie_archive_member(name);
        if (fid < 0) {
            return;
        }
        ADXF_LoadPtFromAfsNw(ptid, 14, fid, ptinfo);
        break;
    }
    do {
    } while (ADXF_GetPtStat(ptid) != 3);
}

/* Returns the index of the audio archive member that a path names (its file name in upper case, the dot turned
   into an underscore); -1 when it is not in the table. */
s32 find_audio_archive_member(const char *path) {
    char name[32];
    char *p;
    s32 i;

    p = strrchr(path, '/');
    if (p == NULL) {
        p = strrchr(path, '\\');
    }
    if (p != NULL) {
        p++;
    } else {
        p = (char *)path;
    }
    strcpy(name, p);
    if (strlen(name) == 0) {
        return -1;
    }
    strupr(name);
    p = strrchr(name, '.');
    if (p != NULL) {
        *p = '_';
    }
    for (i = 0; gNetbio01Names[i] != NULL; i++) {
        if (strcmp(name, gNetbio01Names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

#ifdef VERSION_F2
/* File 2 has no movie archive: always -1. */
s32 find_movie_archive_member(const char *path) {
    return -1;
}
#else
/* As find_audio_archive_member, for the movie archive. */
s32 find_movie_archive_member(const char *path) {
    char name[32];
    char *p;
    s32 i;

    p = strrchr(path, '/');
    if (p == NULL) {
        p = strrchr(path, '\\');
    }
    if (p != NULL) {
        p++;
    } else {
        p = (char *)path;
    }
    strcpy(name, p);
    if (strlen(name) == 0) {
        return -1;
    }
    strupr(name);
    p = strrchr(name, '.');
    if (p != NULL) {
        *p = '_';
    }
    for (i = 0; gNetbio02Names[i] != NULL; i++) {
        if (strcmp(name, gNetbio02Names[i]) == 0) {
            return i;
        }
    }
    return -1;
}
#endif

/* Loads the nested archive partition that holds a room part's data. */
void load_room_part_partition(const char *name, RoomPart *part, s32 unused) {
    load_nested_archive_partition(name, part->ptinfo, part->ptid, 0);
}

/* Starts the default room's archive (its partition info, room 0 and its file count; hangs when the tables are
   missing), then loads the sound archives. */
void start_default_room_archive(void) {
    if (gRoomPartition == NULL) {
        while (1) {
        }
    }
    if (D_00306618[0] == NULL) {
        while (1) {
        }
    }
    gRoomPartition->ptinfo = D_00306618[0];
    gRoomPartition->room = 0;
    gRoomPartition->names = gRoomPartNames;
    gRoomPartition->base = 0;
#ifdef VERSION_F2
    gRoomPartition->count = 1397;
#else
    gRoomPartition->count = 1344;
#endif
    load_room_part_partition(gRomdataAfsName, gRoomPartition, 0x6000);
#ifdef VERSION_F2 /* File 2 loads the sound effects first */
    initialize_adxsnd_archive_descriptor();
    init_bgm_and_voice_archives();
#else
    init_bgm_and_voice_archives();
    initialize_adxsnd_archive_descriptor();
#endif
}

/* Loads the sound effect archive, ADXSND.AFS, as partition 3. */
void initialize_adxsnd_archive_descriptor(void) {
    load_nested_archive_partition(gAdxsndAfsName, gAdxsndPartition, 3, 1);
}

/* Loads the background music and voice archives, BGM.AFS and PL00_VO.AFS, as partitions 0 and 1. */
void init_bgm_and_voice_archives(void) {
    s32 i;
    u8 *ptinfo = gSoundPartitions;

    for (i = 0; i < 2; i++) {
        load_nested_archive_partition(gSoundArchiveNames[i], ptinfo, i, 1);
        ptinfo += ((gSoundArchiveCounts[i] + 1) * 4 + 0x11C) & ~3;
    }
}

/* Does nothing in the release. Boot calls it after the partitions are set up; the network settings and the online
   game call it too. */
void empty_adjacent_archive_startup_hook(void) {
}

