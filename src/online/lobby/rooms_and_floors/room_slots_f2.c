/* FILE 2 ONLY | online > lobby > rooms and floors > room_slots_f2.c */
/* NETWK.BIN, File 2: the room screen's member line, slot widgets, their counts and the blinking cursor. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#define NULL 0

extern s8 gNetFront[];
extern u8 D_0062E235[], D_0062EE35[];
extern u16 D_0062E682[];
extern s16 D_0062E322[], D_0062E234[];
extern s8 D_0062E24A[][4], D_0062E24B[][4];
extern u8 D_0062E24C[][4];
extern u16 f2_D_005EBF90[][2], D_005EBF92[][2], D_005EBFA0[];
extern u16 D_005EBFAE[];
extern char D_005FD340[], D_005FD348[];  /* "%s%s", "№%02d" ("No.%02d") */
extern char **D_005DCED8[];
extern char *D_005DE358[];
extern f32 kTwoPi;           /* match: the float literal in small data, kept as data */

NetWidget *allocate_first_free_overlay_callback(void);
void release_overlay_callback_record(void);
void ui_task_anim_reset(NetWidget *);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
int sprintf(char *, const char *, ...);
char *get_scenario_name(u8);
char *get_alternate_character_name(s32);
s32 lookup_id_to_index(u8);
f32 flSin(f32);
void RoomSlots_Blink(NetWidget *w);

u16 f2_D_005EBF90[4][2] = {
    { 80, 320 },
    { 80, 352 },
    { 0, 0 },
    { 0, 0 },
};

/* Widget task: draws the heading and the chosen member's name (with its title), until
   the screen closes it.
   File 2 only. */
void RoomSlots_DrawMember(NetWidget *w) {
    char buf[0x80];

    if (*(u8 *)w->unk10 != 0) {
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
#ifdef VERSION_F2_PAL
        draw_lobby_text(0x93, 0xB0, 3, PalLobby_GetText8(0x5E));
#else
        draw_lobby_text(0xA0, 0xB0, 3, *D_005DCED8[0]);
#endif
        if (D_0062E24A[D_0062E234[0]][0] == 0) {
            char *name;

            if ((name = get_scenario_name(D_0062E24C[D_0062E234[0]][0])) != NULL) {
                s8 n = D_0062E24B[D_0062E234[0]][0];

                if (n != 0) {
                    sprintf(buf, D_005FD340, name, D_005DE358[(s8)(s32)n]);
                    draw_lobby_text(0x11C, 0xC4, 3, buf);
                } else {
                    draw_lobby_text(0x11C, 0xC4, 3, name);
                }
            }
        } else {
            s32 i = (u16)lookup_id_to_index(D_0062E24C[D_0062E234[0]][0]);

            if (i >= 0) {
                char *s;

                if ((s = get_alternate_character_name(i)) != NULL) {
                    draw_lobby_text(0x11C, 0xC4, 3, s);
                }
            }
        }
    } else {
        release_overlay_callback_record();
    }
}

/* Widget task: a blinking mark whose transparency follows a sine wave, starting over when asked.
   File 2 only. */
void RoomSlots_DrawBlinkMark(NetWidget *w) {
    f32 a;

    if (*(u8 *)w->unk10 == 0) {
        release_overlay_callback_record();
        return;
    }
    switch (w->step) {
    case 0:
        w->step++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->fadeSpeed = 0;
        w->colour = -1;
        w->flags |= 0x80;
        if (w->channel == 0) {
            w->x = 0x100;
        } else {
            w->x = 0x168;
        }
        w->y = 0xC0;
    case 1:
        w->fadeSpeed = (u16)w->fadeSpeed + 0x400;
        w->fadeSpeed = (u16)w->fadeSpeed & 0x7FFF;
        if (w->unk9 != 0) {
            w->fadeSpeed = 0x4000;
            w->unk9 = 0;
        }
        a = 255.0f * flSin(kTwoPi * (f32)(s32)(u16)w->fadeSpeed / 65536.0f);
        w->colour &= 0xFFFFFF;
        w->colour |= (u32)a << 24;
        break;
    }
}

/* the slots' three picture numbers, as the data at f2_D_0024AB18 holds them (6 bytes) */
typedef struct { u16 unk[3]; } F2SlotPics;
extern F2SlotPics f2_D_0024AB18;
void RoomSlots_DrawSlot(NetWidget *w);
void RoomSlots_DrawCount(NetWidget *w);

