#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "cards.h"

//Create and fill the deck
void initializeDeck(Card deck[])
{
	int ranks[] = {7,8,9,10,11,12,13,14};

	int index = 0;

	for (int suit = CLUBS; suit <= SPADES; suit++)
	{
		for (int i = 0; i < 8; i++)
		{
			deck[index].rank = ranks[i];
			deck[index].suit = suit;
			index++;
		}
	}
}

//Shuffle the deck rendomly
void shuffleDeck(Card deck[])
{
	Card temp;

	for (int i = DESK_SIZE - 1; i > 0; i--)
	{
		int j = rand() % (i + 1);

		temp = deck[i];
		deck[i] = deck[j];
		deck[j] = temp;
	}
}

//Return suit name as a string
const char *getSuitName(Suit suit)
{
	switch (suit)
	{
		case CLUBS: return "Clubs";
	        case DIAMONDS:return "Diamonds";
	        case HEARTS: return "Hearts";
	        case SPADES: return "Spades";
                default: return "Unknown";
        }
}
//Return rank name as a string
const char *getRankName(int rank)
{
	switch (rank)
	{
		case 11: return "J";
	        case 12: return "Q";
		case 13: return "K";
		case 14: return "A";
	        default:
		{
			static char value[3];
			snprintf(value, sizeof(value),"%d", rank);
			return value;
		}
	}
}
//Display a card
void printCard(Card card)
{
        printf("%s of %s",getRankName(card.rank),getSuitName(card.suit));
}

