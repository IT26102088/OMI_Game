#include <stdio.h>
#include "players.h"

// Initialize player details
void initializePlayers(Player players[])
{
    for (int i = 0; i < PLAYER_COUNT; i++)
    {
        players[i].cardCount = 0;
        players[i].team = (i == 0 || i == 2) ? 0 : 1;
        players[i].isHuman = (i == 0);
    }

    snprintf(players[0].name, 20, "Player 1");
    snprintf(players[1].name, 20, "Player 2");
    snprintf(players[2].name, 20, "Player 3");
    snprintf(players[3].name, 20, "Player 4");
}

// Distribute cards to players
void distributeCards(Card deck[], Player players[],
                     int *nextCard, int amount)
{
    for (int round = 0; round < amount; round++)
    {
        for (int p = 0; p < PLAYER_COUNT; p++)
        {
            players[p].hand[players[p].cardCount] =
                deck[*nextCard];

            players[p].cardCount++;

            (*nextCard)++;
        }
    }
}

// Display a player's hand
void displayHand(Player player)
{
    printf("\nYour cards:\n");

    for (int i = 0; i < player.cardCount; i++)
    {
        printf("%d. ", i + 1);
        printCard(player.hand[i]);
        printf("\n");
    }
}

// Remove a card from a player's hand
void removeCard(Player *player, int index)
{
    for (int i = index; i < player->cardCount - 1; i++)
    {
        player->hand[i] = player->hand[i + 1];
    }

    player->cardCount--;
}
