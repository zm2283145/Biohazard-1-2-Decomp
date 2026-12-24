/* BOTH GAMES | game > player > crawl_and_weapon_steps.c */
/* Crawling under low obstacles, bounded probe walks, and raising held weapons in action 2. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "player_movement.h"
#include "char_action_steps.h"
#include "door_walk_on.h"

/* Lowers the weapon back to action 1 idle motion over blend frames.
   Both games. */
static inline void lower_raised_weapon(DrawObjFull *o, s16 idle, f32 blend) {
    o->motionKind = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, idle, 0.0f, blend);
    activate_actor_animation_track_banks(o);
}

/* Steps crawling under an obstacle (action 1 steps 0x43 and 0x66): shifts pos forward by walkOn, plays motion 0x2021
   while pulling the model's root and bone Z back by the remaining moveSum[2], then stands up with motion 0x2024 in
   step 0x43 or switches to step 0x74 in step 0x66 before returning to idle.
   Both games. */
void Char_StepCrawlUnder(DrawObjFull *o) {
    f32 v[3];
    ObjModel *mdl;

    o->moveFlags |= 0x1D;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->motionKind = 7;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, gOptions.halfRate ? 0xF : 0x1E);
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x2021, 0.0f, 3.0f);
        activate_actor_animation_track_banks(o);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = o->walkOn;
        o->moveSum[2] = o->walkOn;
        flvecRotY(v, VER_LABEL(D_00239D30, D_002491B4) * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        ((UnalignedVec3 *)o->pos)->x += ((UnalignedVec3 *)v)->x;
        ((UnalignedVec3 *)o->pos)->y += ((UnalignedVec3 *)v)->y;
        ((UnalignedVec3 *)o->pos)->z += ((UnalignedVec3 *)v)->z;
        *(UnalignedVec3 *)o->prevPos = *(UnalignedVec3 *)o->pos;
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            mdl = o->model;
            ((ModelRootOffsets *)mdl->unk828)->rootZ -= o->moveSum[2];
            ((ModelRootOffsets *)mdl->unk828)->boneZ -= o->moveSum[2];
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        } else {
            switch (o->act[1]) {
            case 0x43:
                o->act[2]++;
                break;
            case 0x66:
                o->act[0] = 1;
                o->act[1] = 0x74;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
                break;
            }
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            mdl = o->model;
            ((ModelRootOffsets *)mdl->unk828)->rootZ -= o->moveSum[2];
            ((ModelRootOffsets *)mdl->unk828)->boneZ -= o->moveSum[2];
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        } else {
            switch (o->act[1]) {
            case 0x43:
                o->act[2]++;
                break;
            case 0x66:
                o->act[0] = 1;
                o->act[1] = 0x74;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
                break;
            }
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 2:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x2024, 0.0f, 10.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = gOptions.halfRate ? 0x1E : 0x3C;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        lower_raised_weapon(o, 0x2050, 10.0f);
        break;
    }
}

/* Steps a contact-bounded approach walk (action 1 step 0x3A, File 2 0x3B): probes ahead up to walkOn and caps the
   travel 55 units short of a hit, steps Char_StepWalk while refreshing floor height at the model root, and compensates
   the model root and bone Z until moveSum[2] reaches 0.
   Both games. */
void Char_StepProbeWalkTo(DrawObjFull *o) {
    f32 v[3];
    UnalignedVec3 saved;
    UnalignedVec3 saved1;
    ObjModel *mdl;

    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->motionKind = 0x44;
        o->act[2] = 0;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, gOptions.halfRate ? 0xF : 0x1E);
        o->motionSpeed = 1.0f;
        o->motion = 0;
        o->rot[1] = o->standHeading;
        if (Char_ProbeAhead(o, -1, 0, o->walkOn)) {
            *(UnalignedVec3 *)v = *(UnalignedVec3 *)o->probeHit;
            v[1] = o->pos[1];
            o->moveSum[2] = flvecCalcDistance(o->pos, v) - 55.0f;
        } else {
            o->moveSum[2] = o->walkOn;
        }
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = o->moveSum[2];
        flvecRotY(v, VER_LABEL(D_00239D30, D_002491B4) * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        ((UnalignedVec3 *)o->pos)->x += ((UnalignedVec3 *)v)->x;
        ((UnalignedVec3 *)o->pos)->y += ((UnalignedVec3 *)v)->y;
        ((UnalignedVec3 *)o->pos)->z += ((UnalignedVec3 *)v)->z;
        *(UnalignedVec3 *)o->prevPos = *(UnalignedVec3 *)o->pos;
        o->motionKind = 1;
        Char_StepWalk(o);
        o->motionKind = 0x44;
        saved = *(UnalignedVec3 *)o->pos;
        *(UnalignedVec3 *)o->pos = ((ModelRootOffsets *)o->model->unk828)->pos;
        o->pos[1] = saved.y;
        Char_UpdateFloor(o);
        *(UnalignedVec3 *)o->pos = saved;
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            mdl = o->model;
            ((ModelRootOffsets *)mdl->unk828)->rootZ -= o->moveSum[2];
            ((ModelRootOffsets *)mdl->unk828)->boneZ -= o->moveSum[2];
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        } else {
            o->act[3] = 2;
            break;
        }
        o->act[3] = 1;
        break;
    case 1:
        o->motionKind = 1;
        Char_StepWalk(o);
        o->motionKind = 0x44;
        saved1 = *(UnalignedVec3 *)o->pos;
        *(UnalignedVec3 *)o->pos = ((ModelRootOffsets *)o->model->unk828)->pos;
        o->pos[1] = saved1.y;
        Char_UpdateFloor(o);
        *(UnalignedVec3 *)o->pos = saved1;
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            mdl = o->model;
            ((ModelRootOffsets *)mdl->unk828)->rootZ -= o->moveSum[2];
            ((ModelRootOffsets *)mdl->unk828)->boneZ -= o->moveSum[2];
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        } else {
            o->act[3]++;
        }
        break;
    case 2:
        o->unk31[1] = gOptions.halfRate ? 0x1E : 0x3C;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        lower_raised_weapon(o, 0x2050, 10.0f);
        break;
    }
}

