// cc: ee-gcc2.96 -O0 -g -G8 -I.
/* The requests a game sends to the online server: worlds (lobbies), games (rooms), players and their data.
   A request returns -1 and sets gSnapError when it could not be sent. Its answer arrives later, through the callback.
   What a message number means comes from the data it carries and from how the lobby uses it. Where that says too
   little, the name has the number. */
#include "regional/network/snap.h"

s32 gSnapError;

typedef __builtin_va_list va_list;
#define va_start(list, last) __builtin_stdarg_start(list, last)
#define va_arg(list, type) __builtin_va_arg(list, type)

#define FAIL(reason) \
    { \
        gSnapError = (reason); \
        return -1; \
    }

#define FIND_CONNECTION(snap, connection) \
    if ((connection) != 1 || gSnapConnections[connection] == 0) \
        FAIL(SNAP_NO_CONNECTION) \
    (snap) = gSnapConnections[connection]

#define FIND_OPEN_CONNECTION(snap, connection) \
    FIND_CONNECTION(snap, connection); \
    if ((snap)->error != 0) \
        FAIL(SNAP_NOT_SENT)

#define NEW_MESSAGE(message, snap, size) \
    (message) = Snap_NewMessage(snap, size); \
    if ((message) == 0) \
        FAIL(SNAP_NO_BUFFER)

#define EXTEND_MESSAGE(data, snap, message, size) \
    (data) = NetBuffer_Extend(message, size); \
    if ((data) == 0) { \
        NetPool_Return((snap)->pool, message); \
        FAIL(SNAP_NO_BUFFER) \
    }

enum {
    TO_WORLD = SNAP_RELIABLE | SNAP_FROM_CLIENT | SNAP_ABOUT_WORLD,
    TO_GAME = SNAP_RELIABLE | SNAP_FROM_CLIENT
};

typedef struct SnapHello {
    char name[0x28];
    char extra[0x3C];
    u32 version;
    u32 zero;
    u32 hostAddress;
    u32 localPort;
    u32 rate;
    u8 options[14];
} SnapHello;

typedef struct SnapNewWorld {
    char name[0x10];
    char password[0x10];
    u32 limit;
    u32 kind;
} SnapNewWorld;

typedef struct SnapNewGame {
    char name[0x10];
    u32 limit;
    char password[0x10];
    u32 observers;
    u32 kind;
} SnapNewGame;

typedef struct SnapEnterWorld {
    u32 world;
    char password[0x10];
} SnapEnterWorld;

typedef struct SnapEnterGame {
    u32 game;
    u32 value;
    char password[0x10];
} SnapEnterGame;

typedef struct SnapWatch {
    u32 id;
    u32 tag;
} SnapWatch;

#define LOGIN_PORT 9090

/* Starts the login. The rest of it happens in Snap_Update, and the callback gets the result. */
s32 Snap_Login(s32 connection, char *name, char *password, char *extra, char *product, char *server, u32 version,
               s32 dataSize, void *data, u32 rights, SnapCallback callback) {
    SnapLogin *login;
    Snap *snap = 0;
    NetBuffer *message;
    SnapHello *hello;
    u8 *position;
    u32 address;
    s32 size;

    if (connection != 1 || gSnapConnections[connection] == 0) {
        gSnapError = SNAP_NO_CONNECTION;
        return -1;
    }
    snap = gSnapConnections[connection];
    snap->latency = snap->firstLatency;
    snap->timeout = snap->latency * 32 + 4000;
    address = Net_ParseAddress(server);
    Snap_SetServer(snap, address, LOGIN_PORT);
    login = &snap->login;
    position = (u8 *)login;
    bzero(position, 0x128);
    login->hostAddress = snap->hostAddress;
    login->dataSize = dataSize;
    login->unk8 = SWAP32(rights);
    login->localPort = SWAP16(snap->localPort);
    login->rate = SWAP16((u16)snap->rate);
    strcpy(login->product, product);
    login->version = SWAP32(version);
    snap->userDataSize = dataSize;
    if (dataSize != 0) {
        position += 0x128;
        memcpy(position, data, dataSize);
    }
    message = Snap_NewMessage(snap, 0x86);
    if (message == 0) {
        gSnapError = SNAP_NO_BUFFER;
        return -1;
    }
    strncpy(snap->password, password, sizeof(snap->password));
    strncpy(snap->name, name, sizeof(snap->name));
    hello = NetBuffer_Extend(message, 0x86);
    if (hello == 0) {
        NetPool_Return(snap->pool, message);
        gSnapError = SNAP_NO_BUFFER;
        return -1;
    }
    strncpy(hello->name, name, sizeof(hello->name));
    if (extra != 0) {
        if (extra[0] == 0) {
            hello->extra[0] = 0;
        } else {
            strncpy(hello->extra, extra, sizeof(hello->extra));
        }
    } else {
        hello->extra[0] = 0;
    }
    hello->version = Net_HostToNetwork32(version);
    hello->zero = Net_HostToNetwork32(0);
    hello->hostAddress = snap->hostAddress;
    hello->localPort = Net_HostToNetwork32(snap->localPort);
    hello->rate = Net_HostToNetwork32(snap->rate);
    SnapOptions_Clear(hello->options);
    SnapOptions_Set(hello->options, 'LC', snap->latency);
    SnapOptions_Set(hello->options, 'MR', snap->maxRetries);
    size = SnapOptions_Size(hello->options);
    SnapOptions_ToNetwork(hello->options);
    if (Snap_Send(snap, message, SNAP_FROM_CLIENT | SNAP_ABOUT_WORLD, size + 0x78, 0x2C, 0) != 0) {
        gSnapError = SNAP_NOT_SENT;
        return -1;
    }
    snap->state = SNAP_LOGGING_IN;
    snap->stateTime = Snap_Time();
    Snap_SetCallback(connection, SNAP_ON_LOGIN, callback);
    return 0;
}

