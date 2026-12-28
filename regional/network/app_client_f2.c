/* The US and PAL File 2 client for Capcom's application server. It is File 1's client (app_client.c) with more to fetch:
   news, notices, pages, links, the player lists and a move to another server. What it fetches depends on the mode.
   A message is an eight-byte header and its data, big-endian. Text travels encoded, after its length and sum.
   App_Update runs the current state; App_Exchange works through the steps of the conversation. Names are ours. */
#include "common.h"

#define SWAP16(x) ((((x) << 8) & 0xFF00) | (((x) >> 8) & 0xFF))
#define SWAP32(x) \
    ((((x) << 24) & 0xFF000000) | ((((x) << 8) & 0xFF0000) | (((x) >> 24 & 0xFF) | ((x) >> 8 & 0xFF00))))

#define NOTICE_SIZE 0x400
#define TERMS_SIZE 0x800
#define TEXT_SIZE 0x800
#define LINK_SIZE 0x200
#define NEWS_SIZE 0x2000
#define FILE_SIZE 0x8000
#define CHUNK 0x2F2
#define PAGE_CHUNK 0x2D2
#define WAIT 1800
#define NO_LIST 0xFFFF
#ifdef VERSION_F2_PAL
#define SEND_ROOM 0x100
#define TOP_PAGE "06/%02d/TOP_INFOR.HTM" /* the player's language */
#define STATES_CHUNK 12
#define MESSAGE_COUNT 0x49
#else
#define SEND_ROOM 0x80
#define TOP_PAGE "04/TOP_INFOR.HTM"
#define STATES_CHUNK 4
#define MESSAGE_COUNT 0x45
#endif
#define EXTRA_SIZE 0x100

/* What the game wants from the server. */
enum { APP_EVERYTHING, APP_PLAYERS, APP_RECORD, APP_PAGE, APP_PLAYER_LIST, APP_MODE5, APP_FAREWELL, APP_FIRST };

enum { APP_REQUEST = 1, APP_ANSWER = 2, APP_NOTICE = 0x10 };

enum { APP_START, APP_CONNECT, APP_EXCHANGE, APP_CLOSE, APP_FAILED = 7 };

/* The steps of the conversation: most ask for something, and the step after it waits for the answer. */
enum {
    STEP_START, STEP_1, STEP_UNK60, STEP_UNK60_SENT, STEP_LISTS, STEP_LISTS_SENT, STEP_LIST_NAMES,
    STEP_LIST_NAMES_SENT, STEP_LIST, STEP_LIST_SENT, STEP_PLAYERS, STEP_PLAYERS_SENT, STEP_STATES, STEP_STATES_SENT,
    STEP_TIMES, STEP_TIMES_SENT, STEP_NEWS, STEP_NEWS_SENT, STEP_NEWS_PART, STEP_NEWS_PART_SENT, STEP_UNK5C,
    STEP_UNK5C_SENT, STEP_22, STEP_FILE, STEP_FILE_SENT, STEP_NOTICES, STEP_NOTICES_SENT, STEP_NOTICE,
    STEP_NOTICE_SENT, STEP_OPTIONS, STEP_OPTIONS_SENT, STEP_PAGE, STEP_PAGE_SENT, STEP_PAGE_DATA, STEP_PAGE_DATA_SENT,
    STEP_ADDRESSES, STEP_ADDRESSES_SENT,
#ifdef VERSION_F2_PAL
    STEP_EXTRA, STEP_EXTRA_SENT, STEP_EXTRA_PART, STEP_EXTRA_PART_SENT,
#endif
    STEP_TEXTS, STEP_TEXTS_SENT, STEP_TEXT, STEP_TEXT_SENT, STEP_RECORD, STEP_RECORD_SENT, STEP_AGAIN,
    STEP_AGAIN_SENT, STEP_GOODBYE, STEP_46, STEP_GOODBYE_SENT, STEP_TICKET, STEP_TICKET_SENT, STEP_HELLO_SENT,
    STEP_NOTHING, STEP_NOTHING_SENT, STEP_NOTHING2, STEP_NOTHING2_SENT, STEP_TERMS, STEP_TERMS_SENT, STEP_TERMS_PART,
    STEP_TERMS_PART_SENT, STEP_LINKS, STEP_LINKS_SENT, STEP_LINK, STEP_LINK_SENT
};

typedef struct AppHeader {
    u16 size;
    u8 category;
    u8 commandHigh;
    u8 commandLow;
    u8 sequence;
    s8 result;
    u8 unk7;
} AppHeader;

typedef struct AppClient {
    s32 mode;
    char *givenPath;
    char *givenPage;
    s8 state;
    s8 step;
    s8 unkE;
    s8 unkF;
    s16 timer;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u32 address;
    s32 socket;
    u32 sendRoom;
    s32 receiveRoom;
    AppHeader *sendHeader;
    u8 *sendData;
    AppHeader *header;
    u8 *data;
    u32 sendSize;
    u8 haveHeader;
    u8 sequence;
    u16 received;
    u16 position;
    u16 left;
    u8 part;
    u32 fileAt;
    u16 key;
    char fileName[10];
    char fileDate[4];
    u8 unk5C[0x14];
    u32 fileSize;
    u32 unk74;
    u8 unk78[0x24];
    u32 unk9C;
    char *path;
    s32 pathLength;
    u32 unkA8;
    u16 pageChunk;
    u32 pageSize;
    u8 unkB4[0x1C];
    u32 pageAt;
    char *page;
    s32 result;
    s32 error;
    s32 progress;
    char *resultPage;
    u32 resultSize;
} AppClient;

typedef struct AppRecordPlayer {
    char *name;
    u8 unk4;
    u8 unk5;
} AppRecordPlayer;

typedef struct AppRecord {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    char *name;
    u8 unk8;
    u8 unk9;
    u32 unkC;
    u32 unk10;
    AppRecordPlayer players[3];
    u32 values[8];
} AppRecord;

typedef struct AppStatus {
    s16 state;
    s16 unk2;
    s16 unk4;
    u16 waiting;
} AppStatus;

/* A list of texts and how far it has arrived. */
typedef struct AppTexts {
    u16 count;
    u32 sizes[16];
    char *texts[16];
    u32 ids[16];
    u8 number;
    u32 at;
} AppTexts;

typedef struct AppLinks {
    u16 count;
    u32 ids[8];
    u32 sizes[8];
    char *texts[8];
    u8 number;
    u32 at;
} AppLinks;

/* The news stays from one connection to the next, and is fetched again when its title has changed. */
typedef struct AppNews {
    u8 loaded;
    u8 number;
    u32 at;
    u16 count;
    u16 newCount;
    char title[0x20];
    char newTitle[0x20];
    u32 sizes[2];
    char *texts[2];
    u32 unk5C;
    u32 unk60;
    u16 times[8];
} AppNews;

typedef struct AppAddress {
    u32 address;
    u16 port;
    u16 localPort;
} AppAddress;

typedef struct AppFile {
    u8 exists;
    char name[0x10];
    char date[8];
    u32 size;
    u8 *data;
} AppFile;

typedef struct AppMessage {
    u8 kind;
    u32 number;
    char *title;
    char *text;
} AppMessage;

typedef struct AppServer {
    char host[0x40];
    u16 port;
    u8 tries;
    u8 moved;
    u8 stopped;
} AppServer;

typedef struct AppPlayer {
    char name[0x10];
    char unk10[0x10];
    u8 unk20[8];
    char unk28[0x100];
    u16 unk128;
    u16 unk12A;
    u16 state;
    u32 unk130;
} AppPlayer;

typedef struct AppPlayerList {
    char name[0x3F];
    char unk3F[0x10];
    u8 unk4F[8];
    char unk57[0x101];
    u16 count;
    u32 version;
    AppPlayer *players[64];
} AppPlayerList;

/* Up to sixteen lists of players, asked for a few at a time. The players share one buffer of 64 places. */
typedef struct AppPlayers {
    u32 version;
    u32 unk4;
    u32 unk8;
    u16 list;
    u16 firstList;
    u16 at;
    u16 done;
    AppPlayer *buffer;
    u16 asked;
    u16 chunk;
    u8 total;
    u16 lists;
    AppPlayerList entries[16];
} AppPlayers;

typedef struct DeviceStatus {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} DeviceStatus;

int CpInetTcpOpen(AppAddress *address);
int CpInetTcpGetStatus(int socket, AppStatus *status);
int CpInetTcpRecv(int socket, void *data, s16 size);
int CpInetTcpSend(int socket, void *data, s16 size);
int CpInetTcpAbort(int socket);
int CpInetTcpDelete(int *socket);
int Net_FindHost(s8 *step, s16 *timer, u32 *address, char *host);
void DeviceGetOptionalStatus(s16 *a, s16 *b, s16 *c, s16 *d);
void AppScreen_Update(void);
void *memcpy(void *to, const void *from, u32 size);
void *memset(void *to, int value, u32 size);
u32 strlen(const char *text);
char *strncpy(char *to, const char *from, u32 size);
int strncmp(const char *a, const char *b, int size);
int sprintf(char *to, const char *format, ...);
int rand(void);

extern char *gGameHeap;
extern AppClient gAppClient;
extern AppRecord gAppRecord;
extern AppLinks gAppLinks;
extern AppTexts gAppTerms;
extern AppTexts gAppNotices;
extern AppMessage gAppMessage;
extern AppFile gAppFile;
extern char *gAppMessageText;
extern AppPlayers gAppPlayers;
extern AppNews gAppNews;
extern AppServer gAppServer;
extern char *gAppWork;
extern char *gAppTermsWork;
extern char *gAppLinksWork;
extern AppPlayer gAppPlayerBuffer[64];
extern u8 gAppFileBuffer[FILE_SIZE];
extern u16 gAppKnownLists[0x40];
extern char gAppPathBuffer[0x20];
extern char gAppNewsText[2][NEWS_SIZE];
extern u8 gAppReceived[0x310];
extern u8 gAppSent[0x90];
extern AppStatus gAppStatus;
extern int gWebPort;
extern char gWebAddress[0x100];
extern char gSnapAddress[0x100];
extern u8 gAppLanguage;
extern u8 gSessionDropSeconds[4];
extern u8 gSessionReliableInterval[4];
extern u8 gSessionPlainInterval[4];
extern char gAppUserName[];
extern char gAppUserPassword[];
extern u8 gAppHasDisk;
extern u32 gSnapHostAddress;
extern s32 gAppTicketSize;
extern u8 gAppTicket[];

