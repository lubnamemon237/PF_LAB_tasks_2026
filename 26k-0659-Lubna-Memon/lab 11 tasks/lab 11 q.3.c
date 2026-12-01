
#include <stdio.h>
#include <ctype.h>

struct Character
{
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
};

void printRoster(struct Character *arr, int n)
{
    printf("\n========== CHARACTER ROSTER ==========\n");

    printf("%-15s %-8s %-6s %-6s %-6s %-6s %-12s\n",
           "Name", "Class", "HP", "ATK", "DEF", "SPD", "Power Score");

    for(int i = 0; i < n; i++)
    {
        printf("%-15s %-8c %-6d %-6d %-6d %-6d %-12.2f\n",
               arr[i].name,
               arr[i].classType,
               arr[i].health,
               arr[i].attack,
               arr[i].defense,
               arr[i].speed,
               arr[i].powerScore);
    }
}

void printCharacterCard(struct Character *c)
{
    printf("\n========== CHARACTER CARD ==========\n");

    printf("Name        : %s\n", c->name);
    printf("Class       : %c\n", c->classType);
    printf("Health      : %d\n", c->health);
    printf("Attack      : %d\n", c->attack);
    printf("Defense     : %d\n", c->defense);
    printf("Speed       : %d\n", c->speed);
    printf("Power Score : %.2f\n", c->powerScore);

    printf("====================================\n");
}

int main()
{
    int N;

    printf("Enter number of characters: ");
    scanf("%d", &N);

    while(N <= 0)
    {
        printf("Enter a valid number: ");
        scanf("%d", &N);
    }

    struct Character arr[N];

    for(int i = 0; i < N; i++)
    {
        int duplicate;

        do
        {
            duplicate = 0;

            printf("\nEnter character name: ");
            scanf(" %29[^\n]", arr[i].name);

            for(int j = 0; j < i; j++)
            {
                int k = 0;

                while(arr[i].name[k] != '\0' &&
                      arr[j].name[k] != '\0' &&
                      tolower((unsigned char)arr[i].name[k]) ==
                      tolower((unsigned char)arr[j].name[k]))
                {
                    k++;
                }

                if(arr[i].name[k] == '\0' &&
                   arr[j].name[k] == '\0')
                {
                    duplicate = 1;
                    printf("Duplicate name! Enter another name.\n");
                    break;
                }
            }

        } while(duplicate == 1);

        printf("Enter class (W = Warrior, M = Mage, A = Archer): ");
        scanf(" %c", &arr[i].classType);

        while(arr[i].classType != 'W' &&arr[i].classType != 'M' &&arr[i].classType != 'A' &&arr[i].classType != 'w' &&arr[i].classType != 'm' &&
              arr[i].classType != 'a')
        {
            printf("Invalid class! Enter W, M or A: ");
            scanf(" %c", &arr[i].classType);
        }

        arr[i].classType = toupper((unsigned char)arr[i].classType);

        printf("Enter health (100-1000): ");
        scanf("%d", &arr[i].health);

        printf("Enter attack (10-100): ");
        scanf("%d", &arr[i].attack);

        printf("Enter defense (10-100): ");
        scanf("%d", &arr[i].defense);

        printf("Enter speed (10-100): ");
        scanf("%d", &arr[i].speed);
    }

    for(int i = 0; i < N; i++)
    {
        while(arr[i].health < 100 || arr[i].health > 1000)
        {
            printf("Invalid health! Enter again (100-1000): ");
            scanf("%d", &arr[i].health);
        }

        while(arr[i].attack < 10 || arr[i].attack > 100)
        {
            printf("Invalid attack! Enter again (10-100): ");
            scanf("%d", &arr[i].attack);
        }

        while(arr[i].defense < 10 || arr[i].defense > 100)
        {
            printf("Invalid defense! Enter again (10-100): ");
            scanf("%d", &arr[i].defense);
        }

        while(arr[i].speed < 10 || arr[i].speed > 100)
        {
            printf("Invalid speed! Enter again (10-100): ");
            scanf("%d", &arr[i].speed);
        }
    }

    for(int i = 0; i < N; i++)
    {
        arr[i].powerScore =
            (arr[i].health * 0.3) +
            (arr[i].attack * 0.3) +
            (arr[i].defense * 0.2) +
            (arr[i].speed * 0.2);
    }

    int highestIndex = 0;
    int i = 1;

    while(i < N)
    {
        if(arr[i].powerScore > arr[highestIndex].powerScore)
        {
            highestIndex = i;
        }

        i++;
    }

    printf("\nHighest Power Character: %s\n",
           arr[highestIndex].name);

    printf("Highest Power Score: %.2f\n",
           arr[highestIndex].powerScore);

    int warriors = 0;
    int mages = 0;
    int archers = 0;

    for(int i = 0; i < N; i++)
    {
        if(arr[i].classType == 'W')
        {
            warriors++;
        }
        else if(arr[i].classType == 'M')
        {
            mages++;
        }
        else if(arr[i].classType == 'A')
        {
            archers++;
        }
    }

    printf("\n========== CLASS COUNTS ==========\n");
    printf("Warriors: %d\n", warriors);
    printf("Mages   : %d\n", mages);
    printf("Archers : %d\n", archers);
    
    printf("\n========== OVERPOWERED CHARACTERS ==========\n");

    for(int i = 0; i < N; i++)
    {
        if(arr[i].powerScore > 700 && arr[i].attack > 80)
        {
            printf("Warning! %s is overpowered.\n", arr[i].name);
        }
    }
    printRoster(arr, N);

    printCharacterCard(&arr[highestIndex]);

    return 0;
}

