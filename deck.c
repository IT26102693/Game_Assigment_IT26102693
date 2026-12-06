#include<stdio.h>
#include"omi.h"

static const char *suitNames[NUM_SUITS] = {"Clubs","Diamonds","Hearts","Spades"};
static const char *rankNames[NUM_RANKS] = {"7","8","9","10","J","Q","K","A"};

const char *suitName(int suit)
{
	return suitNames[suit];
}
const char *rankName(int rank)
{
	return rankNames[rank];
}

void initializeDeck(Card deck[])
{
	int s, r, k =0;
	for  (s=0;s<NUM_SUITS;s++)
	{
		for (r=0;r<NUM_RANKS;r++)
		{
			deck[k].suit=s;
			deck[k].rank=r;
			k++;
		}
	}
}

//shuffle 
void shuffleDeck(Card deck[])
{
	int i,j;
	Card temp;
	for (i=DECK_SIZE-1;i>0;i--)
	{
		j=rand()%(i+1);
		temp=deck[i];
		deck[i]=deck[j];
		deck[j]=temp;
	}
}

void dealCards(Card deck[],Player players[], int *deckPos, int perPlayer)
{
	int c,p;
	for (c=0; c<perPlayer;c++)
	{
		for (p=0; p<NUM_PLAYERS;p++)
		{
			players[p].hand[players[p].cardCount] = deck[*deckPos];
			players[p].cardCount++;
			(*deckPos)++;
		}
	}
}
void cardToString(Card c, char *buf)
{
    sprintf(buf, "%s of %s", rankName(c.rank), suitName(c.suit));
}

