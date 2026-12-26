#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"
#include "filehandler.h"

/* Default menu ko file mein save karta hai. */
/* writes a sample menu; returns 1 on success, 0 on failure */
static int createDefaultMenu(void)
{
    FILE *fp;
    int i;

    const char *lines[] = {
        "101|Zinger Burger|Burgers|450.00|1\n",
        "102|Beef Burger|Burgers|550.00|1\n",
        "103|Chicken Burger|Burgers|400.00|1\n",
        "201|Margherita Pizza|Pizza|900.00|1\n",
        "202|Fajita Pizza|Pizza|1100.00|1\n",
        "301|Club Sandwich|Sandwiches|400.00|1\n",
        "302|Grilled Sandwich|Sandwiches|350.00|1\n",
        "401|French Fries|Fast Food|200.00|1\n",
        "402|Chicken Nuggets|Fast Food|350.00|1\n",
        "501|Cola|Drinks|100.00|1\n",
        "502|Orange Juice|Drinks|180.00|1\n",
        "601|Chocolate Cake|Desserts|300.00|1\n",
        "602|Ice Cream|Desserts|150.00|1\n"
    };

    int total = sizeof(lines) / sizeof(lines[0]);

    fp = fopen(File_Menu, "w");

    if (fp == NULL)
    {
        return 0;
    }

    for (i = 0; i < total; i++)
    {
        fputs(lines[i], fp);
    }

    fclose(fp);

    return 1;
}
// Menu ko load kar rahan hain 

int loadMenu(FoodItem menu[], int maxItems)
{
    FILE *fp;
    char line[Line_Size];
    char *id;
    char *name;
    char *category;
    char *price;
    char *available;
    int count = 0;

    /* Menu file ko reading mode mein open karta hai. */
    /* 1. open FILE_MENU for reading; if NULL, return -1        */
    fp = fopen(File_Menu, "r");

    if (fp == NULL)
    {
        if (!createDefaultMenu())
        {
            return -1;                   /* cannot even create the file */
        }
        fp = fopen(File_Menu, "r");      /* try to open it again */
        if (fp == NULL)
        {
            return -1;
        }
    }
    /* 2. while (count < maxItems && fgets(...) != NULL):
        a. cut the newline
        b. split the five fields with strtok
        c. if ANY of the five is NULL: continue (skip the line)
        d. fill menu[count]: id, name, category, price, available
          e. count++                                            */
    while (count < maxItems && fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';

        id = strtok(line, "|");
        name = strtok(NULL, "|");
        category = strtok(NULL, "|");
        price = strtok(NULL, "|");
        available = strtok(NULL, "|");

        if (id == NULL || name == NULL || category == NULL ||
            price == NULL || available == NULL)
        {
            continue;
        }

        menu[count].id = atoi(id);

        snprintf(menu[count].name, sizeof(menu[count].name), "%s", name);
        snprintf(menu[count].category, sizeof(menu[count].category), "%s", category);

        menu[count].price = atof(price);
        menu[count].available = atoi(available);

        count++;
    }

    fclose(fp);

    return count;
}

