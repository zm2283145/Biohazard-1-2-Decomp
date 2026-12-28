// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > scripts > start_zone_interaction.c */
#ifdef VERSION_F2
/* What a zone asks of the character that steps into it: where to stand and which way to face, the flags it sets, and
   the action it then starts. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "start_zone_interaction.h"
#include "enums/actor_type.h"

/* Sets an event flag (mode 1) or a player flag for the player who touched it (mode 2).
   match: a macro: the original reads the zone's id again at each call. */
#define PUT_ZONE_FLAG(mode, id)                 \
    switch (mode) {                             \
    case 1:                                     \
        EvFlag_PutAsOurs(id, 1);                \
        break;                                  \
    case 2:                                     \
        if (is_session_offline() == 1) {        \
            PlayerFlag_Put(id, 1, o->kind);     \
        } else {                                \
            PlayerFlag_Put(id, 1, 0);           \
        }                                       \
        break;                                  \
    }

/* Starts what a zone of a given kind asks of the character that steps into it: kinds 3 and 4 start a timed job;
   kinds 2, 13, 14, 26, 27, 31, 33 and 34 aim the character at the zone (some also set flags); every kind but 3 and
   4 then queues the kind as the character's reaction. Kinds 2 and 34 ask it to face the zone. In File 2, kinds 13 and
   14 also check a condition.
   Both games. */
void Zone_StartInteractionForCharacter(ProxyCmd *c) {
    f32 offset[3];
    f32 facing[3];
    f32 zonePos[3];
    f32 spot[3];
    f32 mat[16];
    Vec3 forward = D_00718E60;
    DrawObjFull *o = c->actor;
    s32 who;
    s32 slot;
    s32 row;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    if (is_session_offline() == 1) {
        who = o->kind;
    } else {
        who = 0;
    }
    func_00340310(0, c->yaw, 0, (Mat44 *)mat);
    flmatGetTrans(zonePos, &D_00470090.partMtx[c->pose].m[0][0]);
    switch (c->kind) {
    case 2:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        flvecApplyMat33(offset, &D_00719730[(u8)o->motionGroup].x, mat);
        func_003404F0(spot, zonePos, offset);
        flvecNormalize(offset);
        func_00340310(0, o->rot[1], 0, (Mat44 *)mat);
        flvecApplyMat33(facing, &forward.x, mat);
        if (flvecInnerProduct(offset, facing) <= 0.0f) {
            flvecCopy(o->standPos, spot);
            break;
        }
        goto end; /* match: a `return` here leaves the delay slots of the switch's compares empty */
    case 3:
        slot = c->id1;
        memset(&gJobs[who][slot], 0, sizeof(Job));
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, 4, D_00718810[0], o->kind);
        gJobs[who][slot].args[0] = c->mode1;
        gJobs[who][slot].args[1] = (s32)c;
        goto end;
    case 4:
        slot = c->id1;
        memset(&gJobs[who][slot], 0, sizeof(Job));
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, 3, gZoneInteractionJob[0], o->kind);
        gJobs[who][slot].args[0] = c->mode1;
        gJobs[who][slot].args[1] = (s32)c;
        goto end;
    case 14:
#ifdef VERSION_F2
        if (!Script_CheckCharacterCondition(o, (CheckRec *)&c->mode1)) {
            goto end;
        }
#endif
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        o->doorAction = 0x13;
        flvecApplyMat33(offset, &D_00719760[0].x, mat);
        func_003404F0(o->standPos, zonePos, offset);
        PUT_ZONE_FLAG(c->mode1, c->id1);
        PUT_ZONE_FLAG(c->mode2, c->id2);
        break;
    case 13:
#ifdef VERSION_F2
        if (!Script_CheckCharacterCondition(o, (CheckRec *)&c->mode1)) {
            goto end;
        }
