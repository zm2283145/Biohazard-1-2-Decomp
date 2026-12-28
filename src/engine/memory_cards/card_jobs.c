/* BOTH GAMES | engine > memory cards > card_jobs.c */
/* Memory card jobs: check, load, save, format, delete and list. A job runs one step a frame from the table mc_act_jmp;
   each step calls one card command (mc_check_card, mc_write_file...) that waits for the card. McActMain runs the job,
   McActResult gives its result (MC_NO_CARD and the others in mcjob.h). Start with McActMain. */
#include "common.h"
#include "options.h"
#include "cri.h"
#include "sce.h"
#include "mcjob.h"
#include "src/engine/memory_cards/card_jobs.h"
#include "src/engine/memory_cards/save_work.h"

s32 mc_format(McJob *mc);
s32 mc_unformat(McJob *mc);
s32 mc_delete_dir(McJob *mc);
void mc_act_return(McJob *mc);

#ifdef VERSION_F2
#define SAVE_KB 1152
#else
#define SAVE_KB 1024
#endif

#ifdef VERSION_F2   /* File 2 keeps the save's directory name in the job */
#define SAVE_DIR_NAME mc->f2_unk50
#else
#define SAVE_DIR_NAME d->files[0].name
#endif

#ifndef VERSION_F2
void mc_act_save0(McJob *mc);
void mc_act_stop(McJob *mc);
#endif
void mc_act_check(McJob *mc);
void mc_act_delete(McJob *mc);
void mc_act_format(McJob *mc);
void mc_act_list(McJob *mc);
void mc_act_load(McJob *mc);
void mc_act_remove(McJob *mc);
void mc_act_save(McJob *mc);
void mc_act_unformat(McJob *mc);
#ifdef VERSION_F2
void func_001BFBE0();
void mc_act_read_or_check_room(McJob *mc);
#endif

char D_00232240[32] = "\203o\203C\203I\203n\203U\201[\203h\201@\203A\203E\203g\203u\203\214\203C\203N";

#ifdef VERSION_F2
char D_0023E080[16] = "\202e\202h\202k\202d\201@\202Q";

char D_0023E090[16] = "icon.sys";
#else
char D_00232260[16] = "\203\201\203C\203\223\203f\201[\203^";

char D_00232270[24] = "BISLPM-65428NETBIO";
#endif

char D_00232288[] = "icon00.ico";

char D_00232298[] = "icon01.ico";

#ifdef VERSION_F2
char D_0023E0C0[16] = "BISLPM-65692OB2";

char D_0023E0D0[16] = "game.bin";

char D_0023E0E0[16] = "patch.bin";

unsigned int D_00217440[36] = {
    (unsigned int)D_00232240, (unsigned int)D_0023E080, 0x00000001U, (unsigned int)D_0023E090, 0x00000000U,
    0x00000000U, 0x00000001U, (unsigned int)D_00232288, 0x00000000U, 0x00000000U, 0x00000000U,
    (unsigned int)D_00232288, 0x00000000U, 0x00000000U, 0x00000001U, (unsigned int)D_00232298, 0x00000000U,
    0x00000000U, 0x00000002U, (unsigned int)D_0023E0C0, 0x00000000U, 0x00002030U, 0x00000002U,
    (unsigned int)D_0023E0D0, 0x00000000U, 0x000084D0U, 0x00000002U, (unsigned int)D_0023E0E0, 0x00000000U,
    0x00010050U, 0x00000000U, 0x00000000U, 0x7FFFFFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
};
#else
char D_002322A8[] = "icon.sys";

unsigned int D_00217440[24] = {
    (unsigned int)D_00232240, (unsigned int)D_00232260, 0x00000001U, 0x00000002U, (unsigned int)D_00232270,
    0x00000000U, 0x0003FCC8U, 0x00000001U, (unsigned int)D_00232288, 0x00000000U, 0x00000000U, 0x00000000U,
    (unsigned int)D_00232288, 0x00000000U, 0x00000000U, 0x00000001U, (unsigned int)D_00232298, 0x00000000U,
    0x00000000U, 0x00000001U, (unsigned int)D_002322A8, 0x00000000U, 0x00000000U, 0x7FFFFFFFU,
};
#endif

char D_002322B8[] = "\202b\202`\202o\202b\202n\202l";

#ifdef VERSION_F2
char D_0023E100[16] = "\202m\202d\202s\203t\203@\203C\203\213";
#else
char D_002322C8[] = "\202m\202d\202s\203t\203@\203C\203\213";

