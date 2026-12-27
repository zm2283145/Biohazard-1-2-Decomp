/* BOTH GAMES | game > enemies > thanatos > thanatos_turn_head.c */
/* The Thanatos (enemy type 0x1F): turning its head toward its target (Thanatos_TurnHeadToTarget). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"

extern void *D_0023BFF4;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 motion;
} ThanatosMotionRow;

/* The block table of a model slot (Slot1468.blockTable): a bone's world matrix per entry. */
typedef struct {
    u8 pad0[0x820];
    f32 *block[0x80];
} ThanatosModelView;

/* Its head's turn (0xCD8 / 0xCF0: pitch, yaw, roll). */
typedef struct {
    u8 pad0[VER(0xCD8, 0xCF0)];
    s16 head[3];
} ThanatosHeadView;

extern s16 gSharedLoopCounter;
extern ThanatosMotionRow D_00707E90[];
extern ThanatosMotionRow D_00709500[];
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
void apply_three_signed_angles_to_selected_model_node_matrix40(Thing *t, s32 bone, s16 *ang);

u16 D_00707B48[] = {1, 17, 18, 7, 0xFFFF};

u16 D_00707B58[] = {1, 3, 25, 23, 10, 17, 0xFFFF};

/* Turns the Thanatos's head (bone 0x12) toward its target's head, 0x200 a frame on each axis. It looks ahead when it has
   no target, wants it less than 250, is in action 0 or 3, or plays one of the motions of the list mode picks
   (D_00707B48 with D_00707E90, else D_00707B58 with D_00709500). The heading is limited to 0x2800 each side (straight
   ahead past 0x4000) and the pitch to 0x1800 up and 0x1400 down. The two bones swap heights before the angles are
   taken.
   Both games. */
void Thanatos_TurnHeadToTarget(Thing *t, u8 mode) {
    s16 ang[3];
    ThanatosHeadView *h = (ThanatosHeadView *)t;
    s32 id;
    s16 m;
    f32 *ours;
    f32 *theirs;
    f32 y;

    D_0023BFF4 = t->target;
    if (D_0023BFF4 == NULL) {
        ang[2] = 0;
        ang[1] = 0;
        ang[0] = 0;
    } else if (t->interest[0][t->targetIndex] < 0xFA) {
        ang[2] = 0;
        ang[1] = 0;
        ang[0] = 0;
    } else if (t->act[0] == 0 || t->act[0] == 3) {
        ang[2] = 0;
        ang[1] = 0;
        ang[0] = 0;
    } else {
        for (gSharedLoopCounter = 0;; gSharedLoopCounter++) {
            if (mode == 0) {
                if ((id = D_00707B48[gSharedLoopCounter]) == 0xFFFF) {
                    break;
                }
                m = D_00707E90[id].motion;
            } else {
                if ((id = D_00707B58[gSharedLoopCounter]) == 0xFFFF) {
                    break;
                }
                m = D_00709500[id].motion;
            }
            if (m == t->motionTracks[0].motion) {
                ang[2] = 0;
                ang[1] = 0;
                ang[0] = 0;
                goto turn;
            }
        }
        ours = ((ThanatosModelView *)t->model)->block[22];
        theirs = ((ThanatosModelView *)((Thing *)D_0023BFF4)->model)->block[11];
        y = ours[13];
        ours[13] = theirs[13];
        theirs[13] = y;
        Geom_PitchAndHeadingTo(ang, &ours[12], &theirs[12]);
        ang[1] -= t->rot[1];
        if ((u16)ang[1] < 0x8000) {
            if ((u16)ang[1] > 0x4000) {
                ang[1] = 0;
            } else if ((u16)ang[1] > 0x2800) {
                ang[1] = 0x2800;
            }
        } else if ((u16)ang[1] < 0xC000) {
            ang[1] = 0;
        } else if ((u16)ang[1] < 0xD800) {
            ang[1] = -0x2800;
        }
        if ((u16)ang[0] < 0x8000) {
            if ((u16)ang[0] > 0x1800) {
                ang[0] = 0x1800;
            }
        } else if ((u16)ang[0] < 0xEC00) {
            ang[0] = -0x1400;
        }
    }
turn:
    if (h->head[1] < ang[1]) {
        h->head[1] += 0x200;
        if (h->head[1] >= ang[1]) {
            h->head[1] = ang[1];
        }
    }
    if (h->head[1] > ang[1]) {
        h->head[1] -= 0x200;
        if (h->head[1] <= ang[1]) {
            h->head[1] = ang[1];
        }
    }
    if (h->head[0] < ang[0]) {
        h->head[0] += 0x200;
        if (h->head[0] >= ang[0]) {
            h->head[0] = ang[0];
        }
    }
    if (h->head[0] > ang[0]) {
        h->head[0] -= 0x200;
        if (h->head[0] <= ang[0]) {
            h->head[0] = ang[0];
        }
    }
    h->head[2] = 0;
    apply_three_signed_angles_to_selected_model_node_matrix40(t, 0x12, h->head);
}
