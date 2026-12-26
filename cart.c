#include <stdio.h>
#include <string.h>
#include "config.h"
#include "utils.h"
#include "cart.h"

/* Cart ke tamam items clear karta hai. */
void clearCart(Cart *cart)
{
    cart->item_count = 0;
}

/* Check karta hai ke cart empty hai ya nahi. */
int isCartEmpty(const Cart *cart)
{
    return cart->item_count == 0;
}


/* Food item ko cart mein add karta hai ya existing quantity update karta hai. */
int addToCart(Cart *cart, const FoodItem *food, int quantity)
{
    int i;
    int newQty;

    /* Check whether food item already exists in cart */
    for (i = 0; i < cart->item_count; i++)
    {
        if (cart->items[i].foodId == food->id)
        {
            newQty = cart->items[i].quantity + quantity;

            if (newQty > Max_Quantity_per_Item)
            {
                printf("Maximum quantity per item is 20.\n");
                return 0;
            }

            cart->items[i].quantity = newQty;

            cart->items[i].lineTotal =
                roundMoney(cart->items[i].price * newQty);

            return 1;
        }
    }

    /* Check whether cart has reached its item limit */
    if (cart->item_count >= Max_Distinct_Cart_Items)
    {
        printf("Cart is full (maximum 20 different items).\n");
        return 0;
    }

    /* Add a new food item to cart */
    cart->items[cart->item_count].foodId = food->id;

    strncpy(cart->items[cart->item_count].name,
            food->name,
            sizeof(cart->items[cart->item_count].name) - 1);

    cart->items[cart->item_count].name[
        sizeof(cart->items[cart->item_count].name) - 1] = '\0';

    cart->items[cart->item_count].price = food->price;
    cart->items[cart->item_count].quantity = quantity;

    cart->items[cart->item_count].lineTotal =
        roundMoney(food->price * quantity);

    cart->item_count++;

    return 1;
}

/* Displays cart items with their prices, quantities and subtotal. */
void viewCart(const Cart *cart)
{
    int i;
    double total = 0;

    /* Check whether the cart is empty */
    if (isCartEmpty(cart))
    {
        printf("Cart is empty.\n");
        return;
    }

    /* Print cart table headings */
    printf("%-4s %-5s %-20s %9s %4s %10s\n",
           "No.", "ID", "Name", "Price", "Qty", "Total");

    printLine(56);

    /* Display all cart items */
    for (i = 0; i < cart->item_count; i++)
    {
        printf("%-4d %-5d %-20s %9.2f %4d %10.2f\n",
               i + 1,
               cart->items[i].foodId,
               cart->items[i].name,
               cart->items[i].price,
               cart->items[i].quantity,
               cart->items[i].lineTotal);

        total = total + cart->items[i].lineTotal;
    }

    /* Display subtotal */
    printLine(56);

    printf("%-40s %15.2f\n", "Subtotal:", total);
}

/* Updates a cart item's quantity and recalculates its line total. */
int changeQuantity(Cart *cart, int rowNumber, int newQuantity)
{
    CartItem *item;

    /* Check whether the selected row number is valid */
    if (rowNumber < 1 || rowNumber > cart->item_count)
    {
        printf("Invalid row number.\n");
        return 0;
    }

    /* Check whether the new quantity is valid */
    if (newQuantity < 1 || newQuantity > Max_Quantity_per_Item)
    {
        printf("Quantity must be from 1 to 20.\n");
        return 0;
    }

    /* Get the address of the selected cart item */
    item = &cart->items[rowNumber - 1];

    /* Update quantity and line total */
    item->quantity = newQuantity;
    item->lineTotal = roundMoney(item->price * newQuantity);

    return 1;
}

/* Removes a selected food item from the cart. */
int removeFromCart(Cart *cart, int rowNumber)
{
    int i;
    int index;

    /* Check whether row number is valid */
    if (rowNumber < 1 || rowNumber > cart->item_count)
    {
        printf("Invalid row number.\n");
        return 0;
    }

    /* Convert row number into array index */
    index = rowNumber - 1;

    /* Shift later items one position to the left */
    for (i = index; i < cart->item_count - 1; i++)
    {
        cart->items[i] = cart->items[i + 1];
    }

    /* Decrease the number of cart items */
    cart->item_count--;

    return 1;
}