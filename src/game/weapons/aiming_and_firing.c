/* BOTH GAMES | game > weapons > aiming_and_firing.c */
/* GAME.BIN, shared by both games: a player's upper body with the weapon up (act[0] == 2). One step per act[1], picked
   through a jump table: aiming, firing, recovering and putting the weapon away. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "actord.h"
#include "vu0.h"
#include "enums/character.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

#ifdef VERSION_F2
#define select_actor_resource_pose_motion_and_secondary_channel_pair_candidate func_005A7050
#define Char_StepDirectionalPose func_005A7530
#define Player_PutAwayHandItem func_00631C50
#define select_actor_resource_action_exit_by_locality_and_flag2_candidate func_00557680
#define consume_current_actor_resource_with_cross_room_and_parameterized_instance_paths_candidate func_005C9740
#endif

/* The idle motion an upper body returns to; File 2 has its own after a shot. */
#define MOTION_IDLE 0x2050
#define MOTION_IDLE_AFTER_SHOT VER(0x2050, 0x2051)

/* The aim's elevation; File 1 adds the gun's own (unkCD4). */
#define AIM_PITCH(o) VER((o)->aimPitchAdd + (o)->aimPitch, (o)->aimPitch)

/* The weapon's hold style (WeaponInfo.hold). */
#define HOLD_STYLE(o) D_006E5945[(u16)(o)->weaponKind * 0x44]

extern u32 gWeapons[][17];    /* per weapon (WeaponInfo): flags first */
extern u8 D_006E5945[];
extern s16 D_006F17B8[][16];    /* per hold style: its motions, by the next four names' columns */
extern s16 D_006F17B2[][16];
extern u16 D_006F17C0[][16];    /* [0] turning one way, [1] the other */
extern s16 D_006F17C4[][16];
extern s16 D_006F17CE[][16];
extern void *D_006F1710[][2];   /* per character kind and model: the two-handed weapon's part curve */
extern u8 gOptionsHalfRate[];         /* 1: 30 frames a second */
typedef struct {
    u8 v;
    u8 pad[0x60 - 1];
} SetSlotByte;

typedef struct {
    u8 v;
    u8 pad[ENEMY_SIZE - 1];
} ThingByte;

