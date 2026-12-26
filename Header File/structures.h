#ifndef STRUCTURES_H
#define STRUCTURES_H

#include "config.h"

// Food Item Structure
typedef struct {
    int id;
    char name[Name_Size];
    char category[Category_Size];
    double price;
    int available;
} FoodItem;

// Customer Structure
typedef struct{
    int customer_id;
    char name[Name_Size];
    char phone[Phone_Size];
} Customer;

// Cart item Structure
typedef struct {
    int foodId;
    char name[Name_Size];
    double price; 
    int quantity;
    double lineTotal; // price * quantity
} CartItem;

// Cart Structure
typedef struct {
    CartItem items[Max_Distinct_Cart_Items];
    int item_count;
} Cart;

// Bill Summary Structure
typedef struct { 
    double subtotal;
    double discount;
    double texable;
    double gst;
    double final_Amount;
    char payment[Payment_Size];
} BillSummary;

// Order Item Structure
typedef struct {
    int orderId;
    int foodId;
    char name[Name_Size];
    int quantity;
    double price;
    double lineTotal; // price * quantity
} OrderItem;

// Order Structure
typedef struct {
    int orderId;
    int customerId;
    char dateTime[DateTime_Size];
    char status[Status_Size];
    char payment[Payment_Size];
    double subtotal;
    double discount;
    double gst;
    double final_Amount;
} Order;
#endif