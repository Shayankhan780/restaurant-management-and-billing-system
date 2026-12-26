#include <stdio.h>
#include "utils.h"
#include "config.h"

//  it's check the readline funtion that it's working properly or not if it's working properly then it will print the name that user has entered
// int main(void)
// {
//     char name[10];

//     printf("Enter name: ");
//     readLine(name, sizeof(name));
//     printf("You typed: [%s]\n", name);

//     printf("Enter again: ");
//     readLine(name, sizeof(name));
//     printf("Second: [%s]\n", name);
//     return 0;
// }



// int main(void)
// {
//     int choice;         /* stores the number the user enters */

//     /* ask until the user enters a whole number from 1 to 7 */
//     choice = readInt("Enter choice (1-7): ", 1, 7);

//     /* show the accepted number */
//     printf("You chose: %d\n", choice);
//     return 0;
// }


// Test the amount user enters and check if 
// it's valid or not and also check the range of the amount that user enters.
//  If it's valid then it will print the amount that user has entered

// int main(void)
// {
//     /* ask until the user enters a price from 1.00 to 100000.00 */
//     double price = readDouble("Enter price: ", 1.0, 100000.0);

//     printf("Price: %.2f\n", price);   /* show the accepted price */
//     return 0;
// }

// testing the readYesNo function that it's working properly or not 
// if it's working properly then it will print the answer that user has entered

// int main(void)
// {
//     int answer = readYesNo("Add more items? (y/n): ");

//     if (answer == 1)
//     {
//         printf("You said yes\n");
//     }
//     else
//     {
//         printf("You said no\n");
//     }
//     return 0;
// }

// it will check the phone number that user has entered and 
// if it's valid then it will print valid phone otherwise it will print invalid phone

// int main(void)
// {
//     char phone[Phone_Number_Length + 1]; // +1 for null terminator

//     printf("Enter phone: ");
//     readLine(phone, sizeof(phone));

//     if (isValidPhone(phone))
//     {
//         printf("Valid phone\n");
//     }
//     else
//     {
//         printf("Invalid phone\n");
//     }
//     return 0;
// }

/* Text input leta hai, start/end ke extra spaces remove karta hai aur result display karta hai. */

// int main(void)
// {
//     char text[100];

//     printf("Enter text: ");
//     readLine(text, sizeof(text));
//     trimSpaces(text);
//     printf("Result: [%s]\n", text);
//     return 0;
// }

// testig the equalsIgnoreCase function that it's working properly or not

// int main(void)
// {
//     char first[Line_Size];
//     char second[Line_Size];

//     printf("First text: ");
//     readLine(first, sizeof(first));
//     printf("Second text: ");
//     readLine(second, sizeof(second));

//     if (equalsIgnoreCase(first, second))
//     {
//         printf("Same\n");
//     }
//     else
//     {
//         printf("Different\n");
//     }
//     return 0;
// }

// rounding the money to 2 decimal places and print the result

// int main(void)
// {
//     printf("%.2f\n", roundMoney(243.555));
//     printf("%.2f\n", roundMoney(1800.0 * 18 / 100));
//     printf("%.2f\n", roundMoney(100.004));
//     printf("%.2f\n", roundMoney(100.005));
//     return 0;
// }

// testing the getCurrentDateTime function

// int main(void)
// {
//     char when[DateTime_Size];

//     getCurrentDateTime(when, sizeof(when));
//     printf("Now: [%s]\n", when);
//     return 0;
// }

// testing the printLine and pauseScreen functions

// int main(void)
// {
//     printLine(40);
//     printf("Receipt line test\n");
//     printLine(40);
//     pauseScreen();
//     printf("After the pause\n");
//     return 0;
// }

// mein nei menu.txt ko read karwaya hain ismein 

// int main(void)
// {
//     FILE *fp;
//     char line[Line_Size];

//     /* 1. fp = fopen(FILE_MENU, "r");                        */
//     fp = fopen(File_Menu, "r");

//     /* 2. if fp is NULL: print "Cannot open menu file"
//           and return 1                                       */
//     if (fp == NULL)
//     {
//         printf("Cannot open menu file\n");
//         return 1;
//     }

//     /* 3. while loop with fgets: print each line with printf */
//     while (fgets(line, sizeof(line), fp))
//     {
//         printf("%s", line);
//     }

//     /* 4. fclose(fp);                                        */
//     fclose(fp);

//     return 0;
// }

