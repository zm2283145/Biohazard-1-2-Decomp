#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > item_label_decls.h */
#ifndef ITEM_LABEL_DECLS_H
#define ITEM_LABEL_DECLS_H

#include "common.h"

extern u8 *gLabelFile[]; /* the loaded label file */
extern u8 gLabelGroupFirst[]; /* each group's first record */
extern u8 gLabelGroupEnd[]; /* and its end: the next group's first (the byte after gLabelGroupFirst[group]) */
extern char gStrScenarioItem[];
extern char gItemLabel[];
typedef struct {
u16 first;
u16 count;
} LabelGroup;
extern LabelGroup gLabelGroups[];

#endif

#else
/* BOTH GAMES | include > item_label_decls.h */
#ifndef ITEM_LABEL_DECLS_H
#define ITEM_LABEL_DECLS_H

#include "common.h"

extern u8 *gLabelFile[]; /* the loaded label file */
extern u8 gLabelGroupFirst[]; /* each group's first record */
extern u8 D_005E6C79[]; /* and its last: the next group's first */
extern char gStrScenarioItem[];
extern char gItemLabel[];
typedef struct {
u16 first;
u16 count;
} LabelGroup;
extern LabelGroup gLabelGroups[];

#endif

#endif
