#ifndef BILLING_H
#define BILLING_H

#include "structures.h"

void calculateBill(const Cart *cart, const char *payment, BillSummary *bill);

void printReceipt(int orderId, const char *dateTime, const Customer *customer,
                  const Cart *cart, const BillSummary *bill);
#endif