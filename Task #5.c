#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Seat {
    char *studentName;
    char  rollNumber[15];
    char  seatNumber[12];
    int   hallNumber;
};

int isValidRoll(const char *roll) {
    int len = strlen(roll);
    if (len < 6 || len > 12)
        return 0;
    for (int i = 0; i < len; i++) {
        if (!isalnum((unsigned char)roll[i]))
            return 0;
    }
    return 1;
}

int compareRoll(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        int x = tolower((unsigned char)a[i]);
        int y = tolower((unsigned char)b[i]);
        if (x != y)
            return x - y;
        i++;
    }
    return tolower((unsigned char)a[i]) - tolower((unsigned char)b[i]);
}

void assignSeats(struct Seat *arr, int n, int capacity) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (compareRoll(arr[j].rollNumber, arr[j + 1].rollNumber) > 0) {
                struct Seat temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        arr[i].hallNumber = i / capacity + 1;
        int seat = i % capacity + 1;
        sprintf(arr[i].seatNumber, "H%d-S%02d", arr[i].hallNumber, seat);
    }
}

void readStudent(struct Seat *arr, int count, struct Seat *s) {
    char name[100];
    char roll[50];

    printf("Student name: ");
    scanf(" %[^\n]", name);

    s->studentName = malloc(strlen(name) + 1);
    strcpy(s->studentName, name);

    int ok;
    do {
        ok = 1;
        printf("Roll number (e.g. BSCS23045): ");
        scanf("%49s", roll);

        if (!isValidRoll(roll)) {
            printf("Invalid roll number. Use 6-12 letters/digits only.\n");
            ok = 0;
        } else {
            for (int i = 0; i < count; i++) {
                if (compareRoll(roll, arr[i].rollNumber) == 0) {
                    printf("That roll number already exists.\n");
                    ok = 0;
                    break;
                }
            }
        }
    } while (!ok);

    strcpy(s->rollNumber, roll);
}

void displayPlan(struct Seat *arr, int n, int capacity) {
    if (n == 0) {
        printf("\nNo students registered.\n");
        return;
    }
    int halls = (n - 1) / capacity + 1;
    for (int h = 1; h <= halls; h++) {
        printf("\n=== Hall %d ===\n", h);
        for (int i = 0; i < n; i++) {
            if (arr[i].hallNumber == h)
                printf("%-8s %-14s %s\n", arr[i].seatNumber,
                       arr[i].rollNumber, arr[i].studentName);
        }
    }
}

int main() {
    int n,capacity;

    printf("Seats per hall: ");
    scanf("%d", &capacity);
    while (capacity < 1) {
        printf("Capacity must be at least 1. Enter again: ");
        scanf("%d", &capacity);
    }

    printf("How many students to register first? ");
    scanf("%d", &n);
    while (n < 1) {
        printf("Enter at least 1: ");
        scanf("%d", &n);
    }

    struct Seat *arr = malloc(n * sizeof(struct Seat));
    if (arr == NULL) {
        printf("Not enough memory.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("\n--- Student %d ---\n", i + 1);
        readStudent(arr, i, &arr[i]);
    }
    assignSeats(arr, n, capacity);

    int choice;
    do {
        printf("\n1.Add student  2.Remove student  3.Search  4.Display  0.Exit: ");
        scanf("%d", &choice);

        if (choice == 1) {
            struct Seat *temp = realloc(arr, (n + 1) * sizeof(struct Seat));
            if (temp == NULL) {
                printf("Not enough memory.\n");
            } else {
                arr = temp;
                readStudent(arr, n, &arr[n]);
                n++;
                assignSeats(arr, n, capacity);
                printf("Student added.\n");
            }
        }
        else if (choice == 2) {
            char roll[50];
            printf("Roll number to remove: ");
            scanf("%49s", roll);

            int pos = -1;
            for (int i = 0; i < n; i++) {
                if (compareRoll(roll, arr[i].rollNumber) == 0) {
                    pos = i;
                    break;
                }
            }

            if (pos == -1) {
                printf("Roll number not found.\n");
            } else {
                free(arr[pos].studentName);
                for (int i = pos; i < n - 1; i++)
                    arr[i] = arr[i + 1];
                n--;

                if (n == 0) {
                    free(arr);
                    arr = NULL;
                } else {
                    struct Seat *temp = realloc(arr, n * sizeof(struct Seat));
                    if (temp != NULL)
                        arr = temp;
                    assignSeats(arr, n, capacity);
                }
                printf("Student removed.\n");
            }
        }
        else if (choice == 3) {
            char roll[50];
            printf("Roll number to search: ");
            scanf("%49s", roll);

            int found = 0;
            for (int i = 0; i < n; i++) {
                if (compareRoll(roll, arr[i].rollNumber) == 0) {
                    printf("%s -> Seat %s (Hall %d)\n", arr[i].studentName,
                           arr[i].seatNumber, arr[i].hallNumber);
                    found = 1;
                    break;
                }
            }
            if (!found)
                printf("Roll number not found.\n");
        }
        else if (choice == 4) {
            displayPlan(arr, n, capacity);
        }
    } while (choice != 0);
    for (int i = 0; i < n; i++)
        free(arr[i].studentName);
    free(arr);

    return 0;
}