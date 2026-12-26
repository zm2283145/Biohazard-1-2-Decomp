// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > placement > placement_load_enemy_list_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Which enemies File 2 puts into its rooms. */

#include "common.h"
#include "placement_load_enemy_list_f2.h"

/* Loads the scenario's list of enemies and sets up those that belong to the difficulty and to the chance of this game:
   place, health and way.
   File 2 only. */
void Placement_LoadEnemyList(void) {
    char name[256];
    s16 i;
    EnemySetRow *s;
    u8 diff;
    EnemyListRow *r;
    s16 count;
    u16 slot;
    u16 room;
    u16 variant;
    s16 n;
    s32 v;
    s32 *base;

    memset(gEnemySets, 0, 0x6000);
    for (i = 0; i < 256; i++) {
        gEnemySetTimer[i] = 0xFF;
    }
    base = (s32 *)gOptionsWorkMemory[0];
    for (i = 0; i < 256; i++) {
        name[i] = 0;
    }
    if (is_session_offline() == 1) {
        sprintf(name, D_0070BFB0, gOptionsScenario[0]);
    } else {
        sprintf(name, D_0070BFE0, gOptionsScenario[0]);
    }
    if (gfx_decode_image_dispatch(name, (void *)base, 0x10001, 0) == 0) {
        return;
    }
    diff = 1;
    diff <<= gGameDifficulty[0];
    base += base[0] / 4;
    r = (EnemyListRow *)base;
    for (i = 0; i < 128; i++) {
        D_007200B0[i] = 0;
        D_00720030[i] = 0;
    }
    n = 0;
    count = 0;
    room = 0xFF;
    slot = random_number(0) & 7;
    v = random_number(2) & 3;
    if (is_session_offline() == 1) {
        v = gGameDifficulty[0] & 3;
    }
    variant = Enemy_GetBitMask((s32)v);
    while (r->unk02 != 0xFF) {
        if ((r->unk1E & variant) == 0) {
            r++;
            continue;
        }
        if ((r->unk49 & diff) == 0) {
            r++;
            continue;
        }
        s = &gEnemySets[n];
        s->unk00 = count;
        s->unk27 = count;
        s->unk02 = r->unk02;
        s->pos[0] = (s32)(f32)r->pos[0];
        s->pos[1] = (s32)(f32)r->pos[1];
        s->pos[2] = (s32)(f32)r->pos[2];
        s->unk08 = r->unk08;
        s->unk0C = r->unk0C;
        s->unk03 = r->unk03;
        s->unk04 = r->unk22;
        s->unk05 = r->unk04;
        s->unk22 = r->unk1C;
        s->unk29 = r->unk1F;
        s->unk2A = r->unk20;
        s->unk2B = r->unk05;
        s->unk3A = r->unk21;
        s->unk2D = r->unk23;
        s->unk41 = r->unk24;
        s->unk43 = r->unk25;
        s->unk44 = r->unk26;
        s->unk45 = 0;
        for (i = 0; i < 10; i++) {
            s->unk2F[i] = r->unk27[i];
        }
        if (r->unk33 <= 7) {
            switch (Session_IsOfflineGame()) {
            case 0:
                s->hpMax = s->hp = D_00735310[s->unk02][gGameDifficulty[0] & 3][r->unk33];
                break;
            default:
                s->hpMax = s->hp = D_00736390[s->unk02][gGameDifficulty[0] & 3][r->unk33];
                break;
            }
        } else {
            s->hpMax = s->hp = 0x7FFF;
        }
        s->unk3C = r->unk44;
        s->unk20 = r->unk3A;
        s->unk26 = r->unk1D;
        s->unk46 = r->unk31;
        s->unk47 = r->unk32;
        s->unk48 = r->unk34;
        s->unk49 = r->unk35;
        s->unk4A = r->unk36;
        s->unk4B = r->unk37;
        s->unk4C = r->unk38;
        s->unk4D = r->unk39;
        s->unk4E = r->unk3B;
        s->unk4F = r->unk3C;
        s->unk50 = r->unk3D;
        s->unk51 = r->unk3E;
        s->unk52 = r->unk3F;
        s->unk53 = r->unk40;
        s->unk55 = r->unk42;
        s->unk56 = r->unk43;
        s->unk57 = r->unk45;
        s->unk58 = r->unk46;
        s->unk59 = r->unk47;
        if (s->unk57 != 0) {
            s->unk57 += 0x31;
        }
        if (s->unk58 != 0) {
            s->unk58 += 0x31;
        }
        if (s->unk59 != 0) {
            s->unk59 += 0x31;
        }
        s->unk5A = r->unk48;
        s->unk5B = r->unk49;
        s->unk5C = D_00249F98[r->unk4A];
        s->unk5D = r->unk4B;
        s->unk5E = r->unk4D;
        if (r->unk1C != room) {
            room = r->unk1C;
            D_007200B0[room] = n;
        }
        s->unk00 = n;
        if (s->unk26 != 0) {
            Room_RegisterActor(2, n);
        }
        if (s->unk02 == 0x12 && s->unk03 == 1) {
            s->unk20 = s->unk2F[0] + 1;
        }
        D_00720030[room]++;
        r++;
        n++;
        count++;
        s->unk42 = slot;
        slot++;
        slot &= 7;
        if (s->unk26 != 0) {
            Enemy_FindRouteIndex(s);
        }
    }
    D_0049135E[0] = n;
    func_1B2A80();
}
