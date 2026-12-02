#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ECONOMY_FLEET 3
#define SEDAN_FLEET   2
#define LUXURY_FLEET  1

struct Rental {
    char  customerName[50];
    char  carType;
    int   duration;
    char  unit;
    float totalCost;

    int   hours;
    float rate;
    int   discountPercent;
    float discountAmount;
    float tax;
};

int getFleetSize(char type) {
    if (type == 'E') return ECONOMY_FLEET;
    if (type == 'S') return SEDAN_FLEET;
    return LUXURY_FLEET;
}

int countType(struct Rental *arr, int n, char type) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i].carType == type)
            count++;
    }
    return count;
}

void calculateCost(struct Rental *r) {
    if (r->unit == 'H')
        r->hours = r->duration;
    else
        r->hours = r->duration * 24;


    if (r->carType == 'E') {
        if (r->unit == 'H'){
            r->rate = 500;
        }else{
            r->rate = 8000;
        }
    } else if (r->carType == 'S') {
        if (r->unit == 'H') {
            r->rate = 800;
        }else{                
            r->rate = 12000;
        }
    } else {
        if (r->unit == 'H') {
            r->rate = 1500;
        }else{                
            r->rate = 20000;
        }
    }

    float basePrice = r->duration * r->rate;

    if (r->hours > 168)
        r->discountPercent = 10;
    else if (r->hours > 72)
        r->discountPercent = 5;
    else
        r->discountPercent = 0;

    r->discountAmount = basePrice * r->discountPercent / 100;
    float afterDiscount = basePrice - r->discountAmount;

    r->tax = afterDiscount * 0.16;
    r->totalCost = afterDiscount + r->tax;
}

void printInvoice(struct Rental *r) {
    printf("\n--------- INVOICE ---------\n");
    printf("Customer : %s\n", r->customerName);

    if (r->carType == 'E')      printf("Car type : Economy\n");
    else if (r->carType == 'S') printf("Car type : Sedan\n");
    else                        printf("Car type : Luxury\n");

    if (r->unit == 'H')
        printf("Duration : %d hour(s)\n", r->duration);
    else
        printf("Duration : %d day(s)\n", r->duration);

    printf("Rate     : Rs. %.2f per %s\n", r->rate, r->unit == 'H' ? "hour" : "day");
    printf("Discount : %d%% (Rs. %.2f)\n", r->discountPercent, r->discountAmount);
    printf("Tax 16%% : Rs. %.2f\n", r->tax);
    printf("TOTAL    : Rs. %.2f\n", r->totalCost);
    printf("---------------------------\n");
}

int main() {
    struct Rental *arr = NULL;
    int n = 0;
    int choice;

    do {
        printf("\n1.New rental  2.End of day report  0.Exit: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char type;
            do {
                printf("Car type (E = Economy, S = Sedan, L = Luxury): ");
                scanf(" %c", &type);
                type = toupper(type);
            } while (type != 'E' && type != 'S' && type != 'L');

            if (countType(arr, n, type) >= getFleetSize(type)) {
                printf("Sorry, no car of this type is available.\n");
            } else {
                n++;
                arr = realloc(arr, n * sizeof(struct Rental));
                struct Rental *r = &arr[n - 1];

                r->carType = type;
                printf("Customer name: ");
                scanf(" %[^\n]", r->customerName);

                do {
                    printf("Unit (H = hours, D = days): ");
                    scanf(" %c", &r->unit);
                    r->unit = toupper(r->unit);
                } while (r->unit != 'H' && r->unit != 'D');

                do {
                    printf("Duration: ");
                    scanf("%d", &r->duration);
                } while (r->duration < 1);

                calculateCost(r);
                printf("Rental saved. Total payable: Rs. %.2f\n", r->totalCost);
            }
        }
        else if (choice == 2) {
            if (n == 0) {
                printf("No rentals today.\n");
            } else {
                for (int i = 0; i < n; i++)
                    printInvoice(&arr[i]);

                int totalHours = 0;
                float totalRevenue = 0;
                float revEconomy = 0, revSedan = 0, revLuxury = 0;
                struct Rental *longest = &arr[0];

                for (int i = 0; i < n; i++) {
                    struct Rental *p = &arr[i];

                    totalHours += p->hours;
                    totalRevenue += p->totalCost;

                    if (p->hours > longest->hours)
                        longest = p;

                    if (p->carType == 'E')      revEconomy += p->totalCost;
                    else if (p->carType == 'S') revSedan += p->totalCost;
                    else                        revLuxury += p->totalCost;
                }

                printf("\n======= DAY SUMMARY =======\n");
                printf("Total rental time : %d hours\n", totalHours);
                printf("Longest rental    : %s (%d hours)\n", longest->customerName, longest->hours);
                printf("Average duration  : %.2f hours\n", (float)totalHours / n);
                printf("Total revenue     : Rs. %.2f\n", totalRevenue);
                printf("Economy revenue   : Rs. %.2f\n", revEconomy);
                printf("Sedan revenue     : Rs. %.2f\n", revSedan);
                printf("Luxury revenue    : Rs. %.2f\n", revLuxury);

                printf("\nCost per customer:\n");
                for (int i = 0; i < n; i++)
                    printf("  %s : Rs. %.2f\n", arr[i].customerName, arr[i].totalCost);
            }
        }
    } while (choice != 0);

    free(arr);
    return 0;
}