#include <stdio.h>
#include <ctype.h>

struct Address   { char street[40]; char city[30]; char postalCode[10]; };
struct TimeStamp { int hour; int minute; int second; };
struct PizzaOrder {
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void readOrder(struct PizzaOrder *o) {
    printf("Order ID: ");          scanf("%d", &o->orderID);
    printf("Customer name: ");     scanf(" %[^\n]", o->customerName);
    printf("Street: ");            scanf(" %[^\n]", o->address.street);
    printf("City: ");              scanf(" %[^\n]", o->address.city);
    printf("Postal code: ");       scanf(" %s", o->address.postalCode);
    printf("Order time (h m s): "); scanf("%d %d %d", &o->orderTime.hour,&o->orderTime.minute, &o->orderTime.second);
    printf("Pizza size (S/M/L): "); scanf(" %c", &o->pizzaSize);
    printf("Price: ");             scanf("%f", &o->price);
}

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b) {
    struct PizzaOrder temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b) {
    printf("\n%-15s %-20s %-20s\n", "Field", "Order A", "Order B");
    printf("%-15s %-20d %-20d\n", "Order ID", a->orderID, b->orderID);
    printf("%-15s %-20s %-20s\n", "Customer", a->customerName, b->customerName);
    printf("%-15s %-20s %-20s\n", "Street", a->address.street, b->address.street);
    printf("%-15s %-20s %-20s\n", "City", a->address.city, b->address.city);
    printf("%-15s %-20s %-20s\n", "Postal code", a->address.postalCode, b->address.postalCode);
    printf("%-15s %02d:%02d:%02d            %02d:%02d:%02d\n", "Order time",
           a->orderTime.hour, a->orderTime.minute, a->orderTime.second,
           b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("%-15s %02d:%02d:%02d            %02d:%02d:%02d\n", "Delivery time",
           a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second,
           b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("%-15s %-20c %-20c\n", "Size", a->pizzaSize, b->pizzaSize);
    printf("%-15s %-20.2f %-20.2f\n", "Price", a->price, b->price);
}

int main() {
    struct PizzaOrder o1, o2;

    printf("--- Order 1 ---\n"); readOrder(&o1);
    printf("\n--- Order 2 ---\n"); readOrder(&o2);

    int i = 0;
    char *c1 = o1.address.city, *c2 = o2.address.city;
    for (i = 0; c1[i] != '\0' && c2[i] != '\0'; i++) {
        if (tolower(c1[i]) != tolower(c2[i]))
            break;
    }
    char x = tolower(c1[i]), y = tolower(c2[i]);
    if (x < y)       printf("\n%s comes first alphabetically.\n", c1);
    else if (y < x)  printf("\n%s comes first alphabetically.\n", c2);
    else             printf("\nBoth cities are the same.\n");

    struct PizzaOrder *orders[2] = { &o1, &o2 };
    for (int k = 0; k < 2; k++) {
        int j = 0, valid = 1;
        while (orders[k]->address.postalCode[j] != '\0') {
            if (!isdigit((unsigned char)orders[k]->address.postalCode[j])) {
                valid = 0;
                break;
            }
            j++;
        }
        if (!valid) printf("Order %d postal code: Invalid\n", k + 1);
    }

    int s1 = o1.orderTime.hour * 3600 + o1.orderTime.minute * 60 + o1.orderTime.second;
    int s2 = o2.orderTime.hour * 3600 + o2.orderTime.minute * 60 + o2.orderTime.second;
    if (s1 < s2)      printf("Order 1 was placed earlier.\n");
    else if (s2 < s1) printf("Order 2 was placed earlier.\n");
    else              printf("Both orders were placed at the same time.\n");

    printf("\nBefore swap: %s, %s\n", o1.customerName, o2.customerName);
    swapOrders(&o1, &o2);
    printf("After swap:  %s, %s\n", o1.customerName, o2.customerName);

    int mins;
    do {
        printf("\nMinutes to add (1-120): ");
        scanf("%d", &mins);
    } while (mins < 1 || mins > 120);

    for (int k = 0; k < 2; k++) {
        struct PizzaOrder *o = orders[k];
        o->deliveryTime = o->orderTime;
        o->deliveryTime.minute += mins;
        while (o->deliveryTime.minute >= 60) {
            o->deliveryTime.minute -= 60;
            o->deliveryTime.hour += 1;
        }
        if (o->deliveryTime.hour >= 24) {
            o->deliveryTime.hour -= 24;
            printf("Order %d: Next day delivery\n", k + 1);
        }
    }

    printComparison(&o1, &o2);

    struct PizzaOrder *highest = &o1;
    float diff = 0;
    for (int k = 1; k < 2; k++) {
        if (orders[k]->price > highest->price)
            highest = orders[k];
    }
    diff = (o1.price > o2.price) ? o1.price - o2.price : o2.price - o1.price;
    printf("\nHighest price: %s (Rs. %.2f), difference: Rs. %.2f\n",
           highest->customerName, highest->price, diff);

    return 0;
}