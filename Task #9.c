#include <stdio.h>
#include <stdlib.h>

struct Gate {
    int gateID;
    int entries;
    int exits;
    int isOpen;
};

int findGate(struct Gate *arr, int n, int id) {
    for (int i = 0; i < n; i++) {
        if (arr[i].gateID == id)
            return i;
    }
    return -1;
}

int totalEntries(struct Gate *arr, int n) {
    int total = 0;
    for (int i = 0; i < n; i++)
        total += arr[i].entries;
    return total;
}

int peopleInside(struct Gate *arr, int n) {
    int inside = 0;
    for (int i = 0; i < n; i++)
        inside += arr[i].entries - arr[i].exits;
    return inside;
}

void printGates(struct Gate *arr, int n) {
    int total = totalEntries(arr, n);
    printf("\n%-6s %-8s %-8s %-8s %-8s\n", "Gate", "Entries", "Exits", "Status", "Share");
    for (int i = 0; i < n; i++) {
        float share = 0;
        if (total > 0)
            share = arr[i].entries * 100.0 / total;

        printf("%-6d %-8d %-8d %-8s %.1f%%\n", arr[i].gateID, arr[i].entries,
               arr[i].exits, arr[i].isOpen ? "Open" : "Closed", share);
    }
}

int main() {
    int capacity, n;

    printf("Maximum safe capacity of the venue: ");
    scanf("%d", &capacity);
    printf("How many gates at the start? ");
    scanf("%d", &n);

    struct Gate *arr = malloc(n * sizeof(struct Gate));
    for (int i = 0; i < n; i++) {
        arr[i].gateID = i + 1;
        arr[i].entries = 0;
        arr[i].exits = 0;
        arr[i].isOpen = 1;
    }

    int choice;
    do {
        printf("\n1.Record entries  2.Record exits  3.Add gate  4.Close gate");
        printf("\n5.Report  6.Sorted by attendance  0.Exit: ");
        scanf("%d", &choice);

        if (choice == 1 || choice == 2 || choice == 4) {
            int id;
            printf("Gate ID: ");
            scanf("%d", &id);
            int pos = findGate(arr, n, id);

            if (pos == -1) {
                printf("No such gate.\n");
            }
            else if (choice == 1) {
                int count;
                printf("How many people entered? ");
                scanf("%d", &count);

                if (arr[pos].isOpen == 0) {
                    printf("Rejected: this gate is closed.\n");
                } else if (count < 1) {
                    printf("Invalid number.\n");
                } else if (peopleInside(arr, n) + count > capacity) {
                    printf("Rejected: this would exceed the capacity of %d.\n", capacity);
                } else {
                    arr[pos].entries += count;
                    int inside = peopleInside(arr, n);
                    printf("Recorded. People inside: %d\n", inside);

                    if (inside * 100 >= capacity * 90)
                        printf("WARNING: venue is at %.1f%% of capacity!\n", inside * 100.0 / capacity);
                }
            }
            else if (choice == 2) {
                int count;
                printf("How many people left? ");
                scanf("%d", &count);

                if (count < 1) {
                    printf("Invalid number.\n");
                } else if (count > peopleInside(arr, n)) {
                    printf("Rejected: only %d people are inside.\n", peopleInside(arr, n));
                } else {
                    arr[pos].exits += count;
                    printf("Recorded. People inside: %d\n", peopleInside(arr, n));
                }
            }
            else {
                arr[pos].isOpen = 0;
                printf("Gate %d is now closed.\n", id);
            }
        }
        else if (choice == 3) {
            n++;
            arr = realloc(arr, n * sizeof(struct Gate));
            arr[n - 1].gateID = n;
            arr[n - 1].entries = 0;
            arr[n - 1].exits = 0;
            arr[n - 1].isOpen = 1;
            printf("Gate %d added.\n", n);
        }
        else if (choice == 5) {
            printGates(arr, n);
            printf("\nTotal attendance (entries): %d\n", totalEntries(arr, n));
            printf("People inside now        : %d\n", peopleInside(arr, n));

            struct Gate *best = &arr[0];
            for (int i = 1; i < n; i++) {
                if (arr[i].entries > best->entries)
                    best = &arr[i];
            }
            printf("Busiest gate: Gate %d with %d entries\n", best->gateID, best->entries);
        }
        else if (choice == 6) {
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - 1 - i; j++) {
                    if (arr[j].entries < arr[j + 1].entries) {
                        struct Gate temp = arr[j];
                        arr[j] = arr[j + 1];
                        arr[j + 1] = temp;
                    }
                }
            }
            printGates(arr, n);
        }
    } while (choice != 0);

    free(arr);
    return 0;
}