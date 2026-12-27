/* The US and PAL network library: one connection to the online server.
   The library calls itself SNAP (its client name is "SNAP-SWAN"). Its own names for functions and fields are unknown,
   so those here describe what the code does. */
#ifndef REGIONAL_NETWORK_SNAP_H
#define REGIONAL_NETWORK_SNAP_H

#include "regional/network/net_system.h"

/* Values of gSnapError. */
enum {
    SNAP_NO_CONNECTION = 100,
    SNAP_NO_BUFFER = 101,
    SNAP_NOT_SENT = 102
};

enum { SNAP_FAILED = 0x27 };

/* Bits of a message's first field above its length. */
enum {
    SNAP_TO_PLAYERS = 0x400,
    SNAP_BUNDLED = 0x800,
    SNAP_ABOUT_WORLD = 0x1000,
    SNAP_FROM_CLIENT = 0x2000,
    SNAP_CONFIRMS = 0x4000,
    SNAP_RELIABLE = 0x8000
};

/* What Snap_SetCallback's slot numbers stand for. */
enum {
    SNAP_ON_GAME_VALUE = 0x16,
    SNAP_ON_WORLD_VALUE = 0x17,
    SNAP_ON_GAME_PLAYERS = 0x18,
    SNAP_ON_WORLD_PLAYERS = 0x19,
    SNAP_ON_ALL_WORLDS = 0x1A,
    SNAP_ON_GAME_LIST = 0x1B,
    SNAP_ON_LOGIN = 0x1C,
    SNAP_ON_CREATE_WORLD = 0x1D,
    SNAP_ON_DELETE_WORLD = 0x1E,
    SNAP_ON_CREATE_GAME = 0x1F,
    SNAP_ON_DELETE_GAME = 0x20,
    SNAP_ON_ENTER_WORLD = 0x21,
    SNAP_ON_ENTER_GAME = 0x22,
    SNAP_ON_LEAVE_WORLD = 0x23,
    SNAP_ON_LEAVE_GAME = 0x24,
    SNAP_ON_SET_VALUE = 0x25,
    SNAP_ON_SET_USER_DATA = 0x26,
    SNAP_ON_USER_DATA = 0x27,
    SNAP_ON_REPORT = 0x28,
    SNAP_ON_MESSAGE_25 = 0x29,
    SNAP_ON_MESSAGE_34 = 0x2A,
    SNAP_ON_EVENT_2B = 0x2B,
    SNAP_ON_EVENT_2C = 0x2C,
    SNAP_ON_EVENT_2D = 0x2D,
    SNAP_ON_GAME_PLAYER_DATA = 0x2E,
    SNAP_ON_CREATE_LOCKED_WORLD = 0x2F,
    SNAP_ON_WORLDS_47 = 0x30,
    SNAP_ON_WORLD_LIST = 0x31,
    SNAP_ON_FILTERED_GAMES = 0x32,
    SNAP_CALLBACK_COUNT = 0x33
};

/* What a callback is told about the message: ten bits of length, who it concerns and the request it answers. */
typedef struct SnapResult {
    u8 status;
    u8 more;
    u16 left;
    u16 length;
    u16 type;
    u32 session;
    u32 sequence;
} SnapResult;

typedef void (*SnapCallback)(SnapResult *result, void *data);

/* Messages to send, with the time the last packet went out and how long to wait after it.
   The queue of messages that wait to be confirmed keeps the number of the last one and a count there. */
typedef struct SnapSendQueue {
    u32 last;
    u32 wait;
    NetList list;
} SnapSendQueue;

typedef struct SnapReceiveQueue {
    u32 sequence;
    NetList list;
} SnapReceiveQueue;

/* What the client sends again to move on to the server it is given at login. */
typedef struct SnapLogin {
    u32 hostAddress;
    s32 dataSize;
    u32 unk8;
    u16 localPort;
    u16 rate;
    char product[0x10];
    u32 version;
    u32 ticketSize;
    u8 ticket[0x100];
    u8 data[0x2D8];
} SnapLogin;

typedef struct SnapTraffic {
    s32 packetsReceived;
    s32 buffersMissing;
    s32 packetsRead;
    s32 packetsRefused;
    s32 emptyReads;
    s32 sendChecks;
    s32 sendsDelayed;
    s32 nothingToSend;
    s32 sends;
} SnapTraffic;

typedef struct SnapStats {
    NetPoolStats pool;
    SnapTraffic traffic;
} SnapStats;

enum { SNAP_LOGGED_OUT, SNAP_LOGGING_IN, SNAP_MOVING, SNAP_MOVED };

typedef struct Snap {
    s32 socket;
    s32 receiveSocket;
    u16 unk8;
    u16 localPort;
    u32 sendSequence;
    u32 receiveSequence;
    char host[0x28];
    u32 hostAddress;
    /* In bytes a millisecond. */
    s32 rate;
    u32 session;
    NetSocketAddress server;
    SnapSendQueue *unconfirmed;
    SnapReceiveQueue *received;
    SnapSendQueue *waiting;
    s32 userDataSize;
    NetList ready;
    u32 stateTime;
    u32 state;
    SnapLogin login;
    char password[0x28];
    char name[0x28];
    char clientName[0x28];
    u32 now;
    u32 nextAddress;
    s32 nextPort;
    s32 userId;
    s32 error;
    s32 latency;
    s32 firstLatency;
    s32 maxRetries;
    u32 timeout;
    NetPool *pool;
    SnapTraffic traffic;
    SnapCallback callbacks[SNAP_CALLBACK_COUNT];
    /* The number the next request of each kind gets. */
    u8 createWorldCount;
    u8 deleteWorldCount;
    u8 createGameCount;
    u8 deleteGameCount;
    u8 enterWorldCount;
    u8 enterGameCount;
    u8 leaveWorldCount;
    u8 leaveGameCount;
    u8 setValueCount;
    u8 gameValueCount;
    u8 worldValueCount;
    u8 setUserDataCount;
    u8 userDataCount;
    u8 reportCount;
} Snap;

