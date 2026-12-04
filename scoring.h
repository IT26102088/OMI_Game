#ifndef SCORING_H
#define SCORING_H

// Determine the winner of the deal
int determineDealWinner(int trickWins[]);

// Update team scores
void updateScores(
    int winner,
    int selectedTeam,
    int specialDeal,
    int scores[],
    int *nextSpecial
);

#endif

