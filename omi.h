#ifndef OMI_H
#define OMI_H

#include <stdio.h>
#include <stdlib.h>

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
#define OPPONENT_2 3

typedef struct
{
    int suit;
    int rank;
} Card;

typedef struct
{
    Card hand[HAND_SIZE];
    int cardCount;
    int team;
    char name[40];
} Player;

typedef struct
{
    Card cards[NUM_PLAYERS];
    int players[NUM_PLAYERS];
    int count;
} Trick;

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
} Game;


void initializeDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void dealCards(Card deck[], Player players[], int *deckPos, int perPlayer);
const char *suitName(int suit);
const char *rankName(int rank);
void cardToString(Card c, char *buf);


int readInt(void);
void sortHand(Player *p);
void displayHand(const Player *p);
int hasSuit(const Player *p, int suit);
int isValidMove(const Player *p, int idx, int leadSuit);
int getHumanMove(const Player *p, int leadSuit);
int selectTrumpHuman(const Player *p);
Card playCard(Player *p, int idx);


int generateValidMoves(const Player *p, int leadSuit, int moves[]);
int chooseTrumpComputer(const Player *p);
int computerPartnerMove(const Game *g, int playerIdx, const Trick *t);
int computerOpponentMove(const Game *g, int playerIdx, const Trick *t);


int teamOf(int playerIdx);
int cardPower(Card c, int leadSuit, int trump);
int currentWinnerPos(const Trick *t, int trump);
int findTrickWinner(const Trick *t, int trump);
void displayScores(const Game *g);
int playTrick(Game *g, int leader);
void calculateScores(Game *g);
void playDeal(Game *g);
void initializeGame(Game *g);


void startLog(void);
void logEvent(const char *message);

#endif



