/* BOTH GAMES | game > scripts > scripts_6.c */
/* Scripts. */

#include "common.h"
#include "script_args.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "script.h"
#include "vu0.h"

/* The waypoints the actor walks to (0x40 bytes each; the used flag and the position sit in two arrays). */
typedef struct {
    u8 used; /* 0x00 */
    u8 pad1[0x3F];
} WaypointUsed;

typedef struct {
    f32 pos[3]; /* 0x00 */
    u8 pad0C[0x34];
} WaypointPos;

/* The route step and the destination of an actor that walks between waypoints. */
typedef struct {
    u8 pad0[VER(0xC44, 0xC60)];
    f32 dest[3]; /* 0xC44 */
    u8 padC50[VER(0xD6F, 0xD8B) - VER(0xC50, 0xC6C)];
    u8 step; /* 0xD6F */
} RouteView;
extern Thing *D_0023C028;
extern WaypointUsed gRoomNavNodes[];
extern WaypointPos D_00394F24[];

typedef struct {
    s16 a;
    s16 b;
    s16 motion;
} MotionIdRow;

extern MotionIdRow D_00709500[];
s32 configure_actor_animation_track_candidate(Thing *t, EnemyMotions *ms, s32 motion, u16 layer, f32 start, f32 blend);

void Script_SkipFalseIf();

extern EnemySet gEnemySets[];
extern void (*jtbl_00709270[])(Thing *);
extern s32 D_0023C024;
extern s16 D_00709540[];
extern u8 D_0023B3C8[8];
extern u8 D_0023B3C0[8];

void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3980(Thing *t);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Enemy_RunHitReaction(Thing *t, s32 a);

s8 D_00709290[16] = {
    4, -1, -1, 1, 0, -1, 6, 2, -1, 7, -1, -1, 1, -1, 7, -1,
};

void func_006D3370(Enemy *t);

void (*jtbl_00709270[4])(Enemy *) = {
    (void (*)(Enemy *))func_006D3370, (void (*)(Enemy *))func_006D3370, (void (*)(Enemy *))func_006D3370,
    (void (*)(Enemy *))func_006D3370,
};

/* script_op_condition_flag_bank: room script command, condition flag bank.
   Script condition: tests one bit of flag bank 0 to 2 and skips the false branch when it is set (or clear, with
   the third word set).
   Both games. */
s32 script_op_condition_flag_bank(u32 *args) {
#ifdef VERSION_F2_PAL
    u32 n;
    u32 bank;
    s32 flag;
    u32 *word;

    bank = SCR_NEXT(args, 0);
    n = SCR_NEXT(args, 1);
    flag = SCR_NEXT(args, 2);
#else
    u32 n = args[1];
    u32 bank = args[0];
    s32 flag = args[2];
    u32 *word;
#endif

    if (bank >= 3) {
        return 0;
    }
    gScript.ifDepth[(u8)gScript.cur]++;
    if (flag != 0) {
        word = (u32 *)((u8 *)&D_0048AC10 + (bank << 6)) + (n >> 5);
        if (!((1 << (n & 0x1F)) & *word)) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        word = (u32 *)((u8 *)&D_0048AC10 + (bank << 6)) + (n >> 5);
        if ((1 << (n & 0x1F)) & *word) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Moves the actor to the next waypoint of its route, or to its target when it has none, and wraps the step counter
   after 16.
   Both games. */
void func_006D1FC0(Thing *t) {
    RouteView *v = (RouteView *)t;
    s8 wp;

    if (v->step == 0) {
        *(Vec3 *)v->dest = *(Vec3 *)D_0023C028->pos;
        t->pos[0] = v->dest[0];
        t->pos[2] = v->dest[2];
        return;
    }
    wp = D_00709290[(s8)((s8)((s8)v->step - 1) & 0xF)];
    /* @bug: || takes unused waypoints, and for -1 reads the flag before the first waypoint; && would skip both. */
    if (wp != -1 || gRoomNavNodes[wp].used != 0) {
        *(Vec3 *)v->dest = *(Vec3 *)D_00394F24[wp].pos;
        t->pos[0] = v->dest[0];
        t->pos[2] = v->dest[2];
    } else {
        *(Vec3 *)v->dest = *(Vec3 *)D_0023C028->pos;
        t->pos[0] = v->dest[0];
        t->pos[2] = v->dest[2];
    }
    v->step = v->step + 1;
    if (v->step > 0x10) {
        v->step = 1;
    }
}

/* Sets bit 4 of byte 0x45 of the actor's enemy set, saves its word at 0x11C and runs the handler for its current
   substate.
   Both games. */
void func_006D3320(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    D_0023C024 = FIELD(t, s32, 0x11C);
    jtbl_00709270[t->act[1]](t);
}

/* Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40),
   then plays it and hands over to the next action.
   Both games. */
void func_006D3370(Thing *t) {
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (D_00709540[0] == (u16)t->layers[0].motion && !(t->layers[0].frame < 40.0f)) {
            t->rot[1] += (s16)0x8000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            func_006D36F0(t, D_0023B3C8[t->hitWhere & 7], 0, 0.0f, 10.0f);
            break;
        }
        func_006D36F0(t, D_0023B3C0[t->hitWhere & 7], 0, 0.0f, 20.0f);
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            if (t->enemyFlags & 0x20) {
                t->tellOthers = 0x58;
            }
            func_006D3980(t);
        }
        break;
    }
}

/* Starts the motion a table row names on every animation track of the actor that has no active bank.
   Both games. */
void func_006D3880(Thing *t, s32 motion, u32 blend, f32 start) {
    s16 i;
    s16 *id = &D_00709500[(s16)motion].motion;

    for (i = 0; i < t->anims->per; i++) {
        if (t->layers[i].unk10[0xB] == 0) {
            configure_actor_animation_track_candidate(t, t->anims, *id, i, start, (f32)blend);
            t->layers[i].motion = *id;
        }
    }
}