/* The value is any number of bytes long. */
typedef struct SnapNewValue {
    u32 tag;
    u32 value;
} SnapNewValue;

typedef struct SnapMessage25 {
    char name[0x10];
    s32 first;
    s32 second;
} SnapMessage25;

typedef struct SnapFilterHeader {
    u32 limit;
    u8 count;
} SnapFilterHeader;

s32 Snap_SendDisconnect(Snap *snap) {
    NetBuffer *message;

    NEW_MESSAGE(message, snap, 0);
    if (snap->error != 0)
        FAIL(SNAP_NOT_SENT)
    if (Snap_Send(snap, message, TO_WORLD, 0, 2, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

s32 Snap_UserId(s32 connection) {
    Snap *snap = 0;

    FIND_CONNECTION(snap, connection);
    return snap->userId;
}

s32 Snap_Disconnect(s32 connection) {
    Snap *snap = 0;

    FIND_CONNECTION(snap, connection);
    return Snap_SendDisconnect(snap);
}

s32 Snap_CreateWorld(s32 connection, char *name, SnapCallback callback) {
    char *data;
    NetBuffer *message;
    Snap *snap = 0;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 0x10);
    EXTEND_MESSAGE(data, snap, message, 0x10);
    strcpy(data, name);
    if (Snap_Send(snap, message, TO_WORLD, 0x10, 3, snap->createWorldCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_CREATE_WORLD, callback);
    sequence = snap->createWorldCount++;
    return sequence;
}

s32 Snap_CreateLockedWorld(s32 connection, char *name, char *password, u16 limit, u32 kind, SnapCallback callback) {
    SnapNewWorld *data;
    NetBuffer *message;
    Snap *snap = 0;
    s32 sequence;
    s32 error;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, sizeof(SnapNewWorld));
    EXTEND_MESSAGE(data, snap, message, sizeof(SnapNewWorld));
    strncpy(data->name, name, sizeof(data->name));
    data->name[sizeof(data->name) - 1] = 0;
    data->password[0] = 0;
    if (password != 0) {
        strncpy(data->password, password, sizeof(data->password));
        data->password[sizeof(data->password) - 1] = 0;
    }
    data->limit = limit;
    data->limit = Net_HostToNetwork32(data->limit);
    data->kind = Net_HostToNetwork32(kind);
    error = Snap_Send(snap, message, TO_WORLD, sizeof(SnapNewWorld), 0x46, snap->createWorldCount);
    if (error != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_CREATE_LOCKED_WORLD, callback);
    sequence = snap->createWorldCount++;
    return sequence;
}

s32 Snap_DeleteWorld(s32 connection, u32 world, SnapCallback callback) {
    NetBuffer *message;
    u32 *data;
    Snap *snap = 0;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 4);
    EXTEND_MESSAGE(data, snap, message, 4);
    *data = SWAP32(world);
    if (Snap_Send(snap, message, TO_WORLD, 4, 5, snap->deleteWorldCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_DELETE_WORLD, callback);
    sequence = snap->deleteWorldCount++;
    return sequence;
}

s32 Snap_CreateGame(s32 connection, char *name, char *password, u16 limit, u16 observers, u32 kind,
                    SnapCallback callback) {
    SnapNewGame *data;
    NetBuffer *message;
    Snap *snap = 0;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, sizeof(SnapNewGame));
    EXTEND_MESSAGE(data, snap, message, sizeof(SnapNewGame));
    strcpy(data->name, name);
    data->limit = SWAP32(limit);
    if (password != 0) {
        strcpy(data->password, password);
    } else {
        data->password[0] = 0;
    }
    data->observers = SWAP32(observers);
    data->kind = SWAP32(kind);
    if (Snap_Send(snap, message, TO_WORLD, sizeof(SnapNewGame), 4, snap->createGameCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_CREATE_GAME, callback);
    sequence = snap->createGameCount++;
    return sequence;
}

s32 Snap_DeleteGame(s32 connection, u32 game, SnapCallback callback) {
    NetBuffer *message;
    u32 *data;
    s32 sequence;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 4);
    EXTEND_MESSAGE(data, snap, message, 4);
    *data = SWAP32(game);
    if (Snap_Send(snap, message, TO_GAME, 4, 5, snap->deleteGameCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_DELETE_GAME, callback);
    sequence = snap->deleteGameCount++;
    return sequence;
}

s32 Snap_EnterWorld(s32 connection, u32 world, SnapCallback callback) {
    NetBuffer *message;
    u32 *data;
    Snap *snap = 0;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 4);
    EXTEND_MESSAGE(data, snap, message, 4);
    *data = SWAP32(world);
    if (Snap_Send(snap, message, TO_WORLD, 4, 6, snap->enterWorldCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_ENTER_WORLD, callback);
    sequence = snap->enterWorldCount++;
    return sequence;
}

s32 Snap_EnterLockedWorld(s32 connection, u32 world, char *password, SnapCallback callback) {
    NetBuffer *message;
    SnapEnterWorld *data;
    Snap *snap = 0;
    s32 result;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, sizeof(SnapEnterWorld));
    EXTEND_MESSAGE(data, snap, message, sizeof(SnapEnterWorld));
    data->world = Net_HostToNetwork32(world);
    data->password[0] = 0;
    if (password != 0) {
        strncpy(data->password, password, sizeof(data->password));
        data->password[sizeof(data->password) - 1] = 0;
    }
    result = Snap_Send(snap, message, TO_WORLD, sizeof(SnapEnterWorld), 6, snap->enterWorldCount);
    if (result != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_ENTER_WORLD, callback);
    result = snap->enterWorldCount++;
    return result;
}

s32 Snap_EnterGame(s32 connection, u32 game, char *password, s32 value, SnapCallback callback) {
    NetBuffer *message;
    SnapEnterGame *data;
    Snap *snap = 0;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, sizeof(SnapEnterGame));
    EXTEND_MESSAGE(data, snap, message, sizeof(SnapEnterGame));
    data->game = SWAP32(game);
    data->value = SWAP32(value);
    if (password != 0) {
        strcpy(data->password, password);
    } else {
        data->password[0] = 0;
    }
    if (Snap_Send(snap, message, TO_GAME, sizeof(SnapEnterGame), 6, snap->enterGameCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_ENTER_GAME, callback);
    sequence = snap->enterGameCount++;
    return sequence;
}

s32 Snap_LeaveWorld(s32 connection, SnapCallback callback) {
    NetBuffer *message;
    Snap *snap = 0;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 0);
    if (Snap_Send(snap, message, TO_WORLD, 0, 7, snap->leaveWorldCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_LEAVE_WORLD, callback);
    sequence = snap->leaveWorldCount++;
    return sequence;
}

s32 Snap_LeaveGame(s32 connection, SnapCallback callback) {
    NetBuffer *message;
    Snap *snap = 0;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 0);
    if (Snap_Send(snap, message, TO_GAME, 0, 7, snap->leaveGameCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_LEAVE_GAME, callback);
    sequence = snap->leaveGameCount++;
    return sequence;
}

/* The value goes out as it is when the tag is 'NAME', and as a number otherwise. */
s32 Snap_SetGameValue(s32 connection, u32 tag, void *value, s32 size, u16 flags, SnapCallback callback) {
    NetBuffer *message;
    Snap *snap = 0;
    SnapNewValue *data;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, size + 4);
    EXTEND_MESSAGE(data, snap, message, size + 4);
    data->tag = SWAP32(tag);
    memcpy(&data->value, value, size);
    if (tag != 'NAME') {
        data->value = SWAP32(data->value);
    }
    if (Snap_Send(snap, message, TO_GAME | flags, size + 4, 8, snap->setValueCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_SET_VALUE, callback);
    sequence = snap->setValueCount++;
    return sequence;
}

s32 Snap_WatchGameValue(s32 connection, u32 game, u32 tag, SnapCallback callback) {
    NetBuffer *message;
    Snap *snap = 0;
    SnapWatch *data;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, sizeof(SnapWatch));
    EXTEND_MESSAGE(data, snap, message, sizeof(SnapWatch));
    data->id = SWAP32(game);
    data->tag = SWAP32(tag);
    if (Snap_Send(snap, message, TO_GAME, sizeof(SnapWatch), 9, snap->gameValueCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_GAME_VALUE, callback);
    sequence = snap->gameValueCount++;
    return sequence;
}

s32 Snap_WatchWorldValue(s32 connection, u32 world, u32 tag, SnapCallback callback) {
    NetBuffer *message;
    Snap *snap = 0;
    SnapWatch *data;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, sizeof(SnapWatch));
    EXTEND_MESSAGE(data, snap, message, sizeof(SnapWatch));
    data->id = SWAP32(world);
    data->tag = SWAP32(tag);
    if (Snap_Send(snap, message, TO_WORLD, sizeof(SnapWatch), 9, snap->worldValueCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_WORLD_VALUE, callback);
    sequence = snap->worldValueCount++;
    return sequence;
}

s32 Snap_RequestGameList(s32 connection, u32 world, SnapCallback callback) {
    NetBuffer *message;
    Snap *snap = 0;
    u32 *data;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 4);
    EXTEND_MESSAGE(data, snap, message, 4);
    *data = SWAP32(world);
    if (Snap_Send(snap, message, TO_WORLD, 4, 0xB, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_GAME_LIST, callback);
    return 0;
}

s32 Snap_RequestAllWorlds(s32 connection, SnapCallback callback) {
    NetBuffer *message;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 0);
    if (Snap_Send(snap, message, TO_WORLD, 0, 0xE, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_ALL_WORLDS, callback);
    return 0;
}

s32 Snap_RequestWorlds47(s32 connection, SnapCallback callback) {
    NetBuffer *message;
    Snap *snap = 0;
    s32 error;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 0);
    error = Snap_Send(snap, message, TO_WORLD, 0, 0x47, 0);
    if (error != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_WORLDS_47, callback);
    return 0;
}