extern char *gAppFirstNoticeTexts[4];
extern s8 gAppFirstNoticeCount;
extern char *gAppFirstTerms[2];
extern char **gAppNoticeTextsIn;
extern s8 *gAppNoticeCountIn;
extern char **gAppTermsIn;
extern u8 gAppCommandHigh[0x50];
extern u8 gAppCommandLow[0x50];
extern u8 gAppDirections[0x50];
extern u8 gAppCategories[0x50];
#ifdef VERSION_F2_PAL
/* The first texts in the player's language. */
extern char **App_FirstNoticeTexts(void);
extern s8 *App_FirstNoticeCount(void);
extern char **App_FirstTerms(void);
extern u32 gAppExtraSize;
extern char gAppExtraText[EXTRA_SIZE];
#endif
extern int (*gAppHandlers[MESSAGE_COUNT])(AppClient *client);
extern char *gAppKey;
extern int (*gAppStates[8])(AppClient *client);
extern char gAppDigits[];

/* Clears everything after an error. */
static inline void App_Fail(AppClient *client, int error) {
    client->error = error;
    client->state = APP_FAILED;
    client->step = 0;
    client->unkE = 0;
    client->unkF = 0;
    client->timer = 0;
    client->unk12 = 0;
    client->unk14 = 0;
    client->unk16 = 0;
}

static inline void App_Restart(AppClient *client) {
    client->state = APP_START;
    client->step = 0;
    client->unkE = 0;
    client->unkF = 0;
    client->timer = 0;
    client->unk12 = 0;
    client->unk14 = 0;
    client->unk16 = 0;
}

static inline void App_NextState(AppClient *client) {
    if (client->state != APP_FAILED) {
        client->state++;
    }
}

static void App_SetProgress(AppClient *client, int progress);

void App_Init(int mode) {
    gAppMessageText = 0;
    memset(&gAppFile, 0, sizeof(gAppFile));
    memset(&gAppMessage, 0, sizeof(gAppMessage));
    memset(&gAppNotices, 0, sizeof(gAppNotices));
    memset(&gAppTerms, 0, sizeof(gAppTerms));
    memset(&gAppLinks, 0, sizeof(gAppLinks));
    memset(&gAppServer, 0, sizeof(gAppServer));
    memset(&gAppClient, 0, sizeof(gAppClient));
    gAppClient.mode = mode;
    gAppClient.sendRoom = SEND_ROOM;
    if ((int)gAppClient.sendRoom > 0xFFFF) {
        gAppClient.sendRoom = 0xFFFF;
    }
    gAppClient.receiveRoom = 0x300;
    gAppClient.sendHeader = (AppHeader *)gAppSent;
    gAppClient.header = (AppHeader *)gAppReceived;
    gAppClient.sendData = (u8 *)gAppClient.sendHeader + sizeof(AppHeader);
    gAppClient.data = (u8 *)gAppClient.header + sizeof(AppHeader);
    gAppClient.sequence = rand();
    gAppClient.part = 1;
    App_SetProgress(&gAppClient, 0);
    strncpy(gAppServer.host, "app01.reo.capcom.sf.yav4.com", 0x3F);
    gAppServer.port = 10127;
}

void App_ForgetNews(void) {
    memset(gAppNews.title, 0, sizeof(gAppNews.title));
    gAppNews.loaded = 0;
    gAppNews.count = 0;
    gAppNews.at = 0;
    gAppNews.number = 0;
}

int App_InitEverything(void) {
    void *heap;
    int i;

    App_Init(APP_EVERYTHING);
    memset(&gAppNews, 0, sizeof(gAppNews));
    memset(&gAppPlayers, 0, sizeof(gAppPlayers));
    heap = (void *)gGameHeap;
    gAppWork = heap;
    gAppTermsWork = (char *)heap + 0x3000;
    gAppLinksWork = (char *)heap + 0x4000;
    memset(gAppWork, 0, 0x3000);
    memset(gAppTermsWork, 0, 0x1000);
    memset(gAppLinksWork, 0, 0x1000);
    gAppFile.data = gAppFileBuffer;
#ifdef VERSION_F2_PAL
    gAppNoticeTextsIn = App_FirstNoticeTexts();
    gAppNoticeCountIn = App_FirstNoticeCount();
    gAppTermsIn = App_FirstTerms();
#else
    gAppNoticeTextsIn = gAppFirstNoticeTexts;
    gAppNoticeCountIn = &gAppFirstNoticeCount;
    gAppTermsIn = gAppFirstTerms;
#endif
    gAppNews.texts[0] = gAppNewsText[0];
    gAppNews.texts[1] = gAppNewsText[1];
    gAppPlayers.buffer = gAppPlayerBuffer;
    gAppNotices.count = *gAppNoticeCountIn;
    for (i = 0; i < *gAppNoticeCountIn; i++) {
        gAppNotices.texts[i] = gAppNoticeTextsIn[i];
        gAppNotices.sizes[i] = strlen(gAppNotices.texts[i]);
    }
    gAppTerms.count = 1;
    gAppTerms.texts[0] = gAppTermsIn[0];
    gAppTerms.sizes[0] = strlen(gAppTerms.texts[0]);
    strncpy(gWebAddress, "http://stage6.sega.com/mhweb/index.jsp?DNAS=", 0x100);
    gWebPort = 100;
    strncpy(gSnapAddress, "snap01.capcom.client.sf.yav4.com", 0x100);
    return 0;
}

int App_InitFirst(void) {
    void *heap;
    App_Init(APP_FIRST);
    memset(&gAppNews, 0, sizeof(gAppNews));
    memset(&gAppPlayers, 0, sizeof(gAppPlayers));
    heap = (void *)gGameHeap;
    gAppWork = heap;
    gAppLinksWork = (char *)heap + 0x3000;
    memset(gAppWork, 0, 0x3000);
    memset(gAppLinksWork, 0, 0x1000);
    gAppFile.data = gAppFileBuffer;
    gAppNews.texts[0] = gAppNewsText[0];
    gAppNews.texts[1] = gAppNewsText[1];
    gAppPlayers.buffer = gAppPlayerBuffer;
    return 0;
}

int App_InitPlayers(void) {
    App_Init(APP_PLAYERS);
    gAppWork = gGameHeap;
    memset(gAppWork, 0, 0x3000);
    memset(gAppKnownLists, 0xFF, sizeof(gAppKnownLists));
    App_ForgetNews();
    return 0;
}

int App_InitPage(char *path, char *page) {
    App_Init(APP_PAGE);
    gAppClient.givenPath = path;
    gAppClient.givenPage = page;
    return 0;
}

int App_InitMode5(void) {
    App_Init(APP_MODE5);
    return 0;
}

int App_InitFarewell(void) {
    App_Init(APP_FAREWELL);
    return 0;
}

int App_InitRecord(AppRecord *record) {
    App_Init(APP_RECORD);
    memcpy(&gAppRecord, record, sizeof(gAppRecord));
    return 0;
}

/* Runs the current state and copies out the result, the error, the progress and the page. */
int App_Update(s32 *status) {
    int result;

    AppScreen_Update();
    result = gAppStates[gAppClient.state](&gAppClient);
    memcpy(status, &gAppClient.result, 0x14);
    return result;
}

int App_Exit(void) {
    memset(&gAppClient, 0, sizeof(gAppClient));
    return 0;
}

/* The progress only grows. It stands still once the server has sent the client to another one. */
static void App_SetProgress(AppClient *client, int progress) {
    if (gAppServer.moved == 0) {
        if (progress > client->progress) {
            client->progress = progress;
        }
    }
}

static void App_StepProgress(AppClient *client, int limit, int step) {
    if (gAppServer.moved == 0) {
        if (limit > client->progress + step) {
            client->progress = client->progress + step;
        } else if (limit > client->progress) {
            client->progress = limit;
        }
    }
}

/* Decodes base 64. Returns the number of bytes, -1 when they fill the buffer. */
int App_DecodeKey(u8 *text, u8 *out, int size, int room) {
    int bits = 0;
    int count = 0;
    int made = 0;

    while (size > 0) {
        if (*text != '=') {
            u32 value = *text;
            if (value >= 'A' && value <= 'Z') {
                value -= 'A';
            } else if (value >= 'a' && value <= 'z') {
                value -= 'a' - 26;
            } else if (value >= '0' && value <= '9') {
                value += 4;
            } else if (value == '+') {
                value = 62;
            } else if (value == '/') {
                value = 63;
            } else {
                value = -1;
            }
            bits = (bits << 6) | value;
            count += 6;
        }
        text++;
        size--;
        if (count >= 8) {
            *out = (u32)bits >> (count - 8);
            room--;
            count -= 8;
            made++;
            out++;
            if (room <= 0) {
                return -1;
            }
        }
    }
    return made;
}

/* Encodes base 64. Returns the number of digits. */
int App_EncodeKey(u8 *in, char *out, int size, int room) {
    int made = 0;
    u32 word;
    int bits;
    int shift;

    while (size > 0) {
        bits = 0;
        word = *in << 16;
        in++;
        size--;
        bits += 8;
        if (size > 0) {
            word |= *in << 8;
            in++;
            size--;
            bits += 8;
            if (size > 0) {
                bits += 8;
                size--;
                word |= *in;
                in++;
            }
        }
        for (shift = 18; shift >= 0; shift -= 6) {
            if (bits > 0) {
                *out = gAppDigits[(word >> shift) & 0x3F];
            } else {
                *out = '=';
            }
            room--;
            bits -= 6;
            out++;
            made++;
            if (room <= 0) {
                break;
            }
        }
        if (room <= 0) {
            break;
        }
    }
    return made;
}

/* Encodes size bytes and returns the sum of the plain ones. */
int App_Encode(u8 *out, u8 *in, int sequence, int size, int key) {
    u8 text[16];
    int i;
    int number;
    int sum = 0;

    if (out == 0 || in == 0) {
        return -1;
    }
    memset(text, 0, sizeof(text));
    App_DecodeKey((u8 *)gAppKey, text, strlen(gAppKey), sizeof(text));
    number = sequence & 0xFF;
    for (i = 0; i < size; i++) {
        u8 value = *in;
        *out++ = value ^ text[i & 7] ^ (key + (number + i));
        sum += value;
        in++;
    }
    sum += number + (number << 8);
    return sum & 0x7FFF;
}

/* Decodes size bytes where they are and returns the sum of the plain ones. */
int App_Decode(u8 *data, int sequence, int size, int key) {
    u8 text[16];
    int i;
    int number;
    int sum = 0;

    if (data == 0) {
        return -1;
    }
    memset(text, 0, sizeof(text));
    App_DecodeKey((u8 *)gAppKey, text, strlen(gAppKey), sizeof(text));
    number = sequence & 0xFF;
    for (i = 0; i < size; i++) {
        *data = text[i & 7] ^ (*data ^ (key + (number + i)));
        sum += *data;
        data++;
    }
    sum += number + (number << 8);
    return sum & 0x7FFF;
}

/* match: it returns nothing; the callers use what CpInetTcpSend left in the return register. */
int App_AfterSend(AppClient *client) {
}

int App_Open(u32 host, u16 port) {
    AppAddress address;

    address.address = host;
    address.port = port;
    address.localPort = 0;
    return CpInetTcpOpen(&address);
}

