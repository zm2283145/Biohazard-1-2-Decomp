/* FILE 2 ONLY | online > lobby > talking to the server > lobby_events_f2.c */
/* NETWK.BIN, File 2: handlers of the lobby's pushed events: a received message and a room member leaving.
 * Each function stands alone; read them in any order. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "options.h"

/* the front-end work seen from room i * 0x3A8 on: one of the four rooms it lists */
typedef struct {
    u8 unk0[0x2E6C];
    char id[8];                     /* 0x2E6C */
    char name[0x14];                /* 0x2E74 */
    u8 data[0xF0];                  /* 0x2E88 */
} F2RoomAt;
#define F2_ROOM(i) ((F2RoomAt *)(gNetFront + (i) * 0x3A8))

extern s8 gNetFront[];
extern s8 D_0062EB7E[];
extern char D_0063194C[], D_00631954[];
extern u8 D_00631968[];

void cnLBS_Get_RoomLeaveUser(char *);
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int cnLBS_Set_RoomProperty(int property, int cb);

/* a received message as cnLBS_Get_RecvMessage fills it */
typedef struct {
    char id[8];                     /* 0x00 */
    char name[0x14];                /* 0x08 */
    char text[0x80];                /* 0x1C */
} F2Recv; /* 0x9C */

extern u8 D_008B5440[];
extern char D_0062EBB4[], D_0062E7C3[], D_0062E7D7[];
extern s8 D_0062E7B8[], D_0062E7B7[], D_0062E7B9[];
extern u8 D_0062EBB0[];

void cnLBS_Get_RecvMessage(char *, char *, char *);
s32 find_first_name_row(u8 *, s32, char *);
char *strncpy(char *, const char *, unsigned int);
void request_bank12_sound_by_event(s32);

/* a chat line as cnLBS_Get_ChatMessage fills it */
typedef struct {
    char id[8];                     /* 0x000 */
    char name[0x14];                /* 0x008 */
    char text[0x100];               /* 0x01C */
    u8 kind;                        /* 0x11C: 4 is a room's line */
    u8 unk11D;
    u8 unk11E;
    u8 unk11F;
} F2Chat;

void cnLBS_Get_ChatMessage(F2Chat *);
void func_005A31F0(char *, char *, char *, s32, s32, s32, s32);

/* Shows a pushed chat line unless its kind does not belong on the screen: on screen 4 only a line of kind 4 from one
   of the four listed players.
   File 2 only. */
void Chat_ShowPushedLine(NetResult res) {
    F2Chat m;
    s32 i;
    s32 kind;

    cnLBS_Get_ChatMessage(&m);
    kind = m.kind;
    if (kind != 0) {
        if (gNetFront[0] == 4) {
            if ((u8)kind != 4) {
                return;
            }
            for (i = 0; i < 4; i++) {
                if (F2_ROOM(i)->id[0] != 0 && strcmp(F2_ROOM(i)->id, m.id) == 0) {
                    goto show;
                }
            }
            return;
        } else if ((u8)kind == 4) {
            return;
        }
    }
show:
    func_005A31F0(m.id, m.name, m.text, m.kind, m.unk11D, m.unk11E, m.unk11F);
}

/* A message from another player: unless the sender is in D_008B5440, moves the kept message lines down one (up to
   8), puts the new one first and plays the arrival sound. D_008B5440 holds up to 30 senders whose messages are not
   kept; the player adds a message's sender to it after a yes/no question (add_name_to_first_free_slot, called from
   name_entry_f2.c),
   so it works as a block list.
   File 2 only. */
