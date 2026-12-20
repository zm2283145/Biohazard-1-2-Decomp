/* FILE 1 ONLY | online > lobby > talking to the server > net_level1_list_f1.c */
/* NETWK.BIN: File 1's web browser form and login code, which sits among the lobby list requests in the program.
 * Each function stands alone; read them in any order.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_list.c. */

#include "capcom/common_9.h"
#include "capcom/lobby_net.h"
#include "capcom/libc.h"

void NetList_Leave(u8 level);

void NetList_Enter(u8 level);

s32 LobbyNet_GetListReplies(u16 *nReplies);

s32 NetLevel1ListTask_Start(s32 unused, s32 flags, void (*onDone)(NetMsg, NetMsg *));

void NetLevel1ListTask_Run(s32 task);

void NetLevel1ListTask_Steps(NetTask *task);

void NetLevel1ListTask_Done(NetTask *task);

void NetLevel1ListTask_Failed(NetTask *task);

void NetLevel1ListTask_Step0(NetTask *task);

void NetLevel1ListTask_Step1(NetTask *task);

void NetLevel1ListTask_Step2(NetTask *task);

void NetLevel1ListTask_Step3(NetTask *task);

void NetLevel1ListTask_Step4(NetTask *task);

void NetLevel1ListTask_Step5(NetTask *task);

void NetLevel1ListTask_Step1Reply(NetMsg msg, NetMsg *msgRef);

void NetLevel1ListTask_Step4Reply(NetMsg msg, NetMsg *msgRef);

s32 NetList1_GetCount(u16 *count1);

void LobbyReply_Level1Count(void);

