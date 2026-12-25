#ifndef DOLPHIN_OS_OSTHREAD_H
#define DOLPHIN_OS_OSTHREAD_H

#include "types.h"
#include <dolphin/os/OSContext.h>

typedef struct OSThread OSThread;

typedef struct OSThreadQueue OSThreadQueue;

typedef struct OSThreadLink OSThreadLink;

typedef s32 OSPriority;

typedef void *(*OSThreadStartFunction)(void *);

typedef struct OSMutex OSMutex;

typedef struct OSMutexQueue OSMutexQueue;

typedef struct OSMutexLink OSMutexLink;

struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
};

struct OSThreadLink {
    OSThread *next;
    OSThread *prev;
};

struct OSMutexQueue {
    OSMutex *head;
    OSMutex *tail;
};

struct OSMutexLink {
    OSMutex *next;
    OSMutex *prev;
};

struct OSThread {
    OSContext context;
    u16 state;
    u16 attr;
    s32 suspend;
    OSPriority priority;
    OSPriority base;
    void *val;
    OSThreadQueue *queue;
    OSThreadLink link;
    OSThreadQueue queueJoin;
    OSMutex *mutex;
    OSMutexQueue queueMutex;
    OSThreadLink linkActive;
    u8 *stackBase;
    u32 *stackEnd;
    s32 error;
    void *specific[2];
};

struct OSMutex {
    OSThreadQueue queue;
    OSThread *thread;
    s32 count;
    OSMutexLink link;
};

void OSInitThreadQueue(OSThreadQueue *queue);
OSThread *OSGetCurrentThread(void);
BOOL OSIsThreadTerminated(OSThread *thread);
s32 OSDisableScheduler(void);
s32 OSEnableScheduler(void);
BOOL OSCreateThread(OSThread *thread, OSThreadStartFunction func, void *param, void *stack, u32 stackSize,
                    OSPriority priority, u16 attr);
void OSExitThread(void *val);
void OSCancelThread(OSThread *thread);
s32 OSResumeThread(OSThread *thread);
s32 OSSuspendThread(OSThread *thread);
void OSSleepThread(OSThreadQueue *queue);
void OSWakeupThread(OSThreadQueue *queue);
BOOL OSSetThreadPriority(OSThread *thread, OSPriority priority);
OSPriority OSGetThreadPriority(OSThread *thread);
/* dol/os/OSThread.c */
void __OSReschedule(void);

/* dol/os/OSThread.c */
void __OSThreadInit(void);

#endif
