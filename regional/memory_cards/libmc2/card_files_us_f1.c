// cc: ee-gcc2.96 -O2 -G0 -fno-optimize-sibling-calls
/* REGIONAL ONLY | US File 1 v2.00 */
/* Memory card library (libmc2), the newer version of US File 1 v2.00: the card's file system.
   Written from Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission) and changed to
   the newer library, whose functions check the card and the path themselves. */
#define CARD_ERROR 0x8101006F
#define NO_CARD 0x81010013
#define BAD_PATH 0x81010016
#define CARD_FULL 0x8101001C
#define NAME_TOO_LONG 0x8101005B
#define FOUND 0x81010011
#define NOT_A_DIRECTORY 0x81010014
#define CLUSTER_ERROR 0x81019002
#define END_OF_CHAIN 0x81010059
#define NOT_FOUND 0x81010002
#define NO_SUCH_PATH 0x81019FFF
#define NOT_PERMITTED 0x8101000D
#define NOT_FORMATTED 0x8101002F
#define OLD_FORMAT 0x81010086
#define NOT_EMPTY 0x8101005A
#define NEW_CARD 0x81019003
#define READABLE 1
#define WRITABLE 2
#define DIRECTORY 0x20
#define HIDDEN 0x2000
#define CHANGED 0x80
#define EXISTS 0x8000

typedef struct {
    unsigned char zero, second, minute, hour, day, month;
    unsigned short year;
} Date;

typedef struct {
    unsigned short mode;
    unsigned short unk2;
    int length;
    Date created;
    int cluster;
    int entry;
    Date modified;
    int unk20[8];
    char name[0x20];            /* 0x40 */
    unsigned char unk60;
    char unk61[0x19F];
} Entry;

/* What a directory listing says of an entry. */
typedef struct {
    Date created;
    Date modified;
    int length;
    unsigned short mode;
    short unk16;
    char name[0x20];
} ListedEntry;

typedef struct {
    int first, second;
} Pair;

/* match: the pairs are the same words again; only this form gives the addresses of reset_port. */
typedef union {
    struct {
        int cache[0x100];
        int fat[0x100];
        int cachedCluster[2];       /* 0x800 */
        char directory[0x80];
        int isNew;                  /* 0x888 */
        int isFormatted;
        int nextFree;               /* where the search for a free cluster starts */
        int unk894;
    };
    Pair pairs[0x113];
} Port;
#define CACHED_PAIR 0x100
#define DIRTY_PAIR 0x112

typedef struct {
    int pageSize;
    int pagesPerBlock;
    int pageCount;
} Spec;

typedef struct {
    char magic[0x1C];
    char version[0xC];
    unsigned short pageSize;
    unsigned short pagesPerCluster;
    unsigned short pagesPerBlock;
    unsigned short unk2E;
    int clusterCount;           /* 0x30 */
    int firstCluster;
    int usableClusters;
    int rootCluster;
    int backupBlocks[2];        /* 0x40 */
    int unk48;
    int unk4C;
    int indirectClusters[32];   /* 0x50 */
    int badBlocks[32];          /* 0xD0 */
    unsigned char type;         /* 0x150 */
    unsigned char flags;
    unsigned short unk152;
    int clusterSize;
    int fatEntriesPerCluster;
    int clustersPerBlock;
    int unk160;
    int unk164;
    int unk168;
    int unk16C;
    int lastCluster;            /* 0x170 */
    int unk174;
    int unk178;
    int unk17C;
    int unk180;
} SystemInfo;

extern Port gMc2Ports[];

/* The library's strings. match: constant and 8-byte aligned, as the literals they were, which gcc's copies depend on. */
#define STRING_ALIGN __attribute__((aligned(8)))
extern const char gMc2Dot[2] STRING_ALIGN;              /* "." */
extern const char gMc2DotDot[3] STRING_ALIGN;           /* ".." */
extern const char gMc2Slash[2];                         /* "/"; this one is copied byte by byte */
extern const char gMc2FormatName[] STRING_ALIGN;        /* "Sony PS2 Memory Card Format" */
extern const char gMc2FormatVersion[9] STRING_ALIGN;    /* " 1.2.0.0" */
extern const char gMc2FatalMessage[28] STRING_ALIGN;    /* "libmc2: Fatal Error [%08x]\n" */
extern const char gMc2AnyName[3] STRING_ALIGN;          /* "/" and "*" */

extern SystemInfo gMc2SystemInfo[];
extern int gMc2BlockBuffer[];
extern char gMc2Cluster[];

/* An entry again, with the name as halfwords, which format's copies of the short names depend on. */
typedef struct {
    unsigned short mode;
    unsigned short unk2;
    int length;
    Date created;
    int cluster;
    int entry;
    Date modified;
    int unk20[8];
    short name[0x10];
    char unk60[0x1A0];
} RootEntry;

typedef struct {
    int type;
    int formatted;
    int freeClusters;
} CardInfo;

