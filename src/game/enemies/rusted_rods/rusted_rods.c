/* BOTH GAMES | game > enemies > rusted rods > rusted_rods.c */
/* Cluster of rusted steel rods (type 56): rods that another thing (the one named by D_0023BE58) spawns.
   RustedRods_Update runs
   them each frame; the step tables are run by RustedRods_RunFirstStepTable and the second step table. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "zone.h"
#include "effect.h"
#include "options.h"
#include "camera.h"
#include "talkcond.h"

extern void (*D_006D5B70[])(Thing *t);
extern DrawObjFull *D_0023BF98;
extern DrawObjFull *D_0023BE58;
void RustedRods_SendActionOnline(Thing *t);

/* The two variant numbers of an actor. */
typedef struct {
    u8 pad0[VER(0xCE6, 0xCFE)];
    u8 variantA;
    u8 variantB;
} VariantView;
extern s32 D_0023A7F4[];
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(DrawObjFull *o, s32 bank,
                                                                                         s32 slot, f32 start);
void activate_actor_animation_track_banks(DrawObjFull *o);
extern void (*D_0023A808[1])(DrawObjFull *o);
extern void (*D_0023A80C[1])(DrawObjFull *o);

typedef void (*EnemyStep)(Thing *t);

#ifndef VERSION_F2
void func_0055EF20(Character *o);
#endif
void RustedRods_Hide(Character *o);
void RustedRods_PlayHoldMotionStep();
void RustedRods_RunFirstStepTable(Character *o);
void RustedRods_SetUpFromParent(Character *o);
void RustedRods_StartDropAhead();
#ifdef VERSION_F2
void RustedRods_RunSecondStepTable();
#endif

#ifdef VERSION_F2
/* Actions. */
EnemyStep D_006D5B70[6] = {
    (EnemyStep)RustedRods_SetUpFromParent,
    (EnemyStep)RustedRods_RunFirstStepTable,
    (EnemyStep)RustedRods_RunSecondStepTable,
    (EnemyStep)RustedRods_StartDropAhead,
    RustedRods_PlayHoldMotionStep,
    (EnemyStep)RustedRods_Hide,
};
#else
/* Actions. */
EnemyStep D_006D5B70[6] = {
    (EnemyStep)RustedRods_SetUpFromParent,
    (EnemyStep)RustedRods_RunFirstStepTable,
    (EnemyStep)func_0055EF20,
    (EnemyStep)RustedRods_StartDropAhead,
    RustedRods_PlayHoldMotionStep,
    (EnemyStep)RustedRods_Hide,
};
#endif

/* When the thing that spawned the rods is a thing of the right kind, sets the rods' flags, runs the handler for
   their current action and passes the event on to the other players.
   Both games. */
void RustedRods_Update(Thing *t) {
    DrawObjFull *p;

    if ((D_0023BE58 = D_0023BF98) != NULL) {
        p = D_0023BE58;
        if (p->type == 2 && p->kind == 0x13) {
            if (t->unk4 == 0) {
                t->enemyFlags |= 4;
            }
            t->enemyFlags |= 0x100;
            t->moveFlags = 0x17;
            t->noFloor = 1;
            t->tellOthers = 0;
            t->enemyFlags |= 0x201;
            D_006D5B70[t->act[0]](t);
            RustedRods_SendActionOnline(t);
        }
    }
}

/* Sets up a rod spawned from another thing: it is shown with the shared motion setup, or hidden, turned to its own
   angles, given random variant numbers and the parent's flags.
   Both games. */
void RustedRods_SetUpFromParent(DrawObjFull *o) {
    if (o->unk4[0] == 0) {
        o->act[0] = 1;
        o->visible = 1;
        o->unk1D8 = D_0023A7F4[0];
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 0, 0, 0.0f);
        activate_actor_animation_track_banks(o);
    } else {
        func_00340310(o->unk90, o->unk92, o->unk94, (Mat44 *)o->unk50);
        o->act[0] = 3;
        o->visible = 0;
        o->unk90 = -0x2000;
        o->unk1D8 = D_0023A7F4[0];
        ((VariantView *)o)->variantA = random_number(2) & 3;
        ((VariantView *)o)->variantB = random_number(0) & 7;
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 1, 0, 0.0f);
        activate_actor_animation_track_banks(o);
        o->unk554[0] = D_0023BE58->unk554[0];
        o->unk31[2] = D_0023BE58->unk31[2];
    }
    *((u8 *)&o->status + 1) = *((u8 *)&D_0023BE58->status + 1);
}

/* NOT USED BY FILE 2: its own is in game/enemies/rusted_rods/rusted_rods_f2.c. */
/* Runs the step of the first step table while the thing that spawned the rods is shown; otherwise hides the rods
   and starts action 5.
   File 1 only. */
void RustedRods_RunFirstStepTable(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_0023A808[o->act[1]](o);
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/rusted_rods/rusted_rods_f2.c. */
/* Hides the rods.
   File 1 only. */
void RustedRods_Hide(DrawObjFull *o) {
    o->visible = 0;
}

/* Runs the step of the second step table while the thing that spawned the rods is shown; otherwise hides the rods
   and starts action 5.
   File 1 only. */
void func_0055EF20(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_0023A80C[o->act[1]](o);
    }
}
