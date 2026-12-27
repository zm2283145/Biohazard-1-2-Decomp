// cc: ee-gcc2.96 -O0 -g -G8 -I.
/* The US and PAL network library: what it does with each message from the server.
   Every function here that ends in ToHost turns the numbers of one kind of message around, in place. */
#include "regional/network/snap.h"
#include "regional/network/net_cipher.h"

s32 strcmp(const char *a, const char *b);
s32 sprintf(char *to, const char *format, ...);

static void SnapNotice_ToHost(SnapNotice *notice) {
    notice->id = SWAP32(notice->id);
}

static void SnapGame_ToHost(SnapGame *game) {
    game->unk10 = SWAP32(game->unk10);
    game->unk14 = SWAP32(game->unk14);
    game->unk18 = SWAP32(game->unk18);
    game->unk1C = SWAP32(game->unk1C);
    game->id = SWAP32(game->id);
}

static void SnapGameEntry_ToHost(SnapGameEntry *game) {
    game->unk14 = SWAP32(game->unk14);
    game->id = SWAP32(game->id);
    game->unk18 = SWAP32(game->unk18);
    game->unk1C = SWAP32(game->unk1C);
    game->unk20 = SWAP32(game->unk20);
    game->value = SWAP32(game->value);
}

static void SnapReply_ToHost(SnapReply *reply) {
    reply->request = SWAP32(reply->request);
    reply->error = SWAP32(reply->error);
}

static void SnapWord_ToHost(u32 *word) {
    *word = SWAP32(*word);
}

static void SnapPlayer_ToHost(SnapPlayer *player) {
    player->id = SWAP32(player->id);
    player->dataSize = SWAP32(player->dataSize);
}

static void SnapWorldEntry_ToHost(SnapWorldEntry *world) {
    world->unk10 = SWAP32(world->unk10);
    world->unk14 = SWAP32(world->unk14);
    world->unk20 = SWAP32(world->unk20);
    world->unk18 = SWAP32(world->unk18);
    world->unk1C = SWAP32(world->unk1C);
}

static void SnapWorld_ToHost(SnapWorld *world) {
    world->unk10 = SWAP32(world->unk10);
    world->unk14 = SWAP32(world->unk14);
    world->id = SWAP32(world->id);
}

static void SnapValue_ToHost(SnapValue *value) {
    value->id = SWAP32(value->id);
    value->tag = SWAP32(value->tag);
    if (value->tag != SNAP_NAME_VALUE) {
        value->value = SWAP32(value->value);
    }
}

static void SnapValueReply_ToHost(SnapValueReply *reply) {
    reply->tag = SWAP32(reply->tag);
    if (reply->tag != SNAP_NAME_VALUE) {
        reply->value = SWAP32(reply->value);
    }
}

static void SnapList_ToHost(SnapList *list) {
    list->id = SWAP32(list->id);
    list->more = SWAP32(list->more);
    list->count = SWAP32(list->count);
}

static void SnapPlayers_ToHost(SnapList *list) {
    s32 i;
    u8 *position;
    SnapPlayer *player;

    SnapList_ToHost(list);
    player = (SnapPlayer *)list->entries;
    position = (u8 *)player;
    if (list->count > SNAP_LIST_MOST) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        SnapPlayer_ToHost(player);
        position += (player->dataSize + sizeof(SnapPlayer) + 3) / 4 * 4;
        player = (SnapPlayer *)position;
    }
}

static void SnapPlayerData_ToHost(SnapPlayerData *player) {
    player->id = SWAP32(player->id);
    player->dataSize = SWAP32(player->dataSize);
}

static void SnapPlayerDatas_ToHost(SnapList *list) {
    s32 i;
    u8 *position;
    SnapPlayerData *player;

    SnapList_ToHost(list);
    player = (SnapPlayerData *)list->entries;
    position = (u8 *)player;
    for (i = 0; i < list->count; i++) {
        SnapPlayerData_ToHost(player);
        position += (player->dataSize + sizeof(SnapPlayerData) + 3) / 4 * 4;
        player = (SnapPlayerData *)position;
    }
}

