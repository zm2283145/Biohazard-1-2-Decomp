/* BOTH GAMES | game > player > crawl_and_weapon_steps.c */
/* Crawling under low obstacles, bounded probe walks, and raising held weapons in action 2. */

#ifdef VERSION_F2
#define D_006F16F0 D_007326E0 /* File 2's address of the table */
#endif

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "player_movement.h"
#include "char_action_steps.h"
#include "door_walk_on.h"

#ifndef VERSION_F2
typedef struct {
    u32 w0;
    u32 w1;
} AimAxisKeyF1;

typedef struct {
    AimAxisKeyF1 *keys;
    s32 count;
} AimAxisTrackF1;
#endif

#ifndef VERSION_F2
void Char_StepAim();
void Char_StepAimAtTarget();
void Char_StepAimBlend();
void Char_StepAimMotion();
void Char_StepAimTurnNeg();
void Char_StepAimTurnPos();
void Char_StepBurstFire();
void Char_StepFire();
void Char_StepMultiShot();
void Char_StepShotEnd();
void Char_StepShotFollowUp();
void Char_StepStand();
void Char_StepStyleShot();
void Char_StepTilt();
void Char_StepTiltTurn();
void Char_StepUseItem();
void actor_action_two_state11();
void actor_action_two_state14_event_followup();
void actor_action_two_state15_descriptor_hold();
void actor_action_two_state17_frame40();
void actor_action_two_state18_frame16();
void actor_action_two_state19_short();
void actor_action_two_state1b();
void actor_action_two_states0f_10_event_followup_descriptor_candidate();
#endif

#ifndef VERSION_F2
void (*D_006DF100[28])(Character *o) = {
    (void (*)(Character *o))Char_StepRaiseWeapon, (void (*)(Character *o))Char_StepAim,
    (void (*)(Character *o))Char_StepFire, (void (*)(Character *o))Char_StepStyleShot,
    (void (*)(Character *o))Char_StepUseItem, (void (*)(Character *o))Char_StepAimTurnNeg,
    (void (*)(Character *o))Char_StepAimTurnPos, (void (*)(Character *o))Char_StepShotEnd,
    (void (*)(Character *o))Char_StepAimMotion, (void (*)(Character *o))Char_StepAimBlend,
    (void (*)(Character *o))Char_StepAimAtTarget, (void (*)(Character *o))Char_StepShotFollowUp,
    (void (*)(Character *o))Char_StepBurstFire, (void (*)(Character *o))Char_StepMultiShot,
    (void (*)(Character *o))Char_StepStyleShot,
    (void (*)(Character *o))actor_action_two_states0f_10_event_followup_descriptor_candidate,
    (void (*)(Character *o))actor_action_two_states0f_10_event_followup_descriptor_candidate,
    (void (*)(Character *o))actor_action_two_state11, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_StepStand, (void (*)(Character *o))actor_action_two_state14_event_followup,
    (void (*)(Character *o))actor_action_two_state15_descriptor_hold, (void (*)(Character *o))Char_StepTilt,
    (void (*)(Character *o))actor_action_two_state17_frame40,
    (void (*)(Character *o))actor_action_two_state18_frame16, (void (*)(Character *o))actor_action_two_state19_short,
    (void (*)(Character *o))Char_StepTiltTurn, (void (*)(Character *o))actor_action_two_state1b,
};