/* Reads what has arrived. Returns 1 for a whole message, 0 while more is to come, -1 for an error. */
int App_Receive(AppClient *client) {
    int size;
    u16 got;

    if (CpInetTcpGetStatus(client->socket, &gAppStatus) < 0) {
        return -1;
    }
    if (gAppStatus.state != 4) {
        return -1;
    }
    if (client->haveHeader == 0 && gAppStatus.waiting >= sizeof(AppHeader)) {
        if (CpInetTcpRecv(client->socket, client->header, 8) != 8) {
            return -1;
        }
        client->left = SWAP16(client->header->size);
        if (client->left == 0) {
            return 1;
        }
        client->haveHeader = 1;
        client->received = 0;
        client->position = 0;
        client->part = 1;
        gAppStatus.waiting -= 8;
    }
    if (client->haveHeader) {
        if (client->part > 1) {
            client->received = 0;
        }
        size = client->left - client->received;
        if (size > gAppStatus.waiting) {
            size = gAppStatus.waiting;
        }
        if (size > client->receiveRoom - client->received) {
            size = client->receiveRoom - client->received;
        }
        if (0 < size) {
            size = CpInetTcpRecv(client->socket, client->data, size);
            if (size < 0) {
                return -1;
            }
            got = size;
            client->received += got;
            if (client->left == client->received) {
                client->left = 0;
                client->position = 0;
                client->haveHeader = 0;
                return 1;
            }
            if (client->received == client->receiveRoom) {
                client->left -= (u16)client->receiveRoom;
                client->position = 0;
                return ++client->part;
            }
        }
    }
    return 0;
}

int App_Read8(AppClient *client) {
    u8 value;

    memcpy(&value, client->data + client->position, 1);
    client->position += 1;
    return value;
}

u16 App_Read16(AppClient *client) {
    u16 value;
    u16 raw;

    memcpy(&value, client->data + client->position, 2);
    raw = value;
    client->position += 2;
    return SWAP16(raw);
}

u32 App_Read32(AppClient *client) {
    u32 value;
    u32 raw;

    memcpy(&value, client->data + client->position, 4);
    raw = value;
    client->position += 4;
    return SWAP32(raw);
}

/* Reads an encoded text into size bytes. Returns its length, or a negative number.
   Not matched yet: the length and the sum are in each other's registers. */
int App_ReadText(AppClient *client, void *out, u32 size) {
    int length;
    int sum;
    u8 *data;

    sum = App_Read16(client);
    length = sum - 2;
    sum = App_Read16(client);
    data = client->data + client->position;
    if (length < 0) {
        return -1;
    }
    length = (u16)length;
    if (size < (u16)length) {
        return -2;
    }
    if (0 < (u16)length) {
        memcpy(out, data, (u16)length);
    }
    if (0 < (int)(size - length)) {
        memset((u8 *)out + (u16)length, 0, size - length);
    }
    if (sum != App_Decode(out, client->header->sequence, (u16)length, client->key)) {
        return -3;
    }
    client->position = client->position + length;
    return (u16)length;
}

/* Starts a message. An answer to command 0 repeats the request's command and number. */
u8 *App_StartMessage(AppClient *client, u16 command, u8 category, u8 result) {
    AppHeader *header = client->sendHeader;
    AppHeader *request = client->header;

    memset(header, 0, sizeof(AppHeader));
    header->category = category;
    if (command == 0) {
        header->commandHigh = request->commandHigh;
        header->commandLow = request->commandLow;
    } else {
        header->commandHigh = gAppCommandHigh[command];
        header->commandLow = gAppCommandLow[command];
    }
    switch (category) {
        case APP_REQUEST:
        case APP_NOTICE:
            header->sequence = client->sequence++;
            break;
        case APP_ANSWER:
            header->sequence = request->sequence;
            break;
    }
    header->result = result;
    header->unk7 = 0xFF;
    client->sendSize = 0;
    return client->sendData;
}

u8 *App_Write8(AppClient *client, u8 number) {
    u8 *at = client->sendData + client->sendSize;
    u8 value = number;

    if (client->sendSize + 1 <= client->sendRoom) {
        memcpy(at, &value, 1);
        client->sendSize += 1;
    }
    return at;
}

u8 *App_Write16(AppClient *client, u16 number) {
    u8 *at = client->sendData + client->sendSize;
    u16 value = SWAP16(number);

    if (client->sendSize + 2 <= client->sendRoom) {
        memcpy(at, &value, 2);
        client->sendSize += 2;
    }
    return at;
}

u8 *App_Write32(AppClient *client, u32 number) {
    u8 *at = client->sendData + client->sendSize;
    u32 value = SWAP32(number);

    if (client->sendSize + 4 <= client->sendRoom) {
        memcpy(at, &value, 4);
        client->sendSize += 4;
    }
    return at;
}

u8 *App_WriteText(AppClient *client, void *text, int size) {
    u8 *at = client->sendData + client->sendSize;
    u8 *sumAt;
    u16 sum;

    if (client->sendSize + size <= client->sendRoom) {
        App_Write16(client, size + 2);
        sumAt = App_Write16(client, 0);
        sum = App_Encode(client->sendData + client->sendSize, text, client->sendHeader->sequence, size, client->key);
        client->sendSize += size;
        sum = SWAP16(sum);
        memcpy(sumAt, &sum, 2);
    }
    return at;
}

void App_WriteString(AppClient *client, char *text) {
    App_WriteText(client, text, strlen(text));
}

static inline int App_Send(AppClient *client) {
    client->sendHeader->size = SWAP16((u16)client->sendSize);
    CpInetTcpSend(client->socket, client->sendHeader, client->sendSize + sizeof(AppHeader));
    return App_AfterSend(client);
}

/* The server asks whether the client is still there. */
int App_AnswerPing(AppClient *client) {
    int result;

    App_SetProgress(client, 14);
    App_StartMessage(client, 0, APP_ANSWER, 0);
    result = App_Send(client);
    return result < -1 ? result : 0;
}

/* The server asks who the client is, and gives the key for the texts. */
int App_AnswerHello(AppClient *client) {
    char *name = gAppUserName;
    char *password = gAppUserPassword;
    u8 info[4] = { 0 };
    DeviceStatus status = { 0 };
#ifdef VERSION_F2_PAL
    u8 language = gAppLanguage;
#endif
    int result;

    DeviceGetOptionalStatus(&status.unk0, &status.unk2, &status.unk4, &status.unk6);
    if (gAppHasDisk) {
        status.unk4 |= 4;
    }
    info[0] = status.unk4;
    client->key = App_Read16(client);
    App_StartMessage(client, 0, APP_ANSWER, 0);
    App_WriteString(client, name);
#ifdef VERSION_F2_PAL
    App_Write8(client, 6);
    App_Write8(client, language | 0x10);
#else
    App_Write8(client, 4);
    App_Write8(client, 1);
#endif
    App_WriteString(client, password);
    App_Write8(client, info[0]);
    App_Write8(client, info[1]);
    App_Write8(client, info[2]);
    App_Write8(client, info[3]);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_HELLO_SENT;
    return 0;
}

int App_RequestUnk60(AppClient *client) {
    int result;

    App_StartMessage(client, 0x18, APP_REQUEST, 0);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_UNK60_SENT;
    return 0;
}

int App_OnUnk60(AppClient *client) {
    if (client->header->result == -1) {
        gAppNews.unk60 = 0;
    } else {
        gAppNews.unk60 = App_Read32(client);
    }
    client->step = STEP_NEWS;
    return 0;
}

int App_RequestTimes(AppClient *client) {
    int result;

    App_StartMessage(client, 0x1a, APP_REQUEST, 0);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_TIMES_SENT;
    return 0;
}

/* The defaults are in frames. */
int App_OnTimes(AppClient *client) {
    if (client->header->result == -1) {
        gAppNews.times[0] = 20;
        gAppNews.times[1] = 300;
        gAppNews.times[2] = 300;
        gAppNews.times[3] = 5400;
        gAppNews.times[4] = 1800;
        gAppNews.times[5] = 1800;
        gAppNews.times[6] = 1800;
        gAppNews.times[7] = 1800;
    } else {
        gAppNews.times[0] = App_Read16(client);
        gAppNews.times[1] = App_Read16(client);
        gAppNews.times[2] = App_Read16(client);
        gAppNews.times[3] = App_Read16(client);
        gAppNews.times[4] = App_Read16(client);
        gAppNews.times[5] = App_Read16(client);
        gAppNews.times[6] = App_Read16(client);
        gAppNews.times[7] = App_Read16(client);
    }
    client->step = STEP_LISTS;
    return 0;
}

int App_RequestUnk5C(AppClient *client) {
    int result;

    App_StartMessage(client, 0x16, APP_REQUEST, 0);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_UNK5C_SENT;
    return 0;
}

int App_OnUnk5C(AppClient *client) {
    if (client->header->result == -1) {
        gAppNews.unk5C = 0;
    } else {
        gAppNews.unk5C = App_Read32(client);
    }
    switch (client->mode) {
        case APP_RECORD:
            client->step = STEP_RECORD;
            break;
        case APP_PLAYERS:
        case APP_EVERYTHING:
        case APP_FIRST:
            client->step = STEP_TIMES;
            break;
        default:
            client->step = STEP_GOODBYE;
            break;
    }
    return 0;
}

int App_OnNothing(AppClient *client) {
    return 0;
}

int App_RequestOptions(AppClient *client) {
    int result;

    App_StartMessage(client, 0xf, APP_REQUEST, 0);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_OPTIONS_SENT;
    return 0;
}

int App_OnOptions(AppClient *client) {
    u32 value;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    if (client->mode == APP_EVERYTHING || client->mode == APP_FIRST) {
        value = App_Read32(client);
        if (value != 0) {
            memcpy(gSessionDropSeconds, &value, 4);
        }
        value = App_Read32(client);
        if (value != 0) {
            memcpy(gSessionReliableInterval, &value, 4);
        }
        value = App_Read32(client);
        if (value != 0) {
            memcpy(gSessionPlainInterval, &value, 4);
        }
        App_Read32(client);
        App_Read32(client);
        App_Read32(client);
        App_Read32(client);
        App_Read32(client);
        App_Read32(client);
        App_Read32(client);
        App_Read32(client);
        App_Read32(client);
        App_Read32(client);
        App_Read32(client);
        App_Read32(client);
        App_Read32(client);
        value = App_Read32(client);
    }
    client->step = STEP_PAGE;
    return 0;
}

int App_RequestNews(AppClient *client) {
    int result;

    App_StartMessage(client, 0x12, APP_REQUEST, 0);
    App_WriteString(client, gAppNews.title);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_NEWS_SENT;
    return 0;
}