void func_0054CAC0(NetResult res) {
    F2Recv m;
    s32 j;
    s32 i;

    memset(&m, 0, sizeof(m));
    cnLBS_Get_RecvMessage(m.id, m.name, m.text);
    if (find_first_name_row(D_008B5440, 0x1E, m.id) == -1) {
        for (j = 6, i = 7; i > 0; i--, j--) {
            ((NetF2Work *)gNetFront)->line[i] = ((NetF2Work *)gNetFront)->line[j];
        }
        strncpy(D_0062EBB4 + 1, m.id, 8);
        strncpy(D_0062E7C3, m.name, 0x10);
        strncpy(D_0062E7D7, m.text, 0x80);
        D_0062EBB4[0] = 1;
        D_0062E7B8[0] = -0x20;
        D_0062E7B7[0] = 1;
        D_0062E7B9[0] = 1;
        D_0062EBB0[0]++;
        if (D_0062EBB0[0] > 8) {
            D_0062EBB0[0] = 8;
        }
        request_bank12_sound_by_event(3);
    }
}

/* A player left: drops them from the four member slots, moves the others up and clears the last.
   File 2 only. */
void RoomMembers_DropLeaver(NetResult res) {
    char id[0x110];
    s32 i;
    s32 j;
    u32 flags;

    if (gNetFront[0] == 4 || gNetFront[0] == 0xE) {
        cnLBS_Get_RoomLeaveUser(id);
        for (i = 0; i < 4; i++) {
            F2RoomAt *r = F2_ROOM(i);

            if (strcmp(r->id, id) == 0) {
                memset(r->id, 0, 8);
                memset(r->name, 0, 0x10);
                memset(r->data, 0, 0xF0);
                break;
            }
        }
        for (j = i + 1; i < 4; i++, j++) {
            F2RoomAt *from = F2_ROOM(j);
            F2RoomAt *to = F2_ROOM(i);

            strcpy(to->id, from->id);
            strcpy(to->name, from->name);
            memcpy(to->data, from->data, 0xF0);
        }
        memset(D_0063194C, 0, 8);
        memset(D_00631954, 0, 0x10);
        memset(D_00631968, 0, 0xF0);
        flags = 0;
        if (gNetFront[0] == 0xE && D_0062EB7E[0] != 0) {
            flags |= gOptions.unk10[1] == 2 ? 0x20000 : 0x10000;
            cnLBS_Set_RoomProperty(flags, 0);
        }
    }
}

extern s32 gScreenWorkMem[];

/* A member leaving the room (screen 0xC): removes it from the room's member list and from the 0x820-byte records at
   0xC3048 of the data gScreenWorkMem points to, closing the gap.
   File 2 only. */
void RoomMember_Leave(NetResult res) {
    char id[0x110];
    s32 i;
    s32 j;
    u8 *p;
    u8 *q;

    if (gNetFront[0] == 0xC) {
        cnLBS_Get_RoomLeaveUser(id);
        for (i = 0; i < 4; i++) {
            F2RoomAt *r = F2_ROOM(i);

            if (strcmp(r->id, id) == 0) {
                memset(r->id, 0, 8);
                memset(r->name, 0, 0x10);
                memset(r->data, 0, 0xF0);
                break;
            }
        }
        for (j = i + 1; i < 4; i++, j++) {
            F2RoomAt *from = F2_ROOM(j);
            F2RoomAt *to = F2_ROOM(i);

            strcpy(to->id, from->id);
            strcpy(to->name, from->name);
            memcpy(to->data, from->data, 0xF0);
        }
        memset(D_0063194C, 0, 8);
        memset(D_00631954, 0, 0x10);
        memset(D_00631968, 0, 0xF0);
        p = (u8 *)(gScreenWorkMem[0] + 0xC3048);
        for (i = 0; i < 4; i++, p += 0x820) {
            if (strcmp((char *)p + 4, id) == 0) {
                memset(p, 0, 0x820);
                break;
            }
        }
        q = p + 0x820;
        for (j = i + 1; i < 4; i++, j++, p += 0x820, q += 0x820) {
            memcpy(p, q, 0x820);
        }
        memset((u8 *)(gScreenWorkMem[0] + 0xC3048) + 0x1860, 0, 0x820);
    }
}
