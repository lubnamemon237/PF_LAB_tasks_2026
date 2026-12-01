
#include <stdio.h>
#include <string.h>

struct Address
{
    char street[40];
    char city[30];
    char postalCode[10];
};

struct timeStamp
{
    int hour;
    int minute;
    int second;
};

struct pizzaOrder
{
    int orderId;
    char customerName[30];
    struct Address address;
    struct timeStamp orderTime;
    struct timeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct pizzaOrder *a, struct pizzaOrder *b)
{
    struct pizzaOrder temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct pizzaOrder *a, struct pizzaOrder *b)
{
    printf("\n%-20s %-25s %-25s\n", "Information", "Order 1", "Order 2");
    printf("-----------------------------------------------------------------------\n");

    printf("%-20s %-25d %-25d\n", "Order ID", a->orderId, b->orderId);
    printf("%-20s %-25s %-25s\n", "Customer", a->customerName, b->customerName);
    printf("%-20s %-25s %-25s\n", "City", a->address.city, b->address.city);
    printf("%-20s %-25s %-25s\n", "Street", a->address.street, b->address.street);
    printf("%-20s %-25s %-25s\n", "Postal Code", a->address.postalCode, b->address.postalCode);

    printf("%-20s %02d:%02d:%02d                    %02d:%02d:%02d\n","Order Time",a->orderTime.hour, a->orderTime.minute, a->orderTime.second,
           b->orderTime.hour, b->orderTime.minute, b->orderTime.second);

    printf("%-20s %02d:%02d:%02d              %02d:%02d:%02d\n",
           "Delivery Time",
           a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second,
           b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);

    printf("%-20s %-25c %-25c\n", "Pizza Size", a->pizzaSize, b->pizzaSize);
    printf("%-20s %-25.2f %-25.2f\n", "Price", a->price, b->price);
}

