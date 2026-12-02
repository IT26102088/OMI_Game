#ifndef CARDS_H
#define CARDS_H

//Number of cards in the deck
#define HAND_SIZE 8

//Number of cards per player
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

//Function declarations
void initializeDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void printCard(Card card);
const char*getSuitName(Suit suit);
const char*getRankName(int rank);

#endif

