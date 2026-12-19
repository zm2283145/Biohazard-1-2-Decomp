#ifndef ITEM_IDS_H
#define ITEM_IDS_H

/* Which number is which item, and which is which weapon. The names are ours, in plain English.

   An item id is the number in ItemSlot.unk6 and ItemInfo.id: what ItemSlot_New and Char_FindItemSlot take. Both
   games use the same ids.

   What proves a name: the game's own item label file gives a label to each id (File 1: itmsg.dat in ROMDATA.AFS;
   File 2: the last part of pit_comn.dat), read the way lookup_grouped_obfuscated_item_label_or_scenario_item_literal
   reads it. Each scenario's item table (item%03d.dat, which Item_LoadTypes copies to D_00716980) uses the same ids.
   Each block below says what else was checked. A number that is not listed has no name here. Ids from 10000 up are
   one scenario's own things (keys and the like) and are not named here.

   "File 1 label only" and "File 2 label only" say which game's label file has the id. "Not placed" means no scenario's
   item table lists it. */
enum ItemId {
    /* Guns and sprays. The item tables give most of them a weapon kind (below) and a full stack (not 0x6 or 0x1A).
       The reload combinations pair each gun that takes a magazine or rounds with its own (next blocks). */
    ITEM_HANDGUN = 0x0,
    ITEM_HANDGUN_SG = 0x1,                      /* SG, GL and HP: the letters the labels give the models */
    ITEM_HANDGUN_GL = 0x2,
    ITEM_MAGNUM_HANDGUN = 0x3,
    ITEM_MAGNUM_REVOLVER = 0x4,
    ITEM_HANDGUN_HP = 0x5,
    ITEM_HIGH_POWER_REVOLVER = 0x6,             /* not placed */
    ITEM_REVOLVER = 0x7,
    ITEM_BURST_HANDGUN = 0x8,
    ITEM_SUBMACHINE_GUN = 0xA,
    ITEM_SHOTGUN = 0xB,
    ITEM_SHOTGUN_E = 0xC,                       /* File 2 label only */
    ITEM_HUNTING_RIFLE = 0xD,
    ITEM_ASSAULT_RIFLE = 0xE,
    ITEM_CAPSULE_SHOOTER_BLUE = 0xF,            /* File 2 label only; takes recovery medicine */
    ITEM_CAPSULE_SHOOTER_RED = 0x10,            /* File 2 label only; takes hemostat */
    ITEM_CAPSULE_SHOOTER_GREEN = 0x11,          /* File 2 label only; takes antidote */
    ITEM_CAPSULE_SHOOTER_WHITE = 0x12,          /* File 2 label only; takes antivirus */
    ITEM_MINE_DETECTOR = 0x13,                  /* File 2's meaning; File 1 calls it a gun and never places it */
    ITEM_ROCKET_LAUNCHER = 0x14,
    ITEM_GRENADE_LAUNCHER_BURST = 0x17,         /* 0x17 to 0x1B: the inventory code turns each into its round, */
    ITEM_GRENADE_LAUNCHER_FLAME = 0x18,         /* 0x101 to 0x105 (below) */
    ITEM_GRENADE_LAUNCHER_ACID = 0x19,
    ITEM_GRENADE_LAUNCHER_EXTINGUISHER = 0x1A,  /* File 1 label only; not placed */
    ITEM_GRENADE_LAUNCHER_GAS = 0x1B,           /* File 1 label only */
    ITEM_PESTICIDE_SPRAY = 0x1C,                /* 0x1C and 0x1D: David's recipes make the flame spray from the */
    ITEM_FLAME_SPRAY = 0x1D,                    /* pesticide spray and keep its count */
    ITEM_STUN_GUN = 0x1E,                       /* File 2 label only; recharged with a battery */
    ITEM_NAIL_GUN = 0x1F,
    ITEM_AMPOULE_SHOOTER = 0x20,                /* takes Daylight */

