/* BOTH GAMES | game > enemies > placement > cutscene_actor.c */
/* Updating an enemy node driven by a room cutscene script. */

#include "enemy_placement.h"

/* A label the code reads by its absolute address. */
extern u8 D_004912C8[];

/* Runs an actor owned by a cutscene: shows it on step 1, switches to action 0x23 when flagged, steps its scripted
   translation and yaw over moveFrames, and advances its motion matrix.
   File 1 only. */
#ifdef VERSION_F1
void ScriptedEnemy_Update(CutsceneActor *a) {
    f32 mat[16];
    f32 moved[3];
    f32 step[3];

#ifdef VERSION_F2
    if (*(s8 *)D_004912C8 == 0) {
        return;
    }
#else
    if ((s8)gGame.unk28 == 0) {
        return;
    }
#endif
    switch (a->act[0]) {
    case 0:
        break;
    case 6:
        switch (a->scriptStep) {
        case 0:
            break;
        case 1:
            a->visible = 1;
            a->scriptStep++;
        case 2:
            if (a->scriptFlags & 2) {
                a->act[1] = 0x23;
                a->scriptFlags &= ~2;
                a->scriptSub = 0;
                a->act[3] = 0;
                a->act[2] = 0;
            }
            if (a->keepScaledMove == 0) {
                a->moveFlags |= 8;
            }
            if (a->moveFrames != 0) {
                flmatInit(mat);
                func_00340310(a->movePitch, a->moveYaw, 0, (Mat44 *)mat);
                step[0] = 0.0f;
                step[1] = 0.0f;
                step[2] = a->moveDist;
                flvecApplyMat33(moved, step, mat);
                ((VecXyz *)a->pos)->x += ((VecXyz *)moved)->x;
                ((VecXyz *)a->pos)->y += ((VecXyz *)moved)->y;
                ((VecXyz *)a->pos)->z += ((VecXyz *)moved)->z;
                a->yaw += (s16)a->turnStep;
                a->moveFrames--;
                if (a->moveFrames == 0) {
                    a->moveDist = a->movePitch = a->moveYaw = *(s32 *)&a->turnStep = 0;
                }
            }
            switch (a->act[1]) {
            case 0x23:
                initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion((DrawObjFull *)a);
                build_rotated_actor_displacement_candidate_0062CA30((DrawObjFull *)a);
                Char_UpdateMatrix((DrawObjFull *)a);
                break;
            }
            break;
        }
        break;
    }
}
#endif
