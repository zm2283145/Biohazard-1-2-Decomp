// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > choosing_a_goal.c */
/* SINGLE.BIN, the computer-controlled partner: its frame. It looks at the room and at the other characters, gives each
   wish a strength, picks a goal from the strongest, and runs the goal's step and the moving step that goes with it. */
#include "partner_ai.h"

#ifdef VERSION_F2   /* File 2 names the partner's per-frame look func_007E9AD0 */
#define func_00822520 func_007E9AD0
#endif

typedef struct {
    u8 unk0[8];         /* 0x00: copied to the partner's unk10B0 */
    u8 unk8[0x38 - 8];
} PartnerMode;          /* 0x38 */

#ifdef VERSION_F2
extern PartnerMode D_00838860[20];
#else
PartnerMode D_00838860[20] = {
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00,
        0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x15, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00,
        0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x0A, 0x10, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x0B, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x0B, 0x0B, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x0B, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x22, 0x27, 0x1D, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00,
        0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x07, 0x07, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x24, 0x29, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x24, 0x29, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x19, 0x1E, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x24, 0x29, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x1E, 0x19, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x06, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x29, 0x24, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x1E, 0x19, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x29, 0x24, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x1E, 0x19, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x15, 0x15, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x29, 0x24, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
        0x0A, 0x0A, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x27, 0x22, 0x1D, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x07, 0x07, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00,
        0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
};
#endif
extern u8 D_008534C0[];
void register_unique_room_entity_kind_and_id_in_first_free_slot(u8 type, s16 id);
void enqueue_four_byte_entity_payload_for_matching_registry_owner(s32 type, s32 id, u8 *b, s32 player);
void publish_single_actor_control_byte(DrawObjFull *obj, s8 v);
void select_single_actor_weight_profile_candidate(DrawObjFull *obj, s32 mode);

#ifdef VERSION_F2
extern u8 D_00838CD0[][2][9];
#else
u8 D_00838CD0[8][2][9] = {
    { { 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01 },
    { 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00 },
    { 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01 } },
    { { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x01 },
    { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x01 } },
    { { 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00 } },
    { { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00 },
    { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x01 } },
    { { 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01 },
    { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01 } },
};
#endif

void func_00822520(DrawObjFull *obj);
extern s32 (*D_00839240[])(DrawObjFull *obj);  /* the thinking steps (by unkFF4): 1 to go on */
extern void (*D_008394D0[])(DrawObjFull *obj); /* the moving steps while unk105B (by unkFF8) */
extern void (*D_00839460[])(DrawObjFull *obj); /* the moving steps (by unkFF8) */
extern u8 D_0048C01D[];
s32 single_actor_dynamic_state_busy(DrawObjFull *obj);
u16 D_00838CC0[8] = { 5400, 2700, 600, 3600, 1800, 1200, 9000, 3600 };
extern u8 D_0023B900[4];        /* by unk106C */
f32 flConvertStoR(u32 a);

/* Every player's per-frame AI inputs: what changed since last frame and whether it is in
   danger (unk1077). */
