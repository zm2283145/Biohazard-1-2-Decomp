/* FILE 1 ONLY | online > lobby > talking to the server > lobby_events_f1.c */
/* NETWK.BIN, File 1: handlers of the lobby's pushed events: a received message and a room member leaving
   (File 2's lobby_events_f2.c has the same handlers with other data).
 * Each function stands alone; read them in any order. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"

extern s8 gNetFront[];
extern s32 D_003065F4[];
extern char D_0063194C[], D_00631954[];
extern u8 D_00631968[];

void cnLBS_Get_RoomLeaveUser(char *);
void cnLBS_Get_RecvMessage(char *, char *, char *);
int find_first_name_row(void *, s32, char *);
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, unsigned int);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);

/* a received message as cnLBS_Get_RecvMessage fills it */
typedef struct {
    char id[8];                     /* 0x00 */
    char name[0x14];                /* 0x08 */
    char text[0x80];                /* 0x1C */
} F1Recv; /* 0x9C */

/* the front-end work: the log of received messages starts at 0x984, 0x9D bytes each */
typedef struct { u8 b[0x9D]; } F1Line;
typedef struct { u8 pad[0x984]; F1Line line[9]; } F1Work;

extern u8 D_008B5440[];
extern char D_0062EBB5[], D_0062EBBD[], D_0062EBD1[];
extern s8 D_0062EBB1[], D_0062EBB2[], D_0062EBB3[], D_0062EBB4[];
extern u8 D_0062EBB0[];

/* one text line of a lobby layout table: size, colour, position and the string pointer */
typedef struct {
    s8 end;                         /* 0x00 */
    s8 size;                        /* 0x01 */
    s8 color;                       /* 0x02 */
    u8 pad3;
    s16 x;                          /* 0x04 */
    s16 y;                          /* 0x06 */
    char *text;                     /* 0x08 */
} LobbyTextEnt; /* 0xC */

/* the last line of a table: carries the status text and its style */
typedef struct {
    LobbyTextEnt e;
    u8 padC;
    s8 size;                        /* 0x0D */
    s8 color;                       /* 0x0E */
    u8 padF[5];
    char *text;                     /* 0x14 */
} LobbyTextEndEnt;

/* the lobby layout screen's work */
typedef struct {
    u8 unk0;
    s8 unk1;
    u8 kind;                        /* 0x02 */
    s8 show;                        /* 0x03 */
    s8 step;                        /* 0x04 */
    s8 unk5;
    u8 pad6[0x1C];
    u16 unk22;
    u8 pad24[8];
    u32 unk2C;
    s32 unk30;
} LobbyLayoutWork;

extern LobbyTextEnt *D_005DD7C0[];
extern char **D_005DE1E0[], **D_005DE248[], **D_005DE24C[];
extern char D_005F2A18[], D_005FFF42[];
extern u8 D_0062DCF0[];
extern volatile s8 D_0062E66D[], D_0062E66E[];
extern s8 gLobbySelection[];

void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
void Text_WidenToDoubleByte(u8 *src, u8 *dst);
void release_overlay_callback_record(void *);
int sprintf(char *, const char *, ...);
unsigned int strlen(const char *);

/* Draws the windows for choosing and confirming the player's ID and handle name: their rows of text ("ID:", "HN:",
   and 未登録, "not registered", for an empty one), then the status line.
   File 1 only. */
