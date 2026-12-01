
#include <stdio.h>
#include <stdlib.h>

struct Reading
{
    int hour;
    int minute;
    float temperature;
};

int isValidTime(int hour, int minute)
{
    return hour >= 0 && hour <= 23 &&
           minute >= 0 && minute <= 59;
}

int isEarlier(struct Reading current, struct Reading previous)
{
    if(current.hour < previous.hour)
        return 1;

    if(current.hour == previous.hour &&
       current.minute < previous.minute)
        return 1;

    return 0;
}

void displayTime(struct Reading r)
{
    printf("%02d:%02d", r.hour, r.minute);
}

void addReading(struct Reading **readings, int *n)
{
    struct Reading newReading;

    printf("\nEnter hour (0-23): ");
    scanf("%d", &newReading.hour);

    printf("Enter minute (0-59): ");
    scanf("%d", &newReading.minute);

    while(!isValidTime(newReading.hour, newReading.minute))
    {
        printf("Invalid time! Enter again.\n");

        printf("Enter hour (0-23): ");
        scanf("%d", &newReading.hour);

        printf("Enter minute (0-59): ");
        scanf("%d", &newReading.minute);
    }

    if(*n > 0 && isEarlier(newReading, (*readings)[*n - 1]))
    {
        printf("Reading rejected! Time cannot be earlier than the previous reading.\n");
        return;
    }

    printf("Enter temperature: ");
    scanf("%f", &newReading.temperature);

    struct Reading *temp = realloc(*readings,
                                    (*n + 1) * sizeof(struct Reading));

    if(temp == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    *readings = temp;

    (*readings)[*n] = newReading;

    (*n)++;

    printf("Reading added successfully.\n");
}

void deleteReading(struct Reading **readings, int *n)
{
    int position;

    if(*n == 0)
    {
        printf("No readings available.\n");
        return;
    }

    printf("Enter reading number to delete (1-%d): ", *n);
    scanf("%d", &position);

    if(position < 1 || position > *n)
    {
        printf("Invalid reading number.\n");
        return;
    }

    position--;

    for(int i = position; i < *n - 1; i++)
    {
        (*readings)[i] = (*readings)[i + 1];
    }

    (*n)--;

    if(*n == 0)
    {
        free(*readings);
        *readings = NULL;
    }
    else
    {
        struct Reading *temp = realloc(*readings,
                                       (*n) * sizeof(struct Reading));

        if(temp != NULL)
        {
            *readings = temp;
        }
    }

    printf("Reading deleted successfully.\n");
}

void displayReadings(struct Reading *readings, int n)
{
    if(n == 0)
    {
        printf("No readings available.\n");
        return;
    }

    printf("\n========== TEMPERATURE READINGS ==========\n");

    printf("%-10s %-15s\n", "Time", "Temperature");

    for(int i = 0; i < n; i++)
    {
        printf("%02d:%02d     %.2f C\n",
               readings[i].hour,
               readings[i].minute,
               readings[i].temperature);
    }
}

void generateReport(struct Reading *readings, int n,
                    float highThreshold, float lowThreshold)
{
    if(n == 0)
    {
        printf("No readings available to generate report.\n");
        return;
    }

    float highest = readings[0].temperature;
    float lowest = readings[0].temperature;

    int highestIndex = 0;
    int lowestIndex = 0;

    float total = 0;

    int highAlerts = 0;
    int lowAlerts = 0;

    int suddenChanges = 0;

    int currentAlert = 0;
    int longestAlert = 0;

    for(int i = 0; i < n; i++)
    {
        total += readings[i].temperature;

        if(readings[i].temperature > highest)
        {
            highest = readings[i].temperature;
            highestIndex = i;
        }

        if(readings[i].temperature < lowest)
        {
            lowest = readings[i].temperature;
            lowestIndex = i;
        }

        if(readings[i].temperature >= highThreshold)
        {
            highAlerts++;
            currentAlert++;

            if(currentAlert > longestAlert)
            {
                longestAlert = currentAlert;
            }
        }
        else
        {
            currentAlert = 0;
        }

        if(readings[i].temperature <= lowThreshold)
        {
            lowAlerts++;
        }

        if(i > 0)
        {
            float difference = readings[i].temperature -
                               readings[i - 1].temperature;

            if(difference < 0)
            {
                difference = -difference;
            }

            if(difference > 5)
            {
                suddenChanges++;
            }
        }
    }

    float average = total / n;
    float range = highest - lowest;

    printf("\n========== DAILY TEMPERATURE REPORT ==========\n");

    printf("\nTotal readings: %d\n", n);

    printf("\nHighest temperature: %.2f C\n", highest);
    printf("Recorded at: ");
    displayTime(readings[highestIndex]);

    printf("\n\nLowest temperature: %.2f C\n", lowest);
    printf("Recorded at: ");
    displayTime(readings[lowestIndex]);

    printf("\n\nAverage temperature: %.2f C\n", average);

    printf("Temperature range: %.2f C\n", range);

    printf("\nHigh alert threshold: %.2f C\n", highThreshold);
    printf("High alert readings: %d\n", highAlerts);

    printf("\nLow alert threshold: %.2f C\n", lowThreshold);
    printf("Low alert readings: %d\n", lowAlerts);

    printf("\nSudden changes greater than 5 C: %d\n",
           suddenChanges);

    printf("\nLongest continuous high alert period: %d readings\n",
           longestAlert);

    if(longestAlert > 0)
    {
        printf("Warning! Continuous high temperature alert detected.\n");
    }

    printf("\n========== SUDDEN TEMPERATURE CHANGES ==========\n");

    int found = 0;

    for(int i = 1; i < n; i++)
    {
        float difference = readings[i].temperature -
                           readings[i - 1].temperature;

        if(difference < 0)
        {
            difference = -difference;
        }

        if(difference > 5)
        {
            printf("Change between ");

            displayTime(readings[i - 1]);

            printf(" and ");

            displayTime(readings[i]);

            printf(" : %.2f C\n", difference);

            found = 1;
        }
    }

    if(!found)
    {
        printf("No sudden temperature changes found.\n");
    }

    printf("\n========== END OF REPORT ==========\n");
}

int main()
{
    struct Reading *readings = NULL;

    int n;
    int choice;

    float highThreshold;
    float lowThreshold;

    printf("Enter high alert threshold: ");
    scanf("%f", &highThreshold);

    printf("Enter low alert threshold: ");
    scanf("%f", &lowThreshold);

    while(lowThreshold >= highThreshold)
    {
        printf("Low threshold must be less than high threshold.\n");

        printf("Enter high alert threshold: ");
        scanf("%f", &highThreshold);

        printf("Enter low alert threshold: ");
        scanf("%f", &lowThreshold);
    }

    printf("\nEnter initial number of readings: ");
    scanf("%d", &n);

    while(n < 0)
    {
        printf("Enter a valid number: ");
        scanf("%d", &n);
    }

    if(n > 0)
    {
        readings = malloc(n * sizeof(struct Reading));

        if(readings == NULL)
        {
            printf("Memory allocation failed.\n");
            return 1;
        }
    }

    int initialCount = n;

    for(int i = 0; i < initialCount; i++)
    {
        printf("\n========== READING %d ==========\n", i + 1);

        printf("Enter hour (0-23): ");
        scanf("%d", &readings[i].hour);

        printf("Enter minute (0-59): ");
        scanf("%d", &readings[i].minute);

        while(!isValidTime(readings[i].hour, readings[i].minute))
        {
            printf("Invalid time! Enter again.\n");

            printf("Enter hour (0-23): ");
            scanf("%d", &readings[i].hour);

            printf("Enter minute (0-59): ");
            scanf("%d", &readings[i].minute);
        }

        if(i > 0)
        {
            while(isEarlier(readings[i], readings[i - 1]))
            {
                printf("Time cannot be earlier than previous reading.\n");

                printf("Enter hour (0-23): ");
                scanf("%d", &readings[i].hour);

                printf("Enter minute (0-59): ");
                scanf("%d", &readings[i].minute);

                while(!isValidTime(readings[i].hour, readings[i].minute))
                {
                    printf("Invalid time! Enter again.\n");

                    printf("Enter hour (0-23): ");
                    scanf("%d", &readings[i].hour);

                    printf("Enter minute (0-59): ");
                    scanf("%d", &readings[i].minute);
                }
            }
        }

        printf("Enter temperature: ");
        scanf("%f", &readings[i].temperature);
    }

    do
    {
        printf("\n========== TEMPERATURE MONITORING SYSTEM ==========\n");

        printf("1. Add New Reading\n");
        printf("2. Delete Incorrect Reading\n");
        printf("3. Display All Readings\n");
        printf("4. Generate Daily Report\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addReading(&readings, &n);
                break;

            case 2:
                deleteReading(&readings, &n);
                break;

            case 3:
                displayReadings(readings, n);
                break;

            case 4:
                generateReport(readings, n,
                               highThreshold, lowThreshold);
                break;

            case 5:
                printf("Exiting system.\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while(choice != 5);

    free(readings);

    return 0;
}

