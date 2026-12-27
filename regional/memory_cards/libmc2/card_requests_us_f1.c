// cc: ee-gcc2.96 -O2 -G0 -fno-optimize-sibling-calls
/* REGIONAL ONLY | US File 1 v2.00 */
/* Memory card library (libmc2), the newer version of US File 1 v2.00: the requests to the card's processor.
   Written from Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission) and changed to
   the newer library, which clears the whole request first and lets the card's processor work out the block's last
   pages. */
#define PACKET_SIZE 0x2080

typedef struct {
    int pageSize;
    int pagesPerBlock;
    int pageCount;
    int flags;
} CardSpec;

typedef struct {
    int used;
    int socket;
    CardSpec spec;
    int unk18;
} Card;

typedef struct {
    int page;
    int count;
    int pageSize;
    int pagesPerBlock;
    int pageCount;
    int unk14;
    int unk18;
    int unk1C;
    int block;
    int flags;
    char data[0x2000];
} Request;

typedef struct {
    int time, date;
} Clock;

typedef struct {
    int unk0, unk4, result;
    union {
        Clock clock;
        unsigned char bytes[8];
    } data;
} Answer;

extern Card gMc2Cards[];
extern Request gMc2Request;
extern char gMc2Answer[];
extern int gMc2Command;
extern char gMc2ReadData[];

int sceDbcGetConnection(int socket);
int sceDbcSendData3(int socket, int command, void *size, void *data, void *callback);
void sceMc2SifCallback(void);
Answer *SyncDma(int socket);
Answer *SyncDmaForRead(int socket);
void SyncDCache(void *start, void *end);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int scePrintf(const char *, ...);

/* Asks a card for its page size, pages per block and page count (command 3) and keeps them. */
int _sceMcCoreGetCardSpec(int i, CardSpec *out) {
    int size;
    Answer *answer;

    if (sceDbcGetConnection(gMc2Cards[i].socket) == 3) return 0;
    memset(&gMc2Request, 0, PACKET_SIZE);
    size = PACKET_SIZE;
    memset(gMc2Answer, 0, 0x100);
    SyncDCache(gMc2Answer, gMc2Answer + 0xFF);
    gMc2Command = 3;
    while (sceDbcSendData3(gMc2Cards[i].socket, gMc2Command, &size, &gMc2Request, sceMc2SifCallback) != 1);
    answer = SyncDma(gMc2Cards[i].socket);
    if (answer->result == 0) return 0;
    gMc2Cards[i].spec.pageSize = answer->data.bytes[0] + (answer->data.bytes[1] << 8);
    gMc2Cards[i].spec.pagesPerBlock = answer->data.bytes[2] + (answer->data.bytes[3] << 8);
    gMc2Cards[i].spec.pageCount = answer->data.bytes[4] + (answer->data.bytes[5] << 8)
        + (answer->data.bytes[6] << 16) + (answer->data.bytes[7] << 24);
    gMc2Cards[i].spec.flags = 1;
    *out = gMc2Cards[i].spec;
    return 1;
}

/* Sends command 4 to a card; returns the answer's result. */
int func_00187770(int i) {
    int size;

    if (sceDbcGetConnection(gMc2Cards[i].socket) == 3) return 0;
    memset(&gMc2Request, 0, PACKET_SIZE);
    size = PACKET_SIZE;
    memset(gMc2Answer, 0, 0x100);
    gMc2Command = 4;
    while (sceDbcSendData3(gMc2Cards[i].socket, gMc2Command, &size, &gMc2Request, sceMc2SifCallback) != 1);
    return SyncDma(gMc2Cards[i].socket)->result;
}

/* Reads the clock (command 10). */
int _sceMcCoreReadClock(int i, Clock *out) {
    int size;
    Answer *answer;

    if (sceDbcGetConnection(gMc2Cards[i].socket) == 3) return 0;
    memset(&gMc2Request, 0, PACKET_SIZE);
    size = PACKET_SIZE;
    memset(gMc2Answer, 0, 0x100);
    gMc2Command = 10;
    while (sceDbcSendData3(gMc2Cards[i].socket, gMc2Command, &size, &gMc2Request, sceMc2SifCallback) != 1);
    answer = SyncDma(gMc2Cards[i].socket);
    if (answer->result == 0) return 0;
    *out = answer->data.clock;
    return answer->result;
}

