#ifdef UPSTREAM_F2_PORT
/* Declarations for Sony's PlayStation 2 libraries: the names, record layouts and function lists that the code in
   libraries/sony shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* eekernel.h - the EE kernel calls and parameter blocks the engine's C files use (Sony eekernel.h). */
#ifndef DW4_EEKERNEL_H
#define DW4_EEKERNEL_H

#define INTC_TIM0 9
#define INTC_TIM1 10

/* ThreadParam.status: the states ReferThreadStatus reports */
#define THREAD_WAITING 0x04
#define THREAD_SUSPENDED 0x08
#define THREAD_WAIT_SUSPENDED 0x0c

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

/* Sony's one thread block: CreateThread reads the first nine words, ReferThreadStatus fills all twelve. */
struct ThreadParam {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};

#ifdef __cplusplus
extern "C" {
#endif

int CreateSema(struct SemaParam *param);
int DeleteSema(int sema);
int SignalSema(int sema);
int iSignalSema(int sema);
int WaitSema(int sema);
int PollSema(int sema);
int ReferSemaStatus(int sema, struct SemaParam *status);
int iReferSemaStatus(int sema, struct SemaParam *status);
int AddIntcHandler(int cause, int (*handler)(int cause), int next);
int RemoveIntcHandler(int cause, int id);
int RemoveDmacHandler(int channel, int id);
int CreateThread(struct ThreadParam *param);
int _StartThread(int thread, void *arg);
void ExitDeleteThread(void);
int TerminateThread(int thread);
int DeleteThread(int thread);
int GetThreadId(void);
int ReferThreadStatus(int thread, struct ThreadParam *status);
int iReferThreadStatus(int thread, struct ThreadParam *status);
int SleepThread(void);
int WakeupThread(int thread);
int iWakeupThread(int thread);
int SuspendThread(int thread);
int ResumeThread(int thread);
int ChangeThreadPriority(int thread, int priority);

/* the linker's symbols: the small-data base the start-up code loads into $gp, the end of the
 * image, where the heap starts, and the stack and heap sizes, as addresses */
extern char _gp[];
extern char _end[];
extern char _stack_size[];
extern char _heap_size[];

#ifdef __cplusplus
}
#endif

#endif

#else
/* eekernel.h - the EE kernel calls and parameter blocks the engine's C files use (Sony eekernel.h). */
#ifndef DW4_EEKERNEL_H
#define DW4_EEKERNEL_H

#define INTC_TIM0 9
#define INTC_TIM1 10

/* ThreadParam.status: the states ReferThreadStatus reports */
#define THREAD_WAITING 0x04
#define THREAD_SUSPENDED 0x08
#define THREAD_WAIT_SUSPENDED 0x0c

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

/* Sony's one thread block: CreateThread reads the first nine words, ReferThreadStatus fills all twelve. */
struct ThreadParam {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};

#ifdef __cplusplus
extern "C" {
#endif

int CreateSema(struct SemaParam *param);
int DeleteSema(int sema);
int SignalSema(int sema);
int iSignalSema(int sema);
int WaitSema(int sema);
int PollSema(int sema);
int ReferSemaStatus(int sema, struct SemaParam *status);
int iReferSemaStatus(int sema, struct SemaParam *status);
int AddIntcHandler(int cause, int (*handler)(int cause), int next);
int RemoveIntcHandler(int cause, int id);
int RemoveDmacHandler(int channel, int id);
int CreateThread(struct ThreadParam *param);
int _StartThread(int thread, void *arg);
void ExitDeleteThread(void);
int TerminateThread(int thread);
int DeleteThread(int thread);
int GetThreadId(void);
int ReferThreadStatus(int thread, struct ThreadParam *status);
int iReferThreadStatus(int thread, struct ThreadParam *status);
int SleepThread(void);
int WakeupThread(int thread);
int iWakeupThread(int thread);
int SuspendThread(int thread);
int ResumeThread(int thread);
int ChangeThreadPriority(int thread, int priority);

/* the linker's symbols: the small-data base the start-up code loads into $gp, the end of the
 * image, where the heap starts, and the stack and heap sizes, as addresses */
extern char _gp[];
extern char _end[];
extern char _stack_size[];
extern char _heap_size[];

#ifdef __cplusplus
}
#endif

#endif

#endif
