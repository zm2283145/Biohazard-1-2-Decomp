/* BOTH GAMES | game > enemies > placement > placement_enemy_list.c */
/* Reading the scenario's list of enemies from the disc into gEnemySets, the table of enemy sets. */

#define ROOM_ENTITY_ID_IS_INT
#include "common.h"
#include "options.h"
#include "gamedecl.h"

/* Offline and online placements for the selected scenario. */
char D_0070BFB0[] = "data/rom/scene/em_set/sgl_e%03d.emd";
char D_0070BFE0[] = "data/rom/scene/em_set/e%03d.emd";

/* An enemy in the list file (em_set/e%03d.emd). */
typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02: 0xFF ends the file */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    s32 pos[3];         /* 0x10 */
    u8 room;            /* 0x1C */
    u8 unk1D;
    u8 variant;         /* 0x1E */
    u8 unk1F;
    u8 unk20;
    s8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27[10];       /* 0x27 */
    u8 unk31;
    u8 unk32;
    u8 hpIndex;         /* 0x33 */
    u8 unk34[6];        /* 0x34 */
    u8 unk3A;
    u8 unk3B[6];        /* 0x3B */
    u8 unk41;
    u8 unk42;
    u8 unk43;
    u8 unk44;
    u8 unk45[3];        /* 0x45 */
    u8 unk48;
    u8 difficulties;    /* 0x49: a bit per difficulty */
    u8 unk4A;
    u8 unk4B;
    u8 unk4C[0x60 - 0x4C];
} EnemyRec;             /* 0x60 */

/* An enemy set as it is filled in here (enemy.h's EnemySet is the same record). */
typedef struct {
    s8 index;           /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02 */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    f32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C */
    s16 hpMax;          /* 0x1E */
    u8 unk20;
    u8 unk21;
    u8 room;            /* 0x22 */
    u8 unk23[3];
    u8 unk26;           /* 0x26 */
    s8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F[10];       /* 0x2F */
    s8 unk39;
    s8 unk3A;
    u8 unk3B;
    s16 unk3C;          /* 0x3C */
    u8 unk3E[2];
    s8 unk40;           /* 0x40 */
    u8 unk41;
    s8 unk42;           /* 0x42 */
    u8 unk43;
    u8 unk44;
    s8 unk45;
    u8 unk46;
    u8 unk47;
    u8 unk48[6];        /* 0x48 */
    u8 unk4E[6];        /* 0x4E */
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57[3];        /* 0x57 */
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E[2];
} EnemySlot;            /* 0x60 */

extern EnemySlot gEnemySets[0x100];
extern u8 gEnemySetTimer[0x100];
extern s8 D_007200B0[0x80];         /* each room's first slot */
extern u8 D_00720030[0x80];         /* each room's number of slots */
extern s16 D_006F5EC0[][4][8];      /* hit points by type, difficulty and index */
extern s16 D_006F4F40[][4][8];
extern u8 D_0023AFD0[];
extern s8 D_0048C01E[];

s32 sprintf(char *buf, const char *fmt, ...);
void *memset(void *p, s32 c, u32 n);
u8 test_current_session_mode_equals_one_candidate(void);
void Enemy_FindRouteIndex(EnemySlot *s);
void clear_scene_resource_trackers(void);
s8 *lookup_record_route_sequence_for_type_bank_and_selector_candidate(EnemySlot *s);
s8 find_signed_byte(s8 room, s8 *list);

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Loads the scenario's list of enemies from the disc (e%03d.emd, or sgl_e%03d.emd offline) and copies the enemies
   of this difficulty and game variant into the table of enemy sets, noting where each room's enemies start and how
   many there are.
   match: buf holds the work-memory header pointer before advancing to r so r stays in s5, and the setup loops count
   with n so n takes s0 ahead of variant in s1.
   File 1 only. */
