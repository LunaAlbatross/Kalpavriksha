#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int key;
    char value[50];
    struct Node *prev;
    struct Node *next;
    struct Node *hashNext;
}Node;

typedef struct cache{
    int capacity;
    int elementCount; 
    Node *head;
    Node *tail;
    Node *hashMap[1000];
}cache;

cache *createCache(int capacity)
{
    if (capacity<1 || capacity>1000) {
        printf("Capacity should be between 1 and 1000\n");
        return NULL;
    }
    struct cache *cache=malloc(sizeof(struct cache));
    if (cache==NULL){
        printf("Allocation failed!\n");
        return NULL;
    }
    cache->capacity=capacity;
    cache->elementCount=0;
    cache->head=NULL;
    cache->tail=NULL;
    for (int i=0;i<1000;i++){
        cache->hashMap[i]=NULL;
    }
    return cache;
};

void moveToHead(cache *c, Node *node){
    if (node == c->head)
    {
        return;
    }
    else if (node == c->tail){
        c->tail=node->prev;
        c->tail->next=NULL;
    }
    else{
        node->prev->next=node->next;
        node->next->prev=node->prev;
    } 
    node->prev=NULL;
    node->next=c->head;
    c->head->prev=node;
    c->head=node;
}

char *get(cache *c, int key){
    int index=(key%1000 + 1000)%1000;
    Node *current=c->hashMap[index];
    while (current!=NULL)
    {
        if (current->key==key){
            moveToHead(c,current);
            return current->value;
        }
        current=current->hashNext;
    }
    return NULL;
}

void insertIntoHashMap(cache *c, Node *node){
    int index=(node->key%1000 + 1000)%1000;
    node->hashNext=c->hashMap[index];
    c->hashMap[index] = node;
}

void removeFromHashMap(cache *c, Node *node){
    int index=(node->key%1000 + 1000)%1000;
    Node *current = c->hashMap[index];
    if (current == node) c->hashMap[index]=current->hashNext;
    else{
        Node *previous = current;
        current=current->hashNext;
        while (current!=NULL && current!=node)
        {
            previous=current;
            current=current->hashNext;
        }
        if (current==node){
            previous->hashNext=current->hashNext;
        }
    }
}

void evictLRU(cache *c);

void put(cache *c, int key, char *value){
    int index= (key%1000+1000)%1000;
    Node *current=c->hashMap[index];
    while (current!=NULL){
        if (current->key==key){
            strcpy(current->value,value);
            moveToHead(c,current);
            return;
        }
        current=current->hashNext;
    }
    Node *newNode = malloc(sizeof(Node));
    if (newNode==NULL){
        printf("Node Creation failed!\n");
        return;
    }
    if (c->elementCount==c->capacity) evictLRU(c);
    newNode->key=key;
    strcpy(newNode->value,value);
    newNode->prev=NULL;
    newNode->next=NULL;
    newNode->hashNext=NULL;

    if (c->head==NULL){
        c->head=newNode;
        c->tail=newNode;
    }
    else{
        newNode->next=c->head;
        c->head->prev=newNode;
        c->head=newNode;
    }
    insertIntoHashMap(c,newNode);
    c->elementCount++;
}

void evictLRU(cache *c){
    Node *oldTail=c->tail;
    removeFromHashMap(c, oldTail);
    if (c->head==oldTail){
        c->head = NULL;
        c->tail = NULL;
    }
    else{
        c->tail=c->tail->prev;
        c->tail->next=NULL;
    }
    free(oldTail);
    c->elementCount--;
}

void displayCache(cache *c){
    if (c == NULL) {
        return;
    }
    Node *current = c->head;
    while (current != NULL) {
        printf("%d:%s", current->key, current->value);
        if (current->next != NULL) {
            printf(" -> ");
        }
        current = current->next;
    }
    printf("\n");
}

void freeCache(cache *c){
    if (c == NULL) {
        return;
    }

    while (c->head != NULL) {
        Node *next = c->head->next;
        free(c->head);
        c->head = next;
    }
    free(c);
}
