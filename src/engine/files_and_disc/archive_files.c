/* BOTH GAMES | engine > files and disc > archive_files.c */
/* Reading single files out of the AFS archives: a file's number from its name, a whole file or one archive member read
   into a buffer, and the room archive's members. Start with read_partition_file. */
#include "cri.h"
#include "sce.h"
#include "fs.h"
#include "options.h"
#include "object.h"
#include "model.h"


s32 sprintf(char *dst, const char *fmt, ...);
s32 strlen(const char *s);
char *strupr(char *s);
s32 find_archive_name_in_table(char **table, s32 n, const char *name);
s32 find_data_archive_member(const char *path);
void load_room_part_partition(const char *name, RoomPart *part, s32 unused);
s32 get_session_mode_byte(void);
void func_822180(void);     /* NETAQ.BIN: keep the connection going while loading */

#ifdef VERSION_F1_US
void update_loading_screen(void);     /* regional/files_and_disc/online_loading_us.c */
#endif
extern ADXF gReadingFile;     /* file being read */

#ifdef VERSION_F2   /* is_overlay_loaded's number for the online overlay (File 2 numbers them differently) */
#define ONLINE_CHECK 9
#elif defined(VERSION_F1_US)
#define ONLINE_CHECK 8
#else
#define ONLINE_CHECK 7
#endif

char gRfffAfsPath[] = "rfff/rfff.afs";   /* "rfff/rfff.afs" */
char gRoomAfsPathFmt[] = "%sr%03d/r%03d.afs";   /* "%sr%03d/r%03d.afs" */
char gScenarioFolder[] = "scenario/";   /* "scenario/" */
char gRfffHeaderName[] = "RFFF_H.BIN";   /* "RFFF_H.BIN" */
char gRoomHeaderNameFmt[] = "R%03d_H.BIN";   /* "R%03d_H.BIN" */


/* A file's number in a partition, or -1.
   Both games. */
s32 find_archive_member_index_by_name(RoomPart *pt, const char *name) {
    char up[256];
    s32 i;
    char *names;
    char base[256];
    char *p;
    char tmp[17];
#ifndef VERSION_F2_PAL
    char *e;
#endif

    strcpy(up, name);
    if (pt->kind == 0) {
        return find_archive_name_in_table(pt->names, pt->count, up);
    }
    strupr(up);
    p = strrchr(up, '/');
    if (p != NULL) {
        strcpy(base, p + 1);
    } else {
        p = strrchr(up, '\\');
        if (p == NULL) {
            strcpy(base, up);
        } else {
            strcpy(base, p + 1);
        }
    }
    if (strlen(base) == 0) {
        return -1;
    }
    for (p = base; *p != 0; p++) {
        /* match: plain *p == '\\' leaves out a sign extension the original has (tried) */
        if ((s8)(s32)*p == '\\') {
            *p = '_';
        }
        if (*p == '/') {
            *p = '_';
        }
        if (*p == '.') {
            *p = '_';
        }
        if (*p == '-') {
            *p = '_';
        }
    }
    names = pt->names;
    i = 0;
#ifndef VERSION_F2_PAL
    e = &tmp[0x10];
#endif
    for (; i < pt->count; names += 0x10, i++) {
        memcpy(tmp, names, 0x10);
#ifdef VERSION_F2_PAL
        tmp[0x10] = 0;
#else
        *e = 0;
#endif
        if (strcmp(base, tmp) == 0) {
            return i + pt->base;
        }
    }
    return -1;
}

/* While a file loads online, keep the connection serviced
   Both games. */
void service_online_file_load(void) {
    s32 m;

#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    update_loading_screen();
#endif
    if (gOptions.sessionReady == 0) {
        return;
    }
    m = get_session_mode_byte();
    switch (m) {
    case 1:
#ifndef VERSION_F1_PAL
        func_822180();
#endif
        break;
    case 0:
    case 2:
    case 3:
        break;
    }
}

/* Read a whole file into buf; returns its size (sectors * 2048), 0 if it isn't there.
   Both games. */
