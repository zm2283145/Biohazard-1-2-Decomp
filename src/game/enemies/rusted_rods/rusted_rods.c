/* BOTH GAMES | game > enemies > rusted rods > rusted_rods.c */
/* Cluster of rusted steel rods (type 56). */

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
void func_0055F430(Thing *t);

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

/* When the current actor (D_0023BF98) is a thing of kind 0x13, sets the flags of t, runs the handler for its current
   action and passes its event on to the other players. */
void func_0055EAB0(Thing *t) {
    DrawObjFull *p;

    if ((D_0023BE58 = D_0023BF98) != NULL) {
        p = D_0023BE58;
        if (p->type == 2 && p->kind == 0x13) {
            if (t->unk4 == 0) {
                t->unkC94 |= 4;
            }
            t->unkC94 |= 0x100;
            t->unk54A = 0x17;
            t->unkBA5 = 1;
            t->unkC36 = 0;
            t->unkC94 |= 0x201;
            D_006D5B70[t->act[0]](t);
            func_0055F430(t);
        }
    }
}

/* Sets up an actor spawned from another one (D_0023BE58): when its first byte is 0 it shows with the shared motion
   setup; otherwise it is hidden, turned to its own angles with the first angle set to -0x2000, given a random pair
   of variant numbers and the motion bank 1, and takes the parent's flags and byte values. */
void init_actor_variant_placement(DrawObjFull *o) {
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
    *((u8 *)&o->unkBA0 + 1) = *((u8 *)&D_0023BE58->unkBA0 + 1);
}

/* Runs the actor's step from D_0023A808 while the actor D_0023BE58 is shown; otherwise hides it and starts action 5. */
void func_0055EC70(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_0023A808[o->act[1]](o);
    }
}

/* Hides the actor. */
void func_0055EF10(DrawObjFull *o) {
    o->visible = 0;
}

/* The same with the steps in D_0023A80C. */
void func_0055EF20(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_0023A80C[o->act[1]](o);
    }
}
