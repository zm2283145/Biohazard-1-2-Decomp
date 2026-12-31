/* FILE 1 ONLY | online > lobby > rooms and floors > member_leave_f1.c */
/* NETWK.BIN: a player joining or leaving the room: the member list takes the joiner, or moves up past the leaver,
   and the lobby is told who is in. */
#include "common.h"
#include "netwk_front.h"
#include "collection_f2.h"
#include "online_lobby_menus_decls.h"
#include "netwk_ext_decls.h"
#include "netwk_ver.h"
#include "cri/string_2.h"
#include "member_leave_f1_decls.h"

#define VIEW ((NetListedView *)gNetFront)
/* the view moved up by i records, so that rec[0] is record i */
#define SHIFTED(i) ((NetListedView *)(gNetFront + (i) * sizeof(NetRoomRec)))

int cnLBS_Get_RoomLeaveUser(char *name);
#ifndef VERSION_F1_US
/* Takes a player who joins our room: when one of the members already plays the same character, tells the joiner 1
   (refused); otherwise tells it 0, puts it in the first free member place and, in a room of our own, sends the new
   roster word to the lobby and brings in its avatar.
   File 1 JP/US only.
   File 1 only. */
void Room_TakeJoiner(void) {
    s32 answer[2];
    struct {
        char name[8];
        char handle[20];
        u8 mini[240];
    } joiner;
    struct {
        u8 unused[16];             /* match: the frame keeps 0x10 bytes below the copy */
        NetMiniData mini;
    } me;
    s32 i;
    u32 roster;
    s16 *id;
    u8 *from;
    NetMiniData *info;
    s32 base;
    NetListedView *at;
    s16 *kind;
    s32 j;

    if (D_008B90A3[0] == 0) {
        if (gNetFront[0] != 13) {
            return;
        }
    } else {
        if (gNetFront[0] != 4) {
            return;
        }
    }
    cnLBS_Get_RoomLeaveUser(joiner.name);
    from = joiner.mini;
    memcpy(&me.mini, from, sizeof(me.mini));
    answer[0] = 0;
    for (i = 0, kind = &me.mini.kind, id = &me.mini.id; i < 4; i++) {
        if (SHIFTED(i)->rec[0].name[0] == 0) {
            continue;
        }
        info = (NetMiniData *)SHIFTED(i)->rec[0].info;
        if (*kind != 0) {
            if (info->kind != 0) {
                if (info->id == *id) {
                    goto refuse;
                }
                base = lookup_id_to_byte(info->id);
                if (base == lookup_id_to_byte(*id)) {
                    goto refuse;
                }
            } else {
                base = lookup_id_to_byte(*id);
                if (info->id == base) {
                    goto refuse;
                }
            }
        } else {
            if (info->kind == 0) {
                if (info->id == *id) {
                    goto refuse;
                }
            } else {
                base = lookup_id_to_byte(info->id);
                if (*id == base) {
                    goto refuse;
                }
            }
        }
        continue;
    /* match: the tests jump to one answer, as the original's do */
    refuse:
        if (D_0062EB7E[0] != 0) {
            answer[1] = 1;
            cnLBS_Send_ChatBinaryTU(joiner.name, answer, 8, 0);
        }
        return;
    }
    if (D_0062EB7E[0] != 0) {
        answer[1] = 0;
        cnLBS_Send_ChatBinaryTU(joiner.name, answer, 8, 0);
    }
    roster = D_0062FCF0[0];
    for (j = 0; j < 4; j++) {
        at = SHIFTED(j);
        if (at->rec[0].name[0] == 0) {
            strcpy(at->rec[0].name, joiner.name);
            strcpy(at->rec[0].unk288, joiner.handle);
            info = (NetMiniData *)at->rec[0].info;
            memcpy(info, from, 0xF0);
            roster |= (info->id & 0xF) << (j * 4);
            break;
        }
    }
    if (D_008B90A3[0] == 0) {
        if (D_0062EB7E[0] != 0) {
            roster |= D_003065A1[0] == 2 ? 0x20000 : 0x10000;
            roster |= D_00306645[0] << 20;
            cnLBS_Set_RoomProperty(roster, 0);
        }
        activate_lobby_avatar_slot(-1, *id, 1);
    }
}

/* Takes the member who left off the list, moving the ones below up a place. In a room of our own it then sends the
   new roster word to the lobby.
   File 1 JP/US only.
   File 1 only. */
