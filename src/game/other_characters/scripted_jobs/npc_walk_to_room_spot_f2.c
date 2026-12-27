// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > other characters > scripted jobs > npc_walk_to_room_spot_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* A scripted walk of File 2. */

#include "common.h"
#include "npc_walk_to_room_spot_f2.h"

u8 D_0074ED30[32] = {
    0, 0xB0, 0xF4, 0x45, 0, 0x80, 0xBB, 0x44, 0, 0xE0, 0x5D, 0x45, 0, 0x0C, 0x5A, 0x46,
    0, 0,    0xC8, 0x43, 0, 0x80, 0x59, 0x45, 0, 0,    0,    0,    0, 0,    0,    0,
};

/* Walks to the spot of the room, one for room 0x41 and one for the others, for as long as a scripted action does not

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x4]; u8 v[1]; } f_D_0074ED34;
    struct { u8 _pad[0x8]; u8 v[1]; } f_D_0074ED38;
} D_0074ED30;
#undef D_0074ED34
#define D_0074ED34 (D_0074ED30.f_D_0074ED34.v)
#undef D_0074ED38
#define D_0074ED38 (D_0074ED30.f_D_0074ED38.v)
   hold it.
   File 2 only. */
void Npc_WalkToRoomSpot(ActorF2 *a) {
    u16 i;
    s32 off;

    i = 0;
    if (a->room == 0x3F) {
        i = 0;
    }
    if (a->room == 0x41) {
        i = 1;
        a->unkBB8 |= 0x4000;
    }
    off = i * 0xC;
    a->unk113C[0] = *(f32 *)(D_0074ED30 + off);
    a->unk113C[1] = *(f32 *)(D_0074ED34 + off);
    a->unk113C[2] = *(f32 *)(D_0074ED38 + off);
    Npc_WalkTo((Npc *)a, a->unk113C);
    ActorF2_EnterState(a, 1);
    if (a->unkBB8 & 0x08000000) {
        a->unkFD3 = 0;
    }
}