int App_OnNews(AppClient *client) {
    u16 i;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        App_ForgetNews();
        return 0;
    }
    switch ((u8)App_Read8(client)) {
        case 0:
            App_ForgetNews();
            App_Fail(client, -1);
            return 0;
        case 1:
            memset(gAppNews.newTitle, 0, sizeof(gAppNews.newTitle));
            if (App_ReadText(client, gAppNews.newTitle, 0x1F) < 0) {
                App_ForgetNews();
                App_Fail(client, -1);
                return 0;
            }
            if (strncmp(gAppNews.title, gAppNews.newTitle, 0x1F) == 0) {
                client->step = STEP_UNK5C;
            } else {
                gAppNews.newCount = App_Read16(client);
                if (gAppNews.newCount <= 0) {
                    App_ForgetNews();
                    App_Fail(client, -1);
                    return 0;
                }
                if (gAppNews.newCount > 2) {
                    gAppNews.newCount = 2;
                }
                if (gAppNews.sizes[0] != 0) {
                    memcpy(gAppNews.texts[1], gAppNews.texts[0], gAppNews.sizes[0]);
                }
                gAppNews.sizes[1] = gAppNews.sizes[0];
                for (i = 0; i < gAppNews.newCount; i++) {
                    gAppNews.sizes[i] = App_Read32(client);
                    if (gAppNews.sizes[i] > NEWS_SIZE) {
                        App_ForgetNews();
                        App_Fail(client, -1);
                        return 0;
                    }
                }
                App_ForgetNews();
                client->step = STEP_NEWS_PART;
            }
            client->fileAt = 0;
            gAppNews.at = 0;
            gAppNews.number = 0;
            break;
        case 2:
            client->step = STEP_UNK5C;
            break;
        default:
            App_ForgetNews();
            App_Fail(client, -1);
            break;
    }
    return 0;
}

int App_RequestNewsPart(AppClient *client) {
    int result;

    App_StartMessage(client, 0x14, APP_REQUEST, 0);
    App_Write16(client, gAppNews.number);
    App_Write32(client, gAppNews.at);
    App_Write16(client, CHUNK);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_NEWS_PART_SENT;
    return 0;
}

int App_OnNewsPart(AppClient *client) {
    u16 number;
    u16 size;
    u32 at;
    u32 end;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        App_ForgetNews();
        return 0;
    }
    number = App_Read16(client);
    if (number != gAppNews.number) {
        App_ForgetNews();
        App_Fail(client, -1);
        return 0;
    }
    at = App_Read32(client);
    if (at != gAppNews.at) {
        App_ForgetNews();
        App_Fail(client, -1);
        return 0;
    }
    size = CHUNK;
    end = at + CHUNK;
    if (end >= gAppNews.sizes[number]) {
        size = gAppNews.sizes[number] - at;
        gAppNews.at = 0;
        gAppNews.number++;
        if (gAppNews.number >= gAppNews.newCount) {
            gAppNews.count = gAppNews.newCount;
            gAppNews.loaded = 1;
            strncpy(gAppNews.title, gAppNews.newTitle, sizeof(gAppNews.title));
            client->step = STEP_UNK5C;
        } else {
            client->step = STEP_NEWS_PART;
        }
    } else {
        gAppNews.at = end;
        client->step = STEP_NEWS_PART;
    }
    if (gAppNews.sizes[number] != 0) {
        if (App_ReadText(client, gAppNews.texts[number] + at, size) < 0) {
            App_ForgetNews();
            App_Fail(client, -1);
            return 0;
        }
    }
    return 0;
}

int App_RequestNotices(AppClient *client) {
    int result;

    App_StartMessage(client, 0x39, APP_REQUEST, 0);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_NOTICES_SENT;
    return 0;
}

int App_OnNotices(AppClient *client) {
    u16 count;
    int i;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    count = App_Read16(client);
    if (count != 0) {
        if (count > 8) {
            count = 8;
        }
        gAppNotices.count = count;
        for (i = 0; i < count; i++) {
            gAppNotices.texts[i] = gAppWork + i * NOTICE_SIZE + 0x1000;
            gAppNotices.sizes[i] = App_Read32(client);
            if (gAppNotices.sizes[i] > NOTICE_SIZE) {
                App_Fail(client, -1);
                return 0;
            }
        }
        gAppNotices.at = 0;
        gAppNotices.number = 0;
        client->step = STEP_NOTICE;
    } else {
        client->step = STEP_TERMS;
    }
    return 0;
}

int App_RequestNotice(AppClient *client) {
    int result;

    App_StartMessage(client, 0x3b, APP_REQUEST, 0);
    App_Write16(client, gAppNotices.number);
    App_Write32(client, gAppNotices.at);
    App_Write16(client, CHUNK);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_NOTICE_SENT;
    return 0;
}

int App_OnNotice(AppClient *client) {
    u16 number;
    u16 size;
    u32 at;
    u32 end;
    int index;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    number = App_Read16(client);
    if (number != gAppNotices.number) {
        App_Fail(client, -1);
        return 0;
    }
    at = App_Read32(client);
    if (at != gAppNotices.at) {
        App_Fail(client, -1);
        return 0;
    }
    client->step = STEP_NOTICE;
    index = number;
    size = CHUNK;
    end = at + CHUNK;
    if (end >= gAppNotices.sizes[index] || end >= NOTICE_SIZE) {
        size = gAppNotices.sizes[index] - at;
        gAppNotices.at = 0;
        gAppNotices.number++;
        if (gAppNotices.number >= gAppNotices.count || gAppNotices.number >= 8) {
            gAppNotices.number = 0;
            gAppNotices.at = 0;
            client->step = STEP_TERMS;
        }
    } else {
        gAppNotices.at = end;
    }
    if (gAppNotices.sizes[index] != 0) {
        if (App_ReadText(client, gAppWork + index * NOTICE_SIZE + at + 0x1000, size) < 0) {
            App_Fail(client, -1);
            return 0;
        }
    }
    return 0;
}

int App_RequestTerms(AppClient *client) {
    int result;

    App_StartMessage(client, 0x3d, APP_REQUEST, 0);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_TERMS_SENT;
    return 0;
}

int App_OnTerms(AppClient *client) {
    u16 count;
    int i;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    count = App_Read16(client);
    if (count > 2) {
        count = 2;
    }
    if (count == 0) {
        client->step = STEP_LINKS;
    } else {
        gAppTerms.count = count;
        for (i = 0; i < count; i++) {
            gAppTerms.texts[i] = gAppTermsWork + i * TERMS_SIZE;
            gAppTerms.sizes[i] = App_Read32(client);
        }
        gAppTerms.at = 0;
        gAppTerms.number = 0;
        client->step = STEP_TERMS_PART;
    }
    return 0;
}

int App_RequestTermsPart(AppClient *client) {
    int result;

    App_StartMessage(client, 0x3f, APP_REQUEST, 0);
    App_Write16(client, gAppTerms.number);
    App_Write32(client, gAppTerms.at);
    App_Write16(client, CHUNK);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_TERMS_PART_SENT;
    return 0;
}

int App_OnTermsPart(AppClient *client) {
    u16 number;
    u16 size;
    u32 at;
    u32 end;
    int index;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    number = App_Read16(client);
    if (number != gAppTerms.number) {
        App_Fail(client, -1);
        return 0;
    }
    at = App_Read32(client);
    if (at != gAppTerms.at) {
        App_Fail(client, -1);
        return 0;
    }
    client->step = STEP_TERMS_PART;
    index = number;
    size = CHUNK;
    end = at + CHUNK;
    if (end >= gAppTerms.sizes[index] || end >= TERMS_SIZE) {
        size = gAppTerms.sizes[index] - at;
        gAppTerms.at = 0;
        gAppTerms.number++;
        if (gAppTerms.number >= gAppTerms.count || gAppTerms.number >= 2) {
            gAppTerms.number = 0;
            gAppTerms.at = 0;
            client->step = STEP_LINKS;
        }
    } else {
        gAppTerms.at = end;
    }
    if (gAppTerms.sizes[index] != 0) {
        if (App_ReadText(client, gAppTermsWork + index * TERMS_SIZE + at, CHUNK) < 0) {
            App_Fail(client, -1);
            return 0;
        }
    }
    return 0;
}

int App_RequestPage(AppClient *client) {
    int result;

    client->unk9C = 0;
    if (client->givenPath == 0) {
        sprintf(gAppPathBuffer, TOP_PAGE, gAppLanguage);
        client->path = gAppPathBuffer;
    } else {
        client->path = client->givenPath;
    }
    if (client->givenPage == 0) {
        client->page = gAppWork;
    } else {
        client->page = client->givenPage;
    }
    client->pathLength = strlen(client->path);
    client->resultPage = client->page;
    client->resultSize = 0;
    App_StartMessage(client, 0x26, APP_REQUEST, 0);
    App_Write32(client, client->unk9C);
    App_WriteString(client, client->path);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_PAGE_SENT;
    return 0;
}

int App_OnPageInfo(AppClient *client) {
    char path[0x20];
    int answer;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    answer = (u8)App_Read8(client);
    if (answer == 0) {
        client->step = STEP_GOODBYE;
        return -62;
    }
    if (answer == 1) {
        client->unkA8 = App_Read32(client);
        if (App_ReadText(client, path, client->pathLength) < 0) {
            App_Fail(client, -1);
            return 0;
        }
        if (strncmp(path, client->path, client->pathLength) != 0) {
            return -61;
        }
        client->pageSize = App_Read32(client);
        if (client->pageSize == 0) {
            if (client->mode == APP_PAGE) {
                client->step = STEP_GOODBYE;
            } else if (client->mode == APP_EVERYTHING) {
                client->step = STEP_NOTICES;
            } else {
                client->step = STEP_LINKS;
            }
        } else {
            client->pageAt = 0;
            client->pageChunk = PAGE_CHUNK;
            client->step = STEP_PAGE_DATA;
        }
    } else {
        App_Fail(client, -1);
        return 0;
    }
    return 0;
}

int App_RequestPageData(AppClient *client) {
    int result;

    App_StartMessage(client, 0x2b, APP_REQUEST, 0);
    App_WriteString(client, client->path);
    App_Write32(client, client->pageAt);
    App_Write16(client, client->pageChunk);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_PAGE_DATA_SENT;
    return 0;
}

int App_OnPageData(AppClient *client) {
    char path[0x20];
    u32 end;
    u32 at;
    int last = 0;
    u32 room;
    char *out;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    if (App_ReadText(client, path, client->pathLength) < 0) {
        App_Fail(client, -1);
        return 0;
    }
    if (strncmp(path, client->path, client->pathLength) != 0) {
        return -61;
    }
    at = App_Read32(client);
    if (client->pageAt != at) {
        return -60;
    }
    out = client->page + at;
    end = at + client->pageChunk;
    room = client->mode == APP_PAGE ? 0x8000 : 0x1000;
    if (end >= client->pageSize) {
        client->pageChunk = client->pageSize - at;
        last = 1;
    } else if (end >= room) {
        client->pageChunk = room - at;
        last = 1;
    } else {
        client->step = STEP_PAGE_DATA;
    }
    if (App_ReadText(client, out, client->pageChunk) < 0) {
        App_Fail(client, -1);
        return 0;
    }
    if (last) {
        client->resultSize = at + client->pageChunk;
        if (client->mode == APP_PAGE) {
            client->step = STEP_GOODBYE;
        } else if (client->mode == APP_EVERYTHING) {
            client->step = STEP_NOTICES;
        } else {
            client->step = STEP_LINKS;
        }
    }
    client->pageAt = end;
    return 0;
}

