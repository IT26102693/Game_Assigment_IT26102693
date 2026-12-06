#include"omi.h"
int generateValidMoves(const Player *p,int leadSuit,int moves[])
{
	int i,n=0;
	int mustFollow=(leadSuit !=NO_SUIT && hasSuit(p,leadSuit));
        for (i=0;i<p->cardCount;i++)
	{
		if (!mustFollow || p->hand[i].suit == leadSuit)
			moves[n++]=i;
	}
	return n;
}

//for thr computers players
int chooseTrumpComputer(const Player*p)
{
	int count[NUM_SUITS]={0,0,0,0};
	int sum[NUM_SUITS]={0,0,0,0};
	int i,s,best=0;
	for (i=0;i<p->cardCount;i++)
	{
		count[p->hand[i].suit]++;
		sum[p->hand[i].suit]+=p->hand[i].rank;
	}
	for (s=1;s<NUM_SUITS;s++)
	{
		if(count[s]>count[best] || (count[s]==count[best] && sum[s]>sum[best]))
			best=s;
	}
	return best;
}

//weakest hand
static int weakestMove(const Player *p,const int moves[],int n,int lead,int trump)
{
	int i,best=moves[0];
	for (i=1;i<n;i++)
	{
		if(cardPower(p->hand[moves[i]],lead,trump) < cardPower(p->hand[best],lead,trump))
			best=moves[i];
	}
	return best;
}

//cheapest vaild card
static int cheapestWinningMove(const Player *p,const int moves[],int n,Card winning,int lead,int trump)
{
	int i,best = -1;
	for (i=0;i<n;i++)
	{
		int power =cardPower(p->hand[moves[i]],lead,trump);
		if(power > cardPower(winning,lead,trump))
		{
			if(best==-1 || power <  cardPower(p->hand[best],lead,trump))
				best = moves[i];
		}
	}
	return best;
}

static int countTrumps(const Player *p,int trump)
{
	int i,n=0;
	for (i=0;i < p->cardCount;i++)
        {
		if(p->hand[i].suit == trump)
			n++;
	}
	return n;
}

//For the high3est non trump card in hand of players
static int highestNonTrump(const Player *p,int trump)
{
	int i,best =-1;
	for (i=0;i < p->cardCount;i++)
	{
		if (p->hand[i].suit !=trump)
		{
			if (best==-1 || p->hand[i].rank > p->hand[best].rank)
				best=i;
		}
	}
	if(best ==-1)
	{
		best =0;
                for (i=1;i < p->cardCount;i++)
		{
			if (p->hand[i].rank> p->hand[best].rank)
			best = i;
		}
	}
return best;
}

//partner of the human
int computerPartnerMove(const Game *g,int playerIdx,const Trick *t)
{
	const Player *p = &g->players[playerIdx];
	int moves[HAND_SIZE];
	int trump = g->trumpSuit;
	int lead,n,winPos,pick;

	if (t->count ==0)
		return highestNonTrump(p, trump);
	
	lead = t->cards[0].suit;
	n = generateValidMoves(p, lead ,moves);
	winPos = currentWinnerPos(t, trump);
        
	if(teamOf(t->players[winPos]) == p->team)
		return weakestMove(p, moves, n ,lead,trump);

	pick = cheapestWinningMove(p,moves,n,t->cards[winPos],lead,trump);
	if(pick !=-1)
		return pick;
	return weakestMove(p,moves,n,lead,trump);
}


//opponents of the human
int computerOpponentMove(const Game *g,int playerIdx,const Trick *t)
{
	const Player *p =&g->players[playerIdx];
	int moves[HAND_SIZE];
	int trump = g->trumpSuit;
	int lead,n,winPos,pick,i,best;

	if (t->count == 0)
	{
		if (countTrumps(p,trump)>=3)
		{
			best =-1;
			for (i=0;i< p->cardCount;i++)
			{
				if(p->hand[i].suit == trump && (best == -1 || p->hand[i].rank > p->hand[best].rank))
					best = i;
			}
			return best;
		}
		return highestNonTrump(p, trump);
	}
	
	lead = t->cards[0].suit;
	n = generateValidMoves(p,lead,moves);
	winPos = currentWinnerPos(t , trump);

	if (teamOf(t->players[winPos]) == p->team && t->count == NUM_PLAYERS -1)
	       return weakestMove(p,moves,n,lead,trump);
        pick= cheapestWinningMove(p, moves, n, t->cards[winPos], lead, trump);
        if(pick != -1)
	return pick;
return weakestMove(p, moves, n ,lead, trump);
}

















