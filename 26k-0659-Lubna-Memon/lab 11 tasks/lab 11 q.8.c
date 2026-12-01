
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
} Rental;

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

float getRate(char carType, char unit) {
    if (carType == 'E') {
        if (unit == 'H')
            return 500;
        return 8000;
    }

    if (carType == 'S') {
        if (unit == 'H')
            return 800;
        return 12000;
    }

    if (carType == 'L') {
        if (unit == 'H')
            return 1500;
        return 22000;
    }

    return 0;
}

int getDurationHours(Rental *r) {
    if (r->unit == 'D')
        return r->duration * 24;

    return r->duration;
}

float calculateCost(Rental *r, float *discountAmount, float *taxAmount) {
    float rate = getRate(r->carType, r->unit);
    float baseCost = r->duration * rate;
    int hours = getDurationHours(r);
    float discountRate = 0;

    if (hours > 168)
        discountRate = 0.10;
    else if (hours > 72)
        discountRate = 0.05;

    *discountAmount = baseCost * discountRate;

    float discountedCost = baseCost - *discountAmount;

    *taxAmount = discountedCost * 0.16;

    return discountedCost + *taxAmount;
}

void addRental(Rental **rentals, int *n,
               int *economyAvailable,
               int *sedanAvailable,
               int *luxuryAvailable) {

    Rental r;

    printf("\nEnter customer name: ");
    fgets(r.customerName, sizeof(r.customerName), stdin);
    r.customerName[strcspn(r.customerName, "\n")] = '\0';

    if (strlen(r.customerName) == 0) {
        printf("Customer name cannot be empty.\n");
        return;
    }

    printf("Enter car type (E = Economy, S = Sedan, L = Luxury): ");
    if (fgets(&r.carType, 2, stdin) == NULL)
        return;

    r.carType = toupper((unsigned char)r.carType);

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    if (r.carType != 'E' && r.carType != 'S' && r.carType != 'L') {
        printf("Invalid car type.\n");
        return;
    }

    if (r.carType == 'E' && *economyAvailable == 0) {
        printf("No Economy cars available.\n");
        return;
    }

    if (r.carType == 'S' && *sedanAvailable == 0) {
        printf("No Sedan cars available.\n");
        return;
    }

    if (r.carType == 'L' && *luxuryAvailable == 0) {
        printf("No Luxury cars available.\n");
        return;
    }

    printf("Enter rental duration: ");
    r.duration = readInt();

    if (r.duration <= 0) {
        printf("Duration must be greater than zero.\n");
        return;
    }

    printf("Enter unit (H = Hours, D = Days): ");
    if (fgets(&r.unit, 2, stdin) == NULL)
        return;

    r.unit = toupper((unsigned char)r.unit);

    while ((ch = getchar()) != '\n' && ch != EOF);

    if (r.unit != 'H' && r.unit != 'D') {
        printf("Invalid unit.\n");
        return;
    }

    float discount, tax;
    r.totalCost = calculateCost(&r, &discount, &tax);

    Rental *temp = realloc(*rentals, (*n + 1) * sizeof(Rental));

    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    *rentals = temp;
    (*rentals)[*n] = r;
    (*n)++;

    if (r.carType == 'E')
        (*economyAvailable)--;

    else if (r.carType == 'S')
        (*sedanAvailable)--;

    else
        (*luxuryAvailable)--;

    printf("\nRental added successfully.\n");
    printf("Total payable: Rs. %.2f\n", r.totalCost);
}

void printInvoice(Rental *r) {
    float rate = getRate(r->carType, r->unit);
    float baseCost = r->duration * rate;
    float discount, tax;

    float total = calculateCost(r, &discount, &tax);

    printf("\n========================================\n");
    printf("             CUSTOMER INVOICE\n");
    printf("========================================\n");

    printf("Customer Name: %s\n", r->customerName);

    if (r->carType == 'E')
        printf("Car Type: Economy\n");
    else if (r->carType == 'S')
        printf("Car Type: Sedan\n");
    else
        printf("Car Type: Luxury\n");

    printf("Duration: %d %s\n", r->duration,
           r->unit == 'H' ? "Hours" : "Days");

    printf("Hourly/Daily Rate: Rs. %.2f\n", rate);
    printf("Base Cost: Rs. %.2f\n", baseCost);
    printf("Discount: Rs. %.2f\n", discount);
    printf("Sales Tax (16%%): Rs. %.2f\n", tax);
    printf("----------------------------------------\n");
    printf("Total Payable: Rs. %.2f\n", total);
    printf("========================================\n");
}

void displaySummary(Rental *rentals, int n) {
    if (n == 0) {
        printf("\nNo rentals recorded today.\n");
        return;
    }

    Rental *ptr = rentals;

    int totalHours = 0;
    int highestHours = 0;
    int highestIndex = 0;

    float totalRevenue = 0;
    float economyRevenue = 0;
    float sedanRevenue = 0;
    float luxuryRevenue = 0;

    for (int i = 0; i < n; i++, ptr++) {
        int hours = getDurationHours(ptr);

        totalHours += hours;
        totalRevenue += ptr->totalCost;

        if (hours > highestHours) {
            highestHours = hours;
            highestIndex = i;
        }

        if (ptr->carType == 'E')
            economyRevenue += ptr->totalCost;

        else if (ptr->carType == 'S')
            sedanRevenue += ptr->totalCost;

        else
            luxuryRevenue += ptr->totalCost;
    }

    printf("\n========== DAILY BUSINESS SUMMARY ==========\n");

    printf("Total Rentals: %d\n", n);
    printf("Total Rental Time: %d hours\n", totalHours);
    printf("Average Rental Duration: %.2f hours\n",
           (float)totalHours / n);

    printf("\nHighest Rental Duration:\n");
    printf("Customer: %s\n", rentals[highestIndex].customerName);
    printf("Duration: %d hours\n", highestHours);

    printf("\nTotal Revenue: Rs. %.2f\n", totalRevenue);

    printf("\nRevenue By Car Type:\n");
    printf("Economy: Rs. %.2f\n", economyRevenue);
    printf("Sedan: Rs. %.2f\n", sedanRevenue);
    printf("Luxury: Rs. %.2f\n", luxuryRevenue);

    printf("============================================\n");
}

int main() {
    Rental *rentals = NULL;
    int n = 0;
    int choice;

    int economyAvailable = 5;
    int sedanAvailable = 4;
    int luxuryAvailable = 3;

    do {
        printf("\n========== CAR RENTAL SYSTEM ==========\n");
        printf("1. Add New Rental\n");
        printf("2. Display All Invoices\n");
        printf("3. Display Daily Summary\n");
        printf("4. Display Available Cars\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        choice = readInt();

        switch (choice) {
            case 1:
                addRental(&rentals, &n,
                          &economyAvailable,
                          &sedanAvailable,
                          &luxuryAvailable);
                break;

            case 2:
                if (n == 0)
                    printf("\nNo invoices available.\n");
                else {
                    for (int i = 0; i < n; i++)
                        printInvoice(&rentals[i]);
                }
                break;

            case 3:
                displaySummary(rentals, n);
                break;

            case 4:
                printf("\nAvailable Cars:\n");
                printf("Economy: %d\n", economyAvailable);
                printf("Sedan: %d\n", sedanAvailable);
                printf("Luxury: %d\n", luxuryAvailable);
                break;

            case 5:
                printf("\nExiting program...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 5);

    free(rentals);

    return 0;
}

