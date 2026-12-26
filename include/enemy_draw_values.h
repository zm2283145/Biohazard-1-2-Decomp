#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > enemy_draw_values.h */
#ifndef ENEMY_DRAW_VALUES_H
#define ENEMY_DRAW_VALUES_H

/* The enemy kind selects a list. The variant selects one set of four values
   from that list. The actor copies them to 0x1AC and 0x1BC. */
#include "thing.h"

extern Vec4f **gEnemyDrawValues[];

#ifndef VERSION_F2
/* Lists of pointers in MAIN's small data. */
extern Vec4f *D_0023ACAC[], *D_0023ACA0[], *D_0023A7E0[], *gDefaultEnemyDraw[];
extern Vec4f *D_0023AC70[], *D_0023B098[], *D_0023B0F0[], *D_0023AB60[];
extern Vec4f *D_0023A848[], *D_0023A7E4[], *D_0023AAD8[], *D_0023AC44[];
extern Vec4f *D_0023B008[], *D_0023AC28[], *D_0023AB28[], *D_0023AB70[];
extern Vec4f *D_0023B0C8[], *D_0023B014[], *D_0023ACD4[], *D_0023AC40[];
extern Vec4f *D_0023AC88[], *D_0023AFD4[], *D_0023A920[], *D_0023AB18[];
extern Vec4f *D_0023AC00[];

/* Lists in GAME that still use the word layout in game_ptr_tables_f1.c. */
extern u32 D_006E04D0[], D_006DF6E0[], D_00707E80[];
#else
extern Vec4f *D_00249CCC[], *D_00249CC0[], *D_002496F8[], *gDefaultEnemyDraw[];
extern Vec4f *D_00249C70[], *D_0024A070[], *D_00249700[], *D_00249AE8[];
extern Vec4f *D_00249C3C[], *D_0024A008[], *D_00249C18[], *D_00249B10[];
extern Vec4f *D_00249B60[], *D_0024A078[], *D_00249D08[], *D_00249C30[];
extern Vec4f *D_00249CA8[], *D_0024A608[], *D_00249B00[], *D_0024A3FC[];
extern Vec4f *D_00249BF0[];

extern u32 D_00721230[], D_0073E250[], D_00720A40[], D_0073C500[];
extern u32 D_0071F920[], D_0071A090[], D_0074CC00[];
#endif

#endif

#else
#ifndef ENEMY_DRAW_VALUES_H
#define ENEMY_DRAW_VALUES_H

/* The enemy kind selects a list. The variant selects one set of four values
   from that list. The actor copies them to 0x1AC and 0x1BC. */
#include "thing.h"

extern Vec4f **gEnemyDrawValues[];

#ifndef VERSION_F2
/* Lists of pointers in MAIN's small data. */
extern Vec4f *D_0023ACAC[], *D_0023ACA0[], *D_0023A7E0[], *gDefaultEnemyDraw[];
extern Vec4f *D_0023AC70[], *D_0023B098[], *D_0023B0F0[], *D_0023AB60[];
extern Vec4f *D_0023A848[], *D_0023A7E4[], *D_0023AAD8[], *D_0023AC44[];
extern Vec4f *D_0023B008[], *D_0023AC28[], *D_0023AB28[], *D_0023AB70[];
extern Vec4f *D_0023B0C8[], *D_0023B014[], *D_0023ACD4[], *D_0023AC40[];
extern Vec4f *D_0023AC88[], *D_0023AFD4[], *D_0023A920[], *D_0023AB18[];
extern Vec4f *D_0023AC00[];

/* Lists in GAME that still use the word layout in game_ptr_tables_f1.c. */
extern u32 D_006E04D0[], D_006DF6E0[], D_00707E80[];
#else
extern Vec4f *D_00249CCC[], *D_00249CC0[], *D_002496F8[], *gDefaultEnemyDraw[];
extern Vec4f *D_00249C70[], *D_0024A070[], *D_00249700[], *D_00249AE8[];
extern Vec4f *D_00249C3C[], *D_0024A008[], *D_00249C18[], *D_00249B10[];
extern Vec4f *D_00249B60[], *D_0024A078[], *D_00249D08[], *D_00249C30[];
extern Vec4f *D_00249CA8[], *D_0024A608[], *D_00249B00[], *D_0024A3FC[];
extern Vec4f *D_00249BF0[];

extern u32 D_00721230[], D_0073E250[], D_00720A40[], D_0073C500[];
extern u32 D_0071F920[], D_0071A090[], D_0074CC00[];
#endif

#endif

#endif
