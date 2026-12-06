#ifdef OMI_H
#define OMI_H
#include<stdio.h>

//defining the coonstants
#define NUM_PLAYERS 4
#define NUM_SUITS 4
#define NUM_RANKS 8
#define DECK_SIZE 32
#define HAND_SIZE 8
#define WIN_SCORE 10
#define NO_SUIT -1
#define LOG_FILE "omilog.txt"


#define HUMAN 0
#define OPPONENT_1 1
#define PARTNER 2
#define OPPONENT 3


typedef struct
{
	int suit;
	int rank;
}card;

typrdef struct
{
	card hand[HAND_SIZE];
	int cardCount;
	int team;
	cahr name[40];
}player;

typedef struct
{
	Card cards[NUM_PLAYERS];
	int players[NUM_PLAYERS];
	int count;
}Trick;

typedef struct
{
	Player players[NUM_PLAYERS];
	Card deck[DECK_SIZE];
	int trumpSuit;
	int trumpSelector;
	int teamScore[2];
	int tricksWon[2];
	int dealNumber;
	int specialDeal;
}Game;

//shuffling and dealing the cards
void initializeDeck(Card deck[]);
void shuffleDeck(card deck[]);
void dealCards(card deck[],Player players[],int *deckPos, int perPlayer);
const char *suitName(int suit);
const char *rankName(int rank);
void cardToString(Card c,char *buf);


// player and computer teammates config
int readInt(void);
void sortHand(Player *p);
void displayHand(const player *p);
int hasSuit(const player *p,int suit);
int isValidMove(const Player *p,int idx,int leadsuit);
int getHumanMove(const Player*p,int leadsuit);
int selectTrumpHuman(const Player *P);
Card playCard(Player *p,int idx);

int generateVaildMoves(const Player *p,int leadSuit,int moves[]);
int chooseTrumpComputer(const Player *p);
int computerPartnerMove(const Game *g, int playerIdx, const Trick *t);
int computerOpponentMove(const Game *g,int playerIdx, const Trick *t);


int teamOf(int playerIdx);
int cardPower(Card c,int leadsuit, int trump);
int currentWinnerPos(const Trick *t, int trump);
int findTrickWinnerPos(const Trick *t, int trump);
int playTrick(Game *g, int leader);

//scores
void calculateScores(Game *g);
void playDeal(Game *g);
void intializeGame(Game *g);

// for the log file
void startLog(void);
void logEvent(const char *message);
#endif