void draw_id_and_handle_windows(LobbyLayoutWork *w);
#ifdef NON_MATCHING   /* 331 of 331 instructions: the original leaves several delay slots empty in the first two cases and repeats the step+1 word, which this build fills */
void draw_id_and_handle_windows(LobbyLayoutWork *w) {
    LobbyTextEnt *e;
    u8 *rec;
    s8 *sel;
    char buf[0x50];
    s32 i;
    s64 c;
    s32 x;

    switch (w->step) {
    case 2:
        release_overlay_callback_record(w);
        break;
    case 0:
        w->step++;
        if (w->unk22 == 0x25) {
            w->unk2C = 0xFF000000;
        }
        if (w->kind != 8 && w->kind != 5) {
            w->unk30 = 1;
        }
    case 1:
        if (D_0062E66D[0] == 0x4C) {
            w->step++;
            w->unk5 = 0;
            if (D_0062E66D[0] != -1) {
                D_0062E66E[0] = 0;
            }
        } else if (w->show != 0) {
            for (e = D_005DD7C0[w->kind];; e++) {
                ui_draw_set_size(e->size);
                ui_draw_set_color(e->color);
                draw_lobby_text(e->x, e->y, 2, e->text);
                if (e->end != 0) {
                    break;
                }
            }
            rec = D_0062DCF0;
            sel = gLobbySelection;
            switch (w->kind) {
            case 9:
                w->unk1 = 0;
                ui_draw_set_size(0x14);
                for (i = 0; i < 3; i++) {
                    c = 0xE;
                    if (sel[6] == i) {
                        c = 0xF;
                    }
                    ui_draw_set_color(c);
                    draw_lobby_text(0xA0, i * 0x38 + 0x5E, 2, *D_005DE248[0]);
                    ui_draw_set_color(0x10);
                    if (rec[i *8 + 4] == 0) {
                        draw_lobby_text(0xC8, i * 0x38 + 0x5E, 2, *D_005DE1E0[0]);
                    } else {
                        draw_lobby_text(0xC8, i * 0x38 + 0x5E, 2, (char *)rec +i * 8 + 4);
                    }
                    ui_draw_set_color(c);
                    draw_lobby_text(0x118, i * 0x38 + 0x5E, 2, *D_005DE24C[0]);
                    ui_draw_set_color(0x11);
                    if (rec[i *0x14 + 0x24] == 0) {
                        draw_lobby_text(0x140, i * 0x38 + 0x5E, 2, *D_005DE1E0[0]);
                    } else {
                        draw_lobby_text(0x140, i * 0x38 + 0x5E, 2, (char *)rec +i * 0x14 + 0x24);
                    }
                }
                break;
            case 1:
                ui_draw_set_size(0x14);
                ui_draw_set_color(0);
                Text_WidenToDoubleByte((char *)rec +sel[6] * 8 + 4, buf);
                draw_lobby_text(0xC5, 0x5E, 2, buf);
                ui_draw_set_color(0x11);
                draw_lobby_text(0xC5, 0x86, 2, (char *)rec +sel[6] * 0x14 + 0x24);
                break;
            case 2:
                ui_draw_set_size(0x14);
                ui_draw_set_color(0);
                Text_WidenToDoubleByte((char *)rec +sel[6] * 8 + 4, buf);
                draw_lobby_text(0xC5, 0x5E, 2, buf);
                ui_draw_set_color(0x11);
                Text_WidenToDoubleByte((char *)rec +sel[6] * 0x14 + 0x24, buf);
                draw_lobby_text(0xC5, 0x86, 2, buf);
                break;
            case 3:
                ui_draw_set_color(0);
                draw_lobby_text(0xC0, 0x90, 2, (char *)rec +sel[6] * 0x14 + 0x24);
                break;
            case 7:
                ui_draw_set_color(0);
                draw_lobby_text(0xC0, 0x90, 2, (char *)rec +sel[6] * 0x14 + 0x24);
                break;
            case 8:
                ui_draw_set_color(((LobbyTextEndEnt *)e)->color);
                ui_draw_set_size(((LobbyTextEndEnt *)e)->size);
                sprintf(buf, D_005F2A18, ((LobbyTextEndEnt *)e)->text, D_005FFF42);
                x = 0x140 - (s32)(strlen(buf) >> 1) * 0x14 / 2;
                draw_lobby_text(x, 0xD3, 2, ((LobbyTextEndEnt *)e)->text);
                ui_draw_set_color(0x12);
                draw_lobby_text(x + ((LobbyTextEndEnt *)e)->size / 2 * 0xB, 0xD3, 2, D_005FFF42);
                break;
            }
        }
        break;
    }
}
#endif

/* A message from another player: unless the sender is in D_008B5440, moves the kept message lines down one (up to 8)
   and puts the new one first. D_008B5440 holds up to 30 senders whose messages are not kept; the player adds a
   message's sender to it after a yes/no question (add_name_to_first_free_slot), so it works as a block list.
   File 1 only. */
void func_0054DA20(NET_RES(res)) {
    NET_RES_TAKE(res)
    F1Recv m;
    s32 j;
    s32 i;

    memset(&m, 0, sizeof(m));
    cnLBS_Get_RecvMessage(m.id, m.name, m.text);
    if (find_first_name_row(D_008B5440, 0x1E, m.id) == -1) {
        for (j = 6, i = 7; i > 0; i--, j--) {
            ((F1Work *)gNetFront)->line[i] = ((F1Work *)gNetFront)->line[j];
        }
        strncpy(D_0062EBB5, m.id, 8);
        strncpy(D_0062EBBD, m.name, 0x10);
        strncpy(D_0062EBD1, m.text, 0x80);
        D_0062EBB4[0] = 1;
        D_0062EBB2[0] = -0x20;
        D_0062EBB1[0] = 1;
        D_0062EBB3[0] = 1;
        D_0062EBB0[0]++;
        if (D_0062EBB0[0] > 8) {
            D_0062EBB0[0] = 8;
        }
    }
}

/* the front-end work seen from room i * 0x3A8 on: one of the four rooms it lists */
typedef struct {
    u8 unk0[0x2C24];
    char id[8];                     /* 0x2C24 */
    char name[0x14];                /* 0x2C2C */
    u8 data[0xF0];                  /* 0x2C40 */
} F1RoomAt;
#define F1_ROOM(i) ((F1RoomAt *)(gNetFront + (i) * 0x3A8))

