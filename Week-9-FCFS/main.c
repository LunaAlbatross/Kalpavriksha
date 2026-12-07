#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "scheduler.h"

static int parseIntegerOrMinus(const char *text) {
    if (text == NULL) return -1;
    if (text[0] == '-') return -1;
    return atoi(text);
}

int main(void) {
    Scheduler scheduler;
    initializeScheduler(&scheduler);

    KillEvent *killEvents = NULL;
    int killEventCount = 0;
    int killEventCapacity = 0;
    char line[256];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *cursor = line;
        while (isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') continue;

        char firstToken[64];
        if (sscanf(cursor, "%63s", firstToken) != 1) continue;

        if (strcmp(firstToken, "KILL") == 0) {
            int pid;
            int killTime;
            if (sscanf(cursor, "KILL %d %d", &pid, &killTime) == 2) {
                if (killEventCount == killEventCapacity) {
                    killEventCapacity = killEventCapacity == 0 ? 4 : killEventCapacity * 2;
                    KillEvent *resized = realloc(killEvents,
                                                 (size_t)killEventCapacity * sizeof(*killEvents));
                    if (resized == NULL) {
                        fprintf(stderr, "Memory allocation failed\n");
                        free(killEvents);
                        return 1;
                    }
                    killEvents = resized;
                }
                killEvents[killEventCount].pid = pid;
                killEvents[killEventCount].killTime = killTime;
                killEventCount++;
            }
            continue;
        }

        char name[64];
        int pid;
        int burst;
        char ioStartText[32];
        char ioDurationText[32];
        int parsed = sscanf(cursor, "%63s %d %d %31s %31s",
                            name, &pid, &burst, ioStartText, ioDurationText);
        if (parsed == 5) {
            int ioStart = parseIntegerOrMinus(ioStartText);
            int ioDuration = parseIntegerOrMinus(ioDurationText);
            if (ioDuration < 0) ioDuration = 0;
            if (ioStart < 0) ioDuration = 0;
            addProcess(&scheduler, name, pid, burst, ioStart, ioDuration);
        }
    }

    runScheduler(&scheduler, killEvents, killEventCount);
    displayResults(&scheduler);

    free(killEvents);
    return 0;
}
