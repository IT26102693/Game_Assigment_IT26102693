#include<stdio.h>
#include<time.h>
#include"omi.h"

int main (void)
{
	Game game;
	int wiinner;
	char msg[200];

	srand((unsigned int)time(NULL));
	initializeGame(&game);
	startLog();
        printf("OMI TRUMPS CARD GAME\n");
	printf("You(p1) and Partner(p3) is one team and p2,p4 are opponents\n");
	printf("Frist team to %d pionts wins \n",WIN_SCORE);
	logEvent("match started");

	while(game.teamScore[0]< WIN_SCORE && game.teamScore[1] < WIN_SCORE) 
	{
		playDeal(&game);
	}
		winner=(game.teamScore[0] >= WIN_SCORE) ? 0:1;
	printf(">>>>>GAME OVER!!!<<<<<\n");
	printf("Team %d wins the match! Final score : Team 1=%d,Team 2=%d\n",winner +1,game.teamScore[0],game.teamScore[1]);
	if (winner ==0)
		printf("You win the game Conratulations!!\n");
	else
		printf("You lose the  game opponents won :(");
	
	sprintf(msg,"Match result is Team %d wins. Score  Team 1:%d , Team 2:%d",winner +1,game.teamScore[0],game.teamScore[1]);
	logEvents(msg);
	printf("Game log is saved at %s\n",LOG_FILE);
	return 0;
}
