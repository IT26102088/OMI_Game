#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cards.h"
#include "players.h"
#include "scoring.h"
#include "logging.h"
#include "game.h"

int getNumber(int minimum, int maximum)
{
    int number;

    while (1)
    {
        printf("Enter your choice: ");

        if (scanf("%d", &number) != 1)
        {
            printf("Please enter a number.\n");

            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            continue;
        }

        if (number >= minimum && number <= maximum)
            return number;

        printf("Invalid choice. Try again.\n");
    }
}

Suit selectTrump(void)
{
    printf("\n============================\n");
    printf("       SELECT TRUMP\n");
    printf("============================\n");

    printf("1. Clubs\n");
    printf("2. Diamonds\n");
    printf("3. Hearts\n");
    printf("4. Spades\n");

    int choice = getNumber(1, 4);

    return (Suit)(choice - 1);
}

int isLegalCard(Player player, int index, Suit leadSuit,
                int hasLead)
{
    if (!hasLead)
        return 1;

    if (player.hand[index].suit == leadSuit)
        return 1;

    for (int i = 0; i < player.cardCount; i++)
    {
        if (player.hand[i].suit == leadSuit)
            return 0;
    }

    return 1;
}

int chooseHumanCard(Player player, Suit leadSuit,
                    int hasLead)
{
    while (1)
    {
        displayHand(player);

        if (hasLead)
        {
            printf("\nYou must follow %s if possible.\n",
                   getSuitName(leadSuit));
        }

        int choice = getNumber(1, player.cardCount);

        int index = choice - 1;

        if (isLegalCard(player, index, leadSuit, hasLead))
            return index;

        printf("\nInvalid move! You must follow suit.\n");
    }
}

int cardBeats(Card a, Card b, Suit leadSuit, Suit trump)
{
    int aTrump = (a.suit == trump);
    int bTrump = (b.suit == trump);

    if (aTrump && !bTrump)
        return 1;

    if (!aTrump && bTrump)
        return 0;

    if (aTrump && bTrump)
        return a.rank > b.rank;

    if (a.suit == leadSuit && b.suit != leadSuit)
        return 1;

    if (a.suit != leadSuit && b.suit == leadSuit)
        return 0;

    if (a.suit == leadSuit && b.suit == leadSuit)
        return a.rank > b.rank;

    return 0;
}

int findTrickWinner(Card played[], int count,
                    Suit leadSuit, Suit trump)
{
    int winner = 0;

    for (int i = 1; i < count; i++)
    {
        if (cardBeats(played[i], played[winner],
                      leadSuit, trump))
        {
            winner = i;
        }
    }

    return winner;
}

int chooseComputerCard(Player player,
                       Player players[],
                       Card played[],
                       int order[],
                       int count,
                       Suit leadSuit,
                       Suit trump,
                       int hasLead)
{
    int legal[HAND_SIZE];
    int legalCount = 0;

    for (int i = 0; i < player.cardCount; i++)
    {
        if (isLegalCard(player, i, leadSuit, hasLead))
        {
            legal[legalCount] = i;
            legalCount++;
        }
    }

    if (count > 0)
    {
        int currentWinner = findTrickWinner(
            played, count, leadSuit, trump
        );

        int winningPlayer = order[currentWinner];

        /*Partner strategy:
           Preserve a teammate's winning trick*/

        if (players[winningPlayer].team == player.team)
        {
            int lowest = legal[0];

            for (int i = 1; i < legalCount; i++)
            {
                int index = legal[i];

                if (player.hand[index].rank <
                    player.hand[lowest].rank)
                {
                    lowest = index;
                }
            }

            return lowest;
        }

        //Try to beat the opponent's winning card

        int bestWinning = -1;

        for (int i = 0; i < legalCount; i++)
        {
            int index = legal[i];

            if (cardBeats(player.hand[index],
                          played[currentWinner],
                          leadSuit, trump))
            {
                if (bestWinning == -1 ||
                    player.hand[index].rank <
                    player.hand[bestWinning].rank)
                {
                    bestWinning = index;
                }
            }
        }

        if (bestWinning != -1)
            return bestWinning;
    }

    //If there is no winning move, play the lowest legal card. 

    int lowest = legal[0];

    for (int i = 1; i < legalCount; i++)
    {
        int index = legal[i];

        if (player.hand[index].rank <
            player.hand[lowest].rank)
        {
            lowest = index;
        }
    }

    return lowest;
}

