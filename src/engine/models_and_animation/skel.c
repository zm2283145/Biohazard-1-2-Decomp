/* BOTH GAMES | engine > models and animation > skel.c */
/* SUBMAIN.BIN: the characters' skeletons from their positions, scales and motions, each frame and at room setup. */
#include "common.h"
#include "object.h"
#include "model.h"
#include "thing.h"
#include "enemy.h"
#include "vu0.h"

extern DrawObjFull gPlayers[8];
extern Npc *gNpcList;             /* the NPCs */
extern Thing *gEnemyList;           /* the things */
extern Thing *D_0023BCCC;           /* the thing being done */
void adjust_model_root_y_from_reference_joint_height_and_actor_scale_parameter_candidate(void *o);
void func_005A5BA0(void *o);
void Actor_PoseSkeleton(void *o);
void Char_PlaceHandItem(void *o, u8 item, s32 bone);
void QueenLeech_AttachAtBone();
void flCalcTransSI(FlBone *b, f32 *parent);
#ifdef VERSION_F2
void func_005A39E0(void *o);        /* (File 2, GAME.BIN) */
void func_00709FE0(void);           /* (File 2, GAME.BIN) */
/* File 2's Thing is 0x18 longer from 0xB1C (include/object.h, OBJ_F2_B1C); include/thing.h doesn't carry
   that yet, so def is reached at its File 2 offset here. */
typedef struct {
    u8 unk0[0xBD2];
    u16 def;
} ThingDefView;
#define THING_DEF(t) (((ThingDefView *)(t))->def)
#else
#define THING_DEF(t) ((t)->def)
#endif

/* A model's first bone. */
#define SKELETON(model) (*(FlBone **)(model)->blockTable)

#define SKEL_SCALE(o) \
    flmatMakeScale(SKELETON((Slot1468 *)(o)->model)->local[0], (o)->scale[0], (o)->scale[1], (o)->scale[2])

/* Each frame, for the eight player slots in play: puts the skeleton at the player's position and scale, poses it from
   its motion and puts the items in its hands.
   Both games. */
void Players_PoseSkeletons(void) {
    DrawObjFull *p;
    s32 i;

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active == 0) {
            continue;
        }
#ifdef VERSION_F2
        func_005A39E0(p);
#endif
        p->unk80[0] = p->pos[0];
        p->unk80[1] = p->pos[1];
        p->unk80[2] = p->pos[2];
        SKEL_SCALE(p);
        adjust_model_root_y_from_reference_joint_height_and_actor_scale_parameter_candidate(p);
        if (!(p->moveFlags & 0x12)) {
            func_005A5BA0(p);
        } else {
            Actor_PoseSkeleton(p);
        }
        Char_PlaceHandItem(p, p->handItem, 0x13);
        Char_PlaceHandItem(p, p->otherHandItem, 0xF);
    }
}

/* The same for each NPC in play, with one item in hand.
   Both games. */
void Npcs_PoseSkeletons(void) {
    Npc *n;

    for (n = gNpcList; n != NULL; n = n->next) {
        if (n->active == 0) {
            continue;
        }
        n->unk80[0] = n->pos[0];
        n->unk80[1] = n->pos[1];
        n->unk80[2] = n->pos[2];
        SKEL_SCALE(n);
        adjust_model_root_y_from_reference_joint_height_and_actor_scale_parameter_candidate(n);
        Actor_PoseSkeleton(n);
        Char_PlaceHandItem(n, n->handItem, 0x13);
    }
}

/* The same for each enemy thing in play, with the extra work some kinds need (the floor-height adjustment, the
   kind 0x38 effect, File 2's kinds 0x0F and 0x2A).
   Both games. */
void Enemies_PoseSkeletons(void) {
    for (D_0023BCCC = gEnemyList; D_0023BCCC != NULL; D_0023BCCC = D_0023BCCC->next) {
        if (D_0023BCCC->visible == 0) {
            continue;
        }
        D_0023BCCC->mtx[12] = D_0023BCCC->pos[0];
        D_0023BCCC->mtx[13] = D_0023BCCC->pos[1];
        D_0023BCCC->mtx[14] = D_0023BCCC->pos[2];
        flmatMakeScale(SKELETON(D_0023BCCC->model)->local[0], D_0023BCCC->scale[0], D_0023BCCC->scale[1], D_0023BCCC->scale[2]);
        switch (D_0023BCCC->kind) {
        case 1:
            if (gThingKinds[D_0023BCCC->kind].defs[THING_DEF(D_0023BCCC)].unk5 == 1) {
                break;
            }
        case 0x1B:
            adjust_model_root_y_from_reference_joint_height_and_actor_scale_parameter_candidate(D_0023BCCC);
            break;
        case 0x38:
            if (D_0023BCCC->unk4 == 0) {
                QueenLeech_AttachAtBone(D_0023BCCC);
            }
            break;
#ifdef VERSION_F2
        case 0x0F:
        case 0x2A:
            func_00709FE0();
            break;
#endif
        }
        if (!(D_0023BCCC->moveFlags & 0x12) && D_0023BCCC->form != 2) {
            func_005A5BA0(D_0023BCCC);
        } else {
            Actor_PoseSkeleton(D_0023BCCC);
        }
    }
}

/* One character's skeleton (when it is active).
   Both games. */
void Character_PoseSkeleton(DrawObjFull *o) {
    if (o->active != 0) {
        SKEL_SCALE(o);
        adjust_model_root_y_from_reference_joint_height_and_actor_scale_parameter_candidate(o);
        Actor_PoseSkeleton(o);
    }
}

/* The character's point at 0x1AC through its matrix, into 0x1CC.
   Both games. */
void Character_TurnSphereCentre(DrawObjFull *o) {
    flvecApplyMat33(o->sphereTurned, o->unk1AC, (f32 *)o->unk50);
}

/* Poses o's skeleton from its matrix (0x50) and its motion.
   Both games. */
void Actor_PoseSkeleton(void *p) {
    DrawObjFull *o = p;
    void **b = (void **)((u8 *)o->model + 0x820);

    /* match: the original tests the object's type, and both branches pose the skeleton the same way. */
    switch (o->type) {
    case 0:
    case 1:
        flCalcTransSI(*b, (f32 *)o->unk50);
        return;
    }
    flCalcTransSI(*b, (f32 *)o->unk50);
}