char D_002322E0[16] = "BISLPM-65286NET";
#endif

char D_002322F0[16] = "icon_20.ico";

char D_00232300[16] = "icon_21.ico";

char D_00232310[16] = "icon_22.ico";

#ifdef VERSION_F2
char D_0023E140[16] = "BISLPM-65286NET";

unsigned int D_002174A0[36] = {
    (unsigned int)D_002322B8, (unsigned int)D_0023E100, 0x00000001U, (unsigned int)D_0023E090, 0x00000000U,
    0x000003C4U, 0x00000001U, (unsigned int)D_002322F0, 0x00000000U, 0x00008818U, 0x00000001U,
    (unsigned int)D_00232300, 0x00000000U, 0x00009058U, 0x00000001U, (unsigned int)D_00232310, 0x00000000U,
    0x00009058U, 0x00000002U, (unsigned int)D_0023E140, 0x00000000U, 0x00001BECU, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x7FFFFFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023E150[16] = "\203\201\203C\203\223\203f\201[\203^";

char D_0023E160[24] = "BISLPM-65428NETBIO";

unsigned int D_00217500[34] = {
    (unsigned int)D_00232240, (unsigned int)D_0023E150, 0x00000001U, (unsigned int)D_0023E090, 0x00000000U,
    0x00000000U, 0x00000001U, (unsigned int)D_00232288, 0x00000000U, 0x00000000U, 0x00000000U,
    (unsigned int)D_00232288, 0x00000000U, 0x00000000U, 0x00000001U, (unsigned int)D_00232298, 0x00000000U,
    0x00000000U, 0x00000002U, (unsigned int)D_0023E160, 0x00000000U, 0x0003FCC8U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000001U,
    0x7FFFFFFFU, 0x00000000U,
};

McStep mc_act_jmp[12] = {
    (void (*)(McJob *mc))func_001BFBE0, (void (*)(McJob *mc))mc_act_check, (void (*)(McJob *mc))mc_act_load,
    (void (*)(McJob *mc))mc_act_read_or_check_room, (void (*)(McJob *mc))mc_act_save,
    (void (*)(McJob *mc))mc_act_format, (void (*)(McJob *mc))mc_act_unformat, (void (*)(McJob *mc))mc_act_delete,
    (void (*)(McJob *mc))mc_act_remove, (void (*)(McJob *mc))mc_act_list, NULL, NULL,
};
#else
unsigned int D_002174A0[24] = {
    (unsigned int)D_002322B8, (unsigned int)D_002322C8, 0x00000000U, 0x00000002U, (unsigned int)D_002322E0,
    0x00000000U, 0x00001BECU, 0x00000001U, (unsigned int)D_002322F0, 0x00000000U, 0x00008818U, 0x00000001U,
    (unsigned int)D_00232300, 0x00000000U, 0x00009058U, 0x00000001U, (unsigned int)D_00232310, 0x00000000U,
    0x00009058U, 0x00000001U, (unsigned int)D_002322A8, 0x00000000U, 0x000003C4U, 0x7FFFFFFFU,
};

char D_00232320[32] = "\202r\202n\202e\202s\202c\202h\202o \202c\202`\202s\202`";

char D_00232340[24] = "BISLPM-99999BIODIP";

char D_00232358[] = "icon02.ico";

unsigned int D_00217500[24] = {
    (unsigned int)D_00232240, (unsigned int)D_00232320, 0x00000000U, 0x00000002U, (unsigned int)D_00232340,
    0x00000000U, 0x00000100U, 0x00000000U, (unsigned int)D_00232288, 0x00000000U, 0x00000000U, 0x00000000U,
    (unsigned int)D_00232298, 0x00000000U, 0x00000000U, 0x00000000U, (unsigned int)D_00232358, 0x00000000U,
    0x00000000U, 0x00000000U, (unsigned int)D_002322A8, 0x00000000U, 0x00000000U, 0x00000002U,
};

McStep mc_act_jmp[12] = {
    (void (*)(McJob *mc))mc_act_stop, (void (*)(McJob *mc))mc_act_check, (void (*)(McJob *mc))mc_act_load,
    (void (*)(McJob *mc))mc_act_save0, (void (*)(McJob *mc))mc_act_save, (void (*)(McJob *mc))mc_act_format,
    (void (*)(McJob *mc))mc_act_unformat, (void (*)(McJob *mc))mc_act_delete, (void (*)(McJob *mc))mc_act_remove,
    (void (*)(McJob *mc))mc_act_list, NULL, NULL,
};
#endif

/* mc_sync: memory card step, sync.
   0 when the last memory card command has finished, -1 while it runs.
   Both games. */
s32 mc_sync(McJob *mc) {
    return -(sceMc2CheckAsync(&mc->mcCmd, &mc->mcResult) == 0);
}

/* mc_check_card: memory card step, check card.
   Is there a card in the port? Returns -1 while checking, else the card state: 0 none, 1 there, 2 just put in,
   3 not formatted (then it counts the card as empty, 8000 clusters).
   Both games. */
s32 mc_check_card(McJob *mc) {
    s32 st;

    /* match: the gotos are blocks the cases share, as in the original. Not tried here without them; mc_mkdir,
       written out, grew from 81 to 87 instructions. */
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub++;
        mc->retries = 3;
    case 1:
        if (sceMc2GetInfoAsync(gCardSockets[mc->port], &gCardInfo) < 0) {
            if (--mc->retries > 0) {
                break;
            }
        none:
            mc->sub = 0;
            mc->card[mc->port] = 0;
            mc->free[mc->port] = 0;
            return 0;
        }
        mc->sub++;
        break;
    case 2:
        if (mc_sync(mc) < 0) {
            break;
        }
        switch ((u16)mc->mcResult) {
        case 0:
            st = 1;
        found:
            if (gCardInfo.type != 2) {
                goto none;
            }
            if (gCardInfo.formatted == 0) {
                goto retry;
            }
            mc->card[mc->port] = st;
            mc->free[mc->port] = gCardInfo.freeClusters;
            goto done;
        case MC2_NEW_CARD:
            mc->newCards |= 1 << mc->port;
            st = 2;
            goto found;
        case MC2_UNFORMATTED:
        retry:
            if (--mc->retries > 0) {
            again:
                mc->sub = 1;
                return -1;
            }
            mc->card[mc->port] = 3;
            mc->free[mc->port] = MC2_CARD_CLUSTERS;
            goto done;
        default:
            if (--mc->retries > 0) {
                goto again;
            }
            goto none;
        }
    done:
        mc->sub = 0;
        return mc->card[mc->port];
    }
    return -1;
}

