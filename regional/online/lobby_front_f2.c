/* US AND PAL FILE 2 ONLY | online > the lobby screens' additions */
/* NETWK.BIN of the US and PAL releases of File 2: functions of the lobby screens that the Japanese game does not
 * have. The functions here are verified by tools/region_only.py against the addresses in config/regional/. */
#include "common.h"

/* The part of the front work (gNetFront) that asks the server for a list again at intervals. */
typedef struct FrontRefresh {
    u8 unk0[0x1464];
    s16 period[2];      /* 0x1464: frames between two requests, by kind */
    s16 timer;          /* 0x1468 */
    s8 due;             /* 0x146A: the timer ran out; ListRefresh_Take clears it */
    s8 on;              /* 0x146B */
    s32 kind;           /* 0x146C */
} FrontRefresh;

/* The PAL disc shortens the wait when the game runs at 50 frames a second. */
#ifdef VERSION_F2_PAL
extern u8 gPalVideoMode;        /* 1: 50 Hz */
extern const f32 gListRefreshScale50;   /* 0.84, in the module's constants */
#define LIST_REFRESH_FOR_50HZ(w) \
    if (gPalVideoMode == 1) { \
        (w)->timer = gListRefreshScale50 * (w)->timer; \
    }
#else
#define LIST_REFRESH_FOR_50HZ(w)
#endif

extern u8 D_006D8DB0[];         /* the front work (gNetFront) */
extern u8 *gScreenWorkMem;
int memset();

typedef struct FrontTexts {
    u8 unk0[0x8F0];
    u8 *text[3];        /* 0x8F0: the three long texts, in the screen work memory */
} FrontTexts;

int UsFront_5B5310(void);
int UsFront_5B54C0(void);

/* Counts the refresh timer down by a frame; when it runs out, marks a refresh as due and starts it again. */
void ListRefresh_Tick(FrontRefresh *w) {
    if (w->on != 0) {
        w->timer--;
        if (w->timer < 0) {
            w->timer = w->period[w->kind];
            LIST_REFRESH_FOR_50HZ(w);
            w->due = 1;
        }
    }
}

/* Starts the refresh timer with the period of a kind. */
void ListRefresh_Start(FrontRefresh *w, s32 kind) {
    w->timer = w->period[kind];
    LIST_REFRESH_FOR_50HZ(w);
    w->kind = kind;
    w->due = 0;
    w->on = 1;
}

/* Stops the refresh timer. */
void ListRefresh_Stop(FrontRefresh *w) {
    w->on = 0;
}

/* When a refresh is due, sends the request: the first one for which 0, the second one otherwise. */
void ListRefresh_Take(FrontRefresh *w, s32 which) {
    if (w->due != 0) {
        w->due = 0;
        if (which == 0) {
            UsFront_5B5310();
        } else {
            UsFront_5B54C0();
        }
    }
}

/* Clears the 0x8000 bytes at the start of the screen work memory and points the front work's three text pointers
   into it, 0x177C bytes apart and each on a 64-byte boundary. The US and PAL discs keep the server's long texts
   there; the Japanese disc holds them inside the front work. */
void FrontTexts_Setup(void) {
    u8 *p;
    s32 i;

    memset(gScreenWorkMem, 0, 0x8000);
    p = gScreenWorkMem;
    for (i = 0; i < 3; i++) {
        ((FrontTexts *)D_006D8DB0)->text[i] = p;
        p = (u8 *)((u32)(p + 0x177C) + 0x3F & ~0x3F);
    }
}

#include "capcom/lbnet_proto.h"
#include "netwk_cnfwork.h"
#include "netwk_ver.h"
#include "options.h"

void *memcpy(void *, const void *, unsigned int);
char *strcat(char *, const char *);
int strncmp(const char *, const char *, unsigned int);

extern s8 gNetCommonStep[];
extern NetCommonWork net_common_w;

void us_func_609C80(void) {
    gNetCommonStep[0] = 0x63;
}

void us_5F78D0(void) {
    net_common_w.parts |= 0x08000000;
}

