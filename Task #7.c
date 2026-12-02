#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date {
    int day;
    int month;
    int year;
};

struct Checkout {
    char bookTitle[60];
    char memberID[10];
    struct Date checkoutTime;
    int returnDueDays;
    struct Date dueDate;
};

int isLeap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int month, int year) {
    if (month == 2) {
        if (isLeap(year))
            return 29;
        return 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11)
        return 30;
    return 31;
}

void nextDay(struct Date *d) {
    d->day++;
    if (d->day > daysInMonth(d->month, d->year)) {
        d->day = 1;
        d->month++;
        if (d->month > 12) {
            d->month = 1;
            d->year++;
        }
    }
}

int dateValue(struct Date d) {
    return d.year * 10000 + d.month * 100 + d.day;
}


void calculateDueDate(struct Checkout *c) {
    c->dueDate = c->checkoutTime;
    for (int i = 0; i < c->returnDueDays; i++)
        nextDay(&c->dueDate);
}

void readDate(struct Date *d) {
    int valid;
    do {
        printf("Enter date (day month year): ");
        scanf("%d %d %d", &d->day, &d->month, &d->year);

        valid = 1;
        if (d->year < 1 || d->month < 1 || d->month > 12)
            valid = 0;
        else if (d->day < 1 || d->day > daysInMonth(d->month, d->year))
            valid = 0;

        if (valid == 0)
            printf("Invalid date. Try again.\n");
    } while (valid == 0);
}

int countBooks(struct Checkout *arr, int n, char id[]) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].memberID, id) == 0)
            count++;
    }
    return count;
}

int main() {
    struct Checkout *arr = NULL;
    int n = 0;
    int choice;

    do {
        printf("\n1.Checkout  2.Return  3.Overdue list  4.Books per member  5.Show all  0.Exit: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char id[10];
            printf("Member ID: ");
            scanf("%9s", id);

            if (countBooks(arr, n, id) >= 3) {
                printf("Error: this member already has 3 books.\n");
            } else {
                n++;
                arr = realloc(arr, n * sizeof(struct Checkout));
                struct Checkout *c = &arr[n - 1];

                strcpy(c->memberID, id);
                printf("Book title: ");
                scanf(" %[^\n]", c->bookTitle);
                printf("Checkout date\n");
                readDate(&c->checkoutTime);
                printf("Return period in days: ");
                scanf("%d", &c->returnDueDays);

                calculateDueDate(c);
                printf("Due date: %02d/%02d/%d\n", c->dueDate.day, c->dueDate.month, c->dueDate.year);
            }
        }
        else if (choice == 2) {
            char id[10], title[60];
            printf("Member ID: ");
            scanf("%9s", id);
            printf("Book title: ");
            scanf(" %[^\n]", title);

            int pos = -1;
            for (int i = 0; i < n; i++) {
                if (strcmp(arr[i].memberID, id) == 0 && strcmp(arr[i].bookTitle, title) == 0) {
                    pos = i;
                    break;
                }
            }

            if (pos == -1) {
                printf("No such checkout found.\n");
            } else {
                for (int i = pos; i < n - 1; i++)
                    arr[i] = arr[i + 1];
                n--;
                if (n == 0) {
                    free(arr);
                    arr = NULL;
                } else {
                    arr = realloc(arr, n * sizeof(struct Checkout));
                }
                printf("Book returned.\n");
            }
        }
        else if (choice == 3) {
            struct Date today;
            printf("Today's date\n");
            readDate(&today);

            int found = 0;
            for (int i = 0; i < n; i++) {
                if (dateValue(today) > dateValue(arr[i].dueDate)) {
                    struct Date temp = arr[i].dueDate;
                    int late = 0;
                    while (dateValue(temp) < dateValue(today)) {
                        nextDay(&temp);
                        late++;
                    }
                    printf("%s | %s | due %02d/%02d/%d | %d days late | fine Rs. %d\n",
                           arr[i].bookTitle, arr[i].memberID,
                           arr[i].dueDate.day, arr[i].dueDate.month, arr[i].dueDate.year,
                           late, late * 20);
                    found = 1;
                }
            }
            if (found == 0)
                printf("No overdue books.\n");
        }
        else if (choice == 4) {
            for (int i = 0; i < n; i++) {
                int seenBefore = 0;
                for (int j = 0; j < i; j++) {
                    if (strcmp(arr[i].memberID, arr[j].memberID) == 0)
                        seenBefore = 1;
                }
                if (seenBefore == 0)
                    printf("Member %s has %d book(s)\n",
                           arr[i].memberID, countBooks(arr, n, arr[i].memberID));
            }
            if (n == 0)
                printf("No books checked out.\n");
        }
        else if (choice == 5) {
            printf("\n%-25s %-10s %-12s %-5s %-12s\n",
                   "Book", "Member", "Checkout", "Days", "Due");
            for (int i = 0; i < n; i++) {
                printf("%-25s %-10s %02d/%02d/%-6d %-5d %02d/%02d/%d\n",
                       arr[i].bookTitle, arr[i].memberID,
                       arr[i].checkoutTime.day, arr[i].checkoutTime.month, arr[i].checkoutTime.year,
                       arr[i].returnDueDays,
                       arr[i].dueDate.day, arr[i].dueDate.month, arr[i].dueDate.year);
            }
        }
    } while (choice != 0);

    free(arr);
    return 0;
}