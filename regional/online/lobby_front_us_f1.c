/* US FILE 1 ONLY | online > lobby_front_us_f1.c */
/* NETWK.BIN of US File 1 (SLUS_207.65): US-only lobby front-end helpers, room packet senders, player-find handlers,
   and battle-result uploader. */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"

void *memcpy(void *, const void *, unsigned int);
char *strcat(char *, const char *);
int strcmp(const char *, const char *);
int strncmp(const char *, const char *, unsigned int);

/* Browser close wrappers for the lobby and portal screens. */
void close_browser_and_restore_font(void);
void load_big_font(void);
void set_active_font_render_flag(s32);
void load_font_and_start_text_list(s32);
void begin_immediate_text_list(void);
extern u8 gOptionsFontLoaded[];
extern s8 gNetCommonStep[];

void Screen_GfxReset(void) {
    close_browser_and_restore_font();
    load_big_font();
    set_active_font_render_flag(1);
}

void Portal_CloseBrowser(void) {
    close_browser_and_restore_font();
    gOptionsFontLoaded[0] = 0;
    load_font_and_start_text_list(7);
    begin_immediate_text_list();
}

void us_func_609C80(void) {
    gNetCommonStep[0] = 0x63;
}

/* Tells each listed room member when leaving from the front end. */
void func_us_0059AD20(char *id);

void func_us_00580420(NetFrontWork *w) {
    int i;

    if (((s8 *)w)[0x956] != 0) {
        for (i = 0; i < 4; i++) {
            u8 *slot = (u8 *)w + i * sizeof(NetRoomRec);
            if (((s8 *)slot)[0x2E44] != 0) {
                func_us_0059AD20((char *)slot + 0x2E34);
            }
        }
    }
}

int func_us_00580490(void) {
    return 0;
}

int func_us_005804A0(void) {
    return 0;
}

/* Checks whether a queued lobby request is finished. */
int palette_ng_sub2(int p, u8 *palette, u8 *board);
int sk_yn_check(void);
int yn_mask_char_check(u8 *key);
typedef struct UsSoftKbdHead {
    u8 unk0[0x21];
    u8 inputMode;
} UsSoftKbdHead;
extern UsSoftKbdHead *lpSKey;

