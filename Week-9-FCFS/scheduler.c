#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "process.h"
#include "scheduler.h"

void initializeScheduler(Scheduler *scheduler){
    if (scheduler == NULL) return;
    initializeQueue(&scheduler->readyQueue);
    initializeQueue(&scheduler->waitingQueue);
    initializeQueue(&scheduler->terminatedQueue);
    initializeHashMap(&scheduler->processMap);
    scheduler->systemClock=0;
    scheduler->runningProcess=NULL;
    scheduler->processList=NULL;
    scheduler->processCount=0;
}

int addProcess(Scheduler *scheduler, char *name, int pid, int burst, int ioStart, int ioDuration){
    if (scheduler == NULL || name == NULL) return 0;
    Process *newProcess= createProcess(name, pid, burst, ioStart, ioDuration);
    if (newProcess == NULL) return 0;
    insertProcess(&scheduler->processMap, newProcess);
    if (scheduler->processList == NULL) {
        scheduler->processList = newProcess;
    } else {
        Process *tail = scheduler->processList;
        while (tail->inputNext != NULL) tail = tail->inputNext;
        tail->inputNext = newProcess;
    }
    scheduler->processCount++;
    enqueue(&scheduler->readyQueue, newProcess);
    return 1;
}

static void applyKill(Scheduler *scheduler, int pid, int tick) {
    if (scheduler == NULL) return;

    Process *process = searchProcess(&scheduler->processMap, pid);
    if (process == NULL || process->killed || process->state == TERMINATED) return;

    if (scheduler->runningProcess == process) {
        scheduler->runningProcess = NULL;
    } else {
        removeProcessFromQueue(&scheduler->readyQueue, process);
        removeProcessFromQueue(&scheduler->waitingQueue, process);
    }

    process->killed = 1;
    process->killTime = tick;
    process->completionTime = tick;
    process->state = TERMINATED;
    process->next = NULL;
    enqueue(&scheduler->terminatedQueue, process);
}

static void updateWaitingProcesses(Scheduler *scheduler, Process *blockedThisTick) {
    Queue completedIO;
    initializeQueue(&completedIO);

    Process *process = scheduler->waitingQueue.front;
    while (process != NULL) {
        Process *next = process->next;
        if (process != blockedThisTick) {
            process->remainingIO--;

            if (process->remainingIO <= 0) {
                removeProcessFromQueue(&scheduler->waitingQueue, process);
                process->ioCompleted = 1;
                process->state = READY;
                enqueue(&completedIO, process);
            }
        }
        process = next;
    }

    while (!isEmpty(&completedIO)) {
        enqueue(&scheduler->readyQueue, dequeue(&completedIO));
    }
}

void runScheduler(Scheduler *scheduler, KillEvent *killEvents, int killEventCount) {
    if (scheduler == NULL) return;

    int activeProcessCount = scheduler->processCount;
    if (activeProcessCount == 0) return;

    while (1) {
        scheduler->systemClock++;

        int runningProcessKilled = 0;
        for (int i = 0; i < killEventCount; i++) {
            if (killEvents[i].killTime == scheduler->systemClock) {
                Process *process = searchProcess(&scheduler->processMap, killEvents[i].pid);
                if (process != NULL && scheduler->runningProcess == process) {
                    runningProcessKilled = 1;
                }
                applyKill(scheduler, killEvents[i].pid, scheduler->systemClock);
            }
        }

        Process *blockedThisTick = NULL;

        if (!runningProcessKilled &&
            scheduler->runningProcess == NULL &&
            !isEmpty(&scheduler->readyQueue)) {
            scheduler->runningProcess = dequeue(&scheduler->readyQueue);
            scheduler->runningProcess->state = RUNNING;
        }

        Process *process = scheduler->runningProcess;
        if (process != NULL) {
            process->cpuExecuted++;
            process->remainingTime--;

            if (process->remainingTime <= 0) {
                process->completionTime = scheduler->systemClock;
                process->state = TERMINATED;
                enqueue(&scheduler->terminatedQueue, process);
                scheduler->runningProcess = NULL;
            } else if (process->ioStartTime >= 0 &&
                       process->cpuExecuted == process->ioStartTime &&
                       process->remainingIO > 0 &&
                       !process->ioCompleted) {
                process->state = WAITING;
                scheduler->runningProcess = NULL;
                enqueue(&scheduler->waitingQueue, process);
                blockedThisTick = process;
            }
        }

        updateWaitingProcesses(scheduler, blockedThisTick);

        int terminatedCount = 0;
        for (Process *candidate = scheduler->processList;
             candidate != NULL;
             candidate = candidate->inputNext) {
            if (candidate->state == TERMINATED) terminatedCount++;
        }
        if (terminatedCount == activeProcessCount) break;

        if (scheduler->systemClock > 100000) break;
    }
}

void displayResults(Scheduler *scheduler) {
    if (scheduler == NULL) return;

    int hasKilledProcess = 0;
    for (Process *process = scheduler->processList;
         process != NULL;
         process = process->inputNext) {
        if (process->killed) hasKilledProcess = 1;
    }

    if (hasKilledProcess) {
        printf("PID\tName\tCPU\tIO\tStatus\tTurnaround\tWaiting\n");
    } else {
        printf("PID\tName\tCPU\tIO\tTurnaround\tWaiting\n");
    }

    for (Process *process = scheduler->processList;
         process != NULL;
         process = process->inputNext) {
            if (process->killed) {
                printf("%d\t%s\t%d\t%d\tKILLED at %d\t-\t-\n",
                       process->pId, process->pName, process->burstTime,
                       process->ioDuration, process->killTime);
            } else {
                int turnaround = process->completionTime;
                int waiting = turnaround - process->burstTime;
                if (waiting < 0) waiting = 0;
                if (hasKilledProcess) {
                    printf("%d\t%s\t%d\t%d\tOK\t%d\t%d\n",
                           process->pId, process->pName, process->burstTime,
                           process->ioDuration, turnaround, waiting);
                } else {
                    printf("%d\t%s\t%d\t%d\t%d\t%d\n",
                           process->pId, process->pName, process->burstTime,
                           process->ioDuration, turnaround, waiting);
                }
            }
    }
}