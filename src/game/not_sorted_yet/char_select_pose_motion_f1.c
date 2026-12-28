// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > not sorted yet > char_select_pose_motion_f1.c */
/* Selects a character's primary aim/stance motion and blended secondary channel pair from weapon group and pitch. */

#include "common.h"
#include "object.h"
#include "item.h"

u16 random_number(s32 n);
void Char_StartMotion(void *o, s32 id, f32 a, f32 b);
void *Char_GetMotionSet(void *o, s8 set);
void initialize_actor_animation_channel_in_selected_node_bank_candidate(f32 z, void *o, void *set, s32 frame, s32 layer, s32 d);
void blend_actor_primary_and_secondary_channel_nodes_candidate(void *o, u16 layer, f32 w, f32 inv);

typedef struct {
    u8 setByte;
    u8 unk1;
    u16 unk2;
    u16 frame1;
    u16 frame0;
} MotRefRaw;

typedef struct {
    u8 pad0[5];
    u8 group;
    u8 pad6[0x44 - 6];
} WeaponGroupRec;

typedef struct {
    u8 pad0[0x1E4];
    MotionTrack motionTracks[12];
    MotionTrack motionTracks2[12];
    Vec3 rootMove;
    u8 unk4F0[12];
    Vec3 rootMoveCopy;
    u8 unk508[0x524 - 0x508];
    s8 layerCount;
#ifdef VERSION_F1_PAL
    u8 pad525[0xBB0 - 0x525];
#else
    u8 pad525[0xB98 - 0x525];
#endif
    u8 character;
    u8 padB99[2];
    u8 condition;
    u8 padB9C[4];
    s32 status;
    u8 padBA4[0xBC8 - 0xBA4];
    s16 aimPitch;
#ifdef VERSION_F1_PAL
    u8 padBCA[0xCA8 - 0xBCA - 8];
#else
    u8 padBCA[0xCA8 - 0xBCA];
#endif
    u16 weaponKind;
    u8 padCAA[0xCD4 - 0xCAA];
    s16 aimPitchAdd;
} CharPoseView;

extern WeaponGroupRec gWeapons[];
extern s16 D_006F1962[];
extern u16 D_006F2250[][4];
extern MotRefRaw D_006F2780[];

/* Each weapon selects a hold style. The first eight columns cover raising,
   aiming at three heights, lowering and firing at three heights. The next
   two are turns. The last six include follow-up shots and item use. */
s16 D_006F17B0[13][16] = {
    /*  0 */ { 0x3085, 0x3003, 0x3087, 0x3005, 0x3086, 0x3088, 0x3088, 0x308A,
                0x2003, 0x2003, 0, 0, 0, 0, 0, 0x302D },
    /*  1 */ { 0x3001, 0x3003, 0x3004, 0x3005, 0x3002, 0x3006, 0x3007, 0x3008,
                0x2003, 0x2003, 0, 0, 0, 0, 0, 0x302D },
    /*  2 */ { 0x300E, 0x3010, 0x3011, 0x3012, 0x300F, 0x3013, 0x3014, 0x3015,
                0x3016, 0x3017, 0, 0, 0, 0x3018, 0, 0 },
    /*  3 */ { 0x3019, 0x301B, 0x301C, 0x301D, 0x301A, 0x301E, 0x301F, 0x3020,
                0x3021, 0x3022, 0, 0, 0, 0, 0, 0 },
    /*  4 */ { 0x3023, 0x3025, 0x3026, 0x3027, 0x3024, 0x3028, 0x3029, 0x302A,
                0x302B, 0x302C, 0, 0, 0, 0, 0, 0x302D },
    /*  5 */ { 0x3031, 0x3033, 0x3034, 0x3035, 0x3032, 0x3036, 0x3037, 0x3038,
                0x3039, 0x303A, 0, 0, 0, 0, 0, 0x303B },
    /*  6 */ { 0x303F, 0x3041, 0x3042, 0x3043, 0x3040, 0x3044, 0x3045, 0x3046,
                0x2003, 0x2003, 0x3049, 0x304A, 0x304B, 0, 0, 0 },
    /*  7 */ { 0x300E, 0x3010, 0x3011, 0x3012, 0x300F, 0x304D, 0x304E, 0x304F,
                0x3016, 0x3017, 0, 0, 0, 0x3018, 0, 0 },
    /*  8 */ { 0x3050, 0x3052, 0x3053, 0x3054, 0x3051, 0x3055, 0x3056, 0x3057,
                0x3058, 0x3059, 0, 0, 0, 0x305A, 0, 0 },
    /*  9 */ { 0x3061, 0x3063, 0x3064, 0x3065, 0x3062, 0x3066, 0x3067, 0x3068,
                0x3069, 0x306A, 0, 0, 0, 0x306B, 0, 0 },
    /* 10 */ { 0x3072, 0x3074, 0x3074, 0x3074, 0x3073, 0x3075, 0x3075, 0x3075,
                0x3076, 0x3077, 0, 0, 0, 0x3078, 0x3079, 0x307A },
    /* 11 */ { 0x307B, 0x307D, 0x307E, 0x307F, 0x307C, 0x3080, 0x3081, 0x3082,
                0x3083, 0x3084, 0, 0, 0, 0, 0, 0 },
    /* 12 */ { 0x308B, 0x308D, 0x308D, 0x308D, 0x308C, 0x308E, 0x308E, 0x308E,
                0x308D, 0x308D, 0, 0, 0, 0, 0, 0 },
};

