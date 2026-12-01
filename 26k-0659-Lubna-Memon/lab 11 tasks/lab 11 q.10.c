
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int month;
    int year;
} Date;

typedef struct {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    Date expiry;
} Medicine;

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

float readFloat() {
    char line[100];
    float value;

    while (1) {
        if (fgets(line, sizeof(line), stdin) != NULL &&
            sscanf(line, "%f", &value) == 1)
            return value;

        printf("Invalid input. Enter a valid price: ");
    }
}

void readName(char name[], int size) {
    fgets(name, size, stdin);
    name[strcspn(name, "\n")] = '\0';
}

int compareIgnoreCase(const char a[], const char b[]) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) !=
            tolower((unsigned char)b[i]))
            return 0;

        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}

int findMedicine(Medicine *medicines, int n, char name[]) {
    for (int i = 0; i < n; i++) {
        if (compareIgnoreCase(medicines[i].medicineName, name))
            return i;
    }

    return -1;
}

void addMedicine(Medicine **medicines, int *n) {
    Medicine m;

    printf("\nEnter medicine name: ");
    readName(m.medicineName, sizeof(m.medicineName));

    if (strlen(m.medicineName) == 0) {
        printf("Medicine name cannot be empty.\n");
        return;
    }

    if (findMedicine(*medicines, *n, m.medicineName) != -1) {
        printf("This medicine already exists.\n");
        return;
    }

    printf("Enter available quantity: ");
    m.quantityAvailable = readInt();

    if (m.quantityAvailable < 0) {
        printf("Quantity cannot be negative.\n");
        return;
    }

    printf("Enter unit price: ");
    m.unitPrice = readFloat();

    if (m.unitPrice < 0) {
        printf("Price cannot be negative.\n");
        return;
    }

    printf("Enter reorder level: ");
    m.reorderLevel = readInt();

    if (m.reorderLevel < 0) {
        printf("Reorder level cannot be negative.\n");
        return;
    }

    printf("Enter expiry month (1-12): ");
    m.expiry.month = readInt();

    if (m.expiry.month < 1 || m.expiry.month > 12) {
        printf("Invalid month.\n");
        return;
    }

    printf("Enter expiry year: ");
    m.expiry.year = readInt();

    if (m.expiry.year < 1) {
        printf("Invalid year.\n");
        return;
    }

    Medicine *temp = realloc(*medicines, (*n + 1) * sizeof(Medicine));

    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    *medicines = temp;
    (*medicines)[*n] = m;
    (*n)++;

    printf("Medicine added successfully.\n");
}

