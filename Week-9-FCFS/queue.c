#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

void initializeQueue(Queue *queue) {
    if (queue == NULL) {
        return;
    }
    queue->front = NULL;
    queue->rear = NULL;
}

int isEmpty(Queue *queue){
    return (queue == NULL || queue->front == NULL);
}

void enqueue(Queue *queue, Process *process){
    if (queue==NULL || process==NULL) return;
    process->next=NULL;
    if (isEmpty(queue)){
        queue->front=process;
        queue->rear=process;
        return;
    }
    else{
        queue->rear->next=process;
        queue->rear=process;
        return;
    }
}

Process *dequeue(Queue *queue){
    if (queue==NULL || queue->front==NULL) return NULL;
    if (queue->front->next == NULL){
        Process *tmp=queue->front;
        queue->front=NULL;
        queue->rear=NULL;
        tmp->next=NULL;
        return tmp;
    }
    Process *tmp=queue->front;
    queue->front=queue->front->next;
    tmp->next=NULL;
    return tmp;
}

int removeProcessFromQueue(Queue *queue, Process *process){
    if (queue == NULL || process == NULL) return 0;

    Process *current = queue->front;
    Process *previous = NULL;
    while (current != NULL) {
        if (current == process) {
            if (previous == NULL) {
                queue->front = current->next;
            } else {
                previous->next = current->next;
            }
            if (queue->rear == current) {
                queue->rear = previous;
            }
            current->next = NULL;
            return 1;
        }
        previous = current;
        current = current->next;
    }
    return 0;
}

void displayQueue(Queue *queue){
    if (queue==NULL) return;
    if (queue->front == NULL) {
        printf("Queue is empty\n");
        return;
    }
    Process *tmp=queue->front;
    while (tmp!=NULL)
    {
        printf("%d: %s\n", tmp->pId, tmp->pName);
        tmp=tmp->next;
    }
}