/* Burst jobs 2 and 3 starters (plaza and lobby allocation). */
void __cnet_bgProg_ReadPlazaAllocation(int);
void __cnet_bgProg_ReadLobbyAllocation(int);

int cnLBS_Read_PlazaAllocation(int unused, int mask, void (*cb)()) {
    if (CnetSys_w.burst[2].state == 0) {
        CnetSys_w.burst[2].cb = cb;
        CnetSys_w.burst[2].val = mask & 0xF;
        CnetSys_w.burst[2].state = 1;
        CnetSys_w.burst[2].run = __cnet_bgProg_ReadPlazaAllocation;
        CnetSys_w.burst[2].x21 = 0;
        return 0;
    }
    return -1;
}

int cnLBS_Read_LobbyAllocation(int unused, int mask, void (*cb)()) {
    if (CnetSys_w.burst[3].state == 0) {
        CnetSys_w.burst[3].cb = cb;
        CnetSys_w.burst[3].val = mask & 0xF;
        CnetSys_w.burst[3].state = 1;
        CnetSys_w.burst[3].run = __cnet_bgProg_ReadLobbyAllocation;
        CnetSys_w.burst[3].x21 = 0;
        return 0;
    }
    return -1;
}

typedef struct UsNet {
    s32 connection;
    u8 unk4[0x4C];
} UsNet;
extern UsNet gUsNet;

typedef struct UsPlace {
    char name[0x10];
    s32 players;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 id;
} UsPlace;

typedef struct UsResult {
    u8 status;
    u8 more;
    u16 left;
    s32 unk4;
    s32 unk8;
    s32 number;
} UsResult;

typedef struct UsGamePropNotice {
    s32 id;
    s32 tag;
    s32 value;
} UsGamePropNotice;

typedef struct UsFind {
    char name[0x10];
    u8 unk10[0x14];
    s32 found;
    s32 world;
    s32 game;
    s32 unk30;
    UsPlace foundWorld;
    char foundGameName[0x10];
    u8 unk68[0x14];
    s32 foundGameFlags;
} UsFind;
extern UsFind gUsFind;

typedef struct UsMemberRec {
    char id[0x10];
    char name[0x14];
    u8 info[0xF0];
} UsMemberRec;

typedef struct UsCnetSysF2 {
    u8 unk0[0x3451C];
    UsPlace games[30];
} UsCnetSysF2;

#define US(T, off) (*(T *)((u8 *)&CnetSys_w + (off)))
#define US_GAMES ((*(UsCnetSysF2 *)&CnetSys_w).games)

typedef struct UsRoomM1 {
    u8 unk0[8];
    u16 id;
    u8 unkA[0x12];
    s8 status;
    u8 unk1D[0x144 - 0x1D];
} UsRoomM1;

extern UsPlace gUsGames[30];
extern UsRoomM1 gUsRoomsM1[31];
extern u8 gUsJoinedMembers[0x450];
extern u8 gUsLoadKind;
extern u8 gUsAnnexOutCount;
extern UsMemberRec gUsAnnexOut[4];
extern UsMemberRec gUsAnnexExtra[4];
extern u8 gUsPacket683840[];

typedef struct AppPlayerLimit {
    u8 unk0[0x12A];
    u16 limit;
} AppPlayerLimit;

typedef struct AppPlayerEntry {
    char *name;
    u8 unk4[0x25C];
} AppPlayerEntry;

typedef struct AppPlayersSlot {
    AppPlayerLimit *info;
    u8 unk4[0x25C];
} AppPlayersSlot;

typedef struct AppPlayersGlobal {
    u8 unk0[0x180];
    AppPlayersSlot entries[16];
} AppPlayersGlobal;

extern AppPlayerEntry gAppPlayerLists[];
extern AppPlayersGlobal gAppPlayers;
extern u16 gUsPlayerLimitKind;
extern char gUsWorldNameBuf[0x10];
extern const char gUsSuffixA[];
extern const char gUsSuffixB[];

