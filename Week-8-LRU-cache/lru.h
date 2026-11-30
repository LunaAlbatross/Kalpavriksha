#ifndef LRU_H
#define LRU_H

typedef struct cache cache;

cache *createCache(int capacity);
char *get(cache *c, int key);
void put(cache *c, int key, char *value);
void displayCache(cache *c);
void freeCache(cache *c);

#endif