int test_libmc2_handle_dbc_dma_socket_ready_class(int port);
int flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(int port);
int _make_path(int port, const char *path, char *out);
int isCorrFname(const char *path);
int isCorrNameSize(const char *path);
int _sceMcFatGetNextClust(int port, int cluster, int *error);
int _sceMcFatSearchFile(int port, const char *path, Entry *entry, int *cluster, int *index);
int _SetEntryByPos(int port, Entry *entry, int cluster, int index);
int _GetFreeEntrySize(int port, unsigned int cluster, int count, int *error);
int _GetEntryByPos(int port, Entry *entry, int cluster, int index);
int _SearchEntry(int port, Entry *entry, int *index, const char *name, int cluster, int count);
int _sceMcFatWriteFatData(int port, int cluster, int value, int *error);
int _sceMcFatFlushFatCache(int port);
int _sceMcFatGetFreeClustSize(int port, int *error);
int _sceMcFatGetDir(int port, const char *path, int first, int max, ListedEntry *out, int *count);
int delegate_libmc2_single_cluster_read_through_bulk_cache(int port, void *buf, int cluster, int count);
int func_001865E0(int port, void *spec);
int delegate_libmc2_card_geometry_probe(int port);
int func_00187770(int port);
int _sceMcCoreWriteBack(int port);
int _sceMcpReadSysInfo(int port);
void _reset_problem_patch(int port, SystemInfo *info);
int is_bad_cluster(int port, int cluster);
int _sceMcCoreReadPage2(int i, void *buf, int page, int n, int flags);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
int strcmp(const char *, const char *);
unsigned int strlen(const char *);
int strncmp(const char *, const char *, int);
int _get_dir_nest(const char *path);
int _CreateEntry(int port, Entry *entry, int cluster, int length, int *error);
void *memset(void *, int, unsigned int);
char *strrchr(const char *, int);
int isWildFit(const char *name, const char *pattern);
int _sceMcFatGetFreeClust(int port, int *error);
int delegate_libmc2_buffered_single_cluster_write(int port, void *buf, int cluster, int count);
int _sceMcCoreReadClock(int port, void *out);
int find_first_signed_byte_in_string_as_offset_or_minus_one(const char *, char);
int _sceMcFatReadFatData(int port, int cluster, int *error);
int list_bad_blocks(int port, Spec *spec, int *out);
int _sceMcpIsSpeckOutBlock(int port, int block);
int _sceMcpWriteClust(int port, void *buf, int cluster, int count);
int _sceMcpWriteSysInfo(int port);
void scePrintf(const char *, ...);
char *_strtok(char *, const char *);
void *memcpy(void *, const void *, unsigned int);

/* Forgets what is cached of a card and goes back to its root directory. */
__inline__ int reset_port(int port) {
    gMc2Ports[port].pairs[DIRTY_PAIR].second = 0;
    gMc2Ports[port].pairs[CACHED_PAIR].first = -1;
    gMc2Ports[port].pairs[CACHED_PAIR].second = -1;
    gMc2Ports[port].pairs[DIRTY_PAIR].first = 0;
    memcpy(&gMc2Ports[port].pairs[CACHED_PAIR + 1], gMc2Slash, 2);
    return 1;
}

/* Returns the cluster after this one, without its "in use" bit; the end of the chain is an error here. */
int get_following_cluster(int port, int cluster, int *error) {
    int next = _sceMcFatGetNextClust(port, cluster, error);

    if (*error) return 0;
    if (next == -1) {
        *error = END_OF_CHAIN;
        return 0;
    }
    return next & 0x7FFFFFFF;
}

/* Returns how many clusters a chain has; a link without its "in use" bit is an error. */
int _fat_chain_trace(int port, int cluster) {
    int error;
    int depth = 1;

    for (;;) {
        cluster = _sceMcFatGetNextClust(port, cluster, &error);
        if (error) return error;
        if (cluster == -1) return depth;
        if (!(cluster & 0x80000000)) break;
        cluster &= 0x7FFFFFFF;
        depth++;
    }
    return CLUSTER_ERROR;
}

/* Changes the card's current directory; out, if given, gets the full path. */
int _sceMcFatChDir(int port, const char *path, char *out) {
    Entry entry;
    char name[0x80];
    int result;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(port)) return NO_CARD;
    if (gMc2Ports[port].isFormatted == 0) return CARD_ERROR;
    if (!_make_path(port, path, name) || !isCorrFname(name)) return BAD_PATH;
    if (!isCorrNameSize(name)) return NAME_TOO_LONG;
    if (strcmp(name, gMc2Slash) == 0) {
        strcpy(gMc2Ports[port].directory, name);
        if (out) strcpy(out, name);
        return 0;
    }
    result = _sceMcFatSearchFile(port, name, &entry, 0, 0);
    if (result != FOUND) return result;
    if (!(entry.mode & DIRECTORY)) return NOT_A_DIRECTORY;
    strcpy(gMc2Ports[port].directory, name);
    strcat(gMc2Ports[port].directory, gMc2Slash);
    if (out) strcpy(out, name);
    return 0;
}

/* Changes the mode bits of a file or directory, keeping those the library owns. */
int _sceMcFatChmod(int port, const char *path, unsigned short mode) {
    char name[0x80];
    Entry entry;
    int cluster, index;
    int result;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(port)) return NO_CARD;
    if (gMc2Ports[port].isFormatted == 0) return CARD_ERROR;
    if (!_make_path(port, path, name) || !isCorrFname(name)) return BAD_PATH;
    if (!isCorrNameSize(name)) return NAME_TOO_LONG;
    result = _sceMcFatSearchFile(port, name, &entry, &cluster, &index);
    if (result != FOUND) return result;
    entry.mode = (entry.mode & 0xE7F0) | (mode & 0x180F);
    result = _SetEntryByPos(port, &entry, cluster, index);
    if (result) return result;
    return flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(port) ? 0 : CARD_ERROR;
}