int App_RequestTexts(AppClient *client) {
    int result;

    App_StartMessage(client, 0x2d, APP_REQUEST, 0);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_TEXTS_SENT;
    return 0;
}

int App_OnTexts(AppClient *client) {
    u16 count;
    u8 i;
    int k;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    count = App_Read16(client);
    if (count > 8) {
        count = 8;
    }
    gAppNotices.count = count;
    if (count == 0) {
        client->step = STEP_UNK60;
    } else {
        for (i = 0; i < count; i++) {
            k = i;
            gAppNotices.texts[k] = gAppWork + k * TEXT_SIZE + 0x1000;
            gAppNotices.ids[k] = App_Read32(client);
            gAppNotices.sizes[k] = App_Read32(client);
        }
        gAppNotices.at = 0;
        gAppNotices.number = 0;
        client->step = STEP_TEXT;
    }
    return 0;
}

int App_RequestText(AppClient *client) {
    int result;

    App_StartMessage(client, 0x2f, APP_REQUEST, 0);
    App_Write32(client, gAppNotices.ids[gAppNotices.number]);
    App_Write32(client, gAppNotices.at);
    App_Write16(client, PAGE_CHUNK);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_TEXT_SENT;
    return 0;
}

int App_OnText(AppClient *client) {
    int size;
    u32 id;
    u32 at;
    int number;
    u32 end;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    id = App_Read32(client);
    number = gAppNotices.number;
    if (id == gAppNotices.ids[number]) {
        at = App_Read32(client);
        size = App_Read16(client);
        end = at + size;
        if (end >= gAppNotices.sizes[number] || end >= 0x1000) {
            gAppNotices.at = 0;
            gAppNotices.number++;
            if (gAppNotices.number >= gAppNotices.count || gAppNotices.number >= 8) {
                if (client->mode == APP_PAGE) {
                    client->step = STEP_GOODBYE;
                } else {
                    client->step = STEP_UNK60;
                }
            } else {
                client->step = STEP_TEXT;
            }
        } else {
            gAppNotices.at = end;
            client->step = STEP_TEXT;
        }
        if (App_ReadText(client, gAppWork + number * TEXT_SIZE + at + 0x1000, size) < 0) {
            App_Fail(client, -1);
            return 0;
        }
    } else {
        App_Fail(client, -1);
        return 0;
    }
    return 0;
}

int App_RequestLinks(AppClient *client) {
    int result;

    App_StartMessage(client, 0x31, APP_REQUEST, 0);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_LINKS_SENT;
    return 0;
}

int App_OnLinks(AppClient *client) {
    u16 count;
    u8 i;
    int k;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    count = App_Read16(client);
    if (count > 8) {
        count = 8;
    }
    gAppLinks.count = count;
    if (count == 0) {
        client->step = STEP_GOODBYE;
    } else {
        for (i = 0; i < count; i++) {
            k = i;
            gAppLinks.texts[k] = gAppLinksWork + k * LINK_SIZE;
            gAppLinks.ids[k] = App_Read32(client);
            gAppLinks.sizes[k] = App_Read32(client);
        }
        gAppLinks.at = 0;
        gAppLinks.number = 0;
        client->step = STEP_LINK;
    }
    return 0;
}

int App_RequestLink(AppClient *client) {
    int result;

    App_StartMessage(client, 0x33, APP_REQUEST, 0);
    App_Write32(client, gAppLinks.ids[gAppLinks.number]);
    App_Write32(client, gAppLinks.at);
    App_Write16(client, PAGE_CHUNK);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_LINK_SENT;
    return 0;
}

int App_OnLink(AppClient *client) {
    u32 id;
    u32 at;
    int number;
    int size;
    u32 end;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    id = App_Read32(client);
    number = gAppLinks.number;
    if (id != gAppLinks.ids[number]) {
        App_Fail(client, -1);
        return 0;
    }
    at = App_Read32(client);
    size = App_Read16(client);
    end = at + size;
    if (end >= gAppLinks.sizes[number] || end >= LINK_SIZE) {
        gAppLinks.at = 0;
        gAppLinks.number++;
        if (gAppLinks.number >= gAppLinks.count || gAppLinks.number >= 8) {
            client->step = STEP_GOODBYE;
        } else {
            client->step = STEP_LINK;
        }
    } else {
        gAppLinks.at = end;
        client->step = STEP_LINK;
    }
    if (App_ReadText(client, gAppLinksWork + number * LINK_SIZE + at, size) < 0) {
        App_Fail(client, -1);
        return 0;
    }
    return 0;
}

int App_OnNothing2(AppClient *client) {
    return 0;
}

int App_RequestAddresses(AppClient *client) {
    int result;

    App_StartMessage(client, 0x28, APP_REQUEST, 0);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_ADDRESSES_SENT;
    return 0;
}

/* The addresses of the web pages and of the lobby's server. */
int App_OnAddresses(AppClient *client) {
    char text[0x400];
    int port;
    int length;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    if (client->mode == APP_EVERYTHING || client->mode == APP_FIRST) {
        port = App_Read16(client);
        if (port != 0) {
            gWebPort = port;
        }
        length = App_ReadText(client, text, 0xFF);
        if (length < 0) {
            App_Fail(client, -1);
            return 0;
        }
        if (length != 0) {
            strncpy(gWebAddress, text, 0x100);
        }
        length = App_ReadText(client, text, 0xFF);
        if (length < 0) {
            App_Fail(client, -1);
            return 0;
        }
        if (length != 0) {
            strncpy(gSnapAddress, text, 0x100);
        }
    }
#ifdef VERSION_F2_PAL
    client->step = STEP_EXTRA;
#else
    client->step = STEP_OPTIONS;
#endif
    return 0;
}

#ifdef VERSION_F2_PAL
/* A text of up to 255 bytes that only the PAL disc asks for. What it is for is not known. */
int App_RequestExtra(AppClient *client) {
    int result;

    App_StartMessage(client, 0x45, APP_REQUEST, 0);
    App_Write8(client, 1);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_EXTRA_SENT;
    return 0;
}

int App_OnExtra(AppClient *client) {
    u32 size;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    if ((u8)App_Read8(client) != 1) {
        App_Fail(client, -1);
        return 0;
    }
    size = App_Read32(client);
    if (size >= EXTRA_SIZE) {
        App_Fail(client, -1);
        return 0;
    }
    if (size == 0) {
        gAppExtraSize = 0;
        client->step = STEP_OPTIONS;
    } else {
        gAppExtraSize = size;
        memset(gAppExtraText, 0, EXTRA_SIZE);
        client->fileAt = 0;
        client->step = STEP_EXTRA_PART;
    }
    return 0;
}

int App_RequestExtraPart(AppClient *client) {
    int result;
    int size;

    App_StartMessage(client, 0x47, APP_REQUEST, 0);
    App_Write8(client, 1);
    App_Write32(client, client->fileAt);
    size = gAppExtraSize;
    App_Write16(client, size - client->fileAt);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_EXTRA_PART_SENT;
    return 0;
}

int App_OnExtraPart(AppClient *client) {
    int size;
    u32 end;
    u32 at;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    if ((u8)App_Read8(client) != 1) {
        App_Fail(client, -1);
        return 0;
    }
    at = App_Read32(client);
    size = App_Read16(client);
    end = at + size;
    if (end >= gAppExtraSize || end >= EXTRA_SIZE) {
        client->step = STEP_OPTIONS;
    } else {
        client->fileAt = end;
        client->step = STEP_EXTRA_PART;
    }
    if (App_ReadText(client, gAppExtraText + at, size) < 0) {
        App_Fail(client, -1);
        return 0;
    }
    return 0;
}
#endif

int App_RequestLists(AppClient *client) {
    int result;

    gAppPlayers.at = 0;
    App_StartMessage(client, 0x1c, APP_REQUEST, 0);
    if (client->mode == APP_PLAYERS) {
        gAppPlayers.version = 0;
    }
    App_Write32(client, gAppPlayers.version);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_LISTS_SENT;
    return 0;
}

/* 1: the lists have changed. 0: they are the ones the client has. */
int App_OnLists(AppClient *client) {
    int changed;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    changed = (u8)App_Read8(client);
    if (changed == 1) {
        gAppPlayers.unk4 = App_Read32(client);
        gAppPlayers.version = App_Read32(client);
        client->step = STEP_LIST_NAMES;
        gAppPlayers.chunk = 8;
        gAppPlayers.asked = 0;
        gAppPlayers.done = 0;
        gAppPlayers.at = 0;
        gAppPlayers.list = 0;
    } else if (changed == 0) {
        if (client->mode == APP_MODE5) {
            gAppPlayers.asked = 0;
            gAppPlayers.done = 0;
            gAppPlayers.at = 0;
            gAppPlayers.list = 0;
            client->step = STEP_STATES;
        } else {
            gAppPlayers.asked = 0;
            gAppPlayers.done = 0;
            gAppPlayers.at = 0;
            gAppPlayers.list = 0;
            client->step = STEP_LIST;
        }
    } else {
        App_Fail(client, -1);
        return 0;
    }
    return 0;
}

int App_RequestListNames(AppClient *client) {
    int result;

    App_StartMessage(client, 0x20, APP_REQUEST, 0);
    App_Write16(client, gAppPlayers.asked);
    App_Write16(client, gAppPlayers.chunk);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_LIST_NAMES_SENT;
    return 0;
}

int App_OnListNames(AppClient *client) {
    u8 i;
    u8 k;
    u8 count;
    u16 list;
    u16 old;

    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    list = App_Read16(client);
    old = gAppPlayers.lists;
    gAppPlayers.lists = list;
    if (old > list) {
        for (; list < old; list++) {
            for (i = 0; i < 64; i++) {
                if (gAppKnownLists[i] == list) {
                    gAppKnownLists[i] = NO_LIST;
                }
            }
        }
    }
    if (gAppPlayers.lists > 16) {
        if (client->mode == APP_PLAYERS) {
            App_Fail(client, -1);
            return 0;
        }
        gAppPlayers.lists = 16;
    } else if (gAppPlayers.lists == 0) {
        App_Fail(client, -1);
        return 0;
    }
    gAppPlayers.asked = App_Read16(client);
    count = gAppPlayers.total = App_Read8(client);
    for (i = 0; i < count; i++) {
        if (App_ReadText(client, gAppPlayers.entries[gAppPlayers.list + i].name, 0x3E) < 0) {
            App_Fail(client, -1);
            return 0;
        }
        if (App_ReadText(client, gAppPlayers.entries[gAppPlayers.list + i].unk3F, 0xF) < 0) {
            App_Fail(client, -1);
            return 0;
        }
        for (k = 0; k < 8; k++) {
            gAppPlayers.entries[gAppPlayers.list + i].unk4F[k] = App_Read8(client);
        }
        if (App_ReadText(client, gAppPlayers.entries[gAppPlayers.list + i].unk57, 0xFF) < 0) {
            App_Fail(client, -1);
            return 0;
        }
        gAppPlayers.entries[gAppPlayers.list + i].version = 0;
    }
    gAppPlayers.asked += count;
    if (gAppPlayers.asked < gAppPlayers.lists) {
        gAppPlayers.list += count;
        client->step = STEP_LIST_NAMES;
    } else {
        switch (client->mode) {
            case APP_PLAYER_LIST:
                gAppPlayers.at = 0;
                gAppPlayers.list = gAppPlayers.firstList;
                if (gAppPlayers.list > 0) {
                    for (i = 0; i < gAppPlayers.list; i++) {
                        gAppPlayers.done += gAppPlayers.entries[i].count;
                    }
                }
                client->step = STEP_LIST;
                break;
            default:
                gAppPlayers.at = 0;
                gAppPlayers.list = 0;
                client->step = STEP_LIST;
                break;
        }
    }
    return 0;
}

