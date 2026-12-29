/* US FILE 1 ONLY | online > the US lobby client */
/* NETWK.BIN of the US release (SLUS_207.65): the part of the lobby client that the Japanese game does not have. The US
 * servers were not Capcom's own, so this client keeps the Japanese client's interface (the cnLBS_ functions, the
 * request slots and the background jobs of CnetSys_w) and does the work through another library in the main
 * executable. That library hands over whole lists (the lobbies of a plaza, the rooms of a lobby) and reports through
 * callbacks that get two addresses: a result record and the data.
 *
 * The functions here are verified by tools/region_only.py against the addresses in config/regional/. CnetSys_w's
 * US-only fields are read through US() with their offsets on the US disc:
 *   0x12A0  the result byte of the answer being handled
 *   0x3BD0  the place being entered, by level (plaza, lobby, room): 3 bytes
 *   0x3BDA  the place the player is in, by level: 3 bytes
 *   0x35500 the library's connection
 *   0x35540 flags of the room being entered
 *   0x355A4 the worlds the library knows: 101 records of 0x24 bytes, the id at 0x24 of a record
 *   0x363DC the games (rooms) of the lobby: 30 records of 0x24 bytes, the id at 0x20 */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_browser.h"
#include "netwk_front.h"
#include "netwk_ver.h"

#ifdef VERSION_F2
/* The US and PAL discs of File 2 (SLUS_209.84, SLES_533.19) have this client too, with the work area laid out
   differently. US_AT(offset on the US File 1 disc) is the offset there, for the offsets this file uses:
   everything before the tables is 0xA4 later, the fields from the room rule table on 0x222C later, and the
   library's part starts at 0x3425C. */
#define US_AT(o) ((o) < 0x1018 ? (o) : (o) < 0x1636 ? (o) + 0x94 : (o) < 0x3BE0 ? (o) + 0xA4 : \
    (o) == 0x50CC ? 0x5208 : (o) == 0x56E4 ? 0x7800 : (o) == 0x56EE ? 0x780A : (o) == 0x571A ? 0x7946 : \
    (o) < 0x35500 ? (o) + 0x222C : (o) == 0x3550C ? 0x3428C : (o) == 0x3550E ? 0x34268 : (o) == 0x3551E ? 0x34278 : \
    (o) == 0x35530 ? 0x34288 : (o) < 0x35540 ? (o) - 0x12A4 : (o) < 0x35542 ? (o) - 0xBE0 : \
    (o) < 0x35584 ? (o) - 0x12B0 : (o) < 0x363D8 ? (o) - 0x12F0 : (o) < 0x36814 ? (o) - 0x1EC0 : (o) < 0x37540 ? (o) - 0x1EB1 : (o) - 0x1EE3)
#define US_WORLD_COUNT 17
#else
#define US_AT(o) (o)
#define US_WORLD_COUNT 101
#endif
#define US(T, off) (*(T *)((u8 *)&CnetSys_w + US_AT(off)))
/* File 2 only: a member of the work area by its own offset there. */
#define F2W(T, off) (*(T *)((u8 *)&CnetSys_w + (off)))
/* File 2's callbacks start by telling the screen that an answer came. */
#ifdef VERSION_F2
void AppScreen_Update(void);
#define US_ANSWERED() AppScreen_Update()
#else
#define US_ANSWERED()
#endif
#ifdef VERSION_F2
typedef struct UsSeat {
    s32 handle;
    s32 unk4;
} UsSeat;
typedef struct UsCnetSeats {
    u8 unk0[0x35D84];
    UsSeat seats[4];        /* the players the host has let into the match */
} UsCnetSeats;
#define US_SEATS (((UsCnetSeats *)&CnetSys_w)->seats)
extern UsSeat gUsSeats[4];                      /* SLUS_209.84 0x682634: the same seats under their own name */

void UsFront_5B43B0(int handle, u8 *count);
#endif

/* The byte of a member's data that says the member is in the annex: File 2 keeps it at a fixed place. */
#ifdef VERSION_F2
#define US_IN_ANNEX(data) (((u8 *)(data))[0xDD])
#else
#define US_IN_ANNEX(data) ((data)[US(u16, 0x37B00)])
#endif

/* The start of the US service's part of the work area (CnetSys_w + 0x35500), which the disc's code addresses by
   itself. */
typedef struct UsNet {
    s32 connection;             /* 0x00 */
#ifdef VERSION_F2
    /* File 2: the measurement and the game's state come after the lists (SLUS_209.84 0x681208). */
    u8 unk4[0x6F8];
    s32 pingTotal;              /* 0x6FC */
    u8 pinging;                 /* 0x700 */
    u8 pingAnswers;             /* 0x701 */
    u8 pingLost;                /* 0x702 */
    u8 gameReady;               /* 0x703 */
    u8 unk40;                   /* 0x704 */
    u8 gameState;               /* 0x705 */
#else
    u8 unk4[0x31];
    u8 gameReady;               /* 0x35 */
    u8 pinging;                 /* 0x36 a measurement of the connection is running */
    u8 pingAnswers;             /* 0x37 */
    u8 pingLost;                /* 0x38 */
    u8 unk39[3];
    s32 pingTotal;              /* 0x3C the time the answers took, in frames */
    u8 unk40;
    u8 gameState;               /* 0x41 */
    u8 roomEntered;             /* 0x42 */
    u8 unk43[0xD];
    s32 roomCountdown;          /* 0x50 */
#endif
} UsNet;

extern UsNet gUsNet;                            /* 0x679310 */

/* A world (a plaza or a lobby) or a game (a room) as the library lists it. */
typedef struct UsPlace {
    char name[0x10];
    s32 players;        /* 0x10 */
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 id;             /* 0x20 */
} UsPlace;
/* What the library's callbacks get: how the request went, and a list. */
typedef struct UsResult {
    u8 status;          /* 0 done, 0x27 failed */
    u8 more;            /* 1 while more of the list is to come */
    u16 left;           /* how much more */
    s32 unk4;
    s32 unk8;
    s32 number;         /* 0x0C the request's number */
} UsResult;
typedef struct UsPlaceList {
    u8 unk0[8];
    s32 count;          /* 0x08 */
    UsPlace places[1];  /* 0x0C */
} UsPlaceList;
/* CnetSys_w's US-only part, as far as this file needs it by name. */
typedef struct UsCnetSys {
    u8 unk0[US_AT(0x35584)];
    UsPlace plazaWorld;         /* 0x35584 the world that holds the lobbies */
    UsPlace lobbyWorlds[US_WORLD_COUNT];   /* 0x355A8 by lobby number less 1 */
    UsPlace games[30];          /* 0x363DC */
} UsCnetSys;
#define UsSys (*(UsCnetSys *)&CnetSys_w)
#define US_WORLDS UsSys.lobbyWorlds
#define US_GAMES UsSys.games
/* The id of world n, counted from 1 (the id is the last word of a record). */
typedef struct UsWorldId {
    s32 id;
    u8 next[0x20];
} UsWorldId;
#define US_WORLD_IDS ((UsWorldId *)((u8 *)&CnetSys_w + US_AT(0x355A4)))

#ifdef VERSION_F2
/* The room being made, in File 2's work area: its name, its password and the choice made for each rule. */
typedef struct UsRoomView {
    u8 unk0[0x16CA];
    char name[0x21];    /* 0x16CA */
    char password[9];   /* 0x16EB */
    u8 choices[0x20];   /* 0x16F4 */
    u8 unk1714[0x3C70 - 0x1714];
    u16 lobbyCount;     /* 0x3C70 */
    u8 unk3C72[0x3C84 - 0x3C72];
    CNET_PIECE plaza[10];       /* 0x3C84 */
    CNET_PIECE lobby[7];        /* 0x492C */
    CNET_PIECE room[30];        /* 0x5208 */
    u8 unk7800[0x342B4 - 0x7800];
    union {
        UsWorldId all[10];      /* 0x342B4: US_WORLD_IDS, the plazas' worlds */
        struct {
            UsWorldId first;
            UsWorldId rest[9];  /* 0x342D8: the same from the first place on */
        } from1;
    } worlds;
    u8 unk3441C[4];
    struct {
        u8 unk0[0x20];
        s32 world;
    } lobbyGames[7];            /* 0x34420 */
    u8 unk3451C[0x35D58 - 0x3451C];
    u32 listLimitB;     /* 0x35D58: gUsLimitB */
    u32 listLimit;      /* 0x35D5C: gUsLimitA */
    s32 gamePlayers[4]; /* 0x35D60: the players in a plaza's games, by the games' kind */
} UsRoomView;
extern UsRoomView gUsRoomView;                  /* 0x64C8B0, the address of CnetSys_w */
#define US_ROOM gUsRoomView
#endif

extern u32 gUsGameCount;                        /* 0x643D48 */
int Snap_RequestGameList(int connection, int world, void *done);   /* the main executable, 0x1E2FA8 */
void UsLobby_OnGameList();                      /* 0x588DF0 */

#ifndef VERSION_F2
/* US File 1 already matches these five functions from the Japanese lobby client sources; give their local copies the
   same names so tools/region_only.py checks their bytes without counting them twice. */
#define UsLobby_SetEntering __cnet_KeepEntryFloorInfo
#define UsLobby_GetRoomCount Cnet_GetRoomCount
#define UsLobby_GetLastNumber cnLBS_Get_AllocationProgressCount
#define UsLobby_SetSettings cnLBS_Set_BattleResult
#define UsLobby_GetLobbyStatus Cnet_GetLobbyStatusAt
#define UsLobby_GetLobbyCount Cnet_GetLobbyCount
#define UsAnnex_GetPlayerCount Room_GetRestTime
#endif

/* Notes which place is being entered at one level. */
static void UsLobby_SetEntering(int level, int place) {
    switch (level & 0xFF) {
    case 0:
        US(u8, 0x3BD0) = place;
        break;
    case 1:
        US(u8, 0x3BD1) = place;
        break;
    case 2:
        US(u8, 0x3BD2) = place;
        break;
    }
}

/* The place being entered at one level is now the one the player is in. The Japanese source has this function too
   (src/online/lobby/talking_to_the_server/cnlbs.c), and the report counts it there. It is repeated here because the
   functions of this file that call it were compiled knowing which registers it leaves alone, which the compiler
   only knows of a function private to the file. */
static void __cnet_SetEntryFloorInfo(int kind) {
    switch (kind & 0xFF) {
    case 0:
        US(u8, 0x3BDA) = US(u8, 0x3BD0);
        break;
    case 1:
        US(u8, 0x3BDB) = US(u8, 0x3BD1);
        break;
    case 2:
        US(u8, 0x3BDC) = US(u8, 0x3BD2);
        break;
    }
}

/* The player has left the place at one level. Leaving a room also clears the room's flags. */
static void UsLobby_ClearPlace(u8 level) {
    switch (level) {
    case 0:
        US(u8, 0x3BDA) = 0;
        break;
    case 1:
        US(u8, 0x3BDB) = 0;
        break;
    case 2:
        US(u8, 0x3BDC) = 0;
        US(u8, 0x35541) = 0;
        break;
    }
}


/* Tells a request's callback how the answer went: 0, or -1 when the result byte is set. */
void UsLobby_ReportResult(int cb) {
    CNET_RES res;

    if (cb != 0) {
        void (*done)(CNET_RES *, CNET_RES *) = (void (*)(CNET_RES *, CNET_RES *))cb;

        if (CnetSys_w.rres == 0) {
            res.val = 0;
        } else {
            res.val = -1;
        }
        done(&res, &res);
    }
}


