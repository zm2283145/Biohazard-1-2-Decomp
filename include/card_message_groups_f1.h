#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > card_message_groups_f1.h */
#ifndef CARD_MESSAGE_GROUPS_F1_H
#define CARD_MESSAGE_GROUPS_F1_H

/* File 1's lists of memory card prompts and replies, indexed by CardMessage. */
#include "mcjob.h"

extern char *D_0023BBDC[];      /* the empty list in BSS */

/* Labels and short replies in card_message_tables_f1.c. */
extern char *D_00217920[], *D_0023A000[], *D_0023A008[], *D_0023A010[], *D_0023A018[];
extern char *D_0023A020[], *D_0023A028[], *D_0023A030[], *D_0023A038[], *D_0023A040[];
extern char *D_0023A048[], *D_0023A050[];

/* Prompts in card_prompt_tables_f1.c. */
extern char *D_00217950[], *D_00217970[], *D_00217990[], *D_002179A0[], *D_002179B0[];
extern char *D_002179C0[], *D_002179E0[], *D_002179F0[], *D_00217A10[];

/* The remaining lists are stored as pointer-sized words in cri_sdk_tables_f1.c. */
extern u32 D_00217A28[], D_00217A40[], D_00217A60[], D_00217A80[], D_00217AA0[], D_00217AC0[];
extern u32 D_00217AE0[], D_00217B00[], D_00217B20[], D_00217B38[], D_00217B50[], D_00217B70[];
extern u32 D_00217B90[], D_00217BB0[], D_00217BD0[], D_00217BE0[], D_00217BF0[], D_00217C10[];
extern u32 D_00217C30[], D_00217C48[], D_00217C58[], D_00217C70[], D_00217C90[], D_00217CB0[];
extern u32 D_00217CD0[], D_00217CF0[], D_00217D10[], D_00217D30[], D_00217D50[], D_00217D70[];
extern u32 D_00217D90[], D_00217DA8[], D_00217DC0[], D_00217DD8[], D_00217DE8[], D_00217E00[];

#endif

#else
#ifndef CARD_MESSAGE_GROUPS_F1_H
#define CARD_MESSAGE_GROUPS_F1_H

/* File 1's lists of memory card prompts and replies, indexed by CardMessage. */
#include "mcjob.h"

extern char *D_0023BBDC[];      /* the empty list in BSS */

/* Labels and short replies in card_message_tables_f1.c. */
extern char *D_00217920[], *D_0023A000[], *D_0023A008[], *D_0023A010[], *D_0023A018[];
extern char *D_0023A020[], *D_0023A028[], *D_0023A030[], *D_0023A038[], *D_0023A040[];
extern char *D_0023A048[], *D_0023A050[];

/* Prompts in card_prompt_tables_f1.c. */
extern char *D_00217950[], *D_00217970[], *D_00217990[], *D_002179A0[], *D_002179B0[];
extern char *D_002179C0[], *D_002179E0[], *D_002179F0[], *D_00217A10[];

/* The remaining lists are stored as pointer-sized words in cri_sdk_tables_f1.c. */
extern u32 D_00217A28[], D_00217A40[], D_00217A60[], D_00217A80[], D_00217AA0[], D_00217AC0[];
extern u32 D_00217AE0[], D_00217B00[], D_00217B20[], D_00217B38[], D_00217B50[], D_00217B70[];
extern u32 D_00217B90[], D_00217BB0[], D_00217BD0[], D_00217BE0[], D_00217BF0[], D_00217C10[];
extern u32 D_00217C30[], D_00217C48[], D_00217C58[], D_00217C70[], D_00217C90[], D_00217CB0[];
extern u32 D_00217CD0[], D_00217CF0[], D_00217D10[], D_00217D30[], D_00217D50[], D_00217D70[];
extern u32 D_00217D90[], D_00217DA8[], D_00217DC0[], D_00217DD8[], D_00217DE8[], D_00217E00[];

#endif

#endif