/* A member leaving the room (screen 0xE): removes it from the room's member list and from the 0x820-byte records at
   0xD8588 of the data D_003065F4 points to, closing the gap.
   File 1 only. */
void func_0054E9D0(NET_RES(res)) {
    NET_RES_TAKE(res)
    char id[0x110];
    s32 i;
    s32 j;
    u8 *p;
    u8 *q;

    if (gNetFront[0] == 0xE) {
        cnLBS_Get_RoomLeaveUser(id);
        for (i = 0; i < 4; i++) {
            F1RoomAt *r = F1_ROOM(i);

            if (strcmp(r->id, id) == 0) {
                memset(r->id, 0, 8);
                memset(r->name, 0, 0x10);
                memset(r->data, 0, 0xF0);
                break;
            }
        }
        for (j = i + 1; i < 4; i++, j++) {
            F1RoomAt *from = F1_ROOM(j);
            F1RoomAt *to = F1_ROOM(i);

            strcpy(to->id, from->id);
            strcpy(to->name, from->name);
            memcpy(to->data, from->data, 0xF0);
        }
        memset(D_0063194C, 0, 8);
        memset(D_00631954, 0, 0x10);
        memset(D_00631968, 0, 0xF0);
        p = (u8 *)(D_003065F4[0] + 0xD8588);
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
        memset((u8 *)(D_003065F4[0] + 0xD8588) + 0x1860, 0, 0x820);
    }
}

/* one line of a modal's text table: drawn while its kind is 0, then the terminating line is drawn too */
typedef struct {
    s8 kind;        /* 0x0 */
    s8 pad1;
    s8 style;       /* 0x2 */
    s8 pad3;
    s16 x;          /* 0x4 */
    s16 y;          /* 0x6 */
    char *text;     /* 0x8 */
} F1ModalLine;

extern F1ModalLine *D_005DD390[];
extern char *D_005DF1FC[];
extern char D_005F2B08[];

void set_text_cell_20(f32, f32);
void set_lobby_text_colour(s32);
void Lobby_DrawTextAlignedPlain(s32, s32, u8, char *);
int sprintf(char *, const char *, ...);

/* A text line drawn above its place in the table.
   File 1 only. */
static inline f32 Raised(f32 y, f32 d) {
    return y + d;
}

/* Draws the text of the message box with the given number, then the extra lines of the boxes that have them.
   File 1 only. */
void draw_message_box_text(s64 modal) {
    F1ModalLine *l;
    u8 idx;
    s8 id;
    char buf[8];

    if (modal != 0) {
        set_text_cell_20(1.0f, 1.0f);
        idx = modal;
        id = modal; /* match: the signed copy is taken before the table lookup */
        l = D_005DD390[idx];
        if (id != 0x18 && id != 0x51) {
            while (!l->kind) {
                set_lobby_text_colour(l->style);
                Lobby_DrawTextAlignedPlain(l->x, Raised(l->y, -20.0f), 2, l->text);
                l++;
            }
            set_lobby_text_colour(l->style);
            Lobby_DrawTextAlignedPlain(l->x, Raised(l->y, -20.0f), 2, l->text);
        }
        switch (idx) {
        case 0x31:
        case 0x32:
        case 0x1D:
        case 0x23:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x58:
        case 0x69:
        case 0x6C:
        case 0x6F:
        case 0x6E:
        case 0x70:
        case 0x6A:
        case 0x6B:
            set_lobby_text_colour(l[1].style);
            Lobby_DrawTextAlignedPlain(l[1].x + 0xBE, Raised(l[1].y, -20.0f), 2, D_005DF1FC[0]);
            break;
        case 0x2C:
        case 0x72:
            set_lobby_text_colour(l[1].style);
            Lobby_DrawTextAlignedPlain(l[1].x + 0xBE, Raised(l[1].y, -20.0f), 2, D_005DF1FC[0]);
            set_lobby_text_colour(l[2].style);
            Lobby_DrawTextAlignedPlain(l[2].x + 0xBE, Raised(l[2].y, -20.0f), 2, D_005DF1FC[0]);
            break;
        case 0x2D:
            set_lobby_text_colour(l[1].style);
            Lobby_DrawTextAlignedPlain(l[1].x + 0xBE, Raised(l[1].y, -20.0f), 2, D_005DF1FC[0]);
            memset(buf, 0, 8);
            sprintf(buf, D_005F2B08, 0x7B);
            set_lobby_text_colour(l[2].style);
            Lobby_DrawTextAlignedPlain(l[2].x + 0xBE, Raised(l[2].y, -20.0f), 2, buf);
            break;
        }
    }
}
