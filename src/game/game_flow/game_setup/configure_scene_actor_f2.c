// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > game setup > configure_scene_actor_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 sets up a character for a scene. */

#include "common.h"
#include "configure_scene_actor_f2.h"

/* Sets up a character of a scene: takes over the player who plays that character when there is one, and clears the

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0xB0]; u8 v[1]; } f_D_3618D0;
} D_00360010;
#undef D_3618D0
#define D_3618D0 (D_00360010.f_D_3618D0.v)
   player's own model.
   File 2 only. */
void configure_scene_actor(ScenePlayer *o, ScenePlace *slot, s8 kind) {
    s32 i = 0;
    s32 wanted;
    s8 found = -1;
    u8 keep;
    wanted = o->character;

    for (; i < 8; i++) {
        if (gMsgWork.chr[i] == o->character) {
            slot->how = 0;
            keep = o->kind;
            memcpy(o, &gPlayers[i], 0x1100);
            o->kind = keep;
            found = i;
            goto taken;
        }
    }
    slot->how = 1;
taken:
    o->active = 1;
    o->visible = 0;
    o->act[0] = 6;
    o->act[3] = 0;
    o->act[2] = 0;
    o->act[1] = 0;
    o->unkB50 = 0;
    o->npcModel = 0;
    o->character = wanted;
    o->room = D_003137BC[0];
    memset(o->unkB54, 0, 0x50);
    slot->state = 0;
    slot->actor = o;
    slot->kind = kind;
    o->form = kind;
    slot->index = found;
    if (found != -1 && slot->kind == 1) {
        slot->how = 1;
        CharModel_ClearSlot(found, (DrawObjFull*)&gPlayers[found]);
        D_3618D0[found] = 0xFF;
    }
}
