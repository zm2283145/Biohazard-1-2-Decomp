/* The US and PAL games' client for Capcom's application server: a separate TCP connection that fetches the notices, the
   top information page, a data file and the addresses of the other servers, and sends the player's record.
   A message is an eight-byte header and its data, big-endian. Text travels encoded, after its length and sum.
   App_Update runs the current state; App_Exchange works through the steps of the conversation. Names are ours. */
#include "common.h"

#define SWAP16(x) ((((x) << 8) & 0xFF00) | (((x) >> 8) & 0xFF))
#define SWAP32(x) \
    ((((x) << 24) & 0xFF000000) | ((((x) << 8) & 0xFF0000) | (((x) >> 24 & 0xFF) | ((x) >> 8 & 0xFF00))))

#define NOTICE_SIZE 0x400
#define PAGE_SIZE 0x2000
#define FILE_SIZE 0x8000
#define CHUNK 0x2F2
#define WAIT 1800

/* What the game wants from the server. */
enum { APP_FAREWELL, APP_EVERYTHING, APP_PAGE };

enum { APP_REQUEST = 1, APP_ANSWER = 2, APP_NOTICE = 0x10 };

enum { APP_START, APP_CONNECT, APP_EXCHANGE, APP_CLOSE, APP_FAILED = 7 };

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
    s8 state;
    s8 step;
    s8 unk2;
    s8 unk3;
    s16 timer;
    s16 unk6;
    s16 unk8;
    s16 unkA;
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
    u8 unk50[0x14];
    u32 fileSize;
    u32 unk68;
    u32 unk6C;
    char *path;
    s32 pathLength;
    u32 unk78;
    u32 pageSize;
    u16 pageChunk;
    u32 pageAt;
    s32 result;
    s32 error;
    s32 progress;
} AppClient;

typedef struct AppLogin {
    char *name;
    u8 unk4;
    u8 unk5;
    char *password;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} AppLogin;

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

typedef struct AppNotices {
    u16 count;
    u32 sizes[8];
} AppNotices;

typedef struct AppPages {
    u16 count;
    u32 sizes[3];
} AppPages;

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
} AppFile;

int CpInetTcpOpen(AppAddress *address);
int CpInetTcpGetStatus(int socket, AppStatus *status);
int CpInetTcpRecv(int socket, void *data, s16 size);
int CpInetTcpSend(int socket, void *data, s16 size);
int CpInetTcpAbort(int socket);
int CpInetTcpDelete(int *socket);
int Net_FindHost(s8 *step, s16 *timer, u32 *address, char *host);
void *memcpy(void *to, const void *from, u32 size);
void *memset(void *to, int value, u32 size);
u32 strlen(const char *text);
char *strcpy(char *to, const char *from);
char *strncpy(char *to, const char *from, u32 size);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, int size);
int rand(void);

extern char *gAppPage;
extern char *gAppPath;
extern char gAppMessage[0x300];
extern char gAppNoticeText[8][NOTICE_SIZE];
extern char gAppPageText[3][PAGE_SIZE];
extern char gAppPageBuffer[0x1000];
extern char gAppPathBuffer[0x20];
extern int gAppMode;
extern AppClient gAppClient;
extern AppLogin gAppLogin;
extern AppNotices gAppNotices;
extern u8 gAppNotice;
extern u32 gAppNoticeAt;
extern AppPages gAppPages;
extern char gAppPagesTitle[0x20];
extern u8 gAppPageNumber;
extern u32 gAppPageAt;
extern AppFile gAppFile;
extern u8 *gAppFileData;
extern AppRecord *gAppRecord;
extern char *gAppNoticeTexts[8];
extern char *gAppMessageText;
extern char *gAppPageTexts[3];
extern u8 gAppReceived[0x310];
extern u8 gAppSent[0xE0];
extern u8 gAppFileBuffer[FILE_SIZE];
extern AppStatus gAppStatus;
extern int gWebPort;
extern char gWebAddress[0x100];
extern char gSnapAddress[0x100];
extern u32 gSnapHostAddress;
extern u8 gSessionDropSeconds[4];
extern u8 gSessionReliableInterval[4];
extern u8 gSessionPlainInterval[4];
extern u32 gAppOption4;

