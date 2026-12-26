/* FILE 2 ONLY | include > shoulder_partner_steps_f2.h */
#ifndef SHOULDER_PARTNER_STEPS_F2_H
#define SHOULDER_PARTNER_STEPS_F2_H

#include "char_step_helpers_f2.h"

extern u16 D_0038AE0C[];

DrawObjFull *Char_GetLinked();
void func_00340310();
void flvecApplyMat33_2();
u16 random_number(s32 n);
s8 gate_actor_health_adjustment_and_refresh_remote_class_candidate();
s32 is_locally_controlled_actor();
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);

void Char_TurnWithPartner(DrawObjFull *o);
void Char_StepLeanOnPartner(DrawObjFull *o);

#endif