/* Reads n pages from page on into buf (command 1); returns n, or 0 when it fails. */
int _sceMcCoreReadPage2(int i, char *buf, int page, int n, int flags) {
    struct {
        int size;
        char *buf;
    } kept;
    char *src;
    int k;

    kept.buf = buf;
    if (sceDbcGetConnection(gMc2Cards[i].socket) == 3) return 0;
    memset(&gMc2Request, 0, PACKET_SIZE);
    gMc2Request.page = page;
    gMc2Request.count = n;
    gMc2Request.pageSize = gMc2Cards[i].spec.pageSize;
    gMc2Request.pagesPerBlock = gMc2Cards[i].spec.pagesPerBlock;
    gMc2Request.pageCount = gMc2Cards[i].spec.pageCount;
    gMc2Request.unk14 = 0;
    gMc2Request.unk18 = 0;
    gMc2Request.unk1C = 0;
    gMc2Request.block = 0;
    gMc2Request.flags = flags;
    kept.size = PACKET_SIZE;
    memset(gMc2Answer, 0, 0x100);
    gMc2Command = 1;
    while (sceDbcSendData3(gMc2Cards[i].socket, gMc2Command, &kept, &gMc2Request, sceMc2SifCallback) != 1)
        scePrintf("SendDataHoge\n");
    if (SyncDmaForRead(gMc2Cards[i].socket)->result == 0) return 0;
    src = gMc2ReadData;
    buf = kept.buf;
    for (k = 0; k < n; k++) {
        SyncDCache(src, src + gMc2Request.pageSize);
        memcpy(buf, src, gMc2Request.pageSize);
        src += gMc2Request.pageSize;
        buf += gMc2Request.pageSize;
    }
    return n;
}

/* Writes n pages, at most 0x2000 bytes, from buf (command 2); returns n, or 0 when it fails. */
int _sceMcCoreWritePage(int i, char *buf, int page, int n) {
    int size;

    if (sceDbcGetConnection(gMc2Cards[i].socket) == 3) return 0;
    if ((unsigned int)(gMc2Cards[i].spec.pageSize * n) > 0x2000) {
        scePrintf("libmc2: Invalid data length (over 8192)\n");
        return 0;
    }
    memset(&gMc2Request, 0, PACKET_SIZE);
    gMc2Request.page = page;
    gMc2Request.count = n;
    gMc2Request.pageSize = gMc2Cards[i].spec.pageSize;
    gMc2Request.pagesPerBlock = gMc2Cards[i].spec.pagesPerBlock;
    gMc2Request.pageCount = gMc2Cards[i].spec.pageCount;
    gMc2Request.unk14 = gMc2Cards[i].spec.pageCount / gMc2Cards[i].spec.pagesPerBlock - 1;
    gMc2Request.unk18 = gMc2Cards[i].spec.pageCount / gMc2Cards[i].spec.pagesPerBlock - 2;
    gMc2Request.unk1C = 0;
    gMc2Request.block = 0;
    gMc2Request.flags = gMc2Cards[i].spec.flags;
    memcpy(gMc2Request.data, buf, gMc2Cards[i].spec.pageSize * n);
    size = PACKET_SIZE;
    memset(gMc2Answer, 0, 0x100);
    SyncDCache(gMc2Answer, gMc2Answer + 0xFF);
    gMc2Command = 2;
    while (sceDbcSendData3(gMc2Cards[i].socket, gMc2Command, &size, &gMc2Request, sceMc2SifCallback) != 1);
    if (SyncDma(gMc2Cards[i].socket)->result == 0) return 0;
    return n;
}

/* Writes the data sent last to n pages (command 11); returns n, or 0 when it fails. */
int _sceMcCoreWriteSameData(int i, int page, int n) {
    int size;

    if (sceDbcGetConnection(gMc2Cards[i].socket) == 3) return 0;
    memset(&gMc2Request, 0, PACKET_SIZE);
    gMc2Request.page = page;
    gMc2Request.count = n;
    gMc2Request.pageSize = gMc2Cards[i].spec.pageSize;
    gMc2Request.pagesPerBlock = gMc2Cards[i].spec.pagesPerBlock;
    gMc2Request.pageCount = gMc2Cards[i].spec.pageCount;
    gMc2Request.unk14 = 0;
    gMc2Request.unk18 = 0;
    gMc2Request.unk1C = 0;
    gMc2Request.block = 0;
    gMc2Request.flags = gMc2Cards[i].spec.flags;
    size = PACKET_SIZE;
    memset(gMc2Answer, 0, 0x100);
    gMc2Command = 11;
    while (sceDbcSendData3(gMc2Cards[i].socket, gMc2Command, &size, &gMc2Request, sceMc2SifCallback) != 1);
    if (SyncDma(gMc2Cards[i].socket)->result == 0) return 0;
    return n;
}

/* Erases one block (command 9). */
int _sceMcCoreBlockErase(int i, int block) {
    int size;

    if (sceDbcGetConnection(gMc2Cards[i].socket) == 3) return 0;
    memset(&gMc2Request, 0, PACKET_SIZE);
    gMc2Request.page = 0;
    gMc2Request.count = 1;
    gMc2Request.pageSize = gMc2Cards[i].spec.pageSize;
    gMc2Request.pagesPerBlock = gMc2Cards[i].spec.pagesPerBlock;
    gMc2Request.pageCount = gMc2Cards[i].spec.pageCount;
    gMc2Request.unk14 = 0;
    gMc2Request.unk18 = 0;
    gMc2Request.unk1C = 0;
    gMc2Request.block = block;
    size = PACKET_SIZE;
    memset(gMc2Answer, 0, 0x100);
    SyncDCache(gMc2Answer, gMc2Answer + 0xFF);
    gMc2Command = 9;
    while (sceDbcSendData3(gMc2Cards[i].socket, gMc2Command, &size, &gMc2Request, sceMc2SifCallback) != 1);
    return SyncDma(gMc2Cards[i].socket)->result != 0;
}
