#ifndef CONFIG_H
#define CONFIG_H

// LIMITS 
#define Max_Menu_Items              50
#define Max_Distinct_Cart_Items     20
#define Max_Quantity_per_Item       20
#define Max_Login_Attempts          3
#define Max_GST_Rate                18
#define Card_Discount_Rate          10
#define First_Customer_ID           1
#define First_Order_ID              1001
#define First_Food_ID               101
#define Phone_Number_Length         11

// File names
#define File_Menu "data/menu.txt"
#define File_Customers "data/customer.txt"
#define File_Orders "data/orders.txt"
#define File_Order_Items "data/order_items.txt"
#define File_Admin "data/admin.txt"
#define FILE_TEMP "data/temp.txt"

// Order Status
#define Order_Status_Pending "Pending"
#define Order_Status_Preparing "Preparing"
#define Order_Status_Completed "Completed"
#define Order_Status_Cancelled "Cancelled"

// Payment Methods
#define Payment_Method_Cash "Cash"
#define Payment_Method_Card "Card"

// Text Sizes
#define Name_Size      50
#define Category_Size  30 
#define Phone_Size     12
#define DateTime_Size  20
#define Status_Size    15
#define Payment_Size   10
#define Line_Size      256
#define MAX_INT_DIGITS 9

#endif 