/* Menu file se records read karta hai, '|' separator se fields split karta hai aur har 
field display karta hai. */

// #include <string.h>
// #include <stdlib.h>
// #include "structures.h"

// int main(void)          
// {
//     FILE *fp = fopen(File_Menu, "r");
//     char line[Line_Size];

//     if (fp == NULL)
//     {
//         printf("Cannot open menu file\n");
//         return 1;
//     }

//     while (fgets(line, sizeof(line), fp) != NULL)
//     {
//         char *id;
//         char *name;
//         char *category;
//         char *price;
//         char *available;

//         FoodItem item;

//         item.id = atoi(id);

//         snprintf(item.name, sizeof(item.name), "%s", name);
//         snprintf(item.category, sizeof(item.category), "%s", category);

//         item.price = atof(price);
//         item.available = atoi(available);

//         printf("%d | %s | %s | %.2f | %d\n",
//                 item.id, item.name, item.category,
//                 item.price, item.available);

//         /* Cut the newline characters. */
//         line[strcspn(line, "\r\n")] = '\0';

//         id = strtok(line, "|");
//         name = strtok(NULL, "|");
//         category = strtok(NULL, "|");
//         price = strtok(NULL, "|");
//         available = strtok(NULL, "|");

//         printf("ID: [%s]\n", id != NULL ? id : "");
//         printf("Name: [%s]\n", name != NULL ? name : "");
//         printf("Category: [%s]\n", category != NULL ? category : "");
//         printf("Price: [%s]\n", price != NULL ? price : "");
//         printf("Available: [%s]\n", available != NULL ? available : "");
//     }

//     fclose(fp);
//     return 0;
// }


// #include "structures.h"
// #include "filehandler.h"

// int main(void)
// {
//     FoodItem menu[Max_Menu_Items];
//     int menuCount;
//     int i;

//     menuCount = loadMenu(menu, Max_Menu_Items);

//     if (menuCount < 0)
//     {
//         printf("Cannot open menu file\n");
//         return 1;
//     }

//     printf("Loaded %d items\n", menuCount);
//     for (i = 0; i < menuCount; i++)
//     {
//         printf("%d | %s | %s | %.2f | %d\n", menu[i].id, menu[i].name,
//                menu[i].category, menu[i].price, menu[i].available);
//     }
//     return 0;
// }
// #include <stdio.h>
// #include "config.h"
// #include "structures.h"
// #include "filehandler.h"
// #include "menu.h"

// int main(void)
// {
//     FoodItem menu[Max_Menu_Items];   /* menu array (max 50 items) */
//     int menuCount;                   /* items actually loaded */

//     menuCount = loadMenu(menu, Max_Menu_Items);   /* read file into array */

//     if (menuCount < 0)               /* -1 = file not found */
//     {
//         printf("Cannot open menu file\n");
//         return 1;
//     }

//     printf("Loaded %d items\n", menuCount);
//     displayMenu(menu, menuCount);    /* print grouped by category */
//     return 0;
// }

// #include <stdio.h>
// #include "config.h"
// #include "structures.h"
// #include "filehandler.h"

// int main(void)
// {
//     Customer c;

//     if (findCustomerByPhone("03001234567", &c))
//     {
//         printf("Found: %d | %s | %s\n", c.customer_id, c.name, c.phone);
//     }
//     else
//     {
//         printf("Not found\n");
//     }

//     if (findCustomerByPhone("03111111111", &c))
//     {
//         printf("Found: %d | %s | %s\n", c.customer_id, c.name, c.phone);
//     }
//     else
//     {
//         printf("Not found\n");
//     }
//     return 0;
// }

// #include <stdio.h>
// #include "structures.h"
// #include "cart.h"

// int main(void)
// {
//     Cart cart;

//     clearCart(&cart);
//     printf("Empty? %d\n", isCartEmpty(&cart));   /* expected 1 */

//     cart.item_count = 3;                          /* pretend 3 items were added */
//     printf("Empty? %d\n", isCartEmpty(&cart));   /* expected 0 */

//     clearCart(&cart);
//     printf("Empty? %d\n", isCartEmpty(&cart));   /* expected 1 */
//     return 0;
// }

// #include <stdio.h>
// #include <string.h>
// #include "structures.h"
// #include "cart.h"

// int main(void)
// {
//     Cart cart;
//     FoodItem zinger;

//     clearCart(&cart);

//     zinger.id = 101;
//     strcpy(zinger.name, "Zinger Burger");
//     zinger.price = 450.00;

