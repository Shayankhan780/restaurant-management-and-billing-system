#include <stdio.h>
#include "structures.h"

int main(void){

Cart cart;
cart.item_count = 1;
cart.items[0].foodId = 101;
cart.items[0].quantity = 2;
cart.items[0].price = 450.00;
cart.items[0].lineTotal = cart.items[0].quantity * cart.items[0].price;
printf("Line total: %.2f\n", cart.items[0].lineTotal);

Order o;
OrderItem oi;
o.orderId = 1001;
o.final_Amount = 2124.00;
oi.orderId = 1001;
printf("Order %d total: %.2f\n", o.orderId, o.final_Amount);
printf("Item belongs to order %d\n", oi.orderId);
}