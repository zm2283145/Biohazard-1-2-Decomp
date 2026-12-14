/* GAME.BIN (File 1 only): a scripted relocation and the scenario flag writer. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad[0xFB7];
    u8 held;
    s8 heldB;
    u8 pad2[0xFD2 - 0xFB9];
    u8 phase;
} ScenView;
typedef struct {
    u8 unk0;
    s8 unk1;
    u8 pad2[6];
    Vec3 pos;
    s16 unk14;
    u8 pad16[0x28 - 0x16];
    s32 unk28;
    u8 pad2C[0x78 - 0x2C];
} NpcRec78;
extern Vec3 D_006FBB68;
extern NpcRec78 D_003614F0[];
extern u8 D_0071A030[];
extern s8 D_006E57D0[];
extern s8 D_006E57E0[];
void EvFlag_PutAsOurs(s32 id, s32 on);

/* Scripted relocation: phase 0 holds the actor (action bytes cleared) and starts its turn, phase 1 waits for the
   0xFCC flag to drop and hides it, phase 2 moves it to the fixed position D_006FBB68 with heading -0x4370 and
   mirrors that into its D_003614F0 record (kind 0x4C). */
void rotate_then_relocate_actor(Thing *t) {
    Vec3 dest = D_006FBB68;
    ScenView *v = (ScenView *)t;
    NpcRec78 *r = &D_003614F0[FIELD(t, u8, 0xFB5)];

    switch (v->phase) {
    case 0:
        if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
            if (v->held != 3) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->heldB = 0;
            }
            v->held = 3;
            t->visible = 1;
        }
        v->phase++;
        FIELD(t, s8, 0xFCC) = 1;
        FIELD(t, s16, 0xFF4) = 0x4000;
        return;
    case 1:
        if (FIELD(t, s8, 0xFCC) == 0) {
            v->phase++;
            t->visible = 0;
            return;
        }
        break;
    case 2:
        *(Vec3 *)t->pos = dest;
        v->phase++;
        r->pos = *(Vec3 *)t->pos;
        t->rot[1] = -0x4370;
        r->unk14 = -0x4370;
        r->unk1 = 0x4C;
        r->unk28 = 0;
        break;
    case 3:
        break;
    }
}

/* Looks up the roster record's scenario flag id (table D_006E57E0 by its sub-index and the D_006E57D0 slot) and
   sets it through EvFlag_PutAsOurs with on. */
void write_actor_roster_status_selected_scenario_flag_candidate(s32 idx, s32 on) {
    u8 *rec = D_0071A030 + (idx & 0xFF) * 0x60;
    s8 k = D_006E57D0[rec[0x22]];

    if (k >= 0) {
        EvFlag_PutAsOurs(D_006E57E0[rec[0x29] + (s8)(s32)k * 4], on);
    }
}