/* The index of the room with this id in the library's list of games, or -1. */
static int UsLobby_FindGame(int id) {
    int i;

    for (i = 0; i < 30; i++) {
        if (US_GAMES[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* The index of the lobby with this id in the library's list of worlds, or -1. */
static int UsLobby_FindWorld(int id) {
    int i;

    for (i = 0; i < F2_REG(100, 10, 10); i++) {
        if (US_WORLDS[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* What the library is asked to list: a tag, a comparison and a value. */
typedef struct UsListFilter {
    struct {
        s32 tag;
        s32 kind;
        s32 value;
    } term[5];
} UsListFilter;

extern s32 gUsWorldNames[];                     /* 0x60C700: what a world's name must hold, by list */
int Snap_RequestWorldList(int connection, UsListFilter *filter, int count, void *done);    /* main, 0x1E5E6C */
void UsLobby_OnPlazaList();                     /* 0x588750 */

#ifdef VERSION_F2
char *UsInfo_Lobby1C(u16 lobby);
char *UsInfo_Lobby4C(u16 lobby);
char *UsFront_5B3260(void);
char *UsFront_5B32F0(void);
void UsLobby_SetPair(int a, void *b, void **out);
void UsLobby_OnWaiterA(UsResult *result, void *data);
void UsLobby_OnLobbyList();
typedef struct UsWaiter {
    s32 seq;
    void (*cb)(UsResult *result, void *data);
} UsWaiter;
extern UsWaiter gUsWaitersA[10];                /* 0x682590 */

/* File 2's burst job 2: gives the ten plazas their names and explanations, which the disc holds, and asks the
   library for the worlds whose names lie between two texts; UsLobby_OnLobbyList takes the answer. */
void __cnet_bgProg_ReadPlazaAllocation(void) {
    CNET_BURST *b = &CnetSys_w.burst[2];
    UsListFilter filter;
    char low[0x10];
    char high[0x10];
    CNET_RES res;
    int i;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            US(u16, 0x3BCA) = 0;
            memset(CnetSys_w.plaza, 0, 0xCA8);
            for (i = 0; i < 10; i++) {
                US_ROOM.plaza[i].id = i + 1;
                US_ROOM.plaza[i].status = 0;
                memcpy(US_ROOM.plaza[i].name, UsInfo_Lobby1C(i), 0x18);
                memcpy(US_ROOM.plaza[i].explain, UsInfo_Lobby4C(i), 0x100);
            }
            memset(US_WORLD_IDS[0].next, 0, 0x168);
            memset(&filter, 0, 0x3C);
            strcpy(low, UsFront_5B3260());
            strcpy(high, UsFront_5B32F0());
            filter.term[0].tag = 0x4E414D45;
            filter.term[0].kind = 0x44;
            filter.term[0].value = (s32)low;
            filter.term[1].tag = 0x4E414D45;
            filter.term[1].kind = 0x46;
            filter.term[1].value = (s32)high;
            UsLobby_SetPair(Snap_RequestWorldList(US(s32, 0x35500), &filter, 10, UsLobby_OnWaiterA),
                            UsLobby_OnLobbyList, (void **)gUsWaitersA);
            break;
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
            } else if (b->res == 2) {
                b->x21 = 3;
            }
            break;
        case 2:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 3:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}
#else
/* Burst job 2: asks the library for the game's worlds, which are the plazas, and reports the result.
   The Japanese counterpart is __cnet_bgProg_ReadPlazaAllocation in cnlbs.c. */
void __cnet_bgProg_ReadPlazaAllocation(void) {
    CNET_BURST *b = &CnetSys_w.burst[2];
    UsListFilter filter;
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0: {
            int i;
            b->x21++;
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            US(u16, 0x3BCA) = 0;
            memset(CnetSys_w.plaza, 0, 0x68);
            for (i = 1; i >= 0; i--) {
                CnetSys_w.plaza[i].status = 3;
            }
            memset(UsSys.lobbyWorlds, 0, 0xE34);
            memset(&filter, 0, 0x3C);
            filter.term[0].tag = 0x4E414D45;
            filter.term[0].kind = 0x41;
            filter.term[0].value = gUsWorldNames[4];
            Snap_RequestWorldList(US(s32, 0x35500), &filter, 5, UsLobby_OnPlazaList);
            break;
        }
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
            } else if (b->res == 2) {
                b->x21 = 6;
            }
            break;
        case 2:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 3:
        case 4:
            break;
        case 5:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 6:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}
#endif

extern u32 gUsLobbyCount;                       /* 0x643D50 */

/* The library's answer to burst job 2: the first world listed is the one that holds the lobbies. It is kept, and shown
   as plaza 2. */
void UsLobby_OnPlazaList(UsResult *result, UsPlaceList *list) {
    UsPlace *place;

    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.burst[2].res = 1;
        place = list->places;
        if (list->count != 0) {
            strcpy(UsSys.plazaWorld.name, place->name);
            UsSys.plazaWorld.id = place->id;
            UsSys.plazaWorld.players = place->players;
            UsSys.plazaWorld.unk18 = place->unk18;
            UsSys.plazaWorld.unk14 = place->unk14;
            UsSys.plazaWorld.unk1C = place->unk1C;
            CnetSys_w.plaza[1].id = 2;
            CnetSys_w.plaza[1].status = 3;
            CnetSys_w.plaza[1].ja = place->players;
        }
        US(u16, 0x3BCA) = 2;
    } else if (result->status == 0x27) {
        CnetSys_w.burst[2].res = 2;
    }
}

/* The library's answer to burst job 3, a part of the list of lobbies. A lobby's number is the last two digits of its
   world's name. */
#ifdef VERSION_F2
int UsFront_5A2870(u16 lobby);

/* File 2 has ten lobbies, keeps them in the first table, and asks the front end for each one's status. */
void UsLobby_OnLobbyList(UsResult *result, UsPlaceList *list) {
    char name[0x14];
    UsPlace *place;
    int count;
    int i;
    int n;
    int j;
    int k;
    int len;

    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.burst[2].res = 1;
        count = list->count;
        place = list->places;
        for (i = 0; i < count; i++) {
            memset(name, 0, 0x14);
            strcpy(name, place->name);
            len = strlen(name);
            n = (name[len - 2] - '0') * 10;
            n += name[len - 1] - '0';
            k = n - 1;
            if (0 <= k && k < 10) {
                strcpy(UsSys.lobbyWorlds[k].name, place->name);
                j = n - 1;
                UsSys.lobbyWorlds[k].id = place->id;
                UsSys.lobbyWorlds[k].players = place->players;
                UsSys.lobbyWorlds[k].unk18 = place->unk18;
                UsSys.lobbyWorlds[k].unk14 = place->unk14;
                UsSys.lobbyWorlds[k].unk1C = place->unk1C;
                CnetSys_w.plaza[j].ja = place->players;
                CnetSys_w.plaza[j].status = UsFront_5A2870(j);
            }
            place++;
        }
        US(u16, 0x3BCA) = 10;
    } else if (result->status == 0x27) {
        CnetSys_w.burst[2].res = 2;
    }
}
#else
void UsLobby_OnLobbyList(UsResult *result, UsPlaceList *list) {
    char name[0x14];
    UsPlace *place;
    int count;
    int i;
    int n;
    CNET_PIECE *lp;
    int k;
    int len;

    US_ANSWERED();
    if (result->status == 0) {
        count = list->count;
        place = list->places;
        for (i = 0; i < count; i++) {
            if (gUsLobbyCount < 99) {
                memset(name, 0, 0x14);
                strcpy(name, place->name);
                len = strlen(name);
                n = (name[len - 2] - '0') * 10;
                n += name[len - 1] - '0';
                k = n - 1;
                if (0 <= k && k < 100) {
                    strcpy(UsSys.lobbyWorlds[k].name, place->name);
                    UsSys.lobbyWorlds[k].id = place->id;
                    lp = &CnetSys_w.lobby[n - 1];
                    UsSys.lobbyWorlds[k].players = place->players;
                    UsSys.lobbyWorlds[k].unk18 = place->unk18;
                    UsSys.lobbyWorlds[k].unk14 = place->unk14;
                    UsSys.lobbyWorlds[k].unk1C = place->unk1C;
                    lp->id = n;
                    lp->status = 3;
                    lp->ja = place->players;
                }
                gUsLobbyCount++;
            }
            place++;
        }
        if (result->more != 1 || result->left == 0) {
            CnetSys_w.burst[3].res = 1;
            US(u16, 0x3BCC) = gUsLobbyCount;
        }
    } else if (result->status == 0x27) {
        CnetSys_w.burst[3].res = 2;
    }
}
#endif

#ifdef VERSION_F2
extern s32 gUsLobbyKinds[];                     /* 0x626DD0 */
int UsLobby_GetPlace(u8 kind);
extern s32 gUsGameKinds[];
int Snap_RequestFilteredGameList(int connection, UsListFilter *filter, int count, void (*cb)());
void UsLobby_OnWaiterB(UsResult *result, void *data);
void UsLobby_OnGamePlayerCount();
extern UsWaiter gUsWaitersB[10];

/* File 2's burst job 3: a plaza has six lobbies, which are not places of the service; each takes the plaza's world.
   Then the plaza's games of each of four kinds are listed in turn, and UsLobby_OnGamePlayerCount counts their
   players. */
void __cnet_bgProg_ReadLobbyAllocation(void) {
    CNET_BURST *b = &CnetSys_w.burst[3];
    UsListFilter filter;
    CNET_RES res;
    int i;
    int conn;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->a08 = 1;
            b->a0C = 0;
            b->res = 0;
            US(u16, 0x12E6) = 0;
            US(u16, 0x3BCC) = 0;
            memset(CnetSys_w.lobby, 0, 0x8DC);
            memset(US_ROOM.lobbyGames, 0, 0xFC);
            US_ROOM.lobbyCount = 6;
            for (i = 0; i < 6; i++) {
                US_ROOM.lobbyGames[i].world = US_ROOM.worlds.all[(u16)UsLobby_GetPlace(0)].id;
                US_ROOM.lobby[i].id = i + 1;
                US_ROOM.lobby[i].status = 3;
                US_ROOM.lobby[i].ja = 0;
            }
            break;
        case 1:
            b->x21++;
            memset(&filter, 0, 0x3C);
            filter.term[0].tag = 0x4C4F4944;
            filter.term[0].kind = 1;
            filter.term[0].value = (s32)&US_ROOM.worlds.from1.rest[(u16)UsLobby_GetPlace(0) - 1];
            filter.term[1].tag = 0x53544154;
            filter.term[1].kind = 0x21;
            conn = US(s32, 0x35500);
            filter.term[1].value = (s32)gUsLobbyKinds;
            filter.term[2].tag = 0x53544154;
            filter.term[2].kind = 0x21;
            filter.term[2].value = (s32)&gUsGameKinds[b->a0C * 2 + 2];
            UsLobby_SetPair(Snap_RequestFilteredGameList(conn, &filter, US_ROOM.listLimitB,
                                                         UsLobby_OnWaiterB),
                            UsLobby_OnGamePlayerCount, (void **)&gUsWaitersB[1]);
            break;
        case 2:
            if (b->res == 1) {
                b->res = 0;
                b->a0C++;
                if ((u32)b->a0C < 4) {
                    b->x21 = 1;
                } else {
                    b->x21 = 3;
                }
            } else if (b->res == 2) {
                b->x21 = 4;
            }
            break;
        case 3:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 4:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}
#else
/* Burst job 3: asks the library for the lobbies, which are the worlds with one of two names, and reports the result.
   The Japanese counterpart is __cnet_bgProg_ReadLobbyAllocation in cnlbs.c. */
void __cnet_bgProg_ReadLobbyAllocation(void) {
    CNET_BURST *b = &CnetSys_w.burst[3];
    UsListFilter filter;
    CNET_RES res;
    int count;
    u8 plaza;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            US(u16, 0x12E6) = 0;
            US(u16, 0x3BCC) = 0;
            memset(CnetSys_w.lobby, 0, 0x1484);
            memset(UsSys.lobbyWorlds, 0, 0xE34);
            memset(&filter, 0, 0x3C);
            plaza = US(u8, 0x3BDA);
            if (plaza == 1) {
                filter.term[0].tag = 0x4E414D45;
                filter.term[0].kind = 0x44;
                filter.term[0].value = gUsWorldNames[0];
                filter.term[1].tag = 0x4E414D45;
                filter.term[1].kind = 0x46;
                filter.term[1].value = gUsWorldNames[1];
                count = 5;
            } else if (plaza == 2) {
                filter.term[0].tag = 0x4E414D45;
                filter.term[0].kind = 0x44;
                filter.term[0].value = gUsWorldNames[2];
                filter.term[1].tag = 0x4E414D45;
                filter.term[1].kind = 0x46;
                filter.term[1].value = gUsWorldNames[3];
                count = 99;
            }
            gUsLobbyCount = 0;
            Snap_RequestWorldList(US(s32, 0x35500), &filter, count, UsLobby_OnLobbyList);
            break;
        case 1:
            if (b->res == 1) {
                b->res = 0;
                b->x21 = 5;
            } else if (b->res == 2) {
                b->x21 = 6;
            }
            break;
        case 2:
        case 3:
        case 4:
            break;
        case 5:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 6:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}
#endif

/* The library's answer to burst job 4, a part of the list of games in the lobby. Each becomes a room, in the order
   listed; a game with bit 30 of its flags set is left out. */
/* The lobby client's work area once more, as one object with the members this file reads by name. The disc's code
   keeps the number of games in a register across stores to these members, which the compiler only does for members
   of a named object, not for the addresses the US() macro forms. */
typedef struct UsCnetMember {
    char id[0x10];
    char name[0x14];
    char data[0xF4];
} UsCnetMember;

/* A player of the game as the game report lists it, and as the client keeps it. */
typedef struct UsCnetReportPlayer {
    char id[0x10];
    char name[0x14];
    char data[0x128];
    u8 number;
    u8 unk14D[3];
} UsCnetReportPlayer;

typedef struct UsCnetPlayer {
    char id[0x10];
    char name[0x14];
    char data[0xF0];
} UsCnetPlayer;

typedef struct UsCnetGameMember {
    char id[0x10];
    u8 unk10[0x104];
} UsCnetGameMember;

typedef struct UsCnet {
    u8 unk0[US_AT(0x1636)];
    char roomName[0x10];        /* 0x1636 the room being made: its name, */
    char roomPassword[9];       /* 0x1646 its password, */
    u8 roomChoices[0x20];       /* 0x164F and the value chosen for each rule */
    u8 unk166F[US_AT(0x2C7E) - US_AT(0x166F)];
    UsCnetMember newMember;     /* 0x2C7E the member the last notice was about */
    u8 unk2D96[US_AT(0x31F2) - US_AT(0x2D96)];
    UsCnetMember members[4];
    UsCnetMember annexMembers[4];
    u8 unk3AB2[US_AT(0x3BDC) - US_AT(0x3AB2)];
    u8 roomNumber;              /* 0x3BDC the room the player is in */
    u8 unk3BDD[US_AT(0x50CC) - US_AT(0x3BDD)];
    CNET_PIECE room[30];
    u8 unk56E4[US_AT(0x2ECF0) - US_AT(0x56E4)];
    UsCnetReportPlayer report[4];
    u8 unk2F230[US_AT(0x2F608) - US_AT(0x2F230)];
    u8 record[0x154];           /* 0x2F608 the player's record: the number of entries, then the entries */
    char inviteFrom[0x10];      /* 0x2F75C the invitation shown: who sent it, */
    char inviteText[0x300];     /* 0x2F76C and its text */
    u8 unk2FA6C[US_AT(0x31D6C) - US_AT(0x2FA6C)];
    u8 recordCount;             /* 0x31D6C the entries asked for: how many, */
    u8 recordNumbers[0x30];     /* 0x31D6D and their numbers */
    u8 unk31D9D[US_AT(0x363DC) - US_AT(0x31D9D)];
    UsPlace games[30];
#ifdef VERSION_F2
    u8 f2_34954[0xF];           /* File 2 keeps the measurement and the game's state here */
#endif
    u8 loadKind;                /* 0x36814 what the host is loading, */
    u8 loadStep;                /* 0x36815 and how far it is */
    u8 loaded[4];               /* 0x36816 how far each player of the game has loaded: 1, then 2 */
    u8 unk3681A[US_AT(0x36C6E) - US_AT(0x3681A)];
    UsCnetGameMember gameMembers[4];
    u8 unk370BE[US_AT(0x37540) - US_AT(0x370BE)];
    UsCnetPlayer players[4];
} UsCnet;

extern UsCnet gUsCnet;                          /* 0x643E10, the address of CnetSys_w */

#ifdef VERSION_F2
/* A game as File 2's library lists it, with one more word after the name. */
typedef struct UsGamePlace {
    char name[0x10];
    s32 unk10;
    s32 players;        /* 0x14 */
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 id;             /* 0x24 */
} UsGamePlace;

typedef struct UsGamePlaceList {
    u8 unk0[8];
    s32 count;
    UsGamePlace places[1];
} UsGamePlaceList;
#else
#define UsGamePlace UsPlace
#define UsGamePlaceList UsPlaceList
#endif

#ifdef VERSION_F2
/* The library's answer to a list of a lobby's games that is only counted: adds the games' players to the first
   lobby's count. */
void UsLobby_OnGamePlayerCount(UsResult *result, UsGamePlaceList *list) {
    UsGamePlace *place;
    int count;
    int i;

    US_ANSWERED();
    if (result->status == 0) {
        count = list->count;
        place = list->places;
        for (i = 0; i < count; i++) {
            CnetSys_w.lobby[0].ja += (u16)place->players;
            place++;
        }
        if (result->more != 1 || result->left == 0) {
            CnetSys_w.burst[3].res = 1;
        }
    } else if (result->status == 0x27) {
        CnetSys_w.burst[3].res = 2;
    }
}

/* The library's answer to burst job 6 when nothing comes back with it. */
void UsLobby_OnJob6Done(UsResult *result) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.burst[6].res = 1;
    } else if (result->status == 0x27) {
        CnetSys_w.burst[6].res = 2;
    }
}
#endif

void UsLobby_OnGameList(UsResult *result, UsGamePlaceList *list) {
    UsGamePlace *place;
    int count;
    int i;

    US_ANSWERED();
    if (result->status == 0) {
        count = list->count;
        place = list->places;
        for (i = 0; i < count; i++) {
            if (!(place->unk18 & 0x40000000)) {
                if (gUsGameCount < 30) {
                    strcpy(gUsCnet.games[gUsGameCount].name, place->name);
                    {
                        gUsCnet.games[gUsGameCount].id = place->id;
                        gUsCnet.games[gUsGameCount].players = place->players;
                        gUsCnet.games[gUsGameCount].unk1C = place->unk1C;
                        gUsCnet.games[gUsGameCount].unk18 = place->unk18;
                        gUsCnet.games[gUsGameCount].unk14 = place->unk14;
                        if (place->players == place->unk1C) {
                            gUsCnet.room[gUsGameCount].status = 4;
                        } else {
                            gUsCnet.room[gUsGameCount].status = 3;
                        }
                        gUsCnet.room[gUsGameCount].id = gUsGameCount + 1;
                        gUsCnet.room[gUsGameCount].ri[0] = place->unk1C;
                        gUsCnet.room[gUsGameCount].ja = place->players;
                        gUsCnet.room[gUsGameCount].prop = (u32)place->unk18 >> 1;
                        if (gUsCnet.room[gUsGameCount].prop & 0x8000) {
                            gUsCnet.room[gUsGameCount].pwinfo = 1;
                        } else {
                            gUsCnet.room[gUsGameCount].pwinfo = 0;
                        }
                        strcpy(gUsCnet.room[gUsGameCount].name, place->name);
                    }
                    gUsGameCount++;
                }
            }
            place++;
        }
        US(u16, 0x3BCE) = 30;
        if (result->more != 1 || result->left == 0) {
            CnetSys_w.burst[4].res = 1;
        }
    } else if (result->status == 0x27) {
        CnetSys_w.burst[4].res = 2;
    }
}

extern u8 gUsInGame;                            /* 0x679350 */
void UsGame_ReadSettings(int own, int flags);   /* 0x58A600 */
int UsGame_SettingsBusy(void);                  /* 0x58A830 */
char *UsGame_SettingsName(void);                /* 0x58A840 */
int UsGame_Settings15(void);
char *UsGame_Settings25(void);
s16 UsGame_Settings12(void);

/* Burst job 5: reads a room's settings. In a game they come from the game the player is in, and the room takes that
   game's name; otherwise from the room's own flags. Another function moves the job on to step 1 or step 16.
   The Japanese counterpart is __cnet_bgProg_ReadRoomRule in src/online/lobby/talking_to_the_server/cnlbs.c. */
void __cnet_bgProg_ReadRoomRule(void) {
    CNET_BURST *b = &CnetSys_w.burst[5];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->res = 0;
            if (gUsInGame != 0) {
                UsGame_ReadSettings(0, 0);
                if (UsGame_SettingsBusy() == 0) {
                    memcpy(CnetSys_w.room[b->x14 - 1].name, UsGame_SettingsName(), 15);
                }
            } else {
                UsGame_ReadSettings(1, CnetSys_w.room[b->x14 - 1].prop);
            }
            break;
        case 1:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 16:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}

int UsLobby_GetPlace(u8 kind);

/* The ids of the games, by room number, which counts from 1. */
#define US_GAME_IDS ((UsWorldId *)((u8 *)&CnetSys_w + US_AT(0x363D8)))

#ifdef VERSION_F2
extern UsWorldId gUsGameIdsFrom1[];             /* 0x680DEC: US_GAME_IDS from room 1, as File 2's code names it */
#endif

typedef struct UsCreated {
    s32 unk0;
    s32 id;
} UsCreated;

/* The library's answer to burst job 6, which makes a game: the room the player chose takes the new game's id and
   the name that was asked for. */
void UsLobby_OnGameCreated(UsResult *result, UsCreated *made) {
    US_ANSWERED();
    if (result->status == 0) {
#ifdef VERSION_F2
        int n;

        CnetSys_w.burst[6].res = 1;
        gUsInGame = 1;
        n = (u16)UsLobby_GetPlace(2) - 1;
        gUsGameIdsFrom1[n].id = made->id;
        strcpy(CnetSys_w.room[n].name, (char *)&CnetSys_w + 0x16CA);
#else
        int n = US(u8, 0x3BDC);

        CnetSys_w.burst[6].res = 1;
        gUsInGame = 1;
        US_GAME_IDS[n].id = made->id;
        strcpy(CnetSys_w.room[n - 1].name, &US(char, 0x1636));
#endif
    } else if (result->status == 0x27) {
        CnetSys_w.burst[6].res = 2;
    }
}

extern u8 gUsPlaceFlag;                         /* 0x67B912: cleared when the player has left every place */
extern u8 gUsGameState;                         /* 0x679351 */
int Room_RequestLeave(void (*cb)());            /* 0x587C50 */
int UsLobby_RequestLobbyLeave(void (*cb)());    /* 0x587330 */

/* The answer to either request of burst job 12. */
void UsLobby_OnLeft(CNET_RES *answer) {
    CNET_RES res = *answer;

    if (res.val == 0) {
        CnetSys_w.burst[12].res = 1;
    } else {
        CnetSys_w.burst[12].res = 2;
    }
}

/* Burst job 12: takes the player out of the room, then out of the lobby, skipping a place the player is not in,
   and reports the result. */
#ifdef VERSION_F2
int UsLobby_GetPlace(u8 kind);
#endif
void UsLobby_LeaveEverything(void) {
    CNET_BURST *b = &CnetSys_w.burst[12];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->res = 0;
#ifdef VERSION_F2
            if (UsLobby_GetPlace(2) == 0) {
#else
            if (US(u8, 0x3BDC) == 0) {
#endif
                b->x21 = 2;
            } else {
                Room_RequestLeave(UsLobby_OnLeft);
            }
            break;
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
            } else if (b->res == 2) {
                b->x21 = 5;
            }
            break;
        case 2:
            b->x21++;
            b->res = 0;
#ifdef VERSION_F2
            if ((UsLobby_GetPlace(1) == 0 && UsLobby_GetPlace(0) == 0) || F2W(u8, 0x3C74) != 0) {
#else
            if (US(u8, 0x3BDB) == 0 && US(u8, 0x3BDA) != 2) {
#endif
                b->x21 = 4;
            } else {
                UsLobby_RequestLobbyLeave(UsLobby_OnLeft);
            }
            break;
        case 3:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
            } else if (b->res == 2) {
                b->x21 = 5;
            }
            break;
        case 4:
#ifdef VERSION_F2
            if (gUsPlaceFlag != 0) {
                UsLobby_ClearPlace(0);
                UsLobby_ClearPlace(1);
                UsLobby_ClearPlace(2);
            } else {
                __cnet_SetEntryFloorInfo(0);
                __cnet_SetEntryFloorInfo(1);
                __cnet_SetEntryFloorInfo(2);
            }
#else
            UsLobby_ClearPlace(0);
            UsLobby_ClearPlace(1);
            UsLobby_ClearPlace(2);
#endif
            gUsPlaceFlag = 0;
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 5:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}

/* Gives the number of rooms in the list. */
int UsLobby_GetRoomCount(u16 *count) {
    *count = US(u16, 0x3BCE);
    return 0;
}

/* Gives the last number received. */
int UsLobby_GetLastNumber(u16 *number) {
    *number = US(u16, 0x12E6);
    return 0;
}

/* Gives the number of players in the annex. */
int UsAnnex_GetPlayerCount(int unused, u16 *count) {
    *count = US(u16, 0x2EBCC);
    return 0;
}

/* Gives the number of members listed for the annex. */
int UsAnnex_GetMemberCount(u16 *count) {
    *count = US(u16, 0x2EBCA);
    return 0;
}

/* Asks for the number of players in the annex. The US service has no such request: the answer is ready at once.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
int Annex_RequestPlayerCount(int cb) {
    CnetSys_w.rres = 0;
    UsLobby_ReportResult(cb);
    return 0;
}

typedef struct UsDate {
    s16 part[3];
} UsDate;

/* Copies the three numbers kept at 0x2C78. */
void UsLobby_GetDate(UsDate *out) {
    *out = US(UsDate, 0x2C78);
}

/* Moves burst job 16 on to step 2. */
void UsLobby_AdvanceJob16(void) {
    CnetSys_w.burst[16].x21 = 2;
}

/* The library's answer to burst job 7. */
void UsLobby_OnJob7(UsResult *result) {
    if (result->status == 0) {
        CnetSys_w.burst[7].res = 1;
    } else if (result->status == 0x27) {
        CnetSys_w.burst[7].res = 2;
    }
}

/* The game the player is in starts: tells the lobby's event handler. */
int UsLobby_GameStarts(void) {
    gUsGameState = 3;
    _cnetEvent_JumpCallBack(1, 0);
    return 0;
}

/* The answer to burst job 15's request. */
void UsLobby_OnJob15(CNET_RES *answer) {
    CNET_RES res = *answer;

    US_ANSWERED();
    if (res.val == 0) {
        CnetSys_w.burst[15].res = 1;
    } else {
        CnetSys_w.burst[15].res = 2;
    }
}

/* What the library keeps about the game the player is in; the main executable holds the pointer. */
typedef struct UsGameInfo {
    s8 perm[4];                 /* 0x00 for each rule: whether it can be chosen, */
    s8 open[4];                 /* 0x04 whether it is in use, */
    s8 now[4];                  /* 0x08 and the value chosen */
    u8 tri[2][3];               /* 0x0C */
    s16 unk12;
    s8 busy;
    s8 unk15;
    char name[0xF];
    char unk25[1];
} UsGameInfo;

extern UsGameInfo *gUsGameInfo;                 /* 0x35E2FC */

int UsGame_SettingsBusy(void) {
    return gUsGameInfo->busy;
}

char *UsGame_SettingsName(void) {
    return gUsGameInfo->name;
}

int UsGame_Settings15(void) {
    return gUsGameInfo->unk15;
}

char *UsGame_Settings25(void) {
    return gUsGameInfo->unk25;
}

s16 UsGame_Settings12(void) {
    return gUsGameInfo->unk12;
}

#ifdef VERSION_F2
/* In File 2 the pointer leads to what the service says about each of the ten lobbies, and the game's settings
   come after them. */
typedef struct UsLobbySlot {
    u8 unk0[0x3C];
} UsLobbySlot;

typedef struct UsLobbyInfo {
    u8 unk0[0x1C];
    char unk1C[0x30];
    char unk4C[0x100];
    u8 status;                  /* 0x14C */
    char unk14D[0x10];
    char unk15D[0xE];
    s8 flags;                   /* 0x16B */
    UsLobbySlot slots[2];       /* 0x16C */
} UsLobbyInfo;

static UsLobbyInfo *UsInfo_Lobby(u16 lobby) {
    return &((UsLobbyInfo *)gUsGameInfo)[lobby];
}

char *UsInfo_Lobby1C(u16 lobby) {
    return UsInfo_Lobby(lobby)->unk1C;
}

char *UsInfo_Lobby4C(u16 lobby) {
    return UsInfo_Lobby(lobby)->unk4C;
}

int UsFront_5A2870(u16 lobby) {
    return UsInfo_Lobby(lobby)->status;
}

/* The game's settings, after the ten lobbies. */
static void *UsInfo_Game(void) {
    return (u8 *)gUsGameInfo + 0x12FC;
}

UsLobbySlot *UsInfo_LobbySlot(u16 lobby, u16 slot) {
    return &UsInfo_Lobby(lobby)->slots[slot];
}

int UsInfo_LobbyFlag0(u16 lobby) {
    return UsInfo_Lobby(lobby)->flags & 1;
}

char *UsInfo_Lobby14D(u16 lobby) {
    return UsInfo_Lobby(lobby)->unk14D;
}

char *UsInfo_Lobby15D(u16 lobby) {
    return UsInfo_Lobby(lobby)->unk15D;
}

int UsInfo_LobbyFlag1(u16 lobby) {
    return (UsInfo_Lobby(lobby)->flags >> 1) & 1;
}
#endif

/* Makes room id. The US service makes the game later, when its settings are sent (burst job 6), so this only notes
   the room and reports success at once.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server/net_levels_enter.c. */
#ifdef VERSION_F2
extern u8 gUsRoomScratch[0x20];              /* SLUS_209.84 0x682630: File 2 clears it when a room is made */
#endif
int cnLBS_RoomCreate(int id, void (*done)()) {
    CNET_RES res;

    UsLobby_SetEntering(2, id);
    __cnet_SetEntryFloorInfo(2);
    gUsInGame = 1;
#ifdef VERSION_F2
    memset(gUsRoomScratch, 0, 0x20);
#endif
    res.val = 0;
    done(&res, &res);
    return 0;
}

/* Asks for a room's two counts of users entered for the match. The US service has none: both become 0 and the
   answer is ready at once.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server/cnlbse.c. */
int cnLBS_Read_MatchEntryJoinUser(int room, int cb) {
    CnetSys_w.room[(u16)room - 1].ma = 0;
    CnetSys_w.room[(u16)room - 1].mb = 0;
    CnetSys_w.last_id = room;
    CnetSys_w.rres = 0;
    UsLobby_ReportResult(cb);
    return 0;
}

extern void (*gUsLeaveDone)();                  /* 0x679364 */
int Snap_LeaveWorld(int connection, void (*cb)());     /* 0x1E259C */
int Snap_LeaveGame(int connection, void (*cb)());      /* 0x1E26FC */
int Snap_SetGameValue(int connection, int tag, void *value, int size, int unk, void (*cb)());  /* 0x1E285C */
int cnLBS_PlazaEntry(int id, void (*cb)());

/* The library's answer when the player leaves a lobby (cnLBS_LobbyExit): passed on as the Japanese server's answer
   would be. */
void UsLobby_OnLobbyExit(UsResult *result) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = 0;
        UsLobby_ClearPlace(1);
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_PieceExit(1);
    _cnet_Return_CallBack(0);
}

/* The library's answer when the player leaves a lobby of the second plaza: the player goes back to that plaza. */
void UsLobby_OnLobbyExitToPlaza(UsResult *result) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = 0;
        UsLobby_ClearPlace(1);
        cnLBS_PlazaEntry(2, gUsLeaveDone);
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
        UsLobby_ReportResult((int)gUsLeaveDone);
    }
}

/* Leaves the lobby the player is in; cb is the callback. Returns the request's slot, -1 when none is free.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
#ifdef VERSION_F2
/* File 2: a lobby is not a place of its service, so the answer is ready at once. */
int cnLBS_LobbyExit(void (*cb)()) {
    CnetSys_w.rres = 0;
    UsLobby_ReportResult((int)cb);
    return 0;
}
#else
int cnLBS_LobbyExit(void (*cb)()) {
    int slot;
    int seq;
    u8 plaza = US(u8, 0x3BDA);

    if (plaza == 1) {
        slot = __cnetSub_Set_BgProcess(1, 0, cb);
        if (slot != -1) {
                seq = __cnet_SendReq_PieceExit(1);
            CnetSys_w.bg[slot].rcmd = seq;
            CnetSys_w.bg[slot].cmd = Snap_LeaveWorld(US(s32, 0x35500), UsLobby_OnLobbyExit);
            return slot;
        }
        return -1;
    } else if (plaza == 2) {
        gUsLeaveDone = cb;
        Snap_LeaveWorld(US(s32, 0x35500), UsLobby_OnLobbyExitToPlaza);
        return 0;
    }
    return -1;
}
#endif

/* The library's answer to UsLobby_RequestLobbyLeave; the same code as UsLobby_OnLobbyExit. */
void UsLobby_OnLobbyLeave(UsResult *result) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = 0;
        UsLobby_ClearPlace(1);
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_PieceExit(1);
    _cnet_Return_CallBack(0);
}

/* Leaves the lobby as a step of leaving everything (burst job 12); cb is the callback. Returns the request's slot,
   -1 when none is free. */
int UsLobby_RequestLobbyLeave(void (*cb)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);
    int seq;

    if (slot != -1) {
        seq = __cnet_SendReq_PieceExit(1);
        CnetSys_w.bg[slot].rcmd = seq;
        CnetSys_w.bg[slot].cmd = Snap_LeaveWorld(US(s32, 0x35500), UsLobby_OnLobbyLeave);
        return slot;
    }
    return -1;
}

/* Does nothing: the callback of a request whose answer nobody waits for. */
void UsLobby_OnNothing(void) {
    US_ANSWERED();
}

/* The library's answer when the player leaves a game. */
void UsLobby_OnRoomLeave(UsResult *result) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = 0;
        UsLobby_ClearPlace(2);
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_PieceExit(2);
    _cnet_Return_CallBack(0);
}

/* Leaves the room; cb is the callback. Without a game there is nothing to leave and the answer is ready at once.
   The player who made the game first sets bit 30 of its 'STAT' value, which takes it off the list of games.
   Returns the request's slot, -1 when none is free.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
int Room_RequestLeave(void (*cb)()) {
    CNET_RES res;
    int value;
    int slot;
    int seq;

    if (gUsGameState == 0) {
        UsLobby_ClearPlace(2);
        res.val = 0;
        cb(&res, &res);
        return 0;
    }
    slot = __cnetSub_Set_BgProcess(1, 0, cb);
    if (slot != -1) {
        gUsGameState = 3;
        if (gUsInGame != 0) {
            value = 0x40000000;
            Snap_SetGameValue(US(s32, 0x35500), 0x53544154, &value, 4, 0, UsLobby_OnNothing);
        }
        seq = __cnet_SendReq_PieceExit(2);
        CnetSys_w.bg[slot].rcmd = seq;
        CnetSys_w.bg[slot].cmd = Snap_LeaveGame(US(s32, 0x35500), UsLobby_OnRoomLeave);
        return slot;
    }
    return -1;
}

void UsFront_CountChanged(CNET_RES *unused);    /* 0x59A1C0 */
int Snap_WatchWorldValue(int connection, int world, int tag, void (*cb)());   /* 0x1E2D60 */
int Snap_EnterWorld(int connection, int world, void (*cb)());                  /* 0x1E1F1C */

typedef struct UsWorldValue {
    s32 world;
    s32 tag;
    s32 value;
} UsWorldValue;

/* The library's news of a value of a world. While the player is in the second plaza and in no lobby, that plaza's
   'USER' value is its number of players. */
void UsLobby_OnPlazaValue(UsResult *result, UsWorldValue *news) {
    CNET_RES res;

    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = 0;
        if (US(u8, 0x3BDA) == 2 && US(u8, 0x3BDB) == 0 && news->world == UsSys.plazaWorld.id
                && news->tag == 0x55534552) {
            UsSys.plazaWorld.players = news->value;
            CnetSys_w.plaza[1].ja = news->value;
            UsFront_CountChanged(&res);
        }
    }
}

#ifdef VERSION_F2
void UsLobby_SendKeptName(void);
void UsLobby_SetServerMessage(int n);

/* File 2: the library's answer when the player enters a plaza, passed on as the Japanese server's answer would be.
   The kept name is sent after a success; a failure leaves message 5. */
void UsLobby_OnPlazaEntry(UsResult *result) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = 0;
        __cnet_SetEntryFloorInfo(0);
        UsLobby_SendKeptName();
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
        UsLobby_SetServerMessage(5);
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_PieceEntry(0, 0);
    _cnet_Return_CallBack(0);
}

/* File 2: enters plaza id, one of the worlds of the list; cb is the callback. Returns the request's slot, -1 when
   none is free. */
int cnLBS_PlazaEntry(int id, void (*cb)()) {
    int slot;
    int seq;

    F2W(u8, 0x35D30) = 0;
    F2W(u16, 0x35D32) = 0;
    slot = __cnetSub_Set_BgProcess(1, 0, cb);
    if (slot != -1) {
        UsLobby_SetEntering(0, id);
        seq = __cnet_SendReq_PieceEntry(0);
        CnetSys_w.bg[slot].rcmd = seq;
        CnetSys_w.bg[slot].cmd = Snap_EnterWorld(US(s32, 0x35500), US_WORLD_IDS[(u16)id].id, UsLobby_OnPlazaEntry);
        return slot;
    }
    return -1;
}
#else
/* The library's answer when the player enters the second plaza: passed on as the Japanese server's answer would
   be, and the plaza's number of players is watched from now on. */
void UsLobby_OnPlazaEntry(UsResult *result) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = 0;
        __cnet_SetEntryFloorInfo(0);
        Snap_WatchWorldValue(US(s32, 0x35500), UsSys.plazaWorld.id, 0x55534552, UsLobby_OnPlazaValue);
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_PieceEntry(0, 0);
    _cnet_Return_CallBack(0);
}

/* Enters plaza id; cb is the callback. The first plaza is not a place of the US service, so the answer is ready at
   once; the second is the world found by burst job 2. Returns the request's slot, -1 when none is free.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server/net_levels_enter.c. */
int cnLBS_PlazaEntry(int id, void (*cb)()) {
    CNET_RES res;
    int slot;
    int seq;
    u16 plaza = id;

    if (plaza == 1) {
        UsLobby_SetEntering(0, id);
        __cnet_SetEntryFloorInfo(0);
        res.val = 0;
        cb(&res, &res);
        return 0;
    } else if (plaza == 2) {
        slot = __cnetSub_Set_BgProcess(1, 0, cb);
        if (slot != -1) {
            seq = __cnet_SendReq_PieceEntry(0, id);
            CnetSys_w.bg[slot].rcmd = seq;
            CnetSys_w.bg[slot].cmd = Snap_EnterWorld(US(s32, 0x35500), UsSys.plazaWorld.id, UsLobby_OnPlazaEntry);
            UsLobby_SetEntering(0, id);
            return slot;
        }
        return -1;
    }
    return -1;
}
#endif

/* One member of the lobbies' worlds, addressed as a table of its own (0x10 players, 0x18 the most players):
   the disc's code starts from the member's address, not from the table's. */
#define US_WORLD_PART(member) ((UsWorldId *)((u8 *)&CnetSys_w + US_AT(0x355A8) + (member)))

/* The library's news of a value of a world, asked for by UsLobby_ReadLobbyUsers. In the second plaza with no lobby
   entered it is that plaza's number of players; otherwise it belongs to one of the lobbies: 'USER' is its number of
   players and 'MAXI' the most it takes. Then passed on as the Japanese server's answer would be. */
