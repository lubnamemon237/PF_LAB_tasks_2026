
#include <stdio.h>
#include <ctype.h>

struct Device
{
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
};

void toggleDevice(struct Device *d)
{
    if(d->isOn == 1)
    {
        d->isOn = 0;
        d->level = 0;
    }
    else
    {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(struct Device *d, int newLevel)
{
    if(newLevel < 0 || newLevel > 5)
    {
        printf("Invalid level! Enter level between 0 and 5.\n");
    }
    else if(d->isOn == 0)
    {
        printf("Device is OFF. Turn it ON first.\n");
    }
    else
    {
        d->level = newLevel;
        printf("Level updated successfully.\n");
    }
}

float calculatePowerUsage(struct Device *d, float hours)
{
    if(d->isOn == 1)
    {
        return d->powerRating * hours * (d->level / 5.0);
    }

    return 0;
}

void updateHours(struct Device *d, float hours)
{
    if(d->isOn == 1 && hours >= 0)
    {
        d->hoursUsed += hours;
    }
    else if(d->isOn == 0)
    {
        printf("Device is OFF. Hours cannot be updated.\n");
    }
    else
    {
        printf("Invalid hours.\n");
    }
}

void printDeviceStatus(struct Device *d)
{
    char type[10];
    char state[5];

    if(d->deviceType == 'L')
        sprintf(type, "Light");
    else if(d->deviceType == 'F')
        sprintf(type, "Fan");
    else
        sprintf(type, "AC");

    if(d->isOn == 1)
        sprintf(state, "ON");
    else
        sprintf(state, "OFF");

    printf("%s [%s] : %s (Level %d) : %.2fW : %.1f hrs\n",
           d->deviceName,
           type,
           state,
           d->level,
           d->powerRating * (d->level / 5.0),
           d->hoursUsed);
}

void masterOff(struct Device *devices, int n)
{
    struct Device *ptr;

    for(ptr = devices; ptr < devices + n; ptr++)
    {
        ptr->isOn = 0;
        ptr->level = 0;
    }

    printf("\nMaster OFF activated! All devices are OFF.\n");
}

int main()
{
    int N;

    printf("Enter number of devices: ");
    scanf("%d", &N);

    while(N <= 0)
    {
        printf("Enter a valid number: ");
        scanf("%d", &N);
    }

    struct Device devices[N];

    for(int i = 0; i < N; i++)
    {
        printf("\n========== DEVICE %d ==========\n", i + 1);

        printf("Enter device name: ");
        scanf(" %29[^\n]", devices[i].deviceName);

        printf("Enter device type (L/F/C): ");
        scanf(" %c", &devices[i].deviceType);

        devices[i].deviceType =
            toupper((unsigned char)devices[i].deviceType);

        while(devices[i].deviceType != 'L' &&
              devices[i].deviceType != 'F' &&
              devices[i].deviceType != 'C')
        {
            printf("Invalid type! Enter L, F or C: ");
            scanf(" %c", &devices[i].deviceType);

            devices[i].deviceType =
                toupper((unsigned char)devices[i].deviceType);
        }

        printf("Enter power rating: ");
        scanf("%f", &devices[i].powerRating);

        while(devices[i].powerRating <= 0)
        {
            printf("Enter a positive power rating: ");
            scanf("%f", &devices[i].powerRating);
        }

        printf("Enter state (1 = ON, 0 = OFF): ");
        scanf("%d", &devices[i].isOn);

        while(devices[i].isOn != 0 && devices[i].isOn != 1)
        {
            printf("Enter only 1 or 0: ");
            scanf("%d", &devices[i].isOn);
        }

        printf("Enter level (0-5): ");
        scanf("%d", &devices[i].level);

        while(devices[i].level < 0 || devices[i].level > 5)
        {
            printf("Invalid level! Enter 0-5: ");
            scanf("%d", &devices[i].level);
        }

        if(devices[i].isOn == 0)
        {
            devices[i].level = 0;
        }

        printf("Enter hours used today: ");
        scanf("%f", &devices[i].hoursUsed);

        while(devices[i].hoursUsed < 0)
        {
            printf("Enter valid hours: ");
            scanf("%f", &devices[i].hoursUsed);
        }
    }

    for(int i = 0; i < N; i++)
    {
        struct Device *ptr = &devices[i];

        int choice, newLevel;
        float extraHours;

        printf("\n========== CONTROL %s ==========\n",
               ptr->deviceName);

        printf("Toggle device? (1 = Yes, 0 = No): ");
        scanf("%d", &choice);

        if(choice == 1)
        {
            toggleDevice(ptr);
        }

        printf("Enter new level (0-5): ");
        scanf("%d", &newLevel);

        setLevel(ptr, newLevel);

        printf("Enter additional hours: ");
        scanf("%f", &extraHours);

        updateHours(ptr, extraHours);
    }

    int onCount = 0;
    float totalPower = 0;
    float highestUsage = -1;

    struct Device *mostPowerDevice = NULL;

    for(int i = 0; i < N; i++)
    {
        struct Device *ptr = &devices[i];

        if(ptr->isOn == 1)
        {
            onCount++;
        }

        float usage = calculatePowerUsage(ptr, ptr->hoursUsed);

        totalPower += usage;

        if(usage > highestUsage)
        {
            highestUsage = usage;
            mostPowerDevice = ptr;
        }
    }

    printf("\n========== SYSTEM SUMMARY ==========\n");

    printf("Devices ON: %d\n", onCount);

    if(mostPowerDevice != NULL)
    {
        printf("Highest consuming device: %s\n",
               mostPowerDevice->deviceName);

        printf("Its energy consumption: %.2f Wh\n",
               highestUsage);
    }

    printf("Total energy consumption: %.2f Wh\n",
           totalPower);

    printf("\n========== DEVICE STATUS ==========\n");

    for(int i = 0; i < N; i++)
    {
        struct Device *ptr = &devices[i];
        printDeviceStatus(ptr);
    }

    struct Device *highestHoursDevice = &devices[0];

    for(int i = 1; i < N; i++)
    {
        struct Device *ptr = &devices[i];

        if(ptr->hoursUsed > highestHoursDevice->hoursUsed)
        {
            highestHoursDevice = ptr;
        }
    }

    printf("\nDevice with highest hours: %s\n",
           highestHoursDevice->deviceName);

    printf("Hours used: %.1f\n",
           highestHoursDevice->hoursUsed);

    if(highestHoursDevice->hoursUsed > 8)
    {
        printf("WARNING! Device has been used for more than 8 hours.\n");
    }

    float totalKWh = totalPower / 1000.0;
    float totalCost = totalKWh * 15;

    printf("\n========== DAILY ENERGY BILL ==========\n");

    printf("Total energy: %.3f kWh\n", totalKWh);
    printf("Rate: Rs. 15 per kWh\n");
    printf("Total daily cost: Rs. %.2f\n", totalCost);

    masterOff(devices, N);

    return 0;
}

