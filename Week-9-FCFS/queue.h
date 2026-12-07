#ifndef QUEUE_H
#define QUEUE_H

#include "process.h"

typedef struct Queue {
    Process *front;
    Process *rear;
} Queue;

void initializeQueue(Queue *queue);
int isEmpty(Queue *queue);
void enqueue(Queue *queue, Process *process);
Process *dequeue(Queue *queue);
int removeProcessFromQueue(Queue *queue, Process *process);
void displayQueue(Queue *queue);

#endif