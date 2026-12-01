
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Seat
{
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
};

int isValidRoll(const char *roll)
{
    int length = 0;

    while(roll[length] != '\0')
    {
        if(!isalnum((unsigned char)roll[length]))
        {
            return 0;
        }

        length++;
    }

    return length >= 6 && length <= 12;
}

int compareIgnoreCase(const char *a, const char *b)
{
    while(*a && *b)
    {
        if(tolower((unsigned char)*a) !=
           tolower((unsigned char)*b))
        {
            return 0;
        }

        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

int rollExists(struct Seat *students, int n, const char *roll)
{
    for(int i = 0; i < n; i++)
    {
        if(compareIgnoreCase(students[i].rollNumber, roll))
        {
            return 1;
        }
    }

    return 0;
}

void sortStudents(struct Seat *students, int n)
{
    struct Seat temp;

    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            if(strcasecmp(students[j].rollNumber,
                          students[j + 1].rollNumber) > 0)
            {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

void generateSeats(struct Seat *students, int n, int capacity)
{
    for(int i = 0; i < n; i++)
    {
        students[i].hallNumber = (i / capacity) + 1;

        int seat = (i % capacity) + 1;

        sprintf(students[i].seatNumber,
                "H%d-S%02d",
                students[i].hallNumber,
                seat);
    }
}

void addStudent(struct Seat **students, int *n, int capacity)
{
    char name[200];
    char roll[15];

    printf("\nEnter student name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    while(strlen(name) == 0)
    {
        printf("Name cannot be empty. Enter name again: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';
    }

    while(1)
    {
        printf("Enter roll number: ");
        scanf("%14s", roll);
        getchar();

        if(!isValidRoll(roll))
        {
            printf("Invalid roll number! Use 6-12 alphanumeric characters.\n");
        }
        else if(rollExists(*students, *n, roll))
        {
            printf("Duplicate roll number! Enter another roll number.\n");
        }
        else
        {
            break;
        }
    }

    char *nameMemory = malloc(strlen(name) + 1);

    if(nameMemory == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    strcpy(nameMemory, name);

    struct Seat *temp = realloc(*students,
                                (*n + 1) * sizeof(struct Seat));

    if(temp == NULL)
    {
        printf("Memory allocation failed.\n");
        free(nameMemory);
        return;
    }

    *students = temp;

    (*students)[*n].studentName = nameMemory;
    strcpy((*students)[*n].rollNumber, roll);

    (*n)++;

    sortStudents(*students, *n);
    generateSeats(*students, *n, capacity);

    printf("Student added successfully.\n");
}

void removeStudent(struct Seat **students, int *n, int capacity)
{
    char roll[15];
    int found = -1;

    if(*n == 0)
    {
        printf("No students available.\n");
        return;
    }

    printf("Enter roll number to remove: ");
    scanf("%14s", roll);
    getchar();

    for(int i = 0; i < *n; i++)
    {
        if(compareIgnoreCase((*students)[i].rollNumber, roll))
        {
            found = i;
            break;
        }
    }

    if(found == -1)
    {
        printf("Student not found.\n");
        return;
    }

    free((*students)[found].studentName);

    for(int i = found; i < *n - 1; i++)
    {
        (*students)[i] = (*students)[i + 1];
    }

    (*n)--;

    if(*n == 0)
    {
        free(*students);
        *students = NULL;
    }
    else
    {
        struct Seat *temp = realloc(*students,
                                    (*n) * sizeof(struct Seat));

        if(temp != NULL)
        {
            *students = temp;
        }

        sortStudents(*students, *n);
        generateSeats(*students, *n, capacity);
    }

    printf("Student removed successfully.\n");
}

void searchStudent(struct Seat *students, int n)
{
    char roll[15];
    int found = 0;

    printf("Enter roll number to search: ");
    scanf("%14s", roll);
    getchar();

    for(int i = 0; i < n; i++)
    {
        if(compareIgnoreCase(students[i].rollNumber, roll))
        {
            printf("\nStudent Name: %s\n", students[i].studentName);
            printf("Roll Number: %s\n", students[i].rollNumber);
            printf("Hall Number: %d\n", students[i].hallNumber);
            printf("Seat Number: %s\n", students[i].seatNumber);

            found = 1;
            break;
        }
    }

    if(!found)
    {
        printf("Student not found.\n");
    }
}

void displaySeatingPlan(struct Seat *students, int n)
{
    if(n == 0)
    {
        printf("No students registered.\n");
        return;
    }

    int currentHall = 0;

    printf("\n========== FINAL SEATING PLAN ==========\n");

    for(int i = 0; i < n; i++)
    {
        if(students[i].hallNumber != currentHall)
        {
            currentHall = students[i].hallNumber;

            printf("\n----------- HALL %d -----------\n",
                   currentHall);
        }

        printf("Name: %-20s Roll: %-12s Seat: %s\n",
               students[i].studentName,
               students[i].rollNumber,
               students[i].seatNumber);
    }
}

int main()
{
    int n, capacity;
    int choice;

    printf("Enter initial number of students: ");
    scanf("%d", &n);
    getchar();

    while(n < 0)
    {
        printf("Enter a valid number: ");
        scanf("%d", &n);
        getchar();
    }

    printf("Enter hall capacity: ");
    scanf("%d", &capacity);
    getchar();

    while(capacity <= 0 || capacity > 99)
    {
        printf("Enter hall capacity between 1 and 99: ");
        scanf("%d", &capacity);
        getchar();
    }

    struct Seat *students = NULL;

    if(n > 0)
    {
        students = malloc(n * sizeof(struct Seat));

        if(students == NULL)
        {
            printf("Memory allocation failed.\n");
            return 1;
        }
    }

    int initialCount = n;

    for(int i = 0; i < initialCount; i++)
    {
        char name[200];

        printf("\nEnter student name: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';

        while(strlen(name) == 0)
        {
            printf("Name cannot be empty. Enter again: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';
        }

        char roll[15];

        while(1)
        {
            printf("Enter roll number: ");
            scanf("%14s", roll);
            getchar();

            if(!isValidRoll(roll))
            {
                printf("Invalid roll number! Enter 6-12 alphanumeric characters.\n");
            }
            else if(rollExists(students, i, roll))
            {
                printf("Duplicate roll number! Enter another roll number.\n");
            }
            else
            {
                break;
            }
        }

        students[i].studentName = malloc(strlen(name) + 1);

        if(students[i].studentName == NULL)
        {
            printf("Memory allocation failed.\n");

            for(int j = 0; j < i; j++)
            {
                free(students[j].studentName);
            }

            free(students);
            return 1;
        }

        strcpy(students[i].studentName, name);
        strcpy(students[i].rollNumber, roll);
    }

    sortStudents(students, n);
    generateSeats(students, n, capacity);

    do
    {
        printf("\n========== STUDENT EXAM SEATING SYSTEM ==========\n");
        printf("1. Add Student\n");
        printf("2. Remove Student\n");
        printf("3. Search Student\n");
        printf("4. Display Seating Plan\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch(choice)
        {
            case 1:
                addStudent(&students, &n, capacity);
                break;

            case 2:
                removeStudent(&students, &n, capacity);
                break;

            case 3:
                searchStudent(students, n);
                break;

            case 4:
                displaySeatingPlan(students, n);
                break;

            case 5:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while(choice != 5);

    for(int i = 0; i < n; i++)
    {
        free(students[i].studentName);
    }

    free(students);

    return 0;
}