extern char *gAppFirstNotices[5];
extern u8 gAppCommandHigh[0x20];
extern u8 gAppCommandLow[0x20];
extern u8 gAppDirections[0x20];
extern u8 gAppCategories[0x20];
extern int (*gAppHandlers[0x1C])(AppClient *client);
extern char *gAppHost;
extern u16 gAppPort;
extern char *gAppKey;
extern int (*gAppStates[8])(AppClient *client);

/* Clears everything after an error. */
static inline void App_Fail(AppClient *client, int error) {
    client->error = error;
    client->state = APP_FAILED;
    client->step = 0;
    client->unk2 = 0;
    client->unk3 = 0;
    client->timer = 0;
    client->unk6 = 0;
    client->unk8 = 0;
    client->unkA = 0;
}

static inline void App_NextState(AppClient *client) {
    if (client->state != APP_FAILED) {
        client->state++;
    }
}

static inline void App_ResetClient(void) {
    memset(&gAppClient, 0, sizeof(gAppClient));
}

static inline void App_SetBuffers(void) {
    gAppClient.sendRoom = 0x80;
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
}

/* 0 when each of the sixteen values is 0, 1 or 2. */
int App_CheckValues(u8 *work) {
    int i;

    for (i = 0; i < 16; i++) {
        s8 value = ((s8 *)work + i)[0xE0D];
        if (value < 0 || value > 2) {
            return -1;
        }
    }
    return 0;
}

void App_FixValues(u8 *work) {
    int i;

    for (i = 0; i < 16; i++) {
        s8 *value = (s8 *)work + i + 0xE0D;
        if (*value < 0 || *value > 2) {
            *value = 0;
        }
    }
}

int App_Init(void) {
    s8 i;

    gAppPage = 0;
    gAppMode = APP_EVERYTHING;
    strcpy(gAppPathBuffer, "01/TOP_INFOR.HTM");
    gAppMessageText = 0;
    gAppPath = gAppPathBuffer;
    gAppFileData = 0;
    for (i = 0; i < 5; i++) {
        gAppNoticeTexts[i] = gAppFirstNotices[i];
    }
    gAppNotice = 0;
    gAppNotices.count = 5;
    gAppNoticeAt = 0;
    App_ResetClient();
    App_SetBuffers();
    gAppClient.progress = 0;
    return 0;
}

int App_InitFarewell(void) {
    gAppMode = APP_FAREWELL;
    gAppMessageText = 0;
    App_ResetClient();
    App_SetBuffers();
    return 0;
}

/* Runs the current state and copies the result, the error and the progress out. */
int App_Update(s32 *status) {
    int result = gAppStates[gAppClient.state](&gAppClient);

    memcpy(status, &gAppClient.result, 12);
    return result;
}

