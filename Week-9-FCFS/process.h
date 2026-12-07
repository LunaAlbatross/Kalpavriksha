#ifndef PROCESS_H
#define PROCESS_H

typedef enum{
    READY,
    RUNNING,
    WAITING,
    TERMINATED
}ProcessState;

typedef struct Process{
    int pId;
    char pName[50];
    int burstTime;
    int remainingTime;
    int cpuExecuted;
    int ioStartTime;
    int ioDuration;
    int remainingIO;
    int ioCompleted;
    int killed;
    int killTime;
    ProcessState state;
    int completionTime;
    struct Process *next;
    struct Process *hashNext;
    struct Process *inputNext;
}Process;
Process *createProcess(char *name, int pid, int burst, int ioStart, int ioDuration);
#endif 