void refresh_eight_single_actor_status_snapshots_candidate(void) {
    s32 i;
    DrawObjFull *p;
    u8 *t;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        p->unk1082 = 0;
        p->unk1077 = 0;
        if (p->unk1076 != p->unk1075) {
            p->unk1082 = 1;
        }
        p->unk1076 = p->unk1075;
        p->unk106F = p->unk54F;
        p->unk1079 = p->unk1078;
        p->unk107B = p->unk107A;
        p->unk1078 = Player_GetHealthLevel(i);
        p->unk107A = Player_GetVirusLevel(i);
        t = &D_00838CD0[0][0][p->isNpc * 9 + p->unkB98 * 18];
        if (t[p->unk1078]) {
            p->unk1077 = 1;
        }
        if (t[4 + p->unk107A]) {
            p->unk1077 = 1;
        }
        if (((p->unkBA0 & 1) || (p->unkBA0 & 2)) && t[8]) {
            p->unk1077 = 1;
        }
    }
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* The partner picks what to think about (set_single_actor_goal_and_clear_nested_state_candidate's step) when it may: the urgent cases
   first, then its strongest wish (unk10C8). */
void reevaluate_goal_from_weights(DrawObjFull *obj) {
    DrawObjFull *me = &D_00476DD0[0];
    DrawObjFull *other;
    s32 i;
    u8 best;
    u8 sel;

    if (obj->kind == 1) {
        other = &D_00476DD0[2];
    } else {
        other = &D_00476DD0[1];
    }
    if (obj->unk1074 == 0) {
        return;
    }
    switch (obj->unk54F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 0x1A:
    case 0x27:
    case 0x31:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x3B:
        break;
    default:
        return;
    }
    if (obj->unkBA4 & 0x4010000) {
        return;
    }
    if (get_single_room_node_count(obj->unk1E2) == 0) {
        return;
    }
    obj->unk1083 = 0;
    if (obj->unkBA0 & 8) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 13);
        return;
    }
    if (obj->unk54F == 0x3B) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 14);
        return;
    }
    if (me->unk1E2 == obj->unk1E2 && obj->unk1081 == 0 && other->unkFF4 != 10) {
        if (me->unkBA0 & 8) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
            obj->unkFFC[3] = 0;
            return;
        }
        if (me->unk54F == 0x30 && (me->unkBA4 & 0x1000000)) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
            obj->unkFFC[3] = 1;
            return;
        }
        if (me->unk54F == 0x25) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
            obj->unkFFC[3] = 2;
            return;
        }
    }
    if (obj->unk1080 == 1) {
        obj->unk1090 = me->unkC7F;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 11);
        return;
    }
    if (obj->unk108A != 0 && obj->unk1E2 == me->unk1E2) {
        obj->unk108A = 0;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 12);
        return;
    }
    if (obj->unkB98 == 7 && me->unk1E2 == obj->unk1E2 &&
        select_single_character_seven_item_for_other_actor_candidate(obj, me, (u8 *)&obj->unk1090) != 0) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 15);
        return;
    }
    sel = 0xFF;
    best = 0;
    for (i = 0; i < 8; i++) {
        if (best < obj->unk10C8[i]) {
            best = obj->unk10C8[i];
            sel = i;
        }
    }
    switch (sel) {
    case 0:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 3);
        break;
    case 1:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 4);
        break;
    case 2:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
        break;
    case 3:
        if (single_actor_dynamic_state_busy(obj) == 0) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 5);
        } else {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
        }
        break;
    case 4:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 1);
        break;
    }
}

/* Whether something in `mask` happened that should stop the partner's thinking step (0: it
   is busy and can't be stopped). */
s32 test_single_actor_goal_interruption_mask(DrawObjFull *obj, s32 mask) {
    DrawObjFull *me = &D_00476DD0[0];

#ifdef VERSION_F2   /* File 2 tests status 0x400 (its 0x200) first: test_single_actor_busy_state counts it as busy */
    if ((mask & 0x800) && (obj->unkBA0 & 0x400)) {
        return 1;
    }
#endif
    if (test_single_actor_busy_state(obj) != 0) {
        return 0;
    }
    if ((mask & 0x80) && (obj->unkBA0 & 8)) {
        return 1;
    }
    if ((mask & 0x100) && obj->unk54F == 0x3B) {
        return 1;
    }
    if ((mask & 0x200) && obj->unk1080 == 1) {
        return 1;
    }
#ifdef VERSION_F2
    if (mask & 0x400) {
        if (obj->unk108A != 0) {
            return 1;
        }
        if (obj->f2_unk10B4 != 0) {
            return 1;
        }
    }
#else
    if ((mask & 0x400) && obj->unk108A != 0) {
        return 1;
    }
    if ((mask & 0x800) && (obj->unkBA0 & 0x200)) {
        return 1;
    }
#endif
    if (obj->unk1070 != 0) {
        return 0;
    }
    if (mask == 0) {
        return 1;
    }
    if ((mask & 1) && obj->unk1083 != 0) {
        return 1;
    }
    if (mask & 2) {
        if (me->unk1078 != me->unk1079) {
            return 1;
        }
        if (me->unk107A != me->unk107B) {
            return 1;
        }
    }
    if (mask & 4) {
        if (obj->unk1078 != obj->unk1079) {
            return 1;
        }
        if (obj->unk107A != obj->unk107B) {
            return 1;
        }
    }
    if ((mask & 8) && obj->unk107F == 0 && obj->unk107E != 0) {
        return 1;
    }
    if ((mask & 0x10) && obj->unk106C != obj->unk106D) {
        return 1;
    }
    return 0;
}

