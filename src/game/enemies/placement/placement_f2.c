/* FILE 2 ONLY | game > enemies > placement > placement_f2.c */
/* Placing the room's enemies, and running them every frame. */

/* func_006965E0 is from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the
   mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/main/fl/tarpad01.c. */

#include "common.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "vu0.h"

/* A thing as the pool sees it: 0xDB0 bytes (0xD90 in File 1). */
typedef struct {
    u8 unk0[0xDB0];
} PoolEntry;

/* A point, moved member by member. */
typedef struct {
    f32 x, y, z;
} VecXyz;

#define D_00491192 (*(u8 *)0x491192)

extern s16 D_24AFA4; /* how many things are free */
extern s32 D_24AFA8; /* the list's last */
extern s32 D_24AFAC; /* the list of things */
extern PoolEntry *D_388250[50]; /* the free ones */
extern PoolEntry D_003FFCA0[50];
extern EnemySet D_0071A030[];

void build_rotated_actor_displacement_candidate_0062CA30(ActorScript *a);
void Char_UpdateMatrix(ActorScript *a);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_00613330(void);
void func_00696610(void);
void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(ActorScript *a);
void *memset(void *p, s32 c, u32 n);

/* Empties the pool of things: all 50 are free. */
void func_00687E90(void) {
    u8 i;

    memset(D_003FFCA0, 0, sizeof(D_003FFCA0));
    D_24AFA8 = 0;
    D_24AFA4 = 50;
    D_24AFAC = 0;
    for (i = 0; i < 50; i++) {
        D_388250[i] = &D_003FFCA0[i];
    }
}

/* Runs a thing that a cutscene plays with: shows it, starts action 6 step 0x23 when the cutscene asks for it, moves and
   turns it for as many frames as it says, and plays its motion. */
/* match: the position is moved on through x, y, z members and the step is cleared by one chain from the yaw word. */
void tick_cutscene_owned_actor_script_motion_and_action_23_callbacks_candidate(ActorScript *a) {
    f32 mat[16];
    f32 moved[3];
    f32 step[3];

    if (*(s8 *)0x4912C8 == 0) {
        return;
    }
    switch (a->act[0]) {
    case 0:
        break;
    case 6:
        switch (a->unkB50) {
        case 0:
            break;
        case 1:
            a->visible = 1;
            a->unkB50++;
        case 2:
            if (a->unkB54 & 2) {
                a->act[1] = 0x23;
                a->unkB54 &= ~2;
                a->unkB5A = 0;
                a->act[3] = 0;
                a->act[2] = 0;
            }
            if (a->unkB59 == 0) {
                a->unk546 |= 8;
            }
            if (a->unkB90 != 0) {
                flmatInit(mat);
                func_00340310(a->unkB84, a->unkB86, 0, mat);
                step[0] = 0.0f;
                step[1] = 0.0f;
                step[2] = a->unkB88;
                flvecApplyMat33(moved, step, mat);
                ((VecXyz *)a->pos)->x += ((VecXyz *)moved)->x;
                ((VecXyz *)a->pos)->y += ((VecXyz *)moved)->y;
                ((VecXyz *)a->pos)->z += ((VecXyz *)moved)->z;
                a->yaw += (s16)a->unkB8C;
                a->unkB90--;
                if (a->unkB90 == 0) {
                    a->unkB88 = a->unkB84 = a->unkB86 = *(s32 *)&a->unkB8C = 0;
                }
            }
            switch (a->act[1]) {
            case 0x23:
                initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(a);
                build_rotated_actor_displacement_candidate_0062CA30(a);
                Char_UpdateMatrix(a);
                break;
            }
            break;
        }
        break;
    }
}

/* Runs func_00696610, then lists the active enemies again. */
// src: MH1 0x00194DF0
void func_006965E0(void) {
    func_00696610();
    func_00613330();
}

/* Sets a bit in the byte at 0x491192 (its number at 0x5E of the set) for each enemy set whose scene flag is up and
   whose enemy has no health left or is down (bit 0 of unk45). */
void func_006975E0(void) {
    u16 i;
    u32 id;
    s32 count = D_0048BF60.unkBE;
    u32 word;
    EnemySet *row;

    for (i = 0; i < count; i++) {
        row = &D_0071A030[i];
        id = row->flag;
        word = ((u32 *)&D_0048AC10)[(id >> 5) + 0x42D];
        if (word & (1 << (id & 0x1F))) {
            if (row->hp <= 0 || (row->unk45 & 1)) {
                D_00491192 |= (1 << row->unk5B[3]) & 0xFF;
            }
        }
    }
}

/* Bit n of a mask: 1 for n = 0. */
u16 func_00697B70(u16 n) {
    if (n == 0) {
        return 1;
    }
    return 1 << n;
}
