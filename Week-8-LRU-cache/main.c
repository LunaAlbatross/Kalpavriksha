#include <stdio.h>
#include <string.h>
#include "lru.h"

int main() {
    char command[50];
    cache *c = NULL;

    while (scanf("%49s", command) == 1) {
        if (strcmp(command, "createCache") == 0) {
            int capacity;
            scanf("%d", &capacity);
            freeCache(c);
            c = createCache(capacity);
        }
        else if (strcmp(command, "put") == 0) {
            int key;
            char value[50];
            scanf("%d %49s", &key, value);
            if (c != NULL) {
                put(c, key, value);
            }
        }
        else if (strcmp(command, "get") == 0) {
            int key;
            scanf("%d", &key);
            char *value = c == NULL ? NULL : get(c, key);
            if (value != NULL) {
                printf("%s\n", value);
            } else {
                printf("NULL\n");
            }
        }
        else if (strcmp(command, "display") == 0) {
            if (c != NULL) {
                displayCache(c);
            }
        }
        else if (strcmp(command, "exit") == 0) {
            break;
        }
    }

    freeCache(c);
    return 0;
}