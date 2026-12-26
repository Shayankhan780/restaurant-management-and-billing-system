#include <stdio.h>
#include "config.h"
#include "admin.h"
#include "filehandler.h"
#include "utils.h"
#include "structures.h"
#include <string.h>
#include "menu.h"

/* Handles admin login with a limited number of attempts. */
static int adminLogin(void)
{
    char username[Line_Size];
    char password[Line_Size];
    int attempt;

    for (attempt = 1; attempt <= Max_Login_Attempts ; attempt++)
    {
        printf("Username: ");
        readLine(username, sizeof(username));
        trimSpaces(username);

        printf("Password: ");
        readLine(password, sizeof(password));

        if (verifyAdminLogin(username, password))
        {
            printf("Login successful.\n");
            return 1;
        }

        printf("Wrong username or password.\n");

        if (attempt < Max_Login_Attempts)
        {
            printf("Attempts remaining: %d\n",
                   Max_Login_Attempts - attempt);
        }
    }

    printf("Too many failed attempts. Returning to main menu.\n");

    return 0;
}

/* Prints the admin menu. */
static void showAdminMenu(void)
{
    printLine(40);
    printf("             ADMIN MENU\n");
    printLine(40);

    printf("1. View All Orders\n");
    printf("2. Search Order by ID\n");
    printf("3. View Customer Details\n");
    printf("4. Update Order Status\n");
    printf("5. Manage Food Menu\n");
    printf("6. View Sales Report\n");
    printf("7. Logout\n");

    printLine(40);
}

/* Displays all saved orders in a table. */
static void viewAllOrders(void)
{
    Order order;
    Customer customer;
    const char *name;
    int index = 0;

    printf("%-5s %-7s %-17s %-18s %-12s %-10s %-12s\n",
           "No.", "Order ID", "Date & Time", "Customer",
           "Amount", "Payment", "Status");

    printLine(78);

    while (getOrderByIndex(index, &order))
    {
        if (findCustomerById(order.customerId, &customer))
        {
            name = customer.name;
        }
        else
        {
            name = "Unknown";
        }

        printf("%-5d %-7d %-17s %-18s Rs.%-9.2f %-10s %-12s\n",
               index + 1,
               order.orderId,
               order.dateTime,
               name,
               order.final_Amount,
               order.payment,
               order.status);

        index++;
    }

    if (index == 0)
    {
        printf("No orders yet.\n");
    }
    else
    {
        printLine(78);
        printf("Total orders: %d\n", index);
    }
}

/* Prints one order with its customer and items. */
static void displayOrderDetails(const Order *order)
{
    Customer customer;
    OrderItem items[Max_Distinct_Cart_Items];
    int itemCount;
    int i;

    printLine(60);
    printf("ORDER %d\n", order->orderId);
    printf("Date     : %s\n", order->dateTime);

    if (findCustomerById(order->customerId, &customer))
    {
        printf("Customer : %s (%s)\n",
               customer.name, customer.phone);
    }
    else
    {
        printf("Customer : Unknown\n");
    }

    printLine(60);

    itemCount = loadOrderItems(order->orderId, items, Max_Distinct_Cart_Items);

    if (itemCount == 0)
    {
        printf("No item lines found.\n");
    }
    else
    {
        printf("%-22s %5s %10s %10s\n",
               "Item", "Qty", "Price", "Total");

        for (i = 0; i < itemCount; i++)
        {
            printf("%-22s %5d %10.2f %10.2f\n",
                   items[i].name,
                   items[i].quantity,
                   items[i].price,
                   items[i].lineTotal);
        }
    }

    printLine(60);

    printf("%-20s: Rs. %10.2f\n", "Subtotal", order->subtotal);
    printf("%-20s: Rs. %10.2f\n", "Discount", order->discount);
    printf("%-20s: Rs. %10.2f\n", "GST", order->gst);
    printf("%-20s: Rs. %10.2f\n", "Final Amount", order->final_Amount);

    printf("%-20s: %s\n", "Payment", order->payment);
    printf("%-20s: %s\n", "Status", order->status);

    printLine(60);
}