int App_Exit(void) {
    App_ResetClient();
    return 0;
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

void App_AfterReceive(AppClient *client) {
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

static inline int App_Send(AppClient *client) {
    client->sendHeader->size = SWAP16((u16)client->sendSize);
    CpInetTcpSend(client->socket, client->sendHeader, client->sendSize + sizeof(AppHeader));
    return App_AfterSend(client);
}

/* The server asks whether the client is still there. */
int App_AnswerPing(AppClient *client) {
    int result;

    client->progress = 14;
    App_StartMessage(client, 0, APP_ANSWER, 0);
    result = App_Send(client);
    return result < -1 ? result : 0;
}

/* The server asks who the client is, and gives the key for the texts. */
int App_AnswerHello(AppClient *client) {
    int result;

    client->key = App_Read16(client);
    App_StartMessage(client, 0, APP_ANSWER, 0);
    App_WriteText(client, gAppLogin.name, strlen(gAppLogin.name));
    App_Write8(client, gAppLogin.unk4);
    App_Write8(client, gAppLogin.unk5);
    App_WriteText(client, gAppLogin.password, strlen(gAppLogin.password));
    App_Write8(client, gAppLogin.unkC);
    App_Write8(client, gAppLogin.unkD);
    App_Write8(client, gAppLogin.unkE);
    App_Write8(client, gAppLogin.unkF);
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    switch (gAppMode) {
        case APP_FAREWELL:
            client->step = 16;
            break;
        case APP_EVERYTHING:
        case APP_PAGE:
            client->step = 1;
            break;
    }
    return 0;
}

int App_SendGoodbye(AppClient *client) {
    int result;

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
    gAppMessageText = gAppMessage;
    memset(gAppMessageText, 0, 0x300);
    if (App_ReadText(client, gAppMessageText, 0x2FF) < 0) {
        App_Fail(client, -1);
    }
    gAppMessage[0x2FF] = 0;
    return -58;
}

int App_OnFileInfo(AppClient *client) {
    if (gAppMode != APP_FAREWELL) {
        gAppFile.exists = App_Read8(client);
        if (gAppFile.exists == 0) {
            client->step = 12;
        } else {
            if (App_ReadText(client, client->fileName, 14) < 0) {
                App_Fail(client, -1);
            }
            memcpy(gAppFile.name, client->fileName, 10);
            gAppFile.name[10] = 0;
            memcpy(gAppFile.date, client->fileDate, 4);
            gAppFile.date[4] = 0;
            client->fileSize = App_Read32(client);
            gAppFile.size = client->fileSize;
            client->unk68 = App_Read32(client);
            client->fileAt = 0;
            client->step = 2;
        }
    }
    return 0;
}

int App_RequestFile(AppClient *client) {
    int result;
    u32 size;
    u32 left;

    if (gAppMode != APP_FAREWELL) {
        size = 0x300 - (strlen(gAppFile.name) + 12);
        left = client->fileSize - client->fileAt;
        size = size < left ? size : left;
        App_StartMessage(client, 10, APP_REQUEST, 0);
        App_WriteText(client, gAppFile.name, strlen(gAppFile.name));
        App_Write32(client, client->fileAt);
        App_Write16(client, size);
        result = App_Send(client);
        if (result < -1) {
            return result;
        }
        client->fileAt += size;
        client->step = 3;
    }
    return 0;
}

int App_OnFile(AppClient *client) {
    char name[0x20];
    int at;
    int size = 0;

    if (gAppMode != APP_FAREWELL) {
        if (App_ReadText(client, name, 10) < 0) {
            App_Fail(client, -1);
        }
        if (strcmp(name, gAppFile.name) != 0) {
            return -63;
        }
        at = App_Read32(client);
        if (at < FILE_SIZE) {
            size = App_ReadText(client, gAppFileBuffer + at, FILE_SIZE - at);
        }
        if (size < 0) {
            App_Fail(client, -1);
        }
        if (client->fileSize == at + size) {
            gAppFileData = gAppFileBuffer;
            client->step = 12;
        } else {
            client->step = 2;
        }
    }
    return 0;
}

int App_RequestNotices(AppClient *client) {
    int result;

    if (gAppMode != APP_FAREWELL) {
        App_StartMessage(client, 0x18, APP_REQUEST, 0);
        result = App_Send(client);
        if (result < -1) {
            return result;
        }
        client->step = 5;
    }
    return 0;
}

int App_OnNotices(AppClient *client) {
    AppHeader *header = client->header;
    int count;
    int i;

    if (gAppMode != APP_FAREWELL) {
        if (header->result == -1) {
            App_Fail(client, 9);
            return 0;
        }
        count = App_Read16(client);
        if (count != 0) {
            gAppNotices.count = count;
            for (i = 0; i < count; i++) {
                gAppNotices.sizes[i] = App_Read32(client);
                gAppNoticeTexts[i] = gAppNoticeText[i];
            }
            client->step = 6;
        } else {
            client->step = 8;
        }
    }
    return 0;
}

int App_RequestNotice(AppClient *client) {
    int result;

    if (gAppMode != APP_FAREWELL) {
        App_StartMessage(client, 0x1A, APP_REQUEST, 0);
        App_Write16(client, gAppNotice);
        App_Write32(client, gAppNoticeAt);
        App_Write16(client, CHUNK);
        result = App_Send(client);
        if (result < -1) {
            return result;
        }
        client->step = 7;
    }
    return 0;
}

int App_OnNotice(AppClient *client) {
    u16 number;
    u16 size;
    u32 at;
    u32 end;

    if (gAppMode != APP_FAREWELL) {
        number = App_Read16(client);
        if (number != gAppNotice) {
            App_Fail(client, -1);
        }
        at = App_Read32(client);
        if (at != gAppNoticeAt) {
            App_Fail(client, -1);
        }
        client->step = 6;
        size = CHUNK;
        end = at + CHUNK;
        if (end >= gAppNotices.sizes[number]) {
            size = gAppNotices.sizes[number] - at;
            gAppNoticeAt = 0;
            gAppNotice++;
            if (gAppNotice >= gAppNotices.count || gAppNotice >= 8) {
                gAppNotice = 0;
                gAppNoticeAt = 0;
                client->step = 8;
            }
        } else if (end >= NOTICE_SIZE) {
            size = NOTICE_SIZE - at;
            gAppNoticeAt = 0;
            gAppNotice++;
            if (gAppNotice >= gAppNotices.count || gAppNotice >= 8) {
                gAppNotice = 0;
                gAppNoticeAt = 0;
                client->step = 8;
            }
        } else {
            gAppNoticeAt = end;
        }
        if (gAppNotices.sizes[number] != 0) {
            if (App_ReadText(client, gAppNoticeText[number] + at, size) < 0) {
                App_Fail(client, -1);
            }
        }
    }
    return 0;
}

int App_RequestPages(AppClient *client) {
    int result;

    if (gAppMode != APP_FAREWELL) {
        App_StartMessage(client, 12, APP_REQUEST, 0);
        App_WriteText(client, "", strlen(""));
        result = App_Send(client);
        if (result < -1) {
            return result;
        }
        client->step = 9;
    }
    return 0;
}

int App_OnPages(AppClient *client) {
    AppHeader *header = client->header;
    int i;

    if (gAppMode != APP_FAREWELL) {
        if (header->result == -1) {
            App_Fail(client, 9);
            return 0;
        }
        if ((u8)App_Read8(client) == 0) {
            client->step = 18;
        } else {
            if (App_ReadText(client, gAppPagesTitle, 0x1F) < 0) {
                App_Fail(client, -1);
            }
            gAppPages.count = App_Read16(client);
            if (gAppPages.count > 3) {
                gAppPages.count = 3;
            }
            for (i = 0; i < gAppPages.count; i++) {
                gAppPages.sizes[i] = App_Read32(client);
                gAppPageTexts[i] = gAppPageText[i];
            }
            client->fileAt = 0;
            gAppPageAt = 0;
            gAppPageNumber = 0;
            client->step = 10;
        }
    }
    return 0;
}

int App_RequestPagePart(AppClient *client) {
    int result;

    if (gAppMode != APP_FAREWELL) {
        App_StartMessage(client, 14, APP_REQUEST, 0);
        App_Write16(client, gAppPageNumber);
        App_Write32(client, gAppPageAt);
        App_Write16(client, CHUNK);
        result = App_Send(client);
        if (result < -1) {
            return result;
        }
        client->step = 11;
    }
    return 0;
}

int App_OnPagePart(AppClient *client) {
    u16 number;
    u16 size;
    u32 at;
    u32 end;

    if (gAppMode != APP_FAREWELL) {
        number = App_Read16(client);
        if (number != gAppPageNumber) {
            App_Fail(client, -1);
        }
        at = App_Read32(client);
        if (at != gAppPageAt) {
            App_Fail(client, -1);
        }
        client->step = 10;
        size = CHUNK;
        end = at + CHUNK;
        if (end >= gAppPages.sizes[number]) {
            size = gAppPages.sizes[number] - at;
            gAppPageAt = 0;
            gAppPageNumber++;
            if (gAppPageNumber >= gAppPages.count || gAppPageNumber >= 3) {
                client->step = 18;
            }
        } else if (end >= PAGE_SIZE) {
            size = PAGE_SIZE - at;
            gAppPageAt = 0;
            gAppPageNumber++;
            if (gAppPageNumber >= gAppPages.count || gAppPageNumber >= 3) {
                client->step = 18;
            }
        } else {
            gAppPageAt = end;
        }
        if (gAppPages.sizes[number] != 0) {
            if (App_ReadText(client, gAppPageText[number] + at, size) < 0) {
                App_Fail(client, -1);
            }
        }
    }
    return 0;
}

int App_OnOptions(AppClient *client) {
    u32 value;

    if (gAppMode != APP_FAREWELL) {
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
        gAppOption4 = value;
    }
    return 0;
}

int App_RequestPage(AppClient *client) {
    int result;

    if (gAppMode != APP_FAREWELL) {
        client->unk6C = 0;
        if (gAppPath == 0) {
            strcpy(gAppPathBuffer, "01/TOP_INFOR.HTM");
            gAppPath = gAppPathBuffer;
        }
        if (gAppPage == 0) {
            gAppPage = gAppPageBuffer;
        }
        client->path = gAppPath;
        client->pathLength = strlen(client->path);
        App_StartMessage(client, 0x11, APP_REQUEST, 0);
        App_Write32(client, client->unk6C);
        App_WriteText(client, client->path, strlen(client->path));
        result = App_Send(client);
        if (result < -1) {
            return result;
        }
        client->step = 13;
    }
    return 0;
}

int App_OnPageInfo(AppClient *client) {
    char path[0x20];
    AppHeader *header = client->header;

    if (gAppMode != APP_FAREWELL) {
        if (header->result == -1) {
            App_Fail(client, 9);
            return 0;
        }
        if ((u8)App_Read8(client) == 0) {
            gAppPage[0] = 0;
            client->step = 18;
            return -62;
        }
        client->unk78 = App_Read32(client);
        if (App_ReadText(client, path, client->pathLength) < 0) {
            App_Fail(client, -1);
        }
        if (strncmp(path, client->path, client->pathLength) != 0) {
            return -61;
        }
        client->pageSize = App_Read32(client);
        if (client->pageSize == 0) {
            client->step = 6;
        } else {
            client->pageAt = 0;
            client->pageChunk = 0x2FE - (strlen(client->path) + 12);
            client->step = 14;
        }
        return 0;
    }
    return 0;
}

int App_OnAddresses(AppClient *client) {
    char text[0x400];
    int port;
    int result;

    if (gAppMode != APP_FAREWELL) {
        port = App_Read16(client);
        if (port != 0) {
            gWebPort = port;
        } else {
            gWebPort = 100;
        }
        result = App_ReadText(client, text, 0xFF);
        if (result < 0) {
            App_Fail(client, -1);
        }
        if (result != 0) {
            strncpy(gWebAddress, text, 0x100);
        } else {
            strcpy(gWebAddress, "http://regweb.reo.capcom.sf.yav4.com/reweb/index.jsp");
        }
        result = App_ReadText(client, text, 0xFF);
        if (result < 0) {
            App_Fail(client, -1);
        }
        if (result != 0) {
            strncpy(gSnapAddress, text, 0x100);
        } else {
            strcpy(gSnapAddress, "snap01.reo.capcom.sf.yav4.com");
        }
    }
    return 0;
}

int App_RequestPageData(AppClient *client) {
    int result;

    if (gAppMode != APP_FAREWELL) {
        App_StartMessage(client, 0x14, APP_REQUEST, 0);
        App_WriteText(client, client->path, strlen(client->path));
        App_Write32(client, client->pageAt);
        App_Write16(client, client->pageChunk);
        result = App_Send(client);
        if (result < -1) {
            return result;
        }
        client->step = 15;
    }
    return 0;
}

int App_OnPageData(AppClient *client) {
    char path[0x20];
    u32 end;
    int length;
    u32 at;
    u32 room;
    char *out;

    if (gAppMode != APP_FAREWELL) {
        length = App_ReadText(client, path, client->pathLength);
        if (length < 0) {
            App_Fail(client, -1);
        }
        if (strncmp(path, client->path, client->pathLength) != 0) {
            return -61;
        }
        at = App_Read32(client);
        if (client->pageAt != at) {
            return -60;
        }
        end = at + client->pageChunk;
        out = gAppPage + at;
        room = gAppMode == APP_PAGE ? 0x8000 : 0x1000;
        if (end >= client->pageSize) {
            client->pageChunk = client->pageSize - at;
            if (gAppMode == APP_PAGE) {
                client->step = 18;
            } else {
                client->step = 4;
            }
        } else if (end >= room) {
            client->pageChunk = room - at;
            if (gAppMode == APP_PAGE) {
                client->step = 18;
            } else {
                client->step = 4;
            }
        } else {
            client->step = 14;
        }
        App_ReadText(client, out, client->pageChunk);
        if (length < 0) {
            App_Fail(client, -1);
        }
        client->pageAt = end;
    }
    return 0;
}

int App_SendRecord(AppClient *client) {
    u32 i;
    int result;

    App_StartMessage(client, 0x16, APP_REQUEST, 0);
    App_Write8(client, gAppRecord->unk0);
    App_Write8(client, gAppRecord->unk1);
    App_Write8(client, gAppRecord->unk2);
    App_WriteText(client, gAppRecord->name, strlen(gAppRecord->name));
    App_Write8(client, gAppRecord->unk8);
    App_Write8(client, gAppRecord->unk9);
    App_Write32(client, gAppRecord->unkC);
    App_Write32(client, gAppRecord->unk10);
    for (i = 0; i < 3; i++) {
        App_WriteText(client, gAppRecord->players[i].name, strlen(gAppRecord->players[i].name));
        App_Write8(client, gAppRecord->players[i].unk4);
        App_Write8(client, gAppRecord->players[i].unk5);
    }
    for (i = 0; i < 8; i++) {
        App_Write32(client, gAppRecord->values[i]);
    }
    result = App_Send(client);
    if (result < -1) {
        return result;
    }
    client->step = 17;
    return 0;
}

int App_OnRecordSent(AppClient *client) {
    AppHeader *header = client->header;

    client->step = 18;
    if (header->result == -1) {
        return -59;
    }
    return 0;
}

/* State 0. */
int App_Begin(AppClient *client) {
    client->result = 1;
    client->state = 1;
    client->progress = 0;
    if (gAppMode != APP_FAREWELL && gAppPage != 0) {
        gAppMode = APP_PAGE;
    }
    return 0;
}

/* State 1: looks the server's address up and connects. */
int App_Connect(AppClient *client) {
    switch (client->step) {
        case 0:
            strcpy(gWebAddress, "http://regweb.reo.capcom.sf.yav4.com/reweb/index.jsp");
            gWebPort = 100;
            strcpy(gSnapAddress, "snap01.reo.capcom.sf.yav4.com");
            gAppHost = "app01.reo.capcom.sf.yav4.com";
            gAppPort = SWAP16(36647);
            client->step++;
            client->unk2 = 0;
            client->timer = 0;
            break;
        case 1:
            client->progress = 3;
            switch (Net_FindHost(&client->unk2, &client->timer, &client->address, gAppHost)) {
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
            client->progress = 4;
            if ((client->socket = App_Open(client->address, SWAP16(gAppPort))) < 0) {
                App_Fail(client, 2);
            } else {
                client->step++;
                client->unk2 = 0;
                client->timer = WAIT;
            }
            break;
        case 3:
            client->progress = 5;
            if (--client->timer <= 0) {
                client->progress = 6;
                CpInetTcpAbort(client->socket);
                CpInetTcpDelete(&client->socket);
                App_Fail(client, 3);
            } else if (CpInetTcpGetStatus(client->socket, &gAppStatus) < 0) {
                client->progress = 7;
                CpInetTcpAbort(client->socket);
                CpInetTcpDelete(&client->socket);
                App_Fail(client, 4);
            } else if (gAppStatus.state == 4) {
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
        client->progress = 9;
        CpInetTcpAbort(client->socket);
        CpInetTcpDelete(&client->socket);
        App_Fail(client, 5);
        return 0;
    }
    if (CpInetTcpGetStatus(client->socket, &gAppStatus) < 0) {
        client->progress = 10;
        CpInetTcpAbort(client->socket);
        CpInetTcpDelete(&client->socket);
        App_Fail(client, 6);
        return 0;
    }
    if (gAppStatus.state != 4) {
        client->progress = 11;
        CpInetTcpAbort(client->socket);
        CpInetTcpDelete(&client->socket);
        App_Fail(client, 7);
        return 0;
    }
    switch (App_Receive(client)) {
        default:
            client->timer = WAIT;
            break;
        case -1:
            client->progress = 12;
            App_Fail(client, 8);
        case 0:
            return 0;
    }
    App_AfterReceive(client);
    result = 0;
    for (i = 0; i < 0x1C; i++) {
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
        case 0:
            client->progress = 16;
            break;
        case 1:
            client->progress = 20;
            break;
        case 2:
            result = App_RequestFile(client);
            client->progress = 24;
            break;
        case 3:
            client->progress = 30;
            break;
        case 4:
            result = App_RequestNotices(client);
            break;
        case 6:
            result = App_RequestNotice(client);
            break;
        case 8:
            result = App_RequestPages(client);
            client->progress = 55;
            break;
        case 9:
            client->progress = 60;
            break;
        case 10:
            client->progress = 70;
            result = App_RequestPagePart(client);
            break;
        case 11:
            client->progress = 80;
            break;
        case 12:
            client->progress = 34;
            result = App_RequestPage(client);
            break;
        case 13:
            client->progress = 40;
            break;
        case 14:
            client->progress = 44;
            result = App_RequestPageData(client);
            break;
        case 15:
            client->progress = 50;
            break;
        case 16:
            result = App_SendRecord(client);
            break;
        case 18:
            client->progress = 90;
            result = App_SendGoodbye(client);
            client->step = 20;
            break;
        case 20:
            break;
    }
    if (result < 0) {
        App_Fail(client, result);
    }
    return 0;
}

/* State 3. */
int App_Disconnect(AppClient *client) {
    client->progress = 97;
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

/* State 6: looks up the address of the lobby's server. */
int App_FindLobby(AppClient *client) {
    switch (client->step) {
        case 0:
            client->progress = 98;
            switch (gAppMode) {
                case APP_EVERYTHING:
                case APP_PAGE:
                    client->step++;
                    break;
                case APP_FAREWELL:
                    client->step += 2;
                    break;
            }
            client->unk2 = 0;
            client->timer = 0;
            break;
        case 1:
            client->progress = 99;
            switch (Net_FindHost(&client->unk2, &client->timer, &gSnapHostAddress, gSnapAddress)) {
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
            client->progress = 100;
            client->result = 3;
            client->error = 0;
            break;
    }
    return 0;
}

/* State 7: gives the command that failed. Without an error it goes back to state 6. */
int App_Stop(AppClient *client) {
    union {
        s32 word;
        u8 bytes[4];
    } command;
    AppHeader *header = client->header;

    command.word = 0;
    if (client->error == 0) {
        client->state = 6;
        client->step = 0;
        client->timer = 0;
    } else {
        command.bytes[2] = header->category;
        command.bytes[1] = header->commandHigh;
        command.bytes[0] = header->commandLow;
        client->result = 4;
    }
    return command.word;
}
