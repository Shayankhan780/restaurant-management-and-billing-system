#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include "structures.h"
// it's for loading a menu 
int loadMenu(FoodItem menu[], int maxItems);

//  it's for finding a phone number
int findCustomerByPhone(const char *phone, Customer *result);


/* Returns the next available customer ID. */
int getNextCustomerId(void);

/* Saves customer details to the customer file. */
int saveCustomer(Customer *customer);

/* Returns the next available order ID. */
int getNextOrderId(void);

int saveOrder(const Order *order, const Cart *cart);

int verifyAdminLogin(const char *username, const char *password);

int getOrderByIndex(int index, Order *order);

int findCustomerById(int id, Customer *result);

int findOrderById(int orderId, Order *order);

int loadOrderItems(int orderId, OrderItem items[], int maxItems);

int getCustomerByIndex(int index, Customer *customer);

int updateOrderStatus(int orderId, const char *newStatus);

int saveMenu(const FoodItem menu[], int count);
#endif