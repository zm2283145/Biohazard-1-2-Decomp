// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_message_dispatch_f2.c */
#define UPSTREAM_F2_PORT 1
/* The messages about enemies that players send each other in File 2: who writes and who applies each kind. */

#include "common.h"
#include "enemy_message_dispatch_f2.h"

/* Applies the message `msg` to its enemy set, by its kind; one that we sent ourselves is left alone.
   Runs when dispatch_received_gameplay_message and dispatch_single_gameplay_message call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_ApplyMessage(s32 n, u8 *msg) {
    u8 kind = msg[0];
    EnemySet *set;
    ActorF2 *o;
    u8 *body;

    if (msg[2] == gGame.playerNo) {
        return;
    }
    body = msg + 4;
    set = &gEnemySets[msg[3]];
    o = NULL;
    switch (kind) {
    case 0:
        o = EnemyMsg_ApplyStepAndTimers(set, body);
        break;
    case 1:
        o = EnemyMsg_ApplyStepOneInterest(set, body);
        break;
    case 2:
        o = Enemy_ApplyHitPlaceMsg2(set, body);
        break;
    case 3:
        o = Enemy_ApplyHitPlaceMsg3(set, body);
        break;
    case 4:
        o = Enemy_ApplyKillCreditMsg4(set, body);
        break;
    case 6:
        o = EnemyMsg_ApplyStepAndTiltB(set, body);
        break;
    case 7:
        o = EnemyMsg_ApplyStepAndTilt(set, body);
        break;
    case 8:
        o = Enemy_ApplyHealthMsg8(set, body);
        break;
    case 9:
        o = Enemy_ApplySetTimerMsg9(set, body);
        break;
    case 10:
        o = Enemy_ApplyPlaceStepMsg16(set, body);
        break;
    case 14:
        o = Enemy_ApplyNodeStepMsg14(set, body);
        break;
    case 17:
        o = Enemy_ApplyHurtMsg17(set, body);
        break;
    case 18:
        o = Enemy_ApplyPlaceBytesMsg18(set, body);
        break;
    case 19:
        o = Enemy_ApplyTargetStepMsg19(set, body);
        break;
    case 20:
        o = Enemy_ApplyPlaceXMsg20(set, body);
        break;
    case 24:
        o = Enemy_ApplyTargetMsg24(set, body);
        break;
    case 25:
        o = Enemy_ApplyInterestMsg25(set, body);
        break;
    case 28:
        o = Enemy_ApplyMoveStepMsg28(set, body);
        break;
    case 29:
        o = Enemy_ApplyHurtStartMsg29(set, body);
        break;
    case 30:
        o = Enemy_ApplyGoalMsg30(set, body);
        break;
    case 31:
        o = Enemy_ApplyPlaceStepMsg31(set, body);
        break;
    case 32:
        o = Enemy_ApplyPlaceStepMsg32(set, body);
        break;
    case 33:
        o = Enemy_ApplyHealthActionMsg33(set, body);
        break;
    case 34:
        o = Enemy_ApplyActionPlaceMsg34(set, body);
        break;
    case 35:
        o = Enemy_ApplyPlaceExtraMsg35(set, body);
        break;
    case 40:
        o = Enemy_ApplyPoseMsg(set, body);
        break;
    case 41:
        o = EnemyMsg_ApplyStepAndPart(set, body);
        break;
    case 42:
        o = Enemy_ApplySetMessage(set, body);
        break;
    case 43:
        o = Enemy_ApplyInterestStepMsg43(set, body);
        break;
    case 44:
        o = Enemy_ApplyInterestStepMsg44(set, body);
        break;
    case 45:
        o = Enemy_ApplyHitStepMsg45(set, body);
        break;
    case 46:
        o = Enemy_ApplyGrabStepMsg46(set, body);
        break;
    case 47:
        o = Enemy_ApplyHoldStepMsg47(set, body);
        break;
    case 50:
        o = (ActorF2 *)Enemy_ApplyNumberByteMsg50(set, body);
        break;
    case 51:
        o = Enemy_ApplyPlaceRoomMsg51(set, body);
        break;
    case 52:
        o = Enemy_ApplySetByteMsg52(set, body);
        break;
    case 53:
        o = Enemy_ApplyPlaceMsg53(set, body);
        break;
    case 54:
        o = Enemy_ApplyDeathMsg54(set, body);
        break;
    case 55:
        o = Enemy_ApplyActionTimersMsg55(set, body);
        break;
    case 56:
        o = Enemy_ApplyRouteBytesMsg56(set, body);
        break;
    case 57:
        o = Enemy_ApplySetFlagsMsg57(set, body);
        break;
    case 58:
        o = Enemy_ApplyPlaceValueMsg58(set, body);
        break;
    case 59:
        o = EnemyMsg_ApplyStepAndGoal(set, body);
        break;
    case 60:
        o = Enemy_ApplyPlaceActionMsg60(set, body);
        break;
    case 61:
        o = Enemy_ApplySlideStepMsg(set, body);
        break;
    case 62:
        o = Enemy_ApplyHurtMsg62(set, body);
        break;
    case 63:
        o = Enemy_ApplyHitBytesMsg63(set, body);
        break;
    case 64:
        o = Enemy_ApplyChaseMsg64(set, body);
        break;
    case 65:
        o = Enemy_ApplyRouteStepMsg65(set, body);
        break;
    case 66:
        o = Enemy_ApplyDeadMsg66(set, body);
        break;
    case 67:
        o = Enemy_ApplyActionMsg67(set, body);
        break;
    case 68:
        o = Enemy_ApplyNodeActionMsg68(set, body);
        break;
    case 69:
        o = Enemy_ApplyHitBytesSameAsMsg63(set, body);
        break;
    case 70:
        o = Enemy_ApplyDeadStartToSet(set, body);
        break;
    case 71:
        o = Enemy_ApplySlideMsg71(set, body);
        break;
    case 72:
        o = Enemy_ApplyStepHealthMsg72(set, body);
        break;
    case 73:
        o = Enemy_ApplySetTimerMsg73(set, body);
        break;
    case 74:
        o = Enemy_ApplyTimerStepMsg74(set, body);
        break;
    case 76:
        o = Enemy_ApplyGoalMsg76(set, body);
        break;
    case 77:
        o = Enemy_ApplySetHealthFlagMsg(set, body);
        break;
    case 78:
        o = Enemy_ApplySetHealthMsg78(set, body);
        break;
    case 79:
        o = Enemy_ApplySetBytesMsg79(set, body);
        break;
    case 87:
        o = Enemy_ApplyTargetActionMsg87(set, body);
        break;
    case 88:
        o = Enemy_ApplyFollowMsg88(set, body);
        break;
    case 89:
        o = Enemy_ApplyDeadStartMsg89(set, body);
        break;
    case 90:
        o = Enemy_ApplyGoalStepMsg90(set, body);
        break;
    }
    if (o != NULL) {
        *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    }
}

/* Writes the message of kind `kind` about an enemy, by its kind, and counts it; not for one that is only ours, or that
   is in another room than its set.
   Runs when conditionally_encode_actor_action_and_flush_changed_record_candidate calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_WriteMessage(ActorF2 *o, s32 kind, u8 *count) {
    EnemySet *set;

    if (o->unkBB4 == 1) {
        return;
    }
    if (o->unkBB2 != 0 && o->room != D_0071A052[o->set].v) {
        return;
    }
    ++*count;
    gNetMsg[0] = kind;
    gNetMsg[1] = D_006DC780[kind];
    gNetMsg[3] = o->set;
    set = &gEnemySets[o->set];
    switch (kind) {
    case 0:
        Enemy_WritePlaceStepMsg0(o, set);
        break;
    case 1:
        Enemy_WritePlaceStepMsg1(o, set);
        break;
    case 2:
        EnemyMsg_WriteHurtStep(o, set);
        break;
    case 3:
        EnemyMsg_WriteHurtStepB(o, set);
        break;
    case 4:
        Enemy_WriteKillCreditMsg4(o, set);
        break;
    case 6:
        Enemy_WritePlaceTiltMsg6(o, set);
        break;
    case 7:
        Enemy_WritePlaceTiltMsg7(o, set);
        break;
    case 8:
        Enemy_WriteHealthMsg8(o, set);
        break;
    case 9:
        Enemy_WriteSetTimerMsg9(o, set);
        break;
    case 10:
        Enemy_WriteAllFieldsMsg(o, set);
        break;
    case 14:
        Enemy_WritePlaceScoreMsg14(o, set);
        break;
    case 17:
        Enemy_WriteHurtMsg17(o, set);
        break;
    case 18:
        Enemy_WritePlaceBytesMsg18(o, set);
        break;
    case 19:
        Enemy_WritePlaceScoreStepMsg19(o, set);
        break;
    case 20:
        Enemy_WritePlaceXMsg20(o, set);
        break;
    case 24:
        Enemy_WriteTargetMsg24(o, set);
        break;
    case 25:
        Enemy_WriteInterestMsg25(o, set);
        break;
    case 28:
        Enemy_WriteMoveStepMsg28(o, set);
        break;
    case 29:
        Enemy_WriteHurtStartMsg29(o, set);
        break;
    case 30:
        Enemy_WriteGoalMsg30(o, set);
        break;
    case 31:
        func_006EB720(o, set);
        break;
    case 32:
        func_006EB9E0(o, set);
        break;
    case 33:
        Enemy_WriteHealthActionMsg33(o, set);
        break;
    case 34:
        Enemy_WriteActionPlaceMsg34(o, set);
        break;
    case 40:
        Enemy_WritePlaceByteFullMsg40(o, set);
        break;
    case 41:
        Enemy_WritePlaceByteFullMsg41(o, set);
        break;
    case 42:
        Enemy_WritePlaceFullMsg42(o, set);
        break;
    case 43:
        Enemy_WriteInterestStepMsg43(o, set);
        break;
    case 44:
        Enemy_WriteInterestStepMsg44(o, set);
        break;
    case 45:
        Enemy_WriteHitMsg(o, set);
        break;
    case 46:
        Enemy_WritePlaceFullMsg46(o, set);
        break;
    case 47:
        Enemy_WriteActionTargetMsg47(o, set);
        break;
    case 50:
        Enemy_WriteNumberByteMsg50(o, set);
        break;
    case 52:
        Enemy_WriteSetByteMsg52(o, set);
        break;
    case 53:
        Enemy_WritePlaceMsg53(o, set);
        break;
    case 55:
        Enemy_WriteActionTimersMsg55(o, set);
        break;
    case 56:
        Enemy_WriteRouteBytesMsg56(o, set);
        break;
    case 57:
        Enemy_WriteSetFlagsMsg57(o, set);
        break;
    case 59:
        Enemy_WriteRouteMsg59(o, set);
        break;
    case 60:
        Enemy_WritePlaceActionMsg60(o, set);
        break;
    case 61:
        Enemy_WriteTimerActionMsg61(o, set);
        break;
    case 62:
        Enemy_WriteHurtMsg62(o, set);
        break;
    case 63:
        Enemy_WriteHitBytesMsg63(o, set);
        break;
    case 64:
        Enemy_WriteGoalStepMsg(o, set);
        break;
    case 65:
        Enemy_WriteRouteStepMsg65(o, set);
        break;
    case 66:
        Enemy_WriteDeadMsg66(o, set);
        break;
    case 67:
        Enemy_WritePlaceHealthActionMsg67(o, set);
        break;
    case 68:
        Enemy_WriteActionBytesMsg68(o, set);
        break;
    case 69:
        Enemy_WriteHitBytesSameAsMsg63(o, set);
        break;
    case 70:
        Enemy_WriteDeadStartBytes(o, set);
        break;
    case 71:
        Enemy_WriteHealthPlaceMsg71(o, set);
        break;
    case 72:
        Enemy_WriteStepHealthMsg72(o, set);
        break;
    case 74:
        Enemy_WriteTimerStepMsg74(o, set);
        break;
    case 87:
        Enemy_WriteTargetActionMsg87(o, set);
        break;
    case 88:
        Enemy_WriteFollowMsg88(o, set);
        break;
    case 89:
        Enemy_WriteDeadStartMsg89(o, set);
        break;
    case 90:
        Enemy_WriteGoalStepMsg90(o, set);
        break;
    }
}
