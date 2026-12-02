#ifndef PLAYERS_H
#define PLAYERS_H

#include "cards.h"

#define PLAYER_COUNT 4

//Players information
typedef struct
{
	char name[20];
        int team;
        int isHuman;
        
        Card hand[HAND_SIZE];
	int cardCount;

} Player;

//Function declarations
void initializePlayers(Player players[]);
void distributeCards(Card deck[], Player players[], int *nextCard, int amount);
void displayHand(Player player);
void removeCard(Player *player, int index);

#endif