void _cnetEvent_JumpCallBack(int id, int arg);
void _cnet_Return_CallBack(int kind);
int __cnetSub_Set_BgProcess(int a, int b, void (*cb)());
int Snap_SendMessage25(int conn, char *name, int len, int flag, void (*cb)());
int Snap_SendTo(int conn, int flags, void *data, int size, int unk, int target);
int Snap_RequestWorldList(int conn, void *filter, int max, void (*cb)());
void UsLobby_OnWaiterA(void);
void UsLobby_SetPair(int cmd, void (*cb)(), void *pair);
extern u8 gUsWaitersA[];
void UsFront_5B53D0(void);
void us_5B5500(int);
void us_599BE0(UsPlace *place, u16 idx);
u16 SetSendCommand(void *, int);
void SetSendStringData2(void *, char *, int);
void SetSendCommandLen(void *);
void Write_Socket(void *);

int UsFront_5B3220(void) {
    u8 p = US(u8, 0x3C7F);

    if (p == 1) {
        return 0;
    }
    if (p >= 2) {
        return 1;
    }
    return -1;
}

char *UsFront_5B3260(void) {
    char *src = gAppPlayerLists[gUsPlayerLimitKind].name;

    memset(gUsWorldNameBuf, 0, 0x10);
    strcpy(gUsWorldNameBuf, src);
    strcat(gUsWorldNameBuf, gUsSuffixA);
    return gUsWorldNameBuf;
}

char *UsFront_5B32F0(void) {
    char *src = gAppPlayerLists[gUsPlayerLimitKind].name;

    memset(gUsWorldNameBuf, 0, 0x10);
    strcpy(gUsWorldNameBuf, src);
    strcat(gUsWorldNameBuf, gUsSuffixB);
    return gUsWorldNameBuf;
}

void UsFront_5B33C0(u32 handle, char *name) {
    name[0] = ((handle >> 28) & 0xF) + '0';
    name[1] = ((handle >> 24) & 0xF) + '0';
    name[2] = ((handle >> 20) & 0xF) + '0';
    name[3] = ((handle >> 16) & 0xF) + '0';
    name[4] = ((handle >> 12) & 0xF) + '0';
    name[5] = ((handle >> 8) & 0xF) + '0';
    name[6] = ((handle >> 4) & 0xF) + '0';
    name[7] = (handle & 0xF) + '0';
}

void UsFront_59A7A0(char *id, s32 *target) {
    s32 val;

    val = (id[0] - '0') << 28;
    val |= (id[1] - '0') << 24;
    val |= (id[2] - '0') << 20;
    val |= (id[3] - '0') << 16;
    val |= (id[4] - '0') << 12;
    val |= (id[5] - '0') << 8;
    val |= (id[6] - '0') << 4;
    val |= id[7] - '0';
    *target = val;
}

void us_599DD0(u16 roomNo) {
    int r = roomNo;
    int idx = r - 1;

    memset(&US_GAMES[idx], 0, 0x24);
    memset(&CnetSys_w.room[idx], 0, 0x144);
    gUsRoomsM1[r].status = 1;
    gUsRoomsM1[r].id = roomNo;
}

void us_599EA0(u16 roomNo) {
    CnetSys_w.rres = 0;
    CnetSys_w.last_id = roomNo;
    CnetSys_w.rcat = 0x10;
    _cnetEvent_JumpCallBack(0x18, 0);
    _cnetEvent_JumpCallBack(0x19, 0);
    _cnetEvent_JumpCallBack(0x1A, 0);
    _cnetEvent_JumpCallBack(0x29, 0);
    _cnetEvent_JumpCallBack(0x1D, 0);
    _cnetEvent_JumpCallBack(0x1E, 0);
}

void UsFront_599F20(UsResult *res, UsPlace *place) {
    int i;

    if (res->status == 0 && (place->unk18 & 0x80000)) {
        for (i = 0; i < 30; i++) {
            if (US_GAMES[i].id == place->id) {
                if (!(place->unk18 & 0x40000000)) {
                    us_599BE0(place, i);
                    us_599EA0(i + 1);
                }
                goto done;
            }
        }
        for (i = 0; i < 30; i++) {
            if (US_GAMES[i].id == 0) {
                gUsGames[i].id = place->id;
                us_599BE0(place, i);
                us_599EA0(i + 1);
                break;
            }
        }
    }
done:;
}