s32 cnLBS_Read_LobbyName(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetName(u16 id, char *dst);

void LobbyReply_Level1Name(void);

s32 LobbyReq_Level1Values(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetUsers(u16 id, u16 *users, u16 *questUsers);

s32 NetList1_GetMaxUsers(u16 id, u16 *out);

void LobbyReply_Level1Values(void);

s32 LobbyReq_Level1State(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetByte(u16 id, u8 *out);

void LobbyReply_Level1State(void);

s32 LobbyReq_Level1Text(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetText(u16 id, char *dst);

void LobbyReply_Level1Text(void);

s32 LobbyReq_Level1Color(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetColor(u16 id, s32 *out);

s32 LobbyPkt_Level1Color(u16 id);

void LobbyReply_Level1Color(void);

s32 LobbyReq_630B(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_630B(u16 id);

void LobbyReply_630B(void);

s32 LobbyReq_Level1GroupInfo(u16 id, void (*onReply)(NetMsg, NetMsg *));

extern u8 D_008530C8[];

s32 NetList1_GetGroupInfo(u16 id, u8 *out);

s32 LobbyPkt_Level1GroupInfo(u16 id);

void LobbyReply_Level1GroupInfo(void);

#include "netwk_browser.h"

/* Walks the page list after the last type 0x13 item before item n, and cuts the string of each type 6 and 7 item back to its start.
   File 1 only. */
void func_0056B5B0(s32 n);
#ifdef NON_MATCHING   /* 23 words, registers only: a3 and t0 trade places (the list and item of the first loop, the counter and item of the second) */
void func_0056B5B0(s32 n) {
    s32 i;
    s32 start;
    NetBsItem *item;
    u8 *p;

    for (i = 0; i < 500; i++) {
        item = (NetBsItem *)D_0023C08C->pageObj[i];
        if (item == NULL || item->used == 0) {
            break;
        }
        switch (item->type) {
        case 0x13:
            start = i;
            break;
        case 4:
            if (i == n) {
                goto found;
            }
            break;
        }
    }
found:
    for (i = start + 1; i < 500; i++) {
        item = (NetBsItem *)D_0023C08C->pageObj[i];
        if (item == NULL || item->used == 0 || item->type == 0x13) {
            break;
        }
        switch (item->type) {
        case 6:
        case 7:
            p = item->text;
            if (*p != 0) {
                do {
                    p--;
                } while (*p != 0);
                *++p = 0;
                ((NetBsItem *)D_0023C08C->pageObj[i])->text = p;
            }
            break;
        }
    }
}
#endif
extern u8 *D_0023C050;
extern u8 *D_0023C090;
extern u8 D_0023BD3C;
extern s8 D_0023C0C4;
extern u8 gBrowserTopMode;
void play_confirm_sound(void);
void To_QuitMain_Init(s32);
void To_ReqCancelWait(s32);

/* Quit page: on the quit request, plays the sound, then leaves or waits for the open requests to stop.
   File 1 only. */
void func_00567780(void) {
    u16 i;
    s32 n;
    NetBrowserWork *w;
    u8 *node;

    D_0023C08C->dlgBoxKind = 0xB;
    if ((D_0023C08C->padPressed & 0x20) || D_0023C050[0x65C] == 0x28) {
        play_confirm_sound();
        switch (D_0023BD3C) {
        case 0:
        case 2:
            D_0023C08C->endReason = 2;
            if (gBrowserTopMode == 0) {
                n = 0;
                w = D_0023C08C;
                for (i = 0; i < 500; i++) {
                    node = (u8 *)w->pageObj[i];
                    if (node == NULL || node[0] == 0) {
                        break;
                    }
                    if (node[2] == 0xD && node[5] == 1) {
                        n = (n + 1) & 0xFFFF;
                    }
                }
                if (n != 0) {
                    D_0023C090[0x2E] = 8;
                    To_ReqCancelWait(0xB);
                    return;
                }
            }
            D_0023C0C4 = 0;
            To_QuitMain_Init(0);
            break;
        case 1:
            if (D_0023C090[0x2E] == 8) {
                while (1) {
                }
            }
            To_QuitMain_Init(0);
            break;
        }
    }
}

extern char *D_0023C098;
extern char D_005F2F68[], D_005F2F70[], D_005F3240[];
s32 func_0056E070(char *, char *);
void clear_form_query(void);
void func_0056DFE0(void *);
void To_BodyMain_RcvSrc(void);
void SetNextURL(char *);

extern u8 *D_0023C094;
extern char D_005F3200[], D_005F3208[], D_005F3210[], D_005F3218[], D_005F3220[], D_005F3228[], D_005F3238[];
char *BsRouteCurrent(void);
void Browser_ResetToModeOne(void);

/* One entry of the browser's link list (NetBrowserWork.pageObj). */
typedef struct NetLinkItem {
    u8 used;                                /* 0x00 */
    u8 unk1;
    u8 kind;                                /* 0x02 */
    u8 unk3[2];
    u8 count;                               /* 0x05: how many entries after this one hold its pair */
    u8 unk6[0x5D - 6];
    u8 field;                               /* 0x5D: which account field the value fills */
    u8 unk5E;
    u8 skip;                                /* 0x5F */
    char *name;                             /* 0x60 */
    char *value;                            /* 0x64 */
} NetLinkItem;

#define LINK(n) ((NetLinkItem *)D_0023C08C->pageObj[n])
/* Walks the link list back from entry idx to its page link, then builds the page address from the name and value pairs
   that follow, or opens the link's own address, and starts the page. */
void func_0056B6F0(s32 idx);
#ifdef NON_MATCHING   /* 831 words against 854: one more saved register (frame 0x260, not 0x250) and fewer filled delay slots; same paths */

#pragma push
#pragma optimization_level 4

/* File 1 only. */
void func_0056B6F0(s32 idx) {
    char last[0x100];
    char url[0x100];
    s32 rc;
    s32 j;
    s16 room;
    s32 flag;
    u8 len;
    NetBrowserWork *w;
    s32 i;
    s32 found;
    s32 t;
    NetLinkItem *it;
    u8 *q;

    found = 0;
    i = 0;
    flag = 0;
    if (D_0023C090[0x38] != 0) {
        return;
    }
    w = D_0023C08C;
    for (j = idx; j > 0; j--) {
        it = (NetLinkItem *)w->pageObj[j];
        if (it->kind == 0x13) {
            if (*(u8 *)it->name == 0 && w->fixedRoute == 0) {
                return;
            }
            flag = it->count;
            i = j;
            found = 1;
            break;
        }
    }
    if (!found) {
        return;
    }
    if (w->fixedRoute != 0) {
        for (j = i; j < 500; j++) {
            it = (NetLinkItem *)w->pageObj[j];
            if (it->kind == 6) {
                SetNextURL(it->value);
                *(s32 *)(D_0023C094 + 0x20) = 0;
                LINK(idx)->count = 1;
                D_0023C08C->pressTimer = 2;
                Browser_ResetToModeOne();
                return;
            }
        }
    }
    it = LINK(idx);
    switch (it->kind) {
    case 3:
    case 4:
        it->count = 1;
        D_0023C08C->pressTimer = 2;
        break;
    }
    if (flag == 0) {
        memset(url, 0, 0x100);
        room = 0xFF;
        len = strlen(LINK(i)->name);
        if (len < 0x100) {
            memcpy(url, LINK(i)->name, len);
            room -= len;
            if (room > 0) {
                strcat(url, D_005F3200);
                room--;
            }
            memset(last, 0, 0x100);
            for (i++; i < 500; i++) {
                if (LINK(i) == NULL || LINK(i)->used == 0 || LINK(i)->kind == 0x13) {
                    break;
                }
                switch (LINK(i)->kind) {
                case 8:
                    if (LINK(i)->skip != 0) {
                        continue;
                    }
                    if (strlen(last) == 0 || strcmp(LINK(i)->value, last) != 0) {
                        j = strlen(LINK(i + LINK(i)->count)->value);
                        len = strlen(LINK(i)->value) + 1 + j;
                        if (len > room) {
                            return;
                        }
                        strcat(url, LINK(i)->value);
                        strcat(url, D_005F3208);
                        strcat(url, LINK(i + LINK(i)->count)->value);
                        room -= len;
                        memset(last, 0, 0x100);
                        strcpy(last, LINK(i)->value);
                        if (room > 0) {
                            strcat(url, D_005F3210);
                            room--;
                        }
                    }
                    break;
                case 6:
                case 7:
                case 0x14:
                case 0xC:
                case 0xB:
                    if ((LINK(i)->kind == 0xC || LINK(i)->kind == 0xB) && LINK(i)->count == 0) {
                        continue;
                    }
                    if (strlen(last) == 0 || strcmp(LINK(i)->name, last) != 0) {
                        len = strlen(LINK(i)->name) + 1 + strlen(LINK(i)->value);
                        if (len > room) {
                            return;
                        }
                        strcat(url, LINK(i)->name);
                        strcat(url, D_005F3208);
                        strcat(url, LINK(i)->value);
                        room -= len;
                        memset(last, 0, 0x100);
                        strcpy(last, LINK(i)->name);
                        switch (LINK(i)->field) {
                        case 1:
                            strcpy((char *)D_0023C090 + 0x55D, LINK(i)->value);
                            break;
                        case 2:
                            strcpy((char *)D_0023C090 + 0x56E, LINK(i)->value);
                            break;
                        case 3:
                            if ((s8)D_0023C090[0x35] == 2 || (s8)D_0023C090[0x35] == 4) {
                                memset(D_0023C090 + 0x5B2, 0, 0x11);
                                strcpy((char *)D_0023C090 + 0x5B2, LINK(i)->value);
                            }
                            break;
                        }
                        if (room > 0) {
                            strcat(url, D_005F3210);
                            room--;
                        }
                    }
                    break;
                }
            }
            for (q = (u8 *)url; *q != 0; q++) {
                if (*q == '&' && q[1] == 0) {
                    *q = 0;
                    break;
                }
            }
            q = (u8 *)url;
            if (q != NULL) {
                if (*q == 0) {
                    return;
                }
                if (strstr((u8 *)BsRouteCurrent(), D_005F3218) != NULL && strstr(q, D_005F3220) == NULL &&
                    strstr(q, D_005F3228) == NULL) {
                    for (; *q != 0; q++) {
                        if (*q == '?' && q[1] == 0) {
                            *q = 0;
                            break;
                        }
                    }
                }
                if (strstr((u8 *)BsRouteCurrent(), D_005F3220) != NULL
                    || strstr((u8 *)BsRouteCurrent(), D_005F3228) != NULL) {
                    if (strstr(q, D_005F3218) != NULL) {
                        for (; *q != 0; q++) {
                            if (*q == '?' && q[1] == 0) {
                                *q = 0;
                                break;
                            }
                        }
                    }
                }
                SetNextURL(url);
                D_0023C090[0x2C] = 0;
                *(s32 *)(D_0023C094 + 0x20) = 0;
                if (D_0023C090[0x2E] == 8) {
                    To_ReqCancelWait(8);
                    return;
                }
                Browser_ResetToModeOne();
            }
        }
    } else {
        clear_form_query();
        memset(last, 0, 0x100);
        rc = 0;
        for (j = i + 1; j < 500; j++) {
            if (LINK(t) == NULL || LINK(t)->used == 0 || LINK(t)->kind == 0x13) {
                break;
            }
            switch (LINK(t)->kind) {
            case 8:
                if (LINK(t)->skip != 0) {
                    continue;
                }
                if (strlen(last) == 0 || strcmp(LINK(t)->name, last) != 0) {
                    rc = func_0056E070(LINK(t)->value, LINK(t + LINK(t)->count)->value);
                    memset(last, 0, 0x100);
                    strcpy(last, LINK(t)->name);
                } else {
                    continue;
                }
                break;
            case 6:
            case 7:
                if (D_0023C08C->fixedRoute != 0) {
                    if (strstr((u8 *)LINK(t)->name, D_005F3238) != NULL) {
                        break;
                    }
                }
                if (strlen(last) == 0 || strcmp(LINK(t)->name, last) != 0) {
                    rc = func_0056E070(LINK(t)->name, LINK(t)->value);
                    memset(last, 0, 0x100);
                    strcpy(last, LINK(t)->name);
                    switch (LINK(t)->field) {
                    case 1:
                        strcpy((char *)D_0023C090 + 0x55D, LINK(t)->value);
                        break;
                    case 2:
                        strcpy((char *)D_0023C090 + 0x56E, LINK(t)->value);
                        break;
                    case 3:
                        if ((s8)D_0023C090[0x35] == 2 || (s8)D_0023C090[0x35] == 4) {
                            memset(D_0023C090 + 0x5B2, 0, 0x11);
                            strcpy((char *)D_0023C090 + 0x5B2, LINK(t)->value);
                        }
                        break;
                    }
                } else {
                    continue;
                }
                break;
            case 0xC:
            case 0xB:
                if (strlen(last) == 0 || strcmp(LINK(t)->name, last) != 0) {
                    if (LINK(t)->count != 0) {
                        rc = func_0056E070(LINK(t)->name, LINK(t)->value);
                        memset(last, 0, 0x100);
                        strcpy(last, LINK(t)->name);
                    }
                } else {
                    continue;
                }
                break;
            case 0x14:
                if (strlen(last) == 0 || strcmp(LINK(t)->name, last) != 0) {
                    rc = func_0056E070(LINK(t)->name, LINK(t)->value);
                    memset(last, 0, 0x100);
                    strcpy(last, LINK(t)->name);
                } else {
                    continue;
                }
                break;
            }
            if (rc < 0) {
                return;
            }
        }
        *(s32 *)(D_0023C094 + 0x20) = 0;
        D_0023C090[0x2C] = 0;
        SetNextURL(LINK(i)->name);
        if (D_0023C090[0x2E] == 8) {
            To_ReqCancelWait(9);
            return;
        }
        func_0056DFE0(D_0023C08C->urlWork);
        To_BodyMain_RcvSrc();
    }
}
#pragma pop
#endif
#undef LINK

/* Opens the page for the current browser mode: checks the record's tag, stores the account id and address, then starts the page (1),
   goes to the quit page for the other modes (0), or returns 2 for modes 6 and 7. -1 and -2 are failures, -9 an unknown mode.
   File 1 only. */
s32 func_0056C450(void);
#ifdef NON_MATCHING   /* 2 instructions longer: the original keeps the D_0023C090 pointer in a1 (ours a0), so the strcmp argument goes in the branch delay slot */
s32 func_0056C450(void) {
    s8 i;
    u8 *p;
    s32 rc;

    switch (D_0023C090[0x30]) {
    case 1:
    case 2:
    case 4:
        if (strncmp(D_0023C098 + 0x21E, D_005F3240, 2) != 0) {
            return -1;
        }
        break;
    case 5:
        strncmp(D_0023C098 + 0x21E, D_005F3240, 2);
        break;
    }
    p = D_0023C090;
    switch (p[0x30]) {
    case 1:
    case 2:
        clear_form_query();
        if (func_0056E070(D_005F2F70, D_0023C098 + 0x11) < 0) {
            return -2;
        }
        p = D_0023C090;
        switch (p[0x30]) {
        case 1:
            if (p[0x55D] != 0 && strcmp((char *)p + 0x55D, D_0023C098) != 0) {
                rc = func_0056E070(D_005F2F68, (char *)D_0023C090 + 0x55D);
            } else {
                rc = func_0056E070(D_005F2F68, D_0023C098);
            }
            if (rc < 0) {
                return -2;
            }
            break;
        case 2:
            if (func_0056E070(D_005F2F68, D_0023C098) < 0) {
                return -2;
            }
            break;
        }
        SetNextURL(D_0023C098 + 0x1C);
        func_0056DFE0(D_0023C08C->urlWork);
        D_0023C08C->startPosts++;
        To_BodyMain_RcvSrc();
        *(s32 *)(D_0023C090 + 0x14) = 0xFF000000;
        return 1;
    case 4:
    case 5:
        if (p[0x55D] != 0 && strcmp((char *)p + 0x55D, D_0023C098) != 0) {
            strcpy(D_0023C098, (char *)D_0023C090 + 0x55D);
        }
        for (i = 0; i < 10; i++) {
            if (((u8 *)D_0023C098)[0x22F + i * 0x62] == 0) {
                break;
            }
        }
        To_QuitMain_Init(5);
        return 0;
    case 6:
    case 7:
        return 2;
    default:
        return -9;
    }
}
#endif