#endif
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        o->doorAction = 0x13;
        flvecApplyMat33(offset, &D_00719780[0].x, mat);
        func_003404F0(o->standPos, zonePos, offset);
        PUT_ZONE_FLAG(c->mode1, c->id1);
        PUT_ZONE_FLAG(c->mode2, c->id2);
        break;
    case 15:
    case 16:
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    case 26:
    case 27:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        row = (u8)o->motionGroup;
        row += (c->kind - 26) * 2;
        flvecApplyMat33(offset, &D_007197A0[row].x, &D_00470090.partMtx[c->pose].m[0][0]);
        func_003404F0(o->standPos, zonePos, offset);
        break;
    case 31:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        flvecApplyMat33(offset, &D_007197D0.x, &D_00470090.partMtx[c->pose].m[0][0]);
        func_003404F0(o->standPos, zonePos, offset);
        break;
    case 33:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        o->doorAction = 0x2E;
        flmatGetTrans(zonePos, &D_00470090.partMtx[c->pose].m[0][0]);
        flvecApplyMat33(offset, &D_006D7600[c->matrix].x, &D_00470090.partMtx[c->pose].m[0][0]);
        func_003404F0(o->standPos, zonePos, offset);
        PUT_ZONE_FLAG(c->mode1, c->id1);
        PUT_ZONE_FLAG(c->mode2, c->id2);
        break;
    case 34:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        flvecApplyMat33(offset, &D_007197E0.x, &D_00470090.partMtx[c->pose].m[0][0]);
        func_003404F0(spot, zonePos, offset);
        flvecNormalize(offset);
        func_00340310(0, o->rot[1], 0, (Mat44 *)mat);
        flvecApplyMat33(facing, &forward.x, mat);
        if (flvecInnerProduct(offset, facing) <= 0.0f) {
            flvecCopy(o->standPos, spot);
            PUT_ZONE_FLAG(c->mode1, c->id1);
            PUT_ZONE_FLAG(c->mode2, c->id2);
            break;
        }
        goto end;
    default:
        return;
    }
    Actor_QueueReaction(o, (u8)c->kind);
end:;
}
#else
/* What a zone asks of the character that steps into it: where to stand and which way to face, the flags it sets, and
   the action it then starts. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "start_zone_interaction.h"
#include "enums/actor_type.h"

/* Sets an event flag (mode 1) or a player flag for the player who touched it (mode 2).
   match: a macro: the original reads the zone's id again at each call. */
#define PUT_ZONE_FLAG(mode, id)                 \
    switch (mode) {                             \
    case 1:                                     \
        EvFlag_PutAsOurs(id, 1);                \
        break;                                  \
    case 2:                                     \
        if (is_session_offline() == 1) {        \
            PlayerFlag_Put(id, 1, o->kind);     \
        } else {                                \
            PlayerFlag_Put(id, 1, 0);           \
        }                                       \
        break;                                  \
    }

/* Starts what a zone of a given kind asks of the character that steps into it: kinds 3 and 4 start a timed job;
   kinds 2, 13, 14, 26, 27, 31, 33 and 34 aim the character at the zone (some also set flags); every kind but 3 and
   4 then queues the kind as the character's reaction. Kinds 2 and 34 ask it to face the zone. In File 2, kinds 13 and
   14 also check a condition.
   Both games. */
void Zone_StartInteractionForCharacter(ProxyCmd *c) {
    f32 offset[3];
    f32 facing[3];
    f32 zonePos[3];
    f32 spot[3];
    f32 mat[16];
    Vec3 forward = D_006D6D90;
    DrawObjFull *o = c->actor;
    s32 who;
    s32 slot;
    s32 row;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    if (is_session_offline() == 1) {
        who = o->kind;
    } else {
        who = 0;
    }
    func_00340310(0, c->yaw, 0, (Mat44 *)mat);
    flmatGetTrans(zonePos, &D_00470090.partMtx[c->pose].m[0][0]);
    switch (c->kind) {
    case 2:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        flvecApplyMat33(offset, &D_006D7810[(u8)o->motionGroup].x, mat);
        func_003404F0(spot, zonePos, offset);
        flvecNormalize(offset);
        func_00340310(0, o->rot[1], 0, (Mat44 *)mat);
        flvecApplyMat33(facing, &forward.x, mat);
        if (flvecInnerProduct(offset, facing) <= 0.0f) {
            flvecCopy(o->standPos, spot);
            break;
        }
        goto end; /* match: a `return` here leaves the delay slots of the switch's compares empty */
    case 3:
        slot = c->id1;
        memset(&gJobs[who][slot], 0, sizeof(Job));
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, 4, D_006D67B0[0], o->kind);
        gJobs[who][slot].args[0] = c->mode1;
        gJobs[who][slot].args[1] = (s32)c;
        goto end;
    case 4:
        slot = c->id1;
        memset(&gJobs[who][slot], 0, sizeof(Job));
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, 3, gZoneInteractionJob[0], o->kind);
        gJobs[who][slot].args[0] = c->mode1;
        gJobs[who][slot].args[1] = (s32)c;
        goto end;
    case 14:
#ifdef VERSION_F2
        if (!Script_CheckCharacterCondition(o, (CheckRec *)&c->mode1)) {
            goto end;
        }
#endif
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        o->doorAction = 0x13;
        flvecApplyMat33(offset, &D_006D7840.x, mat);
        func_003404F0(o->standPos, zonePos, offset);
        PUT_ZONE_FLAG(c->mode1, c->id1);
        PUT_ZONE_FLAG(c->mode2, c->id2);
        break;
    case 13:
#ifdef VERSION_F2
        if (!Script_CheckCharacterCondition(o, (CheckRec *)&c->mode1)) {
            goto end;
        }
