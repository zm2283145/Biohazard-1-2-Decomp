// cc: mwcps2-3.0b52-030722 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > targeting > hit_effect_f2.c */
/* Select the effect for a hit and place it at the point of contact. */
/* FILE 2 ONLY | game > enemies > targeting > hit_effect_f2.c */
#include "common.h"
#include "enemy_hit.h"
#include "enemy_types.h"
#include "vu0.h"

/* Face back along the hit direction in the horizontal plane. Some enemies
   change the effect according to what hit them and how they reacted.
   File 2 only. */
void Enemy_ShowHitEffect(Thing *t, u8 enemyType) {
    f32 up[4];
    f32 dir[3];
    Mat44 m;
    s32 effect;

    dir[0] = -1.0f * t->hitDir[0];
    dir[1] = -1.0f * t->hitDir[1];
    dir[2] = -1.0f * t->hitDir[2];
    flmatInit(&m);
    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;
    /* match: the cast keeps the compiler from saving the address of dir[1] across flmatInit. */
    ((f32 *)dir)[1] = 0.0f;
    Mat_MakeBasisZAxisZY(&m, dir, up);

    effect = t->hitKind;
    if (effect == 9 && t->kind != ENEMY_ZOMBIE)
        effect = 3;

    switch (t->kind) {
    case ENEMY_ZOMBIE:
        if (effect == 9)
            effect = 7;
        else if (effect == 3 && t->hitMotion == 0 && t->hitStrength == 2)
            effect = 7;
        break;
    case ENEMY_GIANT_SPIDER:
    case 0x12:
    case ENEMY_SCISSORTAIL:
        if (effect == 1 || effect == 3)
            effect = 8;
        break;
    case 0xC:
    case 0xD:
    case 0x23:
    case 0x33:
        if (effect != 6 && effect != 10 && effect != 13) {
            if (t->hitWeapon == 11 || t->hitWeapon == 15)
                effect = 14;
            else
                effect = 5;
        }
        break;
    case 0x21:
        if (t->hitWeapon == 12 || t->hitWeapon == 13 || t->hitWeapon == 14)
            effect = 12;
        break;
    case ENEMY_THANATOS:
        if (t->def && effect != 6) {
            if (t->hitMotion == 4)
                effect = 12;
            else
                effect = 11;
        }
        break;
    }
    dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate((s32)t, &m, t->hitPos, effect);
}