/* Returns how many unused entries a directory has. */
int _sceMcFatGetEntSpace(int port, const char *path) {
    Entry entry;
    char name[0x80];
    int error;
    int count;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(port)) return NO_CARD;
    if (gMc2Ports[port].isFormatted == 0) return CARD_ERROR;
    if (!_make_path(port, path, name) || !isCorrFname(path)) return BAD_PATH;
    if (!isCorrNameSize(name)) return NAME_TOO_LONG;
    error = _sceMcFatSearchFile(port, name, &entry, 0, 0);
    if (error != FOUND) return error;
    if (!(entry.mode & DIRECTORY)) return NOT_A_DIRECTORY;
    count = _GetFreeEntrySize(port, entry.cluster, entry.length, &error);
    return error ? error : count;
}

/* Checks a card and reads its system information when it is new: *out gets its type, whether it is formatted and its
   free size. */
int _sceMcFatGetInfo(int port, CardInfo *out) {
    int spec[4];
    Entry entry;
    int error;
    SystemInfo *info = &gMc2SystemInfo[port];
    int cluster, good, i, end, n;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(port)) return NO_CARD;
    if (out) {
        out->formatted = 0;
        out->type = 0;
        out->freeClusters = 0;
    }
    error = func_00187770(port);
    if (error == 0) return CARD_ERROR;
    if (error == 2) gMc2Ports[port].isNew = 1;
    if (gMc2Ports[port].isNew) {
        error = func_001865E0(port, spec);
        if (!error) return CARD_ERROR;
        if (spec[0] == 0) return CARD_ERROR;
        reset_port(port);
        error = _sceMcpReadSysInfo(port);
        if (!error) return CARD_ERROR;
        if (out) out->type = 2;
        if (strncmp(info->magic, gMc2FormatName, 0x1B)) {
            if (out) out->formatted = 0;
            return NOT_FORMATTED;
        }
        n = (info->version[0] - '0') * 10 + (info->version[2] - '0');
        if (n < 11) return OLD_FORMAT;
        _reset_problem_patch(port, info);
        error = _sceMcCoreWriteBack(port);
        cluster = info->firstCluster;
        end = info->clusterCount / 1000 * 1000 + 1;
        good = 0;
        for (i = 0; i < info->usableClusters; i++) {
            if (good == end) info->lastCluster = cluster - info->firstCluster;
            error = is_bad_cluster(port, cluster++);
            if (error == 0) good++;
        }
        error = _GetEntryByPos(port, &entry, info->rootCluster, 0);
        if (error) return error;
        if (!(entry.mode & EXISTS)) return NOT_FORMATTED;
        if (strcmp(entry.name, gMc2Dot)) return NOT_FORMATTED;
        error = _GetEntryByPos(port, &entry, info->rootCluster, 1);
        if (error) return error;
        if (!(entry.mode & EXISTS)) return NOT_FORMATTED;
        if (strcmp(entry.name, gMc2DotDot)) return NOT_FORMATTED;
        gMc2Ports[port].isFormatted = 1;
    } else {
        error = _sceMcCoreWriteBack(port);
    }
    if (!gMc2Ports[port].isFormatted) return NOT_FORMATTED;
    if (out) {
        n = _sceMcFatGetFreeClustSize(port, &error);
        if (error) return error;
        out->formatted = gMc2Ports[port].isFormatted;
        out->freeClusters = n;
        out->type = 2;
    }
    if (gMc2Ports[port].isNew) {
        gMc2Ports[port].isNew = 0;
        return NEW_CARD;
    }
    return 0;
}

/* Follows a path from the root directory. FOUND means that *out has the entry, *cluster the cluster of its directory
   and *index its place there. */
int _sceMcFatSearchFile(int port, const char *path, Entry *out, int *cluster, int *index) {
    Entry entry;
    Entry directory;
    char part[0x20];
    char name[0x80];
    int place;
    SystemInfo *info = &gMc2SystemInfo[port];
    char *next;
    int last;
    int result;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(port)) return NO_CARD;
    if (gMc2Ports[port].isFormatted == 0) return CARD_ERROR;
    if (!_make_path(port, path, name) || !isCorrFname(name)) return BAD_PATH;
    if (!isCorrNameSize(name)) return NAME_TOO_LONG;
    last = 0;
    result = _GetEntryByPos(port, &entry, info->rootCluster, 0);
    if (result) return result;
    if (strlen(entry.name) >= 0x20) return CLUSTER_ERROR;
    if (strcmp(entry.name, gMc2Dot)) return CLUSTER_ERROR;
    if (strcmp(name, gMc2Slash) == 0) {
        *out = entry;
        return FOUND;
    }
    next = _strtok(name + 1, gMc2Slash);
    for (;;) {
        strcpy(part, next);
        next = _strtok(0, gMc2Slash);
        if (next == 0) last = 1;
        directory = entry;
        result = _SearchEntry(port, &entry, &place, part, directory.cluster, directory.length);
        if (entry.mode & HIDDEN) return NOT_PERMITTED;
        if (last == 1) goto done;
        if (result) return result == NOT_FOUND ? NO_SUCH_PATH : result;
    }
done:
    if (result == 0) {
        if (out) *out = entry;
        if (index) *index = place;
        if (cluster) *cluster = directory.cluster;
        return FOUND;
    }
    if (result == NOT_FOUND) {
        *out = directory;
        return NOT_FOUND;
    }
    return result;
}