s32 read_whole_file(RoomPart *pt, const char *name, void *buf, s32 byNumber) {
    s32 fid;
    s32 n;
    s32 online = is_overlay_loaded(ONLINE_CHECK, 1);

    if (byNumber == 0) {
        fid = find_archive_member_index_by_name(pt, name);
    } else {
        fid = (s32)name;
    }
    if (fid == -1) {
        return 0;
    }
    while ((gReadingFile = ADXF_OpenAfs(pt->ptid, fid)) == NULL) {
    }
    n = ADXF_GetFsizeSct(gReadingFile);
    ADXF_ReadNw(gReadingFile, n, buf);
    while (ADXF_GetStat(gReadingFile) != 3) {
        if (online == 1) {
            service_online_file_load();
        }
    }
    ADXF_Close(gReadingFile);
    gReadingFile = NULL;
    return n << 11;
}

/* Reads file fid of the partition into buf.
   Both games. */
void read_partition_file(RoomPart *pt, s32 fid, void *buf) {
    s32 online = is_overlay_loaded(ONLINE_CHECK, 1);

    while ((gReadingFile = ADXF_OpenAfs(pt->ptid, fid)) == NULL) {
    }
    ADXF_ReadNw(gReadingFile, ADXF_GetFsizeSct(gReadingFile), buf);
    while (ADXF_GetStat(gReadingFile) != 3) {
        if (online == 1) {
            service_online_file_load();
        }
    }
    ADXF_Close(gReadingFile);
    gReadingFile = NULL;
}

#pragma push
#pragma optimization_level 4 /* match: only level 4 gives this function's code */
/* Make `room`'s archive the room partition (0xFFFF: the common room).
   Both games. */
void select_room_archive(u32 room) {
    char path[256];
    s32 fid;
    s32 *h;

    if (gRoomArchive != NULL && (gRoomArchive->ptinfo == NULL || gRoomArchive->room != room)) {
        if (gOptions.roomBuf == NULL) {
            while (1) {
            }
        }
        gRoomArchive->ptinfo = gOptions.roomBuf;
        gRoomArchive->names = gOptions.roomBuf + 0x6000;
        if (room == 0xFFFF) {
            strcpy(path, gRfffAfsPath);
        } else {
            sprintf(path, gRoomAfsPathFmt, gScenarioFolder, room, room);
        }
        load_room_part_partition(path, gRoomArchive, 0x6000);
        gRoomArchive->room = room;
        if (room == 0xFFFF) {
            sprintf(path, gRfffHeaderName, room);
        } else {
            sprintf(path, gRoomHeaderNameFmt, room);
        }
        fid = find_data_archive_member(path);
        if (fid >= 0) {
            while ((gReadingFile = ADXF_OpenAfs(10, fid)) == NULL) {
            }
            ADXF_ReadNw(gReadingFile, ADXF_GetFsizeSct(gReadingFile), gRoomArchive->names);
            while (ADXF_GetStat(gReadingFile) != 3) {
            }
            ADXF_Close(gReadingFile);
            gReadingFile = NULL;
            h = gRoomArchive->names;
            gRoomArchive->base = h[0];
            gRoomArchive->count = h[1];
            gRoomArchive->names = (u8 *)gRoomArchive->names + 8;
        }
    }
}

/* Does nothing in the release; return_to_front_end calls it.
   Both games. */
void empty_room_archive_hook(void) {
}

/* Reads file number n of the current room's archive into buf and returns its length.
   Both games. */
s32 read_room_file_by_number(s32 n, void *buf) {
    select_room_archive(gOptions.scenario);
    return read_whole_file(gRoomArchive, (const char *)n, buf, 1);   /* with flag 1 the "name" is the number */
}
#pragma pop

/* Reads the named file of the room's archive into buf and returns its length.
   Both games. */
s32 read_room_file(const char *name, void *buf) {
    select_room_archive(gOptions.scenario);
    return read_whole_file(gRoomArchive, name, buf, 0);
}

/* Reads the named file of ROMDATA.AFS (the default archive) into buf and returns its length.
   Both games. */
s32 read_default_archive_member(const char *name, void *buf) {
    return read_whole_file(gRoomPartition, name, buf, 0);
}

/* Reads a file into buf: with flag 0x10000 from the room archive, else from ROMDATA.AFS (0 if the low flags are 0).
   Both games. */
// src: PAL-SERVER 0x001CB360 GUESS (confidence: medium)
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber) {
    if (flags & 0x10000) {
        return read_room_file(name, buf);
    }
    if ((flags & 0xFFFF) == 0) {
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
        return read_default_archive_member_by_number(name, buf);
#else
        return 0;
#endif
    }
    return read_default_archive_member(name, buf);
}