void playMatch(void)
{
    Card deck[DECK_SIZE];

    Player players[PLAYER_COUNT];

    int scores[2] = {0, 0};

    int nextSpecial = 0;

    int dealNumber = 0;

    char message[200];

    FILE *logFile = openGameLog();

    initializePlayers(players);

    printf("\n");
    printf("================================\n");
    printf("       WELCOME TO OMI GAME\n");
    printf("================================\n");

    logEvent(logFile, "New Omi match started.");

    while (scores[0] < 10 && scores[1] < 10)
    {
        dealNumber++;

        printf("\n================================\n");
        printf("          DEAL %d\n", dealNumber);
        printf("================================\n");

        char message[200];

        snprintf(message, sizeof(message),
                 "Deal %d started.", dealNumber);

        logEvent(logFile, message);

        for (int i = 0; i < PLAYER_COUNT; i++)
        {
            players[i].cardCount = 0;
        }

        initializeDeck(deck);

        shuffleDeck(deck);

        int nextCard = 0;


        //First four cards for each player

        distributeCards(deck, players, &nextCard, 4);

        printf("\nYour first four cards:\n");

        displayHand(players[0]);


        //Player 1 selects trump

        Suit trump = selectTrump();

        printf("\nTrump suit: %s\n", getSuitName(trump));

        snprintf(message, sizeof(message),
                 "Trump selected: %s", getSuitName(trump));

        logEvent(logFile, message);

        //Distribute remaining four cards

        distributeCards(deck, players, &nextCard, 4);

        printf("\nAll players received 8 cards.\n");

        int trickWins[2] = {0, 0};

        int leader = 0;

        //Play eight tricks

        for (int trick = 0; trick < 8; trick++)
        {
            Card played[4];

            int order[4];

            Suit leadSuit = CLUBS;

            int hasLead = 0;

            printf("\n----------------------------\n");
            printf("TRICK %d\n", trick + 1);
            printf("----------------------------\n");

            for (int turn = 0; turn < 4; turn++)
            {
                int playerIndex = (leader + turn) % 4;

                order[turn] = playerIndex;

                int cardIndex;

                if (players[playerIndex].isHuman)
                {
                    printf("\nYour turn!\n");

                    cardIndex = chooseHumanCard(
                        players[playerIndex],
                        leadSuit,
                        hasLead
                    );
                }
                else
                {
                    cardIndex = chooseComputerCard(
                        players[playerIndex],
                        players,
                        played,
                        order,
                        turn,
                        leadSuit,
                        trump,
                        hasLead
                    );
                }

                Card selected = players[playerIndex].hand[cardIndex];

                if (!hasLead)
                {
                    leadSuit = selected.suit;
                    hasLead = 1;
                }

                played[turn] = selected;

                removeCard(&players[playerIndex], cardIndex);

                printf("%s played ",
                       players[playerIndex].name);

                printCard(selected);

                printf("\n");

                snprintf(message, sizeof(message),
                         "%s played %s of %s.",
                         players[playerIndex].name,
                         getRankName(selected.rank),
                         getSuitName(selected.suit));

                logEvent(logFile, message);
            }

            int winningPosition = findTrickWinner(
                played, 4, leadSuit, trump
            );

            int winningPlayer = order[winningPosition];

            int winningTeam = players[winningPlayer].team;

            trickWins[winningTeam]++;

            printf("\n%s won the trick!\n",
                   players[winningPlayer].name);

            printf("Team %d won this trick.\n",
                   winningTeam + 1);

            snprintf(message, sizeof(message),
                     "%s won trick %d for Team %d.",
                     players[winningPlayer].name,
                     trick + 1,
                     winningTeam + 1);

            logEvent(logFile, message);

            //Winner leads the next trick

            leader = winningPlayer;
        }

        //End of eight tricks

        printf("\n========== DEAL RESULTS ==========\n");

        printf("Team 1 tricks: %d\n", trickWins[0]);

        printf("Team 2 tricks: %d\n", trickWins[1]);

        int winner = determineDealWinner(trickWins);

        int specialDeal = nextSpecial;

        updateScores(
            winner,
            0,
            specialDeal,
            scores,
            &nextSpecial
        );

        printf("\n========== MATCH SCORE ==========\n");

        printf("Team 1: %d points\n", scores[0]);

        printf("Team 2: %d points\n", scores[1]);

        snprintf(message, sizeof(message),
                 "Score update: Team 1 = %d, Team 2 = %d.",
                 scores[0], scores[1]);

        logEvent(logFile, message);
    }

    printf("\n================================\n");
    printf("           MATCH OVER\n");
    printf("================================\n");

    int matchWinner = (scores[0] >= 10) ? 0 : 1;

    printf("TEAM %d IS THE WINNER!\n", matchWinner + 1);

    printf("Final Score: Team 1 = %d, Team 2 = %d\n",
           scores[0], scores[1]);

    logEvent(logFile, "Match completed.");

    snprintf(message, sizeof(message),
             "Team %d won the match.", matchWinner + 1);

    logEvent(logFile, message);

    if (logFile != NULL)
    {
        fclose(logFile);
    }
}