/* Reads part of a file; length 0 reads to its end. Returns the number of bytes, or an error. */
int _sceMcFatReadFile(int port, const char *path, char *buf, int offset, int length) {
    Entry entry;
    char name[0x80];
    int error;
    int total;
    int cluster;
    int n;
    char *to;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(port)) return NO_CARD;
    if (gMc2Ports[port].isFormatted == 0) return CARD_ERROR;
    error = _make_path(port, path, name);
    if (!error || !isCorrFname(name)) return BAD_PATH;
    if (!isCorrNameSize(name)) return NAME_TOO_LONG;
    error = _sceMcFatSearchFile(port, name, &entry, 0, 0);
    if (error != FOUND) return error;
    if (!(entry.mode & READABLE)) return NOT_PERMITTED;
    if (entry.mode & HIDDEN) return NOT_PERMITTED;
    if (entry.mode & DIRECTORY) return NOT_FOUND;
    if (entry.length < offset) return BAD_PATH;
    to = buf;
    if (length == 0) length = entry.length - offset;
    if (entry.length < length + offset) length = entry.length - offset;
    total = length;
    if (entry.cluster == -1) return 0;
    cluster = entry.cluster;
    for (;;) {
        if (offset < 0x400) {
            error = delegate_libmc2_single_cluster_read_through_bulk_cache(port, gMc2Cluster, cluster, 1);
            if (!error) return CARD_ERROR;
            n = 0x400 - offset;
            if (n < length) {
                memcpy(to, gMc2Cluster + offset, n);
                to += n;
                length = length + offset - 0x400;
                offset = 0;
            } else {
                goto last;
            }
        }
        cluster = _sceMcFatGetNextClust(port, cluster, &error);
        if (error) return error;
        if (cluster == -1) return CLUSTER_ERROR;
        cluster &= 0x7FFFFFFF;
        if (offset) offset -= 0x400;
    }
last:
    memcpy(to, gMc2Cluster + offset, length);
    return total;
}

/* Deletes a file or an empty directory and frees its clusters. */
int _sceMcFatDelete(int port, const char *path) {
    Entry entry;
    char name[0x80];
    char pattern[0x80];
    int parent, index;
    int count;
    int error;
    int cluster, next;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(port)) return NO_CARD;
    if (gMc2Ports[port].isFormatted == 0) return CARD_ERROR;
    if (!_make_path(port, path, name) || !isCorrFname(name)) return BAD_PATH;
    if (!isCorrNameSize(name)) return NAME_TOO_LONG;
    error = _sceMcFatSearchFile(port, name, &entry, &parent, &index);
    if (error != FOUND) return error;
    if (!(entry.mode & WRITABLE)) return NOT_PERMITTED;
    if (entry.mode & DIRECTORY) {
        strcpy(pattern, name);
        strcat(pattern, gMc2AnyName);
        error = _sceMcFatGetDir(port, pattern, 0, -1, 0, &count);
        if (error) return error;
        if (count > 2) return NOT_EMPTY;
    }
    entry.mode ^= EXISTS;
    error = _SetEntryByPos(port, &entry, parent, index);
    if (error) return error;
    cluster = entry.cluster;
    if (cluster == -1) {
        return flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(port) ? 0 : CARD_ERROR;
    }
    next = cluster;
    for (;;) {
        cluster = next;
        next = _sceMcFatGetNextClust(port, cluster, &error);
        if (error) return error;
        _sceMcFatWriteFatData(port, cluster, next ^ 0x80000000, &error);
        if (error) return error;
        if (next == -1) break;
        next &= 0x7FFFFFFF;
    }
    if (!flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(port)) return CARD_ERROR;
    if (!_sceMcFatFlushFatCache(port)) return CARD_ERROR;
    gMc2Ports[port].nextFree = 0;
    return 0;
}

/* Returns whether a name fits a pattern, where '?' is any character and '*' any run of them. */
int isWildFit(const char *name, const char *pattern) {
    int question, star, length;

    while ((question = find_first_signed_byte_in_string_as_offset_or_minus_one(pattern, '?')),
           (star = find_first_signed_byte_in_string_as_offset_or_minus_one(pattern, '*')), question >= 0 || star >= 0) {
        if (question < 0) length = star;
        else if (star < 0) length = question;
        else length = question < star ? question : star;
        if (strncmp(pattern, name, length) != 0) return 0;
        pattern += length;
        name += length;
        while (*pattern == '?') {
            if (*name == 0) return 1;
            name++;
            pattern++;
        }
        if (*pattern != '*') continue;
        do pattern++;
        while (*pattern == '*' || *pattern == '?');
        if (*pattern == 0) return 1;
        while ((length = find_first_signed_byte_in_string_as_offset_or_minus_one(name, *pattern)) >= 0) {
            name += length;
            if (isWildFit(name++, pattern) == 1) return 1;
        }
        return 0;
    }
    return strcmp(pattern, name) == 0;
}

/* The first free cluster from the port's search position, wrapping once; CARD_FULL in *error if there is none. */
int _sceMcFatGetFreeClust(int port, int *error) {
    SystemInfo *info = &gMc2SystemInfo[port];
    int i;

    *error = 0;
    for (;;) {
        for (i = gMc2Ports[port].nextFree; i < info->lastCluster; i++) {
            int entry = _sceMcFatReadFatData(port, i, error);

            if (*error) return 0;
            if (!(entry & 0x80000000)) {
                *error = 0;
                gMc2Ports[port].nextFree = i;
                return i;
            }
        }
        if (gMc2Ports[port].nextFree == 0) break;
        gMc2Ports[port].nextFree = 0;
    }
    *error = CARD_FULL;
    return 0;
}

