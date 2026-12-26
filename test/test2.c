#include <stdio.h>
#include "structures.h"

int main(void)
{
    FoodItem f;
    Customer c;

    f.id = 101;
    f.price = 450.00;
    c.customer_id = 1;

    printf("Food ID: %d, price: %.2f\n", f.id, f.price);
    printf("Customer ID: %d\n", c.customer_id);
    return 0;
}