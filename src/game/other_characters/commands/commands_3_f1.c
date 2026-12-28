/* FILE 1 ONLY | game > other characters > commands > commands_3_f1.c */
/* Command states of computer-run characters. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

void Npc_WalkTo(void *n, f32 *to);
f32 Char_GetDistance(void *o, f32 *pos);

typedef struct {
    u8 pad[CHR(0xBA0)];
    u32 flags;
    u8 padBA4[CHR(0xFB7) - CHR(0xBA4)];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFD0 - 0xFB9];
    s8 wait;
    u8 padFD1;
    u8 step;
    s8 stepSub;
    u8 padFD4[0x1124 - 0xFD4];
    Vec3 goal;
    u8 pad1130[0x1150 - 0x1130];
    s32 state;
} ExitView;
extern u8 gGamePlayerNo[];
extern Vec3 D_006FBAE8;
extern Vec3 D_006FBAF8;
extern u32 D_00477970[][CHARACTER_SIZE / 4];
void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(Thing *t);
void save_actor_6d6de0_transform();

extern Vec3 D_006FBB08;
extern Vec3 D_006FBB18;
extern u32 D_0048AD94[];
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

u32 D_006FBB30[60] = {
    0x45897000U, 0xC5610000U, 0x45E4E800U, 0x4576F000U, 0xC5610000U, 0x45E47000U, 0x458A8000U, 0xC5610000U,
    0x4608B400U, 0x00000000U, 0x45C15800U, 0x00000000U, 0x46122C00U, 0x00000000U, 0x45834000U, 0xC4960000U,
    0x46106400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00140001U, 0xFF150906U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x41C00000U,
    0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U, 0x42000000U, 0x0000000AU, 0x00000000U, 0xC28C0000U,
    0x00000000U, 0x41F00000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x42480000U,
};

/* Walks the NPC to a fixed exit and, once it is within 50 units, hides it, moves it away and moves the room script
   on.
   File 1 only. */
void approach_fixed_exit_then_deactivate(Thing *t) {
    ExitView *g = (ExitView *)t;
    Vec3 goal;
    Vec3 dest;

    goal = D_006FBAE8;
    dest = D_006FBAF8;
    g->goal.x = goal.x;
    g->goal.y = goal.y;
    g->goal.z = goal.z;
    Npc_WalkTo(t, &goal.x);
    if (!(FIELD(t, s32, CHR(0xBA0)) & 0x80000)) {
        if (g->mode != 1) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            g->sub = 0;
        }
        g->mode = 1;
        t->visible = 1;
    }
    if (!(50.0f <= Char_GetDistance(t, &g->goal.x)) || (D_00477970[gGamePlayerNo[0]][0] & 0x10000)) {
        t->visible = 0;
        t->scenario = 2;
        *(Vec3 *)t->pos = dest;
        t->rot[1] = -0x4000;
        advance_room_route_script_phase_and_clear_local_subphase_state_candidate(t);
        FIELD(t, s32, CHR(0x1150)) = 0;
        /* @bug: called without the actor it takes. */
        save_actor_6d6de0_transform();
    }
}

/* Puts the NPC at its entry point and walks it to the wait point, moving the script on to state 1 once it is within 50
   units; global flag 0x400 skips straight to state 2.
   File 1 only. */
void place_room_two_actor_then_approach_wait_point_or_skip_on_global400_candidate(Thing *t) {
    ExitView *g = (ExitView *)t;
    Vec3 pos;
    Vec3 dest;

    pos = D_006FBB08;
    dest = D_006FBB18;
    if (D_0048AD94[0] & 0x400) {
        g->wait = 0;
        g->state = 2;
        g->step = 0;
        g->stepSub = 0;
        save_actor_6d6de0_transform(t);
        return;
    }
    switch (g->step) {
    case 0:
        if (!(g->flags & 0x80000)) {
            if (g->mode != 1) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                g->sub = 0;
            }
            g->mode = 1;
            t->visible = 1;
        }
        g->step++;
        *(Vec3 *)t->pos = pos;
        t->rot[1] = -0x4000;
    case 1:
        g->goal.x = dest.x;
        g->goal.y = dest.y;
        g->goal.z = dest.z;
        Npc_WalkTo(t, &dest.x);
        if (!(g->flags & 0x80000)) {
            if (g->mode != 1) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                g->sub = 0;
            }
            g->mode = 1;
            t->visible = 1;
        }
        if (!(50.0f <= Char_GetDistance(t, &g->goal.x))) {
            g->wait = 0;
            g->state = 1;
            g->step = 0;
            g->stepSub = 0;
            if (!(g->flags & 0x80000)) {
                if (g->mode != 0) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    g->sub = 0;
                }
                g->mode = 0;
                t->visible = 1;
            }
            save_actor_6d6de0_transform(t);
        }
        break;
    case 2:
        break;
    }
}

/* Scripted relocation: phase 0 holds the actor (action bytes cleared) and starts its turn, phase 1 waits for the
   0xFCC flag to drop and hides it, phase 2 moves it to the fixed position D_006FBB68 with heading -0x4370 and
   mirrors that into its D_003614F0 record (kind 0x4C).
   File 1 only. */
void rotate_then_relocate_actor(Npc *n) {
    Vec3 dest = D_006FBB68;
    NpcRec78 *r = &D_003614F0[n->slot];

    switch (n->scriptStep[2]) {
    case 0:
        if (!(n->status & 0x80000)) {
            if (n->way != 3) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->wayStep[0] = 0;
            }
            n->way = 3;
            n->visible = 1;
        }
        n->scriptStep[2]++;
        FIELD(n, u8, CHR(0xFCC)) = 1;
        n->walkHeading = 0x4000;
        return;
    case 1:
        if (FIELD(n, s8, CHR(0xFCC)) == 0) {
            n->scriptStep[2]++;
            n->visible = 0;
            return;
        }
        break;
    case 2:
        *(Vec3 *)n->pos = dest;
        n->scriptStep[2]++;
        r->pos = *(Vec3 *)n->pos;
        n->unk92 = -0x4370;
        r->unk14 = -0x4370;
        r->unk1 = 0x4C;
        r->unk28 = 0;
        break;
    case 3:
        break;
    }
}
