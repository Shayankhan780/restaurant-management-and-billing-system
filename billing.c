#include <stdio.h>
#include <string.h>
#include "config.h"
#include "billing.h"
#include "utils.h"

/* Calculates subtotal, discount, GST and final bill amount. */
void calculateBill(const Cart *cart, const char *payment, BillSummary *bill)
{
    int i;
    double total = 0;

    /* Add all cart item totals */
    for (i = 0; i < cart->item_count; i++)
    {
        total = total + cart->items[i].lineTotal;
    }

    /* Store subtotal */
    bill->subtotal = roundMoney(total);

    /* Calculate discount for card payment */
    if (strcmp(payment, Payment_Method_Card) == 0)
    {
        bill->discount = roundMoney(
            bill->subtotal * Card_Discount_Rate / 100.0);
    }
    else
    {
        bill->discount = 0;
    }

    /* Calculate taxable amount */
    bill->texable = roundMoney(bill->subtotal - bill->discount);

    /* Calculate GST */
    bill->gst = roundMoney(bill->texable * Max_GST_Rate / 100.0);

    /* Calculate final amount */
    bill->final_Amount = roundMoney(bill->texable + bill->gst);

    /* Copy payment method into bill structure */
    strncpy(bill->payment, payment, sizeof(bill->payment) - 1);
    bill->payment[sizeof(bill->payment) - 1] = '\0';
}

/* Prints the customer's bill or final order receipt. */
void printReceipt(int orderId, const char *dateTime, const Customer *customer,
                  const Cart *cart, const BillSummary *bill)
{
    int i;

    /* Print restaurant heading */
    printLine(56);
    printf("%36s\n", "SMART RESTAURANT SYSTEM");
    printLine(56);

    /* Display bill preview or order ID */
    if (orderId == 0)
    {
        printf("BILL PREVIEW\n");
    }
    else
    {
        printf("Order ID : %d\n", orderId);
    }

    /* Display customer details */
    printf("Date     : %s\n", dateTime);
    printf("Customer : %s\n", customer->name);
    printf("Phone    : %s\n", customer->phone);

    printLine(56);

    /* Print table headings */
    printf("%-22s %4s %10s %10s\n",
           "Item", "Qty", "Price", "Total");

    /* Print cart items */
    for (i = 0; i < cart->item_count; i++)
    {
        printf("%-22s %4d %10.2f %10.2f\n",
               cart->items[i].name,
               cart->items[i].quantity,
               cart->items[i].price,
               cart->items[i].lineTotal);
    }

    printLine(56);

    /* Print bill calculations */
    printf("%-20s: %12.2f\n", "Subtotal", bill->subtotal);
    printf("%-20s: %12.2f\n", "Discount", bill->discount);
    printf("%-20s: %12.2f\n", "Taxable amount", bill->texable);
    printf("%-20s: %12.2f\n", "GST", bill->gst);
    printf("%-20s: %12s\n", "Payment", bill->payment);

    printf("%-20s: %12.2f\n", "FINAL AMOUNT", bill->final_Amount);

    printLine(56);
}