//     addToCart(&cart, &zinger, 2);
//     printf("Lines: %d, qty: %d, total: %.2f\n", cart.item_count,
//            cart.items[0].quantity, cart.items[0].lineTotal);

//     addToCart(&cart, &zinger, 3);
//     printf("Lines: %d, qty: %d, total: %.2f\n", cart.item_count,
//            cart.items[0].quantity, cart.items[0].lineTotal);

//     if (!addToCart(&cart, &zinger, 20))
//     {
//         printf("Refused as expected\n");
//     }
//     return 0;
// }

// viwcart function test
// #include <stdio.h>
// #include <string.h>
// #include "structures.h"
// #include "cart.h"

// int main(void)
// {
//     Cart cart;
//     FoodItem zinger;
//     FoodItem cola;

//     clearCart(&cart);
//     viewCart(&cart);                       /* empty cart message */

//     zinger.id = 101;
//     strcpy(zinger.name, "Zinger Burger");
//     zinger.price = 450.00;

//     cola.id = 501;
//     strcpy(cola.name, "Cola");
//     cola.price = 100.00;

//     addToCart(&cart, &zinger, 2);
//     addToCart(&cart, &cola, 1);
//     viewCart(&cart);
//     return 0;
// }

// Quantity update
// #include <stdio.h>
// #include <string.h>
// #include "structures.h"
// #include "cart.h"

// int main(void)
// {
//     Cart cart;
//     FoodItem zinger;
//     FoodItem cola;

//     clearCart(&cart);

//     zinger.id = 101;
//     strcpy(zinger.name, "Zinger Burger");
//     zinger.price = 450.00;
//     cola.id = 501;
//     strcpy(cola.name, "Cola");
//     cola.price = 100.00;

//     addToCart(&cart, &zinger, 2);
//     addToCart(&cart, &cola, 1);

//     changeQuantity(&cart, 2, 5);   /* row 2 (Cola) becomes qty 5 */
//     viewCart(&cart);               /* Cola total should be 500.00 */

//     changeQuantity(&cart, 3, 1);   /* row 3 does not exist: refused */
//     changeQuantity(&cart, 1, 0);   /* quantity 0 refused */
//     changeQuantity(&cart, 1, 21);  /* quantity over 20 refused */
//     return 0;
// }

/*
 * test.c: temporary test for the cart module
 * Compile: gcc test.c cart.c utils.c -o test.exe -Wall -Wextra
 */
// #include <stdio.h>
// #include <string.h>
// #include "structures.h"
// #include "cart.h"

// int main(void)
// {
//     Cart cart;
//     FoodItem zinger;
//     FoodItem cola;
//     FoodItem fries;

//     clearCart(&cart);                      /* start with an empty cart */

//     /* three sample menu items */
//     zinger.id = 101;
//     strcpy(zinger.name, "Zinger Burger");
//     zinger.price = 450.00;

//     cola.id = 501;
//     strcpy(cola.name, "Cola");
//     cola.price = 100.00;

//     fries.id = 401;
//     strcpy(fries.name, "French Fries");
//     fries.price = 200.00;

//     /* add three items */
//     addToCart(&cart, &zinger, 2);
//     addToCart(&cart, &cola, 1);
//     addToCart(&cart, &fries, 3);
//     viewCart(&cart);                       /* 3 rows */

//     /* remove row 2 (Cola): Fries should move up to row 2 */
//     removeFromCart(&cart, 2);
//     viewCart(&cart);

//     /* invalid row: refused */
//     removeFromCart(&cart, 5);

//     /* remove the remaining two rows */
//     removeFromCart(&cart, 1);
//     removeFromCart(&cart, 1);
//     viewCart(&cart);                       /* "Cart is empty." */

//     return 0;
// }

// Findbyfoodid testing

// #include <stdio.h>
// #include "config.h"
// #include "structures.h"
// #include "filehandler.h"
// #include "menu.h"

// int main(void)
// {
//     FoodItem menu[Max_Menu_Items];
//     int menuCount;
//     const FoodItem *found;

//     menuCount = loadMenu(menu, Max_Menu_Items);

//     found = findFoodById(menu, menuCount, 201);
//     if (found != NULL)
//     {
//         printf("Found: %s, Rs. %.2f\n", found->name, found->price);
//     }
//     else
//     {
//         printf("Not found\n");
//     }

