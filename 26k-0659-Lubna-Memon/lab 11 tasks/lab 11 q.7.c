
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

int readInt() {
    char line[100];
    int value;

    while (1) {
        fgets(line, sizeof(line), stdin);

        if (sscanf(line, "%d", &value) == 1)
            return value;

        printf("Invalid input. Enter a number: ");
    }
}

int isLeapYear(int year) {
    return (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0));
}

int daysInMonth(int month, int year) {
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month == 2 && isLeapYear(year))
        return 29;

    return days[month - 1];
}

int isValidDate(Date d) {
    if (d.year < 1 || d.year > 9999)
        return 0;

    if (d.month < 1 || d.month > 12)
        return 0;

    if (d.day < 1 || d.day > daysInMonth(d.month, d.year))
        return 0;

    return 1;
}

Date inputDate() {
    Date d;

    while (1) {
        printf("Enter day: ");
        d.day = readInt();

        printf("Enter month: ");
        d.month = readInt();

        printf("Enter year: ");
        d.year = readInt();

        if (isValidDate(d))
            return d;

        printf("Invalid date. Enter again.\n");
    }
}

void calculateDueDate(Checkout *c) {
    c->dueDate = c->checkoutTime;

    int days = c->returnDueDays;

    while (days > 0) {
        c->dueDate.day++;
        days--;

        if (c->dueDate.day > daysInMonth(c->dueDate.month, c->dueDate.year)) {
            c->dueDate.day = 1;
            c->dueDate.month++;

            if (c->dueDate.month > 12) {
                c->dueDate.month = 1;
                c->dueDate.year++;
            }
        }
    }
}

long dateToDays(Date d) {
    long y = d.year - 1;
    long total = y * 365 + y / 4 - y / 100 + y / 400;

    for (int m = 1; m < d.month; m++)
        total += daysInMonth(m, d.year);

    total += d.day;

    return total;
}

int countMemberBooks(Checkout *records, int n, char memberID[]) {
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(records[i].memberID, memberID) == 0)
            count++;
    }

    return count;
}

void addCheckout(Checkout **records, int *n) {
    Checkout c;

    printf("\nEnter book title: ");
    fgets(c.bookTitle, sizeof(c.bookTitle), stdin);
    c.bookTitle[strcspn(c.bookTitle, "\n")] = '\0';

    printf("Enter member ID: ");
    fgets(c.memberID, sizeof(c.memberID), stdin);
    c.memberID[strcspn(c.memberID, "\n")] = '\0';

    if (strlen(c.bookTitle) == 0 || strlen(c.memberID) == 0) {
        printf("Book title and member ID cannot be empty.\n");
        return;
    }

    if (countMemberBooks(*records, *n, c.memberID) >= 3) {
        printf("Error: This member already has 3 books checked out.\n");
        return;
    }

    printf("\nEnter checkout date:\n");
    c.checkoutTime = inputDate();

    printf("Enter return period in days: ");
    c.returnDueDays = readInt();

    if (c.returnDueDays < 0) {
        printf("Return days cannot be negative.\n");
        return;
    }

    calculateDueDate(&c);

    Checkout *temp = realloc(*records, (*n + 1) * sizeof(Checkout));

    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    *records = temp;
    (*records)[*n] = c;
    (*n)++;

    printf("\nCheckout added successfully.\n");
    printf("Due date: %02d-%02d-%04d\n",
           c.dueDate.day, c.dueDate.month, c.dueDate.year);
}

