#ifndef MENU_H
#define MENU_H

#include "structures.h"

void displayMenu(const FoodItem menu[], int count);

const FoodItem *findFoodById(const FoodItem menu[], int count, int id);

int updateFoodPrice(FoodItem menu[], int count, int foodId, double newPrice);

int toggleAvailability(FoodItem menu[], int count, int foodId);

int addFoodItem(FoodItem menu[], int *count, const char *name,
                const char *category, double price);
#endif