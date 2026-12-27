/* FILE 1 ONLY | engine > starting up > enemy_shape_lists_f1.c */
/* File 1 shadow, hit and drawing lists selected by the enemy setup routines. */
#include "enemy_shape_lists.h"

/* The giant moth uses different hit spheres in the air and on the wall. */
ShadowDef *D_0023AB50[2] = { &D_006DAF40 };
ActorHitSphere *D_0023AB58[] = { D_006DAF80 };
ActorHitSphere *D_0023AB5C[] = { D_006DAFB0 };
Vec4f *D_0023AB60[] = { &D_006DB020, &D_006DB030 };

/* Gamma Hunter selects its drawing values according to the water level. */
ShadowDef *D_0023AB68[] = { &D_006DB1E0 };
ActorHitSphere *D_0023AB6C[] = { D_006DB220 };
Vec4f *D_0023AB70[] = { &D_006DB260, &D_006DB270 };

/* Tentacle tip */
ShadowDef *D_0023ABF8[] = { &D_006DB8C0 };
ActorHitSphere *D_0023ABFC[] = { D_006DB900 };
Vec4f *D_0023AC00[] = { &D_006DB930 };

/* Regis Licker */
ShadowDef *D_0023AC20[] = { &D_006DBA10 };
ActorHitSphere *D_0023AC24[] = { D_006DBA50 };
Vec4f *D_0023AC28[] = { &D_006DBA90 };

/* Type 30 */
ShadowDef *D_0023AC38[] = { &D_006DBDB0 };
ActorHitSphere *D_0023AC3C[] = { D_006DBDF0 };
Vec4f *D_0023AC40[] = { &D_006DBE20 };

/* Drawing values for type 16. */
Vec4f *D_0023AC44[] = { &D_006DBF20 };

/* Crow */
ShadowDef *D_0023AC68[] = { &D_006DC520 };
ActorHitSphere *D_0023AC6C[] = { D_006DC560 };
Vec4f *D_0023AC70[] = { &D_006DC5B0 };

/* Drawing values for type 32. */
Vec4f *D_0023AC88[] = { &D_006DCFB0 };

/* Dog */
ShadowDef *D_0023AC98[] = { &D_006DDEC0 };
ActorHitSphere *D_0023AC9C[] = { D_006DDF00 };
Vec4f *D_0023ACA0[] = { &D_006DDF40 };

/* Type 0 */
ShadowDef *D_0023ACA4[] = { &D_006DE190 };
ActorHitSphere *D_0023ACA8[] = { D_006DE1D0 };
Vec4f *D_0023ACAC[] = { &D_006DE220 };

/* G-Mutant */
ShadowDef *D_0023ACCC[] = { &D_006DF500 };
ActorHitSphere *D_0023ACD0[] = { D_006DF540 };
Vec4f *D_0023ACD4[] = { &D_006DF5D0 };
