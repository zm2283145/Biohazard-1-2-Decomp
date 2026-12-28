// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > sifcmd_0_sceSifInitCmd.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifcmd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define _data_table D_0023D498
#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"
#define DMAC_SIF0 5
#define SIF_SYSREG_SUBADDR 0x80000000
#define SIF_SYSREG_MAINADDR 0x80000001
#define SIF_REG_SUBADDR 2
#define SIF_REG_SMFLAG 4
#define SIF_STAT_CMDINIT 0x20000
#define SIF_SYS_CMD_MAX 32
#define D_STAT (*(volatile unsigned int *)0x1000E010)
#define D_STAT_CIS_SIF0 (1 << DMAC_SIF0)
#define D5_CHCR (*(volatile unsigned int *)0x1000C000)
#define D_CHCR_STR 0x100
#define UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))

int sceSifSetDChain(void);

extern int _cmd_init_check[];

extern char _pckt_buffer[128];

extern char _send_buffer[64];

extern sceSifCmdChangeAddr _csdata;

extern int sif0_handleid;

extern sceSifCmdState _data_table;

extern sceSifCmdData _sys_buffer[SIF_SYS_CMD_MAX];

extern unsigned int soft_reg[32];

int _sceSifCmdIntrHdlr(int channel);

void _set_sreg(sceSifCmdSRegData *packet, sceSifCmdState *state);

void _change_addr(sceSifCmdChangeAddr *packet, sceSifCmdState *state);

// src: DW4 src/sony/libkernl/sifcmd.c sceSifInitCmd
void sceSifInitCmd(void)  {
    int i;

    DIntr();
    if (_cmd_init_check[0]) {
        EIntr();
        return;
    }
    _cmd_init_check[0] = 1;
    /* matching construct: permutation search — field store order */
    _data_table.pktbuf = UNCACHED(_pckt_buffer);
    _data_table.unused = UNCACHED(_send_buffer);
    _data_table.sysCount = SIF_SYS_CMD_MAX;
    _data_table.iopbuf = 0;
    _data_table.sysTable = _sys_buffer;
    _data_table.userTable = 0;
    _data_table.userCount = 0;
    _data_table.sregs = soft_reg;
    for (i = 0; i < SIF_SYS_CMD_MAX; i++) {
        _sys_buffer[i].func = 0;
        _sys_buffer[i].data = 0;
    }
    for (i = 0; i < 32; i++) {
        soft_reg[i] = 0;
    }
    _sys_buffer[0].func = (sceSifCmdHandler)_change_addr;
    _sys_buffer[0].data = &_data_table;
    _sys_buffer[1].func = (sceSifCmdHandler)_set_sreg;
    _sys_buffer[1].data = &_data_table;
    EIntr();
    FlushCache(0);
    if (D_STAT & D_STAT_CIS_SIF0) {
        D_STAT = D_STAT_CIS_SIF0;
    }
    if (!(D5_CHCR & D_CHCR_STR)) {
        sceSifSetDChain();
    }
    sif0_handleid = AddDmacHandler(DMAC_SIF0, _sceSifCmdIntrHdlr, 0);
    EnableDmac(DMAC_SIF0);
    _data_table.iopbuf = (void *)sceSifGetReg(SIF_SYSREG_SUBADDR);
    if (_data_table.iopbuf) {
        _csdata.iopbuf = _pckt_buffer;
        sceSifSendCmd(SIF_CMD_SYSTEM, &_csdata, sizeof(_csdata), 0, 0, 0);
        return;
    }
    while (!(sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_CMDINIT));
    _data_table.iopbuf = (void *)sceSifGetReg(SIF_REG_SUBADDR);
    sceSifSetReg(SIF_SYSREG_SUBADDR, (unsigned int)_data_table.iopbuf);
    sceSifSetReg(SIF_SYSREG_MAINADDR, (unsigned int)&_data_table);
    _csdata.iopbuf = _pckt_buffer;
    _csdata.hdr.opt = 0;
    sceSifSendCmd(SIF_CMD_INIT_CMD, &_csdata, sizeof(_csdata), 0, 0, 0);
}

unsigned int sceSifSendCmd(unsigned int cid, void *packet, int size, void *src, void *dest, int len);

int _sceSifCmdIntrHdlr(int channel);

int _cmd_init_check[2] = {
    0, 0,
};