/* The number of free clusters from the port's search position to the end of the allocation table. */
int _sceMcFatGetFreeClustSize(int port, int *error) {
    SystemInfo *info = &gMc2SystemInfo[port];
    int i;
    int count = 0;

    *error = 0;
    for (i = gMc2Ports[port].nextFree; i < info->lastCluster; i++) {
        int entry = _sceMcFatReadFatData(port, i, error);

        if (*error) return 0;
        if (!(entry & 0x80000000)) count++;
    }
    return count;
}

static __inline__ int bcd_to_int(unsigned int v) {
    int tens = (v >> 4) * 10;
    return tens + (v & 15);
}

/* Lists the entries of a directory whose names fit the pattern at the end of path, from entry first on. With max 0 or
   less they are only counted; *count gets the number. */
int _sceMcFatGetDir(int port, const char *path, int first, int max, ListedEntry *out, int *count) {
    char name[0x80];
    char directory[0x80];
    char pattern[0x40];
    Entry entry;
    Entry info;
    int error;
    int done = 0;
    int found, i, cluster, root;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(port)) return NO_CARD;
    if (gMc2Ports[port].isFormatted == 0) return CARD_ERROR;
    if (!_make_path(port, path, name) || !strcmp(name, gMc2Slash)) return BAD_PATH;
    strcpy(directory, name);
    *strrchr(directory, '/') = 0;
    strcpy(pattern, directory + strlen(directory) + 1);
    if (strlen(directory) == 0) {
        root = 1;
        error = _sceMcFatSearchFile(port, gMc2Slash, &info, 0, 0);
        if (error != FOUND) return error;
    } else {
        root = 0;
        error = _sceMcFatSearchFile(port, directory, &info, 0, 0);
        if (error != FOUND) return error;
    }
    if (!(info.mode & DIRECTORY)) return NOT_A_DIRECTORY;
    error = _GetEntryByPos(port, &entry, info.cluster, 0);
    if (error) {
        if (error == NOT_FOUND) error = CLUSTER_ERROR;
        return error;
    }
    if (!(entry.mode & EXISTS)) return CLUSTER_ERROR;
    if (strcmp(entry.name, gMc2Dot)) return CLUSTER_ERROR;
    error = _GetEntryByPos(port, &entry, info.cluster, 1);
    if (error) {
        if (error == NOT_FOUND) error = CLUSTER_ERROR;
        return error;
    }
    if (!(entry.mode & EXISTS)) return CLUSTER_ERROR;
    if (strcmp(entry.name, gMc2DotDot)) return CLUSTER_ERROR;
    if (info.length < 2) return CLUSTER_ERROR;
    found = 0;
    if (first >= info.length) {
        if (count) *count = 0;
        return 0;
    }
    cluster = info.cluster;
    if (root) {
        info.length -= 2;
        if (info.length == 0) {
            if (count) *count = 0;
            return 0;
        }
        cluster = get_following_cluster(port, cluster, &error);
        if (error == END_OF_CHAIN) return CLUSTER_ERROR;
        if (error) return error;
    }
    while (!done && info.length) {
        if (!delegate_libmc2_single_cluster_read_through_bulk_cache(port, gMc2Cluster, cluster, 1)) return CARD_ERROR;
        for (i = 0; i < 2; i++) {
            entry = ((Entry *)gMc2Cluster)[i];
            entry.name[0x1F] = 0;
            if (entry.mode & EXISTS) {
                if (!(entry.mode & HIDDEN)) {
                    if (isWildFit(entry.name, pattern) == 1) {
                        if (!first) {
                            if (out && max > 0) {
                                out->created = entry.created;
                                out->modified = entry.modified;
                                out->length = entry.length;
                                out->mode = entry.mode;
                                strcpy(out->name, entry.name);
                                if (strcmp(entry.name, gMc2Dot) == 0) out->mode = info.mode;
                                if (strcmp(entry.name, gMc2DotDot) == 0) {
                                }
                                out++;
                            }
                            found++;
                            if (max > 0 && found >= max) {
                                done = 1;
                                break;
                            }
                        } else {
                            first--;
                        }
                    }
                }
            }
            if (--info.length == 0) {
                done = 1;
                break;
            }
        }
        if (done == 1) break;
        cluster = get_following_cluster(port, cluster, &error);
        if (error == END_OF_CHAIN) return CLUSTER_ERROR;
        if (error) return error;
    }
    if (count) *count = found;
    return 0;
}