void UsFront_59A040(UsResult *res, s32 *gameId) {
    int i;

    if (res->status == 0) {
        for (i = 0; i < 30; i++) {
            if (US_GAMES[i].id == *gameId) {
                us_599DD0(i + 1);
                us_599EA0(i + 1);
                return;
            }
        }
    }
}

void UsFront_59A0D0(UsResult *res, UsGamePropNotice *n) {
    int i;

    if (res->status == 0) {
        for (i = 0; i < 30; i++) {
            if (US_GAMES[i].id == n->id && n->tag == 0x53544154) {
                gUsGames[i].unk18 = n->value;
                CnetSys_w.room[i].prop = (u32)n->value >> 1;
                CnetSys_w.rcat = 0x10;
                CnetSys_w.last_id = i + 1;
                CnetSys_w.rres = 0;
                _cnetEvent_JumpCallBack(0x29, 0);
                return;
            }
        }
    }
}

int __cnet_SendReq_SearchUser(char *name) {
    int seq = (u16)SetSendCommand(gUsPacket683840, 0xE0);

    SetSendStringData2(gUsPacket683840, name, 6);
    SetSendCommandLen(gUsPacket683840);
    Write_Socket(gUsPacket683840);
    return seq;
}

void us_59A580(UsResult *res, int *data) {
    int *p;

    if (res->status == 0) {
        p = data + 3;
        CnetSys_w.rres = 0;
        if (data[1] == 0) {
            gUsFind.found = 0;
            gUsFind.world = 0;
            gUsFind.game = 0;
        } else {
            gUsFind.found = p[4];
            gUsFind.world = p[5];
            gUsFind.game = p[6];
        }
    } else if (res->status == 0x27) {
        CnetSys_w.rres = -1;
    }
    CnetSys_w.rseq = res->number;
    CnetSys_w.rcat = 2;
    CnetSys_w.rcmd = __cnet_SendReq_SearchUser(0);
    _cnet_Return_CallBack(0);
}

int UsFront_FindPlayer(char *name, void (*cb)()) {
    char buf[0x10];
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);
    int seq;
    int len;

    if (slot != -1) {
        seq = __cnet_SendReq_SearchUser(name);
        CnetSys_w.bg[slot].rcmd = seq;
        memset(buf, 0, 0x10);
        strcpy(buf, name);
        len = SHOWN_LENGTH(name);
        if (len < 15) {
            buf[len] = '-';
            len++;
        }
        CnetSys_w.bg[slot].cmd = Snap_SendMessage25(gUsNet.connection, buf, len, 1, us_59A580);
        return slot;
    }
    return -1;
}

void us_59A820(int handle) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 3;
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 4, 1, handle);
}

void UsFront_59A880(int handle) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 4;
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 0x304, 1, handle);
}

void UsFront_59A8E0(int handle) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 0x10;
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 0x304, 1, handle);
}

void us_59A940(int handle) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 9;
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 4, 1, handle);
}

void us_59A9A0(int handle, void *data) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 5;
    memcpy(pkt + 4, data, 2);
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 6, 1, handle);
}

void us_59AA20(int handle, void *data) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 6;
    memcpy(pkt + 4, data, 0x22);
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 0x26, 1, handle);
}

void us_59AAA0(int handle, void *data) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 7;
    memcpy(pkt + 4, data, 0x36);
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 0x3A, 1, handle);
}

void us_59AB20(int handle) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 8;
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 4, 1, handle);
}

void UsFront_AskTimeLeft(int handle) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 0xA;
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 4, 1, handle);
}

void UsFront_59ABE0(int handle, s32 *time) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 0xB;
    memcpy(pkt + 4, time, 4);
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 8, 1, handle);
}

void UsFront_AskMatchEntry(int handle) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 2;
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 4, 1, handle);
}

void UsFront_5B4330(int handle, u8 *count) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 0xC;
    memcpy(pkt + 4, count, 4);
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 8, 1, handle);
}

void UsFront_5B43B0(int handle, u8 *count) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 0x11;
    memcpy(pkt + 4, count, 4);
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 8, 1, handle);
}

void UsFront_5B4430(int handle) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 0xE;
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 4, 1, handle);
}