    /* Close-range weapons and things to swing or throw. Their tables give each a weapon kind, and what a worn one
       turns into (pipe to bent pipe to broken pipe, pole to stick to stub). */
    ITEM_SURVIVAL_KNIFE = 0x64,
    ITEM_FOLDING_KNIFE = 0x65,
    ITEM_KITCHEN_KNIFE = 0x66,
    ITEM_IRON_PIPE = 0x67,
    ITEM_BENT_IRON_PIPE = 0x68,
    ITEM_BROKEN_IRON_PIPE = 0x69,
    ITEM_LONG_POLE = 0x6A,
    ITEM_SQUARE_TIMBER = 0x6B,
    ITEM_DETONATOR_SWITCH = 0x6C,               /* File 2's meaning; File 1 calls it wood, not placed there */
    ITEM_AXE = 0x6D,
    ITEM_DECK_BRUSH = 0x6E,
    ITEM_WOODEN_STICK = 0x6F,
    ITEM_STICK_STUB = 0x70,
    ITEM_SPEAR = 0x71,
    ITEM_FIREBOMB = 0x72,                       /* a lighter and a newspaper bottle make it */
    ITEM_HAMMER = 0x73,
    ITEM_CRUTCH = 0x74,
    ITEM_STUN_ROD = 0x75,
    ITEM_CONCRETE_PIECE = 0x76,
    ITEM_BROKEN_CRUTCH = 0x77,

    /* Bottles and the time bomb. */
    ITEM_EMPTY_BOTTLE = 0x9B,                   /* File 2 label only */
    ITEM_BOTTLE_RED = 0x9C,                     /* not placed */
    ITEM_BOTTLE_SOLVENT = 0x9D,                 /* File 2's meaning; File 1 calls it blue, not placed there */
    ITEM_BOTTLE_YELLOW = 0x9E,
    ITEM_BOTTLE_GREY = 0x9F,
    ITEM_TIME_BOMB = 0xA0,                      /* File 2 label only */

    /* Magazines and speed loaders. The item tables combine most with a gun and rounds (not 0xCF's rounds, and 0xD0 is
       in no table; 0x190 takes 0xD2, 0x191 takes 0xC8). */
    ITEM_HANDGUN_MAGAZINE = 0xC8,
    ITEM_HANDGUN_SG_MAGAZINE = 0xC9,
    ITEM_HANDGUN_GL_MAGAZINE = 0xCA,
    ITEM_MAGNUM_HANDGUN_MAGAZINE = 0xCB,
    ITEM_MAGNUM_REVOLVER_LOADER = 0xCC,
    ITEM_REVOLVER_LOADER = 0xCD,
    ITEM_SUBMACHINE_GUN_MAGAZINE = 0xCE,
    ITEM_ASSAULT_RIFLE_MAGAZINE = 0xCF,
    ITEM_SUBMACHINE_GUN_FP_MAGAZINE = 0xD0,     /* File 1 label only; not placed. FP: the label's model letters */
    ITEM_BURST_HANDGUN_MAGAZINE = 0xD1,
    ITEM_45_AUTO_MAGAZINE = 0xD2,               /* for Kevin's .45 */
    ITEM_HANDGUN_HP_MAGAZINE = 0xD3,

    /* Ammunition. The item tables' reload combinations tie most to a magazine or gun (0x104 and 0x107
       rest on the label alone). */
    ITEM_HANDGUN_ROUNDS = 0xFA,
    ITEM_MAGNUM_HANDGUN_ROUNDS = 0xFB,
    ITEM_MAGNUM_REVOLVER_ROUNDS = 0xFC,
    ITEM_REVOLVER_ROUNDS = 0xFD,
    ITEM_SHOTGUN_SHELLS = 0xFE,
    ITEM_RIFLE_ROUNDS = 0xFF,                   /* for the hunting rifle */
    ITEM_ROCKET_ROUNDS = 0x100,                 /* not placed */
    ITEM_GRENADE_BURST = 0x101,
    ITEM_GRENADE_FLAME = 0x102,
    ITEM_GRENADE_ACID = 0x103,
    ITEM_GRENADE_EXTINGUISHER = 0x104,          /* File 1 label only; not placed */
    ITEM_GRENADE_GAS = 0x105,                   /* File 1 label only */
    ITEM_45_AUTO_ROUNDS = 0x106,
    ITEM_HIGH_POWER_REVOLVER_ROUNDS = 0x107,    /* not placed */