int App_RequestList(AppClient *client) {
    int result;

    App_StartMessage(client, 0x1e, APP_REQUEST, 0);
    App_Write32(client, gAppPlayers.entries[gAppPlayers.list].version);
    App_WriteString(client, gAppPlayers.entries[gAppPlayers.list].name);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_LIST_SENT;
    return 0;
}

/* Gives back the places of a list of `count` players. */
static inline void App_FreePlaces(u16 list, u16 count) {
    u8 i;
    u8 found = 0;

    for (i = 0; i < 64; i++) {
        if (gAppKnownLists[i] == list) {
            gAppKnownLists[i] = NO_LIST;
            found++;
            if (found > count) {
                break;
            }
        }
    }
}

int App_OnList(AppClient *client) {
    int changed;

    if (client->header->result == -1) {
        /* The server does not have the list any more. */
        switch (client->mode) {
            case APP_EVERYTHING:
            case APP_FIRST:
            case APP_PLAYERS:
            case APP_MODE5:
                App_Fail(client, 9);
                break;
            case APP_PLAYER_LIST:
                gAppServer.stopped = 1;
                App_FreePlaces(gAppPlayers.list, gAppPlayers.entries[gAppPlayers.list].count);
                gAppPlayers.entries[gAppPlayers.list].version = 0;
                gAppPlayers.entries[gAppPlayers.list].count = 0;
                gAppPlayers.firstList = 0;
                gAppPlayers.list = 0;
                client->step = STEP_LISTS;
                break;
            default:
                client->step = STEP_GOODBYE;
                break;
        }
    } else {
        changed = (u8)App_Read8(client);
        if (changed == 1) {
            gAppPlayers.unk8 = App_Read32(client);
            gAppPlayers.entries[gAppPlayers.list].version = App_Read32(client);
            client->step = STEP_PLAYERS;
        } else if (changed == 0) {
            gAppPlayers.done += gAppPlayers.entries[gAppPlayers.list].count;
            gAppPlayers.list++;
            if (gAppPlayers.list < gAppPlayers.lists && client->mode != APP_PLAYER_LIST) {
                gAppPlayers.done = 0;
                gAppPlayers.at = 0;
                client->step = STEP_LIST;
            } else {
                gAppPlayers.done = 0;
                gAppPlayers.at = 0;
                gAppPlayers.list = 0;
                if (gAppPlayers.entries[0].count <= 0xFF) {
                    gAppPlayers.total = gAppPlayers.entries[0].count;
                } else {
                    gAppPlayers.total = 0xFF;
                }
                client->step = STEP_STATES;
            }
        } else {
            client->step = STEP_LISTS;
        }
        gAppPlayers.chunk = 8;
    }
    gAppPlayers.asked = 0;
    return 0;
}

int App_RequestPlayers(AppClient *client) {
    int result;

    App_StartMessage(client, 0x22, APP_REQUEST, 0);
    App_Write16(client, gAppPlayers.asked);
    App_Write16(client, gAppPlayers.chunk);
    App_WriteString(client, gAppPlayers.entries[gAppPlayers.list].name);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_PLAYERS_SENT;
    return 0;
}

/* A list that has grown takes the places of the last lists that are not this one.
   bug: the search for them counts down to 0 with an unsigned byte and never ends by itself. */
int App_OnPlayers(AppClient *client) {
    u16 others;
    u16 count;
    u16 old;
    u8 i;
    u8 k;
    u8 over;
    int list;

    if (client->header->result == -1) {
        /* The server does not have the list any more. */
        switch (client->mode) {
            case APP_EVERYTHING:
            case APP_FIRST:
            case APP_PLAYERS:
            case APP_MODE5:
                App_Fail(client, 9);
                break;
            case APP_PLAYER_LIST:
                gAppServer.stopped = 1;
                App_FreePlaces(gAppPlayers.list, gAppPlayers.entries[gAppPlayers.list].count);
                gAppPlayers.entries[gAppPlayers.list].version = 0;
                gAppPlayers.entries[gAppPlayers.list].count = 0;
                gAppPlayers.firstList = 0;
                gAppPlayers.list = 0;
                client->step = STEP_LISTS;
                break;
            default:
                client->step = STEP_GOODBYE;
                break;
        }
    } else {
        count = App_Read16(client);
        if (count > 64) {
            count = 64;
        }
        if (client->mode == APP_PLAYERS) {
            gAppPlayers.entries[gAppPlayers.list].count = count;
        } else {
            old = gAppPlayers.entries[gAppPlayers.list].count;
            if (count > old) {
                others = 0;
                for (i = 0; i < gAppPlayers.lists; i++) {
                    if (i != gAppPlayers.list) {
                        others += gAppPlayers.entries[i].count;
                    }
                }
                gAppPlayers.entries[gAppPlayers.list].count = count;
                if (others + count > 64) {
                    over = others + count - 64;
                    for (i = 63; i >= 0; i--) {
                        list = gAppKnownLists[i];
                        if (list != gAppPlayers.list && list != NO_LIST) {
                            if (gAppPlayers.entries[list].count >= over) {
                                for (k = 0; k < 64; k++) {
                                    if (gAppKnownLists[k] == list) {
                                        gAppKnownLists[k] = NO_LIST;
                                    }
                                }
                                gAppPlayers.entries[list].count = 0;
                                gAppPlayers.entries[list].version = 0;
                                break;
                            }
                            over -= (u8)gAppPlayers.entries[list].count;
                            for (k = 0; k < 64; k++) {
                                if (gAppKnownLists[k] == list) {
                                    gAppKnownLists[k] = NO_LIST;
                                }
                            }
                            gAppPlayers.entries[list].count = 0;
                            gAppPlayers.entries[list].version = 0;
                        }
                    }
                }
            } else {
                gAppPlayers.entries[gAppPlayers.list].count = count;
                if (old > count) {
                    App_FreePlaces(gAppPlayers.list, old);
                }
            }
        }
        if (count == 0) {
            App_Fail(client, -1);
            return 0;
        }
        gAppPlayers.asked = App_Read16(client);
        gAppPlayers.total = App_Read8(client);
        for (i = 0; i < gAppPlayers.total; i++) {
            if (gAppPlayers.done + i >= 64) {
                if (client->mode == APP_PLAYERS) {
                    App_Fail(client, -1);
                    return 0;
                }
                gAppPlayers.entries[gAppPlayers.list].count = 64 - others;
                break;
            }
            while (1) {
                if (gAppKnownLists[gAppPlayers.done + i] == NO_LIST) {
                    break;
                }
                if (gAppPlayers.list == gAppKnownLists[gAppPlayers.done + i]) {
                    break;
                }
                gAppPlayers.done++;
            }
            gAppPlayers.entries[gAppPlayers.list].players[gAppPlayers.at + i] = gAppPlayers.buffer + gAppPlayers.done + i;
            gAppKnownLists[gAppPlayers.done + i] = gAppPlayers.list;
            if (App_ReadText(client, gAppPlayers.entries[gAppPlayers.list].players[gAppPlayers.at + i]->name, 0xF) < 0) {
                App_Fail(client, -1);
                return 0;
            }
            if (App_ReadText(client, gAppPlayers.entries[gAppPlayers.list].players[gAppPlayers.at + i]->unk10, 0xF) < 0) {
                App_Fail(client, -1);
                return 0;
            }
            for (k = 0; k < 8; k++) {
                gAppPlayers.entries[gAppPlayers.list].players[gAppPlayers.at + i]->unk20[k] = App_Read8(client);
            }
            if (App_ReadText(client, gAppPlayers.entries[gAppPlayers.list].players[gAppPlayers.at + i]->unk28, 0xFF) < 0) {
                App_Fail(client, -1);
                return 0;
            }
            gAppPlayers.entries[gAppPlayers.list].players[gAppPlayers.at + i]->unk128 = App_Read16(client);
            gAppPlayers.entries[gAppPlayers.list].players[gAppPlayers.at + i]->unk12A = App_Read16(client);
            gAppPlayers.entries[gAppPlayers.list].players[gAppPlayers.at + i]->unk130 = App_Read32(client);
        }
        gAppPlayers.done += gAppPlayers.total;
        if (gAppPlayers.done - gAppPlayers.total > 64) {
            if (client->mode == APP_PLAYERS || client->mode == APP_MODE5) {
                App_Fail(client, -1);
                return 0;
            }
        }
        gAppPlayers.asked += gAppPlayers.total;
        if (gAppPlayers.entries[gAppPlayers.list].count > gAppPlayers.asked) {
            gAppPlayers.at += gAppPlayers.total;
            client->step = STEP_PLAYERS;
        } else {
            for (i = gAppPlayers.done; i < 64; i++) {
                if (gAppKnownLists[i] == gAppPlayers.list) {
                    gAppKnownLists[i] = NO_LIST;
                }
            }
            if (client->mode == APP_PLAYER_LIST) {
                gAppPlayers.asked = 0;
                gAppPlayers.done = 0;
                gAppPlayers.at = 0;
                gAppPlayers.list = gAppPlayers.firstList;
                client->step = STEP_STATES;
            } else {
                gAppPlayers.list++;
                if (gAppPlayers.lists > gAppPlayers.list) {
                    gAppPlayers.asked = 0;
                    gAppPlayers.done = 0;
                    gAppPlayers.at = 0;
                    client->step = STEP_LIST;
                } else {
                    gAppPlayers.at = 0;
                    gAppPlayers.list = 0;
                    if (gAppPlayers.entries[0].count <= 0xFF) {
                        gAppPlayers.total = gAppPlayers.entries[0].count;
                    } else {
                        gAppPlayers.total = 0xFF;
                    }
                    gAppPlayers.asked = 0;
                    gAppPlayers.done = 0;
                    gAppPlayers.at = 0;
                    client->step = STEP_STATES;
                }
            }
        }
    }
    return 0;
}

