/* FILE 1 ONLY | online > lobby > rooms and floors > member_leave_f1.c */
/* NETWK.BIN: a member leaving the room: the listed members move up and the lobby is told who is left. */
#include "common.h"
#include "netwk_front.h"

extern s8 gNetFront[];             /* the front end work; its first byte is the screen */
extern s8 D_008B90A3[];
extern s8 D_0062EB7E[];
extern u8 D_003065A1[];
extern u8 D_00306645[];

#define VIEW ((NetListedView *)gNetFront)
/* the view moved up by i records, so that rec[0] is record i */
#define SHIFTED(i) ((NetListedView *)(gNetFront + (i) * sizeof(NetRoomRec)))

int cnLBS_Get_RoomLeaveUser(char *name);
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
void *memset(void *, int, u32);
void *memcpy(void *, const void *, u32);
int cnLBS_Set_RoomProperty(int attr, int callback);
void clear_lobby_avatar(s32 which, s32 kind);

/* Takes the member who left off the list, moving the ones below up a place. In a room of our own it then sends the
   new roster word to the lobby.
   File 1 only. */
void Room_RemoveLeaver(void) {
    struct {
        u8 unused[0x10];             /* match: the frame keeps 0x10 bytes below the name */
        char name[0x110];
    } leaver;
    s32 who;
    NetListedView *from;
    s32 i;
    u32 roster;
    u8 *info;
    s32 j;
    NetListedView *to;
    NetListedView *at;

    if (D_008B90A3[0] == 0) {
        if (gNetFront[0] != 13) {
            return;
        }
    } else if (gNetFront[0] != 4) {
        return;
    }
    cnLBS_Get_RoomLeaveUser(leaver.name);
    for (i = 0; i < 4; i++) {
        at = SHIFTED(i);
        if (strcmp(at->rec[0].name, leaver.name) == 0) {
            info = at->rec[0].info;
            who = ((NetMiniData *)info)->id;
            memset(at->rec[0].name, 0, 8);
            memset(at->rec[0].unk288, 0, 0x10);
            memset(info, 0, 0xF0);
            break;
        }
    }
    /* @bug: when the leaver is not among the four members, i ends at 4: nothing moves up, the fourth member is
       still cleared below and clear_lobby_avatar is given who, which was never set. */
    /* The last pass copies the record after the fourth (the picked room) into the fourth; it is cleared just below,
       so that read changes nothing. */
    for (j = i + 1; i < 4; i++, j++) {
        from = SHIFTED(j);
        to = SHIFTED(i);
        strcpy(to->rec[0].name, from->rec[0].name);
        strcpy(to->rec[0].unk288, from->rec[0].unk288);
        memcpy(to->rec[0].info, from->rec[0].info, 0xF0);
    }
    memset(VIEW->rec[3].name, 0, 8);
    memset(VIEW->rec[3].unk288, 0, 0x10);
    memset(VIEW->rec[3].info, 0, 0xF0);
    roster = 0;
    if (D_008B90A3[0] == 0) {
        if (D_0062EB7E[0] != 0) {
            for (i = 0; i < 4; i++) {
                if (VIEW->rec[i].name[0] != 0) {
                    roster |= (((NetMiniData *)VIEW->rec[i].info)->id & 0xF) << (i * 4);
                }
            }
            roster |= D_003065A1[0] == 2 ? 0x20000 : 0x10000;
            roster |= D_00306645[0] << 20;
            cnLBS_Set_RoomProperty(roster, 0);
        }
        clear_lobby_avatar(-1, who);
    }
}
