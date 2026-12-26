#ifdef UPSTREAM_F2_PORT
/* Declarations for RSA's encryption and certificate library (RCOM): the names, record layouts and function lists
   that the code in libraries/rsa shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/*
 * The hardware chooser of BSAFE: an array of algorithm methods where a device (a chooser object) can
 * install its own implementations, closed by an AM_FAUX_AIT entry that points to the device.
 */
#ifndef HWCHOOSER_H
#define HWCHOOSER_H

#include "rcom/bsafe.h"
#include "rcom/bsafe_amtype.h"

struct HwChooserObj;

/* An entry of a hardware chooser: an algorithm method and its device. In a template entry
 * am.algorithmInfoType is the chooser object; the entry with AM_FAUX_AIT closes the entries of the
 * chooser and points to the device. */
typedef struct HwAlgorithmMethod {
    B_AlgorithmMethod am; /* 0x00 */
    union {
        struct HwDevice *device;        /* in the AM_FAUX_AIT entry */
        struct HwAlgorithmMethod *faux; /* in an entry it installed: the AM_FAUX_AIT entry */
    } link;                             /* 0x10 */
    int unk_14;                         /* 0x14 */
} HwAlgorithmMethod;                    /* size = 0x18 */

/* The device of a hardware chooser, allocated with the chooser array. */
typedef struct HwDevice {
    BsafeMemoryPool pool;        /* 0x00: holds the array and the new entries */
    HwAlgorithmMethod **chooser; /* 0x0C */
    int *addedFlags;             /* 0x10: one per entry, 1 = installed by the device */
    ITEM name;                   /* 0x14 */
    struct HwChooserObj *obj;    /* 0x1C */
    void *handle;                /* 0x20 */
} HwDevice;                      /* size = 0x24 */

typedef struct HwChooserOps {
    int (*init)(struct HwChooserObj *, int, void *); /* +0 */
} HwChooserOps;

typedef struct HwChooserObj {
    HwChooserOps *ops;             /* +0 */
    char pad_04[8];                /* unused, but part of the layout */
    int (*open)(void **, void *);  /* +12 */
    int (*next)(void *, ITEM **);  /* +16 */
    int (*func_001149C8)(void *);          /* +20 */
} HwChooserObj;

/* AM_FAUX_AIT tags the closing entry of an array. */
extern B_AlgorithmInfoType AM_FAUX_AIT;

#endif

#else
/*
 * The hardware chooser of BSAFE: an array of algorithm methods where a device (a chooser object) can
 * install its own implementations, closed by an AM_FAUX_AIT entry that points to the device.
 */
#ifndef HWCHOOSER_H
#define HWCHOOSER_H

#include "rcom/bsafe.h"
#include "rcom/bsafe_amtype.h"

struct HwChooserObj;

/* An entry of a hardware chooser: an algorithm method and its device. In a template entry
 * am.algorithmInfoType is the chooser object; the entry with AM_FAUX_AIT closes the entries of the
 * chooser and points to the device. */
typedef struct HwAlgorithmMethod {
    B_AlgorithmMethod am; /* 0x00 */
    union {
        struct HwDevice *device;        /* in the AM_FAUX_AIT entry */
        struct HwAlgorithmMethod *faux; /* in an entry it installed: the AM_FAUX_AIT entry */
    } link;                             /* 0x10 */
    int unk_14;                         /* 0x14 */
} HwAlgorithmMethod;                    /* size = 0x18 */

/* The device of a hardware chooser, allocated with the chooser array. */
typedef struct HwDevice {
    BsafeMemoryPool pool;        /* 0x00: holds the array and the new entries */
    HwAlgorithmMethod **chooser; /* 0x0C */
    int *addedFlags;             /* 0x10: one per entry, 1 = installed by the device */
    ITEM name;                   /* 0x14 */
    struct HwChooserObj *obj;    /* 0x1C */
    void *handle;                /* 0x20 */
} HwDevice;                      /* size = 0x24 */

typedef struct HwChooserOps {
    int (*init)(struct HwChooserObj *, int, void *); /* +0 */
} HwChooserOps;

typedef struct HwChooserObj {
    HwChooserOps *ops;             /* +0 */
    char pad_04[8];                /* unused, but part of the layout */
    int (*open)(void **, void *);  /* +12 */
    int (*next)(void *, ITEM **);  /* +16 */
    int (*close)(void *);          /* +20 */
} HwChooserObj;

/* AM_FAUX_AIT tags the closing entry of an array. */
extern B_AlgorithmInfoType AM_FAUX_AIT;

#endif

#endif
