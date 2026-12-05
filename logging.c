#include <stdio.h>
#include "logging.h"

// Open the game log file
FILE *openGameLog(void)
{
    FILE *file = fopen("logs/game_log.txt", "a");

    if (file == NULL)
    {
        printf("Error opening log file!\n");
        return NULL;
    }

    return file;
}

// Write an event to the log file
void logEvent(FILE *logFile, const char *message)
{
    if (logFile != NULL)
    {
        fprintf(logFile, "%s\n", message);
        fflush(logFile);
    }
}