int App_RequestStates(AppClient *client) {
    int left;
    s8 i;
    int result;

    gAppPlayers.chunk = STATES_CHUNK;
    left = gAppPlayers.entries[gAppPlayers.list].count - gAppPlayers.asked;
    if (gAppPlayers.chunk > left) {
        gAppPlayers.chunk = left;
    }
    gAppPlayers.asked += gAppPlayers.chunk;
    App_StartMessage(client, 0x24, APP_REQUEST, 0);
    App_Write8(client, gAppPlayers.chunk);
    for (i = 0; i < gAppPlayers.chunk; i++) {
        App_WriteString(client, gAppPlayers.entries[gAppPlayers.list].players[gAppPlayers.at + i]->name);
    }
    App_WriteString(client, gAppPlayers.entries[gAppPlayers.list].name);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_STATES_SENT;
    return 0;
}

/* bug: after a refusal it goes on with counts that were never set. */
int App_OnStates(AppClient *client) {
    s8 i;
    u8 got;
    u16 count;

    if (client->header->result == -1) {
        switch (client->mode) {
            case APP_EVERYTHING:
            case APP_FIRST:
            case APP_PLAYERS:
                App_Fail(client, 9);
                break;
            case APP_PLAYER_LIST:
            case APP_MODE5:
                client->step = STEP_LISTS;
                break;
            default:
                client->step = STEP_GOODBYE;
                break;
        }
    } else {
        got = App_Read8(client);
        count = gAppPlayers.entries[gAppPlayers.list].count;
        if (got == gAppPlayers.chunk) {
            for (i = 0; i < got; i++) {
                if (count <= gAppPlayers.at + i) {
                    break;
                }
                gAppPlayers.entries[gAppPlayers.list].players[gAppPlayers.at + i]->state = App_Read16(client);
            }
        }
        if (App_ReadText(client, gAppPlayers.entries[gAppPlayers.list].name, 0x3E) < 0) {
            App_Fail(client, -1);
            return 0;
        }
    }
    if (count > gAppPlayers.at + got) {
        gAppPlayers.at += got;
        if (gAppPlayers.chunk > count - gAppPlayers.at) {
            gAppPlayers.chunk = count - gAppPlayers.at;
        }
        client->step = STEP_STATES;
    } else {
        switch (client->mode) {
            case APP_EVERYTHING:
            case APP_FIRST:
            case APP_PLAYERS:
            case APP_MODE5:
                if (++gAppPlayers.list < gAppPlayers.lists) {
                    gAppPlayers.asked = 0;
                    gAppPlayers.at = 0;
                    client->step = STEP_STATES;
                } else {
                    client->step = STEP_GOODBYE;
                }
                break;
            case APP_PLAYER_LIST:
                client->step = STEP_NEWS;
                break;
            default:
                App_Fail(client, -1);
                break;
        }
    }
    return 0;
}

int App_RequestNothing(AppClient *client) {
    return 0;
}

int App_OnNothing3(AppClient *client) {
    return 0;
}

int App_RequestNothing2(AppClient *client) {
    return 0;
}

int App_OnEnd(AppClient *client) {
    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    client->step = STEP_GOODBYE;
    return 0;
}

int App_SendRecord(AppClient *client) {
    u32 i;
    int result;

    App_StartMessage(client, 0x35, APP_REQUEST, 0);
    App_Write8(client, gAppRecord.unk0);
    App_Write8(client, gAppRecord.unk1);
    App_Write8(client, gAppRecord.unk2);
    App_WriteString(client, gAppRecord.name);
    App_Write8(client, gAppRecord.unk8);
    App_Write8(client, gAppRecord.unk9);
    App_Write32(client, gAppRecord.unkC);
    App_Write32(client, gAppRecord.unk10);
    for (i = 0; i < 3; i++) {
        App_WriteString(client, gAppRecord.players[i].name);
        App_Write8(client, gAppRecord.players[i].unk4);
        App_Write8(client, gAppRecord.players[i].unk5);
    }
    for (i = 0; i < 8; i++) {
        App_Write32(client, gAppRecord.values[i]);
    }
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_RECORD_SENT;
    return 0;
}

int App_OnRecordSent(AppClient *client) {
    AppHeader *header = client->header;

    client->step = STEP_GOODBYE;
    if (header->result == -1) {
        return -59;
    }
    return 0;
}

/* Sends the last message once more. */
int App_SendAgain(AppClient *client) {
    int result;

    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_AGAIN_SENT;
    return 0;
}

int App_OnSentAgain(AppClient *client) {
    if (client->header->result == -1) {
        return -59;
    }
    return 0;
}

int App_SendGoodbye(AppClient *client) {
    int result;

    if (gAppServer.stopped == 1) {
        App_Fail(client, -1);
        return 0;
    }
    App_StartMessage(client, 5, APP_REQUEST, 0);
    result = App_Send(client);
    return result < -1 ? result : 0;
}

int App_OnGoodbye(AppClient *client) {
    return 1;
}

int App_OnRefused(AppClient *client) {
    return -1;
}

int App_OnMessage(AppClient *client) {
    gAppMessageText = gAppWork;
    memset(gAppMessageText, 0, 0x300);
    if (App_ReadText(client, gAppMessageText, 0x2FF) < 0) {
        App_Fail(client, -1);
        return 0;
    }
    return -58;
}

int App_SendTicket(AppClient *client) {
    char text[0x100];
    int result;

    App_StartMessage(client, 0xa, APP_REQUEST, 0);
    App_Write8(client, 1);
    memset(text, 0, sizeof(text));
    App_EncodeKey(gAppTicket, text, gAppTicketSize, 0xFF);
    App_WriteString(client, text);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = STEP_TICKET_SENT;
    return 0;
}

int App_OnTicket(AppClient *client) {
    if (client->header->result == -1) {
        App_Fail(client, 9);
        return 0;
    }
    gAppMessage.kind = App_Read8(client);
    switch (gAppMessage.kind) {
        case 1:
            gAppMessage.number = (u8)App_Read8(client);
            if (App_ReadText(client, gAppWork, 0x13) < 0) {
                App_Fail(client, -1);
                return 0;
            }
            gAppMessage.title = gAppWork;
            if (App_ReadText(client, gAppWork + 0x14, 0xFEB) < 0) {
                App_Fail(client, -1);
                return 0;
            }
            gAppMessage.text = gAppWork + 0x14;
        case 0:
            client->step = STEP_TEXTS;
            break;
        default:
            App_Fail(client, -1);
            break;
    }
    return 0;
}

/* The server sends the client to another one, once. */
int App_OnMove(AppClient *client) {
    if (gAppServer.moved == 0) {
        memset(gAppServer.host, 0, 0x3F);
        if (App_ReadText(client, gAppServer.host, 0x3E) <= 0) {
            App_Fail(client, -56);
            return 0;
        }
        gAppServer.port = App_Read16(client);
        if (gAppServer.port <= 0) {
            App_Fail(client, -56);
            return 0;
        }
    }
    client->step = STEP_GOODBYE;
    gAppServer.moved = 1;
    return 0;
}

/* The conversation starts here: each mode has its own first step. */
int App_OnFileInfo(AppClient *client) {
    switch (client->mode) {
        case APP_PLAYERS:
            client->step = STEP_TICKET;
            break;
        case APP_PAGE:
            client->step = STEP_PAGE;
            break;
        case APP_RECORD:
            client->step = STEP_NEWS;
            break;
        case APP_PLAYER_LIST:
            gAppPlayers.firstList = (int)client->givenPath;
            gAppPlayers.at = 0;
            gAppPlayers.asked = 0;
            gAppPlayers.done = 0;
            gAppPlayers.list = gAppPlayers.firstList;
            client->step = STEP_LIST;
            break;
        case APP_MODE5:
            client->step = STEP_LISTS;
            break;
        case APP_FAREWELL:
            client->step = STEP_NEWS;
            break;
        case APP_EVERYTHING:
        case APP_FIRST:
            gAppFile.exists = App_Read8(client);
            if (gAppFile.exists == 0) {
                client->step = STEP_ADDRESSES;
            } else if (gAppFile.exists == 1) {
                if (App_ReadText(client, client->fileName, 14) < 0) {
                    App_Fail(client, -1);
                    return 0;
                }
                memcpy(gAppFile.name, client->fileName, 10);
                gAppFile.name[10] = 0;
                memcpy(gAppFile.date, client->fileDate, 4);
                gAppFile.date[4] = 0;
                client->fileSize = App_Read32(client);
                gAppFile.size = client->fileSize;
                client->unk74 = App_Read32(client);
                client->fileAt = 0;
                client->step = STEP_FILE;
            } else {
                App_Fail(client, -1);
                return 0;
            }
            break;
    }
    return 0;
}

int App_RequestFile(AppClient *client) {
    int result;
    u32 size;
    u32 left;

    if (client->mode == APP_EVERYTHING || client->mode == APP_FIRST) {
        size = 0x300 - (strlen(gAppFile.name) + 12);
        left = client->fileSize - client->fileAt;
        size = size < left ? size : left;
        App_StartMessage(client, 0xd, APP_REQUEST, 0);
        App_WriteString(client, gAppFile.name);
        App_Write32(client, client->fileAt);
        App_Write16(client, size);
        result = App_Send(client);
        if (result < -1) {
            return result;
        }
        client->fileAt += size;
        client->step = STEP_FILE_SENT;
    }
    return 0;
}

int App_OnFile(AppClient *client) {
    char name[0x20];
    AppHeader *header = client->header;
    int size = 0;
    int at;

    if (client->mode == APP_EVERYTHING || client->mode == APP_FIRST) {
        if (header->result == -1) {
            App_Fail(client, 9);
            return 0;
        }
        memset(name, 0, sizeof(name));
        if (App_ReadText(client, name, 10) < 0) {
            App_Fail(client, -1);
            return 0;
        }
        if (strncmp(name, gAppFile.name, 10) != 0) {
            return -63;
        }
        at = App_Read32(client);
        if (at < FILE_SIZE) {
            size = App_ReadText(client, gAppFile.data + at, FILE_SIZE - at);
        }
        if (size < 0) {
            App_Fail(client, -1);
            return 0;
        }
        if (client->fileSize == at + size) {
            client->step = STEP_GOODBYE;
        } else {
            client->step = STEP_FILE;
        }
    }
    return 0;
}

/* Starts again from state 0. Returns 0 after the third attempt. */
int App_Retry(AppClient *client) {
    if (++gAppServer.tries >= 3) {
        return 0;
    }
    if (0 <= client->socket) {
        CpInetTcpAbort(client->socket);
        CpInetTcpDelete(&client->socket);
    }
    App_Restart(client);
    return 1;
}

/* State 0. */
int App_Begin(AppClient *client) {
    client->result = 1;
    client->state = 1;
    App_SetProgress(client, 0);
    client->socket = -1;
    gAppServer.stopped = 0;
    return 0;
}