static void SnapWorlds_ToHost(SnapList *list) {
    s32 i;
    SnapWorld *world;

    SnapList_ToHost(list);
    world = (SnapWorld *)list->entries;
    if (list->count > SNAP_LIST_MOST) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        SnapWorld_ToHost(world);
        world++;
    }
}

static void SnapWorldEntries_ToHost(SnapList *list) {
    s32 i;
    SnapWorldEntry *world;

    SnapList_ToHost(list);
    world = (SnapWorldEntry *)list->entries;
    if (list->count > SNAP_LIST_MOST) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        SnapWorldEntry_ToHost(world);
        world++;
    }
}

static void SnapWorldList_ToHost(SnapList *list) {
    s32 i;
    SnapWorldEntry *world;

    SnapList_ToHost(list);
    world = (SnapWorldEntry *)list->entries;
    if (list->count > SNAP_LIST_MOST) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        SnapWorldEntry_ToHost(world);
        world++;
    }
}

static void SnapGameEntries_ToHost(SnapList *list) {
    s32 i;
    SnapGameEntry *game;

    SnapList_ToHost(list);
    game = (SnapGameEntry *)list->entries;
    if (list->count > SNAP_LIST_MOST) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        SnapGameEntry_ToHost(game);
        game++;
    }
}

static void SnapGames_ToHost(SnapList *list) {
    s32 i;
    SnapGame *game;

    SnapList_ToHost(list);
    game = (SnapGame *)list->entries;
    if (list->count > SNAP_LIST_MOST) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        SnapGame_ToHost(game);
        game++;
    }
}

/* A count, a word that stays as it is, and that many ids. */
static void SnapIds_ToHost(u32 *words) {
    s32 i;
    s32 count;
    u32 *id;

    SnapWord_ToHost(words);
    count = *words;
    id = ++words;
    if ((u32)count >= 0xE0) {
        return;
    }
    for (i = 0; i < count; i++) {
        SnapWord_ToHost(id);
        id++;
    }
}

static void SnapNewId_ToHost(SnapNewId *made) {
    made->id = SWAP32(made->id);
}

static void SnapReport_ToHost(SnapReport *report) {
    report->unk10 = SWAP32(report->unk10);
    report->unk14 = SWAP32(report->unk14);
    report->unk18 = SWAP32(report->unk18);
    report->dataSize = SWAP32(report->dataSize);
}

static void SnapReports_ToHost(SnapList *list) {
    s32 i;
    SnapReport *report;
    u8 *position;

    SnapList_ToHost(list);
    report = (SnapReport *)list->entries;
    if (list->count > SNAP_LIST_MOST) {
        return;
    }
    position = (u8 *)report;
    for (i = 0; i < list->count; i++) {
        SnapReport_ToHost(report);
        position += (report->dataSize + sizeof(SnapReport) + 3) / 4 * 4;
        report = (SnapReport *)position;
    }
}

static void SnapFourWords_ToHost(SnapFourWords *four) {
    four->word0 = SWAP32(four->word0);
    four->word4 = SWAP32(four->word4);
    four->word8 = SWAP32(four->word8);
    four->wordC = SWAP32(four->wordC);
}

static void SnapEvent_ToHost(u32 *word) {
    *word = SWAP32(*word);
}

static void SnapTwoWords_ToHost(SnapReply *two) {
    two->request = SWAP32(two->request);
    two->error = SWAP32(two->error);
}

/* Tells the game that the login failed. */
void Snap_LoginTimedOut(Snap *snap) {
    SnapResult result;
    SnapReply reply;

    result.status = SNAP_FAILED;
    result.session = 0;
    result.length = sizeof(reply);
    result.type = SNAP_ABOUT_WORLD;
    result.more = 0;
    result.left = 0;
    result.sequence = 0;
    reply.request = 1;
    reply.error = 0x14;
    if (snap->callbacks[SNAP_ON_LOGIN] != 0) {
        snap->callbacks[SNAP_ON_LOGIN](&result, &reply);
    }
    snap->stateTime = 0;
    snap->state = SNAP_LOGGED_OUT;
}

