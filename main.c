#include <stdio.h>
#include "config.h"
#include "structures.h"
#include "utils.h"
#include "filehandler.h"
#include "customer.h"
#include "admin.h"

void showMainMenu(void)
{
    printLine(40);
    printf("SMART RESTAURANT SYSTEM\n");
    printLine(40);
    printf("1. Customer Section\n");
    printf("2. Admin Login\n");
    printf("3. Exit\n");
    printLine(40);
}

int main(void)
{
    FoodItem menu[Max_Menu_Items];   /* menu array (max 50 items) */
    int menuCount;                   /* items actually loaded */
    int choice;

    /* load the menu once at program start */
    menuCount = loadMenu(menu, Max_Menu_Items);
    if (menuCount < 0)               /* -1 = file not found */
    {
        printf("Cannot open menu file\n");
        return 1;
    }

    do
    {
        showMainMenu();
        choice = readInt("Enter choice (1-3): ", 1, 3);

        switch (choice)
        {
            case 1:
                customerSection(menu, menuCount);
                break;
            case 2:
                adminSection(menu, &menuCount);
                break;
            case 3:
                printf("Goodbye!\n");
                break;
        }
    } while (choice != 3);

    return 0;
}