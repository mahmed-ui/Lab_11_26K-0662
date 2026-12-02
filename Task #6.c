#include <stdio.h>
#include <stdlib.h>

#define HIGH 35.0
#define LOW  5.0

struct Reading {
    int   hour;
    int   minute;
    float temperature;
};

void readReading(struct Reading *r, int prevTime) {
    int valid;
    do {
        valid = 1;
        printf("Hour (0-23): ");   scanf("%d", &r->hour);
        printf("Minute (0-59): "); scanf("%d", &r->minute);

        if (r->hour < 0 || r->hour > 23 || r->minute < 0 || r->minute > 59) {
            printf("Invalid time. Try again.\n");
            valid = 0;
        } else if (r->hour * 60 + r->minute < prevTime) {
            printf("Rejected: earlier than the previous reading.\n");
            valid = 0;
        }
    } while (valid == 0);

    printf("Temperature: ");
    scanf("%f", &r->temperature);
}

void showAll(struct Reading *arr, int n) {
    printf("\n--- Readings ---\n");
    for (int i = 0; i < n; i++) {
        printf("%d) %02d:%02d  %.1f C\n", i + 1,
               arr[i].hour, arr[i].minute, arr[i].temperature);
    }
}

int main() {
    int n;
    printf("How many readings to start with? ");
    scanf("%d", &n);

    struct Reading *arr = malloc(n * sizeof(struct Reading));

    for (int i = 0; i < n; i++) {
        printf("\n--- Reading %d ---\n", i + 1);
        if (i == 0)
            readReading(&arr[i], 0);
        else
            readReading(&arr[i], arr[i - 1].hour * 60 + arr[i - 1].minute);
    }

    int choice;
    do {
        printf("\n1.Add  2.Delete  3.Summary  0.Exit: ");
        scanf("%d", &choice);

        if (choice == 1) {

            n++;
            arr = realloc(arr, n * sizeof(struct Reading));
            if (n == 1)
                readReading(&arr[0], 0);
            else
                readReading(&arr[n - 1], arr[n - 2].hour * 60 + arr[n - 2].minute);
        }
        else if (choice == 2) {
            int pos;
            showAll(arr, n);
            printf("Delete which number? ");
            scanf("%d", &pos);

            if (pos >= 1 && pos <= n) {
                for (int i = pos - 1; i < n - 1; i++)
                    arr[i] = arr[i + 1];
                n--;
                arr = realloc(arr, n * sizeof(struct Reading));
                printf("Deleted.\n");
            } else {
                printf("Invalid number.\n");
            }
        }
        else if (choice == 3 && n > 0) {
            showAll(arr, n);

            int maxI = 0, minI = 0;
            for (int i = 1; i < n; i++) {
                if (arr[i].temperature > arr[maxI].temperature) maxI = i;
                if (arr[i].temperature < arr[minI].temperature) minI = i;
            }
            printf("\nHighest: %.1f C at %02d:%02d\n", arr[maxI].temperature,
                   arr[maxI].hour, arr[maxI].minute);
            printf("Lowest : %.1f C at %02d:%02d\n", arr[minI].temperature,
                   arr[minI].hour, arr[minI].minute);

            int highCount = 0, lowCount = 0;
            for (int i = 0; i < n; i++) {
                if (arr[i].temperature > HIGH) highCount++;
                if (arr[i].temperature < LOW)  lowCount++;
            }
            printf("Above high threshold: %d\n", highCount);
            printf("Below low threshold : %d\n", lowCount);

            float sum = 0;
            for (int i = 0; i < n; i++)
                sum += arr[i].temperature;
            printf("Average: %.2f C\n", sum / n);
            printf("Range  : %.1f C\n", arr[maxI].temperature - arr[minI].temperature);

            for (int i = 1; i < n; i++) {
                float diff = arr[i].temperature - arr[i - 1].temperature;
                if (diff < 0)
                    diff = -diff;
                if (diff > 5)
                    printf("Sudden change of %.1f C between reading %d and %d\n",
                           diff, i, i + 1);
            }

            int run = 0, longest = 0;
            for (int i = 0; i < n; i++) {
                if (arr[i].temperature > HIGH) {
                    run++;
                    if (run > longest)
                        longest = run;
                } else {
                    run = 0;
                }
            }
            printf("Longest alert period: %d readings\n", longest);
        }
    } while (choice != 0);

    free(arr);
    return 0;
}