void UsFront_59ADF0(int handle) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 0xF;
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 4, 1, handle);
}

typedef struct UsAnnexArg {
    char *ids[4];
    char *names[4];
    void *infos[4];
} UsAnnexArg;

typedef struct UsCnetAnnexF2 {
    u8 unk0[0x34965];
    u8 active[8];
    UsMemberRec joined[4];
    UsMemberRec src[4];
} UsCnetAnnexF2;
#define US_ANNEX_F2 (*(UsCnetAnnexF2 *)&CnetSys_w)
void us_59B140(int);

int us_59AE50(UsAnnexArg arg, void (*cb)()) {
    int i;

    if (CnetSys_w.burst[13].state == 0) {
        memset(gUsJoinedMembers, 0, 0x450);
        for (i = 0; i < 4; i++) {
            memcpy(US_ANNEX_F2.joined[i].id, arg.ids[i], 0x10);
            memcpy(US_ANNEX_F2.joined[i].name, arg.names[i], 0x10);
            memcpy(US_ANNEX_F2.joined[i].info, arg.infos[i], 0xF0);
        }
        CnetSys_w.burst[13].cb = cb;
        CnetSys_w.burst[13].state = 1;
        CnetSys_w.burst[13].run = us_59B140;
        CnetSys_w.burst[13].x21 = 0;
        return 0;
    }
    return -1;
}

void us_59AF90(void) {
    CnetSys_w.burst[13].x21 = 4;
}

void us_59AFA0(void) {
    int i, j;

    memset(gUsAnnexExtra, 0, 0x450);
    memset(gUsAnnexOut, 0, 0x450);
    gUsAnnexOutCount = 0;
    for (j = 0, i = 0; i < gUsLoadKind; i++) {
        if (US_ANNEX_F2.active[i] == 1) {
            if (i > 0) {
                strncpy(gUsAnnexExtra[j].id, US_ANNEX_F2.src[i].id, 0x10);
            }
            strncpy(gUsAnnexOut[j].id, US_ANNEX_F2.src[i].id, 0x10);
            strncpy(gUsAnnexOut[j].name, US_ANNEX_F2.src[i].name, 0x10);
            memcpy(gUsAnnexOut[j].info, US_ANNEX_F2.src[i].info, 0xF0);
            j++;
            gUsAnnexOutCount++;
        }
    }
}

void us_59BA40(int);

int UsFront_59BA00(void (*cb)()) {
    CnetSys_w.burst[14].cb = cb;
    CnetSys_w.burst[14].x21 = 0;
    CnetSys_w.burst[14].state = 1;
    CnetSys_w.burst[14].run = us_59BA40;
    return 0;
}

typedef struct UsAppRecord {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    char *name;
    u8 unk8;
    u8 unk9;
    u8 padA[2];
    s32 unkC;
    s32 unk10;
    struct {
        char *name;
        u8 unk4;
        u8 unk5;
        u8 pad6[2];
    } players[3];
    s32 values[8];
} UsAppRecord;

typedef struct UsResF2 {
    s8 val;
    u8 pad1[7];
    s32 us8;
    s32 padC;
} UsResF2;

extern UsAppRecord gUsAppRecord;
extern char gUsServerName[];
extern s32 gUsPingResultLost;
extern s32 gUsPingResultAnswers;
extern s32 gUsPingResultTotal;

int App_InitRecord(UsAppRecord *rec);
int App_Update(s32 *status);
int App_Exit(void);

