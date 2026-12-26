#include <stdio.h>
#include <string.h>
#include "config.h"
#include "structures.h"
#include "customer.h"
#include "menu.h"
#include "filehandler.h"
#include "utils.h"
#include "cart.h"
#include "billing.h"

/* returns 1 if the customer already exists, 0 if new */
static int getCustomerDetails(Customer *customer)
{
        char line[Line_Size];

    /* ask for the phone until it is valid */
    while (1)
    {
        printf("Enter phone (03XXXXXXXXX): ");
        readLine(line, sizeof(line));
        trimSpaces(line);

        if (isValidPhone(line))
        {
            break;
        }
        printf("Invalid phone. Use 11 digits starting with 03.\n");
    }

    /* existing customer: keep the first saved name */
    if (findCustomerByPhone(line, customer))
    {
        printf("Welcome back, %s!\n", customer->name);
        return 1;
    }

    /* new customer: remember the phone, then ask for the name */
    strncpy(customer->phone, line, sizeof(customer->phone) - 1);
    customer->phone[sizeof(customer->phone) - 1] = '\0';

    while (1)
    {
        printf("Enter your name: ");
        readLine(line, sizeof(line));
        trimSpaces(line);

        if (isValidName(line))
        {
            break;
        }
        printf("Invalid name. Do not leave it empty or use '|'.\n");
    }

    strncpy(customer->name, line, sizeof(customer->name) - 1);
    customer->name[sizeof(customer->name) - 1] = '\0';
    customer->customer_id = 0;                      /* real ID is given by saveCustomer */
    printf("Welcome, %s!\n", customer->name);
    return 0;
}

/* Displays all customer menu options. */
static void showCustomerMenu(void)
{
    printLine(40);
    printf("          CUSTOMER MENU\n");
    printLine(40);

    printf("1. View Food Menu\n");
    printf("2. Add Item to Cart\n");
    printf("3. View Cart\n");
    printf("4. Change Item Quantity\n");
    printf("5. Remove Item from Cart\n");
    printf("6. Checkout\n");
    printf("7. Back to Main Menu\n");

    printLine(40);
}

/* Allows the customer to select food items and add them to the cart. */
static void placeOrder(FoodItem menu[], int menuCount, Cart *cart)
{
    const FoodItem *food;
    int foodId;
    int quantity;
    int addMore;

    /* Display all available food items */
    displayMenu(menu, menuCount);

    do
    {
        /* Ask customer for food ID */
        foodId = readInt("Enter food ID: ", 1, 999999);

        /* Search for the selected food item */
        food = findFoodById(menu, menuCount, foodId);

        if (food == NULL)
        {
            printf("Invalid food ID.\n");
        }
        else if (food->available == 0)
        {
            printf("Sorry, this item is not available.\n");
        }
        else
        {
            /* Ask for quantity */
            quantity = readInt("Enter quantity (1-20): ",
                               1, Max_Quantity_per_Item);

            /* Add selected item to cart */
            if (addToCart(cart, food, quantity))
            {
                printf("Added to cart.\n");
            }
        }

        /* Ask whether customer wants another item */
        addMore = readYesNo("Add more items? (y/n): ");

    } while (addMore);
}

/* Allows the customer to change an item quantity. */
static void changeCartQuantity(Cart *cart)
{
    int row;
    int quantity;

    if (isCartEmpty(cart))
    {
        printf("Cart is empty.\n");
        return;
    }

    viewCart(cart);
    row = readInt("Enter row number: ", 1, cart->item_count);
    quantity = readInt("Enter new quantity (1-20): ",
                       1, Max_Quantity_per_Item);

    if (changeQuantity(cart, row, quantity))
    {
        printf("Quantity updated.\n");
    }
}

/* Allows the customer to remove an item from the cart. */
static void removeCartItem(Cart *cart)
{
    int row;

    if (isCartEmpty(cart))
    {
        printf("Cart is empty.\n");
        return;
    }

    viewCart(cart);
    row = readInt("Enter row number: ", 1, cart->item_count);

    if (removeFromCart(cart, row))
    {
        printf("Item removed.\n");
    }
}