/* Writes length bytes at an offset of a file, adding clusters to its chain as needed. */
int _sceMcFatWriteFile(int port, const char *path, char *data, int offset, int length) {
    Entry entry;
    char name[0x80];
    unsigned char clock[8];
    int parent, index;
    int error;
    int io;
    int total;
    int position;
    int n;
    int cluster;
    int old;
    int need;
    int have;
    int sum;
    char *from;
    char *cache;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(port)) return NO_CARD;
    if (gMc2Ports[port].isFormatted == 0) return CARD_ERROR;
    io = _make_path(port, path, name);
    if (!io || !isCorrFname(name)) return BAD_PATH;
    if (!isCorrNameSize(name)) return NAME_TOO_LONG;
    error = _sceMcFatSearchFile(port, name, &entry, &parent, &index);
    if (error != FOUND) return error;
    if (entry.unk60) return CLUSTER_ERROR;
    {
        int type = entry.mode & 0xF000;

        if (type != 0x8000 && type != 0xA000) return CLUSTER_ERROR;
    }
    {
        int kind = entry.mode & 0xF00;

        if (kind != 0x400 && kind != 0) return CLUSTER_ERROR;
    }
    if (!(entry.mode & WRITABLE)) return NOT_PERMITTED;
    if (entry.mode & DIRECTORY) return NOT_FOUND;
    if (entry.length < offset) return BAD_PATH;
    need = (offset + length + 0x3FF) / 0x400;
    have = (entry.length + 0x3FF) / 0x400;
    if (have < need) {
        int space = _sceMcFatGetFreeClustSize(port, &error);

        if (error) return error;
        if (space < need - have) return CARD_FULL;
    }
    if (entry.cluster == -1) {
        cluster = _sceMcFatGetFreeClust(port, &error);
        if (error) return error;
        _sceMcFatWriteFatData(port, cluster, -1, &error);
        if (error) return error;
        entry.cluster = cluster;
    }
    cluster = entry.cluster;
    position = offset;
    cache = gMc2Cluster;
    total = length;
    from = data;
    for (;;) {
        if (offset < 0x400) {
            sum = offset + length;
            if (sum < 0x400) {
                if (position < entry.length) {
                    io = delegate_libmc2_single_cluster_read_through_bulk_cache(port, gMc2Cluster, cluster, 1);
                    if (!io) return CARD_ERROR;
                }
            }
            n = 0x400 - offset;
            if (n < length) {
                {
                    char *to = (char *)offset;  /* match: the offset is the first operand of the address add */

                    to += (unsigned int)cache;
                    memcpy(to, from, n);
                }
                io = delegate_libmc2_buffered_single_cluster_write(port, cache, cluster, 1);
                if (!io) return CARD_ERROR;
                position = position - offset + 0x400;
                offset = 0;
                from += n;
                length = sum - 0x400;
            } else {
                {
                    char *to = (char *)offset;  /* match: as above */

                    to += (unsigned int)cache;
                    memcpy(to, from, length);
                }
                io = delegate_libmc2_buffered_single_cluster_write(port, cache, cluster, 1);
                if (!io) return CARD_ERROR;
                position += length;
                goto finished;
            }
        }
        old = cluster;
        cluster = _sceMcFatGetNextClust(port, old, &io);
        if (io) return io;
        if (cluster == -1) {
            cluster = _sceMcFatGetFreeClust(port, &error);
            if (error) return error;
            _sceMcFatWriteFatData(port, cluster, -1, &error);
            if (error) return error;
            _sceMcFatWriteFatData(port, old, cluster | 0x80000000, &error);
            if (error) return error;
        }
        offset = offset ? offset - 0x400 : offset;
        cluster &= 0x7FFFFFFF;
        continue;
    }
finished:
    io = flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(port);
    if (!io) return CARD_ERROR;
    io = _sceMcFatFlushFatCache(port);
    if (!io) return CARD_ERROR;
    _sceMcCoreReadClock(port, clock);
    entry.length = entry.length < position ? position : entry.length;
    entry.mode |= CHANGED;
    entry.modified.year = bcd_to_int(clock[7]) + 2000;
    entry.modified.month = bcd_to_int(clock[6]);
    entry.modified.day = bcd_to_int(clock[5]);
    entry.modified.hour = bcd_to_int(clock[3]);
    entry.modified.minute = bcd_to_int(clock[2]);
    entry.modified.second = bcd_to_int(clock[1]);
    error = _SetEntryByPos(port, &entry, parent, index);
    if (error) return error;
    io = flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(port);
    return io ? total : CARD_ERROR;
}

