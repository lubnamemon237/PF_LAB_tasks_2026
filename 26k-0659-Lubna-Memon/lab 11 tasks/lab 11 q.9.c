
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int gateID;
    int entries;
    int exits;
    int isOpen;
} Gate;

int readInt() {
    char line[100];
    int value;

    while (1) {
        if (fgets(line, sizeof(line), stdin) != NULL &&
            sscanf(line, "%d", &value) == 1)
            return value;

        printf("Invalid input. Enter a number: ");
    }
}

int totalEntries(Gate *gates, int n) {
    int total = 0;

    for (int i = 0; i < n; i++)
        total += gates[i].entries;

    return total;
}

int totalExits(Gate *gates, int n) {
    int total = 0;

    for (int i = 0; i < n; i++)
        total += gates[i].exits;

    return total;
}

int peopleInside(Gate *gates, int n) {
    return totalEntries(gates, n) - totalExits(gates, n);
}

int findGate(Gate *gates, int n, int id) {
    for (int i = 0; i < n; i++) {
        if (gates[i].gateID == id)
            return i;
    }

    return -1;
}

void addGate(Gate **gates, int *n) {
    Gate *temp = realloc(*gates, (*n + 1) * sizeof(Gate));

    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    *gates = temp;

    int newID = 1;

    for (int i = 0; i < *n; i++) {
        if ((*gates)[i].gateID >= newID)
            newID = (*gates)[i].gateID + 1;
    }

    (*gates)[*n].gateID = newID;
    (*gates)[*n].entries = 0;
    (*gates)[*n].exits = 0;
    (*gates)[*n].isOpen = 1;

    (*n)++;

    printf("Gate %d added successfully.\n", newID);
}

void recordEntry(Gate *gates, int n, int maxCapacity) {
    if (n == 0) {
        printf("No gates available.\n");
        return;
    }

    printf("\nEnter gate ID: ");
    int id = readInt();

    int index = findGate(gates, n, id);

    if (index == -1) {
        printf("Gate not found.\n");
        return;
    }

    if (gates[index].isOpen == 0) {
        printf("This gate is closed. Entry not allowed.\n");
        return;
    }

    int inside = peopleInside(gates, n);

    if (inside >= maxCapacity) {
        printf("Entry rejected! Maximum capacity reached.\n");
        return;
    }

    gates[index].entries++;

    inside = peopleInside(gates, n);

    printf("Entry recorded successfully.\n");
    printf("People currently inside: %d\n", inside);

    if (inside >= maxCapacity * 0.90)
        printf("WARNING: Venue has reached 90%% of its capacity!\n");
}

void recordExit(Gate *gates, int n) {
    if (n == 0) {
        printf("No gates available.\n");
        return;
    }

    printf("\nEnter gate ID: ");
    int id = readInt();

    int index = findGate(gates, n, id);

    if (index == -1) {
        printf("Gate not found.\n");
        return;
    }

    if (gates[index].exits >= gates[index].entries) {
        printf("Exit rejected! No remaining attendees assigned to this gate.\n");
        return;
    }

    gates[index].exits++;

    printf("Exit recorded successfully.\n");
    printf("People currently inside: %d\n", peopleInside(gates, n));
}

void closeGate(Gate *gates, int n) {
    if (n == 0) {
        printf("No gates available.\n");
        return;
    }

    printf("\nEnter gate ID to close: ");
    int id = readInt();

    int index = findGate(gates, n, id);

    if (index == -1) {
        printf("Gate not found.\n");
        return;
    }

    if (gates[index].isOpen == 0) {
        printf("Gate is already closed.\n");
        return;
    }

    gates[index].isOpen = 0;

    printf("Gate %d closed successfully.\n", id);
}