s32 Snap_RequestWorldPlayers(s32 connection, u32 world, SnapCallback callback) {
    NetBuffer *message;
    u32 *data;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 4);
    EXTEND_MESSAGE(data, snap, message, 4);
    *data = SWAP32(world);
    if (Snap_Send(snap, message, TO_WORLD, 4, 0xA, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_WORLD_PLAYERS, callback);
    return 0;
}

s32 Snap_RequestGamePlayers(s32 connection, u32 game, SnapCallback callback) {
    NetBuffer *message;
    u32 *data;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 4);
    EXTEND_MESSAGE(data, snap, message, 4);
    *data = SWAP32(game);
    if (Snap_Send(snap, message, TO_GAME, 4, 0xA, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_GAME_PLAYERS, callback);
    return 0;
}

s32 Snap_RequestGamePlayerData(s32 connection, u32 game, SnapCallback callback) {
    NetBuffer *message;
    u32 *data;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 4);
    EXTEND_MESSAGE(data, snap, message, 4);
    *data = SWAP32(game);
    if (Snap_Send(snap, message, TO_GAME, 4, 0x43, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_GAME_PLAYER_DATA, callback);
    return 0;
}

/* Replaces the player's own data, whose size was fixed at login. */
s32 Snap_SetUserData(s32 connection, void *userData, SnapCallback callback) {
    NetBuffer *message;
    void *data;
    Snap *snap = 0;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, snap->userDataSize);
    EXTEND_MESSAGE(data, snap, message, snap->userDataSize);
    memcpy(data, userData, snap->userDataSize);
    if (Snap_Send(snap, message, TO_GAME, snap->userDataSize, 0xC, snap->setUserDataCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_SET_USER_DATA, callback);
    sequence = snap->setUserDataCount++;
    return sequence;
}

