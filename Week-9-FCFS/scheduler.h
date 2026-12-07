#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "queue.h"
#include "hashMap.h"

typedef struct Scheduler {
    Queue readyQueue;
    Queue waitingQueue;
    Queue terminatedQueue;
    HashMap processMap;
    int systemClock;
    Process *runningProcess;
    Process *processList;
    int processCount;
} Scheduler;

typedef struct KillEvent {
    int pid;
    int killTime;
} KillEvent;

void initializeScheduler(Scheduler *scheduler);
int addProcess(Scheduler *scheduler, char *name, int pid, int burst, int ioStart, int ioDuration);
void runScheduler(Scheduler *scheduler, KillEvent *killEvents, int killEventCount);
void displayResults(Scheduler *scheduler);

#endif