#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "process.h"

Process *createProcess(char *name, int pid, int burst, int ioStart, int ioDuration){
    if (name == NULL) return NULL;
    Process *newProcess=malloc(sizeof(struct Process));
    if (newProcess==NULL) return NULL; 
    snprintf(newProcess->pName, sizeof(newProcess->pName), "%s", name);
    newProcess->pId=pid;
    newProcess->burstTime=burst;
    newProcess->ioStartTime=ioStart;
    newProcess->ioDuration=ioDuration;
    newProcess->remainingTime=burst;
    newProcess->cpuExecuted=0;
    newProcess->state=READY;
    newProcess->remainingIO=ioDuration;
    newProcess->ioCompleted=0;
    newProcess->killed=0;
    newProcess->killTime=0;
    newProcess->completionTime=0;
    newProcess->hashNext=NULL;
    newProcess->next=NULL;
    newProcess->inputNext=NULL;

    return newProcess;
}
