#include <stdlib.h>
#include "omi.h"


int readInt(void)
{
    int value, ch;
    if (scanf("%d", &value) != 1) {
        if (feof(stdin)) {
            printf("\nInput ended. Exiting game.\n");
            exit(0);
        }
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
        return -1;
    }
    return value;
}


void sortHand(Player *p)
{
    int i, j;
    Card temp;
    for (i = 0; i < p->cardCount - 1; i++) {
        for (j = 0; j < p->cardCount - 1 - i; j++) {
            int a = p->hand[j].suit * NUM_RANKS + p->hand[j].rank;
            int b = p->hand[j + 1].suit * NUM_RANKS + p->hand[j + 1].rank;
            if (a > b) {
                temp = p->hand[j];
                p->hand[j] = p->hand[j + 1];
                p->hand[j + 1] = temp;
            }
        }
    }
}

void displayHand(const Player *p)
{
    int i;
    char buf[40];
    printf("Your cards:\n");
    for (i = 0; i < p->cardCount; i++) {
        cardToString(p->hand[i], buf);
        printf("  %d) %s\n", i + 1, buf);
    }
}

int hasSuit(const Player *p, int suit)
{
    int i;
    for (i = 0; i < p->cardCount; i++) {
        if (p->hand[i].suit == suit)
            return 1;
    }
    return 0;
}


int isValidMove(const Player *p, int idx, int leadSuit)
{
    if (idx < 0 || idx >= p->cardCount)
        return 0;
    if (leadSuit != NO_SUIT && hasSuit(p, leadSuit) && p->hand[idx].suit != leadSuit)
        return 0;
    return 1;
}

//player must choose a valid card and trump
int getHumanMove(const Player *p, int leadSuit)
{
    int choice;
    while (1) {
        printf("Choose a card (1-%d): ", p->cardCount);
        choice = readInt() - 1;
        if (choice < 0 || choice >= p->cardCount) {
            printf("Invalid number. Try again.\n");
        } else if (!isValidMove(p, choice, leadSuit)) {
            printf("You must follow suit (%s). Try again.\n", suitName(leadSuit));
        } else {
            return choice;
        }
    }
}


int selectTrumpHuman(const Player *p)
{
    int choice;
    printf("\nYou choose the trump suit. Your first four cards:\n");
    displayHand(p);
    while (1) {
        printf("Select trump:  1) Clubs  2) Diamonds  3) Hearts  4) Spades : ");
        choice = readInt();
        switch (choice) {
            case 1: return 0;
            case 2: return 1;
            case 3: return 2;
            case 4: return 3;
            default: printf("Invalid choice.Choose from 1-4.\n");
        }
    }
}


Card playCard(Player *p, int idx)
{
    int i;
    Card c = p->hand[idx];
    for (i = idx; i < p->cardCount - 1; i++)
        p->hand[i] = p->hand[i + 1];
    p->cardCount--;
    return c;
}