/* Finds a customer using their phone number. */
int findCustomerByPhone(const char *phone, Customer *result)
{
    FILE *fp;
    char line[Line_Size];
    char *id;
    char *name;
    char *filePhone;

    fp = fopen(File_Customers, "r");

    if (fp == NULL)
    {
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';

        id = strtok(line, "|");
        name = strtok(NULL, "|");
        filePhone = strtok(NULL, "|");

        if (id == NULL || name == NULL || filePhone == NULL)
        {
            continue;
        }

        if (strcmp(filePhone, phone) == 0)
        {
            result->customer_id = atoi(id);

            snprintf(result->name, sizeof(result->name), "%s", name);
            snprintf(result->phone, sizeof(result->phone), "%s", filePhone);

            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    return 0;
}

/* finds the highest customer ID in the file and returns it + 1 */
int getNextCustomerId(void)
{
    FILE *fp;
    char line[Line_Size];
    char *id;
    int value;
    int highest = 0;

    fp = fopen(File_Customers, "r");
    if (fp == NULL)                        /* no file yet: first customer */
    {
        return First_Customer_ID;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';
        id = strtok(line, "|");
        if (id == NULL)
        {
            continue;
        }
        value = atoi(id);
        if (value > highest)
        {
            highest = value;
        }
    }

    fclose(fp);

    if (highest < First_Customer_ID)
    {
        return First_Customer_ID;
    }
    return highest + 1;
}

/* gives the customer an ID and appends one line to customers.txt */
int saveCustomer(Customer *customer)
{
    FILE *fp;

    customer->customer_id = getNextCustomerId();

    fp = fopen(File_Customers, "a");       /* "a" = append at the end */
    if (fp == NULL)
    {
        return 0;
    }

    fprintf(fp, "%d|%s|%s\n", customer->customer_id, customer->name, customer->phone);
    fclose(fp);
    return 1;
}

/* finds the highest order ID in the file and returns it + 1 */
int getNextOrderId(void)
{
    FILE *fp;
    char line[Line_Size];
    char *id;
    int value;
    int highest = 0;

    fp = fopen(File_Orders, "r");
    if (fp == NULL)                        /* no file yet: first order */
    {
        return First_Order_ID;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';
        id = strtok(line, "|");
        if (id == NULL)
        {
            continue;
        }
        value = atoi(id);
        if (value > highest)
        {
            highest = value;
        }
    }

    fclose(fp);

    if (highest < First_Order_ID)
    {
        return First_Order_ID;
    }
    return highest + 1;
}

/* Saves order details and individual items into text files. */
int saveOrder(const Order *order, const Cart *cart)
{
    FILE *fp;
    int i;

    /* Open order items file in append mode */
    fp = fopen(File_Order_Items, "a");

    if (fp == NULL)
    {
        return 0;
    }

    /* Save every item belonging to this order */
    for (i = 0; i < cart->item_count; i++)
    {
        fprintf(fp, "%d|%d|%s|%.2f|%d|%.2f\n",
                order->orderId,
                cart->items[i].foodId,
                cart->items[i].name,
                cart->items[i].price,
                cart->items[i].quantity,
                cart->items[i].lineTotal);
    }

    fclose(fp);

    /* Open orders file in append mode */
    fp = fopen(File_Orders, "a");

    if (fp == NULL)
    {
        return 0;
    }

    /* Save main order information */
    fprintf(fp, "%d|%d|%s|%.2f|%.2f|%.2f|%.2f|%s|%s\n",
            order->orderId,
            order->customerId,
            order->dateTime,
            order->subtotal,
            order->discount,
            order->gst,
            order->final_Amount,
            order->payment,
            order->status);

    fclose(fp);

    return 1;
}

/* Creates the default admin account in the admin file. */
static int createDefaultAdmin(void)
{
    FILE *fp;

    fp = fopen(File_Admin, "w");

    if (fp == NULL)
    {
        return 0;
    }

    fputs("admin|admin123\n", fp);

    fclose(fp);
    return 1;
}

/* Checks whether the entered admin login details are correct. */
int verifyAdminLogin(const char *username, const char *password)
{
    FILE *fp;
    char line[Line_Size];
    char *fileUser;
    char *filePass;

    fp = fopen(File_Admin, "r");

    if (fp == NULL)
    {
        if (!createDefaultAdmin())
        {
            return 0;
        }

        fp = fopen(File_Admin, "r");

        if (fp == NULL)
        {
            return 0;
        }
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';

        fileUser = strtok(line, "|");
        filePass = strtok(NULL, "|");

        if (fileUser == NULL || filePass == NULL)
        {
            continue;
        }

        if (strcmp(fileUser, username) == 0 &&
            strcmp(filePass, password) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* Converts one orders.txt line into an Order structure. */
static int parseOrderLine(char *line, Order *order)
{
    char *f[9];
    int i;

    /* Remove newline characters */
    line[strcspn(line, "\r\n")] = '\0';

    /* Split the line into nine fields */
    f[0] = strtok(line, "|");

    for (i = 1; i < 9; i++)
    {
        f[i] = strtok(NULL, "|");
    }

    /* Check whether all fields exist */
    for (i = 0; i < 9; i++)
    {
        if (f[i] == NULL)
        {
            return 0;
        }
    }

    /* Convert and store order details */
    order->orderId = atoi(f[0]);
    order->customerId = atoi(f[1]);

    strncpy(order->dateTime, f[2], sizeof(order->dateTime) - 1);
    order->dateTime[sizeof(order->dateTime) - 1] = '\0';

    order->subtotal = atof(f[3]);
    order->discount = atof(f[4]);
    order->gst = atof(f[5]);
    order->final_Amount = atof(f[6]);

    strncpy(order->payment, f[7], sizeof(order->payment) - 1);
    order->payment[sizeof(order->payment) - 1] = '\0';

    strncpy(order->status, f[8], sizeof(order->status) - 1);
    order->status[sizeof(order->status) - 1] = '\0';

    return 1;
}

/* Gets an order from the file using its index. */
int getOrderByIndex(int index, Order *order)
{
    FILE *fp;
    char line[Line_Size];
    int position = 0;

    fp = fopen(File_Orders, "r");

    if (fp == NULL)
    {
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (!parseOrderLine(line, order))
        {
            continue;
        }

        if (position == index)
        {
            fclose(fp);
            return 1;
        }

        position++;
    }

    fclose(fp);
    return 0;
}

/* finds a customer by ID; returns 1 if found (and fills result), 0 if not */
int findCustomerById(int id, Customer *result)
{
    FILE *fp;
    char line[Line_Size];
    char *idText;
    char *name;
    char *phone;

    fp = fopen(File_Customers, "r");
    if (fp == NULL)                          /* no file yet: nobody to find */
    {
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';

        idText = strtok(line, "|");
        name = strtok(NULL, "|");
        phone = strtok(NULL, "|");
        if (idText == NULL || name == NULL || phone == NULL)
        {
            continue;                        /* broken line: skip it */
        }

        if (atoi(idText) == id)              /* numbers are compared with == */
        {
            result->customer_id = atoi(idText);

            strncpy(result->name, name, sizeof(result->name) - 1);
            result->name[sizeof(result->name) - 1] = '\0';

            strncpy(result->phone, phone, sizeof(result->phone) - 1);
            result->phone[sizeof(result->phone) - 1] = '\0';

            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}
/* finds one order by its ID; returns 1 if found, 0 if not */
int findOrderById(int orderId, Order *order)
{
    FILE *fp;
    char line[Line_Size];

    fp = fopen(File_Orders, "r");
    if (fp == NULL)
    {
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (parseOrderLine(line, order) && order->orderId == orderId)
        {
            fclose(fp);
            return 1;                        /* found it */
        }
    }

    fclose(fp);
    return 0;                                /* not found */
}

/* collects the items of one order; returns how many it found */
int loadOrderItems(int orderId, OrderItem items[], int maxItems)
{
    FILE *fp;
    char line[Line_Size];
    char *f[6];
    int i;
    int count = 0;

    fp = fopen(File_Order_Items, "r");
    if (fp == NULL)
    {
        return 0;
    }

    while (count < maxItems && fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';

        f[0] = strtok(line, "|");
        for (i = 1; i < 6; i++)
        {
            f[i] = strtok(NULL, "|");
        }

        if (f[0] == NULL || f[1] == NULL || f[2] == NULL ||
            f[3] == NULL || f[4] == NULL || f[5] == NULL)
        {
            continue;                        /* broken line */
        }

        if (atoi(f[0]) != orderId)
        {
            continue;                        /* belongs to another order */
        }

        items[count].orderId = atoi(f[0]);
        items[count].foodId = atoi(f[1]);
        strncpy(items[count].name, f[2], sizeof(items[count].name) - 1);
        items[count].name[sizeof(items[count].name) - 1] = '\0';
        items[count].price = atof(f[3]);
        items[count].quantity = atoi(f[4]);
        items[count].lineTotal = atof(f[5]);
        count++;
    }

    fclose(fp);
    return count;
}

/* Gets a customer from the file using its index. */
int getCustomerByIndex(int index, Customer *customer)
{
    FILE *fp;
    char line[Line_Size];
    char *idText;
    char *name;
    char *phone;
    int position = 0;

    fp = fopen(File_Customers, "r");

    if (fp == NULL)
    {
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';

        idText = strtok(line, "|");
        name = strtok(NULL, "|");
        phone = strtok(NULL, "|");

        if (idText == NULL || name == NULL || phone == NULL)
        {
            continue;
        }

        if (position == index)
        {
            customer->customer_id = atoi(idText);

            strncpy(customer->name, name,
                    sizeof(customer->name) - 1);
            customer->name[sizeof(customer->name) - 1] = '\0';

            strncpy(customer->phone, phone,
                    sizeof(customer->phone) - 1);
            customer->phone[sizeof(customer->phone) - 1] = '\0';

            fclose(fp);
            return 1;
        }

        position++;
    }

    fclose(fp);
    return 0;
}

/* Updates an order's status in the orders file. */
int updateOrderStatus(int orderId, const char *newStatus)
{
    FILE *in;
    FILE *out;
    char line[Line_Size];
    char original[Line_Size];
    Order order;
    int found = 0;

    /* Open the original orders file */
    in = fopen(File_Orders, "r");

    if (in == NULL)
    {
        return 0;
    }

    /* Create a temporary file */
    out = fopen(FILE_TEMP, "w");

    if (out == NULL)
    {
        fclose(in);
        return 0;
    }

    /* Read and process every order */
    while (fgets(line, sizeof(line), in) != NULL)
    {
        strncpy(original, line, sizeof(original) - 1);
        original[sizeof(original) - 1] = '\0';

        original[strcspn(original, "\r\n")] = '\0';

        if (parseOrderLine(line, &order) &&
            order.orderId == orderId)
        {
            strncpy(order.status, newStatus,
                    sizeof(order.status) - 1);
            order.status[sizeof(order.status) - 1] = '\0';

            fprintf(out, "%d|%d|%s|%.2f|%.2f|%.2f|%.2f|%s|%s\n",
                    order.orderId,
                    order.customerId,
                    order.dateTime,
                    order.subtotal,
                    order.discount,
                    order.gst,
                    order.final_Amount,
                    order.payment,
                    order.status);

            found = 1;
        }
        else
        {
            fprintf(out, "%s\n", original);
        }
    }

    /* Close both files */
    fclose(in);
    fclose(out);

    /* Check whether the requested order was found */
    if (!found)
    {
        remove(FILE_TEMP);
        return 0;
    }

    /* Replace the original file with the temporary file */
    remove(File_Orders);

    if (rename(FILE_TEMP, File_Orders) != 0)
    {
        return 0;
    }

    return 1;
}

/* Saves all food menu records to the menu file. */
int saveMenu(const FoodItem menu[], int count)
{
    FILE *fp;
    int i;

    /* Open temporary file */
    fp = fopen(FILE_TEMP, "w");

    if (fp == NULL)
    {
        return 0;
    }

    /* Write all menu items */
    for (i = 0; i < count; i++)
    {
        fprintf(fp, "%d|%s|%s|%.2f|%d\n",
                menu[i].id,
                menu[i].name,
                menu[i].category,
                menu[i].price,
                menu[i].available);
    }

    /* Close temporary file */
    fclose(fp);

    /* Replace original menu file */
    remove(File_Menu);

    if (rename(FILE_TEMP, File_Menu) != 0)
    {
        return 0;
    }

    return 1;
}