//     found = findFoodById(menu, menuCount, 999);
//     if (found != NULL)
//     {
//         printf("Found: %s\n", found->name);
//     }
//     else
//     {
//         printf("Not found\n");
//     }
//     return 0;
// }


//  print bill funtion

// #include <stdio.h>
// #include <string.h>
// #include "config.h"
// #include "structures.h"
// #include "cart.h"
// #include "billing.h"
// #include "utils.h"

// int main(void)
// {
//     Cart cart;
//     Customer customer;
//     FoodItem zinger;
//     FoodItem cola;
//     BillSummary bill;
//     char when[DateTime_Size];

//     strcpy(customer.name, "Ali Khan");
//     strcpy(customer.phone, "03001234567");

//     zinger.id = 101;
//     strcpy(zinger.name, "Zinger Burger");
//     zinger.price = 450.00;
//     cola.id = 501;
//     strcpy(cola.name, "Cola");
//     cola.price = 100.00;

//     clearCart(&cart);
//     addToCart(&cart, &zinger, 2);
//     addToCart(&cart, &cola, 1);

//     getCurrentDateTime(when, sizeof(when));
//     calculateBill(&cart, Payment_Method_Card, &bill);

//     printReceipt(0, when, &customer, &cart, &bill);      /* preview */
//     printReceipt(1001, when, &customer, &cart, &bill);   /* real order */
//     return 0;
// }

// save order testing
// #include <stdio.h>
// #include <string.h>
// #include "config.h"
// #include "structures.h"
// #include "cart.h"
// #include "billing.h"
// #include "filehandler.h"
// #include "utils.h"

// int main(void)
// {
//     Cart cart;
//     FoodItem zinger;
//     FoodItem cola;
//     BillSummary bill;
//     Order order;

//     zinger.id = 101;
//     strcpy(zinger.name, "Zinger Burger");
//     zinger.price = 450.00;
//     cola.id = 501;
//     strcpy(cola.name, "Cola");
//     cola.price = 100.00;

//     clearCart(&cart);
//     addToCart(&cart, &zinger, 2);
//     addToCart(&cart, &cola, 1);
//     calculateBill(&cart, Payment_Method_Card, &bill);

//     order.orderId = getNextOrderId();
//     order.customerId = 1;
//     getCurrentDateTime(order.dateTime, sizeof(order.dateTime));
//     order.subtotal = bill.subtotal;
//     order.discount = bill.discount;
//     order.gst = bill.gst;
//     order.final_Amount = bill.final_Amount;
//     strcpy(order.payment, bill.payment);
//     strcpy(order.status, Order_Status_Pending);

//     if (saveOrder(&order, &cart))
//     {
//         printf("Saved order %d\n", order.orderId);
//     }
//     else
//     {
//         printf("Could not save order\n");
//     }
//     return 0;
// }

// username and passward
// #include <stdio.h>
// #include "config.h"
// #include "filehandler.h"

// int main(void)
// {
//     printf("admin/admin123  -> %d\n", verifyAdminLogin("admin", "admin123"));
//     printf("admin/wrong     -> %d\n", verifyAdminLogin("admin", "wrong"));
//     printf("wrong/admin123  -> %d\n", verifyAdminLogin("wrong", "admin123"));
//     printf("Admin/admin123  -> %d\n", verifyAdminLogin("Admin", "admin123"));
//     return 0;
// }

// get orders testing
// #include <stdio.h>
// #include "config.h"
// #include "structures.h"
// #include "filehandler.h"

// int main(void)
// {
//     Order order;
//     int index = 0;

//     while (getOrderByIndex(index, &order))
//     {
//         printf("#%d | order %d | customer %d | %s | %.2f | %s | %s\n",
//                index, order.orderId, order.customerId, order.dateTime,
//                order.final_Amount, order.payment, order.status);
//         index++;
//     }
//     printf("Total orders: %d\n", index);
//     return 0;
// }

// #include <stdio.h>
// #include "config.h"
// #include "structures.h"
// #include "filehandler.h"

// int main(void)
// {
//     Order order;
//     OrderItem items[Max_Distinct_Cart_Items];
//     int count;
//     int i;

//     if (!findOrderById(1001, &order))
//     {
//         printf("Order 1001 not found\n");
//         return 0;
//     }

//     printf("Order %d | %s | %.2f | %s\n",
//            order.orderId, order.dateTime, order.final_Amount, order.status);

