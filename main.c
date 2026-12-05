#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"

int main(void)
{
    srand(time(NULL));

    printf("Starting Omi Card Game...\n");

    playMatch();

    return 0;
}
