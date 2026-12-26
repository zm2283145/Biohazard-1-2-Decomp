#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > enums > weapon_kind.h */
/* Made by tools/enums.py from config/enums/weapon_kind.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_WEAPON_KIND_H
#define ENUMS_WEAPON_KIND_H

/* Which weapon: ItemInfo.unkF, what Char_GetHeldWeaponKind returns for the item in hand, and the row of gWeapons.
   It is not the item id (the handgun is item 0 and weapon kind 1). What proves a number: the scenarios' item tables
   of both games give an item the same kind wherever they give it one. A kind no item has is not named. */
enum WeaponKind {
    WEAPON_KIND_HANDGUN = 1, /* item tables of both games */
    WEAPON_KIND_HANDGUN_SG = 2, /* item tables of both games */
    WEAPON_KIND_HANDGUN_GL = 3, /* item tables of both games */
    WEAPON_KIND_MAGNUM_HANDGUN = 4, /* item tables of both games */
    WEAPON_KIND_MAGNUM_REVOLVER = 5, /* item tables of both games */
    WEAPON_KIND_HANDGUN_HP = 6, /* item tables of both games */
    WEAPON_KIND_KEVIN_45 = 7, /* item tables of both games */
    WEAPON_KIND_REVOLVER = 8, /* item tables of both games */
    WEAPON_KIND_BURST_HANDGUN = 9, /* item tables of both games */
    WEAPON_KIND_SUBMACHINE_GUN = 11, /* item tables of both games */
    WEAPON_KIND_SHOTGUN = 12, /* item tables of both games */
    WEAPON_KIND_SHOTGUN_E = 13, /* item tables of both games */
    WEAPON_KIND_HUNTING_RIFLE = 14, /* item tables of both games */
    WEAPON_KIND_ASSAULT_RIFLE = 15, /* item tables of both games */
    WEAPON_KIND_ROCKET_LAUNCHER = 20, /* item tables of both games */
    WEAPON_KIND_GRENADE_LAUNCHER_BURST = 22, /* item tables of both games */
    WEAPON_KIND_GRENADE_LAUNCHER_FLAME = 23, /* item tables of both games */
    WEAPON_KIND_GRENADE_LAUNCHER_ACID = 24, /* item tables of both games */
    WEAPON_KIND_GRENADE_LAUNCHER_GAS = 26, /* item tables of both games */
    WEAPON_KIND_PESTICIDE_SPRAY = 27, /* item tables of both games */
    WEAPON_KIND_FLAME_SPRAY = 28, /* item tables of both games; the lighter too, in some File 2 scenarios */
    WEAPON_KIND_FIREBOMB = 29, /* item tables of both games */
    WEAPON_KIND_NAIL_GUN = 30, /* item tables of both games */
    WEAPON_KIND_SURVIVAL_KNIFE = 31, /* item tables of both games */
    WEAPON_KIND_FOLDING_KNIFE = 32, /* item tables of both games; David's knife too */
    WEAPON_KIND_KITCHEN_KNIFE = 33, /* item tables of both games */
    WEAPON_KIND_IRON_PIPE = 34, /* item tables of both games */
    WEAPON_KIND_BENT_IRON_PIPE = 35, /* item tables of both games */
    WEAPON_KIND_BROKEN_IRON_PIPE = 36, /* item tables of both games */
    WEAPON_KIND_LONG_POLE = 37, /* item tables of both games */
    WEAPON_KIND_SQUARE_TIMBER = 38, /* item tables of both games */
    WEAPON_KIND_AXE = 40, /* item tables of both games */
    WEAPON_KIND_DECK_BRUSH = 41, /* item tables of both games */
    WEAPON_KIND_WOODEN_STICK = 42, /* item tables of both games */
    WEAPON_KIND_STICK_STUB = 43, /* item tables of both games */
    WEAPON_KIND_SPEAR = 44, /* item tables of both games */
    WEAPON_KIND_WRENCH = 50, /* item tables of both games */
    WEAPON_KIND_MARK_HANDGUN = 51, /* item tables of both games */
    WEAPON_KIND_FIRST_AID_SPRAY = 52, /* item tables of both games */
    WEAPON_KIND_HAMMER = 53, /* item tables of both games */
    WEAPON_KIND_CRUTCH = 54, /* item tables of both games */
    WEAPON_KIND_STUN_ROD = 55, /* item tables of both games */
    WEAPON_KIND_CONCRETE_PIECE = 56, /* item tables of both games */
    WEAPON_KIND_BOTTLE_SOLVENT = 59, /* item tables of both games */
    WEAPON_KIND_BOTTLE_YELLOW = 60, /* item tables of both games */
    WEAPON_KIND_BOTTLE_GREY = 61, /* item tables of both games */
    WEAPON_KIND_BROKEN_CRUTCH = 62, /* item tables of both games */
    WEAPON_KIND_AMPOULE_SHOOTER = 63, /* item tables of both games */
    WEAPON_KIND_STUN_GUN = 64, /* item tables of both games */
    WEAPON_KIND_CAPSULE_SHOOTER_BLUE = 65, /* item tables of both games */
    WEAPON_KIND_CAPSULE_SHOOTER_RED = 66, /* item tables of both games */
    WEAPON_KIND_CAPSULE_SHOOTER_GREEN = 67, /* item tables of both games */
    WEAPON_KIND_CAPSULE_SHOOTER_WHITE = 68, /* item tables of both games */
    WEAPON_KIND_DETONATOR_SWITCH = 69, /* item tables of both games */
    WEAPON_KIND_MINE_DETECTOR = 70 /* item tables of both games */
};

#endif
#endif