s32 Snap_RequestUserData(s32 connection, u32 user, SnapCallback callback) {
    NetBuffer *message;
    u32 *data;
    Snap *snap = 0;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 4);
    EXTEND_MESSAGE(data, snap, message, 4);
    *data = SWAP32(user);
    if (Snap_Send(snap, message, TO_GAME, 4, 0xD, snap->userDataCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_USER_DATA, callback);
    sequence = snap->userDataCount++;
    return sequence;
}

s32 Snap_SendReliable(s32 connection, void *data, s32 size, u16 flags) {
    NetBuffer *message;
    void *out;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, size);
    EXTEND_MESSAGE(out, snap, message, size);
    memcpy(out, data, size);
    if (Snap_Send(snap, message, TO_GAME | SNAP_TO_PLAYERS | flags, size, 0xF, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

/* The ids of the players follow count. */
s32 Snap_SendReliableTo(s32 connection, void *data, s32 size, u16 flags, s32 count, ...) {
    va_list args;
    NetBuffer *message;
    u32 *out;
    u32 id;
    Snap *snap = 0;
    s32 i;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, count * 4 + size + 4);
    va_start(args, count);
    EXTEND_MESSAGE(out, snap, message, count * 4 + size + 4);
    *out++ = SWAP32(count);
    for (i = 0; i < count; i++) {
        id = va_arg(args, u32);
        *out++ = SWAP32(id);
    }
    memcpy(out, data, size);
    if (Snap_Send(snap, message, TO_GAME | SNAP_TO_PLAYERS | flags, size + count * 4 + 4, 0x10, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

s32 Snap_SendReliableToList(s32 connection, void *data, s32 size, u16 flags, SnapPlayers *players) {
    NetBuffer *message;
    u32 *out;
    Snap *snap = 0;
    s32 i;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, players->count * 4 + size + 4);
    EXTEND_MESSAGE(out, snap, message, players->count * 4 + size + 4);
    *out++ = SWAP32(players->count);
    for (i = 0; i < (s32)players->count; i++) {
        *out++ = SWAP32(players->ids[i]);
    }
    memcpy(out, data, size);
    if (Snap_Send(snap, message, TO_GAME | SNAP_TO_PLAYERS | flags, size + players->count * 4 + 4, 0x10, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

s32 Snap_SendMessage32(s32 connection, void *data, s32 size) {
    NetBuffer *message;
    void *out;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, size);
    EXTEND_MESSAGE(out, snap, message, size);
    memcpy(out, data, size);
    if (Snap_Send(snap, message, SNAP_FROM_CLIENT, size, 0x32, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

s32 Snap_SendToEveryone(s32 connection, u16 flags, void *data, s32 size) {
    NetBuffer *message;
    void *out;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, size);
    EXTEND_MESSAGE(out, snap, message, size);
    memcpy(out, data, size);
    if (Snap_Send(snap, message, SNAP_FROM_CLIENT | flags, size, 0xF, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

/* The ids of the players follow count. A message that does not fit is not noticed here. */
s32 Snap_SendTo(s32 connection, u16 flags, void *data, s32 size, s32 count, ...) {
    va_list args;
    NetBuffer *message;
    u32 *out;
    u32 id;
    Snap *snap = 0;
    s32 i;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, count * 4 + size + 4);
    va_start(args, count);
    out = NetBuffer_Extend(message, count * 4 + size + 4);
    *out++ = SWAP32(count);
    for (i = 0; i < count; i++) {
        id = va_arg(args, u32);
        *out++ = SWAP32(id);
    }
    memcpy(out, data, size);
    if (Snap_Send(snap, message, SNAP_FROM_CLIENT | flags, size + count * 4 + 4, 0x10, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

s32 Snap_SendToList(s32 connection, u16 flags, void *data, s32 size, SnapPlayers *players) {
    NetBuffer *message;
    u32 *out;
    Snap *snap = 0;
    s32 i;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, players->count * 4 + size + 4);
    EXTEND_MESSAGE(out, snap, message, players->count * 4 + size + 4);
    *out++ = SWAP32(players->count);
    for (i = 0; i < (s32)players->count; i++) {
        *out++ = SWAP32(players->ids[i]);
    }
    memcpy(out, data, size);
    if (Snap_Send(snap, message, SNAP_FROM_CLIENT | flags, size + players->count * 4 + 4, 0x10, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

s32 Snap_SendMessage12(s32 connection) {
    NetBuffer *message;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 0);
    if (Snap_Send(snap, message, SNAP_FROM_CLIENT, 0, 0x12, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

s32 Snap_SendMessage13(s32 connection) {
    NetBuffer *message;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 0);
    if (Snap_Send(snap, message, SNAP_FROM_CLIENT, 0, 0x13, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

s32 Snap_SendMessage11(s32 connection, u16 flags, void *data, s32 size) {
    NetBuffer *message;
    void *out;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, size);
    EXTEND_MESSAGE(out, snap, message, size);
    memcpy(out, data, size);
    if (Snap_Send(snap, message, SNAP_FROM_CLIENT | flags, size, 0x11, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

s32 Snap_SendReport(s32 connection, u16 flags, void *data, s32 size, SnapCallback callback) {
    NetBuffer *message;
    void *out;
    Snap *snap = 0;
    s32 sequence;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, size);
    EXTEND_MESSAGE(out, snap, message, size);
    memcpy(out, data, size);
    if (Snap_Send(snap, message, SNAP_FROM_CLIENT | flags, size, 0x14, snap->reportCount) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_REPORT, callback);
    sequence = snap->reportCount++;
    return sequence;
}

s32 Snap_SendMessage25(s32 connection, char *name, s32 first, s32 second, SnapCallback callback) {
    SnapMessage25 *data;
    NetBuffer *message;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, sizeof(SnapMessage25));
    data = NetBuffer_Extend(message, sizeof(SnapMessage25));
    strncpy(data->name, name, sizeof(data->name));
    data->first = SWAP32(first);
    data->second = SWAP32(second);
    if (Snap_Send(snap, message, TO_WORLD, sizeof(SnapMessage25), 0x25, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_MESSAGE_25, callback);
    return 0;
}

s32 Snap_SendMessage34(s32 connection, char *text, SnapCallback callback) {
    char *data;
    NetBuffer *message;
    Snap *snap = 0;
    u32 length;

    FIND_OPEN_CONNECTION(snap, connection);
    length = strlen(text);
    if (length > 0x368) {
        length = 0x368;
    }
    NEW_MESSAGE(message, snap, length);
    EXTEND_MESSAGE(data, snap, message, length);
    strncpy(data, text, length);
    if (Snap_Send(snap, message, TO_WORLD, length, 0x34, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_MESSAGE_34, callback);
    return 0;
}

s32 Snap_SetEventCallback2B(s32 connection, SnapCallback callback) {
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    Snap_SetCallback(connection, SNAP_ON_EVENT_2B, callback);
    return 0;
}

s32 Snap_SetEventCallback2C(s32 connection, SnapCallback callback) {
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    Snap_SetCallback(connection, SNAP_ON_EVENT_2C, callback);
    return 0;
}

s32 Snap_SetEventCallback2D(s32 connection, SnapCallback callback) {
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    Snap_SetCallback(connection, SNAP_ON_EVENT_2D, callback);
    return 0;
}

s32 Snap_SendMessage3E(s32 connection, void *data, u32 size) {
    void *out;
    NetBuffer *message;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    if (size >= 0x36C) {
        size = 0x36C;
    }
    NEW_MESSAGE(message, snap, size);
    EXTEND_MESSAGE(out, snap, message, size);
    memcpy(out, data, size);
    if (Snap_Send(snap, message, TO_WORLD, size, 0x3E, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

/* The buffer is asked for without the four bytes of the id. */
s32 Snap_SendMessage3F(s32 connection, u32 id, void *data, u32 size) {
    u8 *out;
    NetBuffer *message;
    Snap *snap = 0;

    FIND_OPEN_CONNECTION(snap, connection);
    if (size >= 0x368) {
        size = 0x368;
    }
    NEW_MESSAGE(message, snap, size);
    EXTEND_MESSAGE(out, snap, message, size);
    memcpy(out, &id, 4);
    memcpy(out + 4, data, size);
    if (Snap_Send(snap, message, TO_WORLD, size + 4, 0x3F, 0) != 0)
        FAIL(SNAP_NOT_SENT)
    return 0;
}

/* Up to 32 filter terms, ended by a tag of 0. */
s32 Snap_RequestWorldList(s32 connection, SnapFilter *filter, u32 limit, SnapCallback callback) {
    NetBuffer *message;
    Snap *snap = 0;
    s32 error;
    SnapFilterHeader *header;
    u8 *out;
    u32 tag;
    u32 value;
    s32 type;
    s32 i;
    s32 size;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 0x2A8);
    EXTEND_MESSAGE(header, snap, message, sizeof(SnapFilterHeader));
    header->limit = Net_HostToNetwork32(limit);
    for (i = 0; i < 32; i++) {
        if (filter[i].tag == 0) {
            break;
        }
        type = filter[i].kind >> 5;
        size = 5;
        switch (type) {
            case SNAP_FILTER_NAME:
                size += 0x10;
                break;
            case SNAP_FILTER_TWO_WORDS:
                size += 8;
                break;
            case SNAP_FILTER_WORD:
            default:
                size += 4;
                break;
        }
        EXTEND_MESSAGE(out, snap, message, size);
        tag = Net_HostToNetwork32(filter[i].tag);
        memcpy(out, &tag, 4);
        out += 4;
        *out++ = filter[i].kind;
        switch (type) {
            case SNAP_FILTER_NAME:
                memset(out, 0, 0x10);
                strncpy((char *)out, filter[i].value, 0x10);
                out += 0x10;
                break;
            case SNAP_FILTER_TWO_WORDS:
                value = *(u32 *)filter[i].value;
                value = Net_HostToNetwork32(value);
                memcpy(out, &value, 4);
                out += 4;
                value = *((u32 *)filter[i].value + 1);
                value = Net_HostToNetwork32(value);
                memcpy(out, &value, 4);
                out += 4;
                break;
            case SNAP_FILTER_WORD:
            default:
                value = *(u32 *)filter[i].value;
                value = Net_HostToNetwork32(value);
                memcpy(out, &value, 4);
                out += 4;
                break;
        }
    }
    header->count = i;
    error = Snap_Send(snap, message, TO_WORLD, NetNode_Length(&message->node) - 0x10, 0x48, 0);
    if (error != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_WORLD_LIST, callback);
    return 0;
}

s32 Snap_RequestFilteredGameList(s32 connection, SnapFilter *filter, u32 limit, SnapCallback callback) {
    NetBuffer *message;
    Snap *snap = 0;
    s32 error;
    SnapFilterHeader *header;
    u8 *out;
    u32 tag;
    u32 value;
    s32 type;
    s32 i;
    s32 size;

    FIND_OPEN_CONNECTION(snap, connection);
    NEW_MESSAGE(message, snap, 0x2A8);
    EXTEND_MESSAGE(header, snap, message, sizeof(SnapFilterHeader));
    header->limit = Net_HostToNetwork32(limit);
    for (i = 0; i < 32; i++) {
        if (filter[i].tag == 0) {
            break;
        }
        type = filter[i].kind >> 5;
        size = 5;
        switch (type) {
            case SNAP_FILTER_NAME:
                size += 0x10;
                break;
            case SNAP_FILTER_TWO_WORDS:
                size += 8;
                break;
            case SNAP_FILTER_WORD:
            default:
                size += 4;
                break;
        }
        EXTEND_MESSAGE(out, snap, message, size);
        tag = Net_HostToNetwork32(filter[i].tag);
        memcpy(out, &tag, 4);
        out += 4;
        *out++ = filter[i].kind;
        switch (type) {
            case SNAP_FILTER_NAME:
                memset(out, 0, 0x10);
                strncpy((char *)out, filter[i].value, 0x10);
                out += 0x10;
                break;
            case SNAP_FILTER_TWO_WORDS:
                value = *(u32 *)filter[i].value;
                value = Net_HostToNetwork32(value);
                memcpy(out, &value, 4);
                out += 4;
                value = *((u32 *)filter[i].value + 1);
                value = Net_HostToNetwork32(value);
                memcpy(out, &value, 4);
                out += 4;
                break;
            case SNAP_FILTER_WORD:
            default:
                value = *(u32 *)filter[i].value;
                value = Net_HostToNetwork32(value);
                memcpy(out, &value, 4);
                out += 4;
                break;
        }
    }
    header->count = i;
    error = Snap_Send(snap, message, TO_WORLD, NetNode_Length(&message->node) - 0x10, 0x49, 0);
    if (error != 0)
        FAIL(SNAP_NOT_SENT)
    Snap_SetCallback(connection, SNAP_ON_FILTERED_GAMES, callback);
    return 0;
}