/* State 1: looks the server's address up and connects. */
int App_Connect(AppClient *client) {
    switch (client->step) {
        case 0:
            App_SetProgress(client, 1);
            client->step++;
            client->unkE = 0;
            client->timer = 0;
            break;
        case 1:
            App_SetProgress(client, 3);
            switch (Net_FindHost(&client->unkE, &client->timer, &client->address, gAppServer.host)) {
                case 0:
                    break;
                case 1:
                    client->step++;
                    break;
                case -1:
                    if (App_Retry(client) == 0) {
                        App_Fail(client, 1);
                    }
                    break;
            }
            break;
        case 2:
            App_SetProgress(client, 4);
            if ((client->socket = App_Open(client->address, SWAP16(gAppServer.port))) < 0) {
                if (App_Retry(client) == 0) {
                    App_Fail(client, 2);
                }
            } else {
                client->step++;
                client->unkE = 0;
                client->timer = WAIT;
            }
            break;
        case 3:
            App_SetProgress(client, 5);
            if (--client->timer <= 0) {
                App_SetProgress(client, 6);
                if (App_Retry(client) == 0) {
                    App_Fail(client, 3);
                }
            } else if (CpInetTcpGetStatus(client->socket, &gAppStatus) < 0) {
                App_SetProgress(client, 7);
                if (App_Retry(client) == 0) {
                    App_Fail(client, 4);
                }
            } else if (gAppStatus.state == 4) {
                gAppServer.moved = 0;
                client->result = 2;
                App_NextState(client);
                client->step = 0;
                client->timer = WAIT;
            }
            break;
    }
    return 0;
}

/* State 2: takes the server's messages in and sends the request for the current step. */
int App_Exchange(AppClient *client) {
    AppHeader *header = client->header;
    int result;
    int i;

    if (--client->timer <= 0) {
        App_SetProgress(client, 8);
        if (App_Retry(client) != 0) {
            return 0;
        }
        App_Fail(client, 5);
        return 0;
    }
    if (CpInetTcpGetStatus(client->socket, &gAppStatus) < 0) {
        App_SetProgress(client, 9);
        App_Fail(client, 6);
        return 0;
    }
    if (gAppStatus.state != 4) {
        App_SetProgress(client, 10);
        App_Fail(client, 7);
        return 0;
    }
    switch (App_Receive(client)) {
        default:
            client->timer = WAIT;
            break;
        case -1:
            App_SetProgress(client, 11);
            App_Fail(client, 8);
        case 0:
            return 0;
    }
    for (i = 0; i < MESSAGE_COUNT; i++) {
        if (gAppDirections[i] != 8 && gAppCategories[i] == header->category &&
            gAppCommandHigh[i] == header->commandHigh && gAppCommandLow[i] == header->commandLow &&
            gAppHandlers[i] != 0) {
            result = gAppHandlers[i](client);
            if (result < 0) {
                App_Fail(client, result);
                return 0;
            }
            if (result == 1) {
                App_NextState(client);
                return 0;
            }
            break;
        }
    }
    result = 0;
    switch (client->step) {
        case STEP_START:
            App_StepProgress(client, 16, 1);
            break;
        case STEP_PAGE:
            App_StepProgress(client, 30, 1);
            result = App_RequestPage(client);
            break;
        case STEP_PAGE_SENT:
            App_StepProgress(client, 32, 1);
            break;
        case STEP_PAGE_DATA:
            App_StepProgress(client, 33, 2);
            result = App_RequestPageData(client);
            break;
        case STEP_PAGE_DATA_SENT:
            App_StepProgress(client, 49, 2);
            break;
        case STEP_NOTICES:
            App_StepProgress(client, 50, 1);
            result = App_RequestNotices(client);
            break;
        case STEP_NOTICES_SENT:
            App_StepProgress(client, 59, 1);
            break;
        case STEP_NOTICE:
            App_StepProgress(client, 60, 2);
            result = App_RequestNotice(client);
            break;
        case STEP_NOTICE_SENT:
            App_StepProgress(client, 80, 2);
            break;
        case STEP_UNK60:
            App_StepProgress(client, 30, 1);
            result = App_RequestUnk60(client);
            break;
        case STEP_UNK60_SENT:
            App_StepProgress(client, 31, 1);
            break;
        case STEP_LISTS:
            if (client->mode == APP_PLAYERS) {
                App_StepProgress(client, 60, 1);
            }
            result = App_RequestLists(client);
            break;
        case STEP_LISTS_SENT:
            if (client->mode == APP_PLAYERS) {
                App_StepProgress(client, 62, 1);
            }
            break;
        case STEP_LIST_NAMES:
            if (client->mode == APP_PLAYERS) {
                App_StepProgress(client, 63, 2);
            }
            result = App_RequestListNames(client);
            break;
        case STEP_LIST_NAMES_SENT:
            if (client->mode == APP_PLAYERS) {
                App_StepProgress(client, 70, 2);
            }
            break;
        case STEP_LIST:
            App_StepProgress(client, 71, 1);
            result = App_RequestList(client);
            break;
        case STEP_LIST_SENT:
            App_StepProgress(client, 74, 1);
            break;
        case STEP_PLAYERS:
            App_StepProgress(client, 75, 4);
            result = App_RequestPlayers(client);
            break;
        case STEP_PLAYERS_SENT:
            App_StepProgress(client, 84, 4);
            break;
        case STEP_STATES:
            App_StepProgress(client, 85, 1);
            result = App_RequestStates(client);
            break;
        case STEP_STATES_SENT:
            App_StepProgress(client, 89, 1);
            break;
        case STEP_TIMES:
            App_StepProgress(client, 58, 1);
            result = App_RequestTimes(client);
            break;
        case STEP_TIMES_SENT:
            App_StepProgress(client, 59, 1);
            break;
        case STEP_NEWS:
            App_StepProgress(client, 41, 1);
            result = App_RequestNews(client);
            break;
        case STEP_NEWS_SENT:
            App_StepProgress(client, 45, 1);
            break;
        case STEP_NEWS_PART:
            App_StepProgress(client, 46, 4);
            result = App_RequestNewsPart(client);
            break;
        case STEP_NEWS_PART_SENT:
            App_StepProgress(client, 55, 4);
            break;
        case STEP_UNK5C:
            App_StepProgress(client, 56, 1);
            result = App_RequestUnk5C(client);
            break;
        case STEP_UNK5C_SENT:
            App_StepProgress(client, 57, 1);
            break;
        case STEP_FILE:
            result = App_RequestFile(client);
            App_StepProgress(client, 17, 4);
            break;
        case STEP_FILE_SENT:
            App_StepProgress(client, 29, 4);
            break;
        case STEP_ADDRESSES:
            result = App_RequestAddresses(client);
            App_StepProgress(client, 30, 1);
            break;
        case STEP_ADDRESSES_SENT:
            App_StepProgress(client, 32, 1);
            break;
#ifdef VERSION_F2_PAL
        case STEP_EXTRA:
            result = App_RequestExtra(client);
            break;
        case STEP_EXTRA_PART:
            result = App_RequestExtraPart(client);
            break;
#endif
        case STEP_OPTIONS:
            result = App_RequestOptions(client);
            App_StepProgress(client, 30, 1);
            break;
        case STEP_OPTIONS_SENT:
            App_StepProgress(client, 32, 1);
            break;
        case STEP_TEXTS:
            App_StepProgress(client, 17, 1);
            result = App_RequestTexts(client);
            break;
        case STEP_TEXTS_SENT:
            App_StepProgress(client, 19, 1);
            break;
        case STEP_TEXT:
            App_StepProgress(client, 20, 2);
            result = App_RequestText(client);
            break;
        case STEP_TEXT_SENT:
            App_StepProgress(client, 29, 2);
            break;
        case STEP_RECORD:
            result = App_SendRecord(client);
            break;
        case STEP_AGAIN:
            result = App_SendAgain(client);
            break;
        case STEP_GOODBYE:
            App_StepProgress(client, 90, 1);
            result = App_SendGoodbye(client);
            client->step = STEP_GOODBYE_SENT;
            break;
        case STEP_46:
            App_StepProgress(client, 91, 1);
            break;
        case STEP_GOODBYE_SENT:
            App_StepProgress(client, 93, 1);
            break;
        case STEP_TICKET:
            result = App_SendTicket(client);
            break;
        case STEP_NOTHING:
            result = App_RequestNothing(client);
            break;
        case STEP_NOTHING2:
            result = App_RequestNothing2(client);
            break;
        case STEP_TERMS:
            result = App_RequestTerms(client);
            break;
        case STEP_TERMS_PART:
            result = App_RequestTermsPart(client);
            break;
        case STEP_LINKS:
            result = App_RequestLinks(client);
            break;
        case STEP_LINK:
            result = App_RequestLink(client);
            break;
        case STEP_LINK_SENT:
            break;
    }
    if (result < 0) {
        App_Fail(client, result);
    }
    return 0;
}

/* State 3. */
int App_Disconnect(AppClient *client) {
    CpInetTcpAbort(client->socket);
    CpInetTcpDelete(&client->socket);
    client->state = 6;
    client->step = 0;
    client->timer = 0;
    return 0;
}

int App_Wait4(AppClient *client) {
    return 0;
}

int App_Wait5(AppClient *client) {
    return 0;
}

/* State 6: looks up the address of the lobby's server, or starts again with the server it was sent to. */
int App_FindLobby(AppClient *client) {
    switch (client->step) {
        case 0:
            if (gAppServer.moved) {
                App_Restart(client);
                break;
            }
            App_StepProgress(client, 98, 4);
            switch (client->mode) {
                case APP_EVERYTHING:
                case APP_PLAYERS:
                case APP_PAGE:
                case APP_FIRST:
                    client->step++;
                    break;
                case APP_RECORD:
                case APP_PLAYER_LIST:
                case APP_MODE5:
                case APP_FAREWELL:
                    client->step += 2;
                    break;
            }
            client->unkE = 0;
            client->timer = 0;
            break;
        case 1:
            App_StepProgress(client, 99, 4);
            switch (Net_FindHost(&client->unkE, &client->timer, &gSnapHostAddress, gSnapAddress)) {
                case 0:
                    break;
                case 1:
                    client->step++;
                    break;
                case -1:
                    App_Fail(client, 1);
                    break;
            }
            break;
        case 2:
            App_StepProgress(client, 100, 4);
            if (client->progress >= 100) {
                client->result = 3;
                client->error = 0;
            }
            break;
    }
    return 0;
}

/* State 7: gives the command that failed. */
int App_Stop(AppClient *client) {
    union {
        s32 word;
        u8 bytes[4];
    } command;
    AppHeader *header = client->header;

    command.word = 0;
    if (client->socket >= 0) {
        CpInetTcpAbort(client->socket);
        CpInetTcpDelete(&client->socket);
        client->socket = -1;
    }
    command.bytes[2] = header->category;
    command.bytes[1] = header->commandHigh;
    command.bytes[0] = header->commandLow;
    client->result = 4;
    return command.word;
}
