// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_run_hurt_step_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Which step a hurt character of File 2 runs. */

#include "common.h"
#include "char_run_hurt_step_f2.h"

/* Runs the step of a character that was hit, by its action: struck, thrown, falling or dying. The first time it lets
   go of what it was doing.
   File 2 only. */
void Char_RunHurtStep(HurtCharacter *o) {
    o->flags |= 0x4000000;
    o->unkBE8 = 0;
    o->flags |= 0x400;
    o->flags |= 0x8000;
    o->flags &= ~0x8000000;
    o->unk546 |= 0x4000;
    if (o->act[2] == 0) {
        o->state |= 0x200000;
        o->looks |= 1;
        o->unk544 &= ~1;
        o->unkBA8 = 0;
        if (is_locally_controlled_actor(o) == 1) {
            o->cameraKept = 0;
            o->cameraBefore = 0;
        }
    }
    switch (o->act[1]) {
    case 0x0:
        Char_StepStruckF2(o);
        break;
    case 0x1:
        Char_StepStruckF2(o);
        break;
    case 0x2:
        Char_StepStruckF2(o);
        break;
    case 0x3:
        Char_StepStruckF2(o);
        break;
    case 0x4:
        Char_StepStruckF2(o);
        break;
    case 0x5:
        Char_StepStruckF2(o);
        break;
    case 0x6:
        Char_StepStruckF2(o);
        break;
    case 0x7:
        Char_StepStruckF2(o);
        break;
    case 0x8:
        Char_StepStruckF2(o);
        break;
    case 0x9:
        Char_KillAndDropItems(o);
        break;
    case 0xA:
        Char_StartStanding(o);
        break;
    case 0xB:
        Char_StepStruckF2(o);
        break;
    case 0xC:
        Char_StepStruckF2(o);
        break;
    case 0xD:
        Char_StepStruckF2(o);
        break;
    case 0xE:
        Char_StepStruckF2(o);
        break;
    case 0xF:
        Char_StepStruckF2(o);
        break;
    case 0x10:
        Char_StepGetUp(o);
        break;
    case 0x11:
        Char_StepGetUp(o);
        break;
    case 0x12:
        Char_StepFallAndKnockDown(o);
        break;
    case 0x13:
        Char_StepStruckF2(o);
        break;
    case 0x14:
        Char_StepCryAndPlayMotion(o);
        break;
    case 0x15:
        Actor_StepFall(o);
        break;
    case 0x16:
        Char_StepMotionKind144(o);
        break;
    case 0x40:
        Char_StepStruckF2(o);
        break;
    case 0x41:
        Char_StepShoved4(o);
        break;
    case 0x42:
        Char_StepBlownAway(o);
        break;
    case 0x43:
        Char_StepSweptOff(o);
        break;
    case 0x44:
        Char_StepStruckF2(o);
        break;
    case 0x45:
        Char_DieFromAttackA(o);
        break;
    case 0x46:
        f2_func_0059F8D0(o);
        break;
    case 0x47:
        Char_StepSideDrop(o);
        break;
    case 0x48:
        Char_DieFromAttackD(o);
        break;
    case 0x49:
        Char_StepKnockedDownByHitter(o);
        break;
    case 0x4A:
        Char_ForwardSetModel(o);
        break;
    case 0x4B:
        Char_DieFromAttackC(o);
        break;
    case 0x4C:
        Char_DieFromAttackB(o);
        break;
    case 0x4D:
        Char_StepHitTurned(o);
        break;
    case 0x4E:
        Char_StepShoved(o);
        break;
    case 0x4F:
        Actor_StepHitThenDie(o);
        break;
    case 0x50:
        Char_StepShoved2(o);
        break;
    case 0x51:
        Char_DieFromBlowAhead(o);
        break;
    case 0x52:
        Char_StepShovedRandomSide(o);
        break;
    case 0x53:
        Char_StepShoved3(o);
        break;
    case 0x54:
        Char_DieFromAttackE(o);
        break;
    case 0x55:
        Char_StepStruckF2(o);
        break;
    default:
        o->motionKind = 0;
        o->unk544 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion((DrawObjFull *)o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
    if (o->flags & 0x1000000) {
        if (!(o->lean <= 10.0f)) {
            o->lean = 10.0f;
        } else if (o->lean < -10.0f) {
            o->lean = -10.0f;
        }
    }
}