/* Searches for an order using its ID. */
static void searchOrderById(void)
{
    Order order;
    int orderId;

    orderId = readInt("Enter order ID: ", 1, 999999);

    if (findOrderById(orderId, &order))
    {
        displayOrderDetails(&order);
    }
    else
    {
        printf("Order not found.\n");
    }
}

/* Displays all registered customers in a table. */
static void viewCustomers(void)
{
    Customer customer;
    int index = 0;

    printf("%-5s %-7s %-22s %-15s\n",
           "No.", "ID", "Name", "Phone");

    printLine(50);

    while (getCustomerByIndex(index, &customer))
    {
        printf("%-5d %-7d %-22s %-15s\n",
               index + 1,
               customer.customer_id,
               customer.name,
               customer.phone);

        index++;
    }

    if (index == 0)
    {
        printf("No customers yet.\n");
    }
    else
    {
        printLine(50);
        printf("Total customers: %d\n", index);
    }
}

/* Allows the admin to change an order's status. */
static void changeOrderStatus(void)
{
    Order order;
    const char *newStatus;
    int orderId;
    int choice;

    /* Get the order ID */
    orderId = readInt("Enter order ID: ", 1, 999999);

    /* Search for the order */
    if (!findOrderById(orderId, &order))
    {
        printf("Order not found.\n");
        return;
    }

    /* Display order details */
    displayOrderDetails(&order);

    /* Check whether the order is already final */
    if (strcmp(order.status, Order_Status_Completed) == 0 ||
        strcmp(order.status, Order_Status_Cancelled) == 0)
    {
        printf("This order is final and cannot be changed.\n");
        return;
    }

    /* Display available status options */
    printf("\n1. Preparing\n");
    printf("2. Completed\n");
    printf("3. Cancelled\n");
    printf("4. Back\n");

    choice = readInt("Choose new status (1-4): ", 1, 4);

    if (choice == 4)
    {
        return;
    }

    /* Select the new status */
    if (choice == 1)
    {
        newStatus = Order_Status_Preparing;
    }
    else if (choice == 2)
    {
        newStatus = Order_Status_Completed;
    }
    else
    {
        newStatus = Order_Status_Cancelled;
    }

    /* Validate the status transition */
    if (!isValidStatusChange(order.status, newStatus))
    {
        printf("This change is not allowed.\n");
        return;
    }

    /* Ask admin for confirmation */
    if (!readYesNo("Confirm change? (y/n): "))
    {
        printf("No change made.\n");
        return;
    }

    /* Save the updated status */
    if (updateOrderStatus(orderId, newStatus))
    {
        printf("Status updated to %s.\n", newStatus);
    }
    else
    {
        printf("Could not update the order.\n");
    }
}

/* Displays order statistics and the restaurant sales report. */
static void salesReport(void)
{
    Order order;
    int index = 0;
    int pending = 0;
    int preparing = 0;
    int completed = 0;
    int cancelled = 0;
    int counted = 0;
    double totalSales = 0;
    double totalDiscount = 0;
    double totalGst = 0;

    /* Read all saved orders */
    while (getOrderByIndex(index, &order))
    {
        /* Count orders according to their status */
        if (strcmp(order.status, Order_Status_Pending) == 0)
        {
            pending++;
        }
        else if (strcmp(order.status, Order_Status_Preparing) == 0)
        {
            preparing++;
        }
        else if (strcmp(order.status, Order_Status_Completed) == 0)
        {
            completed++;
        }
        else if (strcmp(order.status, Order_Status_Cancelled) == 0)
        {
            cancelled++;
        }

        /* Exclude cancelled orders from sales calculations */
        if (strcmp(order.status,Order_Status_Cancelled) != 0)
        {
            totalSales += order.final_Amount;
            totalDiscount += order.discount;
            totalGst += order.gst;
            counted++;
        }

        index++;
    }

    /* Check whether any orders exist */
    if (index == 0)
    {
        printf("No orders yet.\n");
        return;
    }

    /* Display sales report */
    printLine(48);
    printf("              SALES REPORT\n");
    printLine(48);

    printf("Pending Orders   : %d\n", pending);
    printf("Preparing Orders : %d\n", preparing);
    printf("Completed Orders : %d\n", completed);
    printf("Cancelled Orders : %d\n", cancelled);

    printf("Total Orders     : %d\n", index);

    printLine(48);

    printf("Counted in sales (not cancelled): %d\n", counted);

    printf("Total Discount   : Rs. %.2f\n",
           roundMoney(totalDiscount));

    printf("Total GST        : Rs. %.2f\n",
           roundMoney(totalGst));

    printf("TOTAL SALES      : Rs. %.2f\n",
           roundMoney(totalSales));

    printLine(48);
}