/* Allows the customer to select a payment method. */
static const char *choosePayment(void)
{
    int choice;

    printf("\n1. Cash\n");
    printf("2. Card\n");

    choice = readInt("Choose payment (1-2): ", 1, 2);

    if (choice == 1)
    {
        return Payment_Method_Cash;
    }
    else
    {
        return Payment_Method_Card;
    }
}

/* Generates a bill preview for the customer. */
static int generateBill(const Customer *customer, const Cart *cart, BillSummary *bill)
{
    const char *payment;
    char when[DateTime_Size];

    /* Check whether cart is empty */
    if (isCartEmpty(cart))
    {
        printf("Cart is empty. Add items first.\n");
        return 0;
    }

    /* Ask customer for payment method */
    payment = choosePayment();

    /* Calculate the bill */
    calculateBill(cart, payment, bill);

    /* Get current date and time */
    getCurrentDateTime(when, sizeof(when));

    /* Display bill preview */
    printReceipt(0, when, customer, cart, bill);

    return 1;
}

/* Handles order confirmation, saving and final receipt generation. */
static void checkout(const Customer *customer, Cart *cart,
                     const FoodItem menu[], int menuCount)
{
    BillSummary bill;
    Order order;
    const FoodItem *food;
    int i;

    /* Generate bill preview */
    if (!generateBill(customer, cart, &bill))
    {
        return;
    }

    /* Ask customer to confirm the order */
    if (!readYesNo("Confirm order? (y/n): "))
    {
        printf("Order not confirmed. Your cart is kept.\n");
        return;
    }

    /* Recheck availability of every cart item */
    for (i = 0; i < cart->item_count; i++)
    {
        food = findFoodById(menu, menuCount, cart->items[i].foodId);

        if (food == NULL || food->available == 0)
        {
            printf("Sorry, %s is no longer available.\n",
                   cart->items[i].name);
            return;
        }
    }

    /* Generate and fill order details */
    order.orderId = getNextOrderId();
    order.customerId = customer->customer_id;

    getCurrentDateTime(order.dateTime, sizeof(order.dateTime));

    order.subtotal = bill.subtotal;
    order.discount = bill.discount;
    order.gst = bill.gst;
    order.final_Amount = bill.final_Amount;

    /* Copy payment method */
    strncpy(order.payment, bill.payment, sizeof(order.payment) - 1);
    order.payment[sizeof(order.payment) - 1] = '\0';

    /* Set initial order status */
    strncpy(order.status, Order_Status_Pending, sizeof(order.status) - 1);
    order.status[sizeof(order.status) - 1] = '\0';

    /* Save order in text files */
    if (!saveOrder(&order, cart))
    {
        printf("Could not save the order. Your cart is kept.\n");
        return;
    }

    /* Display successful order and final receipt */
    printf("\nOrder placed successfully!\n");

    printReceipt(order.orderId, order.dateTime,
                 customer, cart, &bill);

    /* Clear cart after successful order */
    clearCart(cart);
}

void customerSection(FoodItem menu[], int menuCount)
{
    Customer customer;
    Cart cart;
    int isExisting;
    int choice;

    isExisting = getCustomerDetails(&customer);

    if (!isExisting)
    {
        if (!saveCustomer(&customer))
        {
            printf("Could not save customer details.\n");
        }
    }

    /* Initialize an empty cart */
    clearCart(&cart);

    do
    {
        showCustomerMenu();
        choice = readInt("Enter choice (1-7): ", 1, 7);

        switch (choice)
        {
            case 1:
                displayMenu(menu, menuCount);
                pauseScreen();
                break;

            case 2:
                placeOrder(menu, menuCount, &cart);
                break;

            case 3:
                viewCart(&cart);
                pauseScreen();
                break;

            case 4:
                changeCartQuantity(&cart);
                break;

            case 5:
                removeCartItem(&cart);
                break;

            case 6:
                checkout(&customer, &cart, menu, menuCount);
                pauseScreen();
                break;

            case 7:
                printf("Returning to main menu...\n");
                break;
        }

    } while (choice != 7);
}