/* The server refused the login. */
static void Snap_LoginRefused(Snap *snap, NetBuffer *message) {
    SnapResult result;
    SnapReply reply;
    SnapReply *refusal;

    result.status = SNAP_FAILED;
    result.session = ((NetMessageHeader *)message->data)->word4;
    result.length = sizeof(reply);
    result.type = SNAP_ABOUT_WORLD;
    result.more = 0;
    result.left = 0;
    result.sequence = 0;
    refusal = (SnapReply *)(message->data + sizeof(NetMessageHeader));
    reply.request = 1;
    reply.error = SWAP32(refusal->error);
    Snap_SetServer(snap, 0, refusal->request);
    if (snap->callbacks[SNAP_ON_LOGIN] != 0) {
        snap->callbacks[SNAP_ON_LOGIN](&result, &reply);
    }
    snap->stateTime = 0;
    snap->state = SNAP_LOGGED_OUT;
}

/* The server accepted the login and says which server to move on to. */
static s32 Snap_LoginAccepted(Snap *snap, NetBuffer *message) {
    SnapNewKey *unused;
    SnapLogin *login;
    SnapWelcome *welcome;
    u8 *data;
    char address[0x20];

    if (snap->state != SNAP_LOGGING_IN) {
        return 0;
    }
    data = message->data + sizeof(NetMessageHeader);
    welcome = Net_DecryptInPlace(data, snap->password,
                                 (((NetMessageHeader *)message->data)->length & 0x3FF) - sizeof(NetMessageHeader),
                                 strlen(snap->password), sizeof(SnapWelcome));
    if (strcmp(welcome->name, snap->name) != 0) {
        SnapResult result;
        SnapReply reply;

        result.status = SNAP_FAILED;
        result.session = ((NetMessageHeader *)message->data)->word4;
        result.length = sizeof(reply);
        result.type = SNAP_ABOUT_WORLD;
        result.more = 0;
        result.left = 0;
        result.sequence = 0;
        reply.request = 1;
        reply.error = 0x13;
        if (snap->callbacks[SNAP_ON_LOGIN] != 0) {
            snap->callbacks[SNAP_ON_LOGIN](&result, &reply);
        }
        Snap_SetServer(snap, 0, SWAP32(welcome->port));
        snap->stateTime = 0;
        snap->state = SNAP_LOGGED_OUT;
        return 1;
    } else {
        Snap_SetServer(snap, 0, SWAP32(welcome->port));
        welcome->nextAddress = SWAP32(welcome->nextAddress);
        snap->userId = SWAP32(welcome->userId);
        sprintf(address, "%d.%d.%d.%d", (welcome->nextAddress & 0xFF000000) >> 24,
                (welcome->nextAddress & 0xFF0000) >> 16, (welcome->nextAddress & 0xFF00) >> 8,
                welcome->nextAddress & 0xFF);
        snap->nextAddress = Net_ParseAddress(address);
        snap->nextPort = SWAP32(welcome->nextPort);
        login = &snap->login;
        login->ticketSize = SWAP32(welcome->ticketSize);
        memcpy(login->ticket, welcome->ticket, login->ticketSize);
        login->ticketSize = SWAP32(login->ticketSize);
        if (snap->state != SNAP_MOVED) {
            snap->state = SNAP_MOVING;
            snap->stateTime = snap->now;
        }
        snap->latency = snap->firstLatency;
        snap->timeout = snap->latency * 32 + 4000;
        return 0;
    }
}