void removeMedicine(Medicine **medicines, int *n) {
    if (*n == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    char name[40];

    printf("\nEnter medicine name to remove: ");
    readName(name, sizeof(name));

    int index = findMedicine(*medicines, *n, name);

    if (index == -1) {
        printf("Medicine not found.\n");
        return;
    }

    for (int i = index; i < *n - 1; i++)
        (*medicines)[i] = (*medicines)[i + 1];

    (*n)--;

    if (*n == 0) {
        free(*medicines);
        *medicines = NULL;
    } else {
        Medicine *temp = realloc(*medicines, *n * sizeof(Medicine));

        if (temp != NULL)
            *medicines = temp;
    }

    printf("Medicine removed successfully.\n");
}

void sellMedicine(Medicine *medicines, int n) {
    if (n == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    char name[40];

    printf("\nEnter medicine name: ");
    readName(name, sizeof(name));

    int index = findMedicine(medicines, n, name);

    if (index == -1) {
        printf("Medicine not found.\n");
        return;
    }

    printf("Enter quantity to sell: ");
    int quantity = readInt();

    if (quantity <= 0) {
        printf("Quantity must be greater than zero.\n");
        return;
    }

    if (quantity > medicines[index].quantityAvailable) {
        printf("Sale rejected! Not enough stock available.\n");
        return;
    }

    float bill = quantity * medicines[index].unitPrice;

    medicines[index].quantityAvailable -= quantity;

    printf("\n========== SALES BILL ==========\n");
    printf("Medicine: %s\n", medicines[index].medicineName);
    printf("Quantity Sold: %d\n", quantity);
    printf("Unit Price: Rs. %.2f\n", medicines[index].unitPrice);
    printf("Total Bill: Rs. %.2f\n", bill);
    printf("Remaining Stock: %d\n",
           medicines[index].quantityAvailable);
    printf("================================\n");
}

void restockMedicine(Medicine *medicines, int n) {
    if (n == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    char name[40];

    printf("\nEnter medicine name: ");
    readName(name, sizeof(name));

    int index = findMedicine(medicines, n, name);

    if (index == -1) {
        printf("Medicine not found.\n");
        return;
    }

    printf("Current stock: %d\n",
           medicines[index].quantityAvailable);

    printf("Enter quantity to add: ");
    int quantity = readInt();

    if (quantity <= 0) {
        printf("Quantity must be greater than zero.\n");
        return;
    }

    medicines[index].quantityAvailable += quantity;

    printf("Stock updated successfully.\n");
    printf("New stock: %d\n",
           medicines[index].quantityAvailable);
}

void calculateInventoryValue(Medicine *medicines, int n) {
    float total = 0;

    for (int i = 0; i < n; i++)
        total += medicines[i].quantityAvailable * medicines[i].unitPrice;

    printf("\nTotal Inventory Value: Rs. %.2f\n", total);
}

void displayLowStock(Medicine *medicines, int n) {
    int found = 0;

    printf("\n========== LOW STOCK ALERTS ==========\n");

    for (int i = 0; i < n; i++) {
        if (medicines[i].quantityAvailable <
            medicines[i].reorderLevel) {

            printf("Medicine: %s\n", medicines[i].medicineName);
            printf("Available: %d\n",
                   medicines[i].quantityAvailable);
            printf("Reorder Level: %d\n",
                   medicines[i].reorderLevel);
            printf("--------------------------------\n");

            found = 1;
        }
    }

    if (!found)
        printf("No medicines are below their reorder levels.\n");
}

void displayExpiryReport(Medicine *medicines, int n) {
    int currentMonth, currentYear;
    int foundExpired = 0;
    int foundSoon = 0;

    printf("\nEnter current month (1-12): ");
    currentMonth = readInt();

    if (currentMonth < 1 || currentMonth > 12) {
        printf("Invalid month.\n");
        return;
    }

    printf("Enter current year: ");
    currentYear = readInt();

    if (currentYear < 1) {
        printf("Invalid year.\n");
        return;
    }

    int current = currentYear * 12 + currentMonth;

    printf("\n========== EXPIRED MEDICINES ==========\n");

    for (int i = 0; i < n; i++) {
        int expiry = medicines[i].expiry.year * 12 +
                     medicines[i].expiry.month;

        if (expiry < current) {
            printf("%s - Expired: %02d/%d\n",
                   medicines[i].medicineName,
                   medicines[i].expiry.month,
                   medicines[i].expiry.year);

            foundExpired = 1;
        }
    }

    if (!foundExpired)
        printf("No expired medicines.\n");

    printf("\n========== EXPIRING WITHIN 3 MONTHS ==========\n");

    for (int i = 0; i < n; i++) {
        int expiry = medicines[i].expiry.year * 12 +
                     medicines[i].expiry.month;

        if (expiry >= current && expiry <= current + 3) {
            printf("%s - Expiry: %02d/%d\n",
                   medicines[i].medicineName,
                   medicines[i].expiry.month,
                   medicines[i].expiry.year);

            foundSoon = 1;
        }
    }

    if (!foundSoon)
        printf("No medicines expiring within the next 3 months.\n");
}

void highestStockValue(Medicine *medicines, int n) {
    if (n == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    int highestIndex = 0;
    float highestValue = medicines[0].quantityAvailable *
                         medicines[0].unitPrice;

    for (int i = 1; i < n; i++) {
        float value = medicines[i].quantityAvailable *
                      medicines[i].unitPrice;

        if (value > highestValue) {
            highestValue = value;
            highestIndex = i;
        }
    }

    printf("\n========== HIGHEST STOCK VALUE ==========\n");
    printf("Medicine: %s\n", medicines[highestIndex].medicineName);
    printf("Quantity: %d\n",
           medicines[highestIndex].quantityAvailable);
    printf("Unit Price: Rs. %.2f\n",
           medicines[highestIndex].unitPrice);
    printf("Stock Value: Rs. %.2f\n", highestValue);
}

void searchMedicine(Medicine *medicines, int n) {
    if (n == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    char name[40];

    printf("\nEnter medicine name to search: ");
    readName(name, sizeof(name));

    int index = findMedicine(medicines, n, name);

    if (index == -1) {
        printf("Medicine not found.\n");
        return;
    }

    Medicine *m = &medicines[index];

    printf("\n========== MEDICINE DETAILS ==========\n");
    printf("Name: %s\n", m->medicineName);
    printf("Available Quantity: %d\n", m->quantityAvailable);
    printf("Unit Price: Rs. %.2f\n", m->unitPrice);
    printf("Reorder Level: %d\n", m->reorderLevel);
    printf("Expiry Date: %02d/%d\n",
           m->expiry.month, m->expiry.year);
    printf("Stock Value: Rs. %.2f\n",
           m->quantityAvailable * m->unitPrice);
}

void displayInventory(Medicine *medicines, int n) {
    if (n == 0) {
        printf("\nInventory is empty.\n");
        return;
    }

    printf("\n================ COMPLETE INVENTORY ================\n");

    printf("%-20s %-10s %-12s %-12s %-12s\n",
           "Medicine", "Quantity", "Unit Price",
           "Reorder Level", "Expiry");

    printf("-----------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-20.20s %-10d %-12.2f %-12d %02d/%d\n",
               medicines[i].medicineName,
               medicines[i].quantityAvailable,
               medicines[i].unitPrice,
               medicines[i].reorderLevel,
               medicines[i].expiry.month,
               medicines[i].expiry.year);
    }

    printf("=====================================================\n");
}

int main() {
    Medicine *medicines = NULL;
    int n = 0;
    int choice;

    do {
        printf("\n========== MEDICATION INVENTORY MANAGER ==========\n");
        printf("1. Add Medicine\n");
        printf("2. Remove Medicine\n");
        printf("3. Sell Medicine\n");
        printf("4. Restock Medicine\n");
        printf("5. Calculate Total Inventory Value\n");
        printf("6. Display Low Stock Alerts\n");
        printf("7. Expiry Report\n");
        printf("8. Highest Stock Value\n");
        printf("9. Search Medicine\n");
        printf("10. Display Complete Inventory\n");
        printf("11. Exit\n");

        printf("Enter your choice: ");
        choice = readInt();

        switch (choice) {
            case 1:
                addMedicine(&medicines, &n);
                break;

            case 2:
                removeMedicine(&medicines, &n);
                break;

            case 3:
                sellMedicine(medicines, n);
                break;

            case 4:
                restockMedicine(medicines, n);
                break;

            case 5:
                calculateInventoryValue(medicines, n);
                break;

            case 6:
                displayLowStock(medicines, n);
                break;

            case 7:
                displayExpiryReport(medicines, n);
                break;

            case 8:
                highestStockValue(medicines, n);
                break;

            case 9:
                searchMedicine(medicines, n);
                break;

            case 10:
                displayInventory(medicines, n);
                break;

            case 11:
                printf("\nFinal Inventory Before Exit:\n");
                displayInventory(medicines, n);
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 11);

    free(medicines);

    return 0;
}