void UsLobby_OnLobbyValue(UsResult *result, void *data) {
    int k;

    US_ANSWERED();
    if (result->status == 0) {
        UsWorldValue *news = data;

        CnetSys_w.rres = 0;
        if (US(u8, 0x3BDA) == 2 && US(u8, 0x3BDB) == 0) {
            if (news->world == UsSys.plazaWorld.id && news->tag == 0x55534552) {
                UsSys.plazaWorld.players = news->value;
                CnetSys_w.plaza[1].ja = news->value;
            }
        } else {
            k = UsLobby_FindWorld(news->world);
            if (k != -1) {
                switch (news->tag) {
                case 0x55534552:
                    US_WORLD_PART(0x10)[k].id = news->value;
                    CnetSys_w.lobby[k].ja = news->value;
                    break;
                case 0x4D415849:
                    US_WORLD_PART(0x18)[k].id = news->value;
                    CnetSys_w.lobby[k].ri[0] = news->value;
                    break;
                }
            }
        }
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_PieceJoinUser(1, 0);
    _cnet_Return_CallBack(0);
}

/* Asks for the number of players in lobby id, or in the second plaza when the player is there and in no lobby; cb
   is the callback. Returns the request's slot, -1 when none is free. */
int UsLobby_ReadLobbyUsers(int id, void (*cb)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);
    int seq;
    int world;

    if (slot != -1) {
        seq = __cnet_SendReq_PieceJoinUser(1, id);
        CnetSys_w.bg[slot].rcmd = seq;
        if (US(u8, 0x3BDA) == 2 && US(u8, 0x3BDB) == 0) {
            world = UsSys.plazaWorld.id;
        } else {
            world = US_WORLD_IDS[(u16)id].id;
        }
        CnetSys_w.bg[slot].cmd = Snap_WatchWorldValue(US(s32, 0x35500), world, 0x55534552, UsLobby_OnLobbyValue);
        return slot;
    }
    return -1;
}

/* Copies the last part of a lobby's name. */
int UsLobby_ReadLobbyNameTail(int id, char *out) {
#ifdef VERSION_F2
    strcpy(out, CnetSys_w.plaza[(u16)id - 1].name);
#else
    strcpy(out, &CnetSys_w.lobby[(u16)id - 1].name[0x13]);
#endif
    return 0;
}

extern char gUsLostPlaceMessage[];              /* 0x622080 */

/* The library's answer when the player is put back into the second plaza after a lobby could not be entered: the
   lobby entry has failed either way. If the plaza cannot be entered either, the player is nowhere and the event
   handler is told with a message. */
void UsLobby_OnPlazaReentry(UsResult *result) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = -1;
        UsLobby_ReportResult((int)gUsLeaveDone);
    } else if (result->status == 0x27) {
        strcpy(CnetSys_w.srvmsg, gUsLostPlaceMessage);
        _cnetEvent_JumpCallBack(2, 0);
    }
}

/* The library's answer when the player enters a lobby. A failure from the second plaza first puts the player back
   into that plaza; otherwise the answer is passed on as the Japanese server's would be. */
void UsLobby_OnLobbyEntry(UsResult *result) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = 0;
        __cnet_SetEntryFloorInfo(1);
    } else if (result->status == 0x27) {
        if (US(u8, 0x3BDA) == 1) {
            CnetSys_w.rres = -1;
        } else {
            Snap_EnterWorld(US(s32, 0x35500), UsSys.plazaWorld.id, UsLobby_OnPlazaReentry);
            return;
        }
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_PieceEntry(1, 0);
    _cnet_Return_CallBack(0);
}

/* The library's answer when the player has left the second plaza to enter one of its lobbies: now the lobby is
   entered. */
void UsLobby_OnPlazaLeftForLobby(UsResult *result) {
    int slot;
    int seq;

    US_ANSWERED();
    if (result->status == 0) {
        slot = __cnetSub_Set_BgProcess(1, 0, gUsLeaveDone);
        if (slot != -1) {
            seq = __cnet_SendReq_PieceEntry(1, 0);
            CnetSys_w.bg[slot].rcmd = seq;
            CnetSys_w.bg[slot].cmd = Snap_EnterWorld(US(s32, 0x35500), US_WORLD_IDS[US(u8, 0x3BD1)].id,
                                                      UsLobby_OnLobbyEntry);
        } else {
            strcpy(CnetSys_w.srvmsg, gUsLostPlaceMessage);
            _cnetEvent_JumpCallBack(2, 0);
        }
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
        UsLobby_ReportResult((int)gUsLeaveDone);
    }
}

/* Enters lobby id; cb is the callback. From the second plaza the player first leaves that plaza's world. Returns
   the request's slot, -1 when none is free.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server/net_levels_enter.c. */
#ifdef VERSION_F2
/* File 2: a lobby is not a place of its service, so the answer is ready at once. */
int cnLBS_LobbyEntry(int id, void (*cb)()) {
    CNET_RES res;

    F2W(u8, 0x34961) = 0;
    UsLobby_SetEntering(1, id);
    __cnet_SetEntryFloorInfo(1);
    res.val = 0;
    cb(&res, &res);
    return 0;
}

void UsLobby_PingJob(void);

/* File 2: starts burst job 17, which measures the way to the plaza's game servers; id is the plaza and cb the
   callback. Returns 0, or -1 while the job is running. */
int UsLobby_StartPingJob(int id, void (*cb)()) {
    if (CnetSys_w.burst[17].state == 0) {
        CnetSys_w.burst[17].cb = cb;
        CnetSys_w.burst[17].x14 = id & 0xFFFF;
        CnetSys_w.burst[17].state = 1;
        CnetSys_w.burst[17].run = (void (*)(int))UsLobby_PingJob;
        CnetSys_w.burst[17].x21 = 0;
        return 0;
    }
    return -1;
}
#else
int cnLBS_LobbyEntry(int id, void (*cb)()) {
    int slot;
    int seq;
    u8 plaza;

    gUsGameState = 0;
    plaza = US(u8, 0x3BDA);
    if (plaza == 1) {
        slot = __cnetSub_Set_BgProcess(1, 0, cb);
        if (slot != -1) {
            seq = __cnet_SendReq_PieceEntry(1, id);
            CnetSys_w.bg[slot].rcmd = seq;
            seq = Snap_EnterWorld(US(s32, 0x35500), US_WORLD_IDS[(u16)id].id, UsLobby_OnLobbyEntry);
            UsLobby_SetEntering(1, id);
            CnetSys_w.bg[slot].cmd = seq;
            return slot;
        }
        return -1;
    } else if (plaza == 2) {
        UsLobby_SetEntering(1, id);
        gUsLeaveDone = cb;
        Snap_LeaveWorld(US(s32, 0x35500), UsLobby_OnPlazaLeftForLobby);
        return 0;
    }
    return -1;
}
#endif

int Snap_WatchGameValue(int connection, int game, int tag, void (*cb)());      /* 0x1E2B18 */

/* One member of the games, addressed as a table of its own, like US_WORLD_PART (0x10 players, 0x1C the most
   players, 0x20 the id). */
#define US_GAME_PART(member) ((UsWorldId *)((u8 *)&CnetSys_w + US_AT(0x363DC) + (member)))

/* The library's news of a value of a game: 'USER' is its number of players and 'MAXI' the most it takes. Then
   passed on as the Japanese server's answer would be. */
void UsLobby_OnGameValue(UsResult *result, void *data) {
    int k;

    US_ANSWERED();
    if (result->status == 0) {
        UsWorldValue *news = data;

        CnetSys_w.rres = 0;
        k = UsLobby_FindGame(news->world);
        if (k != -1) {
            US_GAME_PART(0x20)[k].id = news->world;
            switch (news->tag) {
            case 0x55534552:
                US_GAME_PART(0x10)[k].id = news->value;
                CnetSys_w.room[k].ja = news->value;
                break;
            case 0x4D415849:
                US_GAME_PART(0x1C)[k].id = news->value;
                CnetSys_w.room[k].ri[0] = news->value;
                CnetSys_w.room[k].ri[3] = F2_REG(2, 1, 1);
                break;
            }
        }
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_PieceJoinUser(2, 0);
    _cnet_Return_CallBack(0);
}

/* Asks for the number of players in room id; cb is the callback. Returns the request's slot, -1 when none is free.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
int LobbyReq_Level2Name(int id, void (*cb)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);
    int seq;

    if (slot != -1) {
        seq = __cnet_SendReq_PieceJoinUser(2, id);
        CnetSys_w.bg[slot].rcmd = seq;
        CnetSys_w.bg[slot].cmd = Snap_WatchGameValue(US(s32, 0x35500), US_GAME_IDS[(u16)id].id, 0x55534552,
                                                      UsLobby_OnGameValue);
        return slot;
    }
    return -1;
}

/* Asks for the most players room id takes; cb is the callback. Returns the request's slot, -1 when none is free.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
int cnLBS_Read_RoomJoinInfo(int id, void (*cb)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);
    int seq;

    if (slot != -1) {
        seq = __cnet_SendReq_PieceJoinUser(2, id);
        CnetSys_w.bg[slot].rcmd = seq;
        CnetSys_w.bg[slot].cmd = Snap_WatchGameValue(US(s32, 0x35500), US_GAME_IDS[(u16)id].id, 0x4D415849,
                                                      UsLobby_OnGameValue);
        return slot;
    }
    return -1;
}

extern char *gUsMessages[];                     /* 0x60C720 */
extern char gUsDummyPassword[];                 /* 0x60C718 "dummy" */
extern s32 gUsRoomCountdown;                    /* 0x679360 */
extern u8 gUsRoomEntered;                       /* 0x679352 */
int Snap_EnterGame(int connection, int game, int password, int value, void (*cb)());   /* 0x1E231C */

typedef struct UsRefusal {
    s32 unk0;
    s32 reason;
} UsRefusal;

#ifdef VERSION_F2_PAL
#include "options.h"
extern char **gUsTextsByLanguage[];             /* 0x642BB0: the backend's texts, a table for each language */
char *strcat(char *, const char *);

/* The PAL disc's backend text n in the player's language. */
char *UsLobby_Text(u8 n) {
    u8 lang = 0;

    switch (gOptions.language) {
    case 1:
        lang = 0;
        break;
    case 2:
        lang = 1;
        break;
    case 3:
        lang = 2;
        break;
    case 4:
        lang = 3;
        break;
    case 5:
        lang = 4;
        break;
    }
    return gUsTextsByLanguage[lang][n];
}

/* Makes one of the messages the server's message. The PAL disc has them among its texts by language; message 0
   leaves the server's message empty. */
void UsLobby_SetServerMessage(int which) {
    u8 n;

    memset(CnetSys_w.srvmsg, 0, 0x300);
    switch (which & 0xFF) {
    case 1:
        n = 5;
        break;
    case 2:
        n = 6;
        break;
    case 3:
        n = 10;
        break;
    case 4:
        n = 7;
        break;
    case 5:
        n = 8;
        break;
    case 6:
        n = 9;
        break;
    case 7:
        n = 17;
        break;
    case 11:
        n = 3;
        break;
    case 10:
        n = 2;
        break;
    case 8:
        n = 0;
        break;
    case 9:
        n = 1;
        break;
    case 12:
        n = 4;
        break;
    case 13:
        n = 18;
        break;
    case 14:
        n = 19;
        break;
    case 0:
    default:
        return;
    }
    strcpy(CnetSys_w.srvmsg, UsLobby_Text(n));
}

/* Adds one of the messages to the end of the server's message. */
void UsLobby_AddServerMessage(int which) {
    u8 n;

    switch (which & 0xFF) {
    case 1:
        n = 5;
        break;
    case 2:
        n = 6;
        break;
    case 3:
        n = 10;
        break;
    case 4:
        n = 7;
        break;
    case 5:
        n = 8;
        break;
    case 6:
        n = 9;
        break;
    case 7:
        n = 17;
        break;
    case 11:
        n = 3;
        break;
    case 10:
        n = 2;
        break;
    case 8:
        n = 0;
        break;
    case 9:
        n = 1;
        break;
    case 12:
        n = 4;
        break;
    case 13:
        n = 18;
        break;
    case 14:
        n = 19;
        break;
    case 0:
    default:
        return;
    }
    strcat(CnetSys_w.srvmsg, UsLobby_Text(n));
}
#else
/* Makes one of the US messages the server's message. */
void UsLobby_SetServerMessage(int which) {
    memset(CnetSys_w.srvmsg, 0, 0x300);
    strcpy(CnetSys_w.srvmsg, gUsMessages[which & 0xFF]);
}
#endif

/* The library's answer when the player enters a game. A refusal becomes a message: one for reason 15, another for
   the rest. Then passed on as the Japanese server's answer would be. */
void UsLobby_OnRoomEntry(UsResult *result, UsRefusal *refusal) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = 0;
        __cnet_SetEntryFloorInfo(2);
        gUsGameState = 1;
        gUsRoomCountdown = 150;
        gUsRoomEntered = 1;
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
        if (refusal->reason == 15) {
            UsLobby_SetServerMessage(1);
        } else {
            UsLobby_SetServerMessage(2);
        }
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_RoomEntry(0, gUsDummyPassword);
    _cnet_Return_CallBack(0);
}

/* Enters room id with a password; cb is the callback. Returns the request's slot, -1 when none is free.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server/net_levels_enter.c. */
int cnLBS_RoomEntry(int id, int password, void (*cb)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);
    int seq;

    if (slot != -1) {
        seq = __cnet_SendReq_RoomEntry(id, password);
        CnetSys_w.bg[slot].rcmd = seq;
        seq = Snap_EnterGame(US(s32, 0x35500), US_GAME_IDS[(u16)id].id, password, 1, UsLobby_OnRoomEntry);
        UsLobby_SetEntering(2, id);
        CnetSys_w.bg[slot].cmd = seq;
        return slot;
    }
    return -1;
}

extern s32 gUsRoomFlags;                        /* 0x679354 */
int __cnet_SendReq_SetRoomProperty(int value);         /* 0x587FD0 */

/* The library's answer to UsLobby_SetRoomProperty: passed on as the Japanese server's answer would be. */
void UsLobby_OnRoomProperty(UsResult *result) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = 0;
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_SetRoomProperty(0);
    _cnet_Return_CallBack(0);
}

/* Sets the room's property; cb is the callback. In the first plaza it goes into the game's 'STAT' value, together
   with the room's flags; in the second it is only kept as the room's flags. Returns the request's slot, -1 when none
   is free. */
int UsLobby_SetRoomProperty(int property, void (*cb)()) {
    int slot;
    int seq;
    int value;
    u8 plaza = US(u8, 0x3BDA);

    if (plaza == 1) {
        slot = __cnetSub_Set_BgProcess(1, 0, cb);
        if (slot != -1) {
            seq = __cnet_SendReq_SetRoomProperty(property);
            CnetSys_w.bg[slot].rcmd = seq;
            value = (gUsRoomFlags | property) << 1;
            CnetSys_w.bg[slot].cmd = Snap_SetGameValue(US(s32, 0x35500), 0x53544154, &value, 4, 0,
                                                        UsLobby_OnRoomProperty);
            return slot;
        }
        return -1;
    } else if (plaza == 2) {
        gUsRoomFlags = property;
        return 0;
    }
    return -1;
}

void UsLobby_OnRoomClosed(UsResult *result);

/* Sets the game's 'STAT' value to a property with bit 30, which takes the game off the list of games; cb is the
   callback. Returns the request's slot, -1 when none is free. */
int UsLobby_CloseRoom(int property, void (*cb)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);
    int seq;
    int value;

    if (slot != -1) {
        seq = __cnet_SendReq_SetRoomProperty(property);
        CnetSys_w.bg[slot].rcmd = seq;
#ifdef VERSION_F2
        value = (US(u32, 0x35538) & 0x0F000000) << 1;
#else
        value = property << 1;
#endif
        value |= 0x40000000;
        CnetSys_w.bg[slot].cmd = Snap_SetGameValue(US(s32, 0x35500), 0x53544154, &value, 4, 0, UsLobby_OnRoomClosed);
        return slot;
    }
    return -1;
}

/* The library's answer to UsLobby_CloseRoom; the same code as UsLobby_OnRoomProperty. */
void UsLobby_OnRoomClosed(UsResult *result) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = 0;
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_SetRoomProperty(0);
    _cnet_Return_CallBack(0);
}

/* A member of the room, as the lobby's screens read it. */
typedef struct UsMember {
    char id[0x10];
    char name[0x14];
    u8 data[0xF4];
} UsMember;

typedef struct UsCnetMembers {
    u8 unk0[US_AT(0x31F2)];
    UsMember members[4];
    UsMember annexMembers[4];
} UsCnetMembers;

#define US_MEMBERS (*(UsCnetMembers *)&CnetSys_w).members
#define US_ANNEX_MEMBERS (*(UsCnetMembers *)&CnetSys_w).annexMembers
void UsLobby_LeaveEverything(void);

/* A player in the library's list of a game's players; the next one follows the data. */
typedef struct UsPlayer {
    char name[0x10];
    u32 code;
    s32 size;
    u8 data[1];
} UsPlayer;

typedef struct UsPlayerList {
    s32 unk0;
    s32 unk4;
    s32 count;
    UsPlayer players[1];
} UsPlayerList;

extern u8 gUsMemberCount;                       /* 0x643D58 */
int __cnet_SendReq_RoomMember();                /* 0x588520 */
int Snap_RequestGamePlayers(int connection, int game, void (*cb)());   /* 0x1E35E0 */

/* The library's answer to cnLBS_Read_RoomMemberList, a part of the list of the game's players. Each becomes a
   member: the id is the player's code as eight characters from '0' up, the name loses a '-' at its end. When the
   whole list has come, the answer is passed on as the Japanese server's would be. */
