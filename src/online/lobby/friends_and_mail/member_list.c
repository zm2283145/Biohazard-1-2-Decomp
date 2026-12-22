/* BOTH GAMES | online > lobby > friends and mail > member_list.c */
/* NETWK.BIN: the chat member list: the people who have spoken in the chat window, each marked as friend or not. */
#include "common.h"
#include "netwk_ver.h"

/* The chat window's lines (NetChatLog in netwk_front.h), as this file reads them: the header has the marks signed,
   and the original reads them unsigned. One shape waits for the types job. */
typedef struct {
    char from[50][0x10];            /* 0x000: each line's sender id */
    char name[50][0x11];            /* 0x320: each line's sender name */
    u8 unk672[0xE80 - 0x672];
    u8 marks[50];                   /* 0xE80: the line's mark, 0 for none (drawn by list_line.c) */
} ChatLogSenders;

/* A listed member (0x30 bytes). */
typedef struct {
    char id[8];                     /* 0x00 */
    char handle[0x10];              /* 0x08 */
    s32 state;                      /* 0x18: 0 not a friend, 2 friend, 3 friend under another handle */
    u8 unk1C[0x30 - 0x1C];
} NetMember;

/* The count kept in the screen's work. */
typedef struct {
    u8 unk0[5];
    s8 count;                       /* 0x05 */
    u8 unk6[0x14 - 6];
    s16 freeFriendRows;             /* 0x14: free rows in the friend list, 0 when it is full */
} NetMemberCount;

extern s8 D_006A72F0[0x32];
extern NetMember D_006A7330[0x32];
extern u8 tmp_friend_data[];
extern s32 D_003065F4[];

void clear_overlay_callback_pool(void);
void *memset(void *, int, u32);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, u32);
int strncmp(const char *, const char *, u32);
s32 func_005BA160(char *name);
s32 find_first_name_row(void *list, u8 count, char *name);
s32 find_empty_name_slot(void *list, u8 count);
void spawn_friend_list_widgets(u8 *screen);

#pragma optimization_level 4 /* match: the loop only comes out this way at level 4 */
/* Fills the member list with everyone who has a line in the chat window, once each, leaving the player out, then
   draws its rows.
   Both games. */
void func_005B98C0(u8 *screen) {
    s32 i;
    ChatLogSenders *log;
    NetMemberCount *list;
    s32 found;

    clear_overlay_callback_pool();
    memset(screen + BY_GAME(0x8D0, 0x8F8), 0, 0x20);
    memset(D_006A72F0, 0, sizeof(D_006A72F0));
    memset(D_006A7330, 0, sizeof(D_006A7330));
    list = (NetMemberCount *)(screen + BY_GAME(0x8D0, 0x8F8));
    log = (ChatLogSenders *)(D_003065F4[0] + BY_GAME(0xD7640, 0xC2100));
    list->count = 0;
    for (i = 0; i < 50; i++) {
        if (log->from[i][0] != 0 && log->name[i][0] != 0 && func_005BA160(log->from[i]) != 0) {
            strcpy(D_006A7330[list->count].id, log->from[i]);
            strncpy(D_006A7330[list->count].handle, log->name[i], 0x10);
            found = find_first_name_row(tmp_friend_data, 0x32, log->from[i]);
            if (found == -1) {
                D_006A7330[list->count].state = 0;
            } else if (strncmp((char *)tmp_friend_data + found * NET_FRIEND_SIZE + NET_ID_LEN, log->name[i], 0x10) == 0) {
                D_006A7330[list->count].state = 2;
            } else {
                D_006A7330[list->count].state = 3;
            }
            D_006A72F0[list->count] = log->marks[i];
            list->count++;
        }
    }
    found = find_empty_name_slot(tmp_friend_data, 0x32);
    if (found == -1) {
        list->freeFriendRows = 0;
    } else {
        list->freeFriendRows = 0x32 - found;
    }
    spawn_friend_list_widgets(screen);
}
