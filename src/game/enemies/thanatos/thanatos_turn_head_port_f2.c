/* FILE 2 ONLY | game > enemies > thanatos > thanatos_turn_head_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Thanatos Tyrant (enemy type 43, 0x2B): turning its head toward its target (Thanatos_TurnHeadToTarget).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"
#include "g_mutant_actions.h"
#include "game_enemies_thanatos_decls.h"
#include "game_enemies_thanatos_file_types.h"
#include "enums/act_thanatos.h"
#ifdef VERSION_F2
#include "thanatos_turn_head_f2_names.h"
#endif

extern void *D_0023BFF4;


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

void apply_three_signed_angles_to_selected_model_node_matrix40(Actor *t, s32 bone, s16 *ang);

u16 D_007502C0[16] = {
    2, 4, 6, 7, 8, 9, 10, 11, 17, 24, 25, 0xFFFF, 0, 0, 0, 0,
};

/* Turns Thanatos's head towards its target's head, so you see it watch the player. Its head is bone 18 (0x12) of
   its skeleton (a bone is one moving part of the model); the angles are taken from its bone 22 to the target's bone 11.
   The head turns by at most 0x200 a frame (about 3 degrees; 0x10000 is a full turn) on each axis.
   It looks straight ahead when it has no target, its interest in the target is under 250 (0xFA), it is setting up or
   hurt (action 0 or 3), or it plays one of the motions of the list `mode` picks (mode 0: D_00707B48, read through the
   motion table D_00707E90; else D_00707B58 through D_00709500).
   Sideways it turns at most 0x2800 (about 56 degrees) each way, and looks ahead when the target is more than 0x4000
   (a quarter turn) off; up at most 0x1800 (about 34 degrees) and down 0x1400 (about 28 degrees).
   Before the angles are taken, the heights of the two bones' places are swapped, so the up-and-down angle comes out
   the other way round; why is not known yet.
   Runs every frame, from Thanatos_Update.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
    } else if (t->act[0] == 0 || t->act[0] == THANATOS_ACT_HURT) {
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
    apply_three_signed_angles_to_selected_model_node_matrix40(&t->actor, 0x12, h->head);
}
#endif

#ifdef VERSION_F2
/* Enemy type 41: turns its head to its target, no more than 0x380 a frame and not when the target is hidden or behind
   a wall, hardly wanted, or while its motion turns the head by itself.
   match: a goto here, as the original jumps the same way.
   Runs when Enemy41_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_TurnHeadToTarget(Thing *t, u8 mode) {
    s16 ang[3];
    ThanatosHeadView *h = (ThanatosHeadView *)t;
    s32 id;
    s16 m;
    f32 *ours;
    f32 *theirs;
    f32 y;
    s32 hit;

    D_24B2C4 = t->target;
    if (D_24B2C4 == NULL) {
        ang[2] = 0;
        ang[1] = 0;
        ang[0] = 0;
    } else {
        switch (((Thing *)D_24B2C4)->type) {
        case ACTOR_TYPE_PLAYER:
            if (Enemy_IsHiddenFromPlayer(t, (s8)((Thing *)D_24B2C4)->kind)) {
                ang[2] = 0;
                ang[1] = 0;
                ang[0] = 0;
                goto turn;
            }
            break;
        default:
            if (Coll_IsBlockedOnGrid0(t->pos, ((Thing *)D_24B2C4)->pos, 0x4FFFF, 0, &hit) == 1) {
                ang[2] = 0;
                ang[1] = 0;
                ang[0] = 0;
                goto turn;
            }
            break;
        }
        if (t->interest[0][t->targetIndex] < 0xFA) {
            ang[2] = 0;
            ang[1] = 0;
            ang[0] = 0;
        } else if (t->act[0] == 0 || t->act[0] == THANATOS_ACT_HURT) {
            ang[2] = 0;
            ang[1] = 0;
            ang[0] = 0;
        } else {
            for (D_24B2D0 = 0;; D_24B2D0++) {
                if (mode == 0) {
                    if ((id = D_007502C0[D_24B2D0]) == 0xFFFF) {
                        break;
                    }
                    m = D_0071A0A0[id].motion;
                }
                if (m == t->motionTracks[0].motion) {
                    ang[2] = 0;
                    ang[1] = 0;
                    ang[0] = 0;
                    goto turn;
                }
            }
            ours = ((ThanatosModelView *)t->model)->block[20];
            theirs = ((ThanatosModelView *)((Thing *)D_24B2C4)->model)->block[11];
            y = ours[13];
            ours[13] = theirs[13];
            theirs[13] = y;
            Geom_PitchAndHeadingTo(ang, &ours[12], &theirs[12]);
            ang[1] -= t->rot[1];
            if ((u16)ang[1] < 0x8000) {
                if ((u16)ang[1] > 0x4000) {
                    ang[1] = 0;
                    ang[0] = 0;
                } else if ((u16)ang[1] > 0x2800) {
                    ang[1] = 0x2800;
                }
            } else if ((u16)ang[1] < 0xC000) {
                ang[1] = 0;
                ang[0] = 0;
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
    }
turn:
    if (h->head[1] < ang[1]) {
        h->head[1] += 0x380;
        if (h->head[1] >= ang[1]) {
            h->head[1] = ang[1];
        }
    }
    if (h->head[1] > ang[1]) {
        h->head[1] -= 0x380;
        if (h->head[1] <= ang[1]) {
            h->head[1] = ang[1];
        }
    }
    if (h->head[0] < ang[0]) {
        h->head[0] += 0x380;
        if (h->head[0] >= ang[0]) {
            h->head[0] = ang[0];
        }
    }
    if (h->head[0] > ang[0]) {
        h->head[0] -= 0x380;
        if (h->head[0] <= ang[0]) {
            h->head[0] = ang[0];
        }
    }
    h->head[2] = 0;
    apply_three_signed_angles_to_selected_model_node_matrix40(&t->actor, 0x13, h->head);
}
#endif

#ifdef VERSION_F2
/* The second kind of enemy type 41: as Enemy41_TurnHeadToTarget.
   match: a goto here, as the original jumps the same way.
   Runs when Enemy41_UpdateB calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_TurnHeadToTargetB(Thing *t, u8 mode) {
    s16 ang[3];
    ThanatosHeadView *h = (ThanatosHeadView *)t;
    s32 id;
    s16 m;
    f32 *ours;
    f32 *theirs;
    f32 y;
    s32 hit;

    D_24B2EC = t->target;
    if (D_24B2EC == NULL) {
        ang[2] = 0;
        ang[1] = 0;
        ang[0] = 0;
    } else {
        switch (((Thing *)D_24B2EC)->type) {
        case ACTOR_TYPE_PLAYER:
            if (Enemy_IsHiddenFromPlayer(t, (s8)((Thing *)D_24B2EC)->kind)) {
                ang[2] = 0;
                ang[1] = 0;
                ang[0] = 0;
                goto turn;
            }
            break;
        default:
            if (Coll_IsBlockedOnGrid0(t->pos, ((Thing *)D_24B2EC)->pos, 0x4FFFF, 0, &hit) == 1) {
                ang[2] = 0;
                ang[1] = 0;
                ang[0] = 0;
                goto turn;
            }
            break;
        }
        if (t->interest[0][t->targetIndex] < 0xFA) {
            ang[2] = 0;
            ang[1] = 0;
            ang[0] = 0;
        } else if (t->act[0] == 0 || t->act[0] == THANATOS_ACT_HURT) {
            ang[2] = 0;
            ang[1] = 0;
            ang[0] = 0;
        } else {
            for (D_24B2F8 = 0;; D_24B2F8++) {
                if (mode == 0) {
                    if ((id = D_007502C0[D_24B2F8]) == 0xFFFF) {
                        break;
                    }
                    m = D_0071A0A0[id].motion;
                }
                if (m == t->motionTracks[0].motion) {
                    ang[2] = 0;
                    ang[1] = 0;
                    ang[0] = 0;
                    goto turn;
                }
            }
            ours = ((ThanatosModelView *)t->model)->block[20];
            theirs = ((ThanatosModelView *)((Thing *)D_24B2EC)->model)->block[11];
            y = ours[13];
            ours[13] = theirs[13];
            theirs[13] = y;
            Geom_PitchAndHeadingTo(ang, &ours[12], &theirs[12]);
            ang[1] -= t->rot[1];
            if ((u16)ang[1] < 0x8000) {
                if ((u16)ang[1] > 0x4000) {
                    ang[1] = 0;
                    ang[0] = 0;
                } else if ((u16)ang[1] > 0x2800) {
                    ang[1] = 0x2800;
                }
            } else if ((u16)ang[1] < 0xC000) {
                ang[1] = 0;
                ang[0] = 0;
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
    }
turn:
    if (h->head[1] < ang[1]) {
        h->head[1] += 0x380;
        if (h->head[1] >= ang[1]) {
            h->head[1] = ang[1];
        }
    }
    if (h->head[1] > ang[1]) {
        h->head[1] -= 0x380;
        if (h->head[1] <= ang[1]) {
            h->head[1] = ang[1];
        }
    }
    if (h->head[0] < ang[0]) {
        h->head[0] += 0x380;
        if (h->head[0] >= ang[0]) {
            h->head[0] = ang[0];
        }
    }
    if (h->head[0] > ang[0]) {
        h->head[0] -= 0x380;
        if (h->head[0] <= ang[0]) {
            h->head[0] = ang[0];
        }
    }
    h->head[2] = 0;
    apply_three_signed_angles_to_selected_model_node_matrix40(&t->actor, 0x13, h->head);
}
#endif
