#ifndef CARDS_H
#define CARDS_H

#define HAND_SIZE 8
#define NUM_PLAYERS 4
#define DESK_SIZE 32

//card suit
typedef enum
{
	CLUBS,
	DIAMONDS,
	HEARTS,
	SPADES
}Suit;

//card structure
typedef struct 
{
	int rank;
	Suit suit;
}Card;

void initializeDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void dealCards(Card deck[], Card players[NUM_PLAYERS][HAND_SIZE]);
void printCard(Card card);
void displayHand(Card hand[], int size);
const char*getSuitName(Suit suit);
const char*getRankName(int rank);
int isValidCardIndex(int index, int handSize);

#endif