/* One term of a list filter: a tag, and in the kind's top three bits the type of the value it is compared with. */
typedef struct SnapFilter {
    u32 tag;
    u32 kind;
    void *value;
} SnapFilter;

enum { SNAP_FILTER_WORD, SNAP_FILTER_TWO_WORDS, SNAP_FILTER_NAME };

typedef struct SnapPlayers {
    u32 count;
    u32 *ids;
} SnapPlayers;

/* What the server sends. Names are known only where the text or the requests show them. */
enum { SNAP_NAME_VALUE = 0x4E414D45 }; /* 'NAME', the one value that is text */

typedef struct SnapReply {
    u32 request;
    u32 error;
} SnapReply;

typedef struct SnapFourWords {
    u32 word0;
    u32 word4;
    u32 word8;
    u32 wordC;
} SnapFourWords;

typedef struct SnapValue {
    u32 id;
    u32 tag;
    u32 value;
} SnapValue;

typedef struct SnapValueReply {
    SnapReply reply;
    u32 tag;
    u32 value;
} SnapValueReply;

typedef struct SnapNewId {
    SnapReply reply;
    u32 id;
} SnapNewId;

typedef struct SnapPlayer {
    char name[0x10];
    u32 id;
    u32 dataSize;
    u8 data[0];
} SnapPlayer;

typedef struct SnapPlayerData {
    char name[0x10];
    u32 id;
    u32 unk14;
    u32 dataSize;
    u8 data[0];
} SnapPlayerData;

typedef struct SnapWorld {
    char name[0x10];
    s32 unk10;
    s32 unk14;
    u32 id;
} SnapWorld;

typedef struct SnapGame {
    char name[0x10];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u32 id;
} SnapGame;

typedef struct SnapWorldEntry {
    char name[0x10];
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
} SnapWorldEntry;

typedef struct SnapGameEntry {
    char name[0x10];
    u32 id;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u32 value;
} SnapGameEntry;

typedef struct SnapReport {
    char name[0x10];
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 dataSize;
    u8 data[0];
} SnapReport;

typedef struct SnapNotice {
    char name[0x10];
    u32 id;
} SnapNotice;

/* The start of every list. The entries follow it. */
typedef struct SnapList {
    u32 id;
    s32 more;
    s32 count;
    u8 entries[0];
} SnapList;

/* Lists with more entries than this are damaged. */
#define SNAP_LIST_MOST 0x37C

/* The server's answer to the login, encrypted with the password. */
typedef struct SnapWelcome {
    char name[0x28];
    u32 nextAddress;
    u32 nextPort;
    u32 port;
    u32 ticketSize;
    s32 userId;
    u8 ticket[0x104];
} SnapWelcome;

/* A new password, encrypted with the old one, and a text for the client to send back. */
typedef struct SnapNewKey {
    u32 port;
    u32 hashSize;
    u8 hash[0x80];
    u32 keySize;
    u32 answerSize;
    u32 unk90;
    u8 key[0x80];
} SnapNewKey;

/* Only connection 1 is used. */
extern Snap *gSnapConnections[];
extern s32 gSnapError;

SnapCallback Snap_SetCallback(s32 connection, s32 slot, SnapCallback callback);
void Snap_SetServer(Snap *snap, u32 address, u16 port);
NetBuffer *Snap_NewMessage(Snap *snap, s32 size);
NetBuffer *Snap_NewLargeMessage(Snap *snap);
s32 Snap_Time(void);
s32 Snap_SendDisconnect(Snap *snap);
void Snap_SendMove(Snap *snap);
s32 Snap_Send(Snap *snap, NetBuffer *message, u16 type, u16 size, u8 number, u8 sequence);

s32 SnapOptions_Clear(void *options);
s32 SnapOptions_Set(void *options, s16 tag, s32 value);
s32 SnapOptions_Size(void *options);
void Snap_LoginTimedOut(Snap *snap);
void Snap_Handle(Snap *snap, NetBuffer *message);
s32 SnapOptions_ToNetwork(void *options);
s32 SnapOptions_ToHost(void *options);
s32 SnapOptions_Get(void *options, s16 tag, s32 *value);

void Snap_UpdateLatency(s32 *latency, s32 now, s32 firstSent, s32 answeredSent, s32 sendCount, s32 unused);

SnapSendQueue *SnapSendQueue_Create(s32 size);
void SnapSendQueue_Delete(Snap *snap, SnapSendQueue *queue);
SnapReceiveQueue *SnapReceiveQueue_Create(s32 size);
s32 SnapReceiveQueue_Delete(Snap *snap, SnapReceiveQueue *queue);
s32 SnapSendQueue_AddMarker(Snap *snap, SnapSendQueue *queue, u32 owner);
void SnapSendQueue_Confirm(Snap *snap, SnapSendQueue *queue, u32 number, s32 size);
s32 Snap_MoveReceived(Snap *snap);

char *strcpy(char *to, const char *from);
char *strncpy(char *to, const char *from, u32 size);
u32 strlen(const char *text);
void *memset(void *to, s32 value, u32 size);
void bzero(void *to, u32 size);

#endif