//     count = loadOrderItems(1001, items, Max_Distinct_Cart_Items);
//     for (i = 0; i < count; i++)
//     {
//         printf("  %s x %d = %.2f\n", items[i].name,
//                items[i].quantity, items[i].lineTotal);
//     }
//     printf("Items: %d\n", count);
//     return 0;
// }

// #include <stdio.h>
// #include "config.h"
// #include "utils.h"

// int main(void)
// {
//     printf("Pending -> Preparing : %d (expect 1)\n",
//            isValidStatusChange(Order_Status_Pending, Order_Status_Preparing));
//     printf("Pending -> Cancelled : %d (expect 1)\n",
//            isValidStatusChange(Order_Status_Pending, Order_Status_Cancelled));
//     printf("Pending -> Completed : %d (expect 0)\n",
//            isValidStatusChange(Order_Status_Pending, Order_Status_Completed));
//     printf("Preparing -> Completed : %d (expect 1)\n",
//            isValidStatusChange(Order_Status_Preparing, Order_Status_Completed));
//     printf("Preparing -> Pending : %d (expect 0)\n",
//            isValidStatusChange(Order_Status_Preparing, Order_Status_Pending));
//     printf("Completed -> Cancelled : %d (expect 0)\n",
//            isValidStatusChange(Order_Status_Completed, Order_Status_Cancelled));
//     printf("Cancelled -> Pending : %d (expect 0)\n",
//            isValidStatusChange(Order_Status_Cancelled, Order_Status_Pending));
//     return 0;
// }

// #include <stdio.h>
// #include "config.h"
// #include "structures.h"
// #include "filehandler.h"

// int main(void)
// {
//     printf("Update 1001 -> Preparing: %d\n",
//            updateOrderStatus(1001, Order_Status_Preparing));
//     printf("Update 9999 -> Preparing: %d\n",
//            updateOrderStatus(9999, Order_Status_Preparing));
//     return 0;
// }

// #include <stdio.h>
// #include "config.h"
// #include "structures.h"
// #include "filehandler.h"

// int main(void)
// {
//     FoodItem menu[Max_Menu_Items];
//     int count;

//     count = loadMenu(menu, Max_Menu_Items);
//     printf("Loaded %d items\n", count);

//     menu[0].price = 999.00;          /* change the first item in memory */
//     menu[1].available = 0;           /* make the second item unavailable */

//     if (saveMenu(menu, count))
//     {
//         printf("Menu saved\n");
//     }
//     else
//     {
//         printf("Could not save menu\n");
//     }
//     return 0;
// }

// #include <stdio.h>
// #include "config.h"
// #include "structures.h"
// #include "filehandler.h"
// #include "menu.h"

// int main(void)
// {
//     FoodItem menu[Max_Menu_Items];
//     int count;

//     count = loadMenu(menu, Max_Menu_Items);

//     printf("Price of 101 -> 600: %d\n", updateFoodPrice(menu, count, 101, 600.00));
//     printf("Price of 999 -> 600: %d\n", updateFoodPrice(menu, count, 999, 600.00));
//     printf("Price of 101 -> 0  : %d\n", updateFoodPrice(menu, count, 101, 0));

//     printf("Toggle 101: %d\n", toggleAvailability(menu, count, 101));
//     printf("Toggle 101: %d\n", toggleAvailability(menu, count, 101));
//     printf("Toggle 999: %d\n", toggleAvailability(menu, count, 999));

//     displayMenu(menu, count);
//     return 0;
// }

#include <stdio.h>
#include "config.h"
#include "structures.h"
#include "filehandler.h"
#include "menu.h"

int main(void)
{
    FoodItem menu[Max_Menu_Items];
    int count;
    int full = Max_Menu_Items;

    count = loadMenu(menu, Max_Menu_Items);
    printf("Before: %d items\n", count);

    printf("Add Test Burger : %d\n", addFoodItem(menu, &count, "Test Burger", "Burgers", 500.00));
    printf("Add test burger : %d\n", addFoodItem(menu, &count, "test burger", "Burgers", 500.00));
    printf("Add price 0     : %d\n", addFoodItem(menu, &count, "Free Item", "Drinks", 0));
    printf("Add when full   : %d\n", addFoodItem(menu, &full, "Another", "Drinks", 100.00));

    printf("After: %d items\n", count);
    printf("Last item: %d | %s | %s | %.2f | %d\n",
           menu[count - 1].id, menu[count - 1].name, menu[count - 1].category,
           menu[count - 1].price, menu[count - 1].available);
    return 0;
}