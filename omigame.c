#include "omi.h"


int teamOf(int playerIdx)
{
    return playerIdx % 2;
}


int cardPower(Card c, int leadSuit, int trump)
{
    if (c.suit == trump)
        return 100 + c.rank;
    if (c.suit == leadSuit)
        return 50 + c.rank;
    return c.rank;
}


int currentWinnerPos(const Trick *t, int trump)
{
    int i, best = 0;
    int lead = t->cards[0].suit;
    for (i = 1; i < t->count; i++) 
    {
        if (cardPower(t->cards[i], lead, trump) > cardPower(t->cards[best], lead, trump))
            best = i;
    }
    return best;
}


int findTrickWinner(const Trick *t, int trump)
{
    return t->players[currentWinnerPos(t, trump)];
}

void displayScores(const Game *g)
{
    printf("Score -> Team 1 (P1 & P3): %d | Team 2 (P2 & P4): %d\n",
           g->teamScore[0], g->teamScore[1]);
}


int playTrick(Game *g, int leader)
{
    Trick t;
    int k, pi, idx, lead, winner;
    char cs[40], msg[200];

    t.count = 0;
    for (k = 0; k < NUM_PLAYERS; k++) {
        pi = (leader + k) % NUM_PLAYERS;
        lead = (t.count > 0) ? t.cards[0].suit : NO_SUIT;

        if (pi == HUMAN) {
            int i;
            printf("\n--- Your turn | Trump: %s ---\n", suitName(g->trumpSuit));
            if (t.count > 0) {
                printf("On the table:\n");
                for (i = 0; i < t.count; i++)
	       	{
                    cardToString(t.cards[i], cs);
                    printf("  %s: %s\n", g->players[t.players[i]].name, cs);
                }
            }
	    else
	    {
                printf("You lead this trick.\n");
            }
            displayHand(&g->players[HUMAN]);
            idx = getHumanMove(&g->players[HUMAN], lead);
        } 
	else if (pi == PARTNER)
       	{
            idx = computerPartnerMove(g, pi, &t);
        }
       	else
       	{
            idx = computerOpponentMove(g, pi, &t);
        }

        t.cards[t.count] = playCard(&g->players[pi], idx);
        t.players[t.count] = pi;
        t.count++;

        cardToString(t.cards[t.count - 1], cs);
        printf("%s plays %s\n", g->players[pi].name, cs);
        sprintf(msg, "Play: %s plays %s", g->players[pi].name, cs);
        logEvent(msg);
    }
    winner = findTrickWinner(&t, g->trumpSuit);
    printf(">> %s wins the trick.\n", g->players[winner].name);
    sprintf(msg, "Trick winner: %s (Team %d)", g->players[winner].name, teamOf(winner) + 1);
    logEvent(msg);
    return winner;
}

void calculateScores(Game *g)
{
    char msg[200];
    int winTeam, selectorTeam, points;

    sprintf(msg, "Deal %d tricks: Team 1 = %d, Team 2 = %d",
            g->dealNumber, g->tricksWon[0], g->tricksWon[1]);
    logEvent(msg);
    printf("\nDeal %d tricks: Team 1 = %d, Team 2 = %d\n",
           g->dealNumber, g->tricksWon[0], g->tricksWon[1]);

    if (g->tricksWon[0] == g->tricksWon[1])
    {
        printf("The deal is a draw! The next deal is a special deal (2 points).\n");
        logEvent("Deal outcome: DRAW - next deal is a special scoring deal");
        g->specialDeal = 1;
        return;
    }

    winTeam = (g->tricksWon[0] > g->tricksWon[1]) ? 0 : 1;
    selectorTeam = teamOf(g->trumpSelector);

    if (g->specialDeal) {
        points = 2;
        g->specialDeal = 0;
    } 
    else if (winTeam == selectorTeam) {
        points = 1;
    }
    else 
    {
        points = 2;
    }

    g->teamScore[winTeam] += points;
    printf("Team %d wins the deal and earns %d point(s).\n", winTeam + 1, points);
    sprintf(msg, "Deal outcome: Team %d wins, +%d point(s)", winTeam + 1, points);
    logEvent(msg);
    sprintf(msg, "Score update: Team 1 = %d, Team 2 = %d", g->teamScore[0], g->teamScore[1]);
    logEvent(msg);
}


void playDeal(Game *g)
{
    int i, t, deckPos = 0, selector, leader, winner;
    char msg[200];

    g->dealNumber++;
    for (i = 0; i < NUM_PLAYERS; i++)
        g->players[i].cardCount = 0;
    g->tricksWon[0] = 0;
    g->tricksWon[1] = 0;

    initializeDeck(g->deck);
    shuffleDeck(g->deck);

    selector = g->trumpSelector;
    printf("\n>>>>>>>>>> DEAL %d %s\n<<<<<<<<<<",g->dealNumber, g->specialDeal ? "(SPECIAL) " : "");
    displayScores(g);
    sprintf(msg, "--- Deal %d%s ---", g->dealNumber, g->specialDeal ? " (special)" : "");
    logEvent(msg);

    
    dealCards(g->deck, g->players, &deckPos, 4);

    if (selector == HUMAN) 
    {
        sortHand(&g->players[HUMAN]);
        g->trumpSuit = selectTrumpHuman(&g->players[HUMAN]);
    }
    else
    {
        g->trumpSuit = chooseTrumpComputer(&g->players[selector]);
    }
    printf("%s selects %s as trump.\n", g->players[selector].name, suitName(g->trumpSuit));
    sprintf(msg, "Trump selected by %s: %s", g->players[selector].name, suitName(g->trumpSuit));
    logEvent(msg);

    
    dealCards(g->deck, g->players, &deckPos, 4);
    for (i = 0; i < NUM_PLAYERS; i++)
        sortHand(&g->players[i]);

    leader = selector;
    for (t = 0; t < HAND_SIZE; t++) 
    {
        sprintf(msg, "Trick %d (led by %s)", t + 1, g->players[leader].name);
        logEvent(msg);
        winner = playTrick(g, leader);
        g->tricksWon[teamOf(winner)]++;
        leader = winner;
    }

    calculateScores(g);
    displayScores(g);
    g->trumpSelector = (selector + 1) % NUM_PLAYERS;
}

void initializeGame(Game *g)
{
    int i;
    g->teamScore[0] = g->teamScore[1] = 0;
    g->tricksWon[0] = g->tricksWon[1] = 0;
    g->dealNumber = 0;
    g->specialDeal = 0;
    g->trumpSelector = HUMAN;
    g->trumpSuit = NO_SUIT;

    sprintf(g->players[HUMAN].name, "Player 1 (You)");
    sprintf(g->players[OPPONENT_1].name, "Player 2 (Computer Opponent 1)");
    sprintf(g->players[PARTNER].name, "Player 3 (Computer Partner)");
    sprintf(g->players[OPPONENT_2].name, "Player 4 (Computer Opponent 2)");
    for (i = 0; i < NUM_PLAYERS; i++) {
        g->players[i].team = teamOf(i);
        g->players[i].cardCount = 0;
    }
}