void load_scenario_emd_records_and_expand_selected_spawn_group_candidate(void) {
    char name[0x100];
    u8 diff;
    EnemySlot *s;
    EnemyRec *r;
    s32 *buf;
    s16 count;
    u16 slot8;
    u16 room;
    s16 n;
    u16 variant;
    s16 i;

    memset(gEnemySets, 0, sizeof(gEnemySets));
    for (n = 0; n < 256; n++) {
        gEnemySetTimer[n] = 0xFF;
    }
    buf = (s32 *)gOptions.workMemory;
    for (n = 0; n < 256; n++) {
        name[n] = 0;
    }
    if (is_session_offline() == 1) {
        sprintf(name, D_0070BFB0, gOptions.scenario);
    } else {
        sprintf(name, D_0070BFE0, gOptions.scenario);
    }
    if (gfx_decode_image_dispatch(name, buf, 0x10001, 0) == 0) {
        return;
    }
    diff = 1;
    diff <<= gGameDifficulty[0];
    buf += *buf / 4;
    r = (EnemyRec *)buf;
    for (n = 0; n < 128; n++) {
        D_007200B0[n] = 0;
        D_00720030[n] = 0;
    }
    n = 0;
    count = 0;
    room = 0xFF;
    slot8 = random_number(0) & 7;
    variant = random_number(2) & 3;
    if (is_session_offline() == 1) {
        variant = gGameDifficulty[0] & 3;
    }
    while (r->type != 0xFF) {
        if (r->variant != variant) {
            r++;
            continue;
        }
        if (!(r->difficulties & diff)) {
            r++;
            continue;
        }
        s = &gEnemySets[n];
        s->index = count;
        s->unk27 = count;
        s->type = r->type;
        ((s32 *)s->pos)[0] = (s32)(f32)r->pos[0];
        ((s32 *)s->pos)[1] = (s32)(f32)r->pos[1];
        ((s32 *)s->pos)[2] = (s32)(f32)r->pos[2];
        s->unk8 = r->unk8;
        s->unkC = r->unkC;
        s->unk3 = r->unk3;
        s->unk4 = r->unk22;
        s->unk5 = r->unk4;
        s->room = r->room;
        s->unk29 = r->unk1F;
        s->unk2A = r->unk20;
        s->unk2B = r->unk5;
        s->unk3A = r->unk21;
        s->unk2D = r->unk23;
        s->unk41 = r->unk24;
        s->unk43 = r->unk25;
        s->unk44 = r->unk26;
        s->unk45 = 0;
        for (i = 0; i < 10; i++) {
            s->unk2F[i] = r->unk27[i];
        }
        if (r->hpIndex < 8) {
            switch (test_current_session_mode_equals_one_candidate()) {
            case 0:
                s->hpMax = s->hp = D_006F4F40[s->type][gGameDifficulty[0] & 3][r->hpIndex];
                break;
            default:
                s->hpMax = s->hp = D_006F5EC0[s->type][gGameDifficulty[0] & 3][r->hpIndex];
                break;
            }
        } else {
            s->hp = 0x7FFF;
            s->hpMax = 0x7FFF;
        }
        s->unk3C = r->unk44;
        s->unk20 = r->unk3A;
        s->unk26 = r->unk1D;
        s->unk46 = r->unk31;
        s->unk47 = r->unk32;
        s->unk48[0] = r->unk34[0];
        s->unk48[1] = r->unk34[1];
        s->unk48[2] = r->unk34[2];
        s->unk48[3] = r->unk34[3];
        s->unk48[4] = r->unk34[4];
        s->unk48[5] = r->unk34[5];
        s->unk4E[0] = r->unk3B[0];
        s->unk4E[1] = r->unk3B[1];
        s->unk4E[2] = r->unk3B[2];
        s->unk4E[3] = r->unk3B[3];
        s->unk4E[4] = r->unk3B[4];
        s->unk4E[5] = r->unk3B[5];
        s->unk55 = r->unk42;
        s->unk56 = r->unk43;
        s->unk57[0] = r->unk45[0];
        s->unk57[1] = r->unk45[1];
        s->unk57[2] = r->unk45[2];
        if (s->unk57[0] != 0) {
            s->unk57[0] += 0x31;
        }
        if (s->unk57[1] != 0) {
            s->unk57[1] += 0x31;
        }
        if (s->unk57[2] != 0) {
            s->unk57[2] += 0x31;
        }
        s->unk5A = r->unk48;
        s->unk5B = r->difficulties;
        s->unk5C = D_0023AFD0[r->unk4A];
        s->unk5D = r->unk4B;
        if (r->room != room) {
            room = r->room;
            D_007200B0[room] = n;
        }
        s->index = n;
        if (s->unk26 != 0) {
            register_unique_room_entity_kind_and_id_in_first_free_slot(2, n);
        }
        D_00720030[room]++;
        r++;
        n++;
        count++;
        s->unk42 = slot8++;
        slot8 &= 7;
        if (s->unk26 != 0) {
            Enemy_FindRouteIndex(s);
        }
    }
    D_0048C01E[0] = n;
    clear_scene_resource_trackers();
}

/* Stores the position of the enemy's room in its route list, or -1 when it has no route.
   Both games. */
void Enemy_FindRouteIndex(EnemySlot *s) {
    s8 *list;
    s8 r = -1;

    if ((list = lookup_record_route_sequence_for_type_bank_and_selector_candidate(s)) != NULL) {
        r = find_signed_byte(s->room, list);
        if (r < 0) {
            r = -1;
        }
    }
    s->unk40 = r;
}