/* mc_check_file: memory card step, check file.
   Looks for the save's file: 0 found, 1 not there, 3 no save directory, 2 error.
   Both games. */
s32 mc_check_file(McJob *mc) {
    s32 r;

    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2SearchFileAsync(gCardSockets[mc->port], mc->path, &gCardDirEntry) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        switch ((u16)mc->mcResult) {
        case 0:
            r = 0;
            break;
        case MC2_NO_ENTRY:
            r = 1;
            break;
        case MC2_NO_DIR:
            r = 3;
            break;
        default:
            r = 2;
            break;
        }
        return r;
    }
    return -1;
}

/* mc_read_file: memory card step, read file.
   Reads the save's file into mc->buf: 0 done, 1 error.
   Both games. */
s32 mc_read_file(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2ReadFileAsync(gCardSockets[mc->port], mc->path, (void *)mc->buf, 0, (u32)mc->size) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* mc_mkdir: memory card step, mkdir.
   Makes the save directory (an existing one is fine), then sets its attributes when the save's layout asks for it
   (McJob.setAttributes).
   Both games. */
s32 mc_mkdir(McJob *mc) {
    /* match: the gotos are blocks the cases share, as in the original; written out again the function grows
       (tried: 87 instructions instead of 81) */
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2MkdirAsync(gCardSockets[mc->port], mc->path) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        if ((u16)mc->mcResult == MC2_EXISTS) {
            mc->mcResult = 0;
        ok:
            mc->sub = 0;
            return 0;
        }
        if (mc->mcResult < 0) {
        fail:
            mc->sub = 0;
            return 1;
        }
        if (mc->setAttributes == 0) {
            goto ok;
        }
        if (sceMc2ChmodAsync(gCardSockets[mc->port], mc->path, 0xF) < 0) {
            goto fail;
        }
        mc->sub++;
        break;
    case 2:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* mc_create_file: memory card step, create file.
   Creates the file mc->path: 0 done, 1 failed, -1 while busy.
   Both games. */
s32 mc_create_file(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2CreateFileAsync(gCardSockets[mc->port], mc->path) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* mc_write_file: memory card step, write file.
   Writes mc->size bytes at mc->buf to the file mc->path.
   Both games. */
s32 mc_write_file(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2WriteFileAsync(gCardSockets[mc->port], mc->path, (void *)mc->buf, 0, (u32)mc->size) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* mc_delete_file: memory card step, delete file.
   Deletes the file mc->path.
   Both games. */
s32 mc_delete_file(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2DeleteAsync(gCardSockets[mc->port], mc->path) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* mc_format: memory card step, format.
   Formats the card: 0 done, 1 failed, -1 while busy. The other one-command jobs below answer the same way.
   Both games. */
s32 mc_format(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2FormatAsync(gCardSockets[mc->port]) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* mc_unformat: memory card step, unformat.
   Unformats the card.
   Both games. */
s32 mc_unformat(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2UnformatAsync(gCardSockets[mc->port]) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* Deletes the save directory: its files one at a time (while deleteFiles is set), then the directory.
   Both games. */
s32 mc_delete_dir(McJob *mc) {
    /* match: the gotos are blocks the cases share, as in the original. Not tried here without them; mc_mkdir,
       written out, grew from 81 to 87 instructions. */
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (mc->deleteFiles == 0) {
            goto dir;
        }
    list:
        sprintf(gCardDirPattern, gCardDirPatternFmt, mc->path);
        mc->sub++;
    case 1:
        if (sceMc2GetDirAsync(gCardSockets[mc->port], gCardDirPattern, 0, 1, &gCardDirEntry, &mc->count) < 0) {
        fail:
            mc->sub = 0;
            return 1;
        }
        mc->sub++;
        break;
    case 2:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (mc->mcResult < 0) {
            goto fail;
        }
        if (mc->count > 0) {
            sprintf(gCardDirPattern, gCardPathFmt, mc->path, gCardDirEntry.name);
            mc->flags = 0;
        } else {
        dir:
            sprintf(gCardDirPattern, gStringFmt, mc->path);
            mc->flags = 1;
        }
        if (sceMc2DeleteAsync(gCardSockets[mc->port], gCardDirPattern) < 0) {
            goto fail;
        }
        mc->sub = 3;
        break;
    case 3:
        if (mc_sync(mc) < 0) {
            break;
        }
        if (mc->mcResult < 0) {
            goto fail;
        }
        mc->sub = 0;
        if (mc->flags == 0) {
            goto list;
        }
        return 0;
    }
    return -1;
}

/* Lists the directory mc->path into mc->buf: 0 done, 1 the call or the command failed, -1 while busy.
   Both games. */
s32 mc_get_dir(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->count = 0;
        if (sceMc2GetDirAsync(gCardSockets[mc->port], mc->path, 0, 0x100, (McDirEntry *)mc->buf, &mc->count) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

#ifdef VERSION_F2
/* McActInit: memory card job, set up.
   File 2 also keeps the layout's fifth file's name (the directory it works in).
   File 2 only. */
void McActInit(s32 layout) {
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.job = 0;
    MemcardWork.layout = layout;
    MemcardWork.unkA4 = 0;
    strcpy((char *)MemcardWork.f2_unk50, mc_file_tbl[layout]->files[4].name);
}
#else
/* McActInit: memory card job, set up.
   Prepares the memory card work for the given save layout, with no job running.
   File 1 only. */
void McActInit(s32 layout) {
    MemcardWork.layout = layout;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.job = 0;
}
#endif

/* McActMain: memory card job, main.
   Runs one step of the current memory card job.
   Both games. */
void McActMain(void) {
#ifdef VERSION_F2_PAL
    ADXM_Lock();
#else
    adxm_lock_counted();
#endif
    mc_act_jmp[MemcardWork.job](&MemcardWork);
#ifdef VERSION_F2_PAL
    ADXM_Unlock();
#else
    adxm_unlock_counted();
#endif
}

/* McActStopSet: memory card job, stop set.
   Ends the current memory card job.
   Both games. */
// src: MH1-SYM 0x0027FEA0
void McActStopSet(s32 result) {
    MemcardWork.job = 0;
    MemcardWork.writing = 0;
}

/* Job 0: idle.
   File 1 only. */
// src: MH1-SYM 0x0027FEC0
void mc_act_stop(McJob *mc) {
}

/* Ends the memory card job once its result is set (a result of -1 means still running).
   Both games. */
// src: MH1 0x0027FED0
void mc_act_return(McJob *mc) {
    if (mc->result != -1) {
        McActStopSet(mc->result);
    }
}

/* McActCheckSet: memory card job, check set.
   Starts job 1 (check the card in port 0).
   Both games. */
void McActCheckSet(void) {
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.job = 1;
    MemcardWork.result = -1;
    MemcardWork.port = 0;
}

/* Job 1: checks the card in each port in turn. It never ends.
   Both games. */
// src: MH2 0x003DF6E0
// src: MH1-SYM 0x0027FF40
void mc_act_check(McJob *mc) {
    if (mc_check_card(mc) >= 0) {
        if (++mc->port >= mc->ports) {
            mc->port = 0;
        }
    }
}

/* McActLoadSet: memory card job, load set.
   Starts job 2: load the save from the card in port into buf.
   File 1 only. */
void McActLoadSet(s32 port, s32 buf) {
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 2;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    sprintf(MemcardWork.path, gCardPathFmt, d->files[0].name, d->files[0].name);
    MemcardWork.size = d->files[0].size;
}

/* Job: checks that the save file is there with the right size and reads it.
   Both games. */
void mc_act_load(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (mc_check_card(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        switch (mc_check_file(mc)) {
        case 0:
            if (gCardDirEntry.size != mc->size) {
                mc->step = 0;
                mc->result = MC_BAD_SAVE;
            }
            else {
                mc->step++;
            }
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_NO_SAVE;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
        switch (mc_read_file(mc)) {
        case 0:
            mc->step = 0;
            mc->result = 0;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

#ifdef VERSION_F2
/* McActSave0Set: memory card job, save 0 set.
   Starts job 3: check for the save and read it into buf.
   File 2 only. */
// src: MH1-SYM 0x00280180
void McActSave0Set(s32 port, s32 buf, s32 flags) {
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 3;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    MemcardWork.flags = flags;
    sprintf(MemcardWork.path, gCardPathFmt, (char *)MemcardWork.f2_unk50, (char *)MemcardWork.f2_unk50);
    MemcardWork.size = d->files[4].size;
    memset((void *)MemcardWork.buf, 0, MemcardWork.size);
}
#else
/* McActSave0Set: memory card job, save 0 set.
   Starts job 3: check for the save and read it into buf.
   File 1 only. */
// src: MH1-SYM 0x00280180
void McActSave0Set(s32 port, s32 buf, s32 flags) {
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 3;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    MemcardWork.flags = flags;
    sprintf(MemcardWork.path, gCardPathFmt, d->files[0].name, d->files[0].name);
    MemcardWork.size = d->files[0].size;
}
#endif

#ifdef VERSION_F2
/* Job (File 2): reads the save file if there is one, and if not, checks that the card has room to make it.
   File 2 only. */
void mc_act_read_or_check_room(McJob *mc) {
    SaveDesc *d = mc_file_tbl[mc->layout];

    switch (mc->step) {
    case 0:
        switch (mc_check_card(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        switch (mc_check_file(mc)) {
        case 0:
            if (gCardDirEntry.size != mc->size) {
                mc->step = 0;
                mc->result = MC_BAD_SAVE;
            }
            else if (mc->flags == 0) {
                mc->step = 0;
                mc->result = 0;
            }
            else {
                mc->step++;
            }
            break;
        case 1:
            mc->step += 2;
            strcpy(mc->path, (char *)mc->f2_unk50);
            mc->size = 0;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
        switch (mc_read_file(mc)) {
        case 0:
            mc->step = 0;
            if (mc->mcResult == mc->size) {
                mc->result = 0;
            } else {
                mc->result = MC_BROKEN;
            }
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 3:
        switch (mc_check_file(mc)) {
        case 0:
            mc->step = 0;
            mc->result = 0;
            break;
        case 1:
            mc->step = 0;
            if (mc->free[mc->port] >= d->blocks) {
                mc->result = MC_NO_SAVE;
            } else {
                mc->result = MC_NO_ROOM;
            }
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}
#endif

/* Job 3: load the save (with flags 0 only check it's there).
   File 1 only. */
void mc_act_save0(McJob *mc) {
    SaveDesc *d = mc_file_tbl[mc->layout];

    switch (mc->step) {
    case 0:
        switch (mc_check_card(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        switch (mc_check_file(mc)) {
        case 0:
            if (gCardDirEntry.size != mc->size) {
                mc->step = 0;
                mc->result = MC_BAD_SAVE;
            } else if (mc->flags == 0) {
                mc->step = 0;
                mc->result = 0;
            } else {
                mc->step++;
            }
            break;
        case 1:
            mc->step = 0;
            if (mc->free[mc->port] >= d->blocks) {
                mc->result = MC_NO_SAVE;
            } else {
                mc->result = MC_NO_ROOM;
            }
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
        switch (mc_read_file(mc)) {
        case 0:
            mc->step = 0;
            if (mc->mcResult == mc->size) {
                mc->result = 0;
            } else {
                mc->result = MC_BROKEN;
            }
            break;
        case 1:
            mc->step = 0;
            switch ((u16)mc->mcResult) {
            case 0x13:
                mc->result = MC_NO_CARD;
                break;
            default:
                mc->result = MC_BROKEN;
                break;
            }
            break;
        }
        break;
    }
    mc_act_return(mc);
}

#ifdef VERSION_F2
/* McActSaveSet: memory card job, save set.
   Starts job 4, which writes each used file of the save layout to the card (mc_act_save). In File 2, buf holds
   files 4 to 6 one after another.
   match: the loop and the last store go through a pointer, the first stores through the name.
   File 2 only. */
void McActSaveSet(s32 port, s32 buf) {
    s32 i;
    McJob *mc = &MemcardWork;
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.result = -1;
    MemcardWork.port = port;
    MemcardWork.job = 4;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.file = 0;
    MemcardWork.f2_unkE4 = 0;
    for (i = 4; i < SAVE_FILES; i++) {
        d->files[i].data = buf;
        buf += d->files[i].size;
        if (i != 4) {
            mc->f2_unkE4 |= 1 << i;
        }
    }
    mc->writing = 1;
}
#else
/* McActSaveSet: memory card job, save set.
   Starts job 4, which writes each used file of the save layout to the card (mc_act_save). In File 1, file 0 is
   written from buf.
   File 1 only. */
void McActSaveSet(s32 port, s32 buf) {
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 4;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.file = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    sprintf(MemcardWork.path, gCardPathFmt, d->files[0].name, d->files[0].name);
    MemcardWork.size = d->files[0].size;
    MemcardWork.writing = 1;
}
#endif

/* Job 4: writes the save: the directory, then each of the layout's files (replacing one of the wrong size).
   Both games. */
void mc_act_save(McJob *mc) {
    /* match: the loop over the files is goto file / goto next, and the gotos are blocks the cases share, as in the
       original. Not tried here without them; mc_mkdir, written out, grew from 81 to 87 instructions. */
    SaveDesc *d = mc_file_tbl[mc->layout];

    switch (mc->step) {
    case 0:
        switch (mc_check_card(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            fill_card_icon_sys(mc);
            sprintf(mc->path, gStringFmt, SAVE_DIR_NAME);
            mc->setAttributes = d->setAttributes;
            break;
        }
        break;
    case 1:
        switch (mc_mkdir(mc)) {
        case 0:
            mc->step++;
            mc->file = 0;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
    file:
        if ((mc->used = d->files[mc->file].used) == 0) {
            goto next;
        }
        sprintf(mc->path, gCardPathFmt, SAVE_DIR_NAME, d->files[mc->file].name);
#ifdef VERSION_F2
        mc->buf = d->files[mc->file].data;
#else
        if (mc->file > 0) {     /* file 0 is written from the buf McActSaveSet gave */
            mc->buf = d->files[mc->file].data;
        }
#endif
        mc->size = d->files[mc->file].size;
        mc->step++;
    case 3:
        switch (mc_check_file(mc)) {
        case 0:
#ifdef VERSION_F2
            if (mc->f2_unkE4 & (1 << mc->file)) {
                goto next;
            }
#endif
            if (gCardDirEntry.size != mc->size) {
                mc->step++;
            } else {
                if (mc->used == 1) {
                    goto next;
                }
                mc->step += 3;
            }
            break;
        case 1:
            mc->step += 2;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 4:
        switch (mc_delete_file(mc)) {
        case 0:
            mc->step++;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 5:
        switch (mc_create_file(mc)) {
        case 0:
            mc->step++;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 6:
        switch (mc_write_file(mc)) {
        case 0:
        next:
            if (++mc->file < SAVE_FILES) {
                mc->step = 2;
                goto file;
            } else {
                mc->step = 0;
                mc->result = 0;
            }
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* McActFormatSet: memory card job, format set.
   Starts job 5: format the card in port.
   Both games. */
void McActFormatSet(s32 port) {
    MemcardWork.port = port;
    MemcardWork.step = 0;
    MemcardWork.job = 5;
    MemcardWork.result = -1;
    MemcardWork.writing = 1;
    MemcardWork.sub = 0;
}

/* Job 5: formats the card; the result is 0 when done, MC_BROKEN when it failed.
   Both games. */
void mc_act_format(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (mc_format(mc)) {
        case 0:
            mc->result = 0;
            break;
        case 1:
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* Job 6: unformats the card; the result is 0 when done, MC_BROKEN when it failed.
   Both games. */
void mc_act_unformat(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (mc_unformat(mc)) {
        case 0:
            mc->result = 0;
            break;
        case 1:
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* Job 7: deletes a save: checks the card, finds the save's file and deletes its directory. Nothing starts it.
   Both games. */
// src: MH2 0x003E0370
void mc_act_delete(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (mc_check_card(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        switch (mc_check_file(mc)) {
        case 0:
            mc->step++;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_NO_SAVE;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
        switch (mc_delete_dir(mc)) {
        case 0:
            mc->step = 0;
            mc->result = 0;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* Memory card job that deletes the save directory and reports success or failure.
   Both games. */
void mc_act_remove(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (mc_delete_dir(mc)) {
        case 0:
            mc->result = 0;
            break;
        case 1:
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* McActListSet: memory card job, list set.
   Starts job 9: list the directory dir of the card in port into buf.
   Both games. */
void McActListSet(s32 port, char *dir, s32 buf) {
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.job = 9;
    MemcardWork.result = -1;
    sprintf(MemcardWork.path, gCardDirPatternFmt, dir);
    MemcardWork.buf = buf;
}

/* Job step: lists the directory once the card is there; the result is the number of entries.
   Both games. */
void mc_act_list(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (mc_check_card(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        switch (mc_get_dir(mc)) {
        case 0:
            mc->step = 0;
            mc->result = mc->count;
            break;
        case 1:
            mc->step = 0;
            switch ((u16)mc->mcResult) {
            case 0x13:
                mc->result = MC_NO_CARD;
                break;
            case MC2_NO_ENTRY:
                mc->result = MC_NO_SAVE;
                break;
            case MC2_NO_DIR:
                mc->result = MC_BAD_SAVE;
                break;
            default:
                mc->result = MC_BROKEN;
                break;
            }
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* McActResult: memory card job, result.
   Returns the result code of the current memory card job.
   Both games. */
// src: MH1-SYM 0x00280CF0
s32 McActResult(void) {
    return MemcardWork.result;
}

/* The state of the card in a port: 0 none, 1 ok, 2 just put in, 3 unformatted.
   Both games. */
// src: MH1-SYM 0x00280D00
s32 McActConChk(s32 port) {
    return MemcardWork.card[port];
}

/* McActNewClr: memory card job, clear new.
   Forgets which ports had a card put in.
   Both games. */
// src: MH1-SYM 0x00280D20
void McActNewClr(void) {
    MemcardWork.newCards = 0;
}

/* Nonzero when the card in a port was changed since McActNewClr.
   File 1 only. */
// src: MH2 0x003E0720
// src: MH1-SYM 0x00280D30
s32 McActNewChk(s32 port) {
    return MemcardWork.newCards & (1 << port);
}

/* Takes the file offsets and sizes from a packed file (a count, then {offset, size} pairs) into the current layout's
   files 1-4 (File 2: 0-3) and returns the save's size in clusters.
   Both games. */
s32 compute_card_clusters_needed(s32 *pack) {
    s32 blocks;
    s32 base;
    s32 i;
    s32 n;
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    if (pack != NULL) {
        n = pack[1];
        base = (s32)pack;
        pack += 2;
#ifdef VERSION_F2   /* File 2 places save files 0 to 3 from the pack, File 1 files 1 to 4 */
        for (i = 0; i < 4; i++) {
            if (n <= 0) {
                break;
            }
            if (d->files[i].used) {
                n--;
                d->files[i].data = pack[0];
                d->files[i].data += base;
                d->files[i].size = pack[1];
                pack += 2;
            }
        }
#else
        for (i = 1; i <= 4; i++) {
            if (n <= 0) {
                break;
            }
            if (d->files[i].used) {
                n--;
                d->files[i].data = pack[0];
                d->files[i].data += base;
                d->files[i].size = pack[1];
                pack += 2;
            }
        }
#endif
    }
    n = 0;
    blocks = 0;
    for (i = 0; i < SAVE_FILES; i++) {
        if (d->files[i].used) {
            blocks += (d->files[i].size + 1023) / 1024;
            n++;
        }
    }
    blocks += (n + 1) / 2;
    return d->blocks = blocks + 2;
}

/* When the layout uses file 4, fills in the save's icon.sys (file 4 in File 1, file 0 in File 2): title, icon file
   names, background and lights.
   Both games. */
void fill_card_icon_sys(McJob *mc) {
    McIconSys *icon;
    SaveDesc *d = mc_file_tbl[mc->layout];

    if (d->files[4].used != 0) {
#ifdef VERSION_F2
        icon = (McIconSys *)d->files[0].data;
#else
        icon = (McIconSys *)d->files[4].data;
#endif
        icon->nlOffset = strlen(d->title);
        sprintf(icon->title, gTwoTextsFmt, d->title, d->title2);
        strcpy(icon->view, d->files[1].name);
        strcpy(icon->copy, d->files[2].name);
        strcpy(icon->del, d->files[3].name);
        switch (mc->layout) {
        case 0:
            memcpy(icon->lightDir, gIconLightDirs, sizeof(icon->lightDir));
            memcpy(icon->lightColor, gIconLightColours, sizeof(icon->lightColor));
            memcpy(icon->lightAmbient, gIconAmbient, sizeof(icon->lightAmbient));
            break;
        case 1:
            icon->trans = 0x40;
            memcpy(icon->bgColor, gIconBgColours2, sizeof(icon->bgColor));
            memcpy(icon->lightDir, gIconLightDirs2, sizeof(icon->lightDir));
            memcpy(icon->lightColor, gIconLightColours2, sizeof(icon->lightColor));
            memcpy(icon->lightAmbient, gIconAmbient2, sizeof(icon->lightAmbient));
            break;
        }
    }
}

/* Deletes each port's sceMc2 socket and ends the library.
   Both games. */
void close_card_sockets(void) {
    s32 i;
    McJob *mc = &MemcardWork;

    for (i = 0; i < mc->ports; i++) {
        sceMc2DeleteSocket(gCardSockets[i]);
    }
    sceMc2End();
}

f32 gIconLightDirs[3][4] = {
    { -1.0f, 1.0f, -1.0f, 0.0f },
    { 1.0f, 1.0f, -1.0f, 0.0f },
    { 0.0f, -1.0f, 1.0f, 0.0f },
};

f32 gIconLightColours[3][4] = {
    { 0.3f, 0.35f, 0.4f, 0.0f },
    { 0.1f, 0.1f, 0.1f, 0.0f },
    { 0.02f, 0.02f, 0.02f, 0.0f },
};

f32 gIconAmbient[4] = { 0.2f, 0.2f, 0.2f, 0.0f };

s32 gIconBgColours2[4][4] = {
    { 128, 0, 0, 0 },
    { 0, 128, 0, 0 },
    { 0, 0, 128, 0 },
    { 128, 128, 128, 0 },
};

f32 gIconLightDirs2[3][4] = {
    { 0.5f, 0.5f, 0.5f, 0.0f },
    { 0.0f, -0.4f, -0.1f, 0.0f },
    { -0.5f, -0.5f, 0.5f, 0.0f },
};

f32 gIconLightColours2[3][4] = {
    { 0.48f, 0.48f, 0.03f, 0.0f },
    { 0.5f, 0.33f, 0.2f, 0.0f },
    { 0.14f, 0.14f, 0.38f, 0.0f },
};

f32 gIconAmbient2[4] = { 0.5f, 0.5f, 0.5f, 0.0f };

extern unsigned int D_00217440[];
extern unsigned int D_002174A0[];
extern unsigned int D_00217500[];

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
SaveDesc *mc_file_tbl[3] = {
    (SaveDesc *)D_00217440, (SaveDesc *)D_002174A0, (SaveDesc *)D_00217500,
};
#else
SaveDesc *mc_file_tbl[4] = {
    (SaveDesc *)D_00217440, (SaveDesc *)D_002174A0, (SaveDesc *)D_00217500, NULL,
};
#endif

char gCardDirPatternFmt[8] = "%s/*";

char gCardPathFmt[16] = {
    37, 115, 47, 37, 115, 0, 0, 0, 37, 115, 0, 0, 0, 0, 0, 0,
};

char gTwoTextsFmt[8] = "%s%s";
