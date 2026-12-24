/* BOTH GAMES | include > enums > item_id.h */
/* Made by tools/enums.py from config/enums/item_id.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ITEM_ID_H
#define ENUMS_ITEM_ID_H

/* Which number is which item: the number in ItemSlot.itemId and ItemInfo.id, and what ItemSlot_New and
   Char_FindItemSlot take. Both games use the same ids. What proves a name: the game's own item label file gives
   each id a label (File 1: itmsg.dat in ROMDATA.AFS; File 2: the last part of pit_comn.dat), and each scenario's
   item table (item%03d.dat) uses the same ids. Ids from 10000 up are one scenario's own things and have no name
   here. */
enum ItemId {
    ITEM_HANDGUN = 0x0, /* label files and item tables; group: Guns and sprays */
    /* label files and item tables; group: Guns and sprays; SG, GL and HP: the letters the labels give the models */
    ITEM_HANDGUN_SG = 0x1,
    ITEM_HANDGUN_GL = 0x2, /* label files and item tables; group: Guns and sprays */
    ITEM_MAGNUM_HANDGUN = 0x3, /* label files and item tables; group: Guns and sprays */
    ITEM_MAGNUM_REVOLVER = 0x4, /* label files and item tables; group: Guns and sprays */
    ITEM_HANDGUN_HP = 0x5, /* label files and item tables; group: Guns and sprays */
    ITEM_HIGH_POWER_REVOLVER = 0x6, /* label files and item tables; group: Guns and sprays; not placed */
    ITEM_REVOLVER = 0x7, /* label files and item tables; group: Guns and sprays */
    ITEM_BURST_HANDGUN = 0x8, /* label files and item tables; group: Guns and sprays */
    ITEM_SUBMACHINE_GUN = 0xA, /* label files and item tables; group: Guns and sprays */
    ITEM_SHOTGUN = 0xB, /* label files and item tables; group: Guns and sprays */
    ITEM_SHOTGUN_E = 0xC, /* label files and item tables; group: Guns and sprays; File 2 label only */
    ITEM_HUNTING_RIFLE = 0xD, /* label files and item tables; group: Guns and sprays */
    ITEM_ASSAULT_RIFLE = 0xE, /* label files and item tables; group: Guns and sprays */
    /* label files and item tables; group: Guns and sprays; File 2 label only; takes recovery medicine */
    ITEM_CAPSULE_SHOOTER_BLUE = 0xF,
    /* label files and item tables; group: Guns and sprays; File 2 label only; takes hemostat */
    ITEM_CAPSULE_SHOOTER_RED = 0x10,
    /* label files and item tables; group: Guns and sprays; File 2 label only; takes antidote */
    ITEM_CAPSULE_SHOOTER_GREEN = 0x11,
    /* label files and item tables; group: Guns and sprays; File 2 label only; takes antivirus */
    ITEM_CAPSULE_SHOOTER_WHITE = 0x12,
    ITEM_ROCKET_LAUNCHER = 0x14, /* label files and item tables; group: Guns and sprays */
    /* label files and item tables; group: Guns and sprays; 0x17 to 0x1B: the inventory code turns each into its
       round, */
    ITEM_GRENADE_LAUNCHER_BURST = 0x17,
    /* label files and item tables; group: Guns and sprays; 0x101 to 0x105 (below) */
    ITEM_GRENADE_LAUNCHER_FLAME = 0x18,
    ITEM_GRENADE_LAUNCHER_ACID = 0x19, /* label files and item tables; group: Guns and sprays */
    /* label files and item tables; group: Guns and sprays; File 1 label only; not placed */
    ITEM_GRENADE_LAUNCHER_EXTINGUISHER = 0x1A,
    ITEM_GRENADE_LAUNCHER_GAS = 0x1B, /* label files and item tables; group: Guns and sprays; File 1 label only */
    /* label files and item tables; group: Guns and sprays; 0x1C and 0x1D: David's recipes make the flame spray from
       the */
    ITEM_PESTICIDE_SPRAY = 0x1C,
    /* label files and item tables; group: Guns and sprays; pesticide spray and keep its count */
    ITEM_FLAME_SPRAY = 0x1D,
    /* label files and item tables; group: Guns and sprays; File 2 label only; recharged with a battery */
    ITEM_STUN_GUN = 0x1E,
    ITEM_NAIL_GUN = 0x1F, /* label files and item tables; group: Guns and sprays */
    ITEM_AMPOULE_SHOOTER = 0x20, /* label files and item tables; group: Guns and sprays; takes Daylight */
    /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_SURVIVAL_KNIFE = 0x64,
    /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_FOLDING_KNIFE = 0x65,
    /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_KITCHEN_KNIFE = 0x66,
    ITEM_IRON_PIPE = 0x67, /* label files and item tables; group: Close-range weapons and things to swing or throw */
    /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_BENT_IRON_PIPE = 0x68,
    /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_BROKEN_IRON_PIPE = 0x69,
    ITEM_LONG_POLE = 0x6A, /* label files and item tables; group: Close-range weapons and things to swing or throw */
    /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_SQUARE_TIMBER = 0x6B,
    ITEM_AXE = 0x6D, /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_DECK_BRUSH = 0x6E, /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_WOODEN_STICK = 0x6F, /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_STICK_STUB = 0x70, /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_SPEAR = 0x71, /* label files and item tables; group: Close-range weapons and things to swing or throw */
    /* label files and item tables; group: Close-range weapons and things to swing or throw; a lighter and a
       newspaper bottle make it */
    ITEM_FIREBOMB = 0x72,
    ITEM_HAMMER = 0x73, /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_CRUTCH = 0x74, /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_STUN_ROD = 0x75, /* label files and item tables; group: Close-range weapons and things to swing or throw */
    /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_CONCRETE_PIECE = 0x76,
    /* label files and item tables; group: Close-range weapons and things to swing or throw */
    ITEM_BROKEN_CRUTCH = 0x77,
    ITEM_EMPTY_BOTTLE = 0x9B, /* label files and item tables; group: Bottles and the time bomb; File 2 label only */
    ITEM_BOTTLE_RED = 0x9C, /* label files and item tables; group: Bottles and the time bomb; not placed */
    ITEM_BOTTLE_YELLOW = 0x9E, /* label files and item tables; group: Bottles and the time bomb */
    ITEM_BOTTLE_GREY = 0x9F, /* label files and item tables; group: Bottles and the time bomb */
    ITEM_TIME_BOMB = 0xA0, /* label files and item tables; group: Bottles and the time bomb; File 2 label only */
    ITEM_HANDGUN_MAGAZINE = 0xC8, /* label files and item tables; group: Magazines and speed loaders */
    ITEM_HANDGUN_SG_MAGAZINE = 0xC9, /* label files and item tables; group: Magazines and speed loaders */
    ITEM_HANDGUN_GL_MAGAZINE = 0xCA, /* label files and item tables; group: Magazines and speed loaders */
    ITEM_MAGNUM_HANDGUN_MAGAZINE = 0xCB, /* label files and item tables; group: Magazines and speed loaders */
    ITEM_MAGNUM_REVOLVER_LOADER = 0xCC, /* label files and item tables; group: Magazines and speed loaders */
    ITEM_REVOLVER_LOADER = 0xCD, /* label files and item tables; group: Magazines and speed loaders */
    ITEM_SUBMACHINE_GUN_MAGAZINE = 0xCE, /* label files and item tables; group: Magazines and speed loaders */
    ITEM_ASSAULT_RIFLE_MAGAZINE = 0xCF, /* label files and item tables; group: Magazines and speed loaders */
    /* label files and item tables; group: Magazines and speed loaders; File 1 label only; not placed. FP: the
       label's model letters */
    ITEM_SUBMACHINE_GUN_FP_MAGAZINE = 0xD0,
    ITEM_BURST_HANDGUN_MAGAZINE = 0xD1, /* label files and item tables; group: Magazines and speed loaders */
    ITEM_45_AUTO_MAGAZINE = 0xD2, /* label files and item tables; group: Magazines and speed loaders; for Kevin's .45 */
    ITEM_HANDGUN_HP_MAGAZINE = 0xD3, /* label files and item tables; group: Magazines and speed loaders */
    ITEM_HANDGUN_ROUNDS = 0xFA, /* label files and item tables; group: Ammunition */
    ITEM_MAGNUM_HANDGUN_ROUNDS = 0xFB, /* label files and item tables; group: Ammunition */
    ITEM_MAGNUM_REVOLVER_ROUNDS = 0xFC, /* label files and item tables; group: Ammunition */
    ITEM_REVOLVER_ROUNDS = 0xFD, /* label files and item tables; group: Ammunition */
    ITEM_SHOTGUN_SHELLS = 0xFE, /* label files and item tables; group: Ammunition */
    ITEM_RIFLE_ROUNDS = 0xFF, /* label files and item tables; group: Ammunition; for the hunting rifle */
    ITEM_ROCKET_ROUNDS = 0x100, /* label files and item tables; group: Ammunition; not placed */
    ITEM_GRENADE_BURST = 0x101, /* label files and item tables; group: Ammunition */
    ITEM_GRENADE_FLAME = 0x102, /* label files and item tables; group: Ammunition */
    ITEM_GRENADE_ACID = 0x103, /* label files and item tables; group: Ammunition */
    /* label files and item tables; group: Ammunition; File 1 label only; not placed */
    ITEM_GRENADE_EXTINGUISHER = 0x104,
    ITEM_GRENADE_GAS = 0x105, /* label files and item tables; group: Ammunition; File 1 label only */
    ITEM_45_AUTO_ROUNDS = 0x106, /* label files and item tables; group: Ammunition */
    ITEM_HIGH_POWER_REVOLVER_ROUNDS = 0x107, /* label files and item tables; group: Ammunition; not placed */
    ITEM_GREEN_HERB = 0x12C, /* label files and item tables; group: Herbs and medicine */
    ITEM_BLUE_HERB = 0x12D, /* label files and item tables; group: Herbs and medicine */
    ITEM_RED_HERB = 0x12E, /* label files and item tables; group: Herbs and medicine */
    ITEM_MIXED_HERB_GG = 0x12F, /* label files and item tables; group: Herbs and medicine */
    ITEM_MIXED_HERB_GGG = 0x130, /* label files and item tables; group: Herbs and medicine */
    ITEM_MIXED_HERB_GR = 0x131, /* label files and item tables; group: Herbs and medicine */
    ITEM_MIXED_HERB_GB = 0x132, /* label files and item tables; group: Herbs and medicine */
    ITEM_MIXED_HERB_GGB = 0x133, /* label files and item tables; group: Herbs and medicine */
    ITEM_MIXED_HERB_GRB = 0x134, /* label files and item tables; group: Herbs and medicine */
    ITEM_FIRST_AID_SPRAY = 0x135, /* label files and item tables; group: Herbs and medicine */
    ITEM_RECOVERY_MEDICINE = 0x136, /* label files and item tables; group: Herbs and medicine */
    ITEM_HEMOSTAT = 0x137, /* label files and item tables; group: Herbs and medicine; stops bleeding */
    ITEM_DAYLIGHT = 0x138, /* label files and item tables; group: Herbs and medicine */
    ITEM_MIXED_HERB_BR = 0x139, /* label files and item tables; group: Herbs and medicine */
    ITEM_ANTIDOTE = 0x13A, /* label files and item tables; group: Herbs and medicine */
    /* label files and item tables; group: Herbs and medicine; File 1 label only, as is 0x13D */
    ITEM_RECOVERY_MEDICINE_LARGE = 0x13B,
    ITEM_ANTIVIRUS = 0x13C, /* label files and item tables; group: Herbs and medicine */
    ITEM_ANTIVIRUS_LARGE = 0x13D, /* label files and item tables; group: Herbs and medicine */
    ITEM_RECOVERY_BASE = 0x13E, /* label files and item tables; group: Herbs and medicine */
    ITEM_KEVIN_45 = 0x190, /* label files and item tables; group: The characters' own things */
    ITEM_MARK_HANDGUN = 0x191, /* label files and item tables; group: The characters' own things */
    ITEM_WALLET = 0x192, /* label files and item tables; group: The characters' own things; File 1 label only */
    ITEM_COIN = 0x193, /* label files and item tables; group: The characters' own things */
    ITEM_KEY_PICK = 0x194, /* label files and item tables; group: The characters' own things; File 1 label only */
    ITEM_MEDICAL_SET = 0x195, /* label files and item tables; group: The characters' own things */
    ITEM_TOOL_POUCH = 0x196, /* label files and item tables; group: The characters' own things */
    ITEM_DAVID_KNIFE = 0x197, /* label files and item tables; group: The characters' own things */
    ITEM_WRENCH = 0x198, /* label files and item tables; group: The characters' own things */
    ITEM_VINYL_TAPE = 0x199, /* label files and item tables; group: The characters' own things */
    ITEM_JUNK_PARTS = 0x19A, /* label files and item tables; group: The characters' own things */
    ITEM_PICKING_TOOL = 0x19B, /* label files and item tables; group: The characters' own things */
    ITEM_KNAPSACK = 0x19C, /* label files and item tables; group: The characters' own things */
    ITEM_HERB_CASE = 0x19D, /* label files and item tables; group: The characters' own things */
    ITEM_LOCKPICK_I = 0x19E, /* label files and item tables; group: The characters' own things */
    ITEM_LOCKPICK_S = 0x19F, /* label files and item tables; group: The characters' own things */
    ITEM_LOCKPICK_W = 0x1A0, /* label files and item tables; group: The characters' own things */
    ITEM_LOCKPICK_P = 0x1A1, /* label files and item tables; group: The characters' own things */
    /* label files and item tables; group: The characters' own things; File 2 label only, as are 0x1A3 and 0x1A4 */
    ITEM_TOURNIQUET = 0x1A2,
    ITEM_LUCKY_COIN = 0x1A3, /* label files and item tables; group: The characters' own things */
    ITEM_CHARM = 0x1A4, /* label files and item tables; group: The characters' own things */
    ITEM_LIGHTER = 0x1C2, /* label files and item tables; group: Lighter, bottles, broken guns and battery */
    ITEM_ALCOHOL_BOTTLE = 0x1C3, /* label files and item tables; group: Lighter, bottles, broken guns and battery */
    ITEM_NEWSPAPER_BOTTLE = 0x1C4, /* label files and item tables; group: Lighter, bottles, broken guns and battery */
    ITEM_BROKEN_HANDGUN = 0x1C5, /* label files and item tables; group: Lighter, bottles, broken guns and battery */
    ITEM_BROKEN_SHOTGUN = 0x1C6, /* label files and item tables; group: Lighter, bottles, broken guns and battery */
    ITEM_BATTERY = 0x1C7, /* label files and item tables; group: Lighter, bottles, broken guns and battery */
    /* label files and item tables; group: Lighter, bottles, broken guns and battery; File 1 label only */
    ITEM_BROKEN_HANDGUN_SG = 0x1C8,
#ifdef VERSION_F1
    /* File 1. label files and item tables; group: Guns and sprays; File 1's label file calls it a gun; no File 1
       scenario places it */
    ITEM_UNPLACED_GUN = 0x13,
    /* File 1. label files and item tables; group: Close-range weapons and things to swing or throw; File 1's label
       file calls it wood; no File 1 scenario places it */
    ITEM_UNPLACED_WOOD = 0x6C,
    /* File 1. label files and item tables; group: Bottles and the time bomb; File 1's label file calls it blue; no
       File 1 scenario places it */
    ITEM_UNPLACED_BLUE = 0x9D
#else
    /* File 2. label files and item tables; group: Guns and sprays; File 2's meaning: File 1's label differs (its
       own row) */
    ITEM_MINE_DETECTOR = 0x13,
    /* File 2. label files and item tables; group: Close-range weapons and things to swing or throw; File 2's
       meaning: File 1's label differs (its own row) */
    ITEM_DETONATOR_SWITCH = 0x6C,
    /* File 2. label files and item tables; group: Bottles and the time bomb; File 2's meaning: File 1's label
       differs (its own row) */
    ITEM_BOTTLE_SOLVENT = 0x9D
#endif
};

#endif
