#ifndef CART_H
#define CART_H

#include "structures.h"

void clearCart(Cart *cart);

int isCartEmpty(const Cart *cart);

int addToCart(Cart *cart, const FoodItem *food, int quantity);

void viewCart(const Cart *cart);

int changeQuantity(Cart *cart, int rowNumber, int newQuantity);

int removeFromCart(Cart *cart, int rowNumber);
#endif