void Room_RemoveLeaver(void) {
    struct {
        u8 unused[16];             /* match: the frame keeps 0x10 bytes below the name */
        char name[272];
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
#else
/* Takes a player who joins our room: when one of the members already plays the same character, tells the joiner 1
   (refused); otherwise tells it 0, puts it in the first free member place and, in a room of our own, sends the new
   roster word to the lobby and brings in its avatar.
   File 1 JP/US only.
   File 1 only. */
void Room_TakeJoiner(void) {
    s32 answer[2];
    struct {
        char name[NET_ID_LEN];
        char handle[20];
        u8 mini[240];
    } joiner;
    struct {
        NetMiniData mini;
    } me;
    s32 i;
    u32 roster;
    s16 *id;
    u8 *from;
    NetMiniData *info;
    s32 base;
    NetListedView *at;
    s16 *kind;
    s32 j;

    if (gNetFront[0] == 5) {
        cnLBS_Get_RoomLeaveUser(joiner.name);
        if (D_0062EB7E[0] != 0) {
            answer[1] = 1;
            answer[0] = 0;
            cnLBS_Send_ChatBinaryTU(joiner.name, answer, 8, 0);
        }
        return;
    }
    if (D_008B90A3[0] == 0) {
        if (gNetFront[0] != 13) {
            return;
        }
    } else {
        if (gNetFront[0] != 4) {
            return;
        }
    }
    cnLBS_Get_RoomLeaveUser(joiner.name);
    from = joiner.mini;
    memcpy(&me.mini, from, sizeof(me.mini));
    answer[0] = 0;
    for (i = 0, kind = &me.mini.kind, id = &me.mini.id; i < 4; i++) {
        if (SHIFTED(i)->rec[0].unk288[0] == 0) {
            continue;
        }
        info = (NetMiniData *)SHIFTED(i)->rec[0].info;
        if (*kind != 0) {
            if (info->kind != 0) {
                if (info->id == *id) {
                    goto refuse;
                }
                base = lookup_id_to_byte(info->id);
                if (base == lookup_id_to_byte(*id)) {
                    goto refuse;
                }
            } else {
                base = lookup_id_to_byte(*id);
                if (info->id == base) {
                    goto refuse;
                }
            }
        } else {
            if (info->kind == 0) {
                if (info->id == *id) {
                    goto refuse;
                }
            } else {
                base = lookup_id_to_byte(info->id);
                if (*id == base) {
                    goto refuse;
                }
            }
        }
        continue;
    refuse:
        if (D_0062EB7E[0] != 0) {
            answer[1] = 1;
            cnLBS_Send_ChatBinaryTU(joiner.name, answer, 8, 0);
        }
        return;
    }
    if (D_0062EB7E[0] != 0) {
        answer[1] = 0;
        cnLBS_Send_ChatBinaryTU(joiner.name, answer, 8, 0);
    }
    roster = D_0062FCF0[0];
    for (j = 0; j < 4; j++) {
        at = SHIFTED(j);
        if (at->rec[0].unk288[0] == 0) {
            strcpy(at->rec[0].name, joiner.name);
            strcpy(at->rec[0].unk288, joiner.handle);
            info = (NetMiniData *)at->rec[0].info;
            memcpy(info, from, 0xF0);
            roster |= (info->id & 0xF) << (j * 4);
            break;
        }
        roster |= (((NetMiniData *)at->rec[0].info)->id & 0xF) << (j * 4);
    }
    if (D_008B90A3[0] == 0) {
        if (D_0062EB7E[0] != 0) {
            roster |= D_003065A1[0] == 2 ? 0x20000 : 0x10000;
            roster |= D_00306645[0] << 20;
            cnLBS_Set_RoomProperty(roster, 0);
        }
        activate_lobby_avatar_slot(-1, *id, 1);
    }
}

/* Takes the member who left off the list, moving the ones below up a place. In a room of our own it then sends the
   new roster word to the lobby.
   File 1 JP/US only.
   File 1 only. */
void Room_RemoveLeaver(void) {
    struct {
        char name[280];
    } leaver;
    s32 who;
    NetListedView *to;
    s32 i;
    u32 roster;
    u8 *info;
    s32 j;
    u16 host = 0;
    NetListedView *at;
    NetListedView *from;

    if (D_008B90A3[0] == 0) {
        if (gNetFront[0] != 13) {
            return;
        }
    } else if (gNetFront[0] != 4) {
        return;
    }
    cnLBS_Get_RoomLeaveUser(leaver.name);
    who = 0xFF;
    for (i = 0; i < 4; i++) {
        at = SHIFTED(i);
        if (strcmp(at->rec[0].name, leaver.name) == 0) {
            info = at->rec[0].info;
            who = ((NetMiniData *)info)->id;
            host = ((NetMiniData *)info)->unkD0;
            memset(at->rec[0].name, 0, NET_ID_LEN);
            memset(at->rec[0].unk288, 0, 0x10);
            memset(info, 0, 0xF0);
            break;
        }
    }
    for (j = i + 1; i < 4; i++, j++) {
        from = SHIFTED(j);
        to = SHIFTED(i);
        strcpy(to->rec[0].name, from->rec[0].name);
        strcpy(to->rec[0].unk288, from->rec[0].unk288);
        memcpy(to->rec[0].info, from->rec[0].info, 0xF0);
    }
    memset(VIEW->rec[3].name, 0, NET_ID_LEN);
    memset(VIEW->rec[3].unk288, 0, 0x10);
    memset(VIEW->rec[3].info, 0, 0xF0);
    if (D_0062EB7E[0] == 0 && host != 0) {
        extern char D_us_00621570[];
        gNetFront[0x459] = 1;
        memset(&gNetFront[0x5D0], 0, 0x300);
        strcpy((char *)&gNetFront[0x5D0], D_us_00621570);
        return;
    }
    roster = 0;
    if (D_008B90A3[0] == 0) {
        if (D_0062EB7E[0] != 0) {
            for (i = 0; i < 4; i++) {
                if (VIEW->rec[i].unk288[0] != 0) {
                    roster |= (((NetMiniData *)VIEW->rec[i].info)->id & 0xF) << (i * 4);
                }
            }
            roster |= D_003065A1[0] == 2 ? 0x20000 : 0x10000;
            roster |= D_00306645[0] << 20;
            cnLBS_Set_RoomProperty(roster, 0);
        }
        if (who != 0xFF) {
            clear_lobby_avatar(-1, who);
        }
    }
    memset(&VIEW->picked, 0, sizeof(NetRoomRec));
}
#endif