#ifdef VERSION_F2
void UsFront_5B33C0(u32 code, char *out);         /* writes a player's code as an id */
#endif
#ifdef VERSION_F2
void UsLobby_OnRoomMembers(UsResult *result, UsPlayerList *list) {
#else
void UsLobby_OnRoomMembers(void *answer, void *answerData) {
#endif
#ifdef VERSION_F2
    UsPlayer *player;
    u8 *data;
    int count;
    int i;
    int n;
#else
    int count;
    int i;
    UsResult *result = answer;
    UsPlayerList *list;
    UsPlayer *player;
    u8 *data;
    u32 code;
    int n;
#endif

    US_ANSWERED();
    if (result->status == 0) {
#ifdef VERSION_F2
        count = list->count;
#else
        count = ((UsPlayerList *)answerData)->count;
        list = answerData;
#endif
        player = list->players;
        CnetSys_w.rres = 0;
#ifdef VERSION_F2
        for (data = player->data, i = 0; i < count; i++) {
#else
        for (i = 0, data = player->data; i < count; i++) {
#endif
#ifdef VERSION_F2
            UsFront_5B33C0(player->code, gUsCnet.members[gUsMemberCount].id);
#else
            code = player->code;
            gUsCnet.members[gUsMemberCount].id[0] = ((code >> 28) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[1] = ((code >> 24) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[2] = ((code >> 20) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[3] = ((code >> 16) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[4] = ((code >> 12) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[5] = ((code >> 8) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[6] = ((code >> 4) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[7] = (code & 0xF) + '0';
#endif
            memset(gUsCnet.members[gUsMemberCount].name, 0, 0x10);
            strncpy(gUsCnet.members[gUsMemberCount].name, player->name, 0x10);
            n = strlen(gUsCnet.members[gUsMemberCount].name);
            if (gUsCnet.members[gUsMemberCount].name[n - 1] == '-') {
                gUsCnet.members[gUsMemberCount].name[n - 1] = 0;
            }
            memcpy(gUsCnet.members[gUsMemberCount].data, data, 0xF0);
            player = (UsPlayer *)(player->data + player->size);
            gUsMemberCount++;
            data = player->data;
        }
        US(u8, 0x2EBBC) = list->unk4;
        if (result->more == 1 && result->left != 0) {
            return;
        }
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_RoomMember(0);
    _cnet_Return_CallBack(0);
}

/* Clears the room's member list and asks for the players of room id's game; cb is the callback. Returns the
   request's slot, -1 when none is free.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
int cnLBS_Read_RoomMemberList(int id, void (*cb)()) {
    int slot;
    int seq;

    memset(US_MEMBERS, 0, 0x460);
    slot = __cnetSub_Set_BgProcess(1, 0, cb);
    if (slot != -1) {
        seq = __cnet_SendReq_RoomMember(id);
        CnetSys_w.bg[slot].rcmd = seq;
        seq = Snap_RequestGamePlayers(US(s32, 0x35500), US_GAME_IDS[(u16)id].id, UsLobby_OnRoomMembers);
        gUsMemberCount = 0;
        CnetSys_w.bg[slot].cmd = seq;
        return slot;
    }
    return -1;
}

/* Copies a member of the room out: the id, the name and the data.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
int cnLBS_Get_RoomMemberList(int index, char *id, char *name, void *data) {
    strcpy(id, US_MEMBERS[(u16)index].id);
    strcpy(name, US_MEMBERS[(u16)index].name);
    memcpy(data, US_MEMBERS[(u16)index].data, 0xF0);
    return 0;
}

/* Starts burst job 12 after noting the plaza, lobby and room to enter next; cb is the callback. Returns 0, or -1
   while the job is running.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
int LobbyReq_EnterLevels(int plaza, int lobby, int room, void (*cb)()) {
    if (CnetSys_w.burst[12].state == 0) {
        memset(US_MEMBERS, 0, 0x460);
        UsLobby_SetEntering(0, plaza);
        UsLobby_SetEntering(1, lobby);
        UsLobby_SetEntering(2, room);
        CnetSys_w.burst[12].cb = cb;
        gUsGameState = 3;
        CnetSys_w.burst[12].state = 1;
        CnetSys_w.burst[12].run = (void (*)(int))UsLobby_LeaveEverything;
        CnetSys_w.burst[12].x21 = 0;
        return 0;
    }
    return -1;
}

extern s32 gUsGameHandle;                       /* 0x679358 */
extern s32 gUsGameTime;                         /* 0x67935C, in frames */
extern void (*gUsTimeDone)();                   /* 0x679368 */
void UsFront_AskTimeLeft(int handle);           /* 0x59AB80 */

/* Asks how long the room has left; cb is the callback. In a game the time is known, in seconds; otherwise the
   front end is asked.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
int Lobby_AskRoomTimeLeft(int unused, void (*cb)()) {
    if (gUsInGame != 0) {
        CnetSys_w.rres = 0;
        US(u16, 0x2EBCC) = gUsGameTime / 30;
        UsLobby_ReportResult((int)cb);
    } else {
        gUsTimeDone = cb;
        UsFront_AskTimeLeft(gUsGameHandle);
    }
    return 0;
}

/* The message to the game being built, a part of the lobby client's work area (CnetSys_w + 0x37A10) that the
   disc's code addresses by itself; its length so far is the halfword after it. */
extern u8 gUsOutMessage[0xF0];                  /* 0x67B820 */

int Snap_SetUserData(int connection, void *data, void (*cb)());     /* 0x1E3990 */
void UsLobby_OnAnnexEntry(UsResult *result);

/* Enters the annex: sends the game the message being built, with a 1 put at its end; cb is the callback. Returns
   the request's slot, -1 when none is free. */
int UsAnnex_RequestEntry(void (*cb)()) {
    int slot;
    int seq;

    US_IN_ANNEX(gUsOutMessage) = 1;
    slot = __cnetSub_Set_BgProcess(1, 0, cb);
    if (slot != -1) {
        seq = __cnet_SendReq_AnnexEntry();
        CnetSys_w.bg[slot].rcmd = seq;
        CnetSys_w.bg[slot].cmd = Snap_SetUserData(US(s32, 0x35500), gUsOutMessage, UsLobby_OnAnnexEntry);
        return slot;
    }
    return -1;
}

/* The library's answer to UsAnnex_RequestEntry: passed on as the Japanese server's answer would be, with a message
   after a failure. */
void UsLobby_OnAnnexEntry(UsResult *result) {
    US_ANSWERED();
    if (result->status == 0) {
        CnetSys_w.rres = 0;
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
        UsLobby_SetServerMessage(3);
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_AnnexEntry();
    _cnet_Return_CallBack(0);
}

/* Leaves the annex: starts burst job 12 with the player placed in the second plaza, lobby 1 and room 1; cb is the
   callback. Returns 0, or -1 while the job is running.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
int Annex_RequestExit(void (*cb)()) {
    if (CnetSys_w.burst[12].state == 0) {
        memset(US_MEMBERS, 0, 0x460);
        CnetSys_w.burst[12].cb = cb;
#ifdef VERSION_F2
        US(u8, 0x3BDA) = 1;
        gUsGameState = 3;
        CnetSys_w.burst[12].run = (void (*)(int))UsLobby_LeaveEverything;
        US(u8, 0x3BDB) = 1;
#else
        US(u8, 0x3BDA) = 2;
        US(u8, 0x3BDB) = 1;
        gUsGameState = 3;
        CnetSys_w.burst[12].run = (void (*)(int))UsLobby_LeaveEverything;
#endif
        US(u8, 0x3BDC) = 1;
        CnetSys_w.burst[12].state = 1;
        CnetSys_w.burst[12].x21 = 0;
        return 0;
    }
    return -1;
}

extern s32 gUsAnnexGame;                        /* 0x8A6510 */
#ifdef VERSION_F2
void UsLobby_OnAnnexMembers(UsResult *result, UsPlayerList *list);
#else
void UsLobby_OnAnnexMembers(void *answer, void *answerData);
#endif

/* Clears both member lists and asks for the players of the annex's game; cb is the callback. Returns the request's
   slot, -1 when none is free.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server/cnlbse.c. */
int Annex_RequestMemberList(void (*cb)()) {
    int slot;
    int seq;

    memset(US_ANNEX_MEMBERS, 0, 0x460);
    memset(US_MEMBERS, 0, 0x460);
    slot = __cnetSub_Set_BgProcess(1, 0, cb);
    if (slot != -1) {
        seq = __cnet_SendReq_AnnexMember();
        CnetSys_w.bg[slot].rcmd = seq;
#ifdef VERSION_F2
        gUsMemberCount = 0;
        CnetSys_w.bg[slot].cmd = Snap_RequestGamePlayers(US(s32, 0x35500), gUsAnnexGame, UsLobby_OnAnnexMembers);
#else
        seq = Snap_RequestGamePlayers(US(s32, 0x35500), gUsAnnexGame, UsLobby_OnAnnexMembers);
        gUsMemberCount = 0;
        CnetSys_w.bg[slot].cmd = seq;
#endif
        return slot;
    }
    return -1;
}

/* Copies a member of the annex out: the id, the name and the data. */
int UsAnnex_GetMember(int index, char *id, char *name, void *data) {
    strcpy(id, US_ANNEX_MEMBERS[(u16)index].id);
    strcpy(name, US_ANNEX_MEMBERS[(u16)index].name);
    memcpy(data, US_ANNEX_MEMBERS[(u16)index].data, 0xF0);
    return 0;
}

/* The library's answer to cnLBS_Send_UserMiniData: passed on as the Japanese server's answer would be. */
void UsLobby_OnMiniDataSent(UsResult *result) {
    if (result->status == 0) {
        CnetSys_w.rres = 0;
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
    }
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendSet_MiniDataRegist(0, 0);
    _cnet_Return_CallBack(0);
}

/* Sends the player's small data to the game, and keeps a copy as the message being built; cb is the callback.
   Returns the request's slot, -1 when none is free.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
extern u8 gUsOutTail[0x10];                     /* SLUS_209.84 0x682520, File 2 only: goes out after the data */
int cnLBS_Send_UserMiniData(void *data, int size, void (*cb)()) {
    int slot;
    int seq;

    memset(gUsOutMessage, 0, 0xF0);
    memcpy(gUsOutMessage, data, (u16)size);
#ifdef VERSION_F2
    memcpy(gUsOutMessage + 0xE0, gUsOutTail, 0x10);
#else
    US(u16, 0x37B00) = size;
#endif
    slot = __cnetSub_Set_BgProcess(1, 0, cb);
    if (slot != -1) {
        seq = __cnet_SendSet_MiniDataRegist(data, size);
        CnetSys_w.bg[slot].rcmd = seq;
#ifdef VERSION_F2
        CnetSys_w.bg[slot].cmd = Snap_SetUserData(US(s32, 0x35500), gUsOutMessage, UsLobby_OnMiniDataSent);
#else
        CnetSys_w.bg[slot].cmd = Snap_SetUserData(US(s32, 0x35500), data, UsLobby_OnMiniDataSent);
#endif
        return slot;
    }
    return -1;
}

extern void (*gUsMatchDone)();                  /* 0x67936C */
void UsFront_AskMatchEntry(int handle);         /* 0x59AC60 */

/* Enters the player for the match, or with 0 takes the entry back; cb is the callback. In a game the room's count
   becomes 1 at once; otherwise the front end is asked.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
int Lobby_AskMatchEntry(int enter, void (*cb)()) {
    if ((enter & 0xFF) == 0) {
        CnetSys_w.rres = 0;
        UsLobby_ReportResult((int)cb);
        return 0;
    }
#ifdef VERSION_F2
    if (gUsInGame != 0) {
        int k = (u16)UsLobby_GetPlace(2) - 1;

        CnetSys_w.room[k].ma = 1;
        CnetSys_w.rres = 0;
        UsLobby_ReportResult((int)cb);
        CnetSys_w.rres = 0;
        CnetSys_w.last_id = k + 1;
        CnetSys_w.rcat = 0x10;
        _cnet_Return_CallBack(0x21);
        return 0;
    }
#else
    if (gUsInGame != 0) {
        CnetSys_w.room[US(u8, 0x3BDC) - 1].ma = 1;
        CnetSys_w.rres = 0;
        UsLobby_ReportResult((int)cb);
        return 0;
    }
#endif
    gUsMatchDone = cb;
    UsFront_AskMatchEntry(gUsGameHandle);
    return 0;
}

void UsLobby_Job7(void);
void UsLobby_OnJob7(UsResult *result);

/* Starts burst job 7; cb is the callback. Returns 0, or -1 while the job is running. */
int UsLobby_StartJob7(void (*cb)()) {
    if (CnetSys_w.burst[7].state == 0) {
        CnetSys_w.burst[7].cb = cb;
        CnetSys_w.burst[7].state = 1;
        CnetSys_w.burst[7].run = (void (*)(int))UsLobby_Job7;
        CnetSys_w.burst[7].x21 = 0;
        return 0;
    }
    return -1;
}

typedef struct UsGameReport {
    s32 words[0x195];
} UsGameReport;

void UsGame_FillReport(char *out);
#ifdef VERSION_F2
void UsGame_WriteSettings(u8 *out);
#endif

/* Makes the room the player is in the annex's game, and copies out what is kept about that game. */
int UsLobby_GetGameReport(UsGameReport *out) {
#ifdef VERSION_F2
    int k;
#endif
#ifdef VERSION_F2
    k = (u16)UsLobby_GetPlace(2) - 1;
    gUsAnnexGame = gUsGameIdsFrom1[k].id;
#else
    gUsAnnexGame = US_GAME_IDS[US(u8, 0x3BDC)].id;
#endif
#ifdef VERSION_F2
    UsGame_WriteSettings(&US(u8, 0x2EBEF));
#else
    UsGame_FillReport(&US(char, 0x2EBEF));
#endif
    *out = US(UsGameReport, 0x2EBDC);
    return 0;
}

/* The settings of a room being made: the name, then the password, then the choices. */
typedef struct UsRoomSetup {
    char bytes[0x39];
} UsRoomSetup;

void __cnet_bgProg_RoomSetRule(void);           /* 0x589450 */

/* Keeps the settings of the room being made and starts burst job 6, which makes the game; cb is the callback.
   Returns 0, or -1 while the job is running. */
#ifdef VERSION_F2
typedef struct UsRoomSetupF2 {
    s8 bytes[0x4A];
} UsRoomSetupF2;
void UsLobby_MakeGameJob(void);
#define UsRoomSetup UsRoomSetupF2
#define US_SETUP_AT 0x16CA
#define US_SETUP_JOB UsLobby_MakeGameJob
#else
#define US_SETUP_AT US_AT(0x1636)
#define US_SETUP_JOB __cnet_bgProg_RoomSetRule
#endif
int UsLobby_StartRoomSetRule(UsRoomSetup *setup, void (*cb)()) {
    F2W(UsRoomSetup, US_SETUP_AT) = *setup;
    if (CnetSys_w.burst[6].state == 0) {
        CnetSys_w.burst[6].cb = cb;
        CnetSys_w.burst[6].state = 1;
        CnetSys_w.burst[6].run = (void (*)(int))US_SETUP_JOB;
        CnetSys_w.burst[6].x21 = 0;
        return 0;
    }
    return -1;
}
#ifdef VERSION_F2
#undef UsRoomSetup
#endif

/* The library's answer to Annex_RequestMemberList, a part of the list of the game's players; they become the
   room's members as in UsLobby_OnRoomMembers. When the whole list has come, or after a failure, the members whose
   data has a 1 where the message being built ends are the annex's members. The answer is passed on as the Japanese
   server's would be, followed by event 0x23. */
#ifdef VERSION_F2
void UsLobby_OnAnnexMembers(UsResult *result, UsPlayerList *list) {
    UsPlayer *player;
    u8 *data;
    int count;
    int i;
    int n;
    int found;
    int j;
#else
void UsLobby_OnAnnexMembers(void *answer, void *answerData) {
    int count;
    int i;
    UsResult *result = answer;
    UsPlayerList *list;
    UsPlayer *player;
    u8 *data;
    u32 code;
    int n;
    int found;
    int j;
#endif

    US_ANSWERED();
    if (result->status == 0) {
#ifdef VERSION_F2
        count = list->count;
#else
        count = ((UsPlayerList *)answerData)->count;
        list = answerData;
#endif
        player = list->players;
        CnetSys_w.rres = 0;
#ifdef VERSION_F2
        for (data = player->data, i = 0; i < count; i++) {
            UsFront_5B33C0(player->code, gUsCnet.members[gUsMemberCount].id);
#else
        for (i = 0, data = player->data; i < count; i++) {
            code = player->code;
            gUsCnet.members[gUsMemberCount].id[0] = ((code >> 28) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[1] = ((code >> 24) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[2] = ((code >> 20) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[3] = ((code >> 16) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[4] = ((code >> 12) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[5] = ((code >> 8) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[6] = ((code >> 4) & 0xF) + '0';
            gUsCnet.members[gUsMemberCount].id[7] = (code & 0xF) + '0';
#endif
            memset(gUsCnet.members[gUsMemberCount].name, 0, 0x10);
            strncpy(gUsCnet.members[gUsMemberCount].name, player->name, 0x10);
            n = strlen(gUsCnet.members[gUsMemberCount].name);
            if (gUsCnet.members[gUsMemberCount].name[n - 1] == '-') {
                gUsCnet.members[gUsMemberCount].name[n - 1] = 0;
            }
            memcpy(gUsCnet.members[gUsMemberCount].data, data, 0xF0);
            player = (UsPlayer *)(player->data + player->size);
            gUsMemberCount++;
            data = player->data;
        }
        US(u8, 0x2EBBC) = list->unk4;
        if (result->more == 1 && result->left != 0) {
            return;
        }
    }
    found = 0;
    for (j = 0; j < 4; j++) {
        if (US_IN_ANNEX(gUsCnet.members[j].data) == 1) {
            gUsCnet.annexMembers[found] = gUsCnet.members[j];
            found++;
        }
    }
    US(u8, 0x2EBBD) = found;
    gUsPlaceFlag = 1;
    US(u16, 0x2EBCA) = found;
    CnetSys_w.rseq = result->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_AnnexMember();
    _cnet_Return_CallBack(0);
    CnetSys_w.rcat = 0x10;
    _cnet_Return_CallBack(0x23);
}

extern u8 gUsGameReady;                         /* 0x679345 */
int Snap_RequestUserData(int connection, int unk, void (*cb)());    /* 0x1E3B68 */

/* Burst job 7: starts the game. Fills the game report's players from the four the client keeps, at once in a game
   or once the game is ready, then makes the library's request, waits for its answer, and reports the result. */
void UsLobby_Job7(void) {
    CNET_BURST *b = &CnetSys_w.burst[7];
    CNET_RES res;
    int i;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->res = 0;
            if (gUsInGame == 0) {
                b->x21 = 3;
            } else {
                b->x21 = 4;
                US(u8, 0x2EBDC) = US(u8, 0x36814);
                US(u8, 0x2EBDD) = US(u8, 0x36815);
                for (i = 0; i < 4; i++) {
                    gUsCnet.report[i].number = i + 1;
                    strncpy(gUsCnet.report[i].id, gUsCnet.players[i].id, 0x10);
                    strncpy(gUsCnet.report[i].name, gUsCnet.players[i].name, 0x10);
                    memcpy(gUsCnet.report[i].data, gUsCnet.players[i].data, 0xF0);
                }
            }
            break;
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
                b->a0C = 300;
            } else if (b->res == 2) {
                b->x21 = 7;
            }
            break;
        case 2:
            b->a0C--;
            if (b->a0C < 0) {
                b->x21 = 4;
            }
            break;
        case 3:
            if (gUsGameReady != 0) {
                b->x21 = 4;
                US(u8, 0x2EBDC) = US(u8, 0x36814);
                US(u8, 0x2EBDD) = US(u8, 0x36815);
                for (i = 0; i < 4; i++) {
                    gUsCnet.report[i].number = i + 1;
                    strncpy(gUsCnet.report[i].id, gUsCnet.players[i].id, 0x10);
                    strncpy(gUsCnet.report[i].name, gUsCnet.players[i].name, 0x10);
                    memcpy(gUsCnet.report[i].data, gUsCnet.players[i].data, 0xF0);
                }
            }
            break;
        case 4:
            b->x21++;
            Snap_RequestUserData(US(s32, 0x35500), 1, UsLobby_OnJob7);
            break;
        case 5:
            if (b->res == 1) {
                b->x21 = 6;
                b->res = 0;
            } else if (b->res == 2) {
                b->x21 = 7;
            }
            break;
        case 6:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 7:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}

extern u16 gUsPlayerLimits[];                   /* 0x60C730 */
extern s32 gUsTimeLimits[];                     /* 0x60C740, in frames */
int Snap_CreateGame(int connection, char *name, char *password, u16 players, int unk, int value, void (*cb)());
                                                /* 0x1E1A28 */

/* Burst job 6: makes the game for the room being set up, and reports the result. In the first plaza the game takes
   four players and the settings of the game the player came from. In the second, the chosen values of the rules
   give the number of players (rule 0), the time (rule 1) and the flags, two bits a rule, and a password sets bit 7.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server/cnlbse.c. */
void __cnet_bgProg_RoomSetRule(void) {
    CNET_BURST *b = &CnetSys_w.burst[6];
    CNET_RES res;
    int flags;
    u16 players;
    char *password;
    int i;
    u8 plaza;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->res = 0;
            flags = 0;
            plaza = US(u8, 0x3BDA);
            if (plaza == 1) {
                gUsRoomFlags = 0;
                players = 4;
                gUsGameTime = UsGame_Settings12() * 30;
                memset(gUsCnet.roomName, 0, 0x10);
                memset(gUsCnet.roomPassword, 0, 9);
            } else if (plaza == 2) {
                for (i = 0; i < (int)US(u8, 0x571A); i++) {      /* the number of rules, CnetSys_w.ruletbl */
                    switch (i) {
                    case 0:
                        players = gUsPlayerLimits[gUsCnet.roomChoices[i]];
                        flags = gUsCnet.roomChoices[i] & 3;
                        break;
                    case 1:
                        flags |= (gUsCnet.roomChoices[i] & 3) << 2;
                        gUsGameTime = gUsTimeLimits[gUsCnet.roomChoices[i]];
                        break;
                    case 2:
                        flags |= (gUsCnet.roomChoices[i] & 3) << 4;
                        break;
                    case 3:
                        flags |= (gUsCnet.roomChoices[i] & 1) << 6;
                        break;
                    }
                }
                if (UsGame_Settings15() == 0) {
                    password = UsGame_Settings25();
                    memset(gUsCnet.roomPassword, 0, 9);
                    memcpy(gUsCnet.roomPassword, password, 8);
                }
                if (gUsCnet.roomPassword[0] != 0) {
                    flags |= 0x80;
                }
                flags <<= 8;
                flags |= gUsRoomFlags;
                gUsRoomFlags = flags;
            }
            Snap_CreateGame(US(s32, 0x35500), gUsCnet.roomName, gUsCnet.roomPassword, players, 1, flags << 1,
                            UsLobby_OnGameCreated);
            break;
        case 1:
            if (b->res == 1) {
                gUsGameState = 1;
                res.val = 0;
                b->state = 0;
                b->x21 = 0;
                b->cb(&res, &res);
                CnetSys_w.rcat = 0x10;
                CnetSys_w.last_id = US(u8, 0x3BDC);
                _cnet_Return_CallBack(0x18);
            } else if (b->res == 2) {
                res.val = -1;
                b->state = 0;
                b->x21 = 0;
                b->cb(&res, &res);
            }
            break;
        }
    }
}

typedef struct UsBinaryMessage {
    u8 kind;
    u8 unk1[3];
    u8 data[0x300];
} UsBinaryMessage;

void UsFront_59A7A0(int to, s32 *target);       /* 0x59A7A0 */
int Snap_SendTo(int connection, int flags, void *data, int size, int unk, int target);     /* 0x1E48A0 */
extern u8 gUsLeaving;                           /* 0x8A6530 */
void UsLobby_Job15(void);
void UsLobby_DisconnectJob(void);
int Snap_Close(int connection);                /* 0x1DA300 */
void func_001CB010(void);
extern s32 gUsNetState;                         /* main 0x33BE70 */

/* Starts burst job 15, which leaves the room and the lobby; cb is the callback. A player who is in the annex is
   placed in the second plaza, lobby 1 and room 1 first. Returns 0, or -1 while the job is running. */
int UsLobby_StartLeaveAll(void (*cb)()) {
    if (CnetSys_w.burst[15].state == 0) {
        CnetSys_w.burst[15].cb = cb;
        gUsLeaving = 1;
        CnetSys_w.burst[15].run = (void (*)(int))UsLobby_Job15;
        CnetSys_w.burst[15].state = 1;
        CnetSys_w.burst[15].x21 = 0;
        if (gUsPlaceFlag != 0) {
            US(u8, 0x3BDB) = 1;
            US(u8, 0x3BDA) = 2;
            US(u8, 0x3BDC) = 1;
            gUsGameState = 3;
        }
        return 0;
    }
    return -1;
}

/* Burst job 15: leaves the room when the player is in one, then the lobby when in one or in the second plaza,
   clears the places and reports the result. */
void UsLobby_Job15(void) {
    CNET_BURST *b = &CnetSys_w.burst[15];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->res = 0;
            if (US(u8, 0x3BDC) == 0) {
                b->x21 = 2;
            } else {
                Room_RequestLeave(UsLobby_OnJob15);
            }
            break;
        case 1:
            if (b->res != 0) {
                b->x21++;
                b->res = 0;
            }
            break;
        case 2:
            b->x21++;
            if (US(u8, 0x3BDB) == 0 && US(u8, 0x3BDA) != 2) {
                b->x21 = 4;
            } else {
                UsLobby_RequestLobbyLeave(UsLobby_OnJob15);
            }
            break;
        case 3:
            if (b->res != 0) {
                b->x21++;
                b->res = 0;
            }
            break;
        case 4:
            memset(&US(u8, 0x3BD4), 0, 0xA);
            gUsPlaceFlag = 0;
            res.val = 0;
            gUsGameState = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 5:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}

#ifdef VERSION_F2
/* Small functions File 2 adds. */
extern s32 gUsNet38;                            /* SLUS_209.84 0x680B44 */
extern u8 gUsPacket683840[];                    /* SLUS_209.84 0x683840 */

/* Copies out count of a plaza's numbers, from its count of players on. */
int UsLobby_GetPlazaCounts(u16 plaza, u16 count, u16 *out) {
    int i;

    for (i = 0; i < count; i++) {
        out[i] = (&CnetSys_w.plaza[plaza - 1].ja)[i];
    }
    return 0;
}

/* Copies out a plaza's explanation, a lobby's name and a lobby's explanation: File 2's entries hold them again. */
int UsLobby_CopyPlazaExplanation(int idx, char *d) {
    strcpy(d, CnetSys_w.plaza[(u16)idx - 1].explain);
    return 0;
}

int UsLobby_CopyLobbyName(int idx, char *d) {
    strcpy(d, CnetSys_w.lobby[(u16)idx - 1].name);
    return 0;
}

int UsLobby_CopyLobbyExplanation(int idx, char *d) {
    strcpy(d, CnetSys_w.lobby[(u16)idx - 1].explain);
    return 0;
}

int UsLobby_Unused5A0010(void) {
    return -1;
}

int UsLobby_Unused5A0610(void) {
    return -1;
}

int UsLobby_Unused5A3B70(void) {
    return -1;
}

void UsLobby_Unused5A4C00(void) {
}

int UsLobby_Set680B44(int value) {
    gUsNet38 = value;
    return 0;
}

int UsLobby_GetLastId(u16 *out) {
    *out = CnetSys_w.last_id;
    return 0;
}

void UsLobby_SetPair(int a, void *b, void **out) {
    if (a >= 0) {
        out[0] = (void *)a;
        out[1] = b;
    }
}

/* Sends packet 0xEC, which has no body. */
void UsLobby_SendPacketEC(void) {
    SetSendCommand(gUsPacket683840, 0xEC);
    SetSendCommandLen(gUsPacket683840);
    Write_Socket(gUsPacket683840);
}
#endif

#ifdef VERSION_F2
/* File 2: the same as UsLobby_StartDisconnect below, for a player who is not leaving the places first. */
int UsLobby_StartLogout(void (*cb)()) {
    if (CnetSys_w.burst[15].state == 0) {
        gUsLeaving = 0;
        CnetSys_w.burst[15].state = 1;
        CnetSys_w.burst[15].run = (void (*)(int))UsLobby_DisconnectJob;
        CnetSys_w.burst[15].x21 = 0;
        CnetSys_w.burst[15].cb = cb;
        Snap_Disconnect(US(s32, 0x35500));
        return 0;
    }
    return -1;
}

extern u16 gAppLimitA;                          /* SLUS_209.84 0x37EEBC: four words the service sent, kept by the */
extern u16 gAppLimitB;                          /* 0x37EEBE              main executable */
extern u16 gAppTimerLength;                     /* 0x37EEC0 */
extern u16 gAppTimerOn;                         /* 0x37EEC2 */
extern u32 gUsLimitA;                           /* 0x68260C */
extern u32 gUsLimitB;                           /* 0x682608 */
extern u16 gUsTimerLength;                      /* 0x680B40 */
extern u8 gUsTimerOn;                           /* 0x680B3E */
extern u8 gUsTimerDone;                         /* 0x680B3F */

/* Ends burst job 0, the login, with success, and takes over what the service sent: two limits, at most 250, and
   a timer, when the service gave one. */
void UsLobby_EndJob0(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        CnetSys_w.burst[0].state = 0;
        res.val = 0;
        CnetSys_w.burst[0].x21 = 0;
        res.id = 0;
        CnetSys_w.burst[0].cb(&res, &res);
        gUsLimitA = gAppLimitA;
        gUsLimitB = gAppLimitB;
        if (gUsLimitA > 250) {
            gUsLimitA = 250;
        }
        if (gUsLimitB > 250) {
            gUsLimitB = 250;
        }
        if (gAppTimerLength != 0 && gAppTimerOn != 0) {
            gUsTimerLength = gAppTimerLength;
            gUsTimerOn = 1;
            gUsTimerDone = 0;
        }
    }
}
#endif

/* Disconnects from the server and starts the job that closes the connection; cb is the callback. Returns 0, or -1
   while burst job 15 is running. */
#ifdef VERSION_F2_PAL
void cnLBS_Init_LobbyBgBurstProcess(void);

/* The PAL disc first sets up the request slots when the lobby client is not active, and disconnects only the
   connection the network state names. */
int UsLobby_StartDisconnect(void (*cb)()) {
    if (CnetSys_w.burst[15].state == 0) {
        if (CnetSys_w.active == 0) {
            cnLBS_Init_LobbyBgProcess();
            cnLBS_Init_LobbyBgBurstProcess();
            CnetSys_w.active = 1;
        }
        CnetSys_w.burst[15].cb = cb;
        CnetSys_w.burst[15].state = 1;
        CnetSys_w.burst[15].run = (void (*)(int))UsLobby_DisconnectJob;
        CnetSys_w.burst[15].x21 = 0;
        if (gUsNetState != -1) {
            Snap_Disconnect(gUsNetState);
        }
        return 0;
    }
    return -1;
}
#else
int UsLobby_StartDisconnect(void (*cb)()) {
    if (CnetSys_w.burst[15].state == 0) {
        CnetSys_w.burst[15].x21 = 0;
        CnetSys_w.burst[15].state = 1;
        CnetSys_w.burst[15].run = (void (*)(int))UsLobby_DisconnectJob;
        CnetSys_w.burst[15].cb = cb;
        Snap_Disconnect(US(s32, 0x35500));
        return 0;
    }
    return -1;
}
#endif

/* The job of burst slot 15 after a disconnect: a turn later closes the connection and the network, and reports
   the result. */
void UsLobby_DisconnectJob(void) {
    CNET_BURST *b = &CnetSys_w.burst[15];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->a0C = 1;
            break;
        case 1:
            b->x21++;
#ifdef VERSION_F2_PAL
            /* the PAL disc closes the connection the network state names, when there is one */
            if (gUsNetState != -1) {
                Snap_Close(gUsNetState);
            }
#else
            Snap_Close(US(s32, 0x35500));
#endif
            func_001CB010();
            gUsNetState = -1;
            break;
        case 2:
            res.val = 0;
#ifdef VERSION_F2
            memset(&US(u8, 0x3BD4), 0, 10);
            gUsPlaceFlag = 0;
            gUsGameState = 0;
#endif
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 3:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}

/* Disconnects from the server with burst slot 15 marked as running. */
int UsLobby_Disconnect(void) {
    CnetSys_w.burst[15].x21 = 0;
    CnetSys_w.burst[15].state = 1;
    Snap_Disconnect(US(s32, 0x35500));
    return 0;
}

extern u8 gUsRuleCounts[4];                     /* 0x60C750: the number of choices of each rule */
extern char *gUsRuleNames[4];                   /* 0x60C760 */
extern char **gUsRuleChoiceNames[4];            /* 0x60C7B0 */

/* Fills the room rule table the Japanese server would send: the four rules (three when the last is not in use)
   with their names and choices. With mode 0 the choices made come from the game the player is in; with mode 1 from
   a room's flags, two bits a rule in the second byte of value. */
void UsGame_ReadSettings(int mode, int value) {
    int now;
    char **names;
    CNET_RULEENT *e;
    int i;
    int j;
    u16 n;
    UsGameInfo *info;

    memset(&CnetSys_w.ruletbl, 0, 0x294A3);
    info = gUsGameInfo;
    e = CnetSys_w.ruletbl.e;
    if (info->open[3] == 0) {
        CnetSys_w.ruletbl.unk_0x2 = 3;
    } else {
        CnetSys_w.ruletbl.unk_0x2 = 4;
    }
    for (i = 0; i < 4; i++) {
        n = gUsRuleCounts[i];
        names = gUsRuleChoiceNames[i];
        strcpy(e->head, gUsRuleNames[i]);
        for (j = 0; j < n; j++) {
            strcpy(e->names + j * 0x41, names[j]);
        }
        e->numof = n;
        e++;
    }
    e = CnetSys_w.ruletbl.e;
    switch (mode & 0xFF) {
    case 0:
        CnetSys_w.ruletbl.name_perm = info->busy;
        CnetSys_w.ruletbl.pw_perm = info->unk15;
        for (i = 0; i < 4; i++) {
            e->perm = info->perm[i];
            e->now = info->now[i];
            e++;
        }
        break;
    case 1:
        value = ((u32)value >> 8) & 0xFF;
        for (i = 0; i < 4; i++) {
            now = 0;
            switch (i) {
            case 0:
                now = value & 3;
                break;
            case 1:
                now = ((u32)value >> 2) & 3;
                break;
            case 2:
                now = ((u32)value >> 4) & 3;
                break;
            case 3:
                now = ((u32)value >> 6) & 1;
                break;
            }
            e->now = now;
            e++;
        }
        break;
    }
}

int UsFront_599BA0(void);                       /* 0x599BA0 */

/* Writes the three bytes of the game report that describe the game: the pair the front end picks, with the second
   and third bytes replaced, when that pick is not the first, by the choices of rules 2 and 3 where the rule is in
   use (the room being made's choices in a game, the rule table's otherwise). */
void UsGame_FillReport(char *out) {
    UsGameInfo *info = gUsGameInfo;
    int pick = UsFront_599BA0();
    u8 second;
    u8 third;

    memcpy(out, info->tri[pick], 3);
    if (pick != 0) {
        if (gUsInGame != 0) {
            second = gUsCnet.roomChoices[2];
            third = gUsCnet.roomChoices[3];
        } else {
            second = CnetSys_w.ruletbl.e[2].now;
            third = CnetSys_w.ruletbl.e[3].now;
        }
        if (info->perm[2] == 0 || info->open[2] == 0) {
            out[1] = info->now[2];
        } else {
            out[1] = second;
        }
        if (info->perm[3] == 0 || info->open[3] == 0) {
            out[2] = info->now[3];
        } else {
            out[2] = third;
        }
    }
}

/* The number of lobbies. */
int UsLobby_GetLobbyCount(u16 *out) {
    /* File 2 keeps its lobbies in the first table, and their number in the first count. */
    *out = US(u16, F2_REG(0x3BCC, 0x3BCA, 0x3BCA));
    return 0;
}

/* The status of a lobby from its table entry (n - 1). */
int UsLobby_GetLobbyStatus(int idx, u8 *out) {
    *out = CnetSys_w.lobby[(u16)idx - 1].status;
    return 0;
}

/* What the search for a player keeps, a part of the lobby client's work area (CnetSys_w + 0x37990) that the disc's
   code addresses by itself. */
typedef struct UsFoundGame {
    s32 words[10];
} UsFoundGame;

typedef struct UsFoundGameList {
    u8 unk0[8];
    s32 count;          /* 0x08 */
    UsFoundGame games[1];
} UsFoundGameList;

typedef struct UsFind {
#ifdef VERSION_F2
    u8 f2_0;                    /* File 2: the name is one byte later */
    char name[0x10];
    u8 unk11[0x13];
#else
    char name[0x10];            /* 0x00 the player looked for */
    u8 unk10[0x14];
#endif
    s32 found;                  /* 0x24 */
    s32 world;                  /* 0x28 the id of the world the player is in, */
    s32 game;                   /* 0x2C and of the game */
    s32 unk30;
    UsPlace foundWorld;         /* 0x34 */
    UsFoundGame foundGame;      /* 0x58 */
#ifdef VERSION_F2
    u8 f2_80;
    u8 f2_81;                   /* 0x81 File 2: cleared when a search starts */
#endif
} UsFind;

extern UsFind gUsFind;                          /* 0x67B7A0 */
extern char gUsFindMessage[0x201];              /* 0x6730EC */

#ifdef VERSION_F2
extern u8 gUsFoundInGame;                       /* SLUS_209.84 0x67DDB7: set when the player found is in a game that has started */
#endif
void UsLobby_FindJob(void);
void UsFront_FindPlayer(char *name, void (*cb)());     /* 0x59A640 */
void UsFront_59A310(void);                      /* 0x59A310 */
int Snap_RequestFilteredGameList(int connection, UsListFilter *filter, int count, void (*cb)());    /* 0x1E63F8 */

/* Starts burst job 16, which looks for the player called name; cb is the callback. Returns 0, or -1 while the job
   is running. */
int UsLobby_StartFind(char *name, void (*cb)()) {
    if (CnetSys_w.burst[16].state == 0) {
        memset(gUsFindMessage, 0, 0x201);
        strncpy(gUsFind.name, name, 0x10);
        CnetSys_w.burst[16].cb = cb;
        CnetSys_w.burst[16].state = 1;
        CnetSys_w.burst[16].run = (void (*)(int))UsLobby_FindJob;
#ifdef VERSION_F2
        gUsFind.f2_81 = 0;
#endif
        CnetSys_w.burst[16].x21 = 0;
        return 0;
    }
    return -1;
}

/* The library's answer to burst job 16's request for the world the player is in. */
#ifdef VERSION_F2
/* One choice of a rule: its name, and the value it has in the settings a game is made with. */
typedef struct UsRuleChoice {
    char name[0x1E];
    u8 value[2];
} UsRuleChoice;

/* One of a game's rules as File 2 lists it: its name, where its value goes in the settings a game is made with and
   how long the value is, and its choices. */
typedef struct UsRuleValues {
    char name[0x1D];
    u8 at;              /* 0x1D */
    u8 length;          /* 0x1E */
    s8 count;           /* 0x1F */
    UsRuleChoice choices[8];
} UsRuleValues;

/* Which choice of a rule a list of settings takes: the fixed one, or the next of the choices handed in. */
typedef struct UsRulePick {
    s8 rule;
    s8 choice;
    s8 asked;           /* not 0: the player chooses, and the choice is the next byte of the list handed in */
    s8 perm;
} UsRulePick;

/* Fills the room rule entries for the rules of a list that the player chooses; returns how many there are. */
u8 UsGame_ReadRules(CNET_RULEENT *e, int unused, u8 count, UsRulePick *pick, UsRuleValues *rules) {
    int i;
    int j;
    u8 made = 0;

    for (i = 0; i < count; i++) {
        if (pick->asked != 0) {
            UsRuleValues *rule = &rules[pick->rule];
            u16 n = rule->count;

            e->numof = n;
            strcpy(e->head, rule->name);
            e->perm = pick->perm;
            e->now = pick->choice;
            for (j = 0; j < n; j++) {
                strcpy(e->names + j * 0x41, rule->choices[j].name);
            }
            e++;
            made++;
        }
        pick++;
    }
    return made;
}

/* Writes the values of count rules into a game's settings; returns how many of the choices handed in it used. */
u8 UsGame_WriteRuleValues(u8 *out, u8 *in, u8 count, UsRulePick *pick, UsRuleValues *rules) {
    u8 next = 0;
    int i;
    int j;

    for (i = 0; i < count; i++) {
        UsRuleValues *rule;
        u8 choice;

        if (pick->asked == 0) {
            choice = (u8)pick->choice;
        } else {
            choice = in[next++];
        }
        rule = &rules[pick->rule];
        for (j = 0; j < rule->length; j++) {
            out[rule->at + j] = rule->choices[choice].value[j];
        }
        pick++;
    }
    return next;
}

/* The US disc steps to the second packed rule only after filling the first, so a slot whose first rule is fixed has
   its first rule read twice. The PAL disc always reads the second. */
#ifdef VERSION_F2_PAL
#define US_SECOND_PICK (&pick[1])
#else
#define US_SECOND_PICK pick
#endif

/* Fills the room rule entries for a lobby slot's two packed rules, each when the player chooses it. The first one's
   byte holds the lowest and highest choice the lobby allows and the choice now, two bits each; the second one's the
   highest choice and the choice now, three bits each. Returns how many entries it filled. */
u8 UsGame_ReadPackedRules(CNET_RULEENT *e, int unused, int count, UsRulePick *pick, UsRuleValues *rules) {
    int j;
    u8 made = 0;
    UsRuleValues *rule;
    u16 n;

    if (pick->asked != 0) {
        int low = (pick->choice >> 2) & 3;

        n = ((pick->choice >> 4) & 3) - low + 1;
        e->numof = n;
        e->now = (pick->choice & 3) - low;
        rule = &rules[pick->rule];
        strcpy(e->head, rule->name);
        e->perm = pick->perm;
        for (j = 0; j < n; j++) {
            strcpy(e->names + j * 0x41, rule->choices[j + low].name);
        }
        made++;
        e++;
#ifndef VERSION_F2_PAL
        pick++;
#endif
    }
    if (US_SECOND_PICK->asked != 0) {
        n = ((US_SECOND_PICK->choice >> 3) & 7) + 1;
        e->numof = n;
        e->now = US_SECOND_PICK->choice & 7;
        rule = &rules[US_SECOND_PICK->rule];
        strcpy(e->head, rule->name);
        e->perm = US_SECOND_PICK->perm;
        for (j = 0; j < n; j++) {
            strcpy(e->names + j * 0x41, rule->choices[j].name);
        }
        made++;
    }
    return made;
}

/* The choices made for a game's rules, as the player who made the game carries them. */
typedef struct UsChosen {
    u16 count;
    u8 unk2[7];
    u8 now[7];          /* 0x09 */
} UsChosen;

/* A player's data in the library's list of a game's players. */
typedef struct UsPlayerState {
    u8 unk0[0xDC];
    u8 hasChosen;       /* 0xDC not 0: this player carries the game's choices */
    u8 unkDD[3];
    UsChosen chosen;    /* 0xE0 */
} UsPlayerState;

extern UsChosen gUsChosen;                      /* 0x682530 */
extern u8 gUsMemberCount;

/* The library's answer to the room rule job's question, a part of the list of the game's players: keeps the choices
   made for the game's rules from the player who carries them. */
void UsLobby_OnRuleRoomPlayers(UsResult *result, UsPlayerList *list) {
    UsPlayerState data;
    UsPlayer *player;
    u8 *from;
    int count;
    int i;
#ifndef VERSION_F2_PAL
    u8 *has;
    UsChosen *chosen;
#endif

    US_ANSWERED();
    if (result->status == 0) {
        count = list->count;
        player = list->players;
        from = (u8 *)player;
#ifdef VERSION_F2_PAL
        from += 0x18;
        for (i = 0; i < count; i++) {
            memcpy(&data, from, 0xF0);
            if (data.hasChosen != 0) {
                gUsChosen = data.chosen;
            }
#else
        /* the US disc keeps the two addresses in registers across the loop */
        for (i = 0, from += 0x18, has = &data.hasChosen, chosen = &data.chosen; i < count; i++) {
            memcpy(&data, from, 0xF0);
            if (*has != 0) {
                gUsChosen = *chosen;
            }
#endif
            player = (UsPlayer *)(player->data + player->size);
            gUsMemberCount++;
            from = (u8 *)player;
            from += 0x18;
        }
        if (result->more != 1 || result->left == 0) {
            CnetSys_w.burst[5].res = 1;
        }
    } else if (result->status == 0x27) {
        CnetSys_w.burst[5].res = 2;
    }
}

int Snap_RequestGamePlayers(int connection, int game, void (*cb)());
char *UsInfo_Lobby14D(u16 lobby);
void UsGame_ReadSettings2(int mode, int value);
extern u8 gUsMemberCount;

/* File 2's burst job 5: reads a room's settings. In a game they come from the lobby the player is in, and the room
   takes the lobby's game name; otherwise the job first asks for the room's players, whose answer carries the choices
   made (UsLobby_OnRuleRoomPlayers), and then reads the settings with them. */
void UsLobby_RoomRuleJob(void) {
    CNET_BURST *b = &CnetSys_w.burst[5];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->res = 0;
            if (gUsInGame != 0) {
                b->x21 = 2;
                UsGame_ReadSettings2(0, 0);
                if (CnetSys_w.ruletbl.name_perm == 0) {
                    memcpy(CnetSys_w.room[b->x14 - 1].name, UsInfo_Lobby14D((u16)UsLobby_GetPlace(0) - 1), 15);
                }
            } else {
                b->x21++;
                gUsMemberCount = 0;
                Snap_RequestGamePlayers(US(s32, 0x35500), US_GAME_IDS[b->x14].id, UsLobby_OnRuleRoomPlayers);
            }
            break;
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
                UsGame_ReadSettings2(1, CnetSys_w.room[b->x14 - 1].prop);
            } else if (b->res == 2) {
                b->x21 = 16;
            }
            break;
        case 2:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 16:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}

extern u16 gUsPlayerLimits2[];                  /* 0x6270A0: the most players, by choice */
extern s32 gUsTimeLimits2[];                    /* 0x6270B0: the time limit in frames, by choice */
extern s32 gUsPlazaFlags[];                     /* 0x6270CC: a game's flags for the plaza it is made in */
extern s32 gUsPingFlags[];                      /* 0x6270F0: a game's flags for the best of the player's pings */
extern u32 gUsPingLimit;                        /* 0x682610 */
extern u16 gUsRoomPlayers;                      /* 0x64C7E0 */
extern u8 gUsMatchSize;                         /* 0x682605 */
extern u8 gUsOutTail[0x10];
extern s32 gUsNet38;
extern s32 gUsGameTime;
extern s32 gUsGameTimeStart;
extern u8 gUsMatchMin;
extern u8 gUsMatchMinOn;
extern u8 gUsOutMessage[0xF0];
char *UsInfo_Lobby15D(u16 lobby);
void UsLobby_OnJob6Done(UsResult *result);
void UsLobby_OnGameCreated(UsResult *result, UsCreated *made);
int Snap_CreateGame(int connection, char *name, char *password, u16 players, int unk, int value, void (*cb)());
int Snap_SetUserData(int connection, void *data, void (*cb)());

/* File 2's burst job 6: makes the game for the room being set up, and reports the result. The number of players and
   the time limit come from the lobby slot's two packed rules (the player's choice where the slot lets the player
   choose), or from the slot as it is in the other kind of lobby. The choices made go out with the player's own data
   first, then the game is made. On the PAL disc a packed rule has a second bit, and the player's choice counts only
   when both are set. */
void UsLobby_MakeGameJob(void) {
    CNET_BURST *b = &CnetSys_w.burst[6];
    CNET_RES res;
    u16 limits[4];
    int flags;
    u8 low;
    u8 high;
    u8 count;
    u8 *src;
    u8 *slot;
    u8 choice;
    int i;
    u32 limit;
    u8 best;
    s32 time;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->res = 0;
            src = US_ROOM.choices;
            memset(gUsOutTail, 0, 0x10);
            slot = (u8 *)UsInfo_LobbySlot((u16)UsLobby_GetPlace(0) - 1, (u16)UsFront_5B3220());
            count = CnetSys_w.ruletbl.unk_0x2;
            memset(limits, 0, sizeof(limits));
            low = ((s8)slot[0] >> 2) & 3;
            high = ((s8)slot[0] >> 4) & 3;
            if (UsFront_5B3220() == 0) {
                u8 n = high - low + 1;

                for (i = 0; i < n; i++) {
                    limits[i] = gUsPlayerLimits2[i + low];
                }
#ifdef VERSION_F2_PAL
                if (((s8)slot[0] >> 7) & 1) {
                    if (((s8)slot[0] >> 6) & 1) {
                        choice = *src;
                    } else {
                        choice = (s8)slot[0] & 3;
                    }
                    src++;
                } else {
                    choice = (s8)slot[0] & 3;
                }
#else
                if (((s8)slot[0] >> 7) & 1) {
                    choice = *src++;
                } else {
                    choice = (s8)slot[0] & 3;
                }
#endif
                gUsRoomPlayers = limits[choice];
            } else {
                gUsMatchMin = low + 1;
                gUsMatchSize = high + 1;
                gUsRoomPlayers = gUsPlayerLimits2[high];
                choice = high;
            }
            gUsMatchMinOn = 0;
            flags = choice & 3;
            if (UsFront_5B3220() == 0) {
#ifdef VERSION_F2_PAL
                if (((s8)slot[1] >> 7) & 1) {
                    if (((s8)slot[1] >> 6) & 1) {
                        choice = *src;
                    } else {
                        choice = (s8)slot[1] & 7;
                    }
                } else {
                    choice = (s8)slot[1] & 7;
                }
#else
                if (((s8)slot[1] >> 7) & 1) {
                    choice = *src;
                } else {
                    choice = (s8)slot[1] & 7;
                }
#endif
                time = gUsTimeLimits2[choice];
                gUsGameTime = time;
                gUsGameTimeStart = time;
            } else {
                choice = (s8)slot[1] & 0x3F;
                gUsMatchMinOn = choice;
                time = choice * 300;
                gUsGameTime = time;
                gUsGameTimeStart = time;
            }
            flags |= (choice & 7) << 2;
            if ((s8)count < 0) {
                count = 0;
            }
            for (i = 0; i < count; i++) {
                ((u8 *)&CnetSys_w)[i + 0x35C79] = ((u8 *)&CnetSys_w)[i + 0x16F4];
            }
            *(u16 *)gUsOutTail = CnetSys_w.ruletbl.unk_0x2;
            if (UsFront_5B3220() == 0) {
                if (CnetSys_w.ruletbl.pw_perm == 0) {
                    slot = (u8 *)UsInfo_Lobby15D((u16)UsLobby_GetPlace(0) - 1);
                    memset(US_ROOM.password, 0, 9);
                    memcpy(US_ROOM.password, slot, 8);
                }
                if (US_ROOM.password[0] != 0) {
                    flags |= 0x80;
                }
            }
            flags <<= 8;
            flags |= gUsPlazaFlags[(u16)UsLobby_GetPlace(1)];
            best = 0;
            limit = gUsPingLimit;
            for (i = 1; i < 4; i++) {
                u32 ping = *(u32 *)((u8 *)&CnetSys_w + i * 4 + 0x35D60);

                if (ping < limit) {
                    limit = ping;
                    best = i;
                }
            }
            flags |= gUsPingFlags[best];
            flags |= gUsNet38;
            gUsNet38 = flags;
            memcpy(gUsOutMessage + 0xE0, gUsOutTail, 0x10);
            gUsOutMessage[0xDC] = 1;
            Snap_SetUserData(US(s32, 0x35500), gUsOutMessage, UsLobby_OnJob6Done);
            break;
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
                Snap_CreateGame(US(s32, 0x35500), US_ROOM.name, US_ROOM.password,
                                gUsRoomPlayers, 1, gUsNet38 << 1, UsLobby_OnGameCreated);
            } else if (b->res == 2) {
                res.val = -1;
                b->state = 0;
                b->x21 = 0;
                b->cb(&res, &res);
            }
            break;
        case 2:
            if (b->res == 1) {
                gUsGameState = 1;
                res.val = 0;
                b->state = 0;
                b->x21 = 0;
                b->cb(&res, &res);
                CnetSys_w.rcat = 0x10;
                CnetSys_w.last_id = UsLobby_GetPlace(2);
                _cnet_Return_CallBack(0x18);
            } else if (b->res == 2) {
                res.val = -1;
                b->state = 0;
                b->x21 = 0;
                b->cb(&res, &res);
            }
            break;
        }
    }
}

/* A request whose answer goes to a callback of its own: the library's number for it and the callback. */
#ifndef VERSION_F2
typedef struct UsWaiter {
    s32 seq;
    void (*cb)(UsResult *result, void *data);
} UsWaiter;
#endif

/* The two lists of ten are in the work area (0x35CE0 and 0x35C90); the code reads them through it and takes the
   callback through the lists' own names. */
#define US_WAITER_SEQ(w, at) (*(s32 *)((w) + (at)))
#define US_WAITER_CB(w, at) (*(void **)((w) + (at) + 4))
extern UsWaiter gUsWaitersA[10];                /* 0x682590 */
extern UsWaiter gUsWaitersB[10];                /* 0x682540 */

#ifdef VERSION_F2
extern s32 gUsGameKinds[];                      /* 0x626E30: pairs of 'STAT' bits; the first is a game on the list */
void UsLobby_OnWaiterB(UsResult *result, void *data);
void UsLobby_OnPlazaGames(UsResult *result, UsGamePlaceList *list);
void UsLobby_OnPlazaPlayers(UsResult *result, UsWorldValue *news);

/* File 2's burst job 17: counts the players of a plaza. It asks for the plaza's games of each of four kinds in
   turn, whose players UsLobby_OnPlazaGames adds up, and then for the plaza's own number of players. Outside a
   plaza only the last is asked. */
void UsLobby_PingJob(void) {
    CNET_BURST *b = &CnetSys_w.burst[17];
    UsListFilter filter;
    CNET_RES res;
    int conn;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->a08 = 1;
            b->a0C = 0;
            b->res = 0;
            if (UsLobby_GetPlace(0) != 0) {
                b->x21++;
                CnetSys_w.plaza[b->x14 - 1].jb = 0;
                memset(&gUsPingLimit, 0, 0x10);
            } else {
                b->x21 = 3;
            }
            break;
        case 1:
            b->x21++;
            memset(&filter, 0, 0x3C);
            filter.term[0].tag = 0x4C4F4944;
            filter.term[0].kind = 1;
            conn = US(s32, 0x35500);
            filter.term[0].value = (s32)&US_ROOM.worlds.from1.rest[b->x14 - 1];
            filter.term[1].tag = 0x53544154;
            filter.term[1].kind = 0x21;
            filter.term[1].value = (s32)gUsGameKinds;
            filter.term[2].tag = 0x53544154;
            filter.term[2].kind = 0x21;
            filter.term[2].value = (s32)&gUsGameKinds[b->a0C * 2 + 2];
            UsLobby_SetPair(Snap_RequestFilteredGameList(conn, &filter, US_ROOM.listLimit, UsLobby_OnWaiterB),
                            UsLobby_OnPlazaGames, (void **)gUsWaitersB);
            break;
        case 2:
            if (b->res == 1) {
                b->res = 0;
                b->a0C++;
                if ((u32)b->a0C < 4) {
                    b->x21 = 1;
                } else {
                    b->x21 = 3;
                }
            } else if (b->res == 2) {
                b->x21 = 3;
            }
            break;
        case 3:
            b->x21++;
            Snap_WatchWorldValue(US(s32, 0x35500), US_WORLD_IDS[b->x14].id, 0x55534552, UsLobby_OnPlazaPlayers);
            break;
        case 4:
            if (b->res == 1) {
                b->res = 0;
                b->x21 = 5;
            } else if (b->res == 2) {
                b->x21 = 6;
            }
            break;
        case 5:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 6:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}

/* The library's news of a plaza's number of players, asked for by the job above. */
void UsLobby_OnPlazaPlayers(UsResult *result, UsWorldValue *news) {
    CNET_BURST *b = &CnetSys_w.burst[17];
    int k;

    US_ANSWERED();
    if (result->status == 0) {
        b->res = 1;
        CnetSys_w.rres = 0;
        k = UsLobby_FindWorld(news->world);
        if (k != -1) {
            switch (news->tag) {
            case 0x55534552:
                US_WORLD_PART(0x10)[k].id = news->value;
                CnetSys_w.plaza[k].ja = news->value;
                break;
            }
        }
    } else if (result->status == 0x27) {
        CnetSys_w.rres = -1;
        b->res = 2;
    }
}

/* The library's answer to a list of a plaza's games of one kind: adds the games' players to that kind's count
   and to the plaza's. */
void UsLobby_OnPlazaGames(UsResult *result, UsGamePlaceList *list) {
    CNET_BURST *b = &CnetSys_w.burst[17];
    UsGamePlace *place;
    int count;
    int i;
    int k;
    u16 *total;

    US_ANSWERED();
    k = (u16)UsLobby_GetPlace(0) - 1;
    if (result->status == 0) {
        count = list->count;
        place = list->places;
#ifdef VERSION_F2_PAL
        for (i = 0; i < count; i++) {
            US_ROOM.gamePlayers[b->a0C] += place->players;
            US_ROOM.plaza[k].jb += (u16)place->players;
            place++;
        }
#else
        /* the US disc keeps the count's address in a register across the loop */
        for (i = 0, total = &US_ROOM.plaza[k].jb; i < count; i++) {
            US_ROOM.gamePlayers[b->a0C] += place->players;
            *total += (u16)place->players;
            place++;
        }
#endif
        if (result->more != 1 || result->left == 0) {
            b->res = 1;
        }
    } else if (result->status == 0x27) {
        b->res = 2;
    }
}
#endif

/* The library's answer to one of the first ten waiting requests: hands it to the request's callback, once. */
void UsLobby_OnWaiterA(UsResult *result, void *data) {
    int i;

    US_ANSWERED();
    for (i = 0; i < 10; i++) {
        u8 *w = (u8 *)&CnetSys_w + i * 8;

        if (US_WAITER_SEQ(w, 0x35CE0) == result->number && US_WAITER_CB(w, 0x35CE0) != 0) {
            void (*cb)(UsResult *, void *) = gUsWaitersA[i].cb;

            gUsWaitersA[i].cb = 0;
            cb(result, data);
            return;
        }
    }
}

/* The same for the second ten. */
void UsLobby_OnWaiterB(UsResult *result, void *data) {
    int i;

    US_ANSWERED();
    for (i = 0; i < 10; i++) {
        u8 *w = (u8 *)&CnetSys_w + i * 8;

        if (US_WAITER_SEQ(w, 0x35C90) == result->number && US_WAITER_CB(w, 0x35C90) != 0) {
            void (*cb)(UsResult *, void *) = gUsWaitersB[i].cb;

            gUsWaitersB[i].cb = 0;
            cb(result, data);
            return;
        }
    }
}

#ifdef VERSION_F2_PAL
extern UsRuleValues *gUsPackedRulesByLanguage[];        /* 0x640480 */
extern UsRuleValues *gUsRulesByLanguage[];      /* 0x6404A0 */

/* The PAL disc's rule values in the player's language: the packed rules' (kind 0) or the others'. */
UsRuleValues *UsGame_RulesInLanguage(u8 kind) {
    u8 n = 0;

    switch (gOptions.language) {
    case 1:
        n = 0;
        break;
    case 2:
        n = 1;
        break;
    case 3:
        n = 2;
        break;
    case 4:
        n = 3;
        break;
    case 5:
        n = 4;
        break;
    }
    if (kind == 0) {
        return gUsPackedRulesByLanguage[n];
    }
    return gUsRulesByLanguage[n];
}
#define US_RULES UsGame_RulesInLanguage(1)
#define US_PACKED_RULES UsGame_RulesInLanguage(0)
#else
#define US_RULES gUsRules
#define US_PACKED_RULES gUsPackedRules
#endif

extern UsRuleValues gUsRules[];                 /* 0x625BD0: the rules every game has */
int UsFront_5B3220(void);

extern UsRuleValues gUsPackedRules[];           /* 0x626E60: the two rules a lobby slot packs into a byte each */
int UsInfo_LobbyFlag0(u16 lobby);
int UsInfo_LobbyFlag1(u16 lobby);

/* File 2: fills the room rule table the Japanese server would send, from the slot of the lobby the player is in:
   its two packed rules, its own list and the list that goes by the lobby info's rules, each rule only when the
   player chooses it. With mode 0 the name and password permissions come from the lobby; with mode 1 the choices
   made for the game the player is in are put in place. */
void UsGame_ReadSettings2(int mode, int value) {
    UsRulePick packed[2];
    u8 *slot;
    u16 lobby;
    u8 n;
    int total;
    CNET_RULEENT *e;
    int i;

    memset(&CnetSys_w.ruletbl, 0, 0x294A3);
    lobby = (u16)UsLobby_GetPlace(0) - 1;
    slot = (u8 *)UsInfo_LobbySlot(lobby, (u16)UsFront_5B3220());
    memset(packed, 0, sizeof(packed));
    packed[0].rule = 0;
    packed[0].choice = (s8)slot[0] & 0x3F;
    packed[0].asked = ((s8)slot[0] >> 7) & 1;
    packed[0].perm = ((s8)slot[0] >> 6) & 1;
    packed[1].rule = 1;
    packed[1].choice = (s8)slot[1] & 0x3F;
    packed[1].asked = ((s8)slot[1] >> 7) & 1;
    packed[1].perm = ((s8)slot[1] >> 6) & 1;
    n = UsGame_ReadPackedRules(CnetSys_w.ruletbl.e, 0, 2, packed, US_PACKED_RULES);
    total = n + (u8)UsGame_ReadRules(&CnetSys_w.ruletbl.e[n], 1, slot[2], (UsRulePick *)(slot + 3), US_RULES);
    n = UsGame_ReadRules(&CnetSys_w.ruletbl.e[total], 2, slot[0x2B], (UsRulePick *)(slot + 0x2C), UsInfo_Game());
    CnetSys_w.ruletbl.unk_0x2 = n + total;
    switch (mode & 0xFF) {
    case 0:
        CnetSys_w.ruletbl.name_perm = UsInfo_LobbyFlag0((u16)UsLobby_GetPlace(0) - 1);
        CnetSys_w.ruletbl.pw_perm = UsInfo_LobbyFlag1((u16)UsLobby_GetPlace(0) - 1);
        break;
    case 1:
        memset((u8 *)&CnetSys_w + 0x16CA, 0, 0x4A);
        e = CnetSys_w.ruletbl.e;
        for (i = 0; i < gUsChosen.count; i++) {
            u8 *w = (u8 *)&CnetSys_w + i;
            u8 now = w[0x35C89];

            w[0x16F4] = now;
            e->now = now;
            e++;
        }
        break;
    }
}

/* Writes the settings of the game the player is making. The choices the player made are in the work area; a lobby
   slot whose first or second flag is set does without the first of them. The slot's own picks go by the rules every
   game has, and its second list by the rules the lobby info came with. */
void UsGame_WriteSettings(u8 *out) {
    u16 lobby = (u16)UsLobby_GetPlace(0) - 1;
    u8 *slot = (u8 *)UsInfo_LobbySlot(lobby, (u16)UsFront_5B3220());
    u8 in[0x20];
    u8 *src;
    u8 n;
    u8 used;
    int i;

    memset(in, 0, sizeof(in));
    n = *((u8 *)&CnetSys_w + 0x7946);
    src = (u8 *)&CnetSys_w + 0x16F4;
    if (((s8)slot[0] >> 7) & 1) {
        n--;
        src++;
    }
    if (((s8)slot[1] >> 7) & 1) {
        n--;
        src++;
    }
    if ((s8)n < 0) {
        n = 0;
    }
    for (i = 0; i < n; i++) {
        in[i] = src[i];
    }
    used = UsGame_WriteRuleValues(out, in, slot[2], (UsRulePick *)(slot + 3), US_RULES);
    UsGame_WriteRuleValues(out, &in[used], slot[0x2B], (UsRulePick *)(slot + 0x2C), UsInfo_Game());
}
#endif

#ifdef VERSION_F2
/* File 2: the same as UsLobby_StartFind, for a search that also says whether the player found is in a game that
   has started. */
int UsLobby_StartFindInGame(char *name, void (*cb)()) {
    if (CnetSys_w.burst[16].state == 0) {
        memset(gUsFindMessage, 0, 0x201);
        strncpy(gUsFind.name, name, 0x10);
        CnetSys_w.burst[16].cb = cb;
        gUsFind.f2_81 = 1;
        CnetSys_w.burst[16].state = 1;
        CnetSys_w.burst[16].run = (void (*)(int))UsLobby_FindJob;
        CnetSys_w.burst[16].x21 = 0;
        return 0;
    }
    return -1;
}
#endif

/* The two callbacks below take the address of the record before they test the count. */
void UsLobby_OnFoundWorld(UsResult *result, UsPlaceList *list) {
    UsPlace *from;

    if (result->status == 0) {
        CnetSys_w.burst[16].res = 1;
        from = list->places;
        if (list->count != 0) {
            gUsFind.foundWorld = *from;
        }
    } else if (result->status == 0x27) {
        gUsFind.world = 0;
        CnetSys_w.burst[16].res = 2;
        gUsFind.game = 0;
    }
}

/* The library's answer to burst job 16's request for the game the player is in. */
void UsLobby_OnFoundGame(UsResult *result, UsFoundGameList *list) {
    UsFoundGame *from;

    if (result->status == 0) {
        CnetSys_w.burst[16].res = 1;
        from = list->games;
        if (list->count != 0) {
            gUsFind.foundGame = *from;
        }
    } else if (result->status == 0x27) {
        gUsFind.world = 0;
        CnetSys_w.burst[16].res = 2;
        gUsFind.game = 0;
    }
}

/* Burst job 16: asks the front end where the player is, then the library for that world and that game by their
   ids, and reports success whatever was found. */
void UsLobby_FindJob(void) {
    CNET_BURST *b = &CnetSys_w.burst[16];
    UsListFilter filter;
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->a08 = 0;
            b->a0C = 0;
            b->res = 0;
            memset(&gUsFind.foundWorld, 0, 0x24);
            memset(&gUsFind.foundGame, 0, 0x28);
            UsFront_FindPlayer(gUsFind.name, UsLobby_AdvanceJob16);
            break;
        case 1:
            break;
        case 2:
            if (gUsFind.found != 0) {
                if (gUsFind.world != 0) {
                    b->x21++;
                    memset(&filter, 0, 0x3C);
                    filter.term[0].tag = 0x4F494400;
                    filter.term[0].kind = 1;
                    filter.term[0].value = (s32)&gUsFind.world;
                    Snap_RequestWorldList(US(s32, 0x35500), &filter, 1, UsLobby_OnFoundWorld);
                } else {
                    b->x21 = 0x63;
                }
            } else {
                b->x21 = 0x63;
            }
            break;
        case 3:
            if (b->res != 0) {
                b->x21++;
                b->res = 0;
            }
            break;
        case 4:
            if (gUsFind.game != 0) {
                b->x21++;
                memset(&filter, 0, 0x3C);
                filter.term[0].tag = 0x4F494400;
                filter.term[0].kind = 1;
                filter.term[0].value = (s32)&gUsFind.game;
                Snap_RequestFilteredGameList(US(s32, 0x35500), &filter, 1, UsLobby_OnFoundGame);
            } else {
                b->x21 = 0x63;
            }
            break;
        case 5:
            if (b->res != 0) {
                b->x21 = 0x63;
                b->res = 0;
            }
            break;
        case 6:
        case 0x63:
#ifdef VERSION_F2
            res.val = 0;
            if (gUsFind.f2_81 != 0) {
                if (gUsFind.found == 0) {
                    res.val = -1;
                } else if (gUsFind.game != 0 && (gUsFind.foundGame.words[7] & 0x40000000)) {
                    gUsFoundInGame = 1;
                } else {
                    gUsFoundInGame = 0;
                }
            } else {
                UsFront_59A310();
            }
#else
            UsFront_59A310();
            res.val = 0;
#endif
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}

int UsLobby_Unused58B550(void) {
    return 0;
}

int UsLobby_Unused58B560(void) {
    return 0;
}

/* A chat message as it goes to the other players. */
typedef struct UsChatMessage {
    u8 kind;
    u8 idLength;
    char id[0x11];
    u8 size;
    char data[0x40];
} UsChatMessage;

/* The last chat line, for the front end. */
typedef struct UsChatLine {
    char unk0[0x10];
    char id[0x14];
    char text[0x100];
    u8 kind;
    u8 unk125[3];
} UsChatLine;

extern char gUsOwnId[];                         /* 0x67931E the player's own id */
extern UsChatLine gUsChatLine;                  /* 0x6732EE */
int Snap_SendReliable(int connection, void *data, int size, u16 flags);  /* 0x1E3D60 */

/* Sends a chat message of a kind with the player's id; outside every place the library is told so (0x1000). */
#ifdef VERSION_F2
/* File 2's chat message as it goes out. */
typedef struct UsChatOut {
    u8 kind;
    u8 type;                /* 0: a line of chat; 1 and 2: a name */
    u8 idLength;
    u8 size;
    u8 unk4;
    u8 unk5;
    char data[0x50];        /* the sender's id, then the text */
} UsChatOut;

extern char gUsKeptName[];                      /* SLUS_209.84 0x37EE5C */
int UsLobby_GetPlace(u8 kind);

/* File 2's chat message has a type byte, is only as long as what it carries, and goes out with the library's
   0x1000 flag unless the player is in a game of a lobby or the place flag is set. */
void UsChat_Send(int kind, void *data, int size) {
    UsChatOut message;
    int total;
    u8 *length;
    int n;
    u16 flags;

    total = 6;
    memset(&message, 0, 0x56);
    message.kind = kind;
    length = &message.idLength;
    message.type = 0;
    *length = strlen(gUsOwnId);
    total += *length;
    n = (u16)size;
    message.size = size;
    total += n;
    memcpy(message.data, gUsOwnId, *length);
    memcpy(message.data + *length, data, n);
    flags = 0x1000;
    if (((u16)UsLobby_GetPlace(1) == 1 && gUsGameState != 0) || gUsPlaceFlag != 0) {
        flags = 0;
    }
    Snap_SendReliable(US(s32, 0x35500), &message, total, flags);
}

/* Sends the name the player keeps, as a message of type 1. */
void UsLobby_SendKeptName(void) {
    UsChatOut message;
    int total;
    u8 *length;

    total = 6;
    memset(&message, 0, 0x56);
    message.type = 1;
    message.kind = 0;
    length = &message.idLength;
    *length = 0;
    total += *length;
    length = &message.size;
    *length = strlen(gUsKeptName);
    total += *length;
    memcpy(message.data, gUsKeptName, *length);
    Snap_SendReliable(US(s32, 0x35500), &message, total, 0x1000);
}

/* The same as a message of type 2, when the wait after a refused name is over. */
void UsLobby_NameWaitOver(void) {
    UsChatOut message;
    int total;
    u8 *length;

    total = 6;
    memset(&message, 0, 0x56);
    message.type = 2;
    message.kind = 0;
    length = &message.idLength;
    *length = 0;
    total += *length;
    length = &message.size;
    *length = strlen(gUsKeptName);
    total += *length;
    memcpy(message.data, gUsKeptName, *length);
    Snap_SendReliable(US(s32, 0x35500), &message, total, 0x1000);
}
#else
void UsChat_Send(int kind, void *data, int size) {
    UsChatMessage message;
    u8 *length;
    u16 flags;

    memset(&message, 0, 0x54);
    message.kind = kind;
    length = &message.idLength;
    *length = strlen(gUsOwnId);
    memcpy(message.id, gUsOwnId, *length);
    message.size = size;
    memcpy(message.data, data, (u16)size);
    flags = 0;
    if (gUsGameState == 0 && gUsPlaceFlag == 0) {
        flags = 0x1000;
    }
    Snap_SendReliable(US(s32, 0x35500), &message, 0x54, flags);
}
#endif

/* Sends a chat message and shows it to the player as well (event 5). */
void UsChat_SendAndShow(int kind, char *text, int size) {
    UsChat_Send(kind, text, size);
    memset(&gUsChatLine, 0, 0x128);
    gUsChatLine.kind = kind;
    memcpy(gUsChatLine.id, gUsOwnId, strlen(gUsOwnId));
    strncpy(gUsChatLine.text, text, (u16)size);
    _cnetEvent_JumpCallBack(5, 0);
}

/* Sends a binary message to the other players through the library, and reports success at once; cb is the
   callback.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server/cnlbs.c. */
int cnLBS_Send_ChatBinaryTU(int to, void *data, int len, int cb) {
    UsBinaryMessage message;
    s32 target;

    UsFront_59A7A0(to, &target);
    memset(&message, 0, 0x304);
    message.kind = 1;
    memcpy(message.data, data, (u16)len);
    Snap_SendTo(US(s32, 0x35500), 0x8000, &message, (len & 0xFFFF) + 4, 1, target);
    UsLobby_ReportResult(cb);
    return 0;
}

void func_00560F80(void) {
}

/* Burst slot 15 after UsLobby_Disconnect: closes the connection and the network a turn later. Returns 1 when the
   slot is idle or done, 0 otherwise. */
int UsLobby_DisconnectStep(void) {
    CNET_BURST *b = &CnetSys_w.burst[15];

    if (b->state == 0) {
        return 1;
    }
    switch (b->x21) {
    case 0:
        b->x21++;
        break;
    case 1:
        b->x21++;
        Snap_Close(US(s32, 0x35500));
        func_001CB010();
        gUsNetState = -1;
        break;
    case 2:
        return 1;
    }
    return 0;
}

/* Clears the lobby client's requests, jobs, places and the US service's part of the work area. */
void UsLobby_Init(void) {
    US(s32, 8) = 0;
    US(s32, 0) = 0;
    memset(CnetSys_w.bg, 0, 0x1000);
    memset(CnetSys_w.burst, 0, sizeof(CnetSys_w.burst));
    memset(&US(u8, 0x3BD4), 0, 0xA);
#ifdef VERSION_F2
    memset(&US(u8, 0x35500), 0, 0x1B44);
    memset(&US(u8, 0x1670), 0, 0x9C);
    US(u8, 0x35532) = 0;
#else
    memset(&US(u8, 0x35500), 0, 0x2650);
    memset(&US(u8, 0x1670), 0, 0x9C);
#endif
}

int UsLobby_PickAnnexMembers(void);
void UsFront_599B50(void);                      /* 0x599B50 */

/* The library's notice that a player has come into the game: kept as the new member, passed on as event 0x1F, and
   counted in the room (to four at most), passed on as event 0x19. */
#ifdef VERSION_F2
void UsFront_59A720(int handle, char *name);
int UsLobby_GetPlace(u8 kind);

/* Tells every player in the match how many players it has. */
void UsLobby_TellSeats(int unused, u8 count) {
    int i;
    s32 seat;
    s32 message;

    *(u8 *)&message = count;
    for (i = 0; i < 4; i++) {
        seat = US_SEATS[i].handle;
        if (seat != 0) {
            UsFront_5B43B0(seat, (u8 *)&message);
        }
    }
}

void UsLobby_OnPlayerCame(int unused, UsPlayer *player) {
    int n;
    int idx;

    US_ANSWERED();
    memset(&gUsCnet.newMember, 0, 0x114);
    UsFront_59A720(player->code, gUsCnet.newMember.id);
    memset(gUsCnet.newMember.name, 0, 0x10);
    strncpy(gUsCnet.newMember.name, player->name, 0x10);
    n = SHOWN_LENGTH(gUsCnet.newMember.name);
    if (gUsCnet.newMember.name[n - 1] == '-') {
        gUsCnet.newMember.name[n - 1] = 0;
    }
    memcpy(gUsCnet.newMember.data, player->data, 0xF0);
    CnetSys_w.rres = 0;
    CnetSys_w.rcat = 0x10;
    _cnet_Return_CallBack(0x1F);
    idx = (u16)UsLobby_GetPlace(2) - 1;
    CnetSys_w.room[idx].ja++;
    if (CnetSys_w.room[idx].ja > 4) {
        CnetSys_w.room[idx].ja = 4;
    }
    CnetSys_w.last_id = idx + 1;
    CnetSys_w.last_ja = CnetSys_w.room[idx].ja;
    _cnet_Return_CallBack(0x19);
}
#else
void UsLobby_OnPlayerCame(int unused, UsPlayer *player) {
    u32 code;
    int n;
    int idx;

    US_ANSWERED();
    memset(&gUsCnet.newMember, 0, 0x114);
    code = player->code;
    gUsCnet.newMember.id[0] = ((code >> 28) & 0xF) + '0';
    gUsCnet.newMember.id[1] = ((code >> 24) & 0xF) + '0';
    gUsCnet.newMember.id[2] = ((code >> 20) & 0xF) + '0';
    gUsCnet.newMember.id[3] = ((code >> 16) & 0xF) + '0';
    gUsCnet.newMember.id[4] = ((code >> 12) & 0xF) + '0';
    gUsCnet.newMember.id[5] = ((code >> 8) & 0xF) + '0';
    gUsCnet.newMember.id[6] = ((code >> 4) & 0xF) + '0';
    gUsCnet.newMember.id[7] = (code & 0xF) + '0';
    memset(gUsCnet.newMember.name, 0, 0x10);
    strncpy(gUsCnet.newMember.name, player->name, 0x10);
    n = strlen(gUsCnet.newMember.name);
    if (gUsCnet.newMember.name[n - 1] == '-') {
        gUsCnet.newMember.name[n - 1] = 0;
    }
    memcpy(gUsCnet.newMember.data, player->data, 0xF0);
    CnetSys_w.rres = 0;
    CnetSys_w.rcat = 0x10;
    _cnet_Return_CallBack(0x1F);
    idx = US(u8, 0x3BDC) - 1;
    CnetSys_w.room[idx].ja++;
    if (CnetSys_w.room[idx].ja > 4) {
        CnetSys_w.room[idx].ja = 4;
    }
    CnetSys_w.last_id = idx + 1;
    US(u16, 0x56EE) = CnetSys_w.room[idx].ja;
    _cnet_Return_CallBack(0x19);
    if (gUsInGame != 0 && UsFront_599BA0() == 0) {
        UsFront_599B50();
    }
}
#endif

/* Asks for the number of players in the lobby the player is in. */
void UsLobby_RefreshLobbyUsers(void) {
    UsLobby_ReadLobbyUsers(US(u8, 0x3BDB), UsFront_CountChanged);
}

void UsLobby_Unused5839E0(void) {
}

/* Makes the annex's member list again from the room's members: those whose data has a 1 where the message being
   built ends. */
int UsLobby_PickAnnexMembers(void) {
    int j;
    int found;

    memset(gUsCnet.annexMembers, 0, 0x460);
    found = 0;
    for (j = 0; j < 4; j++) {
        if (US_IN_ANNEX(gUsCnet.members[j].data) == 1) {
            gUsCnet.annexMembers[found] = gUsCnet.members[j];
            found++;
        }
    }
    return found;
}

/* The library's notice of a chat message: kept as the last chat line and shown (event 5). */
void UsLobby_OnChat(int unused, UsChatMessage *message) {
    US_ANSWERED();
    memset(&gUsChatLine, 0, 0x128);
    gUsChatLine.kind = message->kind;
    strncpy(gUsChatLine.id, message->id, message->idLength);
    strncpy(gUsChatLine.text, message->data, message->size);
    _cnetEvent_JumpCallBack(5, 0);
}

/* The library's notice that a player has gone, by the player's code. Outside the annex it is passed on as event
   0x20 and the room's counts go down (events 0x19 and, in a game, 0x21). In the annex the member with that code is
   taken off the list (event 0x25) and the annex's members are picked again (event 0x23). */
/* The member a notice is about, addressed by itself here; it is gUsCnet.newMember. */
extern UsCnetMember gUsNewMember;               /* 0x646A8E */

#ifdef VERSION_F2
void UsLobby_OnPlayerLeft(int unused, s32 *who) {
    s32 code;
    int i;
    UsCnetMember *p;
    UsCnet *m;
    int j;
    int found;
    u8 count;

    US_ANSWERED();
    memset(&gUsNewMember, 0, 0x114);
    code = *who;
    UsFront_59A720(code, gUsNewMember.id);
    if (gUsPlaceFlag == 0) {
        CnetSys_w.rres = 0;
        CnetSys_w.rcat = 0x10;
        _cnet_Return_CallBack(0x20);
        i = (u16)UsLobby_GetPlace(2) - 1;
        CnetSys_w.room[i].ja--;
        if ((s16)CnetSys_w.room[i].ja < 0) {
            CnetSys_w.room[i].ja = 0;
        }
        CnetSys_w.last_id = i + 1;
        CnetSys_w.last_ja = CnetSys_w.room[i].ja;
        _cnet_Return_CallBack(0x19);
        if (gUsInGame != 0) {
            found = 0;
            for (j = 0; j < 4; j++) {
                if (US_SEATS[j].handle == code) {
                    found = 1;
                    gUsSeats[j].handle = 0;
                    break;
                }
            }
            if (found) {
                count = (u8)CnetSys_w.room[i].ma - 1;
                if (count <= 0) {
                    count = 1;
                }
                CnetSys_w.room[i].ma = count;
                _cnet_Return_CallBack(0x21);
                UsLobby_TellSeats(code, count);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            m = (UsCnet *)((u8 *)&gUsCnet + i * 0x118);
            p = m->members;
            UsFront_59A7A0((int)p, &code);
            if (code == *who) {
                strncpy(gUsNewMember.id, m->members[0].id, 0x10);
                memset(p, 0, 0x118);
                CnetSys_w.rres = 0;
                CnetSys_w.rcat = 0x10;
                _cnet_Return_CallBack(0x25);
                US(u16, 0x2EBCA) = UsLobby_PickAnnexMembers();
                CnetSys_w.rcat = 0x10;
                _cnet_Return_CallBack(0x23);
            }
        }
    }
}
#else
void UsLobby_OnPlayerLeft(int unused, s32 *who) {
    u32 code;
    int i;
    UsCnetMember *p;
    UsCnet *m;
    int n;

    US_ANSWERED();
    memset(&gUsNewMember, 0, 0x114);
    code = *who;
    gUsNewMember.id[0] = ((code >> 28) & 0xF) + '0';
    gUsNewMember.id[1] = ((code >> 24) & 0xF) + '0';
    gUsNewMember.id[2] = ((code >> 20) & 0xF) + '0';
    gUsNewMember.id[3] = ((code >> 16) & 0xF) + '0';
    gUsNewMember.id[4] = ((code >> 12) & 0xF) + '0';
    gUsNewMember.id[5] = ((code >> 8) & 0xF) + '0';
    gUsNewMember.id[6] = ((code >> 4) & 0xF) + '0';
    gUsNewMember.id[7] = (code & 0xF) + '0';
    if (gUsPlaceFlag == 0) {
        CnetSys_w.rres = 0;
        CnetSys_w.rcat = 0x10;
        _cnet_Return_CallBack(0x20);
        i = US(u8, 0x3BDC) - 1;
        CnetSys_w.room[i].ja--;
        if ((s16)CnetSys_w.room[i].ja < 0) {
            CnetSys_w.room[i].ja = 0;
        }
        CnetSys_w.last_id = i + 1;
        US(u16, 0x56EE) = CnetSys_w.room[i].ja;
        _cnet_Return_CallBack(0x19);
        if (gUsInGame != 0) {
            n = CnetSys_w.room[i].ma - 1;
            if (n <= 0) {
                n = 1;
            }
            CnetSys_w.room[i].ma = n;
            _cnet_Return_CallBack(0x21);
        }
    } else {
        for (i = 0; i < 4; i++) {
            m = (UsCnet *)((u8 *)&gUsCnet + i * 0x118);
            p = m->members;
            UsFront_59A7A0((int)p, (s32 *)&code);
            if (code == *who) {
                strncpy(gUsNewMember.id, m->members[0].id, 0x10);
                memset(p, 0, 0x118);
                CnetSys_w.rres = 0;
                CnetSys_w.rcat = 0x10;
                _cnet_Return_CallBack(0x25);
                US(u16, 0x2EBCA) = UsLobby_PickAnnexMembers();
                CnetSys_w.rcat = 0x10;
                _cnet_Return_CallBack(0x23);
            }
        }
    }
}
#endif

typedef struct UsPlayerData {
    s32 code;
    s32 size;
    u8 data[1];
} UsPlayerData;

/* The library's notice that a player's data has changed, in the annex: the member with that code gets the data,
   and when it marks the player as in the annex (a 1 where the message being built ends) the change is passed on
   (event 0x24) and the annex's members are picked again (event 0x23). */
void UsLobby_OnPlayerData(int unused, s32 *news) {
    s32 code;
    int i;
    int size;
    UsCnet *m;       /* the work area moved on by i members: the disc keeps this address, not the member\x27s */

    US_ANSWERED();
    if (gUsPlaceFlag != 0) {
        memset(&gUsCnet.newMember, 0, 0x114);
        for (i = 0; i < 4; i++) {
            m = (UsCnet *)((u8 *)&gUsCnet + i * 0x118);
            UsFront_59A7A0((int)m->members[0].id, &code);
            if (code == news[0]) {
                size = news[1];
                news += 2;
                strncpy(gUsCnet.newMember.id, m->members[0].id, 0x10);
                strncpy(gUsCnet.newMember.name, m->members[0].name, 0x10);
                memcpy(gUsCnet.newMember.data, news, size);
                memcpy(m->members[0].data, news, size);
#ifdef VERSION_F2
                if (US_IN_ANNEX(news) == 1) {
#else
                if (US_IN_ANNEX(gUsCnet.newMember.data) == 1) {
#endif
                    CnetSys_w.rres = 0;
                    CnetSys_w.rcat = 0x10;
                    _cnet_Return_CallBack(0x24);
                    US(u16, 0x2EBCA) = UsLobby_PickAnnexMembers();
                    CnetSys_w.rcat = 0x10;
                    _cnet_Return_CallBack(0x23);
                    return;
                }
            }
        }
    }
}

void Snap_SetCallback(int connection, int event, void (*handler)());    /* 0x1DA244 */
void UsLobby_OnGameNotice();                    /* 0x583440 */
void UsFront_599F20();
void UsFront_59A040();
void UsFront_59A0D0();

/* Gives the library the handlers of its notices. */
#ifdef VERSION_F2
/* File 2's notices and chat. A chat packet has a type: 0 is a line of chat, 1 and 2 carry a name that is compared
   with the one the application keeps. */
typedef struct UsChatPacket {
    u8 kind;
    u8 type;
    u8 idLength;
    u8 size;
    u8 unk4;
    u8 unk5;
    char data[1];           /* the sender's id, then the text */
} UsChatPacket;

extern u8 gUsNameRefused;                       /* SLUS_209.84 0x6825E0 */
extern u16 gUsNameWait;                         /* SLUS_209.84 0x6825E2 */
extern u8 gUsNameRefusedShown;                  /* SLUS_209.84 0x682607 */
extern s32 gUsNetSeed;                          /* SLUS_209.84 0x680B14 */

/* The id of the place of one kind the player is in: 0 the plaza, 1 the lobby, 2 the room. */
int UsLobby_GetPlace(u8 kind) {
    switch (kind) {
    case 0:
        return US(u8, 0x3BDA);
    case 1:
        return US(u8, 0x3BDB);
    case 2:
        return US(u8, 0x3BDC);
    }
    return 0xFFFF;
}

/* A player came into the plaza: one more in its count. */
void UsLobby_OnPlazaUserCame(void) {
    int k;

    US_ANSWERED();
    k = (u16)UsLobby_GetPlace(0) - 1;
    if (CnetSys_w.plaza[k].ja < 0xFFFF) {
        CnetSys_w.plaza[k].ja++;
    }
    CnetSys_w.last_id = k + 1;
    CnetSys_w.last_ja = CnetSys_w.plaza[k].ja;
    CnetSys_w.rcat = 0x10;
    CnetSys_w.rres = 0;
    _cnet_Return_CallBack(0xF);
}

/* A player left the plaza: one fewer in its count. */
void UsLobby_OnPlazaUserLeft(void) {
    int k;

    US_ANSWERED();
    k = (u16)UsLobby_GetPlace(0) - 1;
    if ((s16)CnetSys_w.plaza[k].ja > 0) {
        CnetSys_w.plaza[k].ja--;
    }
    CnetSys_w.last_id = k + 1;
    CnetSys_w.last_ja = CnetSys_w.plaza[k].ja;
    CnetSys_w.rcat = 0x10;
    CnetSys_w.rres = 0;
    _cnet_Return_CallBack(0xF);
}

/* A chat packet from the plaza or lobby. */
void UsLobby_OnChatF2(int unused, UsChatPacket *m) {
    char name[0x20];
    u8 n;
    int order;
    int type;

    US_ANSWERED();
    memset(&gUsChatLine, 0, 0x128);
    type = m->type;
    if (type == 0) {
        gUsChatLine.kind = m->kind;
        n = m->idLength;
        memcpy(gUsChatLine.id, m->data, n);
        gUsChatLine.unk125[1] = m->unk4;
        gUsChatLine.unk125[2] = m->unk5;
        memcpy(gUsChatLine.text, m->data + n, m->size);
        _cnetEvent_JumpCallBack(5, 0);
        return;
    }
    switch ((u8)type) {
    case 1:
        memset(name, 0, 0x20);
        memcpy(name, m->data, m->size);
        order = strncmp(gUsKeptName, name, 0x20);
        if (order < 0) {
            if (gUsNameRefused == 0) {
                gUsNameRefused = 1;
                gUsNameRefusedShown = 1;
                UsLobby_SetServerMessage(4);
                _cnetEvent_JumpCallBack(0x2B, 0);
            }
        } else if (order > 0) {
            gUsNameWait = (gUsNetSeed & 0xF) * 30;
        }
        break;
    case 2:
        memset(name, 0, 0x20);
        memcpy(name, m->data, m->size);
        if (strncmp(gUsKeptName, name, 0x20) < 0) {
            if (gUsNameRefused == 0) {
                gUsNameRefused = 1;
                gUsNameRefusedShown = 1;
                UsLobby_SetServerMessage(4);
                _cnetEvent_JumpCallBack(0x2B, 0);
            }
        } else {
            gUsNameWait = 0;
        }
        break;
    }
}

/* A chat packet from the room. */
void UsLobby_OnRoomChatF2(int unused, UsChatPacket *m) {
    char name[0x20];
    u8 n;

    US_ANSWERED();
    memset(&gUsChatLine, 0, 0x128);
    if (m->type == 0) {
        gUsChatLine.kind = m->kind;
        n = m->idLength;
        memcpy(gUsChatLine.id, m->data, n);
        memcpy(gUsChatLine.text, m->data + n, m->size);
        _cnetEvent_JumpCallBack(5, 0);
    } else {
        memset(name, 0, 0x20);
        memcpy(name, m->data, m->size);
        strncmp(gUsKeptName, name, 0x20);
    }
}

void UsLobby_SetHandlers(void) {
    int connection = US(s32, 0x35500);

    Snap_SetCallback(connection, 13, UsLobby_OnChatF2);
    Snap_SetCallback(connection, 14, UsLobby_OnRoomChatF2);
    Snap_SetCallback(connection, 3, UsLobby_OnPlazaUserCame);
    Snap_SetCallback(connection, 7, UsLobby_OnPlazaUserLeft);
    Snap_SetCallback(connection, 19, UsLobby_OnGameNotice);
    Snap_SetCallback(connection, 21, UsLobby_Unused5839E0);
    Snap_SetCallback(connection, 4, UsFront_599F20);
    Snap_SetCallback(connection, 5, UsFront_59A040);
    Snap_SetCallback(connection, 2, UsLobby_OnPlayerCame);
    Snap_SetCallback(connection, 6, UsLobby_OnPlayerLeft);
    Snap_SetCallback(connection, 11, UsLobby_OnChatF2);
    Snap_SetCallback(connection, 8, UsFront_59A0D0);
    Snap_SetCallback(connection, 10, UsLobby_OnPlayerData);
}
#else
void UsLobby_SetHandlers(void) {
    int connection = US(s32, 0x35500);

    Snap_SetCallback(connection, 13, UsLobby_OnChat);
    Snap_SetCallback(connection, 3, UsLobby_RefreshLobbyUsers);
    Snap_SetCallback(connection, 7, UsLobby_RefreshLobbyUsers);
    Snap_SetCallback(connection, 19, UsLobby_OnGameNotice);
    Snap_SetCallback(connection, 21, UsLobby_Unused5839E0);
    Snap_SetCallback(connection, 4, UsFront_599F20);
    Snap_SetCallback(connection, 5, UsFront_59A040);
    Snap_SetCallback(connection, 2, UsLobby_OnPlayerCame);
    Snap_SetCallback(connection, 6, UsLobby_OnPlayerLeft);
    Snap_SetCallback(connection, 11, UsLobby_OnChat);
    Snap_SetCallback(connection, 8, UsFront_59A0D0);
    Snap_SetCallback(connection, 10, UsLobby_OnPlayerData);
}
#endif

/* The console's second timer, which times the answers to pings. */
#define T1_COUNT (*(volatile u32 *)0x10000800)
#define T1_MODE (*(volatile u32 *)0x10000810)

#define gUsPinging gUsNet.pinging
#define gUsPingAnswers gUsNet.pingAnswers
#define gUsPingLost gUsNet.pingLost
#define gUsPingTotal gUsNet.pingTotal
extern s32 gUsPingResultTotal;                  /* 0x8A6528 */
extern s32 gUsPingResultAnswers;                /* 0x8A6520 */
extern s32 gUsPingResultLost;                   /* 0x8A6518 */
extern char gUsZeroText[];                      /* 0x621E88 "0" */
extern char gUsServerName[];                    /* 0x8A64F0 */
int Snap_SendReport(int connection, int unk, void *data, int size, void (*cb)());    /* 0x1E52C0 */
void UsPing_OnAnswer(int unused, s8 *packet);
void UsLobby_EndJob0(void);                     /* 0x584F70 */

/* Starts measuring the connection: sends the first of eight pings, unless a measurement is running. */
void UsPing_Start(void) {
    u8 packet[0x40];

    if (gUsPinging == 0) {
        gUsPingTotal = 0;
        gUsPinging = 1;
        gUsPingAnswers = 0;
        gUsPingLost = 0;
        T1_MODE = 0x800;
        T1_COUNT = 0;
        T1_MODE = 0x283;
        memset(packet, 0x55, 0x40);
        packet[0] = gUsPingAnswers + gUsPingLost;
        Snap_SendReport(US(s32, 0x35500), 0, packet, 0x40, UsPing_OnAnswer);
    }
}

/* Counts a ping's answer, which took time frames, or with a negative time a lost ping. Sends the next ping, or after
   the eighth stops the timer and keeps the results. */
void UsPing_Count(int time) {
    u8 packet[0x40];

    if (time < 0) {
        gUsPingLost++;
    } else {
        gUsPingAnswers++;
        gUsPingTotal += time;
    }
    if (gUsPingAnswers + gUsPingLost < 8) {
        T1_MODE = 0x800;
        T1_COUNT = 0;
        T1_MODE = 0x283;
        memset(packet, 0x55, 0x40);
        packet[0] = gUsPingAnswers + gUsPingLost;
        Snap_SendReport(US(s32, 0x35500), 0, packet, 0x40, UsPing_OnAnswer);
    } else {
        T1_MODE = 0x800;
        T1_COUNT = 0;
        T1_MODE = 0x83;
        gUsPinging = 0;
        gUsPingResultTotal = gUsPingTotal;
        gUsPingResultAnswers = gUsPingAnswers;
        gUsPingResultLost = gUsPingLost;
    }
}

/* Each frame of a measurement: a ping is lost when two seconds have gone by or the timer has run over. */
void UsPing_Poll(void) {
    if (T1_COUNT / 0x3840 >= 2 || (T1_MODE & 0x800)) {
        UsPing_Count(-1);
    }
}

/* The answer to a ping: counted, with the time it took in frames, when it is the one being waited for. */
void UsPing_OnAnswer(int unused, s8 *packet) {
    if (packet[0] == gUsPingAnswers + gUsPingLost) {
        UsPing_Count(T1_COUNT * 30 / 0x3840);
    }
}

/* The library's answer once the player is back in no world: starts measuring the connection and, whatever the
   answer, reports the login as done to burst slot 0's callback. */
void UsLobby_OnLoginReady(UsResult *result) {
    CNET_RES res;

    UsPing_Start();
    if (result->status == 0) {
        strcpy(&US(char, 0x1A4C), gUsZeroText);
        strncpy(&US(char, 0x1A5C), gUsServerName, 0x10);
        res.id = 2;
        res.val = 0;
        CnetSys_w.burst[0].cb(&res, &res);
        UsLobby_EndJob0();
    } else if (result->status == 0x27) {
        strcpy(&US(char, 0x1A4C), gUsZeroText);
        strncpy(&US(char, 0x1A5C), gUsServerName, 0x10);
        res.id = 2;
        res.val = 0;
        CnetSys_w.burst[0].cb(&res, &res);
        UsLobby_EndJob0();
    }
}

extern char gUsErrorMessage[];                  /* 0x67387C the message an error event shows, up to 0x300 bytes */
extern u8 gUsLoginStarted;                      /* SLUS_209.84 0x8A58C8, File 2 only */
extern u8 gUsWrongVersion;                      /* 0x8A6500 */
extern s32 gUsWrongVersionCode;                 /* 0x8A6508 */
extern char *gUsLoginErrorTexts[];              /* 0x60C668 */
extern char *gUsConnectErrorTexts[];            /* 0x60C678 */
extern char gUsLoginErrorCode[];                /* 0x621E90 "                       ERR:%03d<END>" */
extern char gUsCableMessage[];                  /* 0x621EC0 */
extern char gUsConnectErrorCode[];              /* 0x621F10 */
extern s8 gUsSkipWorldLeave;                    /* 0x8AA2B3 */
extern char *gAppMessageText;                  /* 0x35E2F0, in the main program */
int func_001C7270(void);
int sprintf(char *, const char *, ...);
char *strcat(char *, const char *);

/* What the library's login and connection callbacks get: 0xC bytes. */
typedef struct UsLoginResult {
    s8 status;
    s32 unk4;
    s32 code;
} UsLoginResult;

/* The library's answer to the login. Done: keeps the player's number and reports the login as done to burst slot
   0's callback. Failed: builds the error message, by the server's code, and raises event 2. */
#ifdef VERSION_F2
extern u16 gUsPlayersOnline;                    /* SLUS_209.84 0x8A58D8 */
extern u16 gUsPlayerLimitKind;                  /* SLUS_209.84 0x8A58E0 */
int UsFront_5B3380(u16 kind);
char *UsFront_5B3260(void);
char *UsFront_5B32F0(void);

/* File 2 counts the players in the service's worlds before it lets the player in: the library's answer to the
   list UsLobby_OnLogin asks for. With too many players the login ends with message 8. */
#ifdef VERSION_F2_PAL
void UsLobby_SetServerMessage(int which);
void UsLobby_AddServerMessage(int which);
#endif

void UsLobby_OnLoginWorlds(UsResult *result, UsPlaceList *list) {
    char text[0x40];
    UsPlace *place;
    int count;
    int i;

    if (result->status == 0) {
        place = list->places;
        count = list->count;
        for (i = 0; i < count; i++) {
            gUsPlayersOnline += (u16)place->players;
            place++;
        }
        if (gUsPlayersOnline < (u16)UsFront_5B3380(gUsPlayerLimitKind)) {
            UsLobby_EndJob0();
        } else {
#ifdef VERSION_F2_PAL
            UsLobby_SetServerMessage(13);
#else
            memset(gUsErrorMessage, 0, 0x300);
            strcpy(gUsErrorMessage, gUsLoginErrorTexts[3]);
#endif
            _cnetEvent_JumpCallBack(8, 0);
        }
    } else if (result->status == 0x27) {
#ifdef VERSION_F2_PAL
        UsLobby_SetServerMessage(10);
        UsLobby_AddServerMessage(14);
#else
        memset(gUsErrorMessage, 0, 0x300);
        strcpy(gUsErrorMessage, gUsLoginErrorTexts[1]);
#endif
        sprintf(text, gUsLoginErrorCode, 0x348);
        strcat(gUsErrorMessage, text);
        _cnetEvent_JumpCallBack(2, 0);
    }
}

/* File 2's answer to the login: it notes the account, tells the game it is in, and asks for the worlds whose names
   the front end gives, to count their players. */
void UsLobby_OnLogin(UsResult *result, s32 *info) {
    UsListFilter filter;
    char name1[0x10];
    char name2[0x10];
    char text[0x40];
    CNET_RES res;
    u32 code;
    u16 number;

    gUsPlayersOnline = 0;
    if (result->status == 0) {
        US(s32, 0x35508) = info[1];
        strcpy(&US(char, 0x1A4C), gUsZeroText);
        strncpy(&US(char, 0x1A5C), gUsServerName, 0x10);
        res.id = 2;
        res.val = 0;
        CnetSys_w.burst[0].cb(&res, &res);
        memset(&filter, 0, 0x3C);
        strcpy(name1, UsFront_5B3260());
        strcpy(name2, UsFront_5B32F0());
        filter.term[0].tag = 0x4E414D45;
        filter.term[0].kind = 0x44;
        filter.term[0].value = (s32)name1;
        filter.term[1].tag = 0x4E414D45;
        filter.term[1].kind = 0x46;
        filter.term[1].value = (s32)name2;
        Snap_RequestWorldList(US(s32, 0x35500), &filter, 10, UsLobby_OnLoginWorlds);
    } else if (result->status == 0x27) {
        memset(gUsErrorMessage, 0, 0x300);
        code = info[1];
        if (code < 0x19) {
            number = code + 0x334;
        } else {
            number = 0x332;
        }
#ifdef VERSION_F2_PAL
        UsLobby_SetServerMessage(10);
        UsLobby_AddServerMessage(14);
        sprintf(text, gUsLoginErrorCode, number);
#else
        sprintf(text, gUsLoginErrorCode, number);
        strcpy(gUsErrorMessage, gUsLoginErrorTexts[1]);
#endif
        strcat(gUsErrorMessage, text);
        _cnetEvent_JumpCallBack(2, 0);
    }
}
#else
void UsLobby_OnLogin(UsResult *result, s32 *info) {
    char text[0x40];
    CNET_RES res;
    u32 code;
    u8 kind;
    u16 number;

    US_ANSWERED();
    if (result->status == 0) {
        US(s32, 0x35508) = info[1];
        strcpy(&US(char, 0x1A4C), gUsZeroText);
        strncpy(&US(char, 0x1A5C), gUsServerName, 0x10);
        res.id = 2;
        res.val = 0;
        CnetSys_w.burst[0].cb(&res, &res);
        UsLobby_EndJob0();
    } else if (result->status == 0x27) {
        gUsWrongVersion = 0;
        memset(gUsErrorMessage, 0, 0x300);
        code = info[1];
        if (code == gUsWrongVersionCode) {
            kind = 2;
            number = 0x331;
        } else if (code == 0x13) {
            kind = 0;
            number = 0x32C;
            gUsWrongVersion = 1;
        } else {
            kind = 1;
            if (code < 0x19) {
                number = code + 0x334;
            } else {
                number = 0x332;
            }
        }
        sprintf(text, gUsLoginErrorCode, number);
        strcpy(gUsErrorMessage, gUsLoginErrorTexts[kind]);
        strcat(gUsErrorMessage, text);
        _cnetEvent_JumpCallBack(2, 0);
    }
}
#endif

void UsLobby_OnLoginReady(UsResult *result);
void UsLobby_LeaveWorldThenLogin(void);

/* The library's answer to the connection. Done: with the cable out, raises event 2 with the message for that;
   otherwise leaves the game and the world, or goes straight on, and finishes the login. Failed: builds the error
   message, by the library's code, and raises event 2. */
void UsLobby_OnConnect(UsLoginResult *result) {
    char text[0x40];
    UsLoginResult r;
    u8 kind;
    u16 number;

    r = *result;
    if (r.status == 0) {
        if (func_001C7270() != 0) {
#ifdef VERSION_F2_PAL
            UsLobby_SetServerMessage(11);
#else
            strcpy(gUsErrorMessage, gUsCableMessage);
#endif
            _cnetEvent_JumpCallBack(2, 0);
#ifndef VERSION_F2
        } else if (gUsSkipWorldLeave == 0) {
            Snap_LeaveGame(US(s32, 0x35500), UsLobby_LeaveWorldThenLogin);
#endif
        } else {
            UsLobby_SetHandlers();
            Snap_RequestUserData(US(s32, 0x35500), 0xF7E00001, UsLobby_OnLoginReady);
        }
    } else {
        memset(gUsErrorMessage, 0, 0x300);
        switch (r.code) {
        case 1:
            kind = 0;
            number = 0;
            break;
        case 2:
            kind = 0;
            number = 2;
            break;
        case 3:
            kind = 0;
            number = 3;
            break;
        case 7:
            kind = 0;
            number = 7;
            break;
        case 4:
            kind = 1;
            number = 4;
            break;
        case 5:
            kind = 1;
            number = 5;
            break;
        case 6:
            kind = 1;
            number = 6;
            break;
        case 8:
            kind = 1;
            number = 8;
            break;
        case -1:
            kind = 1;
            number = 1;
            break;
        case -0x3F:
            kind = 1;
            number = 0x3F;
            break;
        case -0x3E:
            kind = 1;
            number = 0x3E;
            break;
        case -0x3D:
            kind = 1;
            number = 0x3D;
            break;
        case -0x3C:
            kind = 1;
            number = 0x3C;
            break;
        case -0x3B:
            kind = 1;
            number = 0x3B;
            break;
        case -0x3A:
            strncpy(gUsErrorMessage, gAppMessageText, 0x300);
            _cnetEvent_JumpCallBack(2, 0);
            return;
        default:
            kind = 1;
            number = 1;
            break;
        }
#ifdef VERSION_F2_PAL
        if (!kind) {
            UsLobby_SetServerMessage(8);
        } else {
            UsLobby_SetServerMessage(9);
        }
        UsLobby_AddServerMessage(14);
        sprintf(text, gUsConnectErrorCode, number);
#else
        sprintf(text, gUsConnectErrorCode, number);
        strcpy(gUsErrorMessage, gUsConnectErrorTexts[kind]);
#endif
        strcat(gUsErrorMessage, text);
        _cnetEvent_JumpCallBack(2, 0);
    }
}

extern u8 gUsLoginBuf[];
extern char gUsPassword[];                      /* 0x8A64E0 */
extern s32 gSnapHostAddress;                    /* main 0x33C2D8 */
extern s32 gUsNetAddress;                       /* main 0x33BE90 the server's address, */
extern s32 gWebPort;                          /* main 0x33BE78 and port */
extern void *gUsSnapTable[];                    /* 0x60C6E0 */
extern char gUsAddressFormat[];                 /* 0x621F50 "%d.%d.%d.%d" */
extern char gUsMailFormat[];                    /* 0x621F60 "%s@cei-auth" */
int Snap_ConnectWith(char *address, int port, void *table);     /* 0x1D9C0C */
int Snap_Login(int connection, char *id, char *password, char *mail, char *name, char *address, int unk6, int unk7,
                void *out, int flags, void (*cb)());    /* 0x1E0D08 */
void func_001CB140(void);
void UsFront_59BA00(void (*cb)());
int strlen(const char *);

#ifdef VERSION_F2_PAL
extern s32 gAppExtraSize;                       /* main 0x35B7D0 */
extern u8 gAppExtraText[];                      /* main 0x35B7E0 */
extern char gUsMailFormat[];
extern char gUsServerName[];

/* The PAL disc's mail text for the login: the server name with the application's extra text after it when there is
   any, or the name in the mail format. */
void UsLobby_WriteLoginMail(char *out) {
    int n;

    if (gAppExtraSize != 0) {
        n = SHOWN_LENGTH(gUsServerName);
        memcpy(out, gUsServerName, n);
        memcpy(out + n, gAppExtraText, gAppExtraSize);
    } else {
        sprintf(out, gUsMailFormat, gUsServerName);
    }
}
#endif

/* Starts a login to the US service in burst slot 0; cb is the callback. The first time, this connects to the server
   and logs in with the player's name; after that the connection is kept, and this goes on from where the last
   login left it. Returns 0, or -1 when a login is already running.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server/cnlbse.c. */
#define W(T, off) (*(T *)(w + US_AT(off)))
int cnLBS_LoginLobbyServer(CNET_LOGIN cfg, int cb) {
    char text[0x20];
    char own[0x10] = "";
#ifdef VERSION_F2_PAL
    char mail[0x3C];
#else
    char mail[0x20];
#endif
    char name[0x10];
    u32 address;
    int n;
    int leaving;
    u8 *w = (u8 *)&CnetSys_w;

#ifdef VERSION_F2
    gUsLoginStarted = 0;
#endif
    if (CnetSys_w.burst[0].state == 0) {
        CnetSys_w.login = cfg;
        CnetSys_w.x14 = 0;
        CnetSys_w.active = 1;
#ifdef VERSION_F2
        gUsLoginStarted = 1;
#endif
        CnetSys_w.echo_n = 0;
        CnetSys_w.echo_sum = 0;
        gUsWrongVersion = 0;
        memset(&CnetSys_w.acct, 0, sizeof(CnetSys_w.acct));
        memset(CnetSys_w.login_users, 0, 0x450);
        strcpy(&W(char, 0x3550E), gUsServerName);
        CnetSys_w.xff0 = 0;
        CnetSys_w.xff4 = 0x1000;
        CnetSys_w.xff8 = gUsLoginBuf;
        memset(&US(u8, 0x2C78), 0, 6);
        memset(gUsLoginBuf, 0, 0x2000);
        CnetSys_w.burst[0].cb = (void *)cb;
        CnetSys_w.burst[0].state = 1;
        CnetSys_w.burst[0].x21 = 0;
        CnetSys_w.burst[0].run = 0;
        leaving = gUsLeaving;
        if (leaving == 0) {
            gUsLeaving = 2;
            strcpy(&W(char, 0x3551E), gUsPassword);
            W(s32, 0x35530) = gSnapHostAddress;
            W(s32, 0x35504) = gUsNetAddress;
            W(u16, 0x3550C) = gWebPort;
            address = W(u32, 0x35504);
            sprintf(text, gUsAddressFormat, address & 0xFF, (address >> 8) & 0xFF, (address >> 16) & 0xFF,
                    (address >> 24) & 0xFF);
            W(s32, 0x35500) = Snap_ConnectWith(text, W(u16, 0x3550C), gUsSnapTable);
            address = W(u32, 0x35530);
            sprintf(own, gUsAddressFormat, address & 0xFF, (address >> 8) & 0xFF, (address >> 16) & 0xFF,
                    (address >> 24) & 0xFF);
#ifdef VERSION_F2_PAL
            memset(mail, 0, 0x3C);
            UsLobby_WriteLoginMail(mail);
#else
            memset(mail, 0, 0x20);
            sprintf(mail, gUsMailFormat, &W(char, 0x3550E));
#endif
            memset(name, 0, 0x10);
            strcpy(name, &W(char, 0x3550E));
            n = SHOWN_LENGTH(&W(char, 0x3550E));
            if (n < 0xF) {
                name[n] = '-';
            }
            UsLobby_SetHandlers();
            Snap_Login(W(s32, 0x35500), &W(char, 0x3550E), &W(char, 0x3551E), mail, name, own, F2_REG(0xCAE0, 0xCA19, 0xCAF3), 0xF0,
                        &W(u8, 0x134C), 0xF7E00001, UsLobby_OnLogin);
            gUsNetState = W(s32, 0x35500);
            func_001CB140();
        } else {
        W(s32, 0x35500) = gUsNetState;
        if ((u8)leaving == 2) {
            UsFront_59BA00(UsLobby_OnConnect);
        } else {
            gUsLeaving = 2;
            UsLobby_SetHandlers();
            Snap_RequestUserData(gUsNet.connection, 0xF7E00001, UsLobby_OnLoginReady);
        }
        }
        return 0;
    }
    return -1;
}

#undef W

void UsLobby_SetServerMessage(int which);
extern char gUsTooFewMessage[];                 /* 0x621F70 */
extern char gUsNoStartMessage[];                /* 0x621FE0 */
void UsFront_59AD90(int handle);
void __cnetSub_Run_BgProcess(void);
void UsPing_Poll(void);

/* One frame of the US service; sock is kept and not used. Runs the connection speed test. In a game, counts the
   time down, and when it runs out raises event 1, or event 11 with a message when the host has fewer than two
   players. In a room, counts down to asking the game for its state, and raises event 11 with a message when the
   answer does not come. Then runs the requests. Returns 1, or 0 when not logged in.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server/cnlbs.c. */
#ifdef VERSION_F2
int UsFront_5B6030(void);
int UsFront_5B3220(void);
void UsFront_5B4430(int handle);
void UsLobby_NameWaitOver(void);
extern u8 gUsMatchMin;                          /* SLUS_209.84 0x682604 */
extern u8 gUsMatchMinOn;                        /* 0x682606 */
extern s32 gUsGameTimeStart;                    /* 0x680B50 */

/* File 2's frame. It does nothing while the front end is busy, counts down the wait after a name was refused,
   and when the game's time runs out the host starts with two players or more, and the others, when a least number
   of players is set, start once that many are there and otherwise wait again. */
s32 cnLBS_RecvData(s32 sock) {
    int state;

    if (CnetSys_w.active == 0) {
        return 0;
    }
    CnetSys_w.sock = sock;
    CnetSys_w.rcnt++;
    if (UsFront_5B6030() != 0) {
        return 1;
    }
    if (gUsNet.pinging != 0) {
        UsPing_Poll();
    }
    if (UsLobby_GetPlace(0) != 0) {
        if (gUsNameWait != 0) {
            gUsNameWait--;
            if (gUsNameWait <= 0) {
                gUsNameWait = 0;
                UsLobby_NameWaitOver();
            }
        }
    }
    state = gUsGameState;
    if (state != 0 && gUsInGame != 0 && gUsGameTime >= 0) {
        gUsGameTime--;
        if (gUsGameTime < 0 && (u8)state != 3) {
            gUsGameTime = 0;
            if (UsFront_5B3220() == 0) {
                gUsGameState = 3;
                if (CnetSys_w.room[(u16)UsLobby_GetPlace(2) - 1].ma < 2) {
#ifdef VERSION_F2_PAL
                    UsLobby_SetServerMessage(7);
#else
                    memset(gUsErrorMessage, 0, 0x300);
                    strcpy(gUsErrorMessage, gUsTooFewMessage);
#endif
                    _cnetEvent_JumpCallBack(11, 0);
                } else {
                    _cnetEvent_JumpCallBack(1, 0);
                }
            } else if (gUsMatchMinOn != 0) {
                u16 n = CnetSys_w.room[(u16)UsLobby_GetPlace(2) - 1].ma;

                if (gUsMatchMin <= n) {
                    gUsGameState = 3;
                    _cnetEvent_JumpCallBack(1, 0);
                } else {
                    gUsGameTime = gUsGameTimeStart;
                }
            }
        }
    }
    if (gUsGameState != 0 && gUsInGame == 0 && gUsRoomCountdown >= 0) {
        gUsRoomCountdown--;
        if (gUsRoomCountdown < 0) {
            if (gUsRoomEntered == 1) {
                gUsRoomEntered = 2;
                gUsRoomCountdown = 1800;
                UsFront_5B4430(gUsGameHandle);
            } else if (gUsRoomEntered == 2) {
                gUsRoomEntered = 0;
#ifdef VERSION_F2_PAL
                UsLobby_SetServerMessage(12);
#else
                memset(gUsErrorMessage, 0, 0x300);
                strcpy(gUsErrorMessage, gUsNoStartMessage);
#endif
                _cnetEvent_JumpCallBack(11, 0);
            } else if (gUsRoomEntered == 3) {
                gUsRoomEntered = 1;
                gUsRoomCountdown = 1800;
            }
        }
    }
    __cnetSub_Run_BgProcess();
    return 1;
}
#else
s32 cnLBS_RecvData(s32 sock) {
    int state;

    if (CnetSys_w.active == 0) {
        return 0;
    }
    CnetSys_w.sock = sock;
    CnetSys_w.rcnt++;
    if (gUsNet.pinging != 0) {
        UsPing_Poll();
    }
    state = gUsGameState;
    if (state != 0 && gUsInGame != 0 && gUsGameTime >= 0) {
        gUsGameTime--;
        if (gUsGameTime < 0 && (u8)state != 3) {
            gUsGameState = 3;
            gUsGameTime = 0;
            if (UsFront_599BA0() == 1) {
                if (CnetSys_w.room[US(u8, 0x3BDC) - 1].ma < 2) {
#ifdef VERSION_F2_PAL
                    UsLobby_SetServerMessage(7);
#else
                    memset(gUsErrorMessage, 0, 0x300);
                    strcpy(gUsErrorMessage, gUsTooFewMessage);
#endif
                    _cnetEvent_JumpCallBack(11, 0);
                } else {
                    _cnetEvent_JumpCallBack(1, 0);
                }
            } else {
                _cnetEvent_JumpCallBack(1, 0);
            }
        }
    }
    if (gUsGameState != 0 && gUsInGame == 0 && gUsRoomCountdown >= 0) {
        gUsRoomCountdown--;
        if (gUsRoomCountdown < 0) {
            if (gUsRoomEntered == 1) {
                gUsRoomEntered = 2;
                gUsRoomCountdown = 1800;
                UsFront_59AD90(gUsGameHandle);
            } else if (gUsRoomEntered == 2) {
                gUsRoomEntered = 0;
#ifdef VERSION_F2_PAL
                UsLobby_SetServerMessage(12);
#else
                memset(gUsErrorMessage, 0, 0x300);
                strcpy(gUsErrorMessage, gUsNoStartMessage);
#endif
                _cnetEvent_JumpCallBack(11, 0);
            } else if (gUsRoomEntered == 3) {
                gUsRoomEntered = 1;
                gUsRoomCountdown = 1800;
            }
        }
    }
    __cnetSub_Run_BgProcess();
    return 1;
}
#endif

/* Who a notice is from. */
typedef struct UsSender {
    s32 unk0;
    s32 unk4;
    s32 handle;
} UsSender;

/* A player's names, as the host of a game sends them. */
typedef struct UsNoticeNames {
    u8 player;
    u8 unk1;
    char id[0x10];
    char name[0x10];
} UsNoticeNames;

/* A part of a player's data, as the host of a game sends it. */
typedef struct UsNoticeData {
    u8 player;
    u8 size;
    u16 offset;
    u8 bytes[1];
} UsNoticeData;

extern s8 D_006D8DB0;
extern char gUsKickedMessage[];                 /* 0x6219D0 */
extern char gUsHostLeftMessage[];               /* 0x621A10 */
void UsFront_59A720(int handle, char *name);
void UsFront_599B90(void);
void UsFront_59ACC0(int handle);
void UsFront_59A880(int handle);
void UsFront_59A8E0(int handle);
void UsFront_59ABE0(int handle, s32 *time);
void UsFront_59ADF0(int handle);

/* The library's notice of a message from another player of the game or the lobby; the byte at message + 8 says
   which. */
#ifdef VERSION_F2
/* File 2 has one function for each kind of notice. Each gets the sender's handle and the notice. */
void UsFront_5B4330(int handle, u8 *count);
int UsFront_5B3220(void);
extern u8 gUsMatchSize;                         /* SLUS_209.84 0x682605 */

/* 1: an invitation. */
void UsNotice_Invitation(s32 handle, u8 *p) {
    memset(gUsCnet.inviteFrom, 0, 0x310);
    UsFront_59A720(handle, gUsCnet.inviteFrom);
    memcpy(gUsCnet.inviteText, p + 4, 0x300);
    gUsGameHandle = handle;
    CnetSys_w.rcat = 0x10;
    CnetSys_w.rres = 0;
    _cnet_Return_CallBack(12);
}

/* 2: a player wants to join the match. */
void UsNotice_JoinMatch(s32 handle, u8 *p) {
    int k;
    u8 n;
    u16 players;
    int i;
    int found;
    s32 count;
    s32 told;
    s32 seat;

    k = (u16)UsLobby_GetPlace(2) - 1;
    n = CnetSys_w.room[k].ma;
    found = 0;
    for (i = 0; i < 4; i++) {
        if (US_SEATS[i].handle == handle) {
            found = 1;
        }
    }
    if (!found) {
        for (i = 0; i < 4; i++) {
            if (US_SEATS[i].handle == 0) {
                gUsSeats[i].handle = handle;
                n++;
                if (n > 4) {
                    n = 4;
                }
                break;
            }
        }
    }
    CnetSys_w.last_id = k + 1;
    players = n;
    CnetSys_w.room[k].ma = players;
    *(u8 *)&count = n;
    UsFront_5B4330(handle, (u8 *)&count);
    CnetSys_w.rres = 0;
    CnetSys_w.rcat = 0x10;
    _cnet_Return_CallBack(0x21);
    *(u8 *)&told = n;
    for (i = 0; i < 4; i++) {
        seat = US_SEATS[i].handle;
        if (seat != 0 && seat != handle) {
            UsFront_5B43B0(seat, (u8 *)&told);
        }
    }
    if (gUsInGame & (UsFront_5B3220() == 1)) {
        if (players >= gUsMatchSize) {
            _cnetEvent_JumpCallBack(1, 0);
        }
    }
}

/* 12: the answer to joining the match, with the number of players in it. */
void UsNotice_MatchAnswer(s32 handle, u8 *p) {
    int k = (u16)UsLobby_GetPlace(2) - 1;

    CnetSys_w.last_id = k + 1;
    CnetSys_w.room[k].ma = p[4];
    CnetSys_w.rres = 0;
    UsLobby_ReportResult((int)gUsMatchDone);
    CnetSys_w.rres = 0;
    CnetSys_w.rcat = 0x10;
    _cnet_Return_CallBack(0x21);
}

/* 17: the number of players in the match has changed. */
void UsNotice_MatchCount(s32 handle, u8 *p) {
    int k = (u16)UsLobby_GetPlace(2) - 1;

    CnetSys_w.last_id = k + 1;
    CnetSys_w.room[k].ma = p[4];
    CnetSys_w.rcat = 0x10;
    CnetSys_w.rres = 0;
    _cnet_Return_CallBack(0x21);
}

/* 3: the host starts the game. */
void UsNotice_Start(s32 handle, u8 *p) {
    if (gUsGameState == 1) {
        gUsRoomEntered = 0;
        gUsGameReady = 0;
        memset(&US(u8, 0x2EBDC), 0, 0x654);
        if (D_006D8DB0 == 4 || D_006D8DB0 == 14) {
            UsFront_59A880(handle);
            _cnetEvent_JumpCallBack(1, 0);
        } else {
            UsFront_59A8E0(handle);
        }
    }
}

/* 4: a player has loaded the first part. */
void UsNotice_Loaded1(s32 handle, u8 *p) {
    s32 code;
    int i;

    for (i = 0; i < 4; i++) {
        UsFront_59A7A0((int)gUsCnet.gameMembers[i].id, &code);
        if (code == handle) {
            gUsCnet.loaded[i] = 1;
            break;
        }
    }
}

/* 16: a player has loaded the second part. */
void UsNotice_Loaded2(s32 handle, u8 *p) {
    s32 code;
    int i;

    for (i = 0; i < 4; i++) {
        UsFront_59A7A0((int)gUsCnet.gameMembers[i].id, &code);
        if (code == handle) {
            gUsCnet.loaded[i] = 2;
            break;
        }
    }
}

/* 5: what the host is loading. */
void UsNotice_Loading(s32 handle, u8 *p) {
    if (gUsGameState != 0) {
        gUsCnet.loadKind = p[5];
        gUsCnet.loadStep = p[4];
    }
}

/* 6: a player's names. */
void UsNotice_Names(s32 handle, u8 *p) {
    if (gUsGameState != 0) {
        UsNoticeNames *names = (UsNoticeNames *)(p + 4);

        strncpy(gUsCnet.players[names->player].id, names->id, 0x10);
        strncpy(gUsCnet.players[names->player].name, names->name, 0x10);
    }
}

/* 7: a part of a player's data. */
void UsNotice_Data(s32 handle, u8 *p) {
    if (gUsGameState != 0) {
        UsNoticeData *data = (UsNoticeData *)(p + 4);

        memcpy(&gUsCnet.players[data->player].data[data->offset], data->bytes, data->size);
    }
}

/* 8 */
void UsNotice_Ready(s32 handle, u8 *p) {
    gUsGameReady = 1;
}

/* 10: a player asks for the time left. */
void UsNotice_AskTime(s32 handle, u8 *p) {
    s32 time;

    time = gUsGameTime;
    UsFront_59ABE0(handle, &time);
}

/* 11: the time left. */
void UsNotice_Time(s32 handle, u8 *p) {
    US(u16, 0x2EBCC) = *(u32 *)(p + 4) / 30;
    CnetSys_w.rres = 0;
    UsLobby_ReportResult((int)gUsTimeDone);
}

void UsLobby_SetServerMessage(int which);

/* 9: the host has put the player out. */
void UsNotice_Kicked(s32 handle, u8 *p) {
    if (gUsGameState == 1) {
        memset(gUsErrorMessage, 0, 0x300);
#ifdef VERSION_F2_PAL
        UsLobby_SetServerMessage(12);
#else
        strcpy(gUsErrorMessage, gUsKickedMessage);
#endif
        _cnetEvent_JumpCallBack(7, 0);
    }
}

/* 13: the host has left. */
void UsNotice_HostLeft(s32 handle, u8 *p) {
    if (gUsGameState != 0) {
        memset(gUsErrorMessage, 0, 0x300);
#ifdef VERSION_F2_PAL
        UsLobby_SetServerMessage(6);
#else
        strcpy(gUsErrorMessage, gUsHostLeftMessage);
#endif
        _cnetEvent_JumpCallBack(11, 0);
    }
}

/* 14 */
void UsNotice_14(s32 handle, u8 *p) {
    UsFront_59ADF0(handle);
}

/* 15 */
void UsNotice_15(s32 handle, u8 *p) {
    gUsRoomEntered = 3;
}

/* A notice from another player of the game: its kind picks the function. */
void UsLobby_OnGameNotice(UsSender *from, u8 *message) {
    u8 *p;

    US_ANSWERED();
    p = message + 8;
    switch (p[0]) {
    case 1:
        UsNotice_Invitation(from->handle, p);
        break;
    case 2:
        UsNotice_JoinMatch(from->handle, p);
        break;
    case 3:
        UsNotice_Start(from->handle, p);
        break;
    case 4:
        UsNotice_Loaded1(from->handle, p);
        break;
    case 16:
        UsNotice_Loaded2(from->handle, p);
        break;
    case 5:
        UsNotice_Loading(from->handle, p);
        break;
    case 6:
        UsNotice_Names(from->handle, p);
        break;
    case 7:
        UsNotice_Data(from->handle, p);
        break;
    case 8:
        UsNotice_Ready(from->handle, p);
        break;
    case 10:
        UsNotice_AskTime(from->handle, p);
        break;
    case 11:
        UsNotice_Time(from->handle, p);
        break;
    case 12:
        UsNotice_MatchAnswer(from->handle, p);
        break;
    case 9:
        UsNotice_Kicked(from->handle, p);
        break;
    case 13:
        UsNotice_HostLeft(from->handle, p);
        break;
    case 14:
        UsNotice_14(from->handle, p);
        break;
    case 15:
        UsNotice_15(from->handle, p);
        break;
    case 17:
        UsNotice_MatchCount(from->handle, p);
        break;
    }
}
#else
void UsLobby_OnGameNotice(UsSender *from, u8 *message) {
    s32 code;
    s32 time;
    u8 *p;
    int n;
    u8 room;
    int i;
    UsNoticeNames *names;
    UsNoticeData *data;

    US_ANSWERED();
    code = message[4];
    p = message + 8;
    switch (p[0]) {
    case 1:     /* an invitation */
        memset(gUsCnet.inviteFrom, 0, 0x310);
        UsFront_59A720(from->handle, gUsCnet.inviteFrom);
        memcpy(gUsCnet.inviteText, p + 4, 0x300);
        gUsGameHandle = from->handle;
        CnetSys_w.rcat = 0x10;
        CnetSys_w.rres = 0;
        _cnetEvent_JumpCallBack(12, 0);
        break;
    case 2:     /* a player wants to join the match */
        room = US(u8, 0x3BDC);
        n = CnetSys_w.room[room - 1].ma + 1;
        if (n > 4) {
            n = 4;
        }
        CnetSys_w.last_id = room;
        CnetSys_w.room[gUsCnet.roomNumber - 1].ma = n;
        if (UsFront_599BA0() == 0 && n >= 4) {
            UsFront_599B90();
        }
        UsFront_59ACC0(from->handle);
        CnetSys_w.rres = 0;
        CnetSys_w.rcat = 0x10;
        _cnet_Return_CallBack(0x21);
        break;
    case 3:     /* the host starts the game */
        if (gUsGameState == 1) {
            gUsRoomEntered = 0;
            gUsGameReady = 0;
            memset(&US(u8, 0x2EBDC), 0, 0x654);
            if (gUsSkipWorldLeave == 0) {
                if (D_006D8DB0 == 11 || D_006D8DB0 == 13) {
                    UsFront_59A880(from->handle);
                    _cnetEvent_JumpCallBack(1, 0);
                } else {
                    UsFront_59A8E0(from->handle);
                }
            } else {
                if (D_006D8DB0 != 4) {
                    UsFront_59A8E0(from->handle);
                } else {
                    UsFront_59A880(from->handle);
                    _cnetEvent_JumpCallBack(1, 0);
                }
            }
        }
        break;
    case 4:     /* a player has loaded the first part */
        for (i = 0; i < 4; i++) {
            UsFront_59A7A0((int)gUsCnet.gameMembers[i].id, &code);
            if (code == from->handle) {
                gUsCnet.loaded[i] = 1;
            }
        }
        break;
    case 16:    /* a player has loaded the second part */
        for (i = 0; i < 4; i++) {
            UsFront_59A7A0((int)gUsCnet.gameMembers[i].id, &code);
            if (code == from->handle) {
                gUsCnet.loaded[i] = 2;
            }
        }
        break;
    case 5:     /* what the host is loading */
        if (gUsGameState != 0) {
            gUsCnet.loadKind = p[5];
            gUsCnet.loadStep = p[4];
        }
        break;
    case 6:     /* a player's names */
        if (gUsGameState != 0) {
            names = (UsNoticeNames *)(p + 4);
            strncpy(gUsCnet.players[names->player].id, names->id, 0x10);
            strncpy(gUsCnet.players[names->player].name, names->name, 0x10);
        }
        break;
    case 7:     /* a part of a player's data */
        if (gUsGameState != 0) {
            data = (UsNoticeData *)(p + 4);
            memcpy(&gUsCnet.players[data->player].data[data->offset], data->bytes, data->size);
        }
        break;
    case 8:
        gUsGameReady = 1;
        break;
    case 10:    /* a player asks for the time left */
        time = gUsGameTime;
        UsFront_59ABE0(from->handle, &time);
        break;
    case 11:    /* the time left */
        US(u16, 0x2EBCC) = *(u32 *)(p + 4) / 30;
        CnetSys_w.rres = 0;
        UsLobby_ReportResult((int)gUsTimeDone);
        break;
    case 12:    /* the answer to joining the match */
        CnetSys_w.rres = 0;
        UsLobby_ReportResult((int)gUsMatchDone);
        break;
    case 9:     /* the host has put the player out */
        if (gUsGameState == 1) {
            memset(gUsErrorMessage, 0, 0x300);
            strcpy(gUsErrorMessage, gUsKickedMessage);
            _cnetEvent_JumpCallBack(7, 0);
        }
        break;
    case 13:    /* the host has left */
        if (gUsGameState != 0) {
            memset(gUsErrorMessage, 0, 0x300);
            strcpy(gUsErrorMessage, gUsHostLeftMessage);
            _cnetEvent_JumpCallBack(11, 0);
        }
        break;
    case 14:
        UsFront_59ADF0(from->handle);
        break;
    case 15:
        gUsRoomEntered = 3;
        break;
    }
}
#endif

/* Sets the handlers and makes the library's request that ends the login. */
void UsLobby_FinishLogin(void) {
    UsLobby_SetHandlers();
    Snap_RequestUserData(US(s32, 0x35500), 0xF7E00001, UsLobby_OnLoginReady);
}

/* Leaves the world, then finishes the login. */
void UsLobby_LeaveWorldThenLogin(void) {
    Snap_LeaveWorld(US(s32, 0x35500), UsLobby_FinishLogin);
}

int UsLobby_Unused584A30(void) {
    return 0;
}

extern CNET_B1004 gUsTopInfo;                   /* 0x8A54D0 the top information the US service shows */
/* The login buffer. On this disc it is 0x1A0 bytes after where the header's CnetSys_w.loginbuf puts it. */
extern u8 gUsLoginBuf[];                        /* 0x673B7C */
#define US_LOGINBUF gUsLoginBuf

/* Reads the top information; cb is the callback. The US service has it already, so this copies it and reports
   success at once. The original clears the buffers twice. Returns 0, or -1 when no request slot is free.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server/cnlbsf.c. */
int cnLBS_Read_TopInformation(cb)
int cb; {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    CnetSys_w.xff0 = 0;
    CnetSys_w.xff4 = 0x1000;
    CnetSys_w.xff8 = US_LOGINBUF;
    memset(&CnetSys_w.topinfo, 0, sizeof(CnetSys_w.topinfo));
    memset(US_LOGINBUF, 0, 0x2000);
    CnetSys_w.xff0 = 0;
    CnetSys_w.xff4 = 0x1000;
    CnetSys_w.xff8 = US_LOGINBUF;
    memset(&CnetSys_w.topinfo, 0, sizeof(CnetSys_w.topinfo));
    memset(US_LOGINBUF, 0, 0x2000);
    if (slot != -1) {
        CnetSys_w.rres = 0;
        CnetSys_w.topinfo = gUsTopInfo;
        UsLobby_ReportResult(cb);
        return 0;
    }
    return -1;
}

/* The player's settings for the US service, 0x9C bytes. */
typedef struct UsSettings {
    s32 words[0x27];
} UsSettings;

/* Keeps the player's settings. */
void UsLobby_SetSettings(UsSettings *settings) {
    US(UsSettings, 0x1670) = *settings;
}

/* Asks for n entries of the player's record by their numbers; cb is the callback. The US service has no record:
   this notes the numbers (one at most), clears the record and reports success at once. Returns 0, or -1 while burst
   job 8 is running.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server. */
int cnLBS_Read_PersonalRecord(u8 n, u8 *numbers, void (*cb)()) {
    CNET_BURST *b = &CnetSys_w.burst[8];
    CNET_RES res;
    int i;

    if (CnetSys_w.burst[8].state == 0) {
        memset(gUsCnet.recordNumbers, 0, 1);
        memset(gUsCnet.record, 0, 0x154);
        if (n > 1) {
            n = 1;
        }
        gUsCnet.recordCount = n;
        gUsCnet.record[0] = n;
        for (i = 0; i < n; i++) {
            gUsCnet.recordNumbers[i] = numbers[i];
        }
        CnetSys_w.burst[8].cb = cb;
        res.val = 0;
        b->state = 0;
        b->x21 = 0;
        b->cb(&res, &res);
        return 0;
    }
    return -1;
}

/* The US service has no record to copy.
   The Japanese counterpart is in src/online/lobby/talking_to_the_server/lobby_record.c. */
int LobbyRecord_CopyPersonal(void) {
    return 0;
}

#ifdef VERSION_F2
extern s32 gUsRoomKinds[];                      /* 0x626E00 */
void UsLobby_OnGameList();

/* File 2's burst job 4: asks the library for the plaza's games that belong to the lobby the player is in, which
   are its rooms; UsLobby_OnGameList takes the answer. */
void __cnet_bgProg_ReadRoomAllocation(void) {
    CNET_BURST *b = &CnetSys_w.burst[4];
    UsListFilter filter;
    CNET_RES res;
    int j;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            US(u8, 0x35540) = 0;
            US(s32, 0x35548) = 0;
            F2W(u8, 0x34962) = 0;
            US(u16, 0x12E6) = 0;
            US(u16, 0x3BCE) = 0;
            memset(UsSys.games, 0, 0x438);
            memset(CnetSys_w.room, 0, 0x25F8);
            for (j = 0; j < 30; j++) {
                US_ROOM.room[j].id = j + 1;
                US_ROOM.room[j].status = 1;
            }
            memset(&filter, 0, 0x3C);
            filter.term[0].tag = 0x4C4F4944;
            filter.term[0].kind = 1;
            filter.term[0].value = (s32)&US_ROOM.worlds.from1.rest[(u16)UsLobby_GetPlace(0) - 1];
            filter.term[1].tag = 0x53544154;
            filter.term[1].kind = 0x21;
            filter.term[1].value = (s32)&gUsLobbyKinds[((u16)UsLobby_GetPlace(1) - 1) * 2];
            gUsGameCount = 0;
            filter.term[2].tag = 0x53544154;
            filter.term[2].kind = 0x21;
            filter.term[2].value = (s32)gUsRoomKinds;
            UsLobby_SetPair(Snap_RequestFilteredGameList(US(s32, 0x35500), &filter, 30, UsLobby_OnWaiterB),
                            UsLobby_OnGameList, (void **)&gUsWaitersB[2]);
            break;
        case 1:
            if (b->res == 1) {
                b->x21 = 2;
            } else if (b->res == 2) {
                b->x21 = 3;
            }
            break;
        case 2:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 3:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}
#else
/* Burst job 4: asks the library for the list of rooms in the lobby the player is in, and reports the result. The
   Japanese job asks the server about each room in turn.
   The Japanese counterpart is __cnet_bgProg_ReadRoomAllocation in
   src/online/lobby/talking_to_the_server/cnlbs.c. */
void __cnet_bgProg_ReadRoomAllocation(void) {
    CNET_BURST *b = &CnetSys_w.burst[4];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0: {
            int i;
            int j;
            int m;
            b->x21++;
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            m = b->val;
            b->cnt = 0;
            for (i = 0; i < 32; i++) {
                if (m & 1) {
                    b->cnt++;
                }
                m >>= 1;
            }
            US(u8, 0x35540) = 0;
            US(s32, 0x35548) = 0;
            US(u8, 0x35542) = 0;
            US(u16, 0x12E6) = 0;
            US(u16, 0x3BCE) = 0;
            memset(UsSys.games, 0, 0x438);
            memset(CnetSys_w.room, 0, 0x618);
            for (j = 0; j < 30; j++) {
                CnetSys_w.room[j].id = j + 1;
                CnetSys_w.room[j].status = 1;
            }
            gUsGameCount = 0;
            Snap_RequestGameList(US(s32, 0x35500), US_WORLD_IDS[US(u8, 0x3BDB)].id, UsLobby_OnGameList);
            break;
        }
        case 1:
            if (b->res == 1) {
                b->x21 = 5;
            } else if (b->res == 2) {
                b->x21 = 6;
            }
            break;
        case 2:
        case 3:
        case 4:
            break;
        case 5:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        case 6:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}
#endif
