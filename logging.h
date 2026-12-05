#ifndef LOGGING_H
#define LOGGING_H

#include <stdio.h>

// Open the game log file
FILE *openGameLog(void);

// Write an event to the log file
void logEvent(FILE *logFile, const char *message);

#endif