void returnBook(Checkout **records, int *n) {
    if (*n == 0) {
        printf("\nNo checkout records available.\n");
        return;
    }

    printf("\nCurrent checkout records:\n");

    for (int i = 0; i < *n; i++) {
        printf("%d. %s - Member ID: %s\n",
               i + 1, (*records)[i].bookTitle, (*records)[i].memberID);
    }

    printf("Enter record number to return: ");
    int choice = readInt();

    if (choice < 1 || choice > *n) {
        printf("Invalid record number.\n");
        return;
    }

    for (int i = choice - 1; i < *n - 1; i++)
        (*records)[i] = (*records)[i + 1];

    (*n)--;

    if (*n == 0) {
        free(*records);
        *records = NULL;
    } else {
        Checkout *temp = realloc(*records, *n * sizeof(Checkout));

        if (temp != NULL)
            *records = temp;
    }

    printf("Book returned successfully.\n");
}

void displayOverdue(Checkout *records, int n) {
    if (n == 0) {
        printf("\nNo checkout records available.\n");
        return;
    }

    printf("\nEnter today's date:\n");
    Date today = inputDate();

    long todayDays = dateToDays(today);
    int found = 0;
    float totalFine = 0;

    printf("\nOverdue Books:\n");

    for (int i = 0; i < n; i++) {
        long dueDays = dateToDays(records[i].dueDate);

        if (todayDays > dueDays) {
            int lateDays = (int)(todayDays - dueDays);
            float fine = lateDays * 20.0f;

            printf("\nBook: %s\n", records[i].bookTitle);
            printf("Member ID: %s\n", records[i].memberID);
            printf("Due Date: %02d-%02d-%04d\n",
                   records[i].dueDate.day,
                   records[i].dueDate.month,
                   records[i].dueDate.year);
            printf("Days Late: %d\n", lateDays);
            printf("Fine: Rs. %.2f\n", fine);

            totalFine += fine;
            found = 1;
        }
    }

    if (!found)
        printf("No overdue books.\n");

    printf("\nTotal Fine: Rs. %.2f\n", totalFine);
}

void displayMemberCounts(Checkout *records, int n) {
    if (n == 0) {
        printf("\nNo checkout records available.\n");
        return;
    }

    printf("\nBooks Checked Out By Each Member:\n");

    for (int i = 0; i < n; i++) {
        int alreadyDisplayed = 0;

        for (int j = 0; j < i; j++) {
            if (strcmp(records[i].memberID, records[j].memberID) == 0) {
                alreadyDisplayed = 1;
                break;
            }
        }

        if (!alreadyDisplayed) {
            int count = countMemberBooks(records, n, records[i].memberID);

            printf("Member ID: %s | Books: %d\n",
                   records[i].memberID, count);
        }
    }
}

void displayRecords(Checkout *records, int n) {
    if (n == 0) {
        printf("\nNo checkout records available.\n");
        return;
    }

    printf("\n%-25s %-12s %-12s %-12s %-10s\n",
           "Book Title", "Member ID", "Checkout", "Due Date", "Due Days");

    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-25.25s %-12s %02d-%02d-%04d  %02d-%02d-%04d  %-10d\n",
               records[i].bookTitle,
               records[i].memberID,
               records[i].checkoutTime.day,
               records[i].checkoutTime.month,
               records[i].checkoutTime.year,
               records[i].dueDate.day,
               records[i].dueDate.month,
               records[i].dueDate.year,
               records[i].returnDueDays);
    }
}

int main() {
    Checkout *records = NULL;
    int n = 0;
    int choice;

    do {
        printf("\n========== DIGITAL LIBRARY CHECKOUT LOGGER ==========\n");
        printf("1. Add Book Checkout\n");
        printf("2. Return Book\n");
        printf("3. Display Overdue Books and Fine\n");
        printf("4. Display Member Book Counts\n");
        printf("5. Display All Checkout Records\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        choice = readInt();

        switch (choice) {
            case 1:
                addCheckout(&records, &n);
                break;

            case 2:
                returnBook(&records, &n);
                break;

            case 3:
                displayOverdue(records, n);
                break;

            case 4:
                displayMemberCounts(records, n);
                break;

            case 5:
                displayRecords(records, n);
                break;

            case 6:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 6);

    free(records);

    return 0;
}