#endif
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        o->doorAction = 0x13;
        flvecApplyMat33(offset, &D_006D7860.x, mat);
        func_003404F0(o->standPos, zonePos, offset);
        PUT_ZONE_FLAG(c->mode1, c->id1);
        PUT_ZONE_FLAG(c->mode2, c->id2);
        break;
    case 15:
    case 16:
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    case 26:
    case 27:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        row = (u8)o->motionGroup;
        row += (c->kind - 26) * 2;
        flvecApplyMat33(offset, &D_006D7880[row].x, &D_00470090.partMtx[c->pose].m[0][0]);
        func_003404F0(o->standPos, zonePos, offset);
        break;
    case 31:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        flvecApplyMat33(offset, &D_006D78B0.x, &D_00470090.partMtx[c->pose].m[0][0]);
        func_003404F0(o->standPos, zonePos, offset);
        break;
    case 33:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        o->doorAction = 0x2E;
        flmatGetTrans(zonePos, &D_00470090.partMtx[c->pose].m[0][0]);
        flvecApplyMat33(offset, &D_006D7600[c->matrix].x, &D_00470090.partMtx[c->pose].m[0][0]);
        func_003404F0(o->standPos, zonePos, offset);
        PUT_ZONE_FLAG(c->mode1, c->id1);
        PUT_ZONE_FLAG(c->mode2, c->id2);
        break;
    case 34:
        o->standHeading = c->yaw;
        o->doorModel = c->pose;
        flvecApplyMat33(offset, &D_006D78C0.x, &D_00470090.partMtx[c->pose].m[0][0]);
        func_003404F0(spot, zonePos, offset);
        flvecNormalize(offset);
        func_00340310(0, o->rot[1], 0, (Mat44 *)mat);
        flvecApplyMat33(facing, &forward.x, mat);
        if (flvecInnerProduct(offset, facing) <= 0.0f) {
            flvecCopy(o->standPos, spot);
            PUT_ZONE_FLAG(c->mode1, c->id1);
            PUT_ZONE_FLAG(c->mode2, c->id2);
            break;
        }
        goto end;
    default:
        return;
    }
    Actor_QueueReaction(o, (u8)c->kind);
end:;
}
#endif

#ifndef VERSION_F2
void Job_ClaimSpotAndQueueReaction3();
void tick_item_ui_mode_three_confirmation_and_bounded_flag_publication_candidate();
#endif
void Job_StepPromptWait();
void admit_flag68_timer_callback();
#ifdef VERSION_F2
void func_0058E6A0();
#endif

#ifdef VERSION_F2
void (*gZoneKind3Jobs[3])(Job *j) = {
    (void (*)(Job *j))func_0058E6A0, (void (*)(Job *j))Job_StepPromptWait,
    (void (*)(Job *j))admit_flag68_timer_callback,
};

Vec3 gZoneFacingForward = { 0.0f, 0.0f, 1.0f };

Vec3 gZoneKind2Offsets[2] = {
    { 0.0f, 0.0f, -72.5f },
    { 0.0f, 0.0f, -72.5f },
};

Vec3 gZoneKind26Offsets[4] = {
    { -70.0f, 0.0f, 50.0f },
    { -70.0f, 0.0f, 50.0f },
    { 70.0f, 0.0f, 50.0f },
    { 70.0f, 0.0f, 50.0f },
};

Vec3 gZoneKind31Offset = { -60.0f, 0.0f, 25.0f };

Vec3 gZoneKind34Offset = { 0.0f, 0.0f, 60.0f };
#else
void (*D_006D67B0[4])(Job *j) = {
    (void (*)(Job *j))Job_ClaimSpotAndQueueReaction3, (void (*)(Job *j))Job_StepPromptWait,
    (void (*)(Job *j))admit_flag68_timer_callback,
    (void (*)(Job *j))tick_item_ui_mode_three_confirmation_and_bounded_flag_publication_candidate,
};

Vec3 D_006D6D90 = {
    0.0f, 0.0f, 1.0f,
};

Vec3 D_006D7880[4] = {
    { -70.0f, 0.0f, 50.0f },
    { -70.0f, 0.0f, 50.0f },
    { 70.0f, 0.0f, 50.0f },
    { 70.0f, 0.0f, 50.0f },
};

Vec3 D_006D78B0 = {
    -60.0f, 0.0f, 25.0f,
};
#endif

#ifdef VERSION_F2
Vec3 gZoneKind14Offset[2] = {
    { -45.0f, 0.0f, -50.0f },
    { -45.0f, 0.0f, -50.0f },
};

Vec3 gZoneKind13Offset[2] = {
    { 0.0f, 0.0f, -50.0f },
    { 0.0f, 0.0f, -50.0f },
};
#endif

#ifndef VERSION_F2
Vec3 D_006D7860 = {
    0.0f, 0.0f, -50.0f,
};
#endif