/* The server asks the client to prove that it knows the password. */
static void Snap_AnswerChallenge(Snap *snap, NetBuffer *message) {
    SnapNewKey *key;
    struct {
        u32 size;
        u32 unk4;
        u8 text[0x88];
    } answer;
    u8 *data;
    NetBuffer *reply;
    s32 size;

    snap->stateTime = snap->now;
    data = message->data + sizeof(NetMessageHeader);
    key = Net_DecryptInPlace(data, snap->clientName,
                             (((NetMessageHeader *)message->data)->length & 0x3FF) - sizeof(NetMessageHeader),
                             strlen(snap->clientName), sizeof(SnapNewKey));
    key->port = SWAP32(key->port);
    key->hashSize = SWAP32(key->hashSize);
    key->keySize = SWAP32(key->keySize);
    key->answerSize = SWAP32(key->answerSize);
    Snap_SetServer(snap, 0, key->port);
    Net_DecryptWithHash(key->key, key->keySize, snap->password, strlen(snap->password), key->hash, key->hashSize);
    reply = Snap_NewLargeMessage(snap);
    if (reply == 0) {
        gSnapError = SNAP_NO_BUFFER;
        return;
    }
    data = NetBuffer_Extend(reply, 0x88);
    if (data == 0) {
        NetPool_Return(snap->pool, reply);
        gSnapError = SNAP_NO_BUFFER;
        return;
    }
    memcpy(answer.text, key->key, key->answerSize);
    answer.size = key->answerSize;
    answer.size = SWAP32(answer.size);
    size = Net_Encrypt(data, &answer, 0x88, snap->clientName, strlen(snap->clientName));
    if (Snap_Send(snap, reply, SNAP_RELIABLE | SNAP_FROM_CLIENT | SNAP_ABOUT_WORLD, size, 0x41, 0) != 0) {
        gSnapError = SNAP_NOT_SENT;
        return;
    }
    strcpy(snap->password, snap->clientName);
}

#define HEADER ((NetMessageHeader *)message->data)
#define BODY (message->data + sizeof(NetMessageHeader))