int SoftKeyboard_IsKeyRefused(u8 *key) {
    int r = 0;

    if (*(u16 *)(key + 2) == 0) {
        r = 1;
    } else if (key[2] == 1) {
        if (palette_ng_sub2(key[3], 0, 0) != 0) {
            r = 1;
        }
    } else if (sk_yn_check() == 1) {
        if (key[2] == 2 && key[3] == 1) {
            r = 1;
        } else if (yn_mask_char_check(key) != 0) {
            r = 1;
        }
    } else {
        switch (lpSKey->inputMode) {
        case 1:
        case 5:
        case 2:
            if (key[0] == 0xE3) {
                r = 1;
            }
            break;
        }
    }
    return r;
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

/* US service types and globals shared with lobby_us_f1.c. */
typedef struct UsNet {
    s32 connection;
    u8 unk4[0x4C];
} UsNet;
extern UsNet gUsNet;
extern s32 gUsGameTime;
extern u8 gUsGameState;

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

typedef struct UsCnetSys {
    u8 unk0[0x363DC];
    UsPlace games[30];
} UsCnetSys;

#define US(T, off) (*(T *)((u8 *)&CnetSys_w + (off)))
#define UsSys (*(UsCnetSys *)&CnetSys_w)
#define US_GAMES UsSys.games

extern UsPlace gUsGames[30];
extern CNET_PIECE gUsRoomsM1[31];
extern char *gUsWorldNames[];
extern u8 gUsJoinedMembers[0x450];
extern u8 gUsLoadKind;
extern u8 gUsAnnexOutCount;
extern UsMemberRec gUsAnnexOut[4];
extern UsMemberRec gUsAnnexExtra[4];

void _cnetEvent_JumpCallBack(int id, int arg);
void _cnet_Return_CallBack(int kind);
int __cnetSub_Set_BgProcess(int a, int b, void (*cb)());
int __cnet_SendReq_SearchUser(char *name);
int Snap_SendMessage25(int conn, char *name, int len, int flag, void (*cb)());
int Snap_SendTo(int conn, int flags, void *data, int size, int unk, int target);
void us_599BE0(UsPlace *place, u16 idx);

/* Extends gUsGameTime by 150 frames, clamped to 300..1800. */
void UsFront_599B50(void) {
    s32 t = gUsGameTime;

    if (t < 300) {
        t = 300;
    } else {
        t += 150;
    }
    if (t > 1800) {
        t = 1800;
    }
    gUsGameTime = t;
}

void UsFront_599B90(void) {
    gUsGameTime = 300;
}

int UsFront_599BA0(void) {
    u8 p = US(u8, 0x3BDA);

    if (p == 1) {
        return 0;
    }
    if (p == 2) {
        return 1;
    }
    return -1;
}

/* Copies an added or updated SNAP game place into gUsGames and CnetSys_w.room. */
void us_599BE0(UsPlace *place, u16 idx) {
    int off;
    int i;

    i = idx;
    off = i * sizeof(UsPlace);
    strcpy((char *)&CnetSys_w + 0x363DC + off, place->name);
    *(s32 *)((u8 *)&gUsGames[0].id + off) = place->id;
    *(s32 *)((u8 *)&gUsGames[0].players + off) = place->players;
    *(s32 *)((u8 *)&gUsGames[0].unk1C + off) = place->unk1C;
    *(s32 *)((u8 *)&gUsGames[0].unk18 + off) = place->unk18;
    *(s32 *)((u8 *)&gUsGames[0].unk14 + off) = place->unk14;
    if (place->players == place->unk1C) {
        CnetSys_w.room[i].status = 4;
    } else {
        CnetSys_w.room[i].status = 3;
    }
    CnetSys_w.room[i].id = idx + 1;
    CnetSys_w.room[i].ri[0] = place->unk1C;
    CnetSys_w.room[i].ja = place->players;
    CnetSys_w.room[i].prop = (u32)place->unk18 >> 1;
    if (CnetSys_w.room[i].prop & 0x8000) {
        CnetSys_w.room[i].pwinfo = 1;
    } else {
        CnetSys_w.room[i].pwinfo = 0;
    }
    strcpy(CnetSys_w.room[i].name, place->name);
}

/* Clears a removed game's slot and marks the room open (status 1). */
void us_599DD0(u16 roomNo) {
    int r = roomNo;
    int idx = r - 1;

    memset(&US_GAMES[idx], 0, 0x24);
    memset(&CnetSys_w.room[idx], 0, 0x34);
    gUsRoomsM1[r].status = 1;
    gUsRoomsM1[r].id = roomNo;
}

/* Fires the six room-changed callbacks for roomNo. */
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

/* Notice: a game was added or updated. */
void UsFront_599F20(UsResult *res, UsPlace *place) {
    int i;

    if (res->status == 0) {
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

/* Notice: a game was closed. */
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

/* Notice: a game's STAT property changed. */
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

/* Reports updated plaza or lobby user count. */
void UsFront_CountChanged(CNET_RES *res) {
    CnetSys_w.rcat = 0x10;
    if (CnetSys_w.rres == 0) {
        if (US(u8, 0x3BDA) == 2 && US(u8, 0x3BDB) == 0) {
            CnetSys_w.last_id = 2;
            US(u16, 0x56EE) = CnetSys_w.plaza[1].ja;
            _cnet_Return_CallBack(0xF);
        } else {
            int idx = US(u8, 0x3BDB) - 1;
            CnetSys_w.last_id = idx + 1;
            US(u16, 0x56EE) = CnetSys_w.lobby[idx].ja;
            _cnet_Return_CallBack(0x14);
        }
    }
}

/* Classifies the world name in gUsFind.foundWorld.name: 0 scenario, 1 top page, 2 free, -1 other. */
int us_59A290(void) {
    if (strncmp(gUsWorldNames[0], gUsFind.foundWorld.name, 4) == 0) {
        return 0;
    }
    if (strcmp(gUsWorldNames[4], gUsFind.foundWorld.name) == 0) {
        return 1;
    }
    if (strncmp(gUsWorldNames[2], gUsFind.foundWorld.name, 4) == 0) {
        return 2;
    }
    return -1;
}

/* Callback for UsFront_FindPlayer. */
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
        len = strlen(name);
        if (len < 15) {
            buf[len] = '-';
            len++;
        }
        CnetSys_w.bg[slot].cmd = Snap_SendMessage25(gUsNet.connection, buf, len, 1, us_59A580);
        return slot;
    }
    return -1;
}

/* Encodes and decodes a 32-bit player handle as eight '0'+nibble characters. */
void UsFront_59A720(u32 handle, char *name) {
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

/* Peer-to-peer room packet senders (Snap_SendTo). */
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

void UsFront_59ACC0(int handle) {
    u8 pkt[0x304];
    memset(pkt, 0, 0x304);
    pkt[0] = 0xC;
    Snap_SendTo(gUsNet.connection, 0x8000, pkt, 4, 1, handle);
}

void func_us_0059AD20(char *id) {
    s32 handle;
    u8 pkt[0x304];

    if (gUsGameState != 0) {
        UsFront_59A7A0(id, &handle);
        memset(pkt, 0, 0x304);
        pkt[0] = 0xD;
        Snap_SendTo(gUsNet.connection, 0x8000, pkt, 4, 1, handle);
    }
}

void UsFront_59AD90(int handle) {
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

/* Burst job 13 (annex room entry) starter, step helper, and member list filter. */
typedef struct UsAnnexArg {
    char *ids[4];
    char *names[4];
    void *infos[4];
} UsAnnexArg;

typedef struct UsCnetAnnex {
    u8 unk0[0x36816];
    u8 active[8];
    UsMemberRec joined[4];
    UsMemberRec src[4];
} UsCnetAnnex;
#define US_ANNEX (*(UsCnetAnnex *)&CnetSys_w)
void us_59B140(int);

int us_59AE50(UsAnnexArg arg, void (*cb)()) {
    int i;

    if (CnetSys_w.burst[13].state == 0) {
        memset(gUsJoinedMembers, 0, 0x450);
        for (i = 0; i < 4; i++) {
            memcpy(US_ANNEX.joined[i].id, arg.ids[i], 0x10);
            memcpy(US_ANNEX.joined[i].name, arg.names[i], 0x10);
            memcpy(US_ANNEX.joined[i].info, arg.infos[i], 0xF0);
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
        if (US_ANNEX.active[i] == 1) {
            if (i > 0) {
                strncpy(gUsAnnexExtra[j].id, US_ANNEX.src[i].id, 0x10);
            }
            strncpy(gUsAnnexOut[j].id, US_ANNEX.src[i].id, 0x10);
            strncpy(gUsAnnexOut[j].name, US_ANNEX.src[i].name, 0x10);
            memcpy(gUsAnnexOut[j].info, US_ANNEX.src[i].info, 0xF0);
            j++;
            gUsAnnexOutCount++;
        }
    }
}

/* Burst job 14: uploads the battle result to the application server. */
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

extern UsAppRecord gUsAppRecord;
extern UsAppRecord *gAppRecord;
extern char gUsUserName[];
extern s32 D_us_008A6518;
extern s32 D_us_008A6520;
extern s32 D_us_008A6528;

int App_InitFarewell(void);
int App_Update(s32 *status);
int App_Exit(void);

void us_59BA40(int unused) {
    CNET_BURST *b = &CnetSys_w.burst[14];
    UsAppRecord *rec = &gUsAppRecord;
    u8 *src = (u8 *)&CnetSys_w + 0x1670;
    NetResult res;
    s32 status[3];
    int i;

    if (b->state != 0) {
        switch (b->x21) {
        case 0: {
            s32 v20, v18;
            b->x21++;
            memset(rec, 0, 0x4C);
            rec->unk0 = src[0];
            rec->unk1 = src[1];
            rec->unk2 = src[2];
            rec->unk9 = src[3];
            rec->unk8 = src[0];
            rec->unkC = *(s32 *)(src + 4);
            rec->unk10 = *(s32 *)(src + 8);
            rec->name = gUsUserName;
            for (i = 0; i < 3; i++) {
                rec->players[i].name = (char *)(src + i * 0x11 + 0x42);
                rec->players[i].unk4 = src[i + 0xC];
                rec->players[i].unk5 = src[i + 0xF];
            }
            v20 = D_us_008A6520;
            v18 = D_us_008A6518;
            rec->values[0] = D_us_008A6528;
            rec->values[1] = *(u16 *)(src + 0x8A);
            rec->values[2] = v20;
            rec->values[3] = v18;
            rec->values[4] = *(u16 *)(src + 0x90);
            rec->values[5] = *(u16 *)(src + 0x92);
            rec->values[6] = *(u16 *)(src + 0x94);
            rec->values[7] = *(u16 *)(src + 0x96);
            gAppRecord = &gUsAppRecord;
            App_InitFarewell();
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

extern s8 gLobbyScreenStep[];
extern u8 D_006D8DB0[];
extern u8 gUsBootAutoMode;
extern s8 gUsSkipWorldLeave;
extern u32 gUsMenuPadPressed;
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void draw_lobby_text(s32, s32, s32, const char *);
s32 func_0058E1D0(void);

/* Unused front-end mode prompt retained from US development builds. */
void us_5F3500(void) {
    NetFrontWork *w = (NetFrontWork *)D_006D8DB0;

    switch (gLobbyScreenStep[0]) {
    case 0:
        if (gUsBootAutoMode == 0) {
            ((s8 *)w)[0x41B]++;
            w->countdown = 10;
        } else {
            ((s8 *)w)[0x41A] = 1;
            ((s8 *)w)[0x41B] = 0;
            return;
        }
    case 1:
        if (--w->countdown < 0) {
            ((s8 *)w)[0x41B]++;
            *(volatile s16 *)&w->countdown = 0;
        } else {
            break;
        }
    case 2:
        if (gUsMenuPadPressed & 0x10) {
            gUsSkipWorldLeave = 1;
            ((s8 *)w)[0x41A] = 1;
            ((s8 *)w)[0x41B] = 0;
        } else if (gUsMenuPadPressed & 0x20) {
            gUsSkipWorldLeave = 0;
            ((s8 *)w)[0x41A] = 1;
            ((s8 *)w)[0x41B] = 0;
        }
        break;
    }
    ui_draw_set_size(0x14);
    ui_draw_set_color(0);
    draw_lobby_text(0xFA, 0xBF, 2, "\x83\x56\x83\x69\x83\x8A\x83\x49\x83\x82\x81\x5B\x83\x68\x82\xF0\x8C\xA9\x82\xE9\x82\xC9\x82\xCD\x81\x9B\x82\xF0");
    draw_lobby_text(0xFF, 0xED, 2, "\x83\x74\x83\x8A\x81\x5B\x83\x82\x81\x5B\x83\x68\x82\xF0\x8C\xA9\x82\xE9\x82\xC9\x82\xCD\x81\x7E\x82\xF0");
    draw_lobby_text(0x136, 0x11B, 2, "\x89\x9F\x82\xB9");
}

int us_6017D0(void) {
    int r = 0;

    if (func_0058E1D0() == 0) {
        r = 1;
    }
    return r;
}

