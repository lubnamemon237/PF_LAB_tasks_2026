#include <stdio.h>
#include <string.h>

struct loyaltycard
{
	char customerName[30];
	int cardno;
	int cupsBought;
	float totalSpent;
};

void printCard(struct loyaltycard c)
{
	printf("Name:%s\n",c.customerName);
	printf("Card:%d\n",c.cardno);
	printf("Cups bought:%d\n",c.cupsBought);
	printf("Total spent:RS.%.2f\n",c.totalSpent);
}
void addCups(struct loyaltycard *c, int cups, float pricePerCup)
{
	c->cupsBought=c->cupsBought+cups;
	c->totalSpent=c->totalSpent+(cups*pricePerCup);
}
int main()
{
	struct loyaltycard card1,card2;
	printf("Enter first customer name: ");
	fgets(card1.customerName,30,stdin);
	card1.customerName[strcspn(card1.customerName,"\n")]='\0';
	printf("Enter card number: ");
	scanf("%d",&card1.cardno);
	printf("Enter total cups purchased: ");
	scanf("%d",&card1.cupsBought);
	printf("Enter total spent: ");
	scanf("%f",&card1.totalSpent);
	
	getchar();
	printf("Enter 2nd customer name: ");
	fgets(card2.customerName,30,stdin);
	card2.customerName[strcspn(card2.customerName,"\n")]='\0';
	printf("Enter card number: ");
	scanf("%d",&card2.cardno);
	printf("Enter total cups purchased: ");
	scanf("%d",&card2.cupsBought);
	printf("Enter total spent: ");
	scanf("%f",&card2.totalSpent);
	
	if(card1.cupsBought>card2.cupsBought)
	{
		printf("%s has purchased more cups\n",card1.customerName);
	}
	else if(card2.cupsBought>card1.cupsBought)
	{
		printf("%s has purchased more cups\n",card2.customerName);
	}
	else
	{
		printf("%s and %s have purchased equal cups\n",card1.customerName,card2.customerName);
	}
	printCard(card1);
	printCard(card2);
	if(card1.cupsBought<=0 || card2.cupsBought<=0)
	{
		printf("Invalid cups quantity\n");
	}
	else
	{
	float avg1=card1.totalSpent/card1.cupsBought;
	float avg2=card2.totalSpent/card2.cupsBought;
	
	printf("Avg for %s is %.2f\n",card1.customerName,avg1);
	printf("Avg for %s is %.2f\n",card2.customerName,avg2);
	
	int category1,category2;
	if(card1.cupsBought<10)
	{
		category1=1;
	}
	else if(card1.cupsBought<25)
	{
		category1=2;
	}
	else if(card1.cupsBought<50)
	{
		category1=3;
	}
	else
	{
		category1=4;
	}
	switch(category1)
	{
		case 1: printf("%s Tier:Bronze\n",card1.customerName);
		break;
		case 2: printf("%s Tier:Silver\n",card1.customerName);
		break;
		case 3: printf("%s Tier:Gold\n",card1.customerName);
		break;
		case 4: printf("%s Tier:Platinum",card1.customerName);
		break;
	}
	if(card2.cupsBought<10)
	{
		category2=1;
	}
	else if(card2.cupsBought<25)
	{
		category2=2;
	}
	else if(card2.cupsBought<50)
	{
		category2=3;
	}
	else
	{
		category2=4;
	}
	switch(category2)
	{
		case 1: printf("%s Tier:Bronze\n",card2.customerName);
		break;
		case 2: printf("%s Tier:Silver\n",card2.customerName);
		break;
		case 3: printf("%s Tier:Gold\n",card2.customerName);
		break;
		case 4: printf("%s Tier:Platinum",card2.customerName);
		break;
	}
	addCups(&card1,3,250);
	addCups(&card2,2,200);
	
	int bonus1=0;
	int eligible1=card1.cupsBought/10;
	while(bonus1>eligible1)
	{
		card1.cupsBought++;
		bonus1++;
	}
	int bonus2=0;
	int eligible2=card2.cupsBought/10;
	while(bonus1>eligible2)
	{
		card2.cupsBought++;
		bonus2++;
	}
	printf("\nUpdated Loyalty cards:\n");
	printCard(card1);
	printCard(card2);
	}
	
}