s16 D_006F1950[24] = {
    12373, 12374, 12375, 12379, 12380, 12381, 12382, 12383, 12384, 12390, 12391, 12392, 12396, 12397, 12398, 12399,
    12400, 12401, 0, 0, 0, 0, 0, 0,
};

void select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(CharPoseView *o, u8 mode) {
    u16 grp;
    u16 idx;
    u8 col;
    s32 rnd;
    u8 neg;
    MotionTrack *tr;
    u16 i;
    u16 m;
    MotRefRaw *mr;
    s8 setNo;
    void *set;
    s16 frame1;
    s16 frame0;

    col = o->condition;
    rnd = random_number(1) % 3;
    if (o->status & 0x18) {
        col = 3;
    }
    if (o->status & 0xA0) {
        col = 0;
    }
    grp = gWeapons[o->weaponKind].group;
    switch (mode) {
    case 0:
        Char_StartMotion(o, D_006F17B0[grp][2], 0.0f, 0.0f);
        break;
    case 1:
        switch (grp) {
        case 8:
            Char_StartMotion(o, D_006F1950[rnd * 3 + 1], 0.0f, 0.0f);
            break;
        case 9:
            Char_StartMotion(o, D_006F1962[rnd * 3 + 1], 0.0f, 0.0f);
            break;
        default:
            Char_StartMotion(o, D_006F17B0[grp][6], 0.0f, 0.0f);
            break;
        }
        break;
    }
    neg = 0;
    for (i = 0; i < (u8)o->layerCount; i++) {
        tr = &o->motionTracks[i];
        o->rootMoveCopy = o->rootMove;
        tr->event |= 8;
        *(s16 *)tr->unk18 = 2;
        *(f32 *)tr->unk10 = 0.0f;
        tr->weight = (f32)(o->aimPitchAdd + o->aimPitch) / 8192.0f;
        if (tr->weight < 0.0f) {
            tr->weight *= -1.0f;
            neg = 1;
        }
        tr->weight = 1.0f - (tr->weight > 1.0f ? 1.0f : tr->weight);
    }
    switch (mode) {
    case 0:
        idx = D_006F17B0[grp][neg ? 3 : 1];
        break;
    case 1:
        switch (grp) {
        case 8:
            idx = D_006F1950[rnd * 3 + (neg ? 2 : 0)];
            break;
        case 9:
            idx = D_006F1962[rnd * 3 + (neg ? 2 : 0)];
            break;
        default:
            idx = D_006F17B0[grp][neg ? 7 : 5];
            break;
        }
        break;
    }
    m = D_006F2250[idx & 0xFFF][col];
    mr = &D_006F2780[m];
    setNo = (mr->setByte & 0xF0) >> 4;
    if (setNo == 15) {
        mr = &D_006F2780[mr->frame0 + o->character];
        setNo = (mr->setByte & 0xF0) >> 4;
    }
    frame1 = mr->frame1 & 0xFFF;
    frame0 = mr->frame0 & 0xFFF;
    set = Char_GetMotionSet(o, setNo);
    initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, frame1, 1, 1);
    initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, frame0, 0, 1);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 1, o->motionTracks[1].weight, 1.0f - o->motionTracks[1].weight);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, o->motionTracks[0].weight, 1.0f - o->motionTracks[0].weight);
}