/* Dispatches action 2 (weapon and upper-body steps) by act[1] through D_006DF100 after setting flag 0x100 (and clearing
   status 0x400 in File 2).
   Both games. */
void Char_StepWeaponAction(DrawObjFull *o) {
#ifdef VERSION_F2
    o->status &= ~0x400;
#endif
    o->flags |= 0x100;
    D_006DF100[o->act[1]](o);
}

/* Steps action 2 step 0 (raising the weapon in hand): computes the turn rate toward the aimed enemy or walk goal over
   10 frames (5 at half rate), plays the hold style's raise and settle motions from D_006F17B0 while driving two-handed
   part curves, and hands off to step 1 (Char_StepAim) once layer 1 clears event bit 0x10.
   Both games. */
void Char_StepRaiseWeapon(DrawObjFull *o) {
    s16 angles[4];
    u16 hold;

    o->weaponKind = Char_GetHeldWeaponKind(o);
    hold = gWeapons[(u16)o->weaponKind].hold;
    if (Char_TakeMotionChange(o)) {
        lower_raised_weapon(o, 0x2050, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0xA;
        o->motionKind = 0x80;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->aimPitch = 0;
        /* fallthrough */
    case 0xA:
        o->motionKind = 0x80;
        o->act[2]++;
        switch (o->type) {
        case 0:
#ifdef VERSION_F2
            if (o->unkCDC != 0xFF) {
                DrawObjFull *tgt = func_0063E0D0(o->unkCDC);

                if (tgt == NULL) {
                    o->unkCDC = 0xFF;
                    o->unk_C4E = 0;
                    o->timer0 = 0;
                } else {
                    get_angles_between_bones(o, 0, tgt, tgt->unk551, angles);
                    o->timer0 = gOptions.halfRate ? 5 : 0xA;
                    o->unk_C4E = (s16)((u16)angles[1] - (u16)o->rot[1]) / o->timer0;
                }
            } else {
                o->unk_C4E = 0;
                o->timer0 = 0;
            }
#else
            {
                s32 idx = o->unkCDC;

                if (idx != 0xFF) {
                    func_00346DE0(o, (DrawObjFull *)&gEnemyPool[D_0071A031[idx].v], angles);
                    o->timer0 = gOptions.halfRate ? 5 : 0xA;
                    o->unk_C4E = (s16)((u16)angles[1] - (u16)o->rot[1]) / o->timer0;
                } else {
                    o->unk_C4E = 0;
                    o->timer0 = 0;
                }
            }
#endif
            break;
        case 1:
            switch (o->way) {
            case 0xC:
#ifdef VERSION_F2
                if (o->unkCDC != 0xFF) {
                    DrawObjFull *tgt = func_0063E0D0(o->unkCDC);

                    if (tgt == NULL) {
                        o->unkCDC = 0xFF;
                        o->unk_C4E = 0;
                        o->timer0 = 0;
                    } else {
                        get_angles_between_bones(o, 0, tgt, tgt->unk551, angles);
                        o->timer0 = gOptions.halfRate ? 5 : 0xA;
                        o->unk_C4E = (s16)((u16)angles[1] - (u16)o->rot[1]) / o->timer0;
                    }
                } else {
                    o->unk_C4E = 0;
                    o->timer0 = 0;
                }
#else
                {
                    s32 idx = o->unkCDC;

                    if (idx != 0xFF) {
                        func_00346DE0(o, (DrawObjFull *)&gEnemyPool[D_0071A031[idx].v], angles);
                        o->timer0 = gOptions.halfRate ? 5 : 0xA;
                        o->unk_C4E = (s16)((u16)angles[1] - (u16)o->rot[1]) / o->timer0;
                    } else {
                        o->unk_C4E = 0;
                        o->timer0 = 0;
                    }
                }
#endif
                break;
            case 0xE:
                Geom_PitchAndHeadingTo(angles, o->pos, ((NpcAimGoal *)o)->goal);
                o->timer0 = gOptions.halfRate ? 5 : 0xA;
                o->unk_C4E = (s16)((u16)angles[1] - (u16)o->rot[1]) / o->timer0;
                break;
            }
            break;
        }
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, D_006F17B0[hold].motion, 0.0f, 10.0f);
        if (gWeapons[(u16)o->weaponKind].hold == 0xC) {
#ifdef VERSION_F2
            o->unk548 |= 2;
#endif
            evaluate_curve_matrix(D_003967EC[o->handItem][0],
                                  D_006F16F0[o->condition][(u8)o->motionGroup], 0.0f);
        }
        break;
    case 0xB:
        if (o->timer0 != 0) {
            o->timer0--;
            o->rot[1] += o->unk_C4E;
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            request_actor_sound_or_class1_remap(o, 0x18);
            o->act[2]++;
        }
        if (gWeapons[(u16)o->weaponKind].hold == 0xC) {
#ifdef VERSION_F2
            o->unk548 |= 2;
#endif
            evaluate_curve_matrix(D_003967EC[o->handItem][0],
                                  D_006F16F0[o->condition][(u8)o->motionGroup],
                                  o->motionTracks[1].frame);
        }
        break;
    case 0xC:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006F17B0[gWeapons[(u16)o->weaponKind].hold].outMotion,
                         0.0f, -10.0f);
        break;
    case 0xD:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (!(o->motionTracks[1].event & 0x10)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}
