// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 1 ONLY | libraries > unidentified > func_0017E600_1_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/game/filesystem/unit_0017E110/func_0017E600.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0017EE70 release_char_motion_stores
#define func_0017FD90 release_extra_motion_stores
#define func_00180580 release_global_motion_stores
#define func_00180C50 release_motion_store_pairs
#define func_00180FA0 release_scene_motion_resources
#include "http/m2c.h"
M2C_UNK func_0017EE70();
M2C_UNK func_0017FD90();
M2C_UNK func_00180580();
M2C_UNK func_00180C50();
M2C_UNK func_00180FA0();

/* Frees the motion stores of every kind: global, character, extra, paired and scene. */
// src: PES6 src/game/filesystem/unit_0017E110/func_0017E600.c func_0017E600
void release_global_character_additional_and_scene_motion_stores_candidate(void) {
    func_00180580();
    func_0017EE70();
    func_0017FD90();
    func_00180C50();
    func_00180FA0();
}
