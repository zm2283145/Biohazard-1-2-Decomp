/* BOTH GAMES | engine > files and disc > iop_modules.c */
/* Loading the I/O processor's driver modules (IRX files) from the disc, retrying until each loads.
   set_up_hdd_driver_stack loads the hard disk drivers in order: DEV9, ATAD, HDD, PFS. */
#include "sce.h"
#include "kernel.h"

extern char gCantLoadModuleMsg[];   /* "Can't load module %s" */

#ifdef VERSION_F2   /* File 2's names for the module paths and arguments */
extern u8 D_0024ADD0;       /* File 2: the argument of its second hdd0: control */
#endif

extern s32 gHddStatus;      /* the HDD's status: 0 ready, 1 not formatted, 2 unusable, 3 none */
extern s32 gHddPartitionState;      /* the game's partition: 0 none, 1 ready, 2 out of date (a file differs) */
extern char gDev9Name[];   /* "dev9" */
extern char gDev9IrxPath[];   /* "cdrom0:\IOP\MODULES\DEV9.IRX;1" */
extern char gAtadIrxPath[];   /* "...ATAD.IRX;1" */
extern char gHddIrxPath[];   /* "...HDD.IRX;1" */
extern char gPfsIrxPath[];   /* "...PFS.IRX;1" */
extern char gHddDevice[];   /* "hdd0:" */
extern char gHddIrxArgs[];   /* HDD.IRX args: "-o" "2" "-n" "3" */
extern char gPfsIrxArgs[];   /* PFS.IRX args: "-m" "2" "-n" "24" "-o" "8" */
void ps2HddPowerOffSet(void);
void check_game_file_sizes(void);

char gCantLoadModuleMsg[24] = "Can't load module %s";

#ifdef VERSION_F2
char gHddDevice[16] = "hdd0:\0\0\0"
                      "hdd";
#else
char gHddDevice[16] = "hdd0:\0\0\0"
                      "pfs:";
#endif

/* flPS2IopModuleLoad: Capcom's PS2 hardware code, second processor (IOP) module load.
   Load an IOP module from disc, retrying `tries` times (0: once, report failure).
   Both games. */
void flPS2IopModuleLoad(char *path, s32 argLen, char *args, s32 tries) {
    s32 i;

    if (tries == 0) {
        if (sceSifLoadModule(path, argLen, args) < 0) {
            printf(gCantLoadModuleMsg, path);
        }
    } else {
        for (i = 0; i < tries; i++) {
            if (sceSifLoadModule(path, argLen, args) > 0) {
                return;
            }
        }
        printf(gCantLoadModuleMsg, path);
    }
}

/* HDD setup: load the HDD driver stack and check for the game's data on the HDD.
   Both games. */
void set_up_hdd_driver_stack(void) {
    gHddStatus = 3;
    gHddPartitionState = 0;
    if (sceSifSearchModuleByName(gDev9Name) < 0) {
        if (load_and_start_iop_module(gDev9IrxPath, 0, NULL) < 0) {
            return;
        }
    }
#ifdef VERSION_F2_PAL   /* no hard disk support: only the expansion bay, for the network adapter */
    ps2HddPowerOffSet();
#else
    if (load_and_start_iop_module(gAtadIrxPath, 0, NULL) < 0) {
        return;
    }
    if (load_and_start_iop_module(gHddIrxPath, 10, gHddIrxArgs) < 0) {
        return;
    }
    if (load_and_start_iop_module(gPfsIrxPath, 16, gPfsIrxArgs) < 0) {
        return;
    }
    ps2HddPowerOffSet();
    gHddStatus = sceDevctl(gHddDevice, 0x4807, NULL, 0, NULL, 0);
#ifdef VERSION_F2
    sceDevctl(gHddDevice, 0x4803, &D_0024ADD0, 1, NULL, 0);
#endif
    check_game_file_sizes();
#endif
}

/* load_and_start_iop_module: load and start second processor (IOP) module.
   Load and start an IOP module; -1 when the module ends right away (its device isn't there).
   Both games. */
s32 load_and_start_iop_module(char *path, s32 argLen, char *args) {
    s32 result;

    while (sceSifLoadStartModule(path, argLen, args, &result) < 0) {
    }
    return -(result == 1);
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char gHddIrxArgs[] = "-o\0"
                     "2\0"
                     "-n\0"
                     "3";

char gPfsIrxArgs[] = "-m\0"
                     "2\0"
                     "-n\0"
                     "24\0"
                     "-o\0"
                     "8";

#ifdef VERSION_F2
char gDev9Name[8] = "dev9";

char gDev9IrxPath[32] = {"\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\104\105\126\071"
                         "\056\111\122\130\073\061"};

char gAtadIrxPath[32] = {"\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\101\124\101\104"
                         "\056\111\122\130\073\061"};

char gHddIrxPath[32] = {"\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\110\104\104\056"
                        "\111\122\130\073\061"};

char gPfsIrxPath[32] = {"\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\120\106\123\056"
                        "\111\122\130\073\061"};
#else
char gDev9Name[16] = "dev9";

char gDev9IrxPath[32] = {"\143\144\162\157\155\060\072\134\111\117\120\134\115\117\104\125\114\105\123\134"
                         "\104\105\126\071\056\111\122\130\073\061"};

char gAtadIrxPath[32] = {"\143\144\162\157\155\060\072\134\111\117\120\134\115\117\104\125\114\105\123\134"
                         "\101\124\101\104\056\111\122\130\073\061"};

char gHddIrxPath[32] = {"\143\144\162\157\155\060\072\134\111\117\120\134\115\117\104\125\114\105\123\134"
                        "\110\104\104\056\111\122\130\073\061"};

char gPfsIrxPath[32] = {"\143\144\162\157\155\060\072\134\111\117\120\134\115\117\104\125\114\105\123\134"
                        "\120\106\123\056\111\122\130\073\061"};
#endif
