#include <stdio.h>
#include <stdlib.h>
#include "hashMap.h"

void initializeHashMap(HashMap *map){
    if (map==NULL) return;
    for (int i=0;i<HASHMAP_SIZE;i++) {
        map->buckets[i]=NULL;
    }
    return;
}

int hashFunction(int pid){
    return (pid % HASHMAP_SIZE + HASHMAP_SIZE) % HASHMAP_SIZE;
}

void insertProcess(HashMap *map, Process *process){
    if (map==NULL || process ==NULL) return;
    int index=hashFunction(process->pId);
    process->hashNext = map->buckets[index];
    map->buckets[index]=process;
}

Process *searchProcess(HashMap *map, int pid){
    if (map==NULL) return NULL;
    int index=hashFunction(pid);
    Process *current = map->buckets[index];
    while (current!=NULL)
    {
        if (current->pId == pid) return current;
        current=current->hashNext;
    }
    return NULL;
}

Process *removeProcess(HashMap *map, int pid){
    if (map==NULL) return NULL;
    int index=hashFunction(pid);
    Process *current = map->buckets[index];
    Process *prev = NULL;
    while (current!=NULL)
    {
        if (current->pId == pid) {
            if (prev==NULL) {
                map->buckets[index]=current->hashNext;
            }
            else{
                prev->hashNext=current->hashNext;
            }
            current->hashNext=NULL;
            return current;
        }
        prev=current;
        current=current->hashNext;
    }
    return NULL;
}