    /* Herbs and medicine. The item tables' combinations prove each mix (G green, B blue, R red); File 2's partner
       code picks among these for a hurt, poisoned or bleeding player, and D_006D62B8 gives the health restored. */
    ITEM_GREEN_HERB = 0x12C,
    ITEM_BLUE_HERB = 0x12D,
    ITEM_RED_HERB = 0x12E,
    ITEM_MIXED_HERB_GG = 0x12F,
    ITEM_MIXED_HERB_GGG = 0x130,
    ITEM_MIXED_HERB_GR = 0x131,
    ITEM_MIXED_HERB_GB = 0x132,
    ITEM_MIXED_HERB_GGB = 0x133,
    ITEM_MIXED_HERB_GRB = 0x134,
    ITEM_FIRST_AID_SPRAY = 0x135,
    ITEM_RECOVERY_MEDICINE = 0x136,
    ITEM_HEMOSTAT = 0x137,                      /* stops bleeding */
    ITEM_DAYLIGHT = 0x138,
    ITEM_MIXED_HERB_BR = 0x139,
    ITEM_ANTIDOTE = 0x13A,
    ITEM_RECOVERY_MEDICINE_LARGE = 0x13B,       /* File 1 label only, as is 0x13D */
    ITEM_ANTIVIRUS = 0x13C,
    ITEM_ANTIVIRUS_LARGE = 0x13D,
    ITEM_RECOVERY_BASE = 0x13E,

    /* The characters' own things. Checked in code: only the medical set turns herbs into medicine
       (replace_target_content); David's recipes (Item_FindCombine) spend the tape's charges, and repairs spend junk
       parts (consume_type19a_quantity); the partner code arms David (CHARACTER_DAVID) with 0x197; with the
       tourniquet a hit does not start bleeding, and the lucky coin adds to a chance (File 2);
       Lockpick_RollProgress (door_flags.c) takes the four lockpicks as one group. The others rest on the label and the
       item tables. */
    ITEM_KEVIN_45 = 0x190,
    ITEM_MARK_HANDGUN = 0x191,
    ITEM_WALLET = 0x192,                        /* File 1 label only */
    ITEM_COIN = 0x193,
    ITEM_KEY_PICK = 0x194,                      /* File 1 label only */
    ITEM_MEDICAL_SET = 0x195,
    ITEM_TOOL_POUCH = 0x196,
    ITEM_DAVID_KNIFE = 0x197,
    ITEM_WRENCH = 0x198,
    ITEM_VINYL_TAPE = 0x199,
    ITEM_JUNK_PARTS = 0x19A,
    ITEM_PICKING_TOOL = 0x19B,
    ITEM_KNAPSACK = 0x19C,
    ITEM_HERB_CASE = 0x19D,
    ITEM_LOCKPICK_I = 0x19E,
    ITEM_LOCKPICK_S = 0x19F,
    ITEM_LOCKPICK_W = 0x1A0,
    ITEM_LOCKPICK_P = 0x1A1,
    ITEM_TOURNIQUET = 0x1A2,                    /* File 2 label only, as are 0x1A3 and 0x1A4 */
    ITEM_LUCKY_COIN = 0x1A3,
    ITEM_CHARM = 0x1A4,

    /* Lighter, bottles, broken guns and battery. The item tables' combinations prove the firebomb and the repairs
       with junk parts; remap_active_resource_content_zero_one_b breaks a handgun, handgun SG or shotgun. */
    ITEM_LIGHTER = 0x1C2,
    ITEM_ALCOHOL_BOTTLE = 0x1C3,
    ITEM_NEWSPAPER_BOTTLE = 0x1C4,
    ITEM_BROKEN_HANDGUN = 0x1C5,
    ITEM_BROKEN_SHOTGUN = 0x1C6,
    ITEM_BATTERY = 0x1C7,
    ITEM_BROKEN_HANDGUN_SG = 0x1C8              /* File 1 label only */
};