/* Opens the room screen's three slot widgets and then its two count widgets, once per visit.
   File 2 only. */
void RoomSlots_Build(void) {
    F2SlotPics pics = f2_D_0024AB18;
    s32 i;
    s32 j;
    NetWidget *w;
    u16 *row;
    s32 pic;

    if (D_0062EE35[0] == 0) {
        D_0062EE35[0] = 1;
        for (i = 0; i < 3; i++) {
            w = allocate_first_free_overlay_callback();
            if (w == NULL) {
                return;
            }
            w->inUse = 1;
            w->drawn = 1;
            w->task = RoomSlots_DrawSlot;
            pic = i * 2;
            pic = *(u16 *)((u8 *)pics.unk + pic);
            w->pic = pic;
            row = f2_D_005EBF90[i];
            w->x = row[0];
            w->y = row[1];
            w->unk3 = i;
        }
        for (j = 0; j < 2; j++) {
            w = allocate_first_free_overlay_callback();
            if (w == NULL) {
                return;
            }
            w->inUse = 1;
            w->drawn = 1;
            w->task = RoomSlots_DrawCount;
            w->unk3 = j;
        }
    }
}


/* Widget task of one of the three slots; the third slot blinks and moves to the chosen row.
   File 2 only. */
void RoomSlots_DrawSlot(NetWidget *w) {
    NetFrontWork *front = (NetFrontWork *)gNetFront;

    if (D_0062E235[0] != 0) {
        release_overlay_callback_record();
        return;
    }
    switch (w->step) {
    case 0:
        w->drawn = 1;
        w->step++;
        if (w->unk3 == 2) {
            ui_task_anim_reset(w);
        }
    case 1:
        if (w->unk3 == 2) {
            RoomSlots_Blink(w);
            w->unk30 = 1;
            w->x = f2_D_005EBF90[front->unk444F2[0]][0];
            w->y = D_005EBF92[front->unk444F2[0]][0];
        }
        break;
    }
}

/* Widget task of the slot counts: widget 0 marks the next free place, widget 1 prints the count.
   File 2 only. */
void RoomSlots_DrawCount(NetWidget *w) {
    char buf[0x80];

    if (D_0062E235[0] != 0) {
        D_0062EE35[0] = 0;
        release_overlay_callback_record();
        return;
    }
    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        if (w->unk3 == 0) {
            ui_task_anim_reset(w);
            w->pic = 0x123;
        }
    case 1:
        if (w->unk3 == 0) {
            RoomSlots_Blink(w);
            if (D_0062E682[0] >= 4) {
                w->drawn = 0;
            } else {
                w->drawn = 1;
            }
            w->x = (D_0062E322[0] - 1) * 0x46 + 0xBA;
            w->y = 0x138;
            /* match: read through the front work; by D_0062E682 mwcc reuses the compare's load */
            w->pic = D_005EBFA0[((NetF2Work *)gNetFront)->unk456];
        } else {
            w->pic = 0x11F;
            w->x = D_005EBFAE[D_0062E322[0]] - 0x10;
            w->y = 0x170;
            ui_draw_set_size(0x12);
            ui_draw_set_color(0);
            sprintf(buf, D_005FD348, D_0062E682[0]);
            draw_lobby_text(D_005EBFAE[D_0062E322[0]], 0x178, 0, buf);
        }
        break;
    }
}

/* Advances the blink: the mark's transparency follows a sine wave, from the top again when asked.
   File 2 only. */
void RoomSlots_Blink(NetWidget *w) {
    f32 a;

    w->fadeSpeed = (u16)w->fadeSpeed + 0x400;
    w->fadeSpeed = (u16)w->fadeSpeed & 0x7FFF;
    if (w->unk9 != 0) {
        w->fadeSpeed = 0x4000;
        w->unk9 = 0;
    }
    a = 255.0f * flSin(kTwoPi * (f32)(s32)(u16)w->fadeSpeed / 65536.0f);
    w->colour &= 0xFFFFFF;
    w->colour |= (u32)a << 24;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u16 D_005EBFA0[48] = {
    281, 281, 282, 283, 284, 0, 0, 0, 216, 288, 360, 432, 504, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_005FD340[] = "%s%s";

char D_005FD348[] = "\207]%02d";