void us_59BA40(int unused) {
    CNET_BURST *b = &CnetSys_w.burst[14];
    UsAppRecord *rec = &gUsAppRecord;
    u8 *src = (u8 *)&CnetSys_w + 0x1714;
    UsResF2 res;
    s32 status[6];
    int i;

    if (b->state != 0) {
        switch (b->x21) {
        case 0: {
            s32 vAns, vLost;
            b->x21++;
            memset(rec, 0, 0x4C);
            rec->unk0 = src[0];
            rec->unk1 = src[0x86];
            rec->unk2 = src[2];
            rec->unk9 = src[3];
            rec->unk8 = src[0];
            rec->unkC = *(s32 *)(src + 4);
            rec->unk10 = *(s32 *)(src + 8);
            rec->name = gUsServerName;
            for (i = 0; i < 3; i++) {
                rec->players[i].name = (char *)(src + i * 0x11 + 0x42);
                rec->players[i].unk4 = src[i + 0xC];
                rec->players[i].unk5 = src[i + 0xF];
            }
            vAns = gUsPingResultAnswers;
            vLost = gUsPingResultLost;
            rec->values[0] = gUsPingResultTotal;
            rec->values[1] = *(u16 *)(src + 0x8A);
            rec->values[2] = vAns;
            rec->values[3] = vLost;
            rec->values[4] = *(u16 *)(src + 0x90);
            rec->values[5] = *(u16 *)(src + 0x92);
            rec->values[6] = *(u16 *)(src + 0x94);
            rec->values[7] = *(u16 *)(src + 0x96);
            App_InitRecord(&gUsAppRecord);
            break;
        }
        case 1:
            App_Update(status);
            switch (status[0]) {
            case 3:
                App_Exit();
                b->x21++;
                break;
            case 4:
                App_Exit();
                res.val = -1;
                res.us8 = status[1];
                b->state = 0;
                b->x21 = 0;
                b->cb(&res, &res);
                break;
            }
            break;
        case 2:
            res.val = 0;
            res.us8 = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(&res, &res);
            break;
        }
    }
}

typedef struct UsWorldFilter {
    s32 tag0;
    s32 op0;
    char *val0;
    s32 tag1;
    s32 op1;
    char *val1;
    s32 pad[9];
} UsWorldFilter;

int UsFront_5B5310(void) {
    UsWorldFilter f;
    char a[0x10];
    char b[0x10];

    memset(&f, 0, 0x3C);
    strcpy(a, UsFront_5B3260());
    strcpy(b, UsFront_5B32F0());
    f.tag0 = 0x4E414D45;
    f.op0 = 0x44;
    f.val0 = a;
    f.tag1 = 0x4E414D45;
    f.op1 = 0x46;
    f.val1 = b;
    UsLobby_SetPair(Snap_RequestWorldList(gUsNet.connection, &f, 10, UsLobby_OnWaiterA), UsFront_5B53D0, gUsWaitersA + 8);
    return 0;
}

int UsFront_5B54C0(void) {
    CNET_BURST *b = &CnetSys_w.burst[18];

    if (b->state == 0) {
        b->state = 1;
        b->x21 = 0;
        ((u8 *)b)[0x21] = 0;
        b->cb = 0;
        b->run = us_5B5500;
        return 0;
    }
    return -1;
}

typedef struct UsBadWord {
    char text[15];
    s8 len;
} UsBadWord;

int us_5F81D0(UsBadWord *entry, char *out, int maxLen) {
    int chunks = 0;
    int total = entry->len;
    int rem;
    int i;

    if (total > maxLen) {
        return -1;
    }
    rem = total;
    while (entry[1].len == -1) {
        for (i = 0; i < 14; i++) {
            out[chunks * 14 + i] = entry->text[i];
        }
        chunks++;
        entry++;
        rem -= 14;
    }
    for (i = 0; i < rem; i++) {
        out[chunks * 14 + i] = entry->text[i];
    }
    out[i + chunks * 14] = 0;
    return total;
}

int us_5F8140(char *word, UsBadWord *list) {
    char buf[F2_REG(0x60, 0x60, 0x100)];
    int len = strlen(word);

    for (; list->text[0] != 0; list++) {
        int wlen = us_5F81D0(list, buf, len);
        if (wlen != -1 && strncmp(word, buf, wlen) == 0) {
            return 1;
        }
    }
    return 0;
}

typedef struct UsSoftKbdUsbF2 {
    u8 unk0[F2_REG(0x662, 0x662, 0x49E)];
    u8 usbNewKey;
} UsSoftKbdUsbF2;
extern UsSoftKbdUsbF2 *lpSKey;

