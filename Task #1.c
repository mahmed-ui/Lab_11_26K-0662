#include <stdio.h>

typedef struct {
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
} LoyaltyCard;

void printCard(LoyaltyCard c) {
    printf("============================\n");
    printf("   BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}

void addCups(LoyaltyCard *c, int cups, float pricePerCup) {
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main() {
    LoyaltyCard c1,c2;

    printf("Enter details for card 1\n");
    printf("Name: ");        scanf(" %[^\n]", c1.customerName);
    printf("Card number: "); scanf("%d", &c1.cardNumber);
    printf("Cups bought: "); scanf("%d", &c1.cupsBought);
    printf("Total spent: "); scanf("%f", &c1.totalSpent);

    printf("\nEnter details for card 2\n");
    printf("Name: ");        scanf(" %[^\n]", c2.customerName);
    printf("Card number: "); scanf("%d", &c2.cardNumber);
    printf("Cups bought: "); scanf("%d", &c2.cupsBought);
    printf("Total spent: "); scanf("%f", &c2.totalSpent);

    if (c1.cupsBought > c2.cupsBought){
        printf("\n%s bought more cups.\n", c1.customerName);
    }else if (c2.cupsBought > c1.cupsBought){
        printf("\n%s bought more cups.\n", c2.customerName);
    }else{
        printf("\nBoth customers bought the same number of cups.\n");
    }

    printf("\n");
    printCard(c1);
    printf("\n");
    printCard(c2);


    float avg1 = (c1.cupsBought > 0) ? c1.totalSpent / c1.cupsBought : 0;
    float avg2 = (c2.cupsBought > 0) ? c2.totalSpent / c2.cupsBought : 0;
    printf("\nAverage per cup: %s = Rs. %.2f, %s = Rs. %.2f\n",
           c1.customerName, avg1, c2.customerName, avg2);


    LoyaltyCard *cards[2] = { &c1, &c2 };
    for (int i = 0; i < 2; i++) {
        printf("%s tier: ", cards[i]->customerName);
        switch (cards[i]->cupsBought / 5) {
            case 0: case 1:           printf("Bronze\n");   break;
            case 2: case 3: case 4:   printf("Silver\n");   break;
            case 5: case 6: case 7:
            case 8: case 9:           printf("Gold\n");     break;
            default:                  printf("Platinum\n"); break;
        }
    }


    float price1, price2;
    int extra1, extra2;
    printf("\nCups to add for %s and price per cup: ", c1.customerName);
    scanf("%d %f", &extra1, &price1);
    addCups(&c1, extra1, price1);

    printf("Cups to add for %s and price per cup: ", c2.customerName);
    scanf("%d %f", &extra2, &price2);
    addCups(&c2, extra2, price2);


    for (int i = 0; i < 2; i++) {
        int pool = cards[i]->cupsBought;
        int totalBonus = 0;
        while (pool >= 10) {
            int bonus = pool / 10;
            totalBonus += bonus;
            pool = (pool % 10) + bonus;
        }
        cards[i]->cupsBought += totalBonus;
        printf("%s got %d bonus cups.\n", cards[i]->customerName, totalBonus);
    }

    
    printf("\n");
    printCard(c1);
    printf("\n");
    printCard(c2);

    return 0;
}