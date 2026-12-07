#ifndef HASHMAP_H
#define HASHMAP_H

#include "process.h"

#define HASHMAP_SIZE 100

typedef struct HashMap {
    Process *buckets[HASHMAP_SIZE];
} HashMap;

void initializeHashMap(HashMap *map);
int hashFunction(int pid);
void insertProcess(HashMap *map, Process *process);
Process *searchProcess(HashMap *map, int pid);
Process *removeProcess(HashMap *map, int pid);
#endif