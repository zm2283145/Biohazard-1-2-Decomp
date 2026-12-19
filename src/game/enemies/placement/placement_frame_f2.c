/* FILE 2 ONLY | game > enemies > placement > placement_frame_f2.c */
/* File 2: emptying the enemy pool, running an enemy that a cutscene plays with, running the room's enemies each
   frame and marking
   the enemy sets whose enemies were beaten. */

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
extern s32 gEnemyList; /* the list of things */
extern PoolEntry *D_388250[50]; /* the free ones */
extern PoolEntry gEnemyPool[50];
extern EnemySet gEnemySets[];

void build_rotated_actor_displacement_candidate_0062CA30(ActorScript *a);
void Char_UpdateMatrix(ActorScript *a);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void Enemy_ListActive(void);
void func_00696610(void);
void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(ActorScript *a);
void *memset(void *p, s32 c, u32 n);

/* Empties the enemy pool: clears the 50 enemies, lists them all as free and leaves none in use.
   File 2 only. */
void func_00687E90(void) {
    u8 i;

    memset(gEnemyPool, 0, sizeof(gEnemyPool));
    D_24AFA8 = 0;
    D_24AFA4 = 50;
    gEnemyList = 0;
    for (i = 0; i < 50; i++) {
        D_388250[i] = &gEnemyPool[i];
    }
}

/* Runs an enemy that a cutscene plays with: shows it, starts action 6 step 0x23 when the cutscene asks for it,
   moves and turns it for as many frames as it says, and plays its motion.
   File 2 only. */
/* match: the position is moved on through x, y, z members and the step is cleared by one chain from the yaw word. */
void ScriptedEnemy_Update(ActorScript *a) {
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
/* Runs the room's enemies for one frame: updates them, then lists the active ones.
   File 2 only. */
void func_006965E0(void) {
    func_00696610();
    Enemy_ListActive();
}

/* Marks each enemy set whose scene flag is up and whose enemy has no health left or is down as beaten, in a table
   of bits.
   File 2 only. */
void Enemy_MarkBeatenSets(void) {
    u16 i;
    u32 id;
    s32 count = gGame.enemySetCount;
    u32 word;
    EnemySet *row;

    for (i = 0; i < count; i++) {
        row = &gEnemySets[i];
        id = row->flag;
        word = ((u32 *)&D_0048AC10)[(id >> 5) + 0x42D];
        if (word & (1 << (id & 0x1F))) {
            if (row->hp <= 0 || (row->dead & 1)) {
                D_00491192 |= (1 << row->unk5B[3]) & 0xFF;
            }
        }
    }
}

/* Returns the mask with bit n set.
   File 2 only. */
u16 Enemy_GetBitMask(u16 n) {
    if (n == 0) {
        return 1;
    }
    return 1 << n;
}