AimAxisKeyF1 D_006EFAA0[16] = {
    { 0xBEDC9774u, 0x00000000u },
    { 0xBF0F1498u, 0x0000000Eu },
    { 0xBF0CA8F4u, 0x00000012u },
    { 0xBEAC41DDu, 0x00000024u },
    { 0xBE869A70u, 0x00000027u },
    { 0xBE56ED24u, 0x0000002Au },
    { 0xBEAA04F3u, 0x00000032u },
    { 0xBEDADFB5u, 0x00000035u },
    { 0xBF029D62u, 0x00000039u },
    { 0xBF08E0CAu, 0x0000003Eu },
    { 0xBF01CA5Cu, 0x00000043u },
    { 0xBEAB966Cu, 0x0000004Du },
    { 0xBE8B88ECu, 0x00000052u },
    { 0xBE7EE2CAu, 0x00000055u },
    { 0xBE61C9B4u, 0x0000005Eu },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006EFB20[12] = {
    { 0x3E0F9054u, 0x00000000u },
    { 0x3E2507EAu, 0x00000006u },
    { 0xBC836007u, 0x00000010u },
    { 0xBD27E847u, 0x00000013u },
    { 0xBC91819Du, 0x0000001Bu },
    { 0xBDAEE632u, 0x00000020u },
    { 0xBEC946A2u, 0x00000027u },
    { 0xBEECA490u, 0x0000002Bu },
    { 0xBF5D23E6u, 0x00000035u },
    { 0xBF72C15Du, 0x00000039u },
    { 0xBF89757Du, 0x0000004Du },
    { 0xBF688334u, 0x0000005Eu },
};

AimAxisKeyF1 D_006EFB80[16] = {
    { 0xBDCDD378u, 0x00000000u },
    { 0xBE3C9EEDu, 0x00000007u },
    { 0xBCFD0D06u, 0x0000000Fu },
    { 0xBC3BA55Du, 0x00000012u },
    { 0xBD421188u, 0x00000016u },
    { 0xBDFA20DEu, 0x0000001Bu },
    { 0xBE162E90u, 0x00000020u },
    { 0x3DF8AD25u, 0x00000026u },
    { 0x3E930F06u, 0x0000002Au },
    { 0x3EBD01C1u, 0x00000032u },
    { 0x3F098CE3u, 0x00000039u },
    { 0x3F196A48u, 0x0000003Eu },
    { 0x3F12830Au, 0x00000043u },
    { 0x3EB2B7BBu, 0x0000004Du },
    { 0x3E8BBF72u, 0x00000052u },
    { 0x3E57913Fu, 0x0000005Eu },
};

AimAxisKeyF1 D_006EFC00[20] = {
    { 0xBEFF2EF1u, 0x00000000u },
    { 0xBED997C4u, 0x00000005u },
    { 0xBF55BDE8u, 0x00000008u },
    { 0xC03F9553u, 0x00000011u },
    { 0x407E8D22u, 0x00000016u },
    { 0x41529B09u, 0x0000001Bu },
    { 0x4194E41Bu, 0x0000001Eu },
    { 0x419C5A90u, 0x0000001Fu },
    { 0x419AA48Fu, 0x00000021u },
    { 0x41480B0Fu, 0x00000024u },
    { 0x3FA6BACFu, 0x00000027u },
    { 0xC00E719Bu, 0x00000028u },
    { 0xC0757447u, 0x0000002Au },
    { 0xC0AAA8DDu, 0x0000002Du },
    { 0xC0A486DDu, 0x00000030u },
    { 0xC0D435C6u, 0x00000038u },
    { 0xC0D81E77u, 0x00000043u },
    { 0xC0ED14FDu, 0x0000004Du },
    { 0xC0C7E2F8u, 0x0000005Eu },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006EFCA0[24] = {
    { 0xC058090Fu, 0x00000000u },
    { 0xC086ADFDu, 0x00000009u },
    { 0xC0FB3E42u, 0x00000016u },
    { 0xC0E08B35u, 0x0000001Bu },
    { 0xC03A37EBu, 0x0000001Eu },
    { 0xBF9896C4u, 0x0000001Fu },
    { 0x3FA98466u, 0x00000020u },
    { 0x40A1F6CFu, 0x00000021u },
    { 0x40EB073Au, 0x00000022u },
    { 0x4129E037u, 0x00000024u },
    { 0x4138F7D9u, 0x00000025u },
    { 0x4088B085u, 0x00000027u },
    { 0xC0E06469u, 0x0000002Au },
    { 0xC0EBE5D6u, 0x0000002Cu },
    { 0xC0D907F9u, 0x0000002Du },
    { 0xC0A4F479u, 0x0000002Fu },
    { 0xC0B1F5E2u, 0x00000033u },
    { 0xC09E0464u, 0x00000038u },
    { 0xC09DB205u, 0x0000003Bu },
    { 0xC0AEF577u, 0x0000003Eu },
    { 0xC0AF9A09u, 0x00000043u },
    { 0xC0CF1ABBu, 0x00000052u },
    { 0xC0DCDAE6u, 0x0000005Eu },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006EFD60[22] = {
    { 0x40E6CBF9u, 0x00000000u },
    { 0x40FB3806u, 0x0000000Cu },
    { 0x40C1B1F4u, 0x00000011u },
    { 0x3D6C332Fu, 0x00000016u },
    { 0xC1045CCFu, 0x0000001Bu },
    { 0xC122E89Du, 0x0000001Eu },
    { 0xC11BC9DEu, 0x0000001Fu },
    { 0xC0FFF217u, 0x00000020u },
    { 0xC0ADA27Du, 0x00000021u },
    { 0xC00AA4DBu, 0x00000022u },
    { 0x40862079u, 0x00000024u },
    { 0x410152FCu, 0x00000026u },
    { 0x40FF3157u, 0x00000027u },
    { 0x40A1FAB5u, 0x0000002Au },
    { 0x4069938Au, 0x0000002Cu },
    { 0x4070753Au, 0x0000002Du },
    { 0x40842B17u, 0x0000002Fu },
    { 0x40E4D0FCu, 0x00000039u },
    { 0x40F2A002u, 0x0000003Eu },
    { 0x40E7BF96u, 0x0000004Du },
    { 0x40C72B75u, 0x00000058u },
    { 0x40C2BCDEu, 0x0000005Eu },
};

AimAxisKeyF1 D_006EFE10[20] = {
    { 0xBEDC9774u, 0x00000000u },
    { 0xBF14B999u, 0x00000005u },
    { 0xBF13A68Bu, 0x00000009u },
    { 0xBF10F649u, 0x0000000Cu },
    { 0xBF0E4756u, 0x00000012u },
    { 0xBF071FBCu, 0x00000017u },
    { 0xBEFB4ACBu, 0x0000001Cu },
    { 0xBEE81605u, 0x00000020u },
    { 0xBECD909Fu, 0x00000023u },
    { 0xBE609529u, 0x0000002Au },
    { 0xBE6F9B13u, 0x0000002Fu },
    { 0xBF029D62u, 0x0000003Au },
    { 0xBF08A3D7u, 0x0000003Fu },
    { 0xBF00C272u, 0x00000044u },
    { 0xBEA7BA23u, 0x0000004Eu },
    { 0xBE886CA9u, 0x00000053u },
    { 0xBE79F623u, 0x00000056u },
    { 0xBE6220BCu, 0x0000005Du },
    { 0xBE61C9B4u, 0x0000005Eu },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006EFEB0[16] = {
    { 0x3E0F9054u, 0x00000000u },
    { 0xBDA49A99u, 0x00000005u },
    { 0xBD95781Cu, 0x00000009u },
    { 0xBC873797u, 0x0000000Fu },
    { 0xBD1F17BEu, 0x00000016u },
    { 0xBC8B2E9Du, 0x00000019u },
    { 0xBCE4C511u, 0x00000020u },
    { 0xBE15AA2Eu, 0x00000023u },
    { 0xBEAD45A6u, 0x00000026u },
    { 0xBEF9B6F6u, 0x0000002Du },
    { 0xBF66136Eu, 0x00000037u },
    { 0xBF72C15Du, 0x0000003Au },
    { 0xBF7D9696u, 0x0000003Fu },
    { 0xBF882B17u, 0x0000004Eu },
    { 0xBF784B1Bu, 0x00000056u },
    { 0xBF688334u, 0x0000005Eu },
};

AimAxisKeyF1 D_006EFF30[20] = {
    { 0xBDCDD378u, 0x00000000u },
    { 0x3B44AC6Du, 0x00000005u },
    { 0x3C8D9514u, 0x0000000Au },
    { 0xBD2AC322u, 0x0000000Eu },
    { 0xBD1B6B2Bu, 0x00000011u },
    { 0x3CBD640Fu, 0x00000014u },
    { 0xBC5651B1u, 0x00000018u },
    { 0xBE0C0618u, 0x0000001Eu },
    { 0xBE1AA1D7u, 0x00000021u },
    { 0x3DF8AD25u, 0x00000027u },
    { 0x3E930F06u, 0x0000002Bu },
    { 0x3EBCFE37u, 0x00000033u },
    { 0x3F098CE3u, 0x0000003Au },
    { 0x3F1932A5u, 0x0000003Fu },
    { 0x3F117E35u, 0x00000044u },
    { 0x3EAE7664u, 0x0000004Eu },
    { 0x3E882774u, 0x00000053u },
    { 0x3E74DCECu, 0x00000056u },
    { 0x3E57913Fu, 0x0000005Eu },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006EFFD0[6] = {
    { 0xBEFF2EF1u, 0x00000000u },
    { 0xC16F7176u, 0x00000005u },
    { 0xC187220Fu, 0x00000008u },
    { 0xC0C6C99Du, 0x0000000Eu },
    { 0xC0BB2B75u, 0x00000011u },
    { 0xBFB3BC90u, 0x00000014u },
};

u32 D_006F0000[36] = {
    0x403D3B3AU, 0x00000016U, 0x40E0D11CU, 0x00000018U, 0x41365D25U, 0x0000001AU, 0x417BE6E4U, 0x0000001CU,
    0x41A67E4DU, 0x00000020U, 0x41A001AEU, 0x00000022U, 0x4180274DU, 0x00000024U, 0x408D5365U, 0x00000027U,
    0xC02D4B88U, 0x0000002AU, 0xC086EF6DU, 0x0000002BU, 0xC09511DAU, 0x00000031U, 0xC0BEEE05U, 0x00000035U,
    0xC0D4C57CU, 0x00000039U, 0xC0D70B91U, 0x00000046U, 0xC0EAEB83U, 0x0000004EU, 0xC0E156D0U, 0x00000052U,
    0xC0C7E2F8U, 0x0000005EU, 0x00000000U, 0x00000000U,
};

AimAxisKeyF1 D_006F0090[30] = {
    { 0xC058090Fu, 0x00000000u },
    { 0xBFD90C67u, 0x00000004u },
    { 0xC08E7B5Du, 0x00000007u },
    { 0xC0ED3A52u, 0x0000000Au },
    { 0xC0C8794Au, 0x00000010u },
    { 0xC0DC5D85u, 0x00000012u },
    { 0xC0F65A59u, 0x00000013u },
    { 0xC0F91B28u, 0x00000016u },
    { 0xC0E4E0E1u, 0x00000018u },
    { 0xC0E13F07u, 0x00000019u },
    { 0xC0B62410u, 0x0000001Cu },
    { 0xC0AB3A4Du, 0x0000001Du },
    { 0xC0612E62u, 0x0000001Fu },
    { 0xBDD4F9C2u, 0x00000021u },
    { 0x406225C0u, 0x00000022u },
    { 0x4115B328u, 0x00000024u },
    { 0x412CF4E6u, 0x00000026u },
    { 0x4100D5BCu, 0x00000027u },
    { 0xC0877252u, 0x0000002Au },
    { 0xC0A8D979u, 0x00000030u },
    { 0xC0B318D7u, 0x00000035u },
    { 0xC09DE849u, 0x00000039u },
    { 0xC09DC620u, 0x0000003Cu },
    { 0xC0AEF19Fu, 0x0000003Fu },
    { 0xC0AF7C0Bu, 0x00000044u },
    { 0xC0B878B8u, 0x00000049u },
    { 0xC0CEB31Au, 0x00000053u },
    { 0xC0D9D608u, 0x00000056u },
    { 0xC0DCDAE6u, 0x0000005Eu },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F0180[28] = {
    { 0x40E6CBF9u, 0x00000000u },
    { 0x410807EEu, 0x00000003u },
    { 0x404E40C4u, 0x0000000Au },
    { 0x4081A2D1u, 0x0000000Du },
    { 0x408DCF53u, 0x00000010u },
    { 0x400F523Fu, 0x00000012u },
    { 0xC06E041Du, 0x00000018u },
    { 0xC0B241F0u, 0x0000001Au },
    { 0xC0F6BA64u, 0x0000001Cu },
    { 0xC10F8679u, 0x0000001Du },
    { 0xC12D2305u, 0x0000001Eu },
    { 0xC13D0443u, 0x0000001Fu },
    { 0xC13220BAu, 0x00000020u },
    { 0xC09BC4D6u, 0x00000022u },
    { 0x3F93F5F9u, 0x00000024u },
    { 0x40995D64u, 0x00000026u },
    { 0x40BF859Du, 0x00000027u },
    { 0x4060CBD1u, 0x0000002Au },
    { 0x401E9C49u, 0x0000002Du },
    { 0x4050764Bu, 0x00000030u },
    { 0x40B3D554u, 0x00000035u },
    { 0x40F2D11Cu, 0x0000003Fu },
    { 0x40F1C68Fu, 0x0000004Cu },
    { 0x40EB0377u, 0x0000004Fu },
    { 0x40DD4FE6u, 0x00000052u },
    { 0x40DA247Fu, 0x00000055u },
    { 0x40CD438Bu, 0x00000058u },
    { 0x40C2BCDEu, 0x0000005Eu },
};

AimAxisKeyF1 D_006F0260[18] = {
    { 0xBC1EA9A4u, 0x00000000u },
    { 0xBED91234u, 0x0000000Cu },
    { 0xBF0E4756u, 0x00000011u },
    { 0xBF09206Du, 0x00000016u },
    { 0xBEC0D77Bu, 0x00000020u },
    { 0xBEAC41DDu, 0x00000024u },
    { 0xBE869A70u, 0x00000027u },
    { 0xBE56ED24u, 0x0000002Au },
    { 0xBEAA04F3u, 0x00000032u },
    { 0xBEDADFB5u, 0x00000035u },
    { 0xBF029D62u, 0x00000039u },
    { 0xBF08E0CAu, 0x0000003Eu },
    { 0xBF01CA5Cu, 0x00000043u },
    { 0xBEAB966Cu, 0x0000004Du },
    { 0xBE8B88ECu, 0x00000052u },
    { 0xBE7EE2CAu, 0x00000055u },
    { 0xBE6332F0u, 0x0000005Cu },
    { 0xBE61C9B4u, 0x0000005Eu },
};

AimAxisKeyF1 D_006F02F0[14] = {
    { 0x3CD54541u, 0x00000000u },
    { 0x3D01669Du, 0x0000000Cu },
    { 0xBCE3326Au, 0x00000011u },
    { 0xBD1A9974u, 0x00000016u },
    { 0xBC8E94EEu, 0x0000001Bu },
    { 0xBDAEE632u, 0x00000020u },
    { 0xBE90800Fu, 0x00000024u },
    { 0xBEC946A2u, 0x00000027u },
    { 0xBEECA490u, 0x0000002Bu },
    { 0xBF5D23E6u, 0x00000035u },
    { 0xBF72C15Du, 0x00000039u },
    { 0xBF89757Du, 0x0000004Du },
    { 0xBF7B0EE5u, 0x00000055u },
    { 0xBF688334u, 0x0000005Eu },
};

AimAxisKeyF1 D_006F0360[20] = {
    { 0xBD59FA12u, 0x00000000u },
    { 0xBD47C73Fu, 0x00000005u },
    { 0xBC50F627u, 0x0000000Du },
    { 0xBC53176Au, 0x00000011u },
    { 0xBD7D70A4u, 0x00000016u },
    { 0xBE049731u, 0x0000001Bu },
    { 0xBE19A62Fu, 0x0000001Fu },
    { 0xBDCEC0F9u, 0x00000022u },
    { 0x3DF8AD25u, 0x00000026u },
    { 0x3E930F06u, 0x0000002Au },
    { 0x3EA2C190u, 0x0000002Eu },
    { 0x3EBD01C1u, 0x00000032u },
    { 0x3F098CE3u, 0x00000039u },
    { 0x3F196A48u, 0x0000003Eu },
    { 0x3F12830Au, 0x00000043u },
    { 0x3EF0B780u, 0x00000048u },
    { 0x3EB2B7BBu, 0x0000004Du },
    { 0x3E8BBF72u, 0x00000052u },
    { 0x3E7AB10Cu, 0x00000055u },
    { 0x3E57913Fu, 0x0000005Eu },
};

AimAxisKeyF1 D_006F0400[28] = {
    { 0xC10A30D6u, 0x00000000u },
    { 0xC103E353u, 0x00000005u },
    { 0xC0F64393u, 0x00000008u },
    { 0xC0DE8CBDu, 0x0000000Cu },
    { 0x3E361D43u, 0x00000013u },
    { 0x4087AE4Bu, 0x00000016u },
    { 0x414C949Au, 0x0000001Bu },
    { 0x418FBFC1u, 0x0000001Eu },
    { 0x41984E1Cu, 0x0000001Fu },
    { 0x419B4CDDu, 0x00000020u },
    { 0x419D8851u, 0x00000021u },
    { 0x4193E113u, 0x00000022u },
    { 0x414F277Cu, 0x00000024u },
    { 0x40A1836Fu, 0x00000026u },
    { 0x40053669u, 0x00000027u },
    { 0xBFC129C3u, 0x00000029u },
    { 0xC05C3911u, 0x0000002Au },
    { 0xC07F02D1u, 0x0000002Du },
    { 0xC08DDECCu, 0x00000030u },
    { 0xC0BEFBF8u, 0x00000034u },
    { 0xC0D435C6u, 0x00000038u },
    { 0xC0D81E75u, 0x00000043u },
    { 0xC0E7A74Cu, 0x00000048u },
    { 0xC0ED1498u, 0x0000004Du },
    { 0xC0DE67BAu, 0x00000052u },
    { 0xC0C5AB4Eu, 0x0000005Bu },
    { 0xC0C7E4D4u, 0x0000005Eu },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F04E0[26] = {
    { 0xC050FE3Bu, 0x00000000u },
    { 0xC09DC151u, 0x00000005u },
    { 0xC0B14F5Bu, 0x00000008u },
    { 0xC0C661CAu, 0x0000000Cu },
    { 0xC11402D4u, 0x00000011u },
    { 0xC12906ADu, 0x00000016u },
    { 0xC10E58CFu, 0x0000001Bu },
    { 0xC08C5732u, 0x0000001Eu },
    { 0xC020AACEu, 0x0000001Fu },
    { 0x3DBD0310u, 0x00000020u },
    { 0x405B45A2u, 0x00000021u },
    { 0x40BB2068u, 0x00000022u },
    { 0x4122FC5Bu, 0x00000024u },
    { 0x40E4A33Au, 0x00000026u },
    { 0x40810E4Eu, 0x00000027u },
    { 0xC04B5D1Cu, 0x00000029u },
    { 0xC0E76199u, 0x0000002Au },
    { 0xC0AA65B4u, 0x0000002Fu },
    { 0xC0B252ACu, 0x00000033u },
    { 0xC0A31CE9u, 0x00000037u },
    { 0xC09C4D4Fu, 0x0000003Au },
    { 0xC0AEF577u, 0x0000003Eu },
    { 0xC0AF9A09u, 0x00000043u },
    { 0xC0B8C0FFu, 0x00000048u },
    { 0xC0DA31D1u, 0x00000055u },
    { 0xC0DCDAFBu, 0x0000005Eu },
};

AimAxisKeyF1 D_006F05B0[26] = {
    { 0x40F215CAu, 0x00000000u },
    { 0x408FC439u, 0x00000006u },
    { 0x3FFABA7Cu, 0x0000000Du },
    { 0xBEF6A5F8u, 0x00000011u },
    { 0xC0B23A97u, 0x00000016u },
    { 0xC14CB09Fu, 0x0000001Bu },
    { 0xC1480922u, 0x0000001Eu },
    { 0xC138E6A5u, 0x0000001Fu },
    { 0xC120751Bu, 0x00000020u },
    { 0xC0DF5F89u, 0x00000021u },
    { 0xC085941Fu, 0x00000022u },
    { 0x3F41A6A4u, 0x00000024u },
    { 0x408C240Eu, 0x00000026u },
    { 0x408ACB43u, 0x00000027u },
    { 0x4017D2E1u, 0x00000029u },
    { 0x3FDF0907u, 0x0000002Au },
    { 0x3FC4C227u, 0x0000002Cu },
    { 0x409FCFB1u, 0x00000033u },
    { 0x40BBF2DEu, 0x00000036u },
    { 0x40E4D0FCu, 0x00000039u },
    { 0x40F2A004u, 0x0000003Eu },
    { 0x40EE4469u, 0x00000044u },
    { 0x40E7C06Cu, 0x0000004Du },
    { 0x40C729DFu, 0x00000058u },
    { 0x40C2BA7Cu, 0x0000005Eu },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F0680[20] = {
    { 0xBEDC9774u, 0x00000000u },
    { 0xBEC4EBDDu, 0x00000004u },
    { 0xBEEAE925u, 0x00000008u },
    { 0xBF0F2D0Au, 0x0000000Fu },
    { 0xBF0E4756u, 0x00000012u },
    { 0xBF02D9E0u, 0x00000017u },
    { 0xBEE24420u, 0x0000001Cu },
    { 0xBEC0D77Bu, 0x00000021u },
    { 0xBEAC41DDu, 0x00000025u },
    { 0xBE869A70u, 0x00000028u },
    { 0xBE56ED24u, 0x0000002Bu },
    { 0xBEA9F601u, 0x00000033u },
    { 0xBEDAC98Eu, 0x00000036u },
    { 0xBF029D62u, 0x0000003Au },
    { 0xBF08A3D7u, 0x0000003Fu },
    { 0xBF00C272u, 0x00000044u },
    { 0xBEA7BA23u, 0x0000004Eu },
    { 0xBE886CA9u, 0x00000053u },
    { 0xBE79F623u, 0x00000056u },
    { 0xBE61C9B4u, 0x0000005Eu },
};

AimAxisKeyF1 D_006F0720[18] = {
    { 0x3E0F9054u, 0x00000000u },
    { 0x3E5EFBF4u, 0x00000006u },
    { 0x3CF3E469u, 0x0000000Bu },
    { 0xBD3C83A9u, 0x0000000Fu },
    { 0xBCE3326Au, 0x00000012u },
    { 0xBD924D90u, 0x00000016u },
    { 0xBD14F69Du, 0x0000001Cu },
    { 0xBDAEE632u, 0x00000021u },
    { 0xBE90800Fu, 0x00000025u },
    { 0xBEC946A2u, 0x00000028u },
    { 0xBEECA3C6u, 0x0000002Cu },
    { 0xBF3CA17Bu, 0x00000033u },
    { 0xBF5D14C2u, 0x00000036u },
    { 0xBF72C15Du, 0x0000003Au },
    { 0xBF7D9696u, 0x0000003Fu },
    { 0xBF882B17u, 0x0000004Eu },
    { 0xBF784B1Bu, 0x00000056u },
    { 0xBF688334u, 0x0000005Eu },
};

AimAxisKeyF1 D_006F07B0[22] = {
    { 0xBDCDD378u, 0x00000000u },
    { 0xBDCA45D4u, 0x00000003u },
    { 0xBE0B6BB1u, 0x00000007u },
    { 0xBDCC21E2u, 0x0000000Bu },
    { 0xBBB90215u, 0x00000010u },
    { 0x3B9EF523u, 0x00000013u },
    { 0xBBF81627u, 0x00000017u },
    { 0xBDD5C960u, 0x0000001Cu },
    { 0xBE162E90u, 0x00000021u },
    { 0x3E930F06u, 0x0000002Bu },
    { 0x3EA2C387u, 0x0000002Fu },
    { 0x3EBCFE37u, 0x00000033u },
    { 0x3EE1D8C7u, 0x00000036u },
    { 0x3F098CE3u, 0x0000003Au },
    { 0x3F1932A5u, 0x0000003Fu },
    { 0x3F117E35u, 0x00000044u },
    { 0x3EED084Fu, 0x00000049u },
    { 0x3EAE7664u, 0x0000004Eu },
    { 0x3E882774u, 0x00000053u },
    { 0x3E74DCECu, 0x00000056u },
    { 0x3E57913Fu, 0x0000005Eu },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F0860[22] = {
    { 0xBEFF2EF1u, 0x00000000u },
    { 0xC01A1BACu, 0x00000003u },
    { 0xC0CDEB20u, 0x00000008u },
    { 0xC0A7FD1Eu, 0x0000000Bu },
    { 0xC0947B35u, 0x0000000Eu },
    { 0xC0A2E823u, 0x00000012u },
    { 0x403844B7u, 0x00000017u },
    { 0x415D06CDu, 0x0000001Cu },
    { 0x419D61D5u, 0x0000001Fu },
    { 0x41A8BB10u, 0x00000022u },
    { 0x41522709u, 0x00000025u },
    { 0xBFCF34C6u, 0x00000029u },
    { 0xC090FB5Fu, 0x0000002Du },
    { 0xC08FF647u, 0x00000030u },
    { 0xC0D9D864u, 0x0000003Au },
    { 0xC0D42CB8u, 0x0000003Fu },
    { 0xC0D74819u, 0x00000044u },
    { 0xC0EAEB83u, 0x0000004Eu },
    { 0xC0E12C73u, 0x00000052u },
    { 0xC0CEC2EAu, 0x00000058u },
    { 0xC0C7E2F8u, 0x0000005Eu },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F0910[20] = {
    { 0xC058090Fu, 0x00000000u },
    { 0xC0DF3FD3u, 0x00000007u },
    { 0xC0E8DF96u, 0x0000000Au },
    { 0xC0C3B088u, 0x0000000Du },
    { 0xC10A4A5Au, 0x00000017u },
    { 0xC0F47A1Eu, 0x0000001Bu },
    { 0xC0A38894u, 0x0000001Eu },
    { 0x3FC94EDBu, 0x00000021u },
    { 0x412852B3u, 0x00000025u },
    { 0x40962E3Eu, 0x00000028u },
    { 0xC0ECF4B8u, 0x0000002Bu },
    { 0xC0A8FBB9u, 0x00000030u },
    { 0xC0B2E1F2u, 0x00000034u },
    { 0xC09C263Eu, 0x0000003Au },
    { 0xC0AEF19Fu, 0x0000003Fu },
    { 0xC0AF7C0Bu, 0x00000044u },
    { 0xC0B878B8u, 0x00000049u },
    { 0xC0CEB31Au, 0x00000053u },
    { 0xC0D9B8E7u, 0x00000056u },
    { 0xC0DCDAE6u, 0x0000005Eu },
};

AimAxisKeyF1 D_006F09B0[22] = {
    { 0x40E6CBF9u, 0x00000000u },
    { 0x40C2C1F0u, 0x00000003u },
    { 0x403BFB01u, 0x0000000Au },
    { 0x403A4125u, 0x0000000Du },
    { 0x400E507Au, 0x00000010u },
    { 0x3F9819D2u, 0x00000013u },
    { 0xC0466DF0u, 0x00000017u },
    { 0xC1307E33u, 0x0000001Cu },
    { 0xC151161Eu, 0x00000020u },
    { 0xC0A823FFu, 0x00000023u },
    { 0x40C11E00u, 0x00000027u },
    { 0x4070716Du, 0x0000002Au },
    { 0x401B7AE5u, 0x0000002Du },
    { 0x404E89A0u, 0x00000030u },
    { 0x40A2D7E9u, 0x00000034u },
    { 0x40E4D0FCu, 0x0000003Au },
    { 0x40F2D11Cu, 0x0000003Fu },
    { 0x40F054A6u, 0x0000004Bu },
    { 0x40EA46B5u, 0x0000004Eu },
    { 0x40DD99D4u, 0x00000052u },
    { 0x40C38E7Au, 0x0000005Bu },
    { 0x40C2BCDEu, 0x0000005Eu },
};

AimAxisTrackF1 D_006F0A60[6] = {
    { D_006EFC00, 19 },
    { D_006EFCA0, 23 },
    { D_006EFD60, 22 },
    { D_006EFAA0, 15 },
    { D_006EFB20, 12 },
    { D_006EFB80, 16 },
};

AimAxisTrackF1 D_006F0A90[6] = {
    { D_006F0400, 27 },
    { D_006F04E0, 26 },
    { D_006F05B0, 25 },
    { D_006F0260, 18 },
    { D_006F02F0, 14 },
    { D_006F0360, 20 },
};

AimAxisTrackF1 D_006F0AC0[6] = {
    { D_006EFFD0, 23 },
    { D_006F0090, 29 },
    { D_006F0180, 28 },
    { D_006EFE10, 19 },
    { D_006EFEB0, 16 },
    { D_006EFF30, 19 },
};

AimAxisTrackF1 D_006F0AF0[6] = {
    { D_006F0860, 21 },
    { D_006F0910, 20 },
    { D_006F09B0, 22 },
    { D_006F0680, 20 },
    { D_006F0720, 18 },
    { D_006F07B0, 21 },
};

void *D_006F16F0[4][2] = {
    { (void *)D_006F0A60, (void *)D_006F0A90 },
    { (void *)D_006F0A60, (void *)D_006F0A90 },
    { (void *)D_006F0AC0, (void *)D_006F0AF0 },
    { (void *)D_006F0AC0, (void *)D_006F0AF0 },
};
#endif

#ifdef VERSION_F2
void Char_StepAim();
void Char_StepAimAtTarget();
void Char_StepAimBlend();
void Char_StepAimMotion();
void Char_StepAimTurnNeg();
void Char_StepAimTurnPos();
void Char_StepBurstFire();
void Char_StepFire();
void Char_StepShotEnd();
void Char_StepStyleShotF2();
void Char_StepUseItem();
void actor_action_two_state11();
void Char_StepSingleShot();
void Char_StepRowOfBlows();
void func_00651290();
void Char_StepWaitForTouchF2();
#endif

#ifdef VERSION_F2
void (*D_006DF100[20])(Character *o) = {
    (void (*)(Character *o))Char_StepRaiseWeapon, (void (*)(Character *o))Char_StepAim,
    (void (*)(Character *o))Char_StepFire, (void (*)(Character *o))Char_StepStyleShotF2,
    (void (*)(Character *o))Char_StepUseItem, (void (*)(Character *o))Char_StepAimTurnNeg,
    (void (*)(Character *o))Char_StepAimTurnPos, (void (*)(Character *o))Char_StepShotEnd,
    (void (*)(Character *o))Char_StepAimMotion, (void (*)(Character *o))Char_StepAimBlend,
    (void (*)(Character *o))Char_StepAimAtTarget, (void (*)(Character *o))Char_StepSingleShot,
    (void (*)(Character *o))Char_StepBurstFire, (void (*)(Character *o))Char_StepRowOfBlows,
    (void (*)(Character *o))Char_StepStyleShotF2, (void (*)(Character *o))func_00651290,
    (void (*)(Character *o))func_00651290, (void (*)(Character *o))actor_action_two_state11,
    (void (*)(Character *o))Char_StepSingleShot, (void (*)(Character *o))Char_StepWaitForTouchF2,
};
#endif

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