void displaySummary(Gate *gates, int n, int maxCapacity) {
    int entries = totalEntries(gates, n);
    int exits = totalExits(gates, n);
    int inside = entries - exits;

    printf("\n========== ATTENDANCE SUMMARY ==========\n");

    printf("Total Entries: %d\n", entries);
    printf("Total Exits: %d\n", exits);
    printf("People Currently Inside: %d\n", inside);
    printf("Maximum Capacity: %d\n", maxCapacity);
    printf("Available Capacity: %d\n", maxCapacity - inside);

    if (inside >= maxCapacity * 0.90)
        printf("WARNING: Venue has reached 90%% of capacity!\n");

    if (n > 0) {
        int highestIndex = 0;

        for (int i = 1; i < n; i++) {
            if (gates[i].entries > gates[highestIndex].entries)
                highestIndex = i;
        }

        printf("\nHighest Attendance Gate: %d\n",
               gates[highestIndex].gateID);

        printf("Attendance: %d\n", gates[highestIndex].entries);
    }

    printf("========================================\n");
}

void displayGates(Gate *gates, int n) {
    if (n == 0) {
        printf("No gates available.\n");
        return;
    }

    int total = totalEntries(gates, n);

    printf("\n========== GATE ATTENDANCE REPORT ==========\n");

    printf("%-10s %-12s %-12s %-12s %-12s %-12s\n",
           "Gate ID", "Entries", "Exits", "Attendance",
           "Share (%)", "Status");

    for (int i = 0; i < n; i++) {
        float percentage = 0;

        if (total > 0)
            percentage = (float)gates[i].entries / total * 100;

        printf("%-10d %-12d %-12d %-12d %-12.2f %-12s\n",
               gates[i].gateID,
               gates[i].entries,
               gates[i].exits,
               gates[i].entries,
               percentage,
               gates[i].isOpen ? "Open" : "Closed");
    }

    printf("============================================\n");
}

void sortAndDisplay(Gate *gates, int n) {
    if (n == 0) {
        printf("No gates available.\n");
        return;
    }

    Gate *sorted = malloc(n * sizeof(Gate));

    if (sorted == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    for (int i = 0; i < n; i++)
        sorted[i] = gates[i];

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (sorted[j].entries < sorted[j + 1].entries) {
                Gate temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printf("\nGates Sorted by Highest Attendance:\n");

    displayGates(sorted, n);

    free(sorted);
}

int main() {
    Gate *gates = NULL;
    int n, maxCapacity;
    int choice;

    printf("Enter maximum venue capacity: ");
    maxCapacity = readInt();

    while (maxCapacity <= 0) {
        printf("Capacity must be greater than zero: ");
        maxCapacity = readInt();
    }

    printf("Enter initial number of gates: ");
    n = readInt();

    while (n <= 0) {
        printf("Enter at least one gate: ");
        n = readInt();
    }

    gates = malloc(n * sizeof(Gate));

    if (gates == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        gates[i].gateID = i + 1;
        gates[i].entries = 0;
        gates[i].exits = 0;
        gates[i].isOpen = 1;
    }

    do {
        printf("\n========== EVENT ATTENDANCE SYSTEM ==========\n");
        printf("1. Record Entry\n");
        printf("2. Record Exit\n");
        printf("3. Add New Gate\n");
        printf("4. Close Gate\n");
        printf("5. Display Attendance Summary\n");
        printf("6. Display All Gates\n");
        printf("7. Display Gates Sorted by Attendance\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");
        choice = readInt();

        switch (choice) {
            case 1:
                recordEntry(gates, n, maxCapacity);
                break;

            case 2:
                recordExit(gates, n);
                break;

            case 3:
                addGate(&gates, &n);
                break;

            case 4:
                closeGate(gates, n);
                break;

            case 5:
                displaySummary(gates, n, maxCapacity);
                break;

            case 6:
                displayGates(gates, n);
                break;

            case 7:
                sortAndDisplay(gates, n);
                break;

            case 8:
                printf("Exiting system...\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 8);

    free(gates);

    return 0;
}

