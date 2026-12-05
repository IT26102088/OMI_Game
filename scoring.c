#include <stdio.h>
#include "scoring.h"

// Determine the winning team
int determineDealWinner(int trickWins[])
{
    if (trickWins[0] > trickWins[1])
        return 0;

    if (trickWins[1] > trickWins[0])
        return 1;

    return -1;
}

// Update the game scores
void updateScores(
    int winner,
    int selectedTeam,
    int specialDeal,
    int scores[],
    int *nextSpecial
)
{
    if (winner == -1)
    {
        printf("\nThe deal is a DRAW!\n");
        printf("The next deal will be a special scoring deal.\n");

        *nextSpecial = 1;
        return;
    }

    if (specialDeal)
    {
        scores[winner] += 2;

        printf("\nSpecial deal! Winning team receives 2 points.\n");

        *nextSpecial = 0;
    }
    else if (winner == selectedTeam)
    {
        scores[winner] += 1;

        printf("\nTrump selecting team wins 1 point.\n");
    }
    else
    {
        scores[winner] += 2;

        printf("\nOpposing team wins 2 points.\n");
    }
}