int main()
{
    struct pizzaOrder order1, order2;

    printf("Enter details for Order 1\n");

    printf("Enter customer order id: ");
    scanf("%d", &order1.orderId);

    getchar();

    printf("Enter customer name: ");
    fgets(order1.customerName, 30, stdin);
    order1.customerName[strcspn(order1.customerName, "\n")] = '\0';

    printf("Enter city name: ");
    fgets(order1.address.city, 30, stdin);
    order1.address.city[strcspn(order1.address.city, "\n")] = '\0';

    printf("Enter street name: ");
    fgets(order1.address.street, 40, stdin);
    order1.address.street[strcspn(order1.address.street, "\n")] = '\0';

    printf("Enter postal code: ");
    fgets(order1.address.postalCode, 10, stdin);
    order1.address.postalCode[strcspn(order1.address.postalCode, "\n")] = '\0';

    printf("Enter hours: ");
    scanf("%d", &order1.orderTime.hour);

    printf("Enter minutes: ");
    scanf("%d", &order1.orderTime.minute);

    printf("Enter seconds: ");
    scanf("%d", &order1.orderTime.second);

    printf("Enter pizza size: ");
    scanf(" %c", &order1.pizzaSize);

    printf("Enter price: ");
    scanf("%f", &order1.price);


    printf("\nEnter details for Order 2\n");

    printf("Enter customer order id: ");
    scanf("%d", &order2.orderId);

    getchar();

    printf("Enter customer name: ");
    fgets(order2.customerName, 30, stdin);
    order2.customerName[strcspn(order2.customerName, "\n")] = '\0';

    printf("Enter city name: ");
    fgets(order2.address.city, 30, stdin);
    order2.address.city[strcspn(order2.address.city, "\n")] = '\0';

    printf("Enter street name: ");
    fgets(order2.address.street, 40, stdin);
    order2.address.street[strcspn(order2.address.street, "\n")] = '\0';

    printf("Enter postal code: ");
    fgets(order2.address.postalCode, 10, stdin);
    order2.address.postalCode[strcspn(order2.address.postalCode, "\n")] = '\0';

    printf("Enter hours: ");
    scanf("%d", &order2.orderTime.hour);

    printf("Enter minutes: ");
    scanf("%d", &order2.orderTime.minute);

    printf("Enter seconds: ");
    scanf("%d", &order2.orderTime.second);

    printf("Enter pizza size: ");
    scanf(" %c", &order2.pizzaSize);

    printf("Enter price: ");
    scanf("%f", &order2.price);


    int result = 0;

    for(int i = 0; order1.address.city[i] != '\0' &&order2.address.city[i] != '\0'; i++)
    {
        if(order1.address.city[i] < order2.address.city[i])
        {
            result = 1;
            break;
        }
        else if(order1.address.city[i] > order2.address.city[i])
        {
            result = 2;
            break;
        }
    }

    if(result == 0)
    {
        int len1 = strlen(order1.address.city);
        int len2 = strlen(order2.address.city);

        if(len1 < len2)
        {
            result = 1;
        }
        else if(len2 < len1)
        {
            result = 2;
        }
    }

    if(result == 1)
    {
        printf("\n%s comes first alphabetically\n", order1.address.city);
    }
    else if(result == 2)
    {
        printf("\n%s comes first alphabetically\n", order2.address.city);
    }
    else
    {
        printf("\nBoth cities are equal\n");
    }


    int i = 0;
    int invalid = 0;

    while(order1.address.postalCode[i] != '\0')
    {
        if(order1.address.postalCode[i] < '0' ||order1.address.postalCode[i] > '9')
        {
            invalid = 1;
            break;
        }
        i++;
    }

    if(invalid == 1 || order1.address.postalCode[0] == '\0')
    {
        printf("Order 1: Invalid postal code\n");
    }
    else
    {
        printf("Order 1: Valid postal code\n");
    }

    i = 0;
    invalid = 0;

    while(order2.address.postalCode[i] != '\0')
    {
        if(order2.address.postalCode[i] < '0' || order2.address.postalCode[i] > '9')
        {
            invalid = 1;
            break;
        }
        i++;
    }

    if(invalid == 1 || order2.address.postalCode[0] == '\0')
    {
        printf("Order 2: Invalid postal code\n");
    }
    else
    {
        printf("Order 2: Valid postal code\n");
    }


    int time1, time2;

    time1 = (order1.orderTime.hour * 3600) + (order1.orderTime.minute * 60) +order1.orderTime.second;

    time2 = (order2.orderTime.hour * 3600) +(order2.orderTime.minute * 60) +order2.orderTime.second;

    if(time1 < time2)
    {
        printf("Order 1 was placed earlier\n");
    }
    else if(time2 < time1)
    {
        printf("Order 2 was placed earlier\n");
    }
    else
    {
        printf("Both orders were placed at the same time\n");
    }

	printf("\nBefore swapping:\n");
    printf("Order 1 customer: %s\n", order1.customerName);
    printf("Order 2 customer: %s\n", order2.customerName);

    swapOrders(&order1, &order2);

    printf("\nAfter swapping:\n");
    printf("Order 1 customer: %s\n", order1.customerName);
    printf("Order 2 customer: %s\n", order2.customerName);


    int addMinutes;

    do
    {
        printf("\nEnter minutes to add (1-120): ");
        scanf("%d", &addMinutes);

        if(addMinutes < 1 || addMinutes > 120)
        {
            printf("Invalid minutes. Enter again.\n");
        }

    } while(addMinutes < 1 || addMinutes > 120);


    order1.deliveryTime = order1.orderTime;
    order1.deliveryTime.minute += addMinutes;

    while(order1.deliveryTime.minute >= 60)
    {
        order1.deliveryTime.minute -= 60;
        order1.deliveryTime.hour++;

        if(order1.deliveryTime.hour >= 24)
        {
            order1.deliveryTime.hour = 0;
            printf("Next day delivery for %s\n", order1.customerName);
        }
    }


    order2.deliveryTime = order2.orderTime;
    order2.deliveryTime.minute += addMinutes;

    while(order2.deliveryTime.minute >= 60)
    {
        order2.deliveryTime.minute -= 60;
        order2.deliveryTime.hour++;

        if(order2.deliveryTime.hour >= 24)
        {
            order2.deliveryTime.hour = 0;
            printf("Next day delivery for %s\n", order2.customerName);
        }
    }


    printComparison(&order1, &order2);


    float prices[2] = {order1.price, order2.price};
    float highest = prices[0];

    for(int i = 1; i < 2; i++)
    {
        if(prices[i] > highest)
        {
            highest = prices[i];
        }
    }

    printf("\nHighest price: Rs.%.2f\n", highest);

    if(order1.price > order2.price)
    {
        printf("Order 1 has higher price by Rs.%.2f\n",
               order1.price - order2.price);
    }
    else if(order2.price > order1.price)
    {
        printf("Order 2 has higher price by Rs.%.2f\n",
               order2.price - order1.price);
    }
    else
    {
        printf("Both orders have equal prices\n");
    }

    return 0;
}

