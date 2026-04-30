#include <stdio.h>

#define MAX 100

int fuel[MAX], cost[MAX];
int n;

// Check if a vehicle can complete the tour starting at 'start'
int can_complete(int start) {
    int tank = 0;

    for (int i = 0; i < n; i++) {
        int idx = (start + i) % n;

        tank += fuel[idx];
        tank -= cost[idx];

        if (tank < 0)
            return 0;
    }
    return 1;
}

// Greedy + Prefix idea
int find_start_station() {
    int total = 0, tank = 0, start = 0;

    for (int i = 0; i < n; i++) {
        int diff = fuel[i] - cost[i];
        total += diff;
        tank += diff;

        if (tank < 0) {
            start = i + 1;
            tank = 0;
        }
    }

    return (total >= 0) ? start : -1;
}

int main() {
    int vehicles;

    printf("Enter number of stations: ");
    scanf("%d", &n);

    printf("Enter fuel at each station:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &fuel[i]);

    printf("Enter cost to next station:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &cost[i]);

    printf("Enter number of vehicles: ");
    scanf("%d", &vehicles);

    int start = find_start_station();

    if (start == -1) {
        printf("No possible tour for any vehicle.\n");
        return 0;
    }

    printf("\nOptimal starting station (Greedy): %d\n", start);

    printf("\nChecking all vehicles:\n");

    for (int v = 0; v < vehicles; v++) {
        int s = (start + v) % n;

        if (can_complete(s))
            printf("Vehicle %d can complete tour starting at station %d\n", v + 1, s);
        else
            printf("Vehicle %d cannot complete tour starting at station %d\n", v + 1, s);
    }

    return 0;
}
