#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Date {
    int month;
    int year;
};

struct Medicine {
    char medicineName[40];
    int  quantityAvailable;
    float unitPrice;
    int  reorderLevel;
    struct Date expiry;
};

int sameName(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower(a[i]) != tolower(b[i]))
            return 0;
        i++;
    }
    if (a[i] == '\0' && b[i] == '\0')
        return 1;
    return 0;
}

int findMedicine(struct Medicine *arr, int n, char name[]) {
    for (int i = 0; i < n; i++) {
        if (sameName(arr[i].medicineName, name))
            return i;
    }
    return -1;
}

void printMedicine(struct Medicine *m) {
    printf("%-20s Qty: %-5d Price: Rs.%-8.2f Reorder: %-4d Expiry: %02d/%d  Value: Rs.%.2f\n",
           m->medicineName, m->quantityAvailable, m->unitPrice, m->reorderLevel,
           m->expiry.month, m->expiry.year, m->quantityAvailable * m->unitPrice);
}

void printInventory(struct Medicine *arr, int n) {
    printf("\n======= INVENTORY =======\n");
    if (n == 0) {
        printf("Empty.\n");
        return;
    }
    for (int i = 0; i < n; i++)
        printMedicine(&arr[i]);
}

int main() {
    struct Medicine *arr = NULL;
    int n = 0;
    int choice;

    do {
        printf("\n1.Add  2.Remove  3.Sell  4.Restock  5.Search");
        printf("\n6.Low stock  7.Expiry check  8.Value report  9.Show all  0.Exit: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char name[40];
            printf("Medicine name: ");
            scanf(" %[^\n]", name);

            if (findMedicine(arr, n, name) != -1) {
                printf("Rejected: this medicine already exists.\n");
            } else {
                n++;
                arr = realloc(arr, n * sizeof(struct Medicine));
                struct Medicine *m = &arr[n - 1];

                strcpy(m->medicineName, name);
                printf("Quantity: ");        scanf("%d", &m->quantityAvailable);
                printf("Unit price: ");      scanf("%f", &m->unitPrice);
                printf("Reorder level: ");   scanf("%d", &m->reorderLevel);

                do {
                    printf("Expiry month (1-12) and year: ");
                    scanf("%d %d", &m->expiry.month, &m->expiry.year);
                } while (m->expiry.month < 1 || m->expiry.month > 12);

                printf("Medicine added.\n");
            }
        }
        else if (choice == 2) {
            char name[40];
            printf("Medicine to remove: ");
            scanf(" %[^\n]", name);
            int pos = findMedicine(arr, n, name);

            if (pos == -1) {
                printf("Not found.\n");
            } else {
                for (int i = pos; i < n - 1; i++)
                    arr[i] = arr[i + 1];
                n--;
                if (n == 0) {
                    free(arr);
                    arr = NULL;
                } else {
                    arr = realloc(arr, n * sizeof(struct Medicine));
                }
                printf("Removed.\n");
            }
        }
        else if (choice == 3) {
            char name[40];
            int qty;
            printf("Medicine to sell: ");
            scanf(" %[^\n]", name);
            int pos = findMedicine(arr, n, name);

            if (pos == -1) {
                printf("Not found.\n");
            } else {
                printf("Quantity to sell: ");
                scanf("%d", &qty);

                if (qty < 1) {
                    printf("Invalid quantity.\n");
                } else if (qty > arr[pos].quantityAvailable) {
                    printf("Rejected: only %d in stock.\n", arr[pos].quantityAvailable);
                } else {
                    arr[pos].quantityAvailable -= qty;
                    printf("Bill: %d x Rs. %.2f = Rs. %.2f\n", qty, arr[pos].unitPrice,
                           qty * arr[pos].unitPrice);
                }
            }
        }
        else if (choice == 4) {
            char name[40];
            int qty;
            printf("Medicine to restock: ");
            scanf(" %[^\n]", name);
            int pos = findMedicine(arr, n, name);

            if (pos == -1) {
                printf("Not found.\n");
            } else {
                printf("Quantity to add: ");
                scanf("%d", &qty);
                if (qty < 1) {
                    printf("Invalid quantity.\n");
                } else {
                    arr[pos].quantityAvailable += qty;
                    printf("New stock: %d\n", arr[pos].quantityAvailable);
                }
            }
        }
        else if (choice == 5) {
            char name[40];
            printf("Medicine to search: ");
            scanf(" %[^\n]", name);
            int pos = findMedicine(arr, n, name);

            if (pos == -1)
                printf("Not found.\n");
            else
                printMedicine(&arr[pos]);
        }
        else if (choice == 6) {
            int found = 0;
            for (int i = 0; i < n; i++) {
                if (arr[i].quantityAvailable < arr[i].reorderLevel) {
                    printf("LOW STOCK: %s (have %d, reorder level %d)\n",
                           arr[i].medicineName, arr[i].quantityAvailable, arr[i].reorderLevel);
                    found = 1;
                }
            }
            if (found == 0)
                printf("No medicine is low on stock.\n");
        }
        else if (choice == 7) {
            int month, year;
            printf("Current month and year: ");
            scanf("%d %d", &month, &year);
            int nowMonths = year * 12 + month;

            int found = 0;
            for (int i = 0; i < n; i++) {
                int expMonths = arr[i].expiry.year * 12 + arr[i].expiry.month;

                if (expMonths < nowMonths) {
                    printf("EXPIRED: %s (%02d/%d)\n", arr[i].medicineName,
                           arr[i].expiry.month, arr[i].expiry.year);
                    found = 1;
                } else if (expMonths <= nowMonths + 3) {
                    printf("EXPIRING SOON: %s (%02d/%d)\n", arr[i].medicineName,
                           arr[i].expiry.month, arr[i].expiry.year);
                    found = 1;
                }
            }
            if (found == 0)
                printf("Nothing expired or expiring soon.\n");
        }
        else if (choice == 8) {
            if (n == 0) {
                printf("Inventory is empty.\n");
            } else {
                float total = 0;
                struct Medicine *highest = &arr[0];

                for (int i = 0; i < n; i++) {
                    struct Medicine *p = &arr[i];
                    float value = p->quantityAvailable * p->unitPrice;
                    total += value;

                    if (value > highest->quantityAvailable * highest->unitPrice)
                        highest = p;
                }
                printf("Total inventory value: Rs. %.2f\n", total);
                printf("Highest stock value: %s (Rs. %.2f)\n", highest->medicineName,
                       highest->quantityAvailable * highest->unitPrice);
            }
        }
        else if (choice == 9) {
            printInventory(arr, n);
        }
    } while (choice != 0);

    printInventory(arr, n);
    free(arr);
    return 0;
}