/* Which weapon: ItemInfo.unkF, what Char_GetHeldWeaponKind returns for the item in hand and the row of gWeapons.
   This is not the item id.

   What proves a number: the scenarios' item tables of both games give an item the same kind wherever they give it
   one, and the kind is named here for that item. A kind that no item has is not named. */
enum WeaponKind {
    WEAPON_KIND_HANDGUN = 1,
    WEAPON_KIND_HANDGUN_SG = 2,
    WEAPON_KIND_HANDGUN_GL = 3,
    WEAPON_KIND_MAGNUM_HANDGUN = 4,
    WEAPON_KIND_MAGNUM_REVOLVER = 5,
    WEAPON_KIND_HANDGUN_HP = 6,
    WEAPON_KIND_KEVIN_45 = 7,
    WEAPON_KIND_REVOLVER = 8,
    WEAPON_KIND_BURST_HANDGUN = 9,
    WEAPON_KIND_SUBMACHINE_GUN = 11,
    WEAPON_KIND_SHOTGUN = 12,
    WEAPON_KIND_SHOTGUN_E = 13,
    WEAPON_KIND_HUNTING_RIFLE = 14,
    WEAPON_KIND_ASSAULT_RIFLE = 15,
    WEAPON_KIND_ROCKET_LAUNCHER = 20,
    WEAPON_KIND_GRENADE_LAUNCHER_BURST = 22,
    WEAPON_KIND_GRENADE_LAUNCHER_FLAME = 23,
    WEAPON_KIND_GRENADE_LAUNCHER_ACID = 24,
    WEAPON_KIND_GRENADE_LAUNCHER_GAS = 26,
    WEAPON_KIND_PESTICIDE_SPRAY = 27,
    WEAPON_KIND_FLAME_SPRAY = 28,                /* the lighter too, in some File 2 scenarios */
    WEAPON_KIND_FIREBOMB = 29,
    WEAPON_KIND_NAIL_GUN = 30,
    WEAPON_KIND_SURVIVAL_KNIFE = 31,
    WEAPON_KIND_FOLDING_KNIFE = 32,              /* David's knife too */
    WEAPON_KIND_KITCHEN_KNIFE = 33,
    WEAPON_KIND_IRON_PIPE = 34,
    WEAPON_KIND_BENT_IRON_PIPE = 35,
    WEAPON_KIND_BROKEN_IRON_PIPE = 36,
    WEAPON_KIND_LONG_POLE = 37,
    WEAPON_KIND_SQUARE_TIMBER = 38,
    WEAPON_KIND_AXE = 40,
    WEAPON_KIND_DECK_BRUSH = 41,
    WEAPON_KIND_WOODEN_STICK = 42,
    WEAPON_KIND_STICK_STUB = 43,
    WEAPON_KIND_SPEAR = 44,
    WEAPON_KIND_WRENCH = 50,
    WEAPON_KIND_MARK_HANDGUN = 51,
    WEAPON_KIND_FIRST_AID_SPRAY = 52,
    WEAPON_KIND_HAMMER = 53,
    WEAPON_KIND_CRUTCH = 54,
    WEAPON_KIND_STUN_ROD = 55,
    WEAPON_KIND_CONCRETE_PIECE = 56,
    WEAPON_KIND_BOTTLE_SOLVENT = 59,
    WEAPON_KIND_BOTTLE_YELLOW = 60,
    WEAPON_KIND_BOTTLE_GREY = 61,
    WEAPON_KIND_BROKEN_CRUTCH = 62,
    WEAPON_KIND_AMPOULE_SHOOTER = 63,
    WEAPON_KIND_STUN_GUN = 64,
    WEAPON_KIND_CAPSULE_SHOOTER_BLUE = 65,
    WEAPON_KIND_CAPSULE_SHOOTER_RED = 66,
    WEAPON_KIND_CAPSULE_SHOOTER_GREEN = 67,
    WEAPON_KIND_CAPSULE_SHOOTER_WHITE = 68,
    WEAPON_KIND_DETONATOR_SWITCH = 69,
    WEAPON_KIND_MINE_DETECTOR = 70
};

#endif
