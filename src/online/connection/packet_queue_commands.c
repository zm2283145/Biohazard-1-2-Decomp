/* BOTH GAMES | online > connection > packet_queue_commands.c */
/* Online packet queue: executing the received commands and sorting them by time.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/aqcmd02.c. */
#include "capcom/aqcmd.h"

/* A command as it arrives. */
int CngNet_MSG_ReadU16();
int CngNet_MSG_ReadU8();
u32 CngNet_MSG_ReadU32();
int CngNet_MSG_Read();
void *memcpy(void *, const void *, u32);
AQNODE *AQGetFreeNode(AQLIST *l);
s32 AQListHasRoom(AQUNIT *u, u8 flag);

void CngNetAQcommandSort(AQLIST *l);
void MakePointerList(AQNODE **v, AQLIST *l);
void UpdateAQcommandList(AQLIST *l, AQNODE **v);
void AQQuickSort(AQNODE **v, int n);
void AQQuickSortSub(AQNODE **v, int lo, int hi);
void AQSwap(AQNODE **a, AQNODE **b);

/* AQGetFreeNode: online packet queue, get free node.
   The first free node of the list's pool, 0 when there is none. Each node is esize + 8 bytes: prev and next, then
   the command from its time on.
   Both games. */
// src: no MH1 symbol; named for what it does
AQNODE *AQGetFreeNode(AQLIST *l) {
    u8 *p = l->base;
    int i;
    int n = l->max;

    for (i = 0; i < n; i++) {
        if (!(((AQNODE *)p)->flag & 0x20)) {
            return (AQNODE *)p;
        }
        p += l->esize;
        p += 8;
    }
    return 0;
}

/* Reads one received command from m into a free node of the list the mode's top bit picks; 0 when it is full.
   Both games. */
// src: MH1 0x0022F2A0
int CngNetAQdataToObj(AQUNIT *w, void *m, u8 mode) {
    AQNODE *n;
    AQLIST *l;
    AQPKT p;
    u8 *len;
    int k;

    if (mode & 0x80) {
        l = &w->b;
    } else {
        l = &w->a;
    }
    if (AQListHasRoom(w, mode) == 0) {
        return 0;
    }
    n = AQGetFreeNode(l);
    if (n == 0) {
        return 0;
    }
    if (l->count == 0) {
        n->prev = 0;
        l->head = n;
    } else {
        n->prev = l->tail;
        l->tail->next = n;
    }
    l->tail = n;
    n->next = 0;
    p.pl = CngNet_MSG_ReadU16(m);
    p.kind = CngNet_MSG_ReadU8(m);
    len = &p.len;
    *len = CngNet_MSG_ReadU8(m);
    p.time = CngNet_MSG_ReadU32(m);
    p.id = CngNet_MSG_ReadU16(m);
    p.x0A = (CngNet_MSG_ReadU8(m) & 0xFF) | 0x7F;
    p.flags = CngNet_MSG_ReadU8(m);
    k = *len;
    k = (k % 4 != 0) ? p.len + (4 - k % 4) : k;
    CngNet_MSG_Read(m, p.data, k - AQPKT_HEAD_SIZE);
    memcpy((u8 *)n + 8, (u8 *)&p + 4, l->esize);   /* from p.time on, after the node's prev and next */
    n->flag = n->flag | 0x20;
    l->count = l->count + 1;
    l->dirty = 1;
    return 1;
}

/* Takes the next queued command that is due from list a or b (b when bit 7 of mode is set) and returns it, or 0 when
   none is due. What is returned starts at the command's time; its data is 8 bytes further in.
   Both games. */
// src: MH1 0x0022F430
u8 *CngNetAQcommandExec(AQUNIT *w, u8 mode, u32 now) {
    AQLIST *l;
    AQNODE *n;

    if (mode & 0x80) {
        l = &w->b;
    } else {
        l = &w->a;
    }
    if (l->count == 0) {
        return 0;
    }
    if (l->dirty != 0) {
        CngNetAQcommandSort(l);
        l->dirty = 0;
    }
    n = l->head;
    if (n->time <= now) {
        l->head = n->next;
        n->prev = 0;
        n->next = 0;
        n->flag = n->flag & 0xDF;
        l->count = l->count - 1;
        return (u8 *)n + 8;
    }
    return 0;
}

/* AQListHasRoom: online packet queue, list has room.
   1 while the list that flag's top bit picks has room.
   Both games. */
// src: no MH1 symbol; named for what it does
s32 AQListHasRoom(AQUNIT *u, u8 flag) {
    AQLIST *l = (flag & 0x80) ? &u->b : &u->a;

    if (l->count < l->max) {
        return 1;
    }
    return 0;
}

/* Sorts a command list by packet time.
   Both games. */
// src: MH1 0x0022F4F0
void CngNetAQcommandSort(AQLIST *l) {
    AQNODE *v[0x100];

    MakePointerList(v, l);
    AQQuickSort(v, l->count);
    UpdateAQcommandList(l, v);
}

/* The list's nodes in order, into v.
   Both games. */
// src: MH1 0x0022F540
void MakePointerList(AQNODE **v, AQLIST *l) {
    int i = 0;
    AQNODE *n;

    for (n = l->head; n != 0; n = n->next) {
        v[i++] = n;
    }
}

/* Relinks the list in v's order.
   Both games. */
// src: MH1 0x0022F580
void UpdateAQcommandList(AQLIST *l, AQNODE **v) {
    int i;
    AQNODE *n;

    l->head = v[0];
    l->tail = v[l->count - 1];
    for (i = 0; i < l->count; i++) {
        n = v[i];
        if (i - 1 < 0) {
            n->prev = 0;
        } else {
            n->prev = v[i - 1];
        }
        if (i + 1 < l->count) {
            n->next = v[i + 1];
        } else {
            n->next = 0;
        }
    }
}

/* AQQuickSort: online packet queue, quick sort.
   Quick-sorts an array of command nodes.
   Both games. */
// src: MH1 0x0022F620
void AQQuickSort(AQNODE **v, int n) {
    if (n > 1) {
        AQQuickSortSub(v, 0, n - 1);
    }
}

/* Sorts v[lo..hi] by packet time (quicksort around the middle element).
   Both games. */
// src: MH1 0x0022F650
void AQQuickSortSub(AQNODE **v, int lo, int hi) {
    int i = lo;
    int j = hi;
    u32 pivot = v[(lo + hi) / 2]->time;

    for (;;) {
        while (v[i]->time < pivot) {
            i++;
        }
        while (v[j]->time > pivot) {
            j--;
        }
        if (i < j) {
            AQSwap(&v[i], &v[j]);
            i++;
            j--;
            continue;
        }
        break;
    }
    if (lo < i - 1) {
        AQQuickSortSub(v, lo, i - 1);
    }
    if (j + 1 < hi) {
        AQQuickSortSub(v, j + 1, hi);
    }
}