/* A partner's thinking: its steps until one says stop. */
void dispatch_goal_with_reentry(DrawObjFull *obj) {
    do {
        reevaluate_goal_from_weights(obj);
    } while (D_00839240[obj->unkFF4](obj));
}

/* The partner's moves for this frame (unk105B set). */
void dispatch_single_actor_off_room_action(DrawObjFull *obj) {
    synthesize_off_room_state_code(obj);
    D_008394D0[obj->unkFF8](obj);
}

/* The partner's moves for this frame. */
void dispatch_actor_action_unless_paused(DrawObjFull *obj) {
    if (D_00306590.unk10[2] == 0) {
        D_00839460[obj->unkFF8](obj);
    }
}

/* A partner's frame: its controls cleared, then (unless paused or held) its AI drives them. */
void update_single_actor_observations_goal_and_action_candidate(DrawObjFull *obj) {
    s32 i;

    obj->ctrl.cur = 0;
    obj->ctrl.pressed = 0;
    obj->ctrl.prev[0] = 0;
    for (i = 0; i < 2; i++) {
        /* match: the stick is reached from the object's start (i * 8 + the right stick's offset); from &ctrl.rmag the
           register differs in one instruction. */
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xF98))->mag = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xF98))->angle = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xF98))->x = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xF98))->y = 0;
    }
    obj->unkFF2[0] = 1;
    obj->unkFF2[1] = 0;
    obj->unk1098 = 0;
    if (D_00306590.unk10[2] == 0 && !obj->unkFF1 && !obj->unkBD0 && !D_0048C01D[0] &&
        !(obj->unkBA0 & 0x20)) {
        func_00822520(obj);
        dispatch_goal_with_reentry(obj);
        if (obj->unk105B) {
            dispatch_single_actor_off_room_action(obj);
        } else {
            dispatch_actor_action_unless_paused(obj);
        }
    }
}

#ifdef VERSION_F2
/* File 2's DrawObjFull from 0x106E on, as this function reads it (include/object.h has several of these a few bytes
   low, and File 2 has fields File 1 lacks: a third queued reminder, more timers). */
typedef struct {
    u8 unk0[0x106E];
    u16 w106E;          /* 0x106E */
    u8 unk1070[0x1094 - 0x1070];
    u8 flag94;          /* 0x1094 */
    u8 flag95;          /* 0x1095 */
    u8 unk1096;
    u8 f97;             /* 0x1097 */
    u8 unk1098[0x10B2 - 0x1098];
    u16 w10B2;
    u16 w10B4;
    u8 unk10B6[2];
    u16 w10B8;
    u16 w10BA;
    u8 q0;              /* 0x10BC */
    u8 q1;              /* 0x10BD */
    u8 q2;              /* 0x10BE */
    u8 unk10BF;
    u16 t0;             /* 0x10C0 */
    u16 t1;             /* 0x10C2 */
    s32 item;           /* 0x10C4 */
    u16 itemId;         /* 0x10C8 */
    u8 unk10CA[0x10D4 - 0x10CA];
    u16 w10D4;
    u16 w10D6;
    u8 *mode;           /* 0x10D8 */
    u8 b0[8];           /* 0x10DC */
    u8 b8[8];           /* 0x10E4 */
    u8 c0[8];           /* 0x10EC */
    u8 c8[8];           /* 0x10F4 */
} PartnerF2;
#define P2(o) ((PartnerF2 *)(o))
s32 roll_partner_request_kind(DrawObjFull *obj, DrawObjFull *player, s32 a);

/* A partner's look at the scene each frame (File 2's version of func_00822520: it adds reaction 18 and 19, a third
   queued reminder and more timers, and passes roll_partner_request_kind which wish it asks about). */
