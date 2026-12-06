#include<omi.h>

int teamOf(int playerIdx);
{
	return playerIdx % 2
}


int cardPower(Card c,int leadSuit, int trump)
{
	if(c.suit == trump)
		return 100+c.rank;
	if(c.suit == leadSuit)
		return 50+c.rank;
	return c.rank;
}

int currentWinnerPos(const Trick *t,int trump)
{
	int i,best =0;
	int lead = t->cards[0].suit;
	for (i=1;i<t->count;i++)
	{
		if(cardPower(t->cards[i],lead,trump)cardPower(t->cards[best],lead,trump))
		{
			best =i;
		}
	}
	return best;
}

int findTrickWinner(const Trick *t,int trump)
{
	return t->players[currentWinnerPos(t,trump)];
}

//score display 
void displayScores(const Game*g)
{
	printf("Score :Team 1 (p1 &p3) :%d | Team 2 (p2 & p3) : %d\n",g->teamScore[0],g->teamScore[1]);
}


int playTrick(game *g,int leader)
{
	Trick t;
	int k,pi,idx,lead,winner;
	cahr cs[40],msg[200];

	t.count=0;
	for (k=0;k<NUM_PLAYERS;k++)
	{
		pi = (leader + k) % NUM_PLAYERS;
		lead =(t.count>0) ? t.cards[0].suit: NO_SUIT;
		if(pi==HUMAN)
		{
			int i;
			printf("\n PLAYER 1 TURN! TRUMP IS : %s\n",suitName(g->trumpSuit));
			if (t.count>0)
			{
				printf("On the table:\n");
				for (i=0;i<t.count;i++)
				{
	 				cardToString(t.cards[i],cs);
					printf("%s : %s\n",g->players[t.players[i]].name,cs);
				}
				else
				{
					printf("You lead this trick!\n");
				}
				displayHand(&g->players[HUMAN]);
				idx= getHumanMove(&g->players[HUMAN],lead);
			}
			else if (pi==PARTNER)
			{
				idx=computerPartnerMove(g,pi,&t);
			}
			else
			{
				idx=computerOpponentsMove(g,pi&t);
			}

			t.cards[t.count]= playCard(&g->players[pi],idx);
			t.players[t.count]=pi;
			t.count++;

			cardtoString(t.cards[t.count-1],cs);
			printf("%s plays %s\n",g->players[pi].name,cs);
			sprintf(msg,"Play:%s plays %s",g->players[pi].anme.cs);
			logEvent(msg);

			//decide the winne of the hand
		        winner = findTrickWinner(&t, g->trumpSuit);
                        printf(">> %s wins the trick.\n", g->players[winner].name);
                        sprintf(msg, "Trick winner: %s (Team %d)", g->players[winner].name, teamOf(winner) + 1);
                        logEvent(msg);
                        return winner;
}
		