/* Makes a file, or a directory with its two standing entries; mode 0 means an ordinary file. */
int _sceMcFatCreateFile(int port, const char *path, int mode) {
    Entry parent;
    Entry entry;
    char name[0x80];
    unsigned char clock[8];
    int error;
    int root;
    int count;
    int space;
    int cluster;
    int directory;
    int index;
    Entry *standing;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(port)) return NO_CARD;
    if (gMc2Ports[port].isFormatted == 0) return CARD_ERROR;
    mode = mode ? mode : 0x8417;
    count = _make_path(port, path, name);
    if (!count) return BAD_PATH;
    if (!isCorrFname(name)) return BAD_PATH;
    if (!isCorrNameSize(name)) return NAME_TOO_LONG;
    directory = mode & DIRECTORY;
    if (directory && _get_dir_nest(name) >= 2) return 0x81019004;
    root = _get_dir_nest(name) == 1;
    error = _sceMcFatSearchFile(port, name, &parent, 0, 0);
    if (error != NOT_FOUND) return error;
    //! @bug count still holds what _make_path returned
    if (!root && parent.length - count >= 20) return 0x81010017;
    space = _sceMcFatGetFreeClustSize(port, &error);
    if (error) return error;
    count = _GetFreeEntrySize(port, parent.cluster, parent.length, &error);
    if (error) return error;
    {
        int required = directory ? 2 : 1;

        space += (error < count);
        if (space < required) return CARD_FULL;
    }
    if (directory) {
        cluster = _sceMcFatGetFreeClust(port, &error);
        if (error) return error;
        _sceMcFatWriteFatData(port, cluster, -1, &error);
        if (error) return error;
    }
    _sceMcCoreReadClock(port, clock);
    memset(&entry, 0, 0x200);
    entry.mode = mode;
    entry.created.month = bcd_to_int(clock[6]);
    entry.created.year = bcd_to_int(clock[7]) + 2000;
    entry.created.day = bcd_to_int(clock[5]);
    entry.created.hour = bcd_to_int(clock[3]);
    entry.created.minute = bcd_to_int(clock[2]);
    entry.created.second = bcd_to_int(clock[1]);
    entry.unk2 = 0;
    entry.created.zero = 0;
    entry.cluster = directory ? cluster : -1;
    entry.modified = entry.created;
    entry.length = directory ? 2 : 0;
    entry.entry = 0;
    entry.unk20[0] = 0;
    __builtin_memcpy(entry.name, strrchr(name, '/') + 1, 32);
    index = _CreateEntry(port, &entry, parent.cluster, parent.length, &error);
    if (index < 0) return error;
    if (directory) {
        standing = (Entry *)gMc2Cluster;
        memset(standing, 0, 0x200);
        standing->mode = 0x8427;
        standing->created.month = bcd_to_int(clock[6]);
        standing->created.year = bcd_to_int(clock[7]) + 2000;
        standing->created.day = bcd_to_int(clock[5]);
        standing->created.hour = bcd_to_int(clock[3]);
        standing->created.minute = bcd_to_int(clock[2]);
        standing->created.second = bcd_to_int(clock[1]);
        standing->unk2 = 0;
        standing->modified = standing->created;
        standing->entry = index;
        __builtin_memcpy(standing->name, gMc2Dot, 2);
        standing->length = 0;
        standing->cluster = 0;
        standing++;
        memset(standing, 0, 0x200);
        standing->mode = 0x8427;
        standing->created.month = bcd_to_int(clock[6]);
        standing->created.year = bcd_to_int(clock[7]) + 2000;
        standing->created.day = bcd_to_int(clock[5]);
        standing->created.hour = bcd_to_int(clock[3]);
        standing->created.minute = bcd_to_int(clock[2]);
        standing->created.second = bcd_to_int(clock[1]);
        standing->created.zero = 0;
        standing->unk2 = 0;
        standing->modified = standing->created;
        standing->length = 0;
        standing->cluster = 0;
        standing->entry = 0;
        standing->unk20[0] = 0;
        __builtin_memcpy(standing->name, gMc2DotDot, 3);
        if (!delegate_libmc2_buffered_single_cluster_write(port, gMc2Cluster, entry.cluster, 1)) return CARD_ERROR;
    }
    if (!_sceMcFatFlushFatCache(port)) return CARD_ERROR;
    if (flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(port) == 0) return CARD_ERROR;
    return error;
}