void us_608710(u32 *flags) {
    u8 key = lpSKey->usbNewKey;

    if (key == 0x52) {
        *flags |= 1;
        return;
    }
    if (key == 0x51) {
        *flags |= 2;
        return;
    }
    if (key == 0x4F) {
        *flags |= 8;
        return;
    }
    if (key == 0x50) {
        *flags |= 4;
    }
    if (key == 0x28) {
        *flags |= 0x10;
    }
    if (key == 0x29) {
        *flags |= 0x200;
    }
}

#ifndef VERSION_F2_PAL
extern const char D_002193E8[];
extern UsBadWord gUsBadWords[];
void us_5F7CF0(char *str, int mode);

#define US_ISALNUM(c) ((D_002193E8 + 1)[(c)] & 7)
#define US_ISLOWER(c) ((D_002193E8 + 1)[(c)] & 2)

void us_5F7CE0(char *str) {
    us_5F7CF0(str, 1);
}

void us_5F7F70(char *dst, char *src, int len) {
    int i;

    for (i = 0; i <= len; i++) {
        dst[i] = src[i];
        if (US_ISLOWER(src[i])) {
            dst[i] -= 0x20;
        }
        if (dst[i] == '@') {
            dst[i] = 'A';
        }
        if (dst[i] == '$') {
            dst[i] = 'S';
        }
        if (dst[i] == '5') {
            dst[i] = 'S';
        }
        if (dst[i] == '<') {
            dst[i] = 'C';
        }
        if (dst[i] == '(') {
            dst[i] = 'C';
        }
        if (dst[i] == '!') {
            dst[i] = 'I';
        }
        if (dst[i] == '1') {
            dst[i] = 'I';
        }
        if (dst[i] == '2') {
            dst[i] = 'Z';
        }
        if (dst[i] == '0') {
            dst[i] = 'O';
        }
    }
}

int us_5F80E0(char *word) {
    int r;

    if (word[0] == 0) {
        r = 1;
    } else if (!US_ISALNUM(word[0])) {
        r = 1;
    } else {
        r = us_5F8140(word, gUsBadWords) != 0;
    }
    return r;
}
#endif

#ifdef VERSION_F2_PAL
extern char **gPalErrorPageTbl[];
extern char **gPalNetMsgTbl[];
extern char **gPalLobbyText0[];
extern void **gPalLobbyText1[];
extern void **gPalLobbyText2[];
extern void **gPalLobbyText3[];
extern void **gPalLobbyText4[];
extern char **gPalLobbyText5[];
extern char **gPalLobbyText6[];
extern char ***gPalLobbyText7[];
extern char ***gPalLobbyText8[];
extern char **gPalLobbyText9[];
extern char **gPalLobbyText10[];

void *PalYn_GetLine(void ***tbl, int idx) {
    return tbl[gOptions.language][idx];
}

s8 PalYn_GetCount(s8 **tbl, int idx) {
    return tbl[gOptions.language][idx];
}

char *PalYn_GetErrorPage(int idx) {
    return gPalErrorPageTbl[gOptions.language][idx];
}

char *PalNet_GetMsgText(int idx) {
    return gPalNetMsgTbl[gOptions.language][idx];
}

char *PalLobby_GetText0(int idx) {
    return gPalLobbyText0[gOptions.language][idx];
}

void *PalLobby_GetText1(int idx) {
    return gPalLobbyText1[gOptions.language][idx];
}

void *PalLobby_GetText2(int idx) {
    return gPalLobbyText2[gOptions.language][idx];
}

void *PalLobby_GetText3(int idx) {
    return gPalLobbyText3[gOptions.language][idx];
}

void *PalLobby_GetText4(int idx) {
    return gPalLobbyText4[gOptions.language][idx];
}

char *PalLobby_GetText56(int idx, int alt) {
    return (alt ? gPalLobbyText6[gOptions.language] : gPalLobbyText5[gOptions.language])[idx];
}

char **PalLobby_GetText7(int idx) {
    return gPalLobbyText7[gOptions.language][idx];
}

char *PalLobby_GetText9(int idx) {
    return gPalLobbyText9[gOptions.language][idx];
}

char *PalLobby_GetText10(int idx) {
    return gPalLobbyText10[gOptions.language][idx];
}
#endif
