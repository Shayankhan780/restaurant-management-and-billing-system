#include <stdio.h>
#include <string.h>
#include "menu.h"
#include "utils.h"

void displayMenu(const FoodItem menu[], int count)
{
    int i;
    int j;
    int seen;

    printLine(50);

    for (i = 0; i < count; i++)
    {
        seen = 0;

        for (j = 0; j < i; j++)
        {
            if (strcmp(menu[j].category, menu[i].category) == 0)
            {
                seen = 1;
                break;
            }
        }

        if (seen)
        {
            continue;
        }

        printf("\n--- %s ---\n", menu[i].category);

        for (j = 0; j < count; j++)
        {
            if (strcmp(menu[j].category, menu[i].category) == 0)
            {
                printf("%d. %-20s Rs. %-10.2f %s\n",
                       menu[j].id,
                       menu[j].name,
                       menu[j].price,
                       menu[j].available ? "Available" : "Not available");
            }
        }
    }

    printLine(50);
}

/* Finds a food item using its ID. */
const FoodItem *findFoodById(const FoodItem menu[], int count, int id)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (menu[i].id == id)
        {
            return &menu[i];
        }
    }

    return NULL;
}
/* changes the price of one item; returns 1 on success, 0 if refused */
int updateFoodPrice(FoodItem menu[], int count, int foodId, double newPrice)
{
    int i;

    if (newPrice <= 0)                       /* a price must be positive */
    {
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        if (menu[i].id == foodId)            /* found the item */
        {
            menu[i].price = roundMoney(newPrice);
            return 1;
        }
    }

    return 0;                                /* item not found */
}

/* flips available <-> not available; returns the new value, or -1 if not found */
int toggleAvailability(FoodItem menu[], int count, int foodId)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (menu[i].id == foodId)
        {
            if (menu[i].available == 1)
            {
                menu[i].available = 0;
            }
            else
            {
                menu[i].available = 1;
            }
            return menu[i].available;        /* tell the caller the new state */
        }
    }

    return -1;                               /* item not found */
}

/* Adds a new food item to the menu. */
int addFoodItem(FoodItem menu[], int *count, const char *name,
                const char *category, double price)
{
    int i;
    int newId;

    /* Check menu capacity */
    if (*count >= Max_Menu_Items)
    {
        printf("Menu is full (maximum 50 items).\n");
        return 0;
    }

    /* Validate price */
    if (price <= 0)
    {
        printf("Price must be positive.\n");
        return 0;
    }

    /* Check for duplicate food names */
    for (i = 0; i < *count; i++)
    {
        if (equalsIgnoreCase(menu[i].name, name))
        {
            printf("An item with this name already exists.\n");
            return 0;
        }
    }

    /* Generate the next food ID */
    newId = First_Food_ID;
        for (i = 0; i < *count; i++)
        {
            if (menu[i].id >= newId)
            {
                newId = menu[i].id + 1;
            }
        };

    /* Store the new food item */
    menu[*count].id = newId;

    strncpy(menu[*count].name, name,
            sizeof(menu[*count].name) - 1);
    menu[*count].name[sizeof(menu[*count].name) - 1] = '\0';

    strncpy(menu[*count].category, category,
            sizeof(menu[*count].category) - 1);
    menu[*count].category[sizeof(menu[*count].category) - 1] = '\0';

    menu[*count].price = roundMoney(price);
    menu[*count].available = 1;

    /* Increase menu item count */
    (*count)++;

    return 1;
}