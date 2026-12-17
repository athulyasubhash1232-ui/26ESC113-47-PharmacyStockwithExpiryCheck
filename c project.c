#include <stdio.h>
#include <string.h>

#define MAX 50
#define NAME_LEN 50

int main(void)
{
    char medicine[MAX][NAME_LEN];
    int quantity[MAX];
    float price[MAX];
    int count = 0;
    int choice, i, sno, sellQty;

    do
    {
        printf("\n===== PHARMACY STOCK MENU =====\n");
        printf("1. Add medicine\n");
        printf("2. View all medicines\n");
        printf("3. Sell medicine\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");
            return 1;
        }

        switch (choice)
        {
            case 1:
                /* Add a new medicine record */
                if (count >= MAX)
                {
                    printf("Stock list is full.\n");
                    break;
                }

                printf("Enter medicine name: ");
                scanf(" %49[^\n]", medicine[count]);

                printf("Enter quantity: ");
                if (scanf("%d", &quantity[count]) != 1)
                {
                    printf("Invalid quantity.\n");
                    return 1;
                }

                printf("Enter price per unit: ");
                if (scanf("%f", &price[count]) != 1)
                {
                    printf("Invalid price.\n");
                    return 1;
                }

                if (quantity[count] < 0 || price[count] < 0)
                {
                    printf("Quantity and price cannot be negative.\n");
                }
                else
                {
                    count++;
                    printf("Medicine added successfully. S.No. = %d\n", count);
                }
                break;

            case 2:
                /* Display all stored medicine records */
                if (count == 0)
                {
                    printf("No medicines available.\n");
                }
                else
                {
                    printf("\nS.No. Medicine                          Quantity   Price\n");
                    printf("----------------------------------------------------------\n");

                    for (i = 0; i < count; i++)
                    {
                        printf("%-6d %-32s %-10d %.2f\n",
                               i + 1, medicine[i], quantity[i], price[i]);
                    }
                }
                break;

            case 3:
                /* Sell medicine and reduce the available stock */
                if (count == 0)
                {
                    printf("No medicines available to sell.\n");
                    break;
                }

                printf("\nS.No. Medicine                          Quantity\n");
                printf("------------------------------------------------\n");

                for (i = 0; i < count; i++)
                {
                    printf("%-6d %-32s %d\n",
                           i + 1, medicine[i], quantity[i]);
                }

                printf("Enter medicine S.No. to sell: ");
                if (scanf("%d", &sno) != 1)
                {
                    printf("Invalid serial number.\n");
                    return 1;
                }

                if (sno < 1 || sno > count)
                {
                    printf("Invalid S.No.\n");
                    break;
                }

                printf("Enter quantity to sell: ");
                if (scanf("%d", &sellQty) != 1)
                {
                    printf("Invalid quantity.\n");
                    return 1;
                }

                if (sellQty <= 0)
                {
                    printf("Enter a quantity greater than zero.\n");
                }
                else if (sellQty > quantity[sno - 1])
                {
                    printf("Insufficient stock.\n");
                }
                else
                {
                    quantity[sno - 1] -= sellQty;

                    printf("Sale successful: %s\n", medicine[sno - 1]);
                    printf("Quantity sold: %d\n", sellQty);
                    printf("Remaining stock: %d\n", quantity[sno - 1]);
                }
                break;

            case 4:
                printf("Exiting pharmacy stock system. Thank you!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 4);

    return 0;
}