/* Allows the admin to manage restaurant food items. */
static void manageMenu(FoodItem menu[], int *menuCount)
{
    const char *categories[] = {
        "Burgers", "Pizza", "Sandwiches",
        "Fast Food", "Drinks", "Desserts"
    };

    char name[Line_Size];
    int choice;
    int foodId;
    int cat;
    int state;
    double price;

    do
    {
        printf("\n1. View Food Menu\n");
        printf("2. Add Food Item\n");
        printf("3. Update Food Price\n");
        printf("4. Change Availability\n");
        printf("5. Back\n");

        choice = readInt("Enter choice (1-5): ", 1, 5);

        switch (choice)
        {
            case 1:
                displayMenu(menu, *menuCount);
                pauseScreen();
                break;

            case 2:
                printf("Enter food name: ");
                readLine(name, sizeof(name));
                trimSpaces(name);

                if (!isValidName(name) || strlen(name) >=Name_Size)
                {
                    printf("Invalid name.\n");
                    break;
                }

                printf("\nFood Categories:\n");

                for (cat = 0; cat < 6; cat++)
                {
                    printf("%d. %s\n", cat + 1, categories[cat]);
                }

                cat = readInt("Choose category (1-6): ", 1, 6);

                price = readDouble("Enter price: ", 1.0, 100000.0);

                if (addFoodItem(menu, menuCount, name,
                                categories[cat - 1], price))
                {
                    printf("Item added.\n");

                    if (!saveMenu(menu, *menuCount))
                    {
                        printf("Warning: could not save the menu file.\n");
                    }
                }

                pauseScreen();
                break;

            case 3:
                displayMenu(menu, *menuCount);

                foodId = readInt("Enter food ID: ", 1, 999999);
                price = readDouble("Enter new price: ", 1.0, 100000.0);

                if (updateFoodPrice(menu, *menuCount, foodId, price))
                {
                    printf("Price updated.\n");

                    if (!saveMenu(menu, *menuCount))
                    {
                        printf("Warning: could not save the menu file.\n");
                    }
                }
                else
                {
                    printf("Item not found.\n");
                }

                pauseScreen();
                break;

            case 4:
                displayMenu(menu, *menuCount);

                foodId = readInt("Enter food ID: ", 1, 999999);

                state = toggleAvailability(menu, *menuCount, foodId);

                if (state == -1)
                {
                    printf("Item not found.\n");
                }
                else
                {
                    printf("Now: %s\n",
                           state ? "Available" : "Not available");

                    if (!saveMenu(menu, *menuCount))
                    {
                        printf("Warning: could not save the menu file.\n");
                    }
                }

                pauseScreen();
                break;

            case 5:
                printf("Returning to Admin Menu...\n");
                break;
        }

    } while (choice != 5);
}

/* Repeats the admin menu until the admin chooses Logout. */
static void adminMenu(FoodItem menu[], int *menuCount)
{
    int choice;

    do
    {
        showAdminMenu();

        choice = readInt("Enter choice (1-7): ", 1, 7);

        switch (choice)
        {
            case 1:
                viewAllOrders();
                pauseScreen();
                break;

            case 2:
                searchOrderById();
                pauseScreen();
                break;

            case 3:
                viewCustomers();
                pauseScreen();
                break;

            case 4:
                changeOrderStatus();
                pauseScreen();
                break;

            case 5:
                manageMenu(menu, menuCount);
                break;

            case 6:
                salesReport();
                pauseScreen();
                break;

            case 7:
                printf("Logging out...\n");
                break;
        }

    } while (choice != 7);
}

/* Opens the admin section after successful login. */
void adminSection(FoodItem menu[], int *menuCount)
{
    if (!adminLogin())
    {
        return;
    }
    adminMenu(menu, menuCount);
}