/* Hands a message to the callback for its kind. */
void Snap_Handle(Snap *snap, NetBuffer *message) {
    SnapResult result;
    SnapReply *reply = 0;
    s32 kind;
    u32 *moved;
    u32 *words;
    SnapReply *answer;
    char *text;

    result.status = 0;
    result.session = HEADER->word4;
    result.length = (HEADER->length & 0x3FF) - sizeof(NetMessageHeader);
    if (HEADER->length & SNAP_ABOUT_WORLD) {
        result.type = SNAP_ABOUT_WORLD;
    } else {
        result.type = 0;
    }
    if (HEADER->length & SNAP_FROM_CLIENT) {
        result.more = 0;
        result.left = 0;
    } else {
        result.more = 1;
        result.left = (HEADER->type & 0xFF00) >> 8;
    }
    result.sequence = (HEADER->type & 0xFF00) >> 8;
    kind = HEADER->type & 0x7F;
    switch (kind) {
        case 3:
            if (snap->callbacks[0] != 0) {
                SnapNotice_ToHost((void *)BODY);
                snap->callbacks[0](&result, BODY);
            }
            break;
        case 4:
            if (snap->callbacks[4] != 0) {
                SnapGame_ToHost((void *)BODY);
                snap->callbacks[4](&result, BODY);
            }
            break;
        case 5:
            if ((HEADER->length & SNAP_ABOUT_WORLD) == 0) {
                SnapWord_ToHost((void *)BODY);
                if (snap->callbacks[5] != 0) {
                    snap->callbacks[5](&result, BODY);
                }
            } else {
                SnapWord_ToHost((void *)BODY);
                if (snap->callbacks[1] != 0) {
                    snap->callbacks[1](&result, BODY);
                }
            }
            break;
        case 6:
            SnapPlayer_ToHost((void *)BODY);
            if ((HEADER->length & SNAP_ABOUT_WORLD) == 0) {
                if (snap->callbacks[2] != 0) {
                    snap->callbacks[2](&result, BODY);
                }
            } else {
                if (snap->callbacks[3] != 0) {
                    snap->callbacks[3](&result, BODY);
                }
            }
            break;
        case 0x6E:
            SnapFourWords_ToHost((void *)BODY);
            if (snap->callbacks[SNAP_ON_EVENT_2B] != 0) {
                snap->callbacks[SNAP_ON_EVENT_2B](&result, BODY);
            }
            break;
        case 0x78:
            SnapFourWords_ToHost((void *)BODY);
            if (snap->callbacks[SNAP_ON_EVENT_2C] != 0) {
                snap->callbacks[SNAP_ON_EVENT_2C](&result, BODY);
            }
            break;
        case 0x35:
            SnapEvent_ToHost((void *)BODY);
            if (snap->callbacks[SNAP_ON_EVENT_2D] != 0) {
                snap->callbacks[SNAP_ON_EVENT_2D](&result, BODY);
            }
            break;
        case 7:
            SnapWord_ToHost((void *)BODY);
            if ((HEADER->length & SNAP_ABOUT_WORLD) == 0) {
                if (snap->callbacks[6] != 0) {
                    snap->callbacks[6](&result, BODY);
                }
            } else {
                if (snap->callbacks[7] != 0) {
                    snap->callbacks[7](&result, BODY);
                }
            }
            break;
        case 8:
            SnapValue_ToHost((void *)BODY);
            if ((HEADER->length & SNAP_ABOUT_WORLD) == 0) {
                if (snap->callbacks[8] != 0) {
                    snap->callbacks[8](&result, BODY);
                }
            } else {
                if (snap->callbacks[9] != 0) {
                    snap->callbacks[9](&result, BODY);
                }
            }
            break;
        case 9:
            SnapValue_ToHost((void *)BODY);
            if ((HEADER->length & SNAP_ABOUT_WORLD) == 0) {
                if (snap->callbacks[SNAP_ON_GAME_VALUE] != 0) {
                    snap->callbacks[SNAP_ON_GAME_VALUE](&result, BODY);
                }
            } else {
                if (snap->callbacks[SNAP_ON_WORLD_VALUE] != 0) {
                    snap->callbacks[SNAP_ON_WORLD_VALUE](&result, BODY);
                }
            }
            break;
        case 0xA:
            SnapPlayers_ToHost((void *)BODY);
            if ((HEADER->length & SNAP_ABOUT_WORLD) == 0) {
                if (snap->callbacks[SNAP_ON_GAME_PLAYERS] != 0) {
                    snap->callbacks[SNAP_ON_GAME_PLAYERS](&result, BODY);
                }
            } else {
                if (snap->callbacks[SNAP_ON_WORLD_PLAYERS] != 0) {
                    snap->callbacks[SNAP_ON_WORLD_PLAYERS](&result, BODY);
                }
            }
            break;
        case 0x43:
            SnapPlayerDatas_ToHost((void *)BODY);
            if ((HEADER->length & SNAP_ABOUT_WORLD) == 0) {
                if (snap->callbacks[SNAP_ON_GAME_PLAYER_DATA] != 0) {
                    snap->callbacks[SNAP_ON_GAME_PLAYER_DATA](&result, BODY);
                }
            }
            break;
        case 0xE:
            SnapWorlds_ToHost((void *)BODY);
            if (snap->callbacks[SNAP_ON_ALL_WORLDS] != 0) {
                snap->callbacks[SNAP_ON_ALL_WORLDS](&result, BODY);
            }
            break;
        case 0x47:
            SnapWorldEntries_ToHost((void *)BODY);
            if (snap->callbacks[SNAP_ON_WORLDS_47] != 0) {
                snap->callbacks[SNAP_ON_WORLDS_47](&result, BODY);
            }
            break;
        case 0x48:
            SnapWorldList_ToHost((void *)BODY);
            if (snap->callbacks[SNAP_ON_WORLD_LIST] != 0) {
                snap->callbacks[SNAP_ON_WORLD_LIST](&result, BODY);
            }
            break;
        case 0x49:
            SnapGameEntries_ToHost((void *)BODY);
            if (snap->callbacks[SNAP_ON_FILTERED_GAMES] != 0) {
                snap->callbacks[SNAP_ON_FILTERED_GAMES](&result, BODY);
            }
            break;
        case 0xB:
            SnapGames_ToHost((void *)BODY);
            if (snap->callbacks[SNAP_ON_GAME_LIST] != 0) {
                snap->callbacks[SNAP_ON_GAME_LIST](&result, BODY);
            }
            break;
        case 0xC:
            SnapTwoWords_ToHost((void *)BODY);
            if (snap->callbacks[0xA] != 0) {
                snap->callbacks[0xA](&result, BODY);
            }
            break;
        case 0x25:
            SnapReports_ToHost((void *)BODY);
            if (snap->callbacks[SNAP_ON_MESSAGE_25] != 0) {
                snap->callbacks[SNAP_ON_MESSAGE_25](&result, BODY);
            }
            break;
        case 0xF:
            if ((HEADER->length & SNAP_ABOUT_WORLD) == 0) {
                if (HEADER->length & SNAP_TO_PLAYERS) {
                    text = (char *)BODY;
                    text[result.length] = 0;
                    if (snap->callbacks[0xB] != 0) {
                        snap->callbacks[0xB](&result, BODY);
                    }
                } else if (HEADER->length & SNAP_RELIABLE) {
                    if (snap->callbacks[0x12] != 0) {
                        snap->callbacks[0x12](&result, BODY);
                    }
                } else {
                    if (snap->callbacks[0x14] != 0) {
                        snap->callbacks[0x14](&result, BODY);
                    }
                }
            } else if (HEADER->length & SNAP_TO_PLAYERS) {
                if (snap->callbacks[0xD] != 0) {
                    text = (char *)BODY;
                    text[result.length] = 0;
                    snap->callbacks[0xD](&result, BODY);
                }
            }
            break;
        case 0x32:
            if (snap->callbacks[0xF] != 0) {
                snap->callbacks[0xF](&result, BODY);
            }
            break;
        case 0x10:
            SnapIds_ToHost((void *)BODY);
            if ((HEADER->length & SNAP_ABOUT_WORLD) == 0) {
                if (HEADER->length & SNAP_TO_PLAYERS) {
                    if (snap->callbacks[0xC] != 0) {
                        snap->callbacks[0xC](&result, BODY);
                    }
                } else if (HEADER->length & SNAP_RELIABLE) {
                    if (snap->callbacks[0x13] != 0) {
                        snap->callbacks[0x13](&result, BODY);
                    }
                } else {
                    if (snap->callbacks[0x15] != 0) {
                        snap->callbacks[0x15](&result, BODY);
                    }
                }
            } else if (HEADER->length & SNAP_TO_PLAYERS) {
                if (snap->callbacks[0xE] != 0) {
                    snap->callbacks[0xE](&result, BODY);
                }
            }
            break;
        case 0x12:
            SnapWord_ToHost((void *)BODY);
            if (snap->callbacks[0x10] != 0) {
                snap->callbacks[0x10](&result, BODY);
            }
            break;
        case 0x13:
            SnapWord_ToHost((void *)BODY);
            if (snap->callbacks[0x11] != 0) {
                snap->callbacks[0x11](&result, BODY);
            }
        case 0x14:
            if (snap->callbacks[SNAP_ON_REPORT] != 0) {
                snap->callbacks[SNAP_ON_REPORT](&result, BODY);
            }
            break;
        case 0x2D:
            Snap_LoginAccepted(snap, message);
            break;
        case 0x40:
            Snap_AnswerChallenge(snap, message);
            break;
        case 0x2E:
            Snap_LoginRefused(snap, message);
            break;
        case 0x31:
            words = (u32 *)BODY;
            *words = SWAP32(*words);
            moved = words;
            words++;
            *words = SWAP32(*words);
            words++;
            *words = SWAP32(*words);
            reply = (SnapReply *)(moved + 1);
            Snap_SetServer(snap, 0, *moved);
            result.status = SNAP_FAILED;
            Snap_SendDisconnect(snap);
            if (snap->callbacks[SNAP_ON_LOGIN] != 0) {
                snap->callbacks[SNAP_ON_LOGIN](&result, reply);
            }
            snap->stateTime = 0;
            snap->state = SNAP_LOGGED_OUT;
            break;
        case 0x27:
            result.status = SNAP_FAILED;
        case 0x29:
            if (result.status != SNAP_FAILED) {
                words = (u32 *)BODY;
                *words = SWAP32(*words);
                moved = words;
                words++;
                *words = SWAP32(*words);
                words++;
                *words = SWAP32(*words);
                snap->session = *words;
                Snap_SetServer(snap, 0, *moved);
                snap->state = SNAP_LOGGED_OUT;
                reply = (SnapReply *)(moved + 1);
                reply->request = 1;
            }
        case 0x28:
            if (kind != 0x29) {
                reply = (SnapReply *)BODY;
                SnapReply_ToHost(reply);
            }
            switch (reply->request) {
                case 1:
                    if (snap->callbacks[SNAP_ON_LOGIN] != 0) {
                        snap->callbacks[SNAP_ON_LOGIN](&result, reply);
                    }
                    break;
                case 0x46:
                    if (snap->callbacks[SNAP_ON_CREATE_LOCKED_WORLD] != 0) {
                        snap->callbacks[SNAP_ON_CREATE_LOCKED_WORLD](&result, reply);
                    }
                    break;
                case 3:
                    if (snap->callbacks[SNAP_ON_CREATE_WORLD] != 0) {
                        snap->callbacks[SNAP_ON_CREATE_WORLD](&result, reply);
                    }
                    break;
                case 4:
                    if (snap->callbacks[SNAP_ON_CREATE_GAME] != 0) {
                        snap->callbacks[SNAP_ON_CREATE_GAME](&result, reply);
                    }
                    break;
                case 5:
                    if (result.type == SNAP_ABOUT_WORLD) {
                        if (snap->callbacks[SNAP_ON_DELETE_WORLD] != 0) {
                            snap->callbacks[SNAP_ON_DELETE_WORLD](&result, reply);
                        }
                    } else {
                        if (snap->callbacks[SNAP_ON_DELETE_GAME] != 0) {
                            snap->callbacks[SNAP_ON_DELETE_GAME](&result, reply);
                        }
                    }
                    break;
                case 6:
                    if (result.type == SNAP_ABOUT_WORLD) {
                        if (snap->callbacks[SNAP_ON_ENTER_WORLD] != 0) {
                            snap->callbacks[SNAP_ON_ENTER_WORLD](&result, reply);
                        }
                    } else {
                        if (result.status == SNAP_FAILED) {
                            if (snap->callbacks[SNAP_ON_ENTER_GAME] != 0) {
                                snap->callbacks[SNAP_ON_ENTER_GAME](&result, reply);
                            }
                        } else {
                            SnapNewId_ToHost((void *)reply);
                            answer = reply;
                            if (snap->callbacks[SNAP_ON_ENTER_GAME] != 0) {
                                snap->callbacks[SNAP_ON_ENTER_GAME](&result, &answer->error);
                            }
                        }
                    }
                    break;
                case 7:
                    if (result.type == SNAP_ABOUT_WORLD) {
                        if (snap->callbacks[SNAP_ON_LEAVE_WORLD] != 0) {
                            snap->callbacks[SNAP_ON_LEAVE_WORLD](&result, reply);
                        }
                    } else {
                        if (snap->callbacks[SNAP_ON_LEAVE_GAME] != 0) {
                            snap->callbacks[SNAP_ON_LEAVE_GAME](&result, reply);
                        }
                    }
                    break;
                case 8:
                    if (result.status == SNAP_FAILED) {
                        if (snap->callbacks[SNAP_ON_SET_VALUE] != 0) {
                            snap->callbacks[SNAP_ON_SET_VALUE](&result, reply);
                        }
                    } else {
                        SnapValueReply_ToHost((void *)reply);
                        answer = reply;
                        if (snap->callbacks[SNAP_ON_SET_VALUE] != 0) {
                            snap->callbacks[SNAP_ON_SET_VALUE](&result, &answer->error);
                        }
                    }
                    break;
                case 9:
                    if (result.type == SNAP_ABOUT_WORLD) {
                        if (snap->callbacks[SNAP_ON_WORLD_VALUE] != 0) {
                            snap->callbacks[SNAP_ON_WORLD_VALUE](&result, reply);
                        }
                    } else {
                        if (snap->callbacks[SNAP_ON_GAME_VALUE] != 0) {
                            snap->callbacks[SNAP_ON_GAME_VALUE](&result, reply);
                        }
                    }
                    break;
                case 0xA:
                    if (result.type == SNAP_ABOUT_WORLD) {
                        if (snap->callbacks[SNAP_ON_WORLD_PLAYERS] != 0) {
                            snap->callbacks[SNAP_ON_WORLD_PLAYERS](&result, reply);
                        }
                    } else {
                        if (snap->callbacks[SNAP_ON_GAME_PLAYERS] != 0) {
                            snap->callbacks[SNAP_ON_GAME_PLAYERS](&result, reply);
                        }
                    }
                    break;
                case 0x43:
                    if (result.type == SNAP_ABOUT_WORLD) {
                    } else {
                        if (snap->callbacks[SNAP_ON_GAME_PLAYER_DATA] != 0) {
                            snap->callbacks[SNAP_ON_GAME_PLAYER_DATA](&result, reply);
                        }
                    }
                    break;
                case 0xE:
                    if (snap->callbacks[SNAP_ON_ALL_WORLDS] != 0) {
                        snap->callbacks[SNAP_ON_ALL_WORLDS](&result, reply);
                    }
                    break;
                case 0x47:
                    if (snap->callbacks[SNAP_ON_WORLDS_47] != 0) {
                        snap->callbacks[SNAP_ON_WORLDS_47](&result, reply);
                    }
                    break;
                case 0x48:
                    if (snap->callbacks[SNAP_ON_WORLD_LIST] != 0) {
                        snap->callbacks[SNAP_ON_WORLD_LIST](&result, reply);
                    }
                    break;
                case 0x49:
                    if (snap->callbacks[SNAP_ON_FILTERED_GAMES] != 0) {
                        snap->callbacks[SNAP_ON_FILTERED_GAMES](&result, reply);
                    }
                    break;
                case 0xB:
                    if (snap->callbacks[SNAP_ON_GAME_LIST] != 0) {
                        snap->callbacks[SNAP_ON_GAME_LIST](&result, reply);
                    }
                    break;
                case 0xC:
                    if (snap->callbacks[SNAP_ON_SET_USER_DATA] != 0) {
                        snap->callbacks[SNAP_ON_SET_USER_DATA](&result, reply);
                    }
                    break;
                case 0xD:
                    if (snap->callbacks[SNAP_ON_USER_DATA] != 0) {
                        snap->callbacks[SNAP_ON_USER_DATA](&result, reply);
                    }
                    break;
                case 0x25:
                    if (snap->callbacks[SNAP_ON_MESSAGE_25] != 0) {
                        snap->callbacks[SNAP_ON_MESSAGE_25](&result, reply);
                    }
                    break;
                case 0xF:
                    if ((HEADER->length & SNAP_ABOUT_WORLD) == 0) {
                        if (HEADER->length & SNAP_TO_PLAYERS) {
                            if (snap->callbacks[0xB] != 0) {
                                snap->callbacks[0xB](&result, BODY);
                            }
                        } else if (HEADER->length & SNAP_RELIABLE) {
                            if (snap->callbacks[0x12] != 0) {
                                snap->callbacks[0x12](&result, BODY);
                            }
                        } else {
                            if (snap->callbacks[0x14] != 0) {
                                snap->callbacks[0x14](&result, BODY);
                            }
                        }
                    } else if (HEADER->length & SNAP_TO_PLAYERS) {
                        if (snap->callbacks[0xD] != 0) {
                            snap->callbacks[0xD](&result, BODY);
                        }
                    }
                    break;
            }
            break;
    }
}