/* Formats a card: writes its system information, its allocation table and the root directory. */
int _sceMcFatFormat(int port) {
    Spec spec;
    unsigned char clock[8];
    int error;
    SystemInfo *info = &gMc2SystemInfo[port];
    RootEntry *entry;
    int i, j, k, r, cluster, fatClusters, indirectCount, limit, blockClusters, n;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(port)) {
        return NO_CARD;
    }
    reset_port(port);
    if (!func_001865E0(port, &spec)) {
        goto fail;
    }
    if (!_sceMcpReadSysInfo(port)) {
        goto fail;
    }
    if (strncmp(info->magic, gMc2FormatName, 0x1B)) {
        for (i = 0; i < 32; i++) {
            info->badBlocks[i] = -1;
        }
        if (!list_bad_blocks(port, &spec, info->badBlocks)) {
            goto fail;
        }
    }
    memset(info, 0, 0x28);
    __builtin_memcpy(info->magic, gMc2FormatName, 28);
    strcat(info->magic, gMc2FormatVersion);
    info->pageSize = spec.pageSize;
    info->pagesPerCluster = 0x400 / spec.pageSize;
    info->pagesPerBlock = spec.pagesPerBlock;
    info->unk2E = 0xFF00;
    info->clusterCount = spec.pageCount / info->pagesPerCluster;
    info->type = 2;
    info->flags = 0x2B;
    info->clusterSize = 0x400;
    info->fatEntriesPerCluster = 0x100;
    info->rootCluster = 0;
    info->unk48 = 0;
    info->unk4C = 0;
    info->clustersPerBlock = info->pagesPerBlock / info->pagesPerCluster;
    info->unk164 = 0;
    info->unk168 = 0;
    info->unk16C = 0;
    info->lastCluster = 0;
    info->unk174 = -1;
    info->unk178 = -1;
    info->unk17C = -1;
    info->unk180 = -1;
    info->backupBlocks[0] = spec.pageCount / spec.pagesPerBlock - 1;
    while (_sceMcpIsSpeckOutBlock(port, info->backupBlocks[0])) {
        info->backupBlocks[0]--;
    }
    info->backupBlocks[1] = info->backupBlocks[0] - 1;
    while ((r = _sceMcpIsSpeckOutBlock(port, info->backupBlocks[1]))) {
        info->backupBlocks[1]--;
    }
    fatClusters = (info->clusterCount * 4 - 1) / 1024 + 1;
    indirectCount = (fatClusters * 4 - 1) / 1024 + 1;
    blockClusters = spec.pagesPerBlock * spec.pageSize / 1024;
    if (indirectCount > 32) {
        indirectCount = 32;
        fatClusters = 0x2000;
    }
    cluster = blockClusters;
    memset(info->indirectClusters, 0, 0x80);
    for (i = 0; i < indirectCount; i++) {
        do {
            r = is_bad_cluster(port, cluster);
            if (r == 1) {
                cluster++;
            }
        } while (r);
        info->indirectClusters[i] = cluster++;
    }
    j = 0;
    k = 0;
    for (i = 0; i < 256; i++) {
        gMc2Ports[port].cache[i] = -1;
    }
    for (i = 0; i < 256; i++) {
        gMc2Ports[port].fat[i] = -1;
    }
    for (i = fatClusters - 1; i >= 0; i--, cluster++) {
        while (is_bad_cluster(port, cluster)) {
            cluster++;
        }
        if (!_sceMcpWriteClust(port, gMc2Ports[port].fat, cluster, 1)) {
            goto fail;
        }
        gMc2Ports[port].cache[j++] = cluster;
        if (j >= 0x100 || i == 0) {
            if (!_sceMcpWriteClust(port, gMc2Ports[port].cache, info->indirectClusters[k++], 1)) {
                goto fail;
            }
            for (j = 0; j < 256; j++) {
                gMc2Ports[port].cache[j] = -1;
            }
            j = 0;
        }
    }
    info->firstCluster = cluster;
    n = 0;
    info->usableClusters = info->backupBlocks[1] * info->pagesPerBlock / info->pagesPerCluster - cluster;
    limit = info->clusterCount / 1000 * 1000 + 1;
    for (i = 0; i < info->usableClusters; i++, cluster++) {
        if (n == limit) {
            info->lastCluster = cluster - info->firstCluster;
        }
        if (is_bad_cluster(port, cluster) == 1) {
            _sceMcFatWriteFatData(port, i, -3, &error);
            if (error) {
                return error;
            }
        } else {
            if (n == 0) {
                info->firstCluster = cluster;
            }
            _sceMcFatWriteFatData(port, i, 0x7FFFFFFF, &error);
            if (error) {
                return error;
            }
            n++;
        }
    }
    info->usableClusters = info->backupBlocks[1] * info->pagesPerBlock / info->pagesPerCluster - info->firstCluster;
    cluster = _sceMcFatGetFreeClust(port, &error);
    if (error) {
        return error;
    }
    if (cluster) {
        scePrintf(gMc2FatalMessage, cluster);
        return 0x81019001;
    }
    _sceMcCoreReadClock(port, clock);
    entry = (RootEntry *)gMc2Cluster;
    memset(entry, 0, 0x200);
    entry->mode = 0x8427;
    entry->created.year = bcd_to_int(clock[7]) + 2000;
    entry->created.month = bcd_to_int(clock[6]);
    entry->created.day = bcd_to_int(clock[5]);
    entry->created.hour = bcd_to_int(clock[3]);
    entry->created.minute = bcd_to_int(clock[2]);
    entry->created.second = bcd_to_int(clock[1]);
    entry->unk2 = 0;
    entry->created.zero = 0;
    entry->length = 2;
    entry->modified = entry->created;
    __builtin_memcpy(entry->name, gMc2Dot, 2);
    entry->cluster = 0;
    entry->entry = 0;
    entry->unk20[0] = 0;
    entry++;
    memset(entry, 0, 0x200);
    entry->mode = 0xA426;
    entry->created.year = bcd_to_int(clock[7]) + 2000;
    entry->created.month = bcd_to_int(clock[6]);
    entry->created.day = bcd_to_int(clock[5]);
    entry->created.hour = bcd_to_int(clock[3]);
    entry->created.minute = bcd_to_int(clock[2]);
    entry->created.second = bcd_to_int(clock[1]);
    entry->unk2 = 0;
    entry->created.zero = 0;
    entry->length = 0;
    entry->modified = entry->created;
    entry->cluster = 0;
    entry->entry = 0;
    entry->unk20[0] = 0;
    __builtin_memcpy(entry->name, gMc2DotDot, 3);
    r = delegate_libmc2_buffered_single_cluster_write(port, gMc2Cluster, 0, 1);
    if (!r) {
        goto fail;
    }
    _sceMcFatWriteFatData(port, 0, -1, &error);
    if (error) {
        return error;
    }
    if (!flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(port)) {
        goto fail;
    }
    if (!_sceMcFatFlushFatCache(port)) {
        goto fail;
    }
    if (!_sceMcpWriteSysInfo(port)) {
    fail: /* match: one shared erroror return, placed where the last check falls into it */
        return CARD_ERROR;
    }
    gMc2Ports[port].isFormatted = 1;
    gMc2Ports[port].isNew = 0;
    return 0;
}

/* Returns whether a cluster lies in a bad block. */
int is_bad_cluster(int port, int cluster) {
    SystemInfo *info = &gMc2SystemInfo[port];
    int block = cluster * info->pagesPerCluster / info->pagesPerBlock;
    int i;

    for (i = 0; i < 32; i++) {
        if (info->badBlocks[i] == block) return 1;
    }
    return 0;
}

/* Lists up to 32 blocks whose first pages hold something other than all ones; returns 0 when a read fails. */
int list_bad_blocks(int port, Spec *spec, int *out) {
    int *buf = gMc2BlockBuffer;
    int found = 0;
    int blocks = spec->pageCount / spec->pagesPerBlock;
    int block;

    for (block = 1; block < blocks; block++) {
        int bad;
        unsigned int k;

        if (found >= 32) return 1;
        bad = 0;
        if (!_sceMcCoreReadPage2(port, buf, 0, 2, 0)) return 0;
        for (k = 0; k < spec->pageSize / 2; k++) {
            if (buf[k] != -1) {
                bad = 1;
                break;
            }
        }
        if (bad > 0) {
            *out++ = block;
            found++;
        }
    }
    return 1;
}