void func_00822520(DrawObjFull *obj) {
    s32 say = -1;
    DrawObjFull *me = &D_00476DD0[0];
    f32 v[3];
    s32 prio;
    s32 hit;
    u8 w[2][8];
    s32 i;
    s32 k;
    s32 n;
    s32 best;
    s32 near;
    DrawObjFull *other;
    s32 dist;
    Thing *t;
    Relation *r;
    s8 *d;
    s32 id;
    s32 cls;
    s32 j;
    PartnerF2 *p = P2(obj);

    if (obj->kind == 1) {
        other = &D_00476DD0[2];
    } else {
        other = &D_00476DD0[1];
    }
    obj->unk100C = select_position_node_query_mode(obj, obj->unk38, 0);
    if (obj->unk1E2 == D_00306590.unk1C) {
        D_0023C264 = collect_actor_current_or_forward_regions(obj, D_0084E0A0);
        if (test_single_actor_busy_state(obj) == 0) {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 100.0f;
            flvecRotY(v, flConvertStoR((u16)obj->unk92));
            v[0] += obj->unk38[0];
            v[1] += 10.0f + obj->unk38[1];
            v[2] += obj->unk38[2];
            if (Coll_IsBlockedOnGrid0(obj->unk38, v, 0x1FFFF, 0, &hit) != 0) {
                obj->unk10A4++;
                if (obj->unk10A4 >= 150) {
                    obj->unk10A4 = 0;
                    set_single_actor_action_and_clear_substates(obj, 0);
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                }
            } else {
                obj->unk10A4 = 0;
            }
        } else {
            obj->unk10A4 = 0;
        }
        if (obj->unk54F == 8) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        }
    } else {
        D_0023C264 = 0;
        obj->unk10A4 = 0;
    }
    obj->unk1081 = 0;
    if (obj->unk1E2 == other->unk1E2 && obj->unk1088 == 0) {
        if (other->unk1088 != 0) {
            obj->unk1081 = 2;
        } else if (!(D_00386110[obj->kind][me->kind].dist <= D_00386110[other->kind][me->kind].dist)) {
            obj->unk1081 = 1;
        }
    }
    if (p->flag94 == 0) {
        memset(w[0], 0, 8);
    } else {
        memcpy(w[0], p->mode + 0x28, 8);
    }
    if (p->flag95 == 0) {
        memset(w[1], 0, 8);
    } else {
        memcpy(w[1], p->mode + 0x30, 8);
    }
    for (i = 0; i < 8; i++) {
        if (w[0][i] >= w[1][i]) {
            p->c0[i] = w[0][i];
        } else {
            p->c0[i] = w[1][i];
        }
    }
    if (me->unkBA0 & 8) {
        p->c0[0] = 0x32;
    }
    if (D_00386110[obj->kind][me->kind].dist < 1500 && obj->unk1086 == 0 && me->unk1082 != 0) {
        switch (me->unk1075) {
        case 1:
            if (!(obj->unkBA0 & 8)) {
                say = 10;
            }
            break;
        case 3:
            if (obj->unk1081 != 2) {
                if (!(obj->unkBA0 & 8)) {
                    say = 18;
                }
            }
            break;
        case 9:
        case 10:
            if (obj->kind == me->unk1075 - 8) {
                obj->unk1088 = 300;
                other->unk1088 = 0;
            }
            break;
        case 2:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->unkBA0 & 8)) {
                    say = 5;
                }
                if (roll_partner_request_kind(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    memcpy(p->b8, p->mode + 0x8, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 4:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                say = 6;
                if (roll_partner_request_kind(obj, me, 2) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    memcpy(p->b8, p->mode + 0x18, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 5:
            if (obj->unk1081 == 2) {
                break;
            }
            if (!(obj->unkBA0 & 8)) {
                say = 7;
            }
            if (roll_partner_request_kind(obj, me, 1) != 0) {
                obj->unk1084 = D_00838CC0[obj->unkB98];
                obj->unk1083 = 1;
                memcpy(p->b8, p->mode + 0x10, 8);
            }
            obj->unk1086 = 90;
            break;
        case 8:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->unkBA0 & 8)) {
                    say = 8;
                }
                if (roll_partner_request_kind(obj, me, 3) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    memcpy(p->b8, p->mode + 0x20, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 0:
            break;
        case 6:
            break;
        case 7:
            break;
        case 11:
            break;
        }
    }
    if (obj->unk1084 == 0) {
        memset(p->b8, 0, 8);
    }
    n = 0;
    i = 0;
    near = 0xFF;
    while (D_003840E0[obj->kind][i] != 0xFF) {
        n++;
        i++;
    }
    best = 3;
    obj->unk107F = obj->unk107E;
    obj->unk107E = n;
    for (j = 0; j < n; j++) {
        id = D_003840E0[obj->kind][j];
        t = (Thing *)((u8 *)D_003FFCA0 + id * 0xDB0);   /* File 2's things are 0xDB0 bytes each */
        r = &D_00385490[obj->kind][t->index];
        cls = D_00839AB0[t->kind];
        dist = r->dist;
        if (*(u8 *)&r->hidden == 0 && *(u8 *)&r->unk7 == 0 && !(t->unkC94 & 0x200)) {
            d = D_00838D60[cls];
            for (k = 0; k < 3; k++) {
                if (dist < d[k] * 100) {
                    if (k < best) {
                        prio = d[3];
                        best = k;
                        near = (u8)id;
                    } else if (best == k && prio < d[3]) {
                        best = k;
                        near = (u8)id;
                        prio = d[3];
                    }
                    break;
                }
            }
        }
    }
    obj->unk106D = obj->unk106C;
    obj->unk106E = near;
    obj->unk106C = best;
    memset(p->c8, 0, 8);
    for (i = 0; i < 8; i++) {
        p->c8[i] += p->b0[i];
        p->c8[i] += p->b8[i];
        p->c8[i] += p->c0[i];
    }
    p->c8[3] += D_0023B900[obj->unk106C];
    if (p->item != -1) {
        if ((u8)Char_FindItemSlot(obj, p->itemId) == 0) {
            p->item = -1;
        } else {
            /* match: index first, then the array's offset (a real array member adds the offset to the index) */
            FIELD((u8 *)(p->item + (s32)obj), u8, 0x10F4) = 0xFF;
        }
    }
    if (p->w10BA & 0x10) {
        obj->unk1080 = 0;
    } else if (me->unk54F == 0x15 && me->act[2] == 10 && me->unk1E2 == obj->unk1E2) {
        if (obj->unk1081 == 0 && other->unkFF4 != 11 && obj->unk1080 == 0) {
            obj->unk1080 = 1;
        }
    } else {
        obj->unk1080 = 0;
    }
    if (obj->unk1072 != 0) {
        obj->unk1072--;
    } else {
        obj->unk1072 = 60;
        if (say == -1) {
            say = 9;
        }
    }
    if (obj->unkBA4 & 0x200000) {
        say = 0;
    }
    if (obj->unkBA4 & 0x400000) {
        say = 1;
    }
    if (obj->unk54F == 0xB0 && FIELD(obj, u8, 0xB36) == 6 && p->f97 == 1) {
        say = 19;
    }
    if (say != -1) {
        queue_single_actor_reaction_from_policy(obj, say);
    }
    if (p->t0 != 0) {
        (p->t0)--;
        if (p->t0 == 0) {
            p->q0 = p->q1;
            p->q1 = p->q2;
            p->t0 = p->t1;
            p->q2 = 0;
            p->t1 = 0;
        }
    }
    if (obj->unk1084 != 0) {
        obj->unk1084--;
    } else {
        obj->unk1083 = 0;
    }
    if (obj->unk1086 != 0) {
        obj->unk1086--;
    }
    if (obj->unk1088 != 0) {
        obj->unk1088--;
    }
    if (obj->unk108A != 0) {
        obj->unk108A--;
    }
    if (p->w10B4 != 0) {
        p->w10B4--;
    }
    if (p->w10B2 != 0) {
        p->w10B2--;
    }
    if (p->w10B8 != 0) {
        p->w10B8--;
    }
    if (p->w10D4 != 0) {
        p->w10D4--;
    }
    if (p->w10D6 != 0) {
        p->w10D6--;
    }
    if (p->w106E != 0) {
        p->w106E--;
    }
    if (obj->unk1070 != 0) {
        obj->unk1070--;
    }
    if (obj->unk107C != obj->unk1E2) {
        obj->unk107C = 0xFFFF;
    }
    if (obj->unk1060 != 0) {
        obj->unk1060--;
    }
}
#else
/* A partner's look at the scene each frame: where it waits, whether it is stuck, how it
   stands to us and the other partner, its wishes (unk10C8: mode's + reaction's + danger's),
   the nearest dangerous enemy, and what to say (queue_single_actor_reaction_from_policy). */
void func_00822520(DrawObjFull *obj) {
    s32 say = -1;
    DrawObjFull *me = &D_00476DD0[0];
    f32 v[3];
    s32 prio;
    s32 hit;
    u8 w[2][8];
    s32 i;
    s32 k;
    s32 n;
    s32 best;
    s32 near;
    DrawObjFull *other;
    s32 dist;
    Thing *t;
    Relation *r;
    s8 *d;
    s32 id;
    s32 cls;
    s32 j;

    if (obj->kind == 1) {
        other = &D_00476DD0[2];
    } else {
        other = &D_00476DD0[1];
    }
    obj->unk100C = select_position_node_query_mode(obj, obj->unk38, 0);
    if (obj->unk1E2 == D_00306590.unk1C) {
        D_0023C264 = collect_actor_current_or_forward_regions(obj, D_0084E0A0);
        if (test_single_actor_busy_state(obj) == 0) {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 100.0f;
            flvecRotY(v, flConvertStoR((u16)obj->unk92));
            v[0] += obj->unk38[0];
            v[1] += 10.0f + obj->unk38[1];
            v[2] += obj->unk38[2];
            if (Coll_IsBlockedOnGrid0(obj->unk38, v, 0x1FFFF, 0, &hit) != 0) {
                obj->unk10A4++;
                if (obj->unk10A4 >= 150) {
                    obj->unk10A4 = 0;
                    set_single_actor_action_and_clear_substates(obj, 0);
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                }
            } else {
                obj->unk10A4 = 0;
            }
        } else {
            obj->unk10A4 = 0;
        }
        if (obj->unk54F == 8) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        }
    } else {
        D_0023C264 = 0;
        obj->unk10A4 = 0;
    }
    obj->unk1081 = 0;
    if (obj->unk1E2 == other->unk1E2 && obj->unk1088 == 0) {
        if (other->unk1088 != 0) {
            obj->unk1081 = 2;
        } else if (!(D_00386110[obj->kind][me->kind].dist <= D_00386110[other->kind][me->kind].dist)) {
            obj->unk1081 = 1;
        }
    }
    if (me->unk1077 == 0) {
        memset(w[0], 0, 8);
    } else {
        memcpy(w[0], (u8 *)obj->modeInfo + 0x28, 8);
    }
    if (obj->unk1077 == 0) {
        memset(w[1], 0, 8);
    } else {
        memcpy(w[1], (u8 *)obj->modeInfo + 0x30, 8);
    }
    for (i = 0; i < 8; i++) {
        if (w[0][i] >= w[1][i]) {
            obj->unk10C0[i] = w[0][i];
        } else {
            obj->unk10C0[i] = w[1][i];
        }
    }
    if (me->unkBA0 & 8) {
        obj->unk10C0[0] = 0x32;
    }
    if (D_00386110[obj->kind][me->kind].dist < 1000.0f && obj->unk1086 == 0 && me->unk1082 != 0) {
        switch (me->unk1075) {
        case 1:
            if (!(obj->unkBA0 & 8)) {
                say = 10;
            }
            break;
        case 9:
        case 10:
            if (obj->kind == me->unk1075 - 8) {
                obj->unk1088 = 300;
                other->unk1088 = 0;
            }
            break;
        case 2:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->unkBA0 & 8)) {
                    say = 5;
                }
                if (func_00822EC0(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    memcpy(obj->unk10B8, (u8 *)obj->modeInfo + 0x8, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 4:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                say = 6;
                if (func_00822EC0(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    memcpy(obj->unk10B8, (u8 *)obj->modeInfo + 0x18, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 5:
            if (obj->unk1081 == 2) {
                break;
            }
            if (!(obj->unkBA0 & 8)) {
                say = 7;
            }
            obj->unk1084 = D_00838CC0[obj->unkB98];
            obj->unk1083 = 1;
            memcpy(obj->unk10B8, (u8 *)obj->modeInfo + 0x10, 8);
            obj->unk1086 = 90;
            break;
        case 8:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->unkBA0 & 8)) {
                    say = 8;
                }
                if (func_00822EC0(obj, me, 1) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    memcpy(obj->unk10B8, (u8 *)obj->modeInfo + 0x20, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 0:
            break;
        case 3:
            break;
        case 6:
            break;
        case 7:
            break;
        case 11:
            break;
        }
    }
    if (obj->unk1084 == 0) {
        memset(obj->unk10B8, 0, 8);
    }
    n = 0;
    i = 0;
    near = 0xFF;
    while (D_003840E0[obj->kind][i] != 0xFF) {
        n++;
        i++;
    }
    best = 3;
    obj->unk107F = obj->unk107E;
    obj->unk107E = n;
    for (j = 0; j < n; j++) {
        id = D_003840E0[obj->kind][j];
        t = &D_003FFCA0[id];
        r = &D_00385490[obj->kind][t->index];
        cls = D_00839AB0[t->kind];
        dist = r->dist;
        if (*(u8 *)&r->hidden == 0 && *(u8 *)&r->unk7 == 0 && !(t->unkC94 & 0x200)) {
            d = D_00838D60[cls];
            for (k = 0; k < 3; k++) {
                if (dist < d[k] * 100) {
                    if (k < best) {
                        prio = d[3];
                        best = k;
                        near = (u8)id;
                    } else if (best == k && prio < d[3]) {
                        best = k;
                        near = (u8)id;
                        prio = d[3];
                    }
                    break;
                }
            }
        }
    }
    obj->unk106D = obj->unk106C;
    obj->unk106E = near;
    obj->unk106C = best;
    memset(obj->unk10C8, 0, 8);
    for (i = 0; i < 8; i++) {
        obj->unk10C8[i] += obj->unk10B0[i];
        obj->unk10C8[i] += obj->unk10B8[i];
        obj->unk10C8[i] += obj->unk10C0[i];
    }
    obj->unk10C8[3] += D_0023B900[obj->unk106C];
    if (obj->unk109C != -1) {
        if ((u8)Char_FindItemSlot(obj, *(u16 *)&obj->unk10A0) == 0) {
            obj->unk109C = -1;
        } else {
            obj->unk10C8[obj->unk109C] = 0xFF;
        }
    }
    if (me->unk54F == 0x15 && me->act[2] == 10 && me->unk1E2 == obj->unk1E2) {
        if (obj->unk1081 == 0 && other->unkFF4 != 11 && obj->unk1080 == 0) {
            obj->unk1080 = 1;
        }
    } else {
        obj->unk1080 = 0;
    }
    if (obj->unk1072 != 0) {
        obj->unk1072--;
    } else {
        obj->unk1072 = 60;
        say = 9;
    }
    if (obj->unkBA4 & 0x200000) {
        say = 0;
    }
    if (obj->unkBA4 & 0x400000) {
        say = 1;
    }
    if (say != -1) {
        queue_single_actor_reaction_from_policy(obj, say);
    }
    if (obj->unk109A != 0) {
        obj->unk109A--;
        if (obj->unk109A == 0) {
            obj->unk1098 = obj->unk1099;
            obj->unk1099 = 0;
        }
    }
    if (obj->unk1084 != 0) {
        obj->unk1084--;
    } else {
        obj->unk1083 = 0;
    }
    if (obj->unk1086 != 0) {
        obj->unk1086--;
    }
    if (obj->unk1088 != 0) {
        obj->unk1088--;
    }
    if (obj->unk108A != 0) {
        obj->unk108A--;
    }
    if (obj->unk1070 != 0) {
        obj->unk1070--;
    }
    if (obj->unk107C != obj->unk1E2) {
        obj->unk107C = 0xFFFF;
    }
    if (obj->unk1060 != 0) {
        obj->unk1060--;
    }
}
#endif

/* A partner's AI from the start (players that are partners only). */
void reset_single_actor_ai_session_state_candidate(DrawObjFull *obj) {
    D_008534C0[0] = 0;
    if (obj->isNpc != 0) {
        register_unique_room_entity_kind_and_id_in_first_free_slot(0, obj->kind);
        publish_single_actor_control_byte(obj, 0);
        obj->unk105B = 0xFF;
        obj->unk1064 = 0;
        obj->unkFF1 = 0;
        obj->unk1098 = 0;
        obj->unk1099 = 0;
        obj->unk109A = 0;
        obj->unk107C = 0xFFFF;
        obj->unk1083 = 0;
        obj->unk1072 = 0x3C;
        obj->unk1034 = 0;
        obj->unk109C = -1;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
        select_single_actor_weight_profile_candidate(obj, 0);
    }
}

/* Its mode (one of 0x14). */
void select_single_actor_weight_profile_candidate(DrawObjFull *obj, s32 mode) {
    PartnerMode *m;

    if (mode < 0x14) {
        obj->mode = mode;
        obj->modeInfo = m = &D_00838860[mode];
        memcpy(obj->unk10B0, m, 8);
        memset(obj->unk10B8, 0, 8);
        memset(obj->unk10C0, 0, 8);
    }
}

/* Sets the partner's goal to v and clears its thinking-step state and timers; the old goal is kept in unkFF6 when v is 0. */
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->unkFFC[i] = 0;
        obj->unk1000[i] = 0;
    }
    if (v != 0) {
        obj->unk1074 = 0;
    } else {
        obj->unk1074 = 1;
        obj->unkFF6 = obj->unkFF4;
    }
    obj->unkFF4 = v;
}

void set_single_actor_action_and_clear_substates(DrawObjFull *obj, u16 v) {
    obj->unkFFA = obj->unkFF8;
    obj->unkFF8 = v;
    clear_single_actor_action_substates(obj, v);
}

void clear_single_actor_action_substates(DrawObjFull *obj, u16 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->unk1008[i] = 0;
    }
    obj->unk103A = 0;
}

/* Whether the partner is busy (in an action outside the free ones, held, or 0xBA0 & 0x200). */
s32 test_single_actor_busy_state(DrawObjFull *obj) {
    switch (obj->unk54F) {
    case 0:
    case 1:
    case 2:
    case 3:
#ifndef VERSION_F2  /* File 2: action 4 is busy, and the status bit is 0x400 */
    case 4:
#endif
    case 5:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x3B:
        break;
    default:
        return 1;
    }
    if (obj->unkBA4 & 0x4030000) {
        return 1;
    }
#ifdef VERSION_F2
    return (obj->unkBA0 & 0x400) != 0;
#else
    return (obj->unkBA0 & 0x200) != 0;
#endif
}

void publish_single_actor_control_byte(DrawObjFull *obj, s8 v) {
    u8 b[4];

    b[0] = v;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    enqueue_four_byte_entity_payload_for_matching_registry_owner(0, obj->kind, b, -1);
}

/* Empty. */
void single_actor_goal_support_no_op(void) {
}

/* 1 while the other character is in one of the listed actions or states (unk54F, status bits). */
s32 test_other_single_actor_busy_state(s32 unused, DrawObjFull *other) {
    switch (other->unk54F) {
    case 0x6:
    case 0x7:
    case 0xA:
    case 0xB:
#ifndef VERSION_F2
    case 0xC:
#endif
    case 0xD:
    case 0x10:
    case 0x1A:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
#ifndef VERSION_F2
    case 0x2A:
#endif
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
#ifdef VERSION_F2
    case 0x33:
#endif
    case 0x39:
    case 0x3A:
#ifdef VERSION_F2
    case 0x40:
    case 0x44:
    case 0x45:
    case 0x46:
#endif
        return 1;
    }
    if (other->unkBA4 & 0x4030000) {
        return 1;
    }
#ifdef VERSION_F2
    return (other->unkBA0 & 0x400) != 0;
#else
    return (other->unkBA0 & 0x200) != 0;
#endif
}

/* Thinking step: back to step 0. */
s32 single_actor_goal_six_reset_adapter(DrawObjFull *obj) {
    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    return 0;
}

/* Not done. */
s32 single_actor_goal_zero_returns_zero(void) {
    return 0;
}

/* 1 in actions above 5, with flags 0x30000 or status 0x200. */
s32 single_actor_dynamic_state_busy(DrawObjFull *obj) {
    switch (obj->unk54F) {
    case 0:
    case 1:
    case 2:
    case 3:
#ifndef VERSION_F2
    case 4:
#endif
    case 5:
        break;
    default:
        return 1;
    }
    if (obj->unkBA4 & 0x30000) {
        return 1;
    }
#ifdef VERSION_F2
    return (obj->unkBA0 & 0x400) != 0;
#else
    return (obj->unkBA0 & 0x200) != 0;
#endif
}