extern s16 D_006F17B0[][16];    /* per hold style: [8] the motion turning one way, [9] the other */
extern SetSlotByte D_0071A031[];    /* an enemy set slot's thing */
extern ThingByte D_004001F1[];      /* a thing's bone others aim at */
extern Thing gEnemyPool[50];
extern u16 D_0023ACC8;          /* frames between the volleys of a held shot */
extern u8 D_006DC478[];
extern s32 D_00389660[];
extern u8 D_006DC420[];         /* the aim's motions for characters 0, 1 and 5 */
extern u8 D_006DC468[];
extern u8 D_006DC470[];
extern u8 D_006DC4D8[];
extern s16 D_006F17BA[][16];
extern s16 D_006F1878[];
extern s16 D_006F1884[];        /* by the aim's height */
extern u8 D_006DC4B8[];
extern u8 D_006DC4C0[];
extern u8 D_006DC4C8[];
extern u8 D_00389695[];         /* shots of our own character since the last check, and their two counts */
extern s32 D_00389664[];
extern s32 D_00389658[];
extern u8 gGamePlayerNo[];

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
u8 Char_StepDirectionalPose(DrawObjFull *o, f32 speed);
void select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(DrawObjFull *o, s32 a);
u8 evaluate_curve_matrix(void *model, void *curves, f32 time);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 sound);
void Player_PutAwayHandItem(DrawObjFull *o);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void consume_current_actor_resource_with_cross_room_and_parameterized_instance_paths_candidate(DrawObjFull *o, s32 a);
f32 Char_GetMotionLoopFrame(DrawObjFull *o, s32 id, u16 which);
s16 Char_GetTurnSpeed(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void select_actor_resource_action_exit_by_locality_and_flag2_candidate(DrawObjFull *o);
s32 is_session_offline(void);
#ifdef VERSION_F2
DrawObjFull *func_0063E0D0(u8 id);
void get_angles_between_bones(DrawObjFull *o, u16 bone, DrawObjFull *p, u16 pbone, s16 *ang);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
#else
void get_angles_between_bones(DrawObjFull *o, s32 bone, Thing *t, u8 at, s16 *angle);
#endif
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
u8 Char_GetItemPlace(DrawObjFull *o, s32 slot);    /* match: s32, so the slot loads into the argument register */
s16 Char_GetHeldWeaponKind(DrawObjFull *o);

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

#ifdef VERSION_F2
typedef struct {
    u32 w0;
    u32 w1;
} AimAxisKeyF2;

typedef struct {
    AimAxisKeyF2 *keys;
    s32 count;
} AimAxisTrackF2;
extern AimAxisTrackF2 D_006F1630[], D_006F1660[], D_006F1690[], D_006F16C0[];
#endif

u8 D_006DC420[16] = {
    0x20, 0, 0, 0, 0x2C, 1, 0x2C, 1, 0x20, 0, 0, 0, 0x2D, 1, 0x2D, 1,
};

#ifndef VERSION_F2
u8 D_006DC4C0[16] = {
    0x20, 0, 0, 0, 0x2F, 1, 0x2F, 1, 0x20, 0, 0, 0, 0x2E, 1, 0x2E, 1,
};

AimAxisKeyF1 D_006F0B20[12] = {
    { 0xBE61C9B4u, 0x00000000u },
    { 0xBCD57796u, 0x00000004u },
    { 0x3D3487FDu, 0x00000007u },
    { 0x3D32DD37u, 0x0000000Au },
    { 0xBB874C90u, 0x00000010u },
    { 0xBEE274C1u, 0x00000014u },
    { 0xBF1A9C56u, 0x0000001Au },
    { 0xBF0EA183u, 0x00000023u },
    { 0xBF0F9B99u, 0x00000027u },
    { 0xBEE6DA45u, 0x0000002Fu },
    { 0xBEDC9774u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F0B80[10] = {
    { 0xBF688334u, 0x00000000u },
    { 0xBF4B739Fu, 0x00000004u },
    { 0xBEFECA47u, 0x00000008u },
    { 0xBEC291FBu, 0x0000000Bu },
    { 0xBDE56B44u, 0x00000014u },
    { 0xBE17E804u, 0x00000018u },
    { 0xBE5D0FA6u, 0x0000001Eu },
    { 0x3E1934ADu, 0x00000029u },
    { 0x3E34CE81u, 0x0000002Du },
    { 0x3E0F9054u, 0x00000032u },
};

AimAxisKeyF1 D_006F0BD0[14] = {
    { 0x3E57913Fu, 0x00000000u },
    { 0xBE05CAF3u, 0x00000004u },
    { 0xBE9BD1ABu, 0x00000007u },
    { 0xBE7359FFu, 0x0000000Au },
    { 0xBE318655u, 0x0000000Eu },
    { 0xBDB2BD3Cu, 0x00000011u },
    { 0xBDE1D10Bu, 0x00000014u },
    { 0xBEA6A748u, 0x00000019u },
    { 0xBEF80DA2u, 0x0000001Eu },
    { 0xBF015348u, 0x00000023u },
    { 0xBEA980F5u, 0x0000002Au },
    { 0xBE1147AEu, 0x0000002Fu },
    { 0xBDCDD378u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F0C40[14] = {
    { 0xC0B0AF42u, 0x00000000u },
    { 0xC0A8114Du, 0x00000004u },
    { 0xC09FB513u, 0x00000007u },
    { 0xC08EDE2Fu, 0x0000000Au },
    { 0xC08ADC72u, 0x0000000Du },
    { 0xC08F6B42u, 0x00000010u },
    { 0xC057E0F8u, 0x00000014u },
    { 0x40A0519Cu, 0x00000019u },
    { 0x4075F356u, 0x0000001Cu },
    { 0x3F36AA8Fu, 0x0000001Fu },
    { 0xC04623DDu, 0x00000024u },
    { 0xC0BA9334u, 0x00000028u },
    { 0xC01E68CFu, 0x0000002Du },
    { 0xBEFF2EF1u, 0x00000032u },
};

AimAxisKeyF1 D_006F0CB0[16] = {
    { 0xC0DA9C02u, 0x00000000u },
    { 0xC0DF4AFFu, 0x00000003u },
    { 0xC0E953EBu, 0x00000006u },
    { 0xC1053910u, 0x0000000Au },
    { 0xC0CC0AF6u, 0x00000010u },
    { 0x406D0EC3u, 0x00000013u },
    { 0x40ADF2FEu, 0x00000017u },
    { 0xC082528Fu, 0x0000001Bu },
    { 0xC122CB68u, 0x0000001Eu },
    { 0xC12546BDu, 0x00000022u },
    { 0xC104F62Fu, 0x00000025u },
    { 0xC0B09C04u, 0x00000028u },
    { 0xC068E786u, 0x0000002Du },
    { 0xC05C8AE7u, 0x00000031u },
    { 0xC058092Du, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F0D30[16] = {
    { 0x40B82CC9u, 0x00000000u },
    { 0x40A3818Eu, 0x00000004u },
    { 0x408AA1E0u, 0x00000007u },
    { 0x405D6506u, 0x0000000Au },
    { 0x4047676Fu, 0x0000000Du },
    { 0x40BB2164u, 0x00000010u },
    { 0x411088BEu, 0x00000013u },
    { 0x3FEBF46Fu, 0x00000016u },
    { 0xC0C04CCDu, 0x00000019u },
    { 0xC0C25A92u, 0x0000001Cu },
    { 0xC03FF8CBu, 0x00000020u },
    { 0x3EDDF41Bu, 0x00000023u },
    { 0x404D7C39u, 0x00000027u },
    { 0x40ADB342u, 0x0000002Au },
    { 0x40D192BAu, 0x0000002Du },
    { 0x40E6CBFDu, 0x00000032u },
};

AimAxisKeyF1 D_006F0DB0[12] = {
    { 0xBE61C9B4u, 0x00000000u },
    { 0xBD21B2A2u, 0x00000004u },
    { 0x3E69C1F8u, 0x00000008u },
    { 0x3EDBCCD1u, 0x0000000Fu },
    { 0x3F2946C3u, 0x00000012u },
    { 0x3F174D6Au, 0x00000015u },
    { 0x3E2778DDu, 0x00000018u },
    { 0xBF238AB1u, 0x0000001Cu },
    { 0xBF827022u, 0x0000001Fu },
    { 0xBEE23AB0u, 0x00000025u },
    { 0xBE644806u, 0x00000028u },
    { 0xBEDC9774u, 0x00000032u },
};

AimAxisKeyF1 D_006F0E10[14] = {
    { 0xBF688334u, 0x00000000u },
    { 0xBF62BB13u, 0x00000004u },
    { 0xBF3301C9u, 0x00000009u },
    { 0xBF053C04u, 0x0000000Cu },
    { 0xBED252F0u, 0x0000000Fu },
    { 0xBDFD52C1u, 0x00000013u },
    { 0xBD8DBCEDu, 0x00000016u },
    { 0x3DAE9DD8u, 0x0000001Cu },
    { 0x3BD0D499u, 0x00000022u },
    { 0x3DC3CF2Du, 0x00000028u },
    { 0x3D96DD27u, 0x0000002Cu },
    { 0x3DFADD16u, 0x0000002Fu },
    { 0x3E0F9054u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F0E80[14] = {
    { 0x3E57913Fu, 0x00000000u },
    { 0xBEC95B57u, 0x00000009u },
    { 0xBECF503Cu, 0x0000000Cu },
    { 0xBE48E758u, 0x00000012u },
    { 0xBC5F86E4u, 0x00000015u },
    { 0x3D4C2D6Bu, 0x0000001Cu },
    { 0x3D50214Bu, 0x0000001Fu },
    { 0xBD94245Fu, 0x00000022u },
    { 0xBDF381D8u, 0x00000025u },
    { 0xBDC963DCu, 0x00000028u },
    { 0xBDB1CF35u, 0x0000002Bu },
    { 0xBDD4B1EEu, 0x0000002Eu },
    { 0xBDCDD378u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F0EF0[16] = {
    { 0xC0B0AF42u, 0x00000000u },
    { 0xC0A15A40u, 0x00000004u },
    { 0xC0B29052u, 0x00000007u },
    { 0xC0ACC166u, 0x0000000Au },
    { 0xC0C8D597u, 0x0000000Du },
    { 0xC0B1639Fu, 0x00000010u },
    { 0xC067A2A1u, 0x00000013u },
    { 0x3E898A22u, 0x00000016u },
    { 0x403F177Au, 0x00000019u },
    { 0x3EE311A5u, 0x0000001Cu },
    { 0xC081339Au, 0x0000001Fu },
    { 0xC0D0C67Cu, 0x00000025u },
    { 0xC0C62E5Au, 0x0000002Bu },
    { 0xC09CECA2u, 0x0000002Eu },
    { 0xBF13FCEBu, 0x00000031u },
    { 0xBEFF2EF1u, 0x00000032u },
};

AimAxisKeyF1 D_006F0F70[12] = {
    { 0xC0DA9C02u, 0x00000000u },
    { 0xC107EB52u, 0x0000000Au },
    { 0xC1164B34u, 0x0000000Du },
    { 0xC0F602DCu, 0x00000013u },
    { 0x409FC82Cu, 0x00000017u },
    { 0x40359AE1u, 0x0000001Au },
    { 0xC10A83CBu, 0x0000001Du },
    { 0xC10A7A64u, 0x00000020u },
    { 0xC0FF4C71u, 0x00000026u },
    { 0xC100F3DDu, 0x00000029u },
    { 0xC10F0E03u, 0x0000002Cu },
    { 0xC058090Fu, 0x00000032u },
};

AimAxisKeyF1 D_006F0FD0[16] = {
    { 0x40B82CC9u, 0x00000000u },
    { 0x4095F128u, 0x00000004u },
    { 0x3FA1E804u, 0x0000000Au },
    { 0x3F9A1512u, 0x0000000Du },
    { 0x4038B4AFu, 0x00000010u },
    { 0x41087D8Du, 0x00000013u },
    { 0x41034594u, 0x00000016u },
    { 0xC08B07F0u, 0x00000019u },
    { 0xC0A76054u, 0x0000001Cu },
    { 0x4017E5EBu, 0x0000001Fu },
    { 0x3F943244u, 0x00000025u },
    { 0x3F6A92F7u, 0x00000028u },
    { 0x3FB4A47Fu, 0x0000002Bu },
    { 0x4050AA8Fu, 0x0000002Eu },
    { 0x40D795D7u, 0x00000031u },
    { 0x40E6CBF9u, 0x00000032u },
};

AimAxisKeyF1 D_006F1050[12] = {
    { 0xBE61C9B4u, 0x00000000u },
    { 0xBCD57796u, 0x00000004u },
    { 0x3D3487FDu, 0x00000007u },
    { 0x3D32DD37u, 0x0000000Au },
    { 0xBB874C90u, 0x00000010u },
    { 0xBEE274C1u, 0x00000014u },
    { 0xBF1D2B5Eu, 0x00000019u },
    { 0xBF127792u, 0x0000001Fu },
    { 0xBEA12620u, 0x00000028u },
    { 0xBDA35BD5u, 0x0000002Eu },
    { 0xBC1EA9A4u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F10B0[10] = {
    { 0xBF688334u, 0x00000000u },
    { 0xBF4B739Fu, 0x00000004u },
    { 0xBEFECA47u, 0x00000008u },
    { 0xBEC291FBu, 0x0000000Bu },
    { 0xBDE56B44u, 0x00000014u },
    { 0xBE54A2FDu, 0x0000001Eu },
    { 0x3C595DD5u, 0x00000024u },
    { 0x3E0A83B2u, 0x00000029u },
    { 0x3CD54541u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F1100[14] = {
    { 0x3E57913Fu, 0x00000000u },
    { 0xBE05CAF3u, 0x00000004u },
    { 0xBE9BD1ABu, 0x00000007u },
    { 0xBE7359FFu, 0x0000000Au },
    { 0xBE318655u, 0x0000000Eu },
    { 0xBDB2BD3Cu, 0x00000011u },
    { 0xBDE1D10Bu, 0x00000014u },
    { 0xBEA71C76u, 0x00000019u },
    { 0xBEF2C53Bu, 0x0000001Eu },
    { 0xBEE54FDFu, 0x00000023u },
    { 0xBE83F551u, 0x00000029u },
    { 0xBDBC42A6u, 0x0000002Eu },
    { 0xBD59FA12u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F1170[14] = {
    { 0xC0B0B07Bu, 0x00000000u },
    { 0xC0A0133Eu, 0x00000007u },
    { 0xC08F9509u, 0x0000000Au },
    { 0xC08C1112u, 0x0000000Du },
    { 0xC0913EDBu, 0x00000010u },
    { 0xC05D03EAu, 0x00000014u },
    { 0x409D6ACFu, 0x00000019u },
    { 0x4073637Cu, 0x0000001Cu },
    { 0x3F3FBB95u, 0x0000001Fu },
    { 0xC02894D9u, 0x00000024u },
    { 0xC0C94305u, 0x00000028u },
    { 0xC101030Eu, 0x0000002Du },
    { 0xC10A30D6u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F11E0[14] = {
    { 0xC0DA9C04u, 0x00000000u },
    { 0xC0DF9DC7u, 0x00000003u },
    { 0xC0EA72F1u, 0x00000006u },
    { 0xC1068008u, 0x0000000Au },
    { 0xC0D0719Du, 0x00000010u },
    { 0x406471C9u, 0x00000013u },
    { 0x40AA5F40u, 0x00000017u },
    { 0xC088CB21u, 0x0000001Bu },
    { 0xC122CB5Eu, 0x0000001Eu },
    { 0xC125670Eu, 0x00000022u },
    { 0xC0DDD178u, 0x00000028u },
    { 0xC0C65DA2u, 0x0000002Eu },
    { 0xC050FE3Bu, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF1 D_006F1250[16] = {
    { 0x40B82B4Eu, 0x00000000u },
    { 0x40A37B70u, 0x00000004u },
    { 0x408A7D95u, 0x00000007u },
    { 0x405CEF31u, 0x0000000Au },
    { 0x4046739Bu, 0x0000000Du },
    { 0x40BB26C8u, 0x00000010u },
    { 0x4111836Du, 0x00000013u },
    { 0x3FF1C897u, 0x00000016u },
    { 0xC0BF0132u, 0x00000019u },
    { 0xC0BF156Au, 0x0000001Cu },
    { 0xBF018117u, 0x00000023u },
    { 0x3F49FC5Du, 0x00000026u },
    { 0x401E067Du, 0x00000029u },
    { 0x40843B58u, 0x0000002Du },
    { 0x40E8C52Au, 0x00000031u },
    { 0x40F215CAu, 0x00000032u },
};

AimAxisKeyF1 D_006F12D0[18] = {
    { 0xBE61C9B4u, 0x00000000u },
    { 0xBDA9CBABu, 0x00000003u },
    { 0x3D15B899u, 0x00000006u },
    { 0x3D2C5E2Du, 0x00000009u },
    { 0x3DA7DFE3u, 0x0000000Cu },
    { 0x3D920F2Cu, 0x0000000Fu },
    { 0xBE806FEFu, 0x00000012u },
    { 0xBEF4013Fu, 0x00000015u },
    { 0xBEE54DC6u, 0x00000018u },
    { 0xBEE2FC48u, 0x0000001Bu },
    { 0xBEDFEB4Au, 0x0000001Eu },
    { 0xBED605EEu, 0x00000021u },
    { 0xBEC43090u, 0x00000024u },
    { 0xBEA9374Cu, 0x00000027u },
    { 0xBE9032BAu, 0x0000002Au },
    { 0xBE862BF1u, 0x0000002Du },
    { 0xBEAA6F82u, 0x00000030u },
    { 0xBEDC9774u, 0x00000032u },
};

AimAxisKeyF1 D_006F1360[18] = {
    { 0xBF688334u, 0x00000000u },
    { 0xBF590F30u, 0x00000003u },
    { 0xBF257311u, 0x00000006u },
    { 0xBEE60EB6u, 0x00000009u },
    { 0xBEB4B4D0u, 0x0000000Cu },
    { 0xBE870F7Cu, 0x0000000Fu },
    { 0xBE240D0Bu, 0x00000012u },
    { 0xBDEB35F4u, 0x00000015u },
    { 0xBE04E2F3u, 0x00000018u },
    { 0xBD859429u, 0x0000001Bu },
    { 0x3D620792u, 0x0000001Eu },
    { 0x3E26EE31u, 0x00000021u },
    { 0x3EA3A062u, 0x00000024u },
    { 0x3EEDE3FCu, 0x00000027u },
    { 0x3EFF3F31u, 0x0000002Au },
    { 0x3EE65CF6u, 0x0000002Du },
    { 0x3E6A4EBEu, 0x00000031u },
    { 0x3E0F9054u, 0x00000032u },
};

AimAxisKeyF1 D_006F13F0[18] = {
    { 0x3E57913Fu, 0x00000000u },
    { 0xBC99BB28u, 0x00000003u },
    { 0xBE8ECFA7u, 0x00000006u },
    { 0xBE8B57E6u, 0x00000009u },
    { 0xBE4AE792u, 0x0000000Cu },
    { 0xBE1FBEFDu, 0x0000000Fu },
    { 0xBDDA53B9u, 0x00000012u },
    { 0xBD99A848u, 0x00000015u },
    { 0x3D64766Cu, 0x00000018u },
    { 0xBB673605u, 0x0000001Bu },
    { 0xBE0C7FBBu, 0x0000001Eu },
    { 0xBE5D701Eu, 0x00000021u },
    { 0xBE896CC6u, 0x00000024u },
    { 0xBE800885u, 0x00000027u },
    { 0xBE2605ABu, 0x0000002Au },
    { 0xBDAD2ED8u, 0x0000002Du },
    { 0xBD99EE03u, 0x00000030u },
    { 0xBDCDD378u, 0x00000032u },
};

AimAxisKeyF1 D_006F1480[18] = {
    { 0xC0B0AF4Bu, 0x00000000u },
    { 0xC0A054F1u, 0x00000003u },
    { 0xC0A5D0BEu, 0x00000006u },
    { 0xC094B769u, 0x00000009u },
    { 0xC08B0106u, 0x0000000Cu },
    { 0xC0A49DAEu, 0x0000000Fu },
    { 0xC091FCD9u, 0x00000012u },
    { 0xBF8F16CAu, 0x00000015u },
    { 0x3FE60B13u, 0x00000018u },
    { 0x4092C422u, 0x0000001Bu },
    { 0x3FABB363u, 0x0000001Eu },
    { 0xC01DE2C5u, 0x00000021u },
    { 0xC0A540FDu, 0x00000024u },
    { 0xC08E8CD6u, 0x00000027u },
    { 0xC036C9B0u, 0x0000002Au },
    { 0x3F433BA7u, 0x0000002Du },
    { 0x40303316u, 0x00000030u },
    { 0xBEFF2EF1u, 0x00000032u },
};

AimAxisKeyF1 D_006F1510[18] = {
    { 0xC0DA9C04u, 0x00000000u },
    { 0xC0E4EB7Fu, 0x00000003u },
    { 0xC0E981B2u, 0x00000006u },
    { 0xC1016E1Au, 0x00000009u },
    { 0xC1114784u, 0x0000000Cu },
    { 0xC0FE0805u, 0x0000000Fu },
    { 0x3ED94728u, 0x00000012u },
    { 0x40D827C1u, 0x00000015u },
    { 0x40AD0CE1u, 0x00000018u },
    { 0xC03DD341u, 0x0000001Bu },
    { 0xC11CF543u, 0x0000001Eu },
    { 0xC12ECD40u, 0x00000021u },
    { 0xC11D0832u, 0x00000024u },
    { 0xC110EE79u, 0x00000027u },
    { 0xC0EC72CDu, 0x0000002Au },
    { 0xC0AA8215u, 0x0000002Du },
    { 0xC06AC0A5u, 0x00000030u },
    { 0xC0580918u, 0x00000032u },
};

AimAxisKeyF1 D_006F15A0[18] = {
    { 0x40B82CBFu, 0x00000000u },
    { 0x40AED5E3u, 0x00000003u },
    { 0x4094EC57u, 0x00000006u },
    { 0x4068E3B4u, 0x00000009u },
    { 0x404925BBu, 0x0000000Cu },
    { 0x40894198u, 0x0000000Fu },
    { 0x411046B3u, 0x00000012u },
    { 0x40A72B17u, 0x00000015u },
    { 0xC0606B5Du, 0x00000018u },
    { 0xC10BD88Au, 0x0000001Bu },
    { 0xC0517DA6u, 0x0000001Eu },
    { 0xC019FA98u, 0x00000021u },
    { 0xBF951A8Fu, 0x00000024u },
    { 0x3FA9DA94u, 0x00000027u },
    { 0x4058F04Eu, 0x0000002Au },
    { 0x40B8BD49u, 0x0000002Du },
    { 0x40E5E938u, 0x00000030u },
    { 0x40E6CBFDu, 0x00000032u },
};

AimAxisTrackF1 D_006F1630[6] = {
    { D_006F0C40, 14 },
    { D_006F0CB0, 15 },
    { D_006F0D30, 16 },
    { D_006F0B20, 11 },
    { D_006F0B80, 10 },
    { D_006F0BD0, 13 },
};

AimAxisTrackF1 D_006F1660[6] = {
    { D_006F1170, 13 },
    { D_006F11E0, 13 },
    { D_006F1250, 16 },
    { D_006F1050, 11 },
    { D_006F10B0, 9 },
    { D_006F1100, 13 },
};

AimAxisTrackF1 D_006F1690[6] = {
    { D_006F0EF0, 16 },
    { D_006F0F70, 12 },
    { D_006F0FD0, 16 },
    { D_006F0DB0, 12 },
    { D_006F0E10, 13 },
    { D_006F0E80, 13 },
};

AimAxisTrackF1 D_006F16C0[6] = {
    { D_006F1480, 18 },
    { D_006F1510, 18 },
    { D_006F15A0, 18 },
    { D_006F12D0, 18 },
    { D_006F1360, 18 },
    { D_006F13F0, 18 },
};
#endif

void *D_006F1710[4][2] = {
    { (void *)D_006F1630, (void *)D_006F1660 },
    { (void *)D_006F1630, (void *)D_006F1660 },
    { (void *)D_006F1690, (void *)D_006F16C0 },
    { (void *)D_006F1690, (void *)D_006F16C0 },
};

#ifdef VERSION_F2
extern AimAxisTrackF2 D_00731A50[];
extern AimAxisTrackF2 D_00731A80[];
extern AimAxisTrackF2 D_00731AB0[];
extern AimAxisTrackF2 D_00731AE0[];
#endif

#ifdef VERSION_F2
AimAxisTrackF2 *D_007326E0[8] = {
    D_00731A50, D_00731A80, D_00731A50, D_00731A80,
    D_00731AB0, D_00731AE0, D_00731AB0, D_00731AE0,
};
#endif

#ifdef VERSION_F2
AimAxisKeyF2 D_00730A90[16] = {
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

AimAxisKeyF2 D_00730B10[12] = {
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

AimAxisKeyF2 D_00730B70[16] = {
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

AimAxisKeyF2 D_00730BF0[20] = {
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

AimAxisKeyF2 D_00730C90[24] = {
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

AimAxisKeyF2 D_00730D50[22] = {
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

AimAxisKeyF2 D_00730E00[20] = {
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

AimAxisKeyF2 D_00730EA0[16] = {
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

AimAxisKeyF2 D_00730F20[20] = {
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

AimAxisKeyF2 D_00730FC0[24] = {
    { 0xBEFF2EF1u, 0x00000000u },
    { 0xC16F7176u, 0x00000005u },
    { 0xC187220Fu, 0x00000008u },
    { 0xC0C6C99Du, 0x0000000Eu },
    { 0xC0BB2B75u, 0x00000011u },
    { 0xBFB3BC90u, 0x00000014u },
    { 0x403D3B3Au, 0x00000016u },
    { 0x40E0D11Cu, 0x00000018u },
    { 0x41365D25u, 0x0000001Au },
    { 0x417BE6E4u, 0x0000001Cu },
    { 0x41A67E4Du, 0x00000020u },
    { 0x41A001AEu, 0x00000022u },
    { 0x4180274Du, 0x00000024u },
    { 0x408D5365u, 0x00000027u },
    { 0xC02D4B88u, 0x0000002Au },
    { 0xC086EF6Du, 0x0000002Bu },
    { 0xC09511DAu, 0x00000031u },
    { 0xC0BEEE05u, 0x00000035u },
    { 0xC0D4C57Cu, 0x00000039u },
    { 0xC0D70B91u, 0x00000046u },
    { 0xC0EAEB83u, 0x0000004Eu },
    { 0xC0E156D0u, 0x00000052u },
    { 0xC0C7E2F8u, 0x0000005Eu },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF2 D_00731080[30] = {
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

AimAxisKeyF2 D_00731170[28] = {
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

AimAxisKeyF2 D_00731250[18] = {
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

AimAxisKeyF2 D_007312E0[14] = {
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

AimAxisKeyF2 D_00731350[20] = {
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

AimAxisKeyF2 D_007313F0[28] = {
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

AimAxisKeyF2 D_007314D0[26] = {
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

AimAxisKeyF2 D_007315A0[26] = {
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

AimAxisKeyF2 D_00731670[20] = {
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

AimAxisKeyF2 D_00731710[18] = {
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

AimAxisKeyF2 D_007317A0[22] = {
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

AimAxisKeyF2 D_00731850[22] = {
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

AimAxisKeyF2 D_00731900[20] = {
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

AimAxisKeyF2 D_007319A0[22] = {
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

AimAxisTrackF2 D_00731A50[6] = {
    { D_00730BF0, 19 },
    { D_00730C90, 23 },
    { D_00730D50, 22 },
    { D_00730A90, 15 },
    { D_00730B10, 12 },
    { D_00730B70, 16 },
};

AimAxisTrackF2 D_00731A80[6] = {
    { D_007313F0, 27 },
    { D_007314D0, 26 },
    { D_007315A0, 25 },
    { D_00731250, 18 },
    { D_007312E0, 14 },
    { D_00731350, 20 },
};

AimAxisTrackF2 D_00731AB0[6] = {
    { D_00730FC0, 23 },
    { D_00731080, 29 },
    { D_00731170, 28 },
    { D_00730E00, 19 },
    { D_00730EA0, 16 },
    { D_00730F20, 19 },
};

AimAxisTrackF2 D_00731AE0[6] = {
    { D_00731850, 21 },
    { D_00731900, 20 },
    { D_007319A0, 22 },
    { D_00731670, 20 },
    { D_00731710, 18 },
    { D_007317A0, 21 },
};
#endif

/* Lowers the weapon: back to the free upper body and its idle motion, blended over `blend` frames.
   Both games. */
static inline void lower_weapon(DrawObjFull *o, s16 idle, f32 blend) {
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

/* Picks the motion row for the aim's height: up, level or down.
   Both games. */
static inline void pick_aim_height(DrawObjFull *o) {
    if (flAbs(AIM_PITCH(o)) <= 0x1555) {
        o->unkBCA[3] = 1;
    } else if (AIM_PITCH(o) > 0) {
        o->unkBCA[3] = 0;
    } else {
        o->unkBCA[3] = 2;
    }
}

/* The aim's height for guns, which only fire level at exactly level.
   Both games. */
static inline void pick_exact_height(DrawObjFull *o) {
    s32 pitch = AIM_PITCH(o);

    if (pitch == 0) {
        o->unkBCA[3] = 1;
    } else if (pitch > 0) {
        o->unkBCA[3] = 0;
    } else {
        o->unkBCA[3] = 2;
    }
}

/* Takes the motion's event byte: 0 none, 2 or more when no other event came with it, 1 otherwise.
   Both games. */
static inline u8 take_motion_event(DrawObjFull *o) {
    u8 event = 0;

    if (o->unkF4[0x116 - 0xF4]) {
        event = o->unkF4[0x116 - 0xF4];
        o->unkF4[0x116 - 0xF4] = 0;
        if (o->unkF4[0x117 - 0xF4] == 0xFF && o->unkF4[0x118 - 0xF4] == 0xFF && o->unkF4[0x119 - 0xF4] == 0xFF &&
            o->unkF4[0x11A - 0xF4] == 0xFF) {
            event++;
        } else {
            event = 1;
        }
    }
    return event;
}

/* Puts the hand item away if the character is our own.
   Both games. */
static inline void put_away_if_ours(DrawObjFull *o) {
    if (o->type == 0 && o->kind == gGamePlayerNo[0]) {
        o->status |= 0x80000000;
        Player_PutAwayHandItem(o);
    }
}

#ifdef VERSION_F2
extern u8 D_0038AE15[];
extern u8 D_006DC440[];
extern s16 D_0073285A[][16];
extern u8 D_0071DF78[];
extern u16 gOptions_noHitdummy;
void request_class0_actor_sound(DrawObjFull *o, s32 kind);
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);

/* Starts a step of an action, from its first part.
   File 2 only. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}
#endif

/* Returns to aiming once an upper-body step is over: our own character to the aim step, another
   player's to the one that only follows it (File 2: both to the aim step). */
#ifdef VERSION_F2
#define IS_AIMED_LOCALLY(o) ((o)->kind == gGamePlayerNo[0])
#else
#define IS_AIMED_LOCALLY(o) ((o)->kind == gGamePlayerNo[0] || (o)->type == 1)
#endif
/* match: the second arm stores the step through a cast, or File 2's two equal arms fold into one */
#define RETURN_TO_AIM(o)                        \
    if (IS_AIMED_LOCALLY(o)) {                  \
        (o)->act[0] = 2;                        \
        (o)->act[1] = 1;                        \
        (o)->act[2] = 0;                        \
        (o)->act[3] = 0;                        \
        Char_SaveStart(o);                      \
    } else {                                    \
        (o)->act[0] = 2;                        \
        *(u8 *)&(o)->act[1] = VER(7, 1);        \
        (o)->act[2] = 0;                        \
        (o)->act[3] = 0;                        \
        Char_SaveStart(o);                      \
    }

/* A motion change ends a step. File 2 knows two kinds: 1 starts the step over, 2 ends it at once and tells the
   other players. */
#ifdef VERSION_F2
#define END_STEP_ON_CHANGE(o)                               \
    switch ((u8)Char_TakeMotionChange(o)) {                 \
    case 1:                                                 \
        (o)->act[2] = 0;                                    \
        break;                                              \
    case 2:                                                 \
        lower_weapon(o, MOTION_IDLE, 0.0f);                 \
        serialize_actor_state_message_candidate(o, 1);      \
        return;                                             \
    }
#else
#define END_STEP_ON_CHANGE(o)                               \
    if (Char_TakeMotionChange(o)) {                         \
        lower_weapon(o, MOTION_IDLE, 10.0f);                \
        return;                                             \
    }
#endif

/* The aim step's sub-steps from the hold pose on: File 2 has two more before them. */
#define AIM_STEP(n) VER((n), (n) + 2)

/* Takes aim: readies the weapon in hand, holds the pose for the aim's height and plays the idle fidgets, which a
   change of height or elevation cuts short.
   Both games. */
void Char_StepAim(DrawObjFull *o) {
    s32 slot;
    u8 place;
    u8 height;
    u16 style;
    s32 flags;
    s32 pitch;

    END_STEP_ON_CHANGE(o);
    slot = o->handItem;
    if (slot != 0 && gRoomItems[(u8)slot].active == 0) {
        place = Char_GetItemPlace(o, slot);
        o->handItem = 0;
        if (place != -1) {
            o->items[place] = 0;
        }
    }
    o->weaponKind = Char_GetHeldWeaponKind(o);
    style = HOLD_STYLE(o);
    flags = gWeapons[(u16)o->weaponKind][0] & 2;
    height = o->unkBCA[3];
    if (flags) {
        pitch = AIM_PITCH(o);
        if (pitch == 0) {
            o->unkBCA[3] = 1;
        } else if (pitch > 0) {
            o->unkBCA[3] = 0;
        } else {
            o->unkBCA[3] = 2;
        }
    } else {
        pick_aim_height(o);
    }
#ifdef VERSION_F2
    if (o->character != 1 && o->unkBCA[3] != 1) {
#else
    if (o->unkBCA[3] != 1) {
#endif
        o->flags &= ~0x800;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0xA;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->flags &= ~0x800;
#ifdef VERSION_F2
    case 0xA:
        o->act[2] = 0xC;
        o->aimWait = gOptionsHalfRate[0] ? 5 : 10;
#endif
    case AIM_STEP(0xA):
        or_primary_animation_track_flags_82(o);
        if (flags) {
            select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 0);
        } else {
            Char_StartMotion(o, D_006F17B2[style][o->unkBCA[3]], 0.0f, 10.0f);
        }
        activate_actor_animation_track_banks(o);
        o->act[2]++;
        break;
    case AIM_STEP(0xB):
        if (o->unkBCA[3] != height) {
            o->act[2] = AIM_STEP(0xA);
        } else if (flags) {
            Char_StepDirectionalPose(o, 1.0f);
        } else {
            tick_actor_animation_tracks_candidate(o, 1.0f);
        }
        break;
    case AIM_STEP(0xC):
        o->act[2]++;
        o->aimPitch = 0;
        or_primary_animation_track_flags_82(o);
        switch (o->character) {
        case 0:
            o->act[2] = AIM_STEP(0xD);
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC420);
            break;
        case 1:
            o->act[2] = AIM_STEP(0xE);
            Char_StartMotionRef(o, 0.0f, VER(10.0f, 20.0f), D_006DC470);
            break;
        case 5:
            o->act[2] = AIM_STEP(0xD);
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4D8);
            break;
        }
        break;
    case AIM_STEP(0xD):
        if (o->aimPitch != 0) {
            o->act[2] = AIM_STEP(0xA);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = AIM_STEP(0xA);
            o->flags |= 0x800;
            request_actor_sound_or_class1_remap(o, 0x18);
        }
        break;
    case AIM_STEP(0xE):
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = AIM_STEP(0xF);
        }
        break;
    case AIM_STEP(0xF):
        o->act[2] = AIM_STEP(0x10);
        o->flags |= 0x800;
        or_primary_animation_track_flags_82(o);
        switch (o->character) {
        case 1:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC468);
            break;
        }
        activate_actor_animation_track_banks(o);
#ifndef VERSION_F2
        if (o->unkBCA[3] != 1) {
            o->act[2] = 0;
        }
#endif
        break;
    case AIM_STEP(0x10):
        tick_actor_animation_tracks_candidate(o, 1.0f);
#ifndef VERSION_F2
        if (o->unkBCA[3] != 1) {
            o->act[2] = 0;
        }
#endif
        break;
    }
}

/* Fires: the volley's motion, then holds it for flagged weapons (one more volley per D_0023ACC8 frames) or goes back
   to aiming. An empty weapon clicks instead.
   Both games. */
void Char_StepFire(DrawObjFull *o) {
#ifndef VERSION_F2
    u16 style = HOLD_STYLE(o);
#endif
    s32 flags = gWeapons[(u16)o->weaponKind][0];
    u8 done;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    if (o->status & 0x80000000) {
        return;
    }
    pick_exact_height(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->motionKind = 0x80;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (gRoomItems[o->handItem].count == 0 && (o->kind == gGamePlayerNo[0] || o->type == 1)) {
            request_actor_sound_or_class1_remap(o, 1);
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        o->unkD10[0] = 4;
    case 0x14:
        o->motionSpeed = 1.0f;
#ifndef VERSION_F2
        if (o->condition == 2 && style == 7) {
            o->motionSpeed = 0.75f;
        }
#endif
        select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 1);
        if (flags & 8) {
            activate_actor_animation_track_banks(o);
        }
        o->status |= 0x80000000;
        Player_PutAwayHandItem(o);
        o->act[3] = 0;
        o->timer0 = 0;
        o->act[2]++;
        break;
    case 0x15:
        done = Char_StepDirectionalPose(o, o->motionSpeed);
        if (!(flags & 8)) {
            if (done == 1) {
                o->motionSpeed = 1.0f;
                if ((gWeapons[(u16)o->weaponKind][0] & 0x2000) && gRoomItems[o->handItem].count != 0) {
                    o->act[2]++;
                } else {
                    RETURN_TO_AIM(o);
                }
            }
        } else {
            if (done == 1) {
                switch (HOLD_STYLE(o)) {
                case 8:
#ifndef VERSION_F2
                case 9:
#endif
                    select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 1);
                    break;
                }
            }
            if (o->timer0++ >= VER(D_0023ACC8, 3)) {
                o->status |= 0x80000000;
                Player_PutAwayHandItem(o);
#ifdef VERSION_F2
                if (o->act[3] < 0xFF) {
                    o->act[3]++;
                }
#else
                o->act[3]++;
#endif
                o->timer0 = 0;
            }
        }
        break;
    case 0x16:
        o->motionSpeed = 1.0f;
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, VER(0x307E, 0x3070), 0.0f, 10.0f);
        Char_StartMotion(o, 0x206C, 0.0f, 10.0f);
        o->unk1EC[0x1F0 - 0x1EC] = 1;
        break;
    case 0x17:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if ((s8)o->unk204[0x211 - 0x204] == 0x40) {
            o->aimPitch = 0;
            o->unkBCA[3] = 1;
            select_actor_resource_action_exit_by_locality_and_flag2_candidate(o);
        }
        break;
#ifdef VERSION_F2
    case 0x1E:    /* File 2: a further volley, the hand item left out */
        o->act[2] = 0x15;
        o->motionKind = 0x80;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (gRoomItems[o->handItem].count == 0 && (o->kind == gGamePlayerNo[0] || o->type == 1)) {
            request_actor_sound_or_class1_remap(o, 1);
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        o->unkD10[0] = 4;
        o->motionSpeed = 1.0f;
        select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 1);
        if (flags & 8) {
            activate_actor_animation_track_banks(o);
        }
        o->timer0 = 0;
        break;
#endif
    }
}

#ifndef VERSION_F2
/* Fires by hold style: steps 3 and 0xE. The motion's event byte sends some styles on to a second part, where the
   aim's height picks its motion; style 0 can go straight back to aiming while the button is held.
   File 1 only. */
void Char_StepStyleShot(DrawObjFull *o) {
    u16 style = HOLD_STYLE(o);
    u8 done;
    u8 event;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    if (o->status & 0x80000000) {
        return;
    }
    pick_aim_height(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (is_locally_controlled_actor(o) == 1) {
            if ((u16)o->weaponKind != 0) {
                D_00389695[0] = 1;
                D_00389658[0]++;
            } else {
                D_00389660[0]++;
            }
        }
    case 0x14:
        o->fired = 1;
        o->motionSpeed = 1.0f;
        switch (o->act[1]) {
        case 0xE:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC478);
            break;
        default:
            Char_StartMotion(o, D_006F17BA[style][o->unkBCA[3]], 0.0f, 4.0f);
            break;
        }
        o->act[3] = 0;
        o->timer0 = 0;
        o->act[2]++;
        break;
    case 0x15:
        done = tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        event = take_motion_event(o);
        switch (style) {
        case 0:
            if (event && o->unkBCA[3] != 2) {
                Char_StartMotion(o, 0x3089, 0.0f, 10.0f);
            }
            break;
        case 1:
            switch (event) {
            case 1:
                break;
            case 2:
                o->act[2] = 0x16;
                o->unkF4[0x115 - 0xF4] |= 1;
                break;
            case 3:
                break;
            }
            break;
        case 4:
            switch (event) {
            case 1:
                o->unkF4[0x115 - 0xF4] &= ~1;
                attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x7A, 0);
                o->act[2] = 0x18;
                put_away_if_ours(o);
                break;
            case 2:
                o->act[2] = 0x16;
                o->unkF4[0x115 - 0xF4] |= 1;
                put_away_if_ours(o);
                break;
            case 3:
                break;
            }
            break;
        case 5:
            switch (event) {
            case 1:
                put_away_if_ours(o);
                break;
            case 2:
                o->act[2] = 0x16;
                o->unkF4[0x115 - 0xF4] |= 1;
                put_away_if_ours(o);
                break;
            case 3:
                break;
            }
            break;
        }
        if (done == 1) {
            switch (style) {
            case 0:
                if ((u16)o->weaponKind == 0) {
                    if (o->type == 0 && o->kind == gGamePlayerNo[0] && (o->ctrl.cur & 0x440)) {
                        o->act[0] = 2;
                        o->act[1] = 1;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        Char_SaveStart(o);
                    } else {
                        lower_weapon(o, MOTION_IDLE, 10.0f);
                    }
                    break;
                }
            case 4:
            case 5:
            default:
                select_actor_resource_action_exit_by_locality_and_flag2_candidate(o);
                break;
            }
        }
        break;
    case 0x16:
        o->act[2]++;
        switch (style) {
        case 1:
            Char_StartMotion(o, o->unkBCA[3] + 0x300B, 0.0f, 6.0f);
            break;
        case 4:
            Char_StartMotion(o, o->unkBCA[3] + 0x302E, 0.0f, 6.0f);
            break;
        case 5:
            Char_StartMotion(o, o->unkBCA[3] + 0x303C, 0.0f, 6.0f);
            break;
        }
        break;
    case 0x17:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_actor_resource_action_exit_by_locality_and_flag2_candidate(o);
        }
        break;
    case 0x18:
        if ((u8)tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            RETURN_TO_AIM(o);
        }
        break;
    }
}
#else
/* Fires by hold style: steps 3 and 0xE. As in File 1, but a swing without a gun (style 0) that touches something stops
   with a motion of its own, the fists go through a closing motion, and going back to stand is told to the others.
   @bug: another player's character starts aiming again after a stopped swing (sub-step 0x19), but is made to stand at
   once.
   File 2 only. */
void Char_StepStyleShotF2(DrawObjFull *o) {
    u16 style = HOLD_STYLE(o);
    u8 done;
    u8 event;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    if (o->status & 0x80000000) {
        return;
    }
    pick_aim_height(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->motionKind = 0x80;
        o->startingMotion = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (is_locally_controlled_actor(o) == 1) {
            if ((u16)o->weaponKind != 0) {
                D_0038AE15[0] = 1;
                D_00389658[0]++;
            } else {
                D_00389660[0]++;
            }
        }
    case 0x14:
        o->fired = 1;
        o->motionSpeed = 1.0f;
        switch (o->act[1]) {
        case 0xE:
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DC440[(o->unkBCA[3] + 7) * 8]);
            break;
        default:
            Char_StartMotion(o, D_0073285A[style][o->unkBCA[3]], 0.0f, 4.0f);
            break;
        }
        o->act[3] = 0;
        o->timer0 = 0;
        o->act[2]++;
        if (o->character == CHARACTER_KEVIN) {
            o->noHitTimer = gOptionsHalfRate[0] ? 5 : 10;
        }
        break;
    case 0x15:
        done = tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        event = take_motion_event(o);
        switch (style) {
        case 0:
            if (event && o->unkBCA[3] != 2 && (o->character != CHARACTER_KEVIN || o->motionTracks[0].frame < 40.0f)) {
                if (o->character == CHARACTER_KEVIN && o->motionTracks[0].frame < 32.0f) {
                    request_class0_actor_sound(o, (random_number(1) & 1) + 3);
                }
                or_primary_animation_track_flags_82(o);
                Char_StartMotion(o, 0x307B, 0.0f, o->character == CHARACTER_KEVIN ? 20.0f : 10.0f);
                o->act[2] = 0x19;
            }
            break;
        case 1:
            switch (event) {
            case 1:
                break;
            case 2:
                o->act[2] = 0x16;
                o->unkF4[0x115 - 0xF4] |= 1;
                request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 5);
                break;
            case 3:
                break;
            }
            break;
        case 4:
            switch (event) {
            case 1:
                o->unkF4[0x115 - 0xF4] &= ~1;
                attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x7A, 0);
                o->act[2] = 0x18;
                put_away_if_ours(o);
                break;
            case 2:
                o->act[2] = 0x16;
                o->unkF4[0x115 - 0xF4] |= 1;
                put_away_if_ours(o);
                break;
            case 3:
                break;
            }
            break;
        case 5:
            switch (event) {
            case 1:
                put_away_if_ours(o);
                break;
            case 2:
                o->act[2] = 0x16;
                o->unkF4[0x115 - 0xF4] |= 1;
                put_away_if_ours(o);
                break;
            case 3:
                break;
            }
            break;
        }
        if (done == 1) {
            switch (style) {
            case 0:
                if (o->type == ACTOR_TYPE_PLAYER) {
                    if (o->character == CHARACTER_KEVIN && o->unkBCA[3] != 2) {
                        Char_StartMotionRef(o, 0.0f, 0.0f, D_0071DF78);
                        o->act[2] = 0x19;
                        break;
                    }
                    if (o->kind == gGamePlayerNo[0]) {
                        if (o->ctrl.cur & CTRL_AIM_ANY) {
                            start_step(o, 2, 1);
                            break;
                        }
                    } else {
                        start_step(o, 2, 1);
                        break;
                    }
                }
                lower_weapon(o, MOTION_IDLE_AFTER_SHOT, 10.0f);
                serialize_actor_state_message_candidate(o, 1);
                break;
            case 4:
            case 5:
            default:
                select_actor_resource_action_exit_by_locality_and_flag2_candidate(o);
                break;
            }
        }
        break;
    case 0x16:
        o->act[2]++;
        switch (style) {
        case 1:
            Char_StartMotion(o, o->unkBCA[3] + 0x300B, 0.0f, 6.0f);
            break;
        case 4:
            Char_StartMotion(o, o->unkBCA[3] + 0x302E, 0.0f, 6.0f);
            break;
        case 5:
            Char_StartMotion(o, o->unkBCA[3] + 0x303C, 0.0f, 6.0f);
            break;
        }
        break;
    case 0x17:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_actor_resource_action_exit_by_locality_and_flag2_candidate(o);
        }
        break;
    case 0x18:
        if ((u8)tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            RETURN_TO_AIM(o);
        }
        break;
    case 0x19:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (o->kind == gGamePlayerNo[0]) {
                if (o->ctrl.cur & CTRL_AIM_ANY) {
                    start_step(o, 2, 1);
                    break;
                }
            } else {
                start_step(o, 2, 1);
            }
            lower_weapon(o, MOTION_IDLE_AFTER_SHOT, 10.0f);
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    }
}
#endif

/* One frame of the turn toward the target; back to aiming once the last one is done.
   Both games. */
static inline void turn_to_target(DrawObjFull *o) {
    if (o->timer0 != 0) {
        o->timer0--;
        o->unk92 += *(s16 *)o->unkC4E;
        if (o->timer0 == 0) {
            RETURN_TO_AIM(o);
        }
    }
}

#ifndef VERSION_F2
/* Turns toward the target over 10 frames (5 at 30 frames a second), with the motion for that side.
   File 1 only. */
void Char_StepAimAtTarget(DrawObjFull *o) {
    u16 style = HOLD_STYLE(o);
    s16 ang[4];
    u8 k;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (o->unkCDC != 0xFF) {
            k = D_0071A031[o->unkCDC].v;
            get_angles_between_bones(o, 0xB, &gEnemyPool[k], D_004001F1[k].v, ang);
            if (o->type == 0 && is_session_offline() == 1 && o->isNpc) {
                o->aimPitch = ang[0];
                if (o->aimPitch > 0x2000) {
                    o->aimPitch = 0x2000;
                }
                if (o->aimPitch < -0x2000) {
                    o->aimPitch = -0x2000;
                }
            }
            o->timer0 = gOptionsHalfRate[0] ? 5 : 10;
            *(s16 *)o->unkC4E = (s16)((u16)ang[1] - (u16)o->unk92) / o->timer0;
        } else {
            *(s16 *)o->unkC4E = 0;
            o->timer0 = 0;
            RETURN_TO_AIM(o);
            return;    /* match: not break, the two arms meet before leaving */
        }
    case 1:
        o->act[2]++;
        if (o->type == 0) {
            if (!(is_session_offline() == 1 && o->isNpc)) {
                Char_StartMotion(o, D_006F17B0[style][*(s16 *)o->unkC4E >= 0 ? 9 : 8], 0.0f, 10.0f);
                activate_actor_animation_track_banks(o);
            }
        } else {
            Char_StartMotion(o, D_006F17B0[style][*(s16 *)o->unkC4E >= 0 ? 9 : 8], 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        turn_to_target(o);
        break;
    case 2:
        if (o->type == 0) {
            if (!(is_session_offline() == 1 && o->isNpc)) {
                tick_actor_animation_tracks_candidate(o, 1.0f);
            }
        } else {
            tick_actor_animation_tracks_candidate(o, 1.0f);
        }
        turn_to_target(o);
        break;
    }
}
#else
/* Turns toward the target over 10 frames (5 at 30 frames a second) without a motion of its own. The gun's elevation
   eases toward the target for another player's character, and for ours when is_session_offline() holds and it is not a
   computer-controlled partner.
   File 2 only. */
void Char_StepAimAtTarget(DrawObjFull *o) {
    Rot4 aim = *(Rot4 *)&o->unk90;
    DrawObjFull *target;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (o->unkCDC != 0xFF) {
            target = func_0063E0D0(o->unkCDC);
            if (target == NULL) {
                o->unkCDC = 0xFF;
                *(s16 *)o->unkC4E = 0;
                o->timer0 = 0;
                RETURN_TO_AIM(o);
                return;    /* match: not break, the two arms meet before leaving */
            }
            get_angles_between_bones(o, 0xB, target, target->unk550[1], aim.v);
            switch (o->type) {
            case 0:
                if (!is_session_offline() || o->isNpc) {
                    break;
                }
            case 1:
                Angle_Ease(&o->aimPitch, &o->aimPitch, aim.v, 1.0f, 4.0f);
                if (o->aimPitch > 0x2000) {
                    o->aimPitch = 0x2000;
                }
                if (o->aimPitch < -0x2000) {
                    o->aimPitch = -0x2000;
                }
                break;
            }
            o->timer0 = gOptionsHalfRate[0] ? 5 : 10;
            *(s16 *)o->unkC4E = (s16)((u16)aim.v[1] - (u16)o->unk92) / o->timer0;
        } else {
            *(s16 *)o->unkC4E = 0;
            o->timer0 = 0;
            RETURN_TO_AIM(o);
            return;    /* match: as above */
        }
    case 1:
        o->act[2]++;
        turn_to_target(o);
        break;
    case 2:
        turn_to_target(o);
        break;
    }
}
#endif

/* Uses the held item: plays its hold style's motion, uses the item at frame 32 (36 with the character's own motion
   set) for hold styles 0, 1, 4 and 5, then stands.
   Both games. */
void Char_StepUseItem(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    if (!(o->status & 0x80000000)) {
        switch (o->act[2]) {
        case 0:
            o->act[2] = 0x14;
            o->motionKind = 0x80;
            o->unkD10[0] = 1;
            Char_SaveStart(o);
            o->motionSpeed = 1.0f;
            o->unkBCA[3] = 1;
#ifdef VERSION_F2
            o->useItem = 0;
#endif
        case 0x14:
            o->motionSpeed = 1.0f;
            Char_StartMotion(o, D_006F17CE[HOLD_STYLE(o)][0], 0.0f, 6.0f);
            o->act[3] = 0;
            o->timer0 = 0;
            o->act[2]++;
            break;
        case 0x15:
            switch (HOLD_STYLE(o)) {
            case 1:
            case 4:
            case 5:
            case 0:
                if (animation_event_crosses_frame_candidate_00543460(
                        o, 0, (u8)o->motionGroup == 0 ? 32.0f : 36.0f, o->motionSpeed)) {
                    consume_current_actor_resource_with_cross_room_and_parameterized_instance_paths_candidate(o, 0);
                }
            }
            if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
                o->act[2] = 0x17;
            }
            break;
        case 0x16:
            if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
                o->act[2]++;
            }
            break;
        case 0x17:
#ifdef VERSION_F2
            /* with uses left on the item, our own character goes on to another step */
            if (is_locally_controlled_actor(o) == 1 && gRoomItems[o->useItem].count > 0) {
                o->itemEvents |= 0x40;
                o->act[0] = 1;
                o->act[1] = 0x2F;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                break;
            }
#endif
            lower_weapon(o, MOTION_IDLE, 16.0f);
            break;
        }
    }
}

/* Turns on the spot with the weapon up, heading falling: holds the hold style's turning motion, which styles 0, 1
   and 6 start at its loop frame and play without moving.
   Both games. */
void Char_StepAimTurnNeg(DrawObjFull *o) {
    u16 style = HOLD_STYLE(o);

    END_STEP_ON_CHANGE(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x32;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->aimPitch = 0;
        o->unkBCA[3] = 1;
    case 0x32:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        switch (style) {
        case 1:
        case 0:
        case 6:
#ifdef VERSION_F2
        case 9:
#endif
            Char_StartMotion(o, D_006F17C0[style][0], Char_GetMotionLoopFrame(o, D_006F17C0[style][0], 0), 10.0f);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        default:
            Char_StartMotion(o, D_006F17C0[style][0], 0.0f, 10.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 0x33:
        o->unk92 -= Char_GetTurnSpeed(o);
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        switch (style) {
        case 1:
        case 0:
        case 6:
#ifdef VERSION_F2
        case 9:
#endif
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        }
        break;
    }
}

/* As Char_StepAimTurnNeg, heading rising.
   Both games. */
void Char_StepAimTurnPos(DrawObjFull *o) {
    u16 style = HOLD_STYLE(o);

    END_STEP_ON_CHANGE(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x3C;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->aimPitch = 0;
        o->unkBCA[3] = 1;
    case 0x3C:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        switch (style) {
        case 1:
        case 0:
        case 6:
#ifdef VERSION_F2
        case 9:
#endif
            Char_StartMotion(o, D_006F17C0[style][1], Char_GetMotionLoopFrame(o, D_006F17C0[style][1], 0), 10.0f);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        default:
            Char_StartMotion(o, D_006F17C0[style][1], 0.0f, 10.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 0x3D:
        o->unk92 += Char_GetTurnSpeed(o);
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        switch (style) {
        case 1:
        case 0:
        case 6:
#ifdef VERSION_F2
        case 9:
#endif
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        }
        break;
    }
}

/* The shot's recovery: holds the weapon up until its motion ends, then lowers it.
   Both games. */
void Char_StepShotEnd(DrawObjFull *o) {
    f32 end = o->unk1E8;
    u8 model = o->condition;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
    case 0x14:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, D_006F17B8[HOLD_STYLE(o)][0], 0.0f, 4.0f);
        if (HOLD_STYLE(o) == 0xC) {
#ifdef VERSION_F2
            o->unk548 |= 2;
#endif
            evaluate_curve_matrix(gRoomItems[o->handItem].obj, D_006F1710[o->condition][(u8)o->motionGroup], 0.0f);
        }
        break;
    case 0x15:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            lower_weapon(o, MOTION_IDLE_AFTER_SHOT, 10.0f);
#ifdef VERSION_F2
            return;
#endif
        }
        if (HOLD_STYLE(o) == 0xC) {
#ifdef VERSION_F2
            o->unk548 |= 2;
#endif
            evaluate_curve_matrix(gRoomItems[o->handItem].obj, D_006F1710[o->condition][(u8)o->motionGroup],
                    *(f32 *)o->unk204);
        }
        switch (HOLD_STYLE(o)) {
        case 1:
            switch (model) {
            case 0:
            case 1:
                end = 50.0f;
                break;
            }
            if (o->unk1E4 >= end) {
                lower_weapon(o, MOTION_IDLE_AFTER_SHOT, 10.0f);
            }
            break;
        }
        break;
    }
}

/* Plays the motion for the aim's height (weapons flagged 2 play their pair of motions) and returns to aiming.
   Both games. */
void Char_StepAimMotion(DrawObjFull *o) {
    s32 style = HOLD_STYLE(o);
    s32 flags = gWeapons[(u16)o->weaponKind][0];

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
    case 1:
        o->act[2]++;
        if (flags & 2) {
            select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 1);
        } else {
            Char_StartMotion(o, D_006F17C4[(u16)style][o->unkBCA[3]], 0.0f, 4.0f);
        }
        break;
    case 2:
        if (flags & 2) {
            if (Char_StepDirectionalPose(o, o->motionSpeed) > 0) {
                /* RETURN_TO_AIM spelled out: here each arm leaves the function by itself */
                if (IS_AIMED_LOCALLY(o)) {
                    o->act[0] = 2;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    return;
                }
                o->act[0] = 2;
                o->act[1] = VER(7, 1);
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return;
            }
        } else if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            RETURN_TO_AIM(o);
        }
        break;
    }
}

/* As Char_StepAimMotion with its own motions, ending as soon as bit 3 of the motion's event byte drops.
   Both games. */
void Char_StepAimBlend(DrawObjFull *o) {
    s32 style = HOLD_STYLE(o);

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006F17B2[(u16)style][o->unkBCA[3]], 0.0f, 14.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            RETURN_TO_AIM(o);
        }
        if (!(((s8 *)o->unk1EC)[0x1F1 - 0x1EC] & 8)) {
            RETURN_TO_AIM(o);
        }
        break;
    }
}

/* Not decompiled yet for File 2: Char_StepSingleShot (times the status by a setting and reads event byte 0x116). */

/* A shot with a follow-up: fires at the aim's height, puts the hand item away if it was our own, then plays the
   recovery (the first weapon adds one more motion before lowering).
   File 1 only. */
void Char_StepShotFollowUp(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    pick_aim_height(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (is_locally_controlled_actor(o) == 1) {
            D_00389695[0] = 1;
            D_00389664[0]++;
        }
    case 0x14:
        o->fired = 1;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, D_006F17BA[HOLD_STYLE(o)][o->unkBCA[3]], 0.0f, 4.0f);
        activate_actor_animation_track_banks(o);
        o->act[2]++;
        break;
    case 0x15:
        if ((u8)tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            o->act[2]++;
            if (o->type == 0 && o->kind == gGamePlayerNo[0]) {
                o->status |= 0x80000000;
                Player_PutAwayHandItem(o);
            }
        }
        break;
    case 0x16:
        o->act[2]++;
        o->unkF4[0x115 - 0xF4] |= 1;
        Char_StartMotion(o, D_006F1884[o->unkBCA[3]], 0.0f, 10.0f);
        break;
    case 0x17:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            if ((u16)o->weaponKind == 0) {
                o->act[2]++;
            } else {
                RETURN_TO_AIM(o);
            }
        }
        break;
    case 0x18:
        o->act[2]++;
        Char_StartMotion(o, D_006F1878[0], 0.0f, 10.0f);
        break;
    case 0x19:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            lower_weapon(o, MOTION_IDLE, 10.0f);
        }
        break;
    }
}

/* Not decompiled yet for File 2: Char_StepRowOfBlows (also looks up a per-character table and runs to 0x14 steps). */

/* Up to three shots in a row, each counted; the motion's event byte (0x116) cuts it over to the last part.
   File 1 only. */
void Char_StepMultiShot(DrawObjFull *o) {
    u16 style = HOLD_STYLE(o);
    s32 event;
    s32 row;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    if (o->status & 0x80000000) {
        return;
    }
    pick_aim_height(o);
    if (o->act[2] >= 2 && o->act[2] < 0xC) {
        event = o->unkF4[0x116 - 0xF4];
        if (event != 0) {
            o->unkF4[0x116 - 0xF4] = 0;
            if (o->unkF4[0x117 - 0xF4] == 0xFF && o->unkF4[0x118 - 0xF4] == 0xFF &&
                o->unkF4[0x119 - 0xF4] == 0xFF && o->unkF4[0x11A - 0xF4] == 0xFF) {
                switch ((u8)event) { /* match: the cast re-masks the byte, as the original does */
                case 1:
                    o->act[2] = 0x14;
                    o->unkF4[0x115 - 0xF4] |= 1;
                    break;
                case 2:
                    break;
                }
            }
        }
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 1;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->fired = 1;
    case 1:
        o->act[2]++;
        row = o->unkBCA[3];
        switch (row) {
        case 1:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4B8);
            break;
        case 0:
        case 2:
            Char_StartMotion(o, D_006F17BA[style][row], 0.0f, 4.0f);
            break;
        }
        o->act[3] = 0;
        o->timer0 = 0;
        if (is_locally_controlled_actor(o) == 1) {
            D_00389695[0] = 1;
            D_00389658[0]++;
        }
        break;
    case 2:
    case 0xA:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            select_actor_resource_action_exit_by_locality_and_flag2_candidate(o);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (o->unk1E4 >= 26.0f) {
            o->act[2] = 4;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 4:
        o->act[2]++;
        o->unkF4[0x115 - 0xF4] |= 1;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4C0);
        if (is_locally_controlled_actor(o) == 1) {
            D_00389695[0] = 1;
            D_00389658[0]++;
        }
        break;
    case 5:
    case 0xB:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            select_actor_resource_action_exit_by_locality_and_flag2_candidate(o);
        }
        break;
    case 6:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (o->unk1E4 >= 24.0f) {
            o->act[2] = 7;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 7:
        o->act[2]++;
        o->unkF4[0x115 - 0xF4] |= 1;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4C8);
        if (is_locally_controlled_actor(o) == 1) {
            D_00389695[0] = 1;
            D_00389658[0]++;
        }
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            select_actor_resource_action_exit_by_locality_and_flag2_candidate(o);
        }
        break;
    case 0x14:
        o->act[2]++;
        Char_StartMotion(o, o->unkBCA[3] + 0x300B, 0.0f, 6.0f);
        break;
    case 0x15:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_actor_resource_action_exit_by_locality_and_flag2_candidate(o);
        }
        break;
    }
}


u8 D_006DC468[8] = {
    0x20, 0, 0, 0, 0x31, 1, 0x31, 1,
};

#ifdef VERSION_F2
u8 D_006DC470[32] = {
    0x20, 0, 0, 0, 0x32, 1, 0x32, 1, 0x20, 0, 0, 0, 0x34, 1, 0x34, 1, 0x20, 0, 0, 0, 0x33, 1, 0x33, 1, 0x20,
    0, 0, 0, 0x35, 1, 0x35, 1,
};

AimAxisKeyF2 D_00731B10[12] = {
    { 0xBE61C9B4u, 0x00000000u },
    { 0xBCD57796u, 0x00000004u },
    { 0x3D3487FDu, 0x00000007u },
    { 0x3D32DD37u, 0x0000000Au },
    { 0xBB874C90u, 0x00000010u },
    { 0xBEE274C1u, 0x00000014u },
    { 0xBF1A9C56u, 0x0000001Au },
    { 0xBF0EA183u, 0x00000023u },
    { 0xBF0F9B99u, 0x00000027u },
    { 0xBEE6DA45u, 0x0000002Fu },
    { 0xBEDC9774u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF2 D_00731B70[10] = {
    { 0xBF688334u, 0x00000000u },
    { 0xBF4B739Fu, 0x00000004u },
    { 0xBEFECA47u, 0x00000008u },
    { 0xBEC291FBu, 0x0000000Bu },
    { 0xBDE56B44u, 0x00000014u },
    { 0xBE17E804u, 0x00000018u },
    { 0xBE5D0FA6u, 0x0000001Eu },
    { 0x3E1934ADu, 0x00000029u },
    { 0x3E34CE81u, 0x0000002Du },
    { 0x3E0F9054u, 0x00000032u },
};

AimAxisKeyF2 D_00731BC0[14] = {
    { 0x3E57913Fu, 0x00000000u },
    { 0xBE05CAF3u, 0x00000004u },
    { 0xBE9BD1ABu, 0x00000007u },
    { 0xBE7359FFu, 0x0000000Au },
    { 0xBE318655u, 0x0000000Eu },
    { 0xBDB2BD3Cu, 0x00000011u },
    { 0xBDE1D10Bu, 0x00000014u },
    { 0xBEA6A748u, 0x00000019u },
    { 0xBEF80DA2u, 0x0000001Eu },
    { 0xBF015348u, 0x00000023u },
    { 0xBEA980F5u, 0x0000002Au },
    { 0xBE1147AEu, 0x0000002Fu },
    { 0xBDCDD378u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF2 D_00731C30[14] = {
    { 0xC0B0AF42u, 0x00000000u },
    { 0xC0A8114Du, 0x00000004u },
    { 0xC09FB513u, 0x00000007u },
    { 0xC08EDE2Fu, 0x0000000Au },
    { 0xC08ADC72u, 0x0000000Du },
    { 0xC08F6B42u, 0x00000010u },
    { 0xC057E0F8u, 0x00000014u },
    { 0x40A0519Cu, 0x00000019u },
    { 0x4075F356u, 0x0000001Cu },
    { 0x3F36AA8Fu, 0x0000001Fu },
    { 0xC04623DDu, 0x00000024u },
    { 0xC0BA9334u, 0x00000028u },
    { 0xC01E68CFu, 0x0000002Du },
    { 0xBEFF2EF1u, 0x00000032u },
};

AimAxisKeyF2 D_00731CA0[16] = {
    { 0xC0DA9C02u, 0x00000000u },
    { 0xC0DF4AFFu, 0x00000003u },
    { 0xC0E953EBu, 0x00000006u },
    { 0xC1053910u, 0x0000000Au },
    { 0xC0CC0AF6u, 0x00000010u },
    { 0x406D0EC3u, 0x00000013u },
    { 0x40ADF2FEu, 0x00000017u },
    { 0xC082528Fu, 0x0000001Bu },
    { 0xC122CB68u, 0x0000001Eu },
    { 0xC12546BDu, 0x00000022u },
    { 0xC104F62Fu, 0x00000025u },
    { 0xC0B09C04u, 0x00000028u },
    { 0xC068E786u, 0x0000002Du },
    { 0xC05C8AE7u, 0x00000031u },
    { 0xC058092Du, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF2 D_00731D20[16] = {
    { 0x40B82CC9u, 0x00000000u },
    { 0x40A3818Eu, 0x00000004u },
    { 0x408AA1E0u, 0x00000007u },
    { 0x405D6506u, 0x0000000Au },
    { 0x4047676Fu, 0x0000000Du },
    { 0x40BB2164u, 0x00000010u },
    { 0x411088BEu, 0x00000013u },
    { 0x3FEBF46Fu, 0x00000016u },
    { 0xC0C04CCDu, 0x00000019u },
    { 0xC0C25A92u, 0x0000001Cu },
    { 0xC03FF8CBu, 0x00000020u },
    { 0x3EDDF41Bu, 0x00000023u },
    { 0x404D7C39u, 0x00000027u },
    { 0x40ADB342u, 0x0000002Au },
    { 0x40D192BAu, 0x0000002Du },
    { 0x40E6CBFDu, 0x00000032u },
};

AimAxisKeyF2 D_00731DA0[12] = {
    { 0xBE61C9B4u, 0x00000000u },
    { 0xBD21B2A2u, 0x00000004u },
    { 0x3E69C1F8u, 0x00000008u },
    { 0x3EDBCCD1u, 0x0000000Fu },
    { 0x3F2946C3u, 0x00000012u },
    { 0x3F174D6Au, 0x00000015u },
    { 0x3E2778DDu, 0x00000018u },
    { 0xBF238AB1u, 0x0000001Cu },
    { 0xBF827022u, 0x0000001Fu },
    { 0xBEE23AB0u, 0x00000025u },
    { 0xBE644806u, 0x00000028u },
    { 0xBEDC9774u, 0x00000032u },
};

AimAxisKeyF2 D_00731E00[14] = {
    { 0xBF688334u, 0x00000000u },
    { 0xBF62BB13u, 0x00000004u },
    { 0xBF3301C9u, 0x00000009u },
    { 0xBF053C04u, 0x0000000Cu },
    { 0xBED252F0u, 0x0000000Fu },
    { 0xBDFD52C1u, 0x00000013u },
    { 0xBD8DBCEDu, 0x00000016u },
    { 0x3DAE9DD8u, 0x0000001Cu },
    { 0x3BD0D499u, 0x00000022u },
    { 0x3DC3CF2Du, 0x00000028u },
    { 0x3D96DD27u, 0x0000002Cu },
    { 0x3DFADD16u, 0x0000002Fu },
    { 0x3E0F9054u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF2 D_00731E70[14] = {
    { 0x3E57913Fu, 0x00000000u },
    { 0xBEC95B57u, 0x00000009u },
    { 0xBECF503Cu, 0x0000000Cu },
    { 0xBE48E758u, 0x00000012u },
    { 0xBC5F86E4u, 0x00000015u },
    { 0x3D4C2D6Bu, 0x0000001Cu },
    { 0x3D50214Bu, 0x0000001Fu },
    { 0xBD94245Fu, 0x00000022u },
    { 0xBDF381D8u, 0x00000025u },
    { 0xBDC963DCu, 0x00000028u },
    { 0xBDB1CF35u, 0x0000002Bu },
    { 0xBDD4B1EEu, 0x0000002Eu },
    { 0xBDCDD378u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF2 D_00731EE0[16] = {
    { 0xC0B0AF42u, 0x00000000u },
    { 0xC0A15A40u, 0x00000004u },
    { 0xC0B29052u, 0x00000007u },
    { 0xC0ACC166u, 0x0000000Au },
    { 0xC0C8D597u, 0x0000000Du },
    { 0xC0B1639Fu, 0x00000010u },
    { 0xC067A2A1u, 0x00000013u },
    { 0x3E898A22u, 0x00000016u },
    { 0x403F177Au, 0x00000019u },
    { 0x3EE311A5u, 0x0000001Cu },
    { 0xC081339Au, 0x0000001Fu },
    { 0xC0D0C67Cu, 0x00000025u },
    { 0xC0C62E5Au, 0x0000002Bu },
    { 0xC09CECA2u, 0x0000002Eu },
    { 0xBF13FCEBu, 0x00000031u },
    { 0xBEFF2EF1u, 0x00000032u },
};

AimAxisKeyF2 D_00731F60[12] = {
    { 0xC0DA9C02u, 0x00000000u },
    { 0xC107EB52u, 0x0000000Au },
    { 0xC1164B34u, 0x0000000Du },
    { 0xC0F602DCu, 0x00000013u },
    { 0x409FC82Cu, 0x00000017u },
    { 0x40359AE1u, 0x0000001Au },
    { 0xC10A83CBu, 0x0000001Du },
    { 0xC10A7A64u, 0x00000020u },
    { 0xC0FF4C71u, 0x00000026u },
    { 0xC100F3DDu, 0x00000029u },
    { 0xC10F0E03u, 0x0000002Cu },
    { 0xC058090Fu, 0x00000032u },
};

AimAxisKeyF2 D_00731FC0[16] = {
    { 0x40B82CC9u, 0x00000000u },
    { 0x4095F128u, 0x00000004u },
    { 0x3FA1E804u, 0x0000000Au },
    { 0x3F9A1512u, 0x0000000Du },
    { 0x4038B4AFu, 0x00000010u },
    { 0x41087D8Du, 0x00000013u },
    { 0x41034594u, 0x00000016u },
    { 0xC08B07F0u, 0x00000019u },
    { 0xC0A76054u, 0x0000001Cu },
    { 0x4017E5EBu, 0x0000001Fu },
    { 0x3F943244u, 0x00000025u },
    { 0x3F6A92F7u, 0x00000028u },
    { 0x3FB4A47Fu, 0x0000002Bu },
    { 0x4050AA8Fu, 0x0000002Eu },
    { 0x40D795D7u, 0x00000031u },
    { 0x40E6CBF9u, 0x00000032u },
};

AimAxisKeyF2 D_00732040[12] = {
    { 0xBE61C9B4u, 0x00000000u },
    { 0xBCD57796u, 0x00000004u },
    { 0x3D3487FDu, 0x00000007u },
    { 0x3D32DD37u, 0x0000000Au },
    { 0xBB874C90u, 0x00000010u },
    { 0xBEE274C1u, 0x00000014u },
    { 0xBF1D2B5Eu, 0x00000019u },
    { 0xBF127792u, 0x0000001Fu },
    { 0xBEA12620u, 0x00000028u },
    { 0xBDA35BD5u, 0x0000002Eu },
    { 0xBC1EA9A4u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF2 D_007320A0[10] = {
    { 0xBF688334u, 0x00000000u },
    { 0xBF4B739Fu, 0x00000004u },
    { 0xBEFECA47u, 0x00000008u },
    { 0xBEC291FBu, 0x0000000Bu },
    { 0xBDE56B44u, 0x00000014u },
    { 0xBE54A2FDu, 0x0000001Eu },
    { 0x3C595DD5u, 0x00000024u },
    { 0x3E0A83B2u, 0x00000029u },
    { 0x3CD54541u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF2 D_007320F0[14] = {
    { 0x3E57913Fu, 0x00000000u },
    { 0xBE05CAF3u, 0x00000004u },
    { 0xBE9BD1ABu, 0x00000007u },
    { 0xBE7359FFu, 0x0000000Au },
    { 0xBE318655u, 0x0000000Eu },
    { 0xBDB2BD3Cu, 0x00000011u },
    { 0xBDE1D10Bu, 0x00000014u },
    { 0xBEA71C76u, 0x00000019u },
    { 0xBEF2C53Bu, 0x0000001Eu },
    { 0xBEE54FDFu, 0x00000023u },
    { 0xBE83F551u, 0x00000029u },
    { 0xBDBC42A6u, 0x0000002Eu },
    { 0xBD59FA12u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF2 D_00732160[14] = {
    { 0xC0B0B07Bu, 0x00000000u },
    { 0xC0A0133Eu, 0x00000007u },
    { 0xC08F9509u, 0x0000000Au },
    { 0xC08C1112u, 0x0000000Du },
    { 0xC0913EDBu, 0x00000010u },
    { 0xC05D03EAu, 0x00000014u },
    { 0x409D6ACFu, 0x00000019u },
    { 0x4073637Cu, 0x0000001Cu },
    { 0x3F3FBB95u, 0x0000001Fu },
    { 0xC02894D9u, 0x00000024u },
    { 0xC0C94305u, 0x00000028u },
    { 0xC101030Eu, 0x0000002Du },
    { 0xC10A30D6u, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF2 D_007321D0[14] = {
    { 0xC0DA9C04u, 0x00000000u },
    { 0xC0DF9DC7u, 0x00000003u },
    { 0xC0EA72F1u, 0x00000006u },
    { 0xC1068008u, 0x0000000Au },
    { 0xC0D0719Du, 0x00000010u },
    { 0x406471C9u, 0x00000013u },
    { 0x40AA5F40u, 0x00000017u },
    { 0xC088CB21u, 0x0000001Bu },
    { 0xC122CB5Eu, 0x0000001Eu },
    { 0xC125670Eu, 0x00000022u },
    { 0xC0DDD178u, 0x00000028u },
    { 0xC0C65DA2u, 0x0000002Eu },
    { 0xC050FE3Bu, 0x00000032u },
    { 0x00000000u, 0x00000000u },
};

AimAxisKeyF2 D_00732240[16] = {
    { 0x40B82B4Eu, 0x00000000u },
    { 0x40A37B70u, 0x00000004u },
    { 0x408A7D95u, 0x00000007u },
    { 0x405CEF31u, 0x0000000Au },
    { 0x4046739Bu, 0x0000000Du },
    { 0x40BB26C8u, 0x00000010u },
    { 0x4111836Du, 0x00000013u },
    { 0x3FF1C897u, 0x00000016u },
    { 0xC0BF0132u, 0x00000019u },
    { 0xC0BF156Au, 0x0000001Cu },
    { 0xBF018117u, 0x00000023u },
    { 0x3F49FC5Du, 0x00000026u },
    { 0x401E067Du, 0x00000029u },
    { 0x40843B58u, 0x0000002Du },
    { 0x40E8C52Au, 0x00000031u },
    { 0x40F215CAu, 0x00000032u },
};

AimAxisKeyF2 D_007322C0[18] = {
    { 0xBE61C9B4u, 0x00000000u },
    { 0xBDA9CBABu, 0x00000003u },
    { 0x3D15B899u, 0x00000006u },
    { 0x3D2C5E2Du, 0x00000009u },
    { 0x3DA7DFE3u, 0x0000000Cu },
    { 0x3D920F2Cu, 0x0000000Fu },
    { 0xBE806FEFu, 0x00000012u },
    { 0xBEF4013Fu, 0x00000015u },
    { 0xBEE54DC6u, 0x00000018u },
    { 0xBEE2FC48u, 0x0000001Bu },
    { 0xBEDFEB4Au, 0x0000001Eu },
    { 0xBED605EEu, 0x00000021u },
    { 0xBEC43090u, 0x00000024u },
    { 0xBEA9374Cu, 0x00000027u },
    { 0xBE9032BAu, 0x0000002Au },
    { 0xBE862BF1u, 0x0000002Du },
    { 0xBEAA6F82u, 0x00000030u },
    { 0xBEDC9774u, 0x00000032u },
};

AimAxisKeyF2 D_00732350[18] = {
    { 0xBF688334u, 0x00000000u },
    { 0xBF590F30u, 0x00000003u },
    { 0xBF257311u, 0x00000006u },
    { 0xBEE60EB6u, 0x00000009u },
    { 0xBEB4B4D0u, 0x0000000Cu },
    { 0xBE870F7Cu, 0x0000000Fu },
    { 0xBE240D0Bu, 0x00000012u },
    { 0xBDEB35F4u, 0x00000015u },
    { 0xBE04E2F3u, 0x00000018u },
    { 0xBD859429u, 0x0000001Bu },
    { 0x3D620792u, 0x0000001Eu },
    { 0x3E26EE31u, 0x00000021u },
    { 0x3EA3A062u, 0x00000024u },
    { 0x3EEDE3FCu, 0x00000027u },
    { 0x3EFF3F31u, 0x0000002Au },
    { 0x3EE65CF6u, 0x0000002Du },
    { 0x3E6A4EBEu, 0x00000031u },
    { 0x3E0F9054u, 0x00000032u },
};

AimAxisKeyF2 D_007323E0[18] = {
    { 0x3E57913Fu, 0x00000000u },
    { 0xBC99BB28u, 0x00000003u },
    { 0xBE8ECFA7u, 0x00000006u },
    { 0xBE8B57E6u, 0x00000009u },
    { 0xBE4AE792u, 0x0000000Cu },
    { 0xBE1FBEFDu, 0x0000000Fu },
    { 0xBDDA53B9u, 0x00000012u },
    { 0xBD99A848u, 0x00000015u },
    { 0x3D64766Cu, 0x00000018u },
    { 0xBB673605u, 0x0000001Bu },
    { 0xBE0C7FBBu, 0x0000001Eu },
    { 0xBE5D701Eu, 0x00000021u },
    { 0xBE896CC6u, 0x00000024u },
    { 0xBE800885u, 0x00000027u },
    { 0xBE2605ABu, 0x0000002Au },
    { 0xBDAD2ED8u, 0x0000002Du },
    { 0xBD99EE03u, 0x00000030u },
    { 0xBDCDD378u, 0x00000032u },
};

AimAxisKeyF2 D_00732470[18] = {
    { 0xC0B0AF4Bu, 0x00000000u },
    { 0xC0A054F1u, 0x00000003u },
    { 0xC0A5D0BEu, 0x00000006u },
    { 0xC094B769u, 0x00000009u },
    { 0xC08B0106u, 0x0000000Cu },
    { 0xC0A49DAEu, 0x0000000Fu },
    { 0xC091FCD9u, 0x00000012u },
    { 0xBF8F16CAu, 0x00000015u },
    { 0x3FE60B13u, 0x00000018u },
    { 0x4092C422u, 0x0000001Bu },
    { 0x3FABB363u, 0x0000001Eu },
    { 0xC01DE2C5u, 0x00000021u },
    { 0xC0A540FDu, 0x00000024u },
    { 0xC08E8CD6u, 0x00000027u },
    { 0xC036C9B0u, 0x0000002Au },
    { 0x3F433BA7u, 0x0000002Du },
    { 0x40303316u, 0x00000030u },
    { 0xBEFF2EF1u, 0x00000032u },
};

AimAxisKeyF2 D_00732500[18] = {
    { 0xC0DA9C04u, 0x00000000u },
    { 0xC0E4EB7Fu, 0x00000003u },
    { 0xC0E981B2u, 0x00000006u },
    { 0xC1016E1Au, 0x00000009u },
    { 0xC1114784u, 0x0000000Cu },
    { 0xC0FE0805u, 0x0000000Fu },
    { 0x3ED94728u, 0x00000012u },
    { 0x40D827C1u, 0x00000015u },
    { 0x40AD0CE1u, 0x00000018u },
    { 0xC03DD341u, 0x0000001Bu },
    { 0xC11CF543u, 0x0000001Eu },
    { 0xC12ECD40u, 0x00000021u },
    { 0xC11D0832u, 0x00000024u },
    { 0xC110EE79u, 0x00000027u },
    { 0xC0EC72CDu, 0x0000002Au },
    { 0xC0AA8215u, 0x0000002Du },
    { 0xC06AC0A5u, 0x00000030u },
    { 0xC0580918u, 0x00000032u },
};

AimAxisKeyF2 D_00732590[18] = {
    { 0x40B82CBFu, 0x00000000u },
    { 0x40AED5E3u, 0x00000003u },
    { 0x4094EC57u, 0x00000006u },
    { 0x4068E3B4u, 0x00000009u },
    { 0x404925BBu, 0x0000000Cu },
    { 0x40894198u, 0x0000000Fu },
    { 0x411046B3u, 0x00000012u },
    { 0x40A72B17u, 0x00000015u },
    { 0xC0606B5Du, 0x00000018u },
    { 0xC10BD88Au, 0x0000001Bu },
    { 0xC0517DA6u, 0x0000001Eu },
    { 0xC019FA98u, 0x00000021u },
    { 0xBF951A8Fu, 0x00000024u },
    { 0x3FA9DA94u, 0x00000027u },
    { 0x4058F04Eu, 0x0000002Au },
    { 0x40B8BD49u, 0x0000002Du },
    { 0x40E5E938u, 0x00000030u },
    { 0x40E6CBFDu, 0x00000032u },
};
#else
u8 D_006DC470[16] = {
    0x20, 0, 0, 0, 0x32, 1, 0x32, 1, 0x20, 0, 0, 0, 0x33, 1, 0x33, 1,
};
#endif

#ifdef VERSION_F2
AimAxisTrackF2 D_006F1630[6] = {
    { D_00731C30, 14 },
    { D_00731CA0, 15 },
    { D_00731D20, 16 },
    { D_00731B10, 11 },
    { D_00731B70, 10 },
    { D_00731BC0, 13 },
};

AimAxisTrackF2 D_006F1660[6] = {
    { D_00732160, 13 },
    { D_007321D0, 13 },
    { D_00732240, 16 },
    { D_00732040, 11 },
    { D_007320A0, 9 },
    { D_007320F0, 13 },
};

AimAxisTrackF2 D_006F1690[6] = {
    { D_00731EE0, 16 },
    { D_00731F60, 12 },
    { D_00731FC0, 16 },
    { D_00731DA0, 12 },
    { D_00731E00, 13 },
    { D_00731E70, 13 },
};

AimAxisTrackF2 D_006F16C0[6] = {
    { D_00732470, 18 },
    { D_00732500, 18 },
    { D_00732590, 18 },
    { D_007322C0, 18 },
    { D_00732350, 18 },
    { D_007323E0, 